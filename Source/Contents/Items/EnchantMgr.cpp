#include "Contents/Items/EnchantMgr.h"
#include <jsoncons/json.hpp>
#include "Contents/Items/ItemId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Network/Packets/PacketId.h"
#include "Client/Session/Session.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Items/ItemDBToIDMgr.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Enchant/EnchantUI.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdint>
#include <new>

template <>
// OFFSET: 0x00680850
// FUNCTION: fn_49410
inline std::map<uint64_t, EnchantInfo>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

namespace {
#pragma pack(push, 1)
struct CloseEnchantPacket {
  /* 0000 */ int16_t packetType;
};

struct RandomEnchantPacket {
  /* 0000 */ int16_t packetType;
  /* 0002 */ uint64_t group;
  /* 000A */ int16_t index;
};

struct PerfectEnchantPacket {
  /* 0000 */ int16_t packetType;
  /* 0002 */ uint64_t group;
  /* 000A */ int16_t index;
  /* 000C */ int32_t itemId;
};

struct UpgradeEnchantPacket {
  /* 0000 */ int16_t packetType;
  /* 0002 */ uint64_t group;
  /* 000A */ int16_t index;
  /* 000C */ int16_t slot;
};

struct UpgradePerfectEnchantPacket {
  /* 0000 */ int16_t packetType;
  /* 0002 */ uint64_t group;
  /* 000A */ int16_t index;
  /* 000C */ int16_t slot;
  /* 000E */ int32_t itemId;
};
#pragma pack(pop)
}

// OFFSET: 0x0067FF60
// FUNCTION: fn_05523
CEnchantMgr::CEnchantMgr() {
  m_request.packetType = 0;
  m_request.group = 0;
  m_request.index = -1;
  m_request.slot = -1;
  m_inputBlocked = true;
}

// OFFSET: 0x006863F0
// FUNCTION: fn_05565
template <>
CEnchantMgr* Singleton<CEnchantMgr>::GetInstance() {
  if (!s_instance) {
    s_instance = new (std::nothrow) CEnchantMgr;
  }

  return s_instance;
}

// INLINED
__forceinline CItemDBToIDMgr* ItemDbToIdMgr() {
  if (!g_itemDbToIdMgr) {
    g_itemDbToIdMgr = new (std::nothrow) CItemDBToIDMgr;
  }

  return g_itemDbToIdMgr;
}

// OFFSET: 0x00681880
// FUNCTION: fn_47480
__declspec(noinline) CEnchantMgr::~CEnchantMgr() {
}

// OFFSET: 0x00682960
// FUNCTION: fn_05540
void CEnchantMgr::SendCloseEnchant() {
  CloseEnchantPacket packet;
  packet.packetType = ID_CZ_CLOSE_UI_ENCHANT;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  m_inputBlocked = true;
}

// OFFSET: 0x00683BC0
// FUNCTION: fn_05544
void CEnchantMgr::OpenEnchant(uint64_t group) {
  if (g_session.m_weight * 100 / g_session.m_maxWeight >= 70) {
    if (g_windowMgr.LookupWindow(WID_ENCHANTUI)) {
      g_windowMgr.CloseWindow(WID_ENCHANTUI);
    }
  } else {
    CUIEnchantUI* window = static_cast<CUIEnchantUI*>(g_windowMgr.EnsureWindow(WID_ENCHANTUI));
    if (window) {
      window->SetEnchantGroup(group);
      this->m_inputBlocked = false;
    }
  }
}

// OFFSET: 0x006841D0
// FUNCTION: fn_05551
void CEnchantMgr::HandleEnchantResult(int messageId, int itemId) {
  if (messageId == MSI_ENCHANT_SUCCESS) {
    auto enchant = this->m_enchants.find(this->m_request.group);
    if (enchant == this->m_enchants.end()) {
      return;
    }

    ITEM_INFO item = g_session.LookupClientItemByIdentity(this->m_request.index);
    if (item.itemIndex <= 0) {
      return;
    }

    if (ID_CZ_REQUEST_RESET_ENCHANT == this->m_request.packetType) {
      std::for_each(enchant->second.slots.begin(), enchant->second.slots.end(), [&item](const int slot) {
        if (static_cast<uint32_t>(slot) < 4) {
          item.cards[slot] = 0;
        }
      });
    } else {
      if (static_cast<uint16_t>(this->m_request.slot) > 3) {
        return;
      }
      item.cards[this->m_request.slot] = itemId;
    }

    g_session.UpdateInventoryItem(item, 1);
    const int16_t packetType = this->m_request.packetType;
    const vector3d position = {0.0f, 0.0f, 0.0f};
    int effect;
    EffectLists* effectMgr = g_effectMgr;
    switch (packetType) {
    case ID_CZ_REQUEST_RANDOM_ENCHANT:
    case ID_CZ_REQUEST_PERFECT_ENCHANT:
      effect = EF_UI_ENCHANT_SUCCESS;
      break;
    case ID_CZ_REQUEST_UPGRADE_ENCHANT:
    case ID_CZ_REQ_UPGRADE_RANDOM_ENCHANT:
    case ID_CZ_REQ_UPGRADE_PERFECT_ENCHANT:
      effect = EF_UI_LEVELUP_SUCCESS;
      break;
    case ID_CZ_REQUEST_RESET_ENCHANT:
      effect = EF_UI_RESET_SUCCESS;
      break;
    default:
      effect = 0;
      break;
    }
    effectMgr->Spawn(g_session.m_aid, effect, ZeroVector3d(position), 0, -1, 0, 0);
  } else if (messageId == MSI_ENCHANT_FAILED) {
    const vector3d position = {0.0f, 0.0f, 0.0f};
    int effect;
    EffectLists* effectMgr = g_effectMgr;
    switch (this->m_request.packetType) {
    case ID_CZ_REQUEST_RANDOM_ENCHANT:
    case ID_CZ_REQUEST_PERFECT_ENCHANT:
    case ID_CZ_REQUEST_UPGRADE_ENCHANT:
    case ID_CZ_REQ_UPGRADE_RANDOM_ENCHANT:
    case ID_CZ_REQ_UPGRADE_PERFECT_ENCHANT:
      effect = EF_UI_ENCHANT_FAIL;
      break;
    case ID_CZ_REQUEST_RESET_ENCHANT:
      effect = EF_UI_RESET_FAIL;
      break;
    default:
      effect = 0;
      break;
    }
    effectMgr->Spawn(g_session.m_aid, effect, ZeroVector3d(position), 0, -1, 0, 0);
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(messageId)), 0xFF, 0, 0, 0);
  }

  g_windowMgr.CloseWindow(WID_ENCHANTUI);
  this->m_inputBlocked = false;
}

// OFFSET: 0x00683C20
// FUNCTION: fn_05545
void CEnchantMgr::RequestPerfectEnchant(uint64_t group, int16_t index, int16_t slot, int32_t itemId) {
  if (g_session.m_weight * 100 / g_session.m_maxWeight >= 70) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENCHANT_FAILED_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    return;
  }

  PerfectEnchantPacket packet;
  packet.packetType = ID_CZ_REQUEST_PERFECT_ENCHANT;
  packet.group = group;
  packet.index = index;
  packet.itemId = itemId;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  m_inputBlocked = true;
  m_request = EnchantRequest{0xB9C, group, index, slot};
}

// OFFSET: 0x00683D10
// FUNCTION: fn_05546
void CEnchantMgr::RequestRandomEnchant(uint64_t group, int16_t index, int16_t slot) {
  if (g_session.m_weight * 100 / g_session.m_maxWeight >= 70) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENCHANT_FAILED_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    return;
  }

  RandomEnchantPacket packet;
  packet.packetType = ID_CZ_REQUEST_RANDOM_ENCHANT;
  packet.group = group;
  packet.index = index;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  m_inputBlocked = true;
  m_request = EnchantRequest{0xB9B, group, index, slot};
}

// OFFSET: 0x00683E00
// FUNCTION: fn_05547
void CEnchantMgr::RequestResetEnchant(uint64_t group, int16_t index) {
  if (g_session.m_weight * 100 / g_session.m_maxWeight >= 70) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENCHANT_FAILED_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    return;
  }

  RandomEnchantPacket packet;
  packet.packetType = ID_CZ_REQUEST_RESET_ENCHANT;
  packet.group = group;
  packet.index = index;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  m_inputBlocked = true;
  m_request = EnchantRequest{0xB9E, group, index, -1};
}

// OFFSET: 0x00683EF0
// FUNCTION: fn_05548
void CEnchantMgr::RequestUpgradePerfectEnchant(uint64_t group, int16_t index, int16_t slot, int32_t itemId) {
  if (g_session.m_weight * 100 / g_session.m_maxWeight >= 70) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENCHANT_FAILED_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    return;
  }

  UpgradePerfectEnchantPacket packet;
  packet.packetType = ID_CZ_REQ_UPGRADE_PERFECT_ENCHANT;
  packet.group = group;
  packet.index = index;
  packet.slot = slot;
  packet.itemId = itemId;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  m_inputBlocked = true;
  m_request = EnchantRequest{ID_CZ_REQ_UPGRADE_PERFECT_ENCHANT, group, index, slot};
}

// OFFSET: 0x00683FF0
// FUNCTION: fn_05549
void CEnchantMgr::RequestUpgradeEnchant(uint64_t group, int16_t index, int16_t slot) {
  if (g_session.m_weight * 100 / g_session.m_maxWeight >= 70) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENCHANT_FAILED_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    return;
  }

  UpgradeEnchantPacket packet;
  packet.packetType = ID_CZ_REQUEST_UPGRADE_ENCHANT;
  packet.group = group;
  packet.index = index;
  packet.slot = slot;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  m_inputBlocked = true;
  m_request = EnchantRequest{0xB9D, group, index, slot};
}

// OFFSET: 0x006840E0
// FUNCTION: fn_05550
void CEnchantMgr::RequestUpgradeRandomEnchant(uint64_t group, int16_t index, int16_t slot) {
  if (g_session.m_weight * 100 / g_session.m_maxWeight >= 70) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENCHANT_FAILED_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    return;
  }

  UpgradeEnchantPacket packet;
  packet.packetType = ID_CZ_REQ_UPGRADE_RANDOM_ENCHANT;
  packet.group = group;
  packet.index = index;
  packet.slot = slot;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  m_inputBlocked = true;
  m_request = EnchantRequest{ID_CZ_REQ_UPGRADE_RANDOM_ENCHANT, group, index, slot};
}

// OFFSET: 0x00682500
// FUNCTION: fn_46505
void CEnchantMgr::AddRandomUpgradeEnchant(uint64_t group, uint32_t optionKey, const std::string& baseItemName, const std::string& itemName,
                                         uint64_t rate) {
  const int baseItemId = ItemDbToIdMgr()->GetItemID(baseItemName);
  if (baseItemId == ITEMID_NONE) {
    return;
  }
  const int itemId = ItemDbToIdMgr()->GetItemID(itemName);
  if (itemId == ITEMID_NONE) {
    return;
  }
  m_enchants[group].options[optionKey].randomUpgrades[baseItemId].rates[itemId] = rate;
}

// OFFSET: 0x00682660
// FUNCTION: fn_46492
void CEnchantMgr::AddTargetItem(uint64_t group, const std::string& itemName) {
  int itemId = ItemDbToIdMgr()->GetItemID(itemName);
  if (itemId != ITEMID_NONE) {
    m_enchants[group].targetItems.push_back(itemId);
  }
}

// OFFSET: 0x00682740
// FUNCTION: fn_46493
void CEnchantMgr::AddUpgradeEnchant(uint64_t group, uint32_t optionKey, const std::string& baseItemName, const std::string& itemName,
                                           uint64_t cost, const std::map<std::string, int>& materials) {
  m_enchants[group].options[optionKey].isUpgrade = true;
  AddPerfectUpgradeEnchant(group, optionKey, baseItemName, itemName, cost, materials);
}

// OFFSET: 0x00682790
// FUNCTION: fn_46494
void CEnchantMgr::ApproveRandomOption(uint64_t group, bool approve) {
  m_enchants[group].approveRandomOption = approve;
}

// OFFSET: 0x00684560
// FUNCTION: fn_46495
void CEnchantMgr::SetCaution(uint64_t group, const std::string& caution) {
  m_enchants[group].caution = caution;
}

// OFFSET: 0x00684590
// FUNCTION: fn_46496
void CEnchantMgr::SetCondition(uint64_t group, uint32_t condition1, uint32_t condition2) {
  m_enchants[group].condition1 = condition1;
  m_enchants[group].condition2 = condition2;
}

// OFFSET: 0x00684A80
// FUNCTION: fn_46497
void CEnchantMgr::SetGradeBonus(uint64_t group, uint32_t optionKey, const std::map<uint32_t, uint64_t>& gradeBonus) {
  m_enchants[group].options[optionKey].gradeBonus = gradeBonus;
}

// OFFSET: 0x00684B60
// FUNCTION: fn_46498
void CEnchantMgr::SetRandomUpgradeRequire(uint64_t group, uint32_t optionKey, const std::string& itemName, uint64_t cost,
                                                 const std::map<std::string, int>& materials) {
  int itemId = ItemDbToIdMgr()->GetItemID(itemName);
  if (itemId != ITEMID_NONE) {
    m_enchants[group].options[optionKey].randomUpgrades[itemId].require.cost = cost;
    m_enchants[group].options[optionKey].randomUpgrades[itemId].require.materials = ConvertMaterials(materials);
  }
}

// OFFSET: 0x00684CB0
// FUNCTION: fn_46499
void CEnchantMgr::SetRequire(uint64_t group, uint32_t optionKey, uint64_t cost, const std::map<std::string, int>& materials) {
  m_enchants[group].options[optionKey].require.cost = cost;
  m_enchants[group].options[optionKey].require.materials = ConvertMaterials(materials);
}

// OFFSET: 0x00684D80
// FUNCTION: fn_46500
void CEnchantMgr::SetReset(uint64_t group, bool enabled, uint64_t rate, uint64_t cost, const std::map<std::string, int>& materials) {
  m_enchants[group].reset.enabled = enabled;
  m_enchants[group].reset.rate = rate;
  m_enchants[group].reset.require.cost = cost;
  m_enchants[group].reset.require.materials = ConvertMaterials(materials);
}

// OFFSET: 0x00684E50
// FUNCTION: fn_46501
void CEnchantMgr::SetSlotOrder(uint64_t group, const std::vector<int>& slots) {
  m_enchants[group].slots = slots;
}

// OFFSET: 0x00684EB0
// FUNCTION: fn_46502
void CEnchantMgr::SetSuccessRate(uint64_t group, uint32_t optionKey, uint64_t rate) {
  m_enchants[group].options[optionKey].successRate = rate;
}

// OFFSET: 0x00686BF0
// FUNCTION: fn_05568
int L_AddRandomUpgradeEnchant(lua_State* L) {
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddRandomUpgradeEnchant : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddRandomUpgradeEnchant : 2th argument must be number");
    return 2;
  }

  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddRandomUpgradeEnchant : 3th argument must be string");
    return 2;
  }

  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddRandomUpgradeEnchant : 4th argument must be string");
    return 2;
  }

  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddRandomUpgradeEnchant : 5th argument must be number");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -5));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -4));
  std::string firstItemName(lua_tostring(L, -3));
  std::string secondItemName(lua_tostring(L, -2));
  uint64_t rate = static_cast<uint64_t>(lua_tonumber(L, -1));

  CEnchantMgr::GetInstance()->AddRandomUpgradeEnchant(id, optionKey, firstItemName, secondItemName, rate);
  return 2;
}

// OFFSET: 0x00686F30
// FUNCTION: fn_05569
int L_AddTargetItem(lua_State* L) {
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddTargetItem : 1th argument must be number");
    return 2;
  }

  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddTargetItem : 2th argument must be string");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -2));
  CEnchantMgr::GetInstance()->AddTargetItem(id, lua_tostring(L, -1));
  return 2;
}

// OFFSET: 0x006875D0
// FUNCTION: fn_05571
int L_ApproveRandomOption(lua_State* L) {
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_ApproveRandomOption : 1th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TBOOLEAN) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_ApproveRandomOption : 2th argument must be boolean");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -2));
  bool approve = lua_toboolean(L, -1) != 0;
  CEnchantMgr::GetInstance()->ApproveRandomOption(id, approve);
  return 2;
}

// OFFSET: 0x006876D0
// FUNCTION: fn_05572
int L_GetSlotCount(lua_State* L) {
  if (lua_tostring(L, -1) != nullptr) {
    int itemId = ItemDbToIdMgr()->GetItemID(lua_tostring(L, -1));
    if (itemId != ITEMID_NONE) {
      ITEM_INFO item;
      item.SetItemId(itemId);
      lua_pushnumber(L, item.SlotCount());
      return 1;
    }
  }

  lua_pushnumber(L, -1);
  return 1;
}

// OFFSET: 0x00687870
// FUNCTION: fn_05573
int L_SetCaution(lua_State* L) {
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetCaution : 1th argument must be number");
    return 2;
  }

  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetCaution : 2th argument must be string");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::string caution(lua_tostring(L, -1));
  CEnchantMgr::GetInstance()->SetCaution(id, caution);
  return 2;
}

// OFFSET: 0x00687A50
// FUNCTION: fn_05574
int L_SetCondition(lua_State* L) {
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetCondition : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetCondition : 2th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetCondition : 3th argument must be number");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -3));
  uint32_t condition1 = static_cast<uint32_t>(lua_tonumber(L, -2));
  uint32_t condition2 = static_cast<uint32_t>(lua_tonumber(L, -1));
  CEnchantMgr::GetInstance()->SetCondition(id, condition1, condition2);
  return 2;
}

// OFFSET: 0x00687EF0
// FUNCTION: fn_05576
int L_SetGradeBonus(lua_State* L) {
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetGradeBonus : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetGradeBonus : 2th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetGradeBonus : 3th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -3));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -2));
  std::map<uint32_t, uint64_t> gradeBonus;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint32_t grade = static_cast<uint32_t>(lua_tonumber(L, -2));
    uint64_t bonus = static_cast<uint64_t>(lua_tonumber(L, -1));
    gradeBonus[grade] = bonus;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->SetGradeBonus(id, optionKey, gradeBonus);
  return 2;
}

// OFFSET: 0x00688E70
// FUNCTION: fn_05580
int L_SetSlotOrder(lua_State* L) {
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetSlotOrder : 1th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetSlotOrder : 2th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::vector<int> slots;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    slots.push_back(static_cast<uint32_t>(lua_tonumber(L, -1)));
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->SetSlotOrder(id, slots);
  return 2;
}

// OFFSET: 0x006890A0
// FUNCTION: fn_05581
int L_SetSuccessRate(lua_State* L) {
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetSuccessRate : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetSuccessRate : 2th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetSuccessRate : 3th argument must be number");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -3));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -2));
  uint64_t rate = static_cast<uint64_t>(lua_tonumber(L, -1));
  CEnchantMgr::GetInstance()->SetSuccessRate(id, optionKey, rate);
  return 2;
}

// OFFSET: 0x00689250
// FUNCTION: fn_05583
void EnchantMgrNullSub() {
}

// OFFSET: 0x006821B0
// FUNCTION: fn_05537
void CEnchantMgr::AddPerfectEnchant(uint64_t group, uint32_t optionKey, const std::string& itemName, uint64_t cost,
                                    const std::map<std::string, int>& materials) {
  int itemId = ItemDbToIdMgr()->GetItemID(itemName);
  if (itemId != ITEMID_NONE) {
    m_enchants[group].options[optionKey].perfectEnchants[itemId].cost = cost;
    m_enchants[group].options[optionKey].perfectEnchants[itemId].materials = ConvertMaterials(materials);
  }
}

// OFFSET: 0x00682310
// FUNCTION: fn_05538
void CEnchantMgr::AddPerfectUpgradeEnchant(uint64_t group, uint32_t optionKey, const std::string& baseItemName, const std::string& itemName,
                                           uint64_t cost, const std::map<std::string, int>& materials) {
  int baseItemId = ItemDbToIdMgr()->GetItemID(baseItemName);
  if (baseItemId == ITEMID_NONE) {
    return;
  }

  int itemId = ItemDbToIdMgr()->GetItemID(itemName);
  if (itemId == ITEMID_NONE) {
    return;
  }

  m_enchants[group].options[optionKey].perfectUpgrades[baseItemId].enchants[itemId].cost = cost;
  m_enchants[group].options[optionKey].perfectUpgrades[baseItemId].enchants[itemId].materials = ConvertMaterials(materials);
}

// OFFSET: 0x006827B0
// FUNCTION: fn_05539
bool CEnchantMgr::CallScript(const std::string& name) {
  lua_State* L = m_lua.GetState();
  if (L == nullptr) {
    return false;
  }

  lua_getglobal(L, name.c_str());
  if (lua_pcall(L, 0, 2, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(L, -1), "CEnchantMgr", MB_OK);
    return false;
  }

  if (lua_type(L, -2) != LUA_TBOOLEAN) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "1th argument must be boolean");
    return false;
  }

  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "2th argument must be string");
    return false;
  }

  int success = lua_toboolean(L, -2);
  std::string message(lua_tostring(L, -1));
  if (!success) {
    MessageBoxA(nullptr, lua_tostring(L, -1), "CEnchantMgr", MB_OK);
    return false;
  }
  return true;
}

// OFFSET: 0x006829A0
// FUNCTION: fn_05541
EnchantInfo* CEnchantMgr::GetEnchantInfo(uint64_t group) {
  auto it = m_enchants.find(group);
  if (it == m_enchants.end()) {
    return nullptr;
  }
  return &it->second;
}

// OFFSET: 0x00682A00
// FUNCTION: fn_05542
std::map<int, int> CEnchantMgr::ConvertMaterials(std::map<std::string, int> materials) {
  std::map<int, int> result;
  for (auto it = materials.begin(); it != materials.end(); ++it) {
    int itemId = ItemDbToIdMgr()->GetItemID(it->first);
    if (itemId != ITEMID_NONE) {
      result[itemId] = it->second;
    }
  }
  return result;
}

// OFFSET: 0x00682D10
// FUNCTION: fn_05543
bool CEnchantMgr::Init() {
  m_lua.SetGlobal("MAX_REFINE_LEVEL", 20.0);
  m_lua.SetGlobal("MAX_GRADE_LEVEL", 7.0);
  m_lua.SetGlobal("MAX_SLOT_NUM", 4.0);
  m_lua.SetGlobal("MAX_MATERIAL_NUM", 8.0);
  m_lua.SetGlobal("IS_CLIENT", true);
  m_lua.SetGlobal("C_SetSlotOrder", L_SetSlotOrder);
  m_lua.SetGlobal("C_AddTargetItem", L_AddTargetItem);
  m_lua.SetGlobal("C_SetCondition", L_SetCondition);
  m_lua.SetGlobal("C_ApproveRandomOption", L_ApproveRandomOption);
  m_lua.SetGlobal("C_SetReset", L_SetReset);
  m_lua.SetGlobal("C_SetCaution", L_SetCaution);
  m_lua.SetGlobal("C_SetRequire", L_SetRequire);
  m_lua.SetGlobal("C_SetSuccessRate", L_SetSuccessRate);
  m_lua.SetGlobal("C_SetGradeBonus", L_SetGradeBonus);
  m_lua.SetGlobal("C_SetEnchant", L_SetEnchant);
  m_lua.SetGlobal("C_AddPerfectEnchant", L_AddPerfectEnchant);
  m_lua.SetGlobal("C_AddUpgradeEnchant", L_AddUpgradeEnchant);
  m_lua.SetGlobal("C_SetRandomUpgradeRequire", L_SetRandomUpgradeRequire);
  m_lua.SetGlobal("C_AddRandomUpgradeEnchant", L_AddRandomUpgradeEnchant);
  m_lua.SetGlobal("C_AddPerfectUpgradeEnchant", L_AddPerfectUpgradeEnchant);
  m_lua.SetGlobal("C_GetSlotCount", L_GetSlotCount);

  if (!m_lua.LoadFile(std::string("LuaFiles514\\Lua Files\\Enchant\\EnchantList_f.lub", 47))) {
    return false;
  }
  if (!m_lua.LoadFile(std::string("LuaFiles514\\Lua Files\\Enchant\\EnchantList.lub", 45))) {
    return false;
  }
  if (!CallScript(std::string("CheckFile", 9))) {
    return false;
  }
  return CallScript("LoadAllData");
}

// OFFSET: 0x006845C0
// FUNCTION: fn_05552
void CEnchantMgr::SetEnchant(uint64_t group, uint32_t optionKey, uint32_t slot, const std::map<std::string, uint64_t>& enchants) {
  std::map<int, uint64_t> items;
  for (auto it = enchants.begin(); it != enchants.end(); ++it) {
    int itemId = ItemDbToIdMgr()->GetItemID(it->first);
    if (itemId != ITEMID_NONE) {
      items[itemId] = it->second;
    }
  }
  m_enchants[group].options[optionKey].enchants[slot] = items;
}

// OFFSET: 0x006864D0
// FUNCTION: fn_05566
int L_AddPerfectEnchant(lua_State* L) {
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 2th argument must be number");
    return 2;
  }

  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 3th argument must be string");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 4th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 5th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -5));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -4));
  std::string itemName(lua_tostring(L, -3));
  uint64_t cost = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::map<std::string, int> materials;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint32_t count = static_cast<uint32_t>(lua_tonumber(L, -1));
    materials[lua_tostring(L, -2)] = count;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->AddPerfectEnchant(id, optionKey, itemName, cost, materials);
  return 2;
}

// OFFSET: 0x00686830
// FUNCTION: fn_05567
int L_AddPerfectUpgradeEnchant(lua_State* L) {
  if (!lua_isnumber(L, -6)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 2th argument must be number");
    return 2;
  }

  if (!lua_isstring(L, -4)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 3th argument must be string");
    return 2;
  }

  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 4th argument must be string");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 5th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddPerfectEnchant : 6th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -6));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -5));
  std::string baseItemName(lua_tostring(L, -4));
  std::string itemName(lua_tostring(L, -3));
  uint64_t cost = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::map<std::string, int> materials;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint32_t count = static_cast<uint32_t>(lua_tonumber(L, -1));
    materials[lua_tostring(L, -2)] = count;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->AddPerfectUpgradeEnchant(id, optionKey, baseItemName, itemName, cost, materials);
  return 2;
}

// OFFSET: 0x006871E0
// FUNCTION: fn_05570
int L_AddUpgradeEnchant(lua_State* L) {
  if (!lua_isnumber(L, -6)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddUpgradeEnchant : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddUpgradeEnchant : 2th argument must be number");
    return 2;
  }

  if (!lua_isstring(L, -4)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddUpgradeEnchant : 3th argument must be string");
    return 2;
  }

  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddUpgradeEnchant : 4th argument must be string");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddUpgradeEnchant : 5th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_AddUpgradeEnchant : 6th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -6));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -5));
  std::string baseItemName(lua_tostring(L, -4));
  std::string itemName(lua_tostring(L, -3));
  uint64_t cost = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::map<std::string, int> materials;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint32_t count = static_cast<uint32_t>(lua_tonumber(L, -1));
    materials[lua_tostring(L, -2)] = count;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->AddUpgradeEnchant(id, optionKey, baseItemName, itemName, cost, materials);
  return 2;
}

// OFFSET: 0x00687BB0
// FUNCTION: fn_05575
int L_SetEnchant(lua_State* L) {
  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetEnchant : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetEnchant : 2th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetEnchant : 3th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetEnchant : 4th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -4));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -3));
  uint32_t slot = static_cast<uint32_t>(lua_tonumber(L, -2));
  std::map<std::string, uint64_t> enchants;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint64_t rate = static_cast<uint64_t>(lua_tonumber(L, -1));
    enchants[lua_tostring(L, -2)] = rate;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->SetEnchant(id, optionKey, slot, enchants);
  return 2;
}

// OFFSET: 0x00688290
// FUNCTION: fn_05577
int L_SetRandomUpgradeRequire(lua_State* L) {
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRandomUpgradeRequire : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRandomUpgradeRequire : 2th argument must be number");
    return 2;
  }

  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRandomUpgradeRequire : 3th argument must be string");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRandomUpgradeRequire : 4th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRandomUpgradeRequire : 4th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -5));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -4));
  std::string itemName(lua_tostring(L, -3));
  uint64_t cost = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::map<std::string, int> materials;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint32_t count = static_cast<uint32_t>(lua_tonumber(L, -1));
    materials[lua_tostring(L, -2)] = count;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->SetRandomUpgradeRequire(id, optionKey, itemName, cost, materials);
  return 2;
}

// OFFSET: 0x006886E0
// FUNCTION: fn_05578
int L_SetRequire(lua_State* L) {
  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRequire : 1th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRequire : 2th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRequire : 3th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetRequire : 4th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -4));
  uint32_t optionKey = static_cast<uint32_t>(lua_tonumber(L, -3));
  uint64_t cost = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::map<std::string, int> materials;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint32_t count = static_cast<uint32_t>(lua_tonumber(L, -1));
    materials[lua_tostring(L, -2)] = count;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->SetRequire(id, optionKey, cost, materials);
  return 2;
}

// OFFSET: 0x00688A70
// FUNCTION: fn_05579
int L_SetReset(lua_State* L) {
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetReset : 1th argument must be number");
    return 2;
  }

  if (lua_type(L, -4) != LUA_TBOOLEAN) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetReset : 2th argument must be boolean");
    return 2;
  }

  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetReset : 3th argument must be number");
    return 2;
  }

  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetReset : 4th argument must be number");
    return 2;
  }

  if (lua_type(L, -1) != LUA_TTABLE) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "L_SetReset : 5th argument must be table");
    return 2;
  }

  uint64_t id = static_cast<uint64_t>(lua_tonumber(L, -5));
  bool enabled = lua_toboolean(L, -4) != 0;
  uint64_t rate = static_cast<uint64_t>(lua_tonumber(L, -3));
  uint64_t cost = static_cast<uint64_t>(lua_tonumber(L, -2));
  std::map<std::string, int> materials;
  lua_pushnil(L);
  while (lua_next(L, -2) != 0) {
    uint32_t count = static_cast<uint32_t>(lua_tonumber(L, -1));
    materials[lua_tostring(L, -2)] = count;
    lua_pop(L, 1);
  }

  CEnchantMgr::GetInstance()->SetReset(id, enabled, rate, cost, materials);
  return 2;
}

using TreeNodeEnchantRandomUpgradeInfo = std::_Tree_node<std::pair<int const, EnchantRandomUpgradeInfo>, void*>;
using AllocTreeNodeEnchantRandomUpgradeInfo = std::allocator<TreeNodeEnchantRandomUpgradeInfo>;

template <>
// OFFSET: 0x00680A00
// FUNCTION: fn_48707
inline std::_Tree_temp_node<AllocTreeNodeEnchantRandomUpgradeInfo>::~_Tree_temp_node() {
  if (this->_Ptr) {
    std::_Destroy_in_place(this->_Ptr->_Left);
    std::_Destroy_in_place(this->_Ptr->_Parent);
    std::_Destroy_in_place(this->_Ptr->_Right);
    std::allocator_traits<AllocTreeNodeEnchantRandomUpgradeInfo>::destroy(this->_Al, std::addressof(this->_Ptr->_Myval));
  }
}
