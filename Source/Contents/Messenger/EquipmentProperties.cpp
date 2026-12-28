#include "Network/Packets/NoticeEnums.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/ClientState.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Jobs/JobId.h"
#include "Script/LuaInstance.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Buttons/UITextButton.h"
#include "Resource/World/TerrainResource.h"
#include "Contents/Actors/Pc.h"
#include "Client/Application/ErrorDialog.h"
#include "UI/CashShop/UIMileageWnd.h"
#include "UI/Gauges/UIPcGage.h"
#include "Network/TextEncoding.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/World/World.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Events/SpecialPopupMgr.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Render/Text/EmbedFont.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "Contents/Messenger/EquipmentPropertyStore.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <format>
#include <fmt/format.h>
#include <fmt/xchar.h>
#include <list>
#include <map>
#include <new>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

// GLOBAL: gl_24925
extern const COLORREF g_equipmentApplyColor = RGB(0, 255, 200);

// OFFSET: 0x0068B3F0
// FUNCTION: fn_05609
EquipmentProperties::CEquipmentProperties2Dim::~CEquipmentProperties2Dim() {
}

// OFFSET: 0x0068BAD0
// FUNCTION: fn_05620
void EquipmentProperties::CEquipment::AddProperty(const std::string& name, const char* op, const int& index, const int& value, const int& key) {
  const std::uint64_t nameKey = HashName(name.c_str());

  EquipmentPropertyDefinition* definition = CEquipmentPropertiesMgr::GetInstance()->FindDefinition(nameKey);
  if (definition == nullptr) {
    CEquipmentPropertiesMgr::GetInstance()->HasFunctionPair(nameKey);
    return;
  }

  const int sign = (definition->functions[0] == op) * 2 - 1;
  if (value == 0x7FFFFFFF) {
    if (index == -1 && definition->mode == EQUIP_PROPERTY_ONE && definition->functionMode == 0) {
      CEquipmentProperties property(definition);
      this->m_properties += &property;
    }
  } else if (index == -1) {
    if (definition->mode == EQUIP_PROPERTY_ONE) {
      CEquipmentProperties property(definition);
      this->m_properties += &property;
    } else {
      CEquipmentProperties1Dim property(definition);
      property.SetValue(value * sign, key);
      this->m_properties += &property;
    }
  } else {
    CEquipmentProperties2Dim property(definition);
    property.SetValue(index, value * sign, key);
    this->m_properties += &property;
  }
}

// OFFSET: 0x0068C560
// FUNCTION: fn_05637
void EquipmentProperties::CEquipmentWearable::Load(bool force) {
  CLuaInstance* script = &CEquipmentPropertiesMgr::GetInstance()->GetScript();
  if (script == nullptr) {
    return;
  }
  lua_State* state = script->GetState();
  if (state == nullptr) {
    return;
  }

  this->m_properties.Clear();
  CEquipmentPropertiesMgr::GetInstance()->SetCurrentEquipment(this);
  lua_getfield(state, LUA_GLOBALSINDEX, "Item");
  if (lua_type(state, -1) == LUA_TTABLE) {
    lua_pushinteger(state, this->m_id);
    lua_gettable(state, 1);
    if (lua_type(state, -1) == LUA_TTABLE) {
      auto& statProperties = *reinterpret_cast<std::unordered_map<unsigned int, int>*>(&this->m_info->statProperties);
      for (auto& entry : statProperties) {
        this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", entry.first), "AddExtParam", -1, entry.second, -1);
      }

      if (!g_session.IsCostumeLocation(this->m_type) && this->m_info != nullptr) {
        const ITEM_INFO equipped = g_session.GetEquippedItemAt(this->inventoryIndex);
        if (equipped.itemIndex > 0) {
          const int key = this->GetValue(2);
          const int level = equipped.refiningLevel;
          if (level > 0) {
            int refiningBonus;
            switch (this->m_info->kind) {
            case EQUIP_INFO_ARMOR: {
              refiningBonus = CEquipmentPropertiesMgr::GetInstance()->GetRefiningBonus(EQUIP_REFINING_BONUS_ARMOR_DEF, key, level);
              if (refiningBonus != 0) {
                this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", 0x2D), "AddExtParam", -1, refiningBonus, -1);
              }

              refiningBonus = CEquipmentPropertiesMgr::GetInstance()->GetRefiningBonus(EQUIP_REFINING_BONUS_ARMOR_RES, key, level);
              if (refiningBonus != 0) {
                this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", 0xF4), "AddExtParam", -1, refiningBonus, -1);
                this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", 0xF5), "AddExtParam", -1, refiningBonus, -1);
              }
              break;
            }
            case EQUIP_INFO_MELEE_WEAPON:
            case EQUIP_INFO_RANGED_WEAPON: {
              refiningBonus = CEquipmentPropertiesMgr::GetInstance()->GetRefiningBonus(EQUIP_REFINING_BONUS_WEAPON_ATK, key, level);
              if (refiningBonus != 0) {
                const int rate = CEquipmentPropertiesMgr::GetInstance()->GetGradeBonus(EQUIP_GRADE_KIND_NORMAL_WEAPON, equipped.grade, 1);
                this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", 0x29), "AddExtParam", -1,
                                  static_cast<int>(static_cast<float>(rate * refiningBonus) / 10.0f + static_cast<float>(refiningBonus)), -1);
                if (this->m_info->kind == EQUIP_INFO_MELEE_WEAPON) {
                  const int magicRate = CEquipmentPropertiesMgr::GetInstance()->GetGradeBonus(EQUIP_GRADE_KIND_NORMAL_WEAPON, equipped.grade, 2);
                  this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", 0xC8), "AddExtParam", -1,
                                    static_cast<int>(static_cast<float>(magicRate * refiningBonus) / 10.0f + static_cast<float>(refiningBonus)), -1);
                }
              }

              refiningBonus = CEquipmentPropertiesMgr::GetInstance()->GetRefiningBonus(EQUIP_REFINING_BONUS_WEAPON_ADV_ATK, key, level);
              if (refiningBonus != 0) {
                this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", 0xF2), "AddExtParam", -1, refiningBonus, -1);
                this->AddProperty(fmt::format("AddExtParam arg1:0 arg2:{0}", 0xF3), "AddExtParam", -1, refiningBonus, -1);
              }
              break;
            }
            }
          }
        }
      }

      this->CallOnStartEquip(state);
      lua_getfield(state, -1, "OnStartPretendEquip");
      this->m_pretend = lua_type(state, -1) == LUA_TBOOLEAN || g_session.IsPetEgg(this->m_id) != 0;
      lua_settop(state, -2);
    }
    lua_settop(state, -2);
  }
  lua_settop(state, -2);

  for (CEquipmentProperties* child : this->m_children) {
    this->m_properties += child;
  }
  for (CEquipmentAttachable& attachable : this->m_attachables) {
    attachable.Load(force);
    this->m_properties += attachable.m_properties;
  }

  this->m_properties.RemoveDuplicateNames();
  if (force == true) {
    this->NotifyProperties(g_equipmentApplyColor, false, "");
  }
}
