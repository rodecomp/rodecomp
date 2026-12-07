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

extern "C" {
#include <lualib.h>
}
#include "Contents/Messenger/EquipmentProperties.h"

// GLOBAL: gl_24770
const COLORREF g_equipmentClearColor = RGB(255, 0, 0);

// GLOBAL: gl_24925
const COLORREF g_equipmentApplyColor = RGB(0, 255, 200);


// OFFSET: 0x00696120
// FUNCTION: fn_05739
EquipmentProperties::CEquipmentProperties::CEquipmentProperties(EquipmentPropertyDefinition* definition) : m_definition(definition) {
}

// OFFSET: 0x00695EC0
// FUNCTION: fn_05736
EquipmentProperties::CEquipmentProperties1Dim::CEquipmentProperties1Dim(EquipmentPropertyDefinition* definition)
    : CEquipmentProperties(definition), m_value(0) {
}

// OFFSET: 0x00695F60
// FUNCTION: fn_05737
EquipmentProperties::CEquipmentProperties2Dim::CEquipmentProperties2Dim(EquipmentPropertyDefinition* definition) : CEquipmentProperties(definition) {
}


// OFFSET: 0x00698550
// FUNCTION: fn_05768
EquipmentProperties::CEquipmentProperties* EquipmentProperties::CEquipmentProperties::Accumulate(CEquipmentProperties*) {
  return this;
}

// OFFSET: 0x00696020
// FUNCTION: fn_05738
EquipmentProperties::CEquipmentProperties::CEquipmentProperties(const CEquipmentProperties& other) = default;

// OFFSET: 0x00698FC0
// FUNCTION: fn_05774
EquipmentProperties::CEquipmentProperties* EquipmentProperties::CEquipmentProperties::Clone() {
  return new CEquipmentProperties(*this);
}

// OFFSET: 0x00698DE0
// FUNCTION: fn_05772
EquipmentProperties::CEquipmentProperties* EquipmentProperties::CEquipmentProperties1Dim::Clone() {
  return new CEquipmentProperties1Dim(*this);
}

// OFFSET: 0x00698E80
// FUNCTION: fn_05773
EquipmentProperties::CEquipmentProperties* EquipmentProperties::CEquipmentProperties2Dim::Clone() {
  return new CEquipmentProperties2Dim(*this);
}

// OFFSET: 0x00699070
// FUNCTION: fn_05778
__declspec(noinline) void EquipmentProperties::CEquipmentProperties1Dim::SetValue(const int& value, const unsigned int& key) {
  this->m_value = value;
  if (key != -1) {
    this->m_keys.insert(key);
  }
}

// OFFSET: 0x006990A0
// FUNCTION: fn_05779
__declspec(noinline) void EquipmentProperties::CEquipmentProperties2Dim::SetValue(const int& index, const int& value, const unsigned int& key) {
  this->m_values[index] = value;
  if (key != -1) {
    this->m_keys.insert(key);
  }
}

// OFFSET: 0x00698330
// FUNCTION: fn_05767
EquipmentProperties::CEquipmentProperties* EquipmentProperties::CEquipmentProperties2Dim::Accumulate(CEquipmentProperties* other) {
  if (this->m_definition == nullptr) {
    return this;
  }

  auto* source = dynamic_cast<CEquipmentProperties2Dim*>(other);
  if (source == nullptr) {
    return this;
  }

  if (this->m_definition->uniqueKeyMode != 0) {
    if (source->m_keys.size() != 1) {
      return this;
    }
    auto keyIt = source->m_keys.begin();
    if (this->m_keys.contains(*keyIt)) {
      return this;
    }
    this->m_keys.insert(*keyIt);
  }

  for (auto& entry : source->m_values) {
    switch (this->m_definition->mode) {
    case EQUIP_PROPERTY_SUM:
      this->m_values[entry.first] += entry.second;
      break;
    case EQUIP_PROPERTY_ONE:
      ++this->m_values[entry.first];
      break;
    case EQUIP_PROPERTY_MAX:
      this->m_values[entry.first] = std::max(this->m_values[entry.first], entry.second);
      break;
    case EQUIP_PROPERTY_SUM_INDEX_AND_VALUE:
      if (this->m_values.size() == 1) {
        int index = this->m_values.begin()->first;
        auto node = this->m_values.extract(index);
        node.key() = entry.first + index;
        this->m_values.insert(std::move(node));
        this->m_values.begin()->second += entry.second;
      }
      break;
    case EQUIP_PROPERTY_NONNEGATIVE_MAX:
      this->m_values[entry.first] = entry.second < 0 ? 0 : std::max(this->m_values[entry.first], entry.second);
      break;
    }
  }
  return this;
}

// OFFSET: 0x00698CE0
// FUNCTION: fn_05771
void EquipmentPropertyStore::Clear() {
  for (auto& group : this->properties) {
    for (const auto& property : std::as_const(group.second)) {
      delete property.second;
    }
  }
  this->properties.clear();
  this->names.clear();
}

// OFFSET: 0x006965A0
// FUNCTION: fn_05740
EquipmentPropertyStore::~EquipmentPropertyStore() {
  for (auto& group : this->properties) {
    for (const auto& property : std::as_const(group.second)) {
      delete property.second;
    }
  }
  this->properties.clear();
  this->names.clear();
}

// OFFSET: 0x00699040
// FUNCTION: fn_05775
__declspec(noinline) std::map<unsigned int, std::map<unsigned int, EquipmentProperty*>>& EquipmentPropertyStore::GetProperties() {
  return this->properties;
}

// OFFSET: 0x00699050
// FUNCTION: fn_05776
int EquipmentPropertyStore::GetCount() {
  return this->properties.size();
}

// OFFSET: 0x00699060
// FUNCTION: fn_05777
std::unordered_map<std::string, std::string>& EquipmentPropertyStore::GetNames() {
  return this->names;
}

// OFFSET: 0x0069B9F0
// FUNCTION: fn_05805
__declspec(noinline) EquipmentPropertyGroup::EquipmentPropertyGroup(const char* name) : name(name) {
}

// OFFSET: 0x0069BB80
// FUNCTION: fn_05807
EquipmentPropertyGroup::~EquipmentPropertyGroup() {
  for (auto& definition : this->definitions) {
    delete definition.second;
  }
}

// OFFSET: 0x0069BCF0
// FUNCTION: fn_05808
std::string& EquipmentPropertyGroup::GetName() {
  return this->name;
}

// OFFSET: 0x0069BD00
// FUNCTION: fn_05809
__declspec(noinline) std::map<std::uint64_t, EquipmentPropertyDefinition*>& EquipmentPropertyGroup::GetDefinitions() {
  return this->definitions;
}

// OFFSET: 0x00698560
// FUNCTION: fn_05769
__declspec(noinline) EquipmentPropertyStore& EquipmentPropertyStore::operator+=(EquipmentPropertyStore& other) {
  for (const auto& group : std::as_const(other.properties)) {
    for (const auto& entry : group.second) {
      EquipmentPropertyDefinition* definition = entry.second->m_definition;
      if (definition == nullptr) {
        continue;
      }

      auto found = this->properties[definition->group].find(definition->id);
      if (this->properties[definition->group].end() == found) {
        this->properties[definition->group][definition->id] = entry.second->Clone();
      } else {
        EquipmentProperty* property = entry.second;
        this->properties[definition->group][definition->id]->Accumulate(property);
      }
    }
  }
  return *this;
}

// OFFSET: 0x00698C30
// FUNCTION: fn_05770
__declspec(noinline) EquipmentPropertyStore& EquipmentPropertyStore::operator+=(EquipmentProperty* property) {
  EquipmentPropertyDefinition* definition = property->m_definition;
  if (definition == nullptr) {
    return *this;
  }

  auto found = this->properties[definition->group].find(definition->id);
  if (this->properties[definition->group].end() == found) {
    this->properties[definition->group][definition->id] = property->Clone();
  } else {
    this->properties[definition->group][definition->id]->Accumulate(property);
  }
  return *this;
}

// OFFSET: 0x006990E0
// FUNCTION: fn_05780
std::string EquipmentProperties::CEquipmentProperties1Dim::Describe(bool detailed, bool negative) {
  std::string text = "";
  if (this->m_definition == nullptr) {
    return text;
  }

  if (this->m_value == 0) {
    return text;
  }

  int value = this->m_value;

  if (detailed == false) {
    auto minimum = this->m_definition->formatOptions.find(0);
    if (this->m_definition->formatOptions.end() != minimum) {
      value = std::max(value, minimum->second);
    }
    auto maximum = this->m_definition->formatOptions.find(1);
    if (this->m_definition->formatOptions.end() != maximum) {
      value = std::min(value, maximum->second);
    }
  }

  double result = value;
  auto divisor = this->m_definition->formatOptions.find(2);
  if (this->m_definition->formatOptions.end() != divisor) {
    result /= divisor->second;
  }
  int precision = 0;
  auto digits = this->m_definition->formatOptions.find(3);
  if (this->m_definition->formatOptions.end() != digits) {
    precision = digits->second;
  }

  double sign = (result < 0.0 && this->m_definition->signLabels.size() == 2) ? -1.0 : 1.0;
  const double scale = std::pow(10.0, precision);
  const double rounded = std::floor(result * scale) / scale;
  sign *= rounded;
  std::string number = fmt::format("{:.{}f}", sign, precision);
  if (0.0 != rounded) {
    const int nonPositive = !(rounded > 0.0);
    switch (this->m_definition->signLabels.size()) {
    case 0:
      text = static_cast<const std::string&>(EncodeText(
        g_textCodePage,
        fmt::format(DecodeText(g_textCodePage, this->m_definition->formatText), DecodeText(g_textCodePage, number))));
      break;
    case 2: {
      const int index = negative != true ? nonPositive : nonPositive ^ 1;
      if (index == 1) {
        text += "{~}";
      }
      text += EncodeText(g_textCodePage, fmt::format(DecodeText(g_textCodePage, this->m_definition->formatText),
                                                    DecodeText(g_textCodePage, number), DecodeText(g_textCodePage, this->m_definition->signLabels[index])));
      break;
    }
    }
  }
  return text;
}

// OFFSET: 0x006996F0
// FUNCTION: fn_05781
std::string EquipmentProperties::CEquipmentProperties2Dim::Describe(bool detailed, bool negative) {
  std::string text = "";
  if (this->m_definition == nullptr) {
    return text;
  }

  bool failed = false;
  for (auto entry = this->m_values.rbegin(); this->m_values.rend() != entry; ++entry) {
    std::string argument;
    switch (HashName(this->m_definition->separator.c_str())) {
    case HASH_GET_NUMBER:
      argument = fmt::format("{0}", entry->first);
      break;
    case HASH_GET_SKILL_NAME:
      argument = CSkillInfo::DisplayName(entry->first);
      if (argument.size() == 0) {
        continue;
      }
      break;
    case HASH_GET_SKILL_GROUP:
      if (entry->first != 0) {
        std::list<unsigned int>* skills = CEquipmentPropertiesMgr::GetInstance()->FindSkillGroup(entry->first);
        if (skills == nullptr) {
          failed = true;
          continue;
        }
        for (const unsigned int& skillId : *skills) {
          if (argument.size() != 0) {
            argument += ", ";
          }
          argument += CSkillInfo::DisplayName(skillId);
        }
        if (argument.size() != 0) {
          argument += " ";
        }
      }
      break;
    case HASH_GET_ADD_DAMAGE_SKILL_NAME: {
      CEquipmentPropertiesMgr* manager = CEquipmentPropertiesMgr::GetInstance();
      const unsigned int key = entry->first;
      const int skillId = manager->GetConstantValue(key);
      if (skillId == 0) {
        continue;
      }
      argument = CSkillInfo::DisplayName(skillId);
      if (argument.size() == 0) {
        continue;
      }
      break;
    }
    default:
      failed = true;
      break;
    }

    int value = entry->second;
    if (detailed == false) {
      auto minimum = this->m_definition->formatOptions.find(0);
      if (this->m_definition->formatOptions.end() != minimum) {
        value = std::max(value, minimum->second);
      }
      auto maximum = this->m_definition->formatOptions.find(1);
      if (this->m_definition->formatOptions.end() != maximum) {
        value = std::min(value, maximum->second);
      }
    }

    double result = value;
    auto divisor = this->m_definition->formatOptions.find(2);
    if (this->m_definition->formatOptions.end() != divisor) {
      result /= divisor->second;
    }
    int precision = 0;
    auto digits = this->m_definition->formatOptions.find(3);
    if (this->m_definition->formatOptions.end() != digits) {
      precision = digits->second;
    }

    double sign = (result < 0.0 && this->m_definition->signLabels.size() == 2) ? -1.0 : 1.0;
    const double scale = std::pow(10.0, precision);
    const double rounded = std::floor(result * scale) / scale;
    sign *= rounded;
    std::string number = fmt::format("{:.{}f}", sign, precision);
    if (0.0 != rounded) {
      if (text.size() != 0) {
        text += "\n";
      }
      const int nonPositive = !(rounded > 0.0);
      switch (this->m_definition->signLabels.size()) {
      case 0:
        text += EncodeText(g_textCodePage, fmt::format(DecodeText(g_textCodePage, this->m_definition->formatText),
                                                      DecodeText(g_textCodePage, number), DecodeText(g_textCodePage, argument)));
        break;
      case 2: {
        const int index = negative != true ? nonPositive : nonPositive ^ 1;
        if (index == 1) {
          text += "{~}";
        }
        text += EncodeText(g_textCodePage, fmt::format(DecodeText(g_textCodePage, this->m_definition->formatText),
                                                      DecodeText(g_textCodePage, number), DecodeText(g_textCodePage, argument),
                                                      DecodeText(g_textCodePage, this->m_definition->signLabels[index])));
        break;
      }
      }
    }
  }

  if (failed == true) {
    return g_emptyString;
  }
  return text;
}

// OFFSET: 0x0069A2A0
// FUNCTION: fn_05782
std::string EquipmentProperties::CEquipmentProperties::Describe(bool detailed, bool negative) {
  std::string text = "";
  if (this->m_definition == nullptr) {
    return text;
  }

  switch (this->m_definition->signLabels.size()) {
  case 0:
    text = this->m_definition->formatText;
    break;
  case 2:
    text += EncodeText(g_textCodePage, fmt::format(DecodeText(g_textCodePage, this->m_definition->formatText),
                                                  DecodeText(g_textCodePage, this->m_definition->signLabels[negative])));
    break;
  }
  return text;
}

// OFFSET: 0x0069A4F0
// FUNCTION: fn_05783
void EquipmentPropertyStore::RemoveDuplicateNames() {
  std::set<std::string> names;
  for (auto& group : this->properties) {
    for (auto it = group.second.begin(); it != group.second.end();) {
      EquipmentProperty* property = it->second;
      EquipmentPropertyDefinition* definition = property->m_definition;
      if (definition != nullptr && definition->uniqueGroup.size() > 0) {
        if (names.end() == names.find(definition->uniqueGroup)) {
          names.insert(definition->uniqueGroup);
          ++it;
        } else {
          delete it->second;
          group.second.erase(it++);
        }
      } else {
        ++it;
      }
    }
  }
}

// OFFSET: 0x00698230
// FUNCTION: fn_05766
EquipmentProperties::CEquipmentProperties* EquipmentProperties::CEquipmentProperties1Dim::Accumulate(CEquipmentProperties* other) {
  if (this->m_definition == nullptr) {
    return this;
  }

  auto* source = dynamic_cast<CEquipmentProperties1Dim*>(other);
  if (source == nullptr) {
    return this;
  }

  if (this->m_definition->uniqueKeyMode != 0) {
    if (source->m_keys.size() != 1) {
      return this;
    }
    const unsigned int& key = *source->m_keys.begin();
    if (this->m_keys.contains(key)) {
      return this;
    }
    this->m_keys.insert(key);
  }

  switch (this->m_definition->mode) {
  case EQUIP_PROPERTY_SUM:
    this->m_value += source->m_value;
    break;
  case EQUIP_PROPERTY_ONE:
    ++this->m_value;
    break;
  case EQUIP_PROPERTY_MAX:
    this->m_value = std::max(this->m_value, source->m_value);
    break;
  case EQUIP_PROPERTY_NONNEGATIVE_MAX:
    this->m_value = source->m_value < 0 ? 0 : std::max(this->m_value, source->m_value);
    break;
  }
  return this;
}

// OFFSET: 0x0068A340
// FUNCTION: fn_05603
EquipmentPropertyStore::EquipmentPropertyStore() = default;

// OFFSET: 0x0068B490
// FUNCTION: fn_05610
__declspec(noinline) EquipmentProperties::CEquipmentProperties::~CEquipmentProperties() {
}

// OFFSET: 0x0068B3F0
// FUNCTION: fn_05609
__declspec(noinline) EquipmentProperties::CEquipmentProperties2Dim::~CEquipmentProperties2Dim() {
}

// OFFSET: 0x0068A0C0
// FUNCTION: fn_05600
__declspec(noinline) EquipmentProperties::CEquipmentCombiitem::CEquipmentCombiitem(const int& id) : CEquipment(id) {
}

// OFFSET: 0x0068A140
// FUNCTION: fn_05601
__declspec(noinline) EquipmentProperties::CEquipmentExpansion::CEquipmentExpansion(const int& id, const int& kind) : CEquipment(id), m_kind(kind) {
  this->m_pretend = true;
}

// OFFSET: 0x0068B6C0
// FUNCTION: fn_05612
EquipmentProperties::CEquipment::~CEquipment() {
  this->m_properties.Clear();
}

struct CEquipmentDestroy47495 {
  void Destroy() noexcept;
};

// OFFSET: 0x0068B1F0
// FUNCTION: fn_47495
void CEquipmentDestroy47495::Destroy() noexcept {
  reinterpret_cast<EquipmentProperties::CEquipment*>(this)->CEquipment::~CEquipment();
}

// OFFSET: 0x0068CE10
// FUNCTION: fn_05638
__declspec(noinline) void EquipmentProperties::CEquipment::Clear() {
  this->m_properties.Clear();
}

// OFFSET: 0x0068C020
// FUNCTION: fn_05624
int EquipmentProperties::CEquipment::GetValue(const int& key) {
  if (this->m_info == nullptr) {
    return -1;
  }

  const auto found = this->m_info->values.find(key);
  return this->m_info->values.end() != found ? found->second : 0;
}

// OFFSET: 0x0068C0F0
// FUNCTION: fn_05628
__declspec(noinline) int& EquipmentProperties::CEquipment::GetId() {
  return this->m_id;
}

// OFFSET: 0x0068C140
// FUNCTION: fn_05633
__declspec(noinline) EquipmentPropertyStore& EquipmentProperties::CEquipment::GetProperties() {
  return this->m_properties;
}

// OFFSET: 0x0068C100
// FUNCTION: fn_05629
int EquipmentProperties::CEquipmentAttachable::GetType() {
  if (this->m_owner == nullptr) {
    return 0;
  }
  return this->m_owner->GetType();
}

// OFFSET: 0x0068C110
// FUNCTION: fn_05630
int EquipmentProperties::CEquipmentCombiitem::GetType() {
  return 0;
}

// OFFSET: 0x0068C120
// FUNCTION: fn_05631
int EquipmentProperties::CEquipmentExpansion::GetType() {
  return 0;
}

// OFFSET: 0x0068C130
// FUNCTION: fn_05632
int EquipmentProperties::CEquipmentWearable::GetType() {
  return this->m_type;
}

// OFFSET: 0x0068C010
// FUNCTION: fn_05623
__declspec(noinline) std::vector<EquipmentProperties::CEquipmentAttachable>& EquipmentProperties::CEquipmentWearable::GetAttachables() {
  return this->m_attachables;
}

// OFFSET: 0x0068C080
// FUNCTION: fn_05625
EquipmentProperties::CEquipment* EquipmentProperties::CEquipmentAttachable::GetOwner() {
  return this->m_owner;
}

// OFFSET: 0x0068C0E0
// FUNCTION: fn_05627
bool EquipmentProperties::CEquipmentWearable::IsActive() {
  return this->m_active;
}

// OFFSET: 0x0068C090
// FUNCTION: fn_05626
std::string_view EquipmentProperties::CEquipmentExpansion::GetSuffix() {
  switch (this->m_kind) {
  case EQUIP_EXPANSION_PET:
    return "(P)";
  case EQUIP_EXPANSION_RUNE:
    return "(R)";
  default:
    return "";
  }
}

// OFFSET: 0x0068CEF0
// FUNCTION: fn_05642
__declspec(noinline) bool EquipmentProperties::CEquipment::IsPretend() {
  if (this->m_pretend == true) {
    this->Load(false);
  }
  return this->m_pretend;
}

// OFFSET: 0x0068BAD0
// FUNCTION: fn_05620
void EquipmentProperties::CEquipment::AddProperty(const std::string& name, const char* op, const int& index, const int& value, const int& key) {
  const std::uint64_t nameKey = HashName(name.c_str());

  EquipmentPropertyDefinition* definition = CEquipmentPropertiesMgr::GetInstance()->FindDefinition(nameKey);
  if (definition == nullptr) {
    volatile const bool hasPair = CEquipmentPropertiesMgr::GetInstance()->HasFunctionPair(nameKey);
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

// OFFSET: 0x0068BDB0
// FUNCTION: fn_05621
bool EquipmentProperties::CEquipmentWearable::UpdateActive() {
  SessionShop* shop = g_session.FindShop(g_session.FindShopId(""));
  if (shop == nullptr) {
    const bool changed = this->m_active != true;
    this->m_active = true;
    return changed;
  }

  if (shop->items.size() < 1) {
    const bool changed = this->m_active != true;
    this->m_active = true;
    return changed;
  }

  const bool active = shop->items[0].end() != shop->items[0].find(this->m_id);
  const bool changed = this->m_active != active;
  this->m_active = active;
  return changed;
}

// OFFSET: 0x0068BEA0
// FUNCTION: fn_05622
void EquipmentProperties::CEquipment::CallOnStartEquip(lua_State* state) {
  lua_getfield(state, -1, "OnStartEquip");
  if (lua_type(state, -1) == LUA_TFUNCTION) {
    if (lua_pcall(state, 0, 0, 0) != 0) {
      std::string message = lua_tolstring(state, -1, nullptr);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message.c_str()), 0xFF, 0, 0, 0);
      lua_settop(state, -2);
    }
  } else {
    lua_settop(state, -2);
  }
}

// OFFSET: 0x0068C170
// FUNCTION: fn_05634
void EquipmentProperties::CEquipmentAttachable::Load(bool force) {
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
      this->CallOnStartEquip(state);
      lua_getfield(state, -1, "OnStartPretendEquip");
      this->m_owner->m_pretend |= lua_type(state, -1) == LUA_TBOOLEAN;
      lua_settop(state, -2);
    }
    lua_settop(state, -2);
  }
  lua_settop(state, -2);
}

// OFFSET: 0x0068C2B0
// FUNCTION: fn_05635
void EquipmentProperties::CEquipmentCombiitem::Load(bool force) {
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
  lua_getfield(state, LUA_GLOBALSINDEX, "Combiitem");
  if (lua_type(state, -1) == LUA_TTABLE) {
    lua_pushinteger(state, this->m_id);
    lua_gettable(state, 1);
    if (lua_type(state, -1) == LUA_TTABLE) {
      this->CallOnStartEquip(state);
      lua_getfield(state, -1, "OnStartPretendEquip");
      this->m_pretend = lua_type(state, -1) == LUA_TBOOLEAN;
      lua_settop(state, -2);
    }
    lua_settop(state, -2);
  }
  lua_settop(state, -2);

  this->m_properties.RemoveDuplicateNames();
  if (force == true) {
    this->NotifyProperties(g_equipmentApplyColor, false, "(C)");
  }
}

// OFFSET: 0x0068C420
// FUNCTION: fn_05636
void EquipmentProperties::CEquipmentExpansion::Load(bool force) {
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
      this->CallOnStartEquip(state);
    }
    lua_settop(state, -2);
  }
  lua_settop(state, -2);

  this->m_properties.RemoveDuplicateNames();
  if (force == true) {
    this->NotifyProperties(g_equipmentApplyColor, false, this->GetSuffix());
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
        if (equipped.identity[1] > 0) {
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

// OFFSET: 0x0068CE20
// FUNCTION: fn_05639
void EquipmentProperties::CEquipmentCombiitem::Clear() {
  this->NotifyProperties(g_equipmentClearColor, true, "(C)");
  this->m_properties.Clear();
}

// OFFSET: 0x0068CE50
// FUNCTION: fn_05640
void EquipmentProperties::CEquipmentExpansion::Clear() {
  this->NotifyProperties(g_equipmentClearColor, true, this->GetSuffix());
  this->m_properties.Clear();
}

// OFFSET: 0x0068CEA0
// FUNCTION: fn_05641
void EquipmentProperties::CEquipmentWearable::Clear() {
  if (this->m_active == true) {
    this->NotifyProperties(g_equipmentClearColor, true, "");
  }
  for (CEquipmentAttachable& attachable : this->m_attachables) {
    attachable.Clear();
  }
  this->m_properties.Clear();
}

// OFFSET: 0x0068CF10
// FUNCTION: fn_05643
void EquipmentProperties::CEquipment::NotifyProperties(const COLORREF& color, bool negative, std::string_view suffix) {
  for (const auto& group : std::as_const(this->m_properties.GetProperties())) {
    for (const auto& entry : group.second) {
      std::vector<std::string> lines = Split(entry.second->Describe(true, negative), "\n");
      for (std::string& line : lines) {
        ReplaceAll(line, "#", " ");
        RemoveAll(line, "{~}");
        if (line.size() > 0) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(fmt::format("{0}{1}", suffix, line).c_str()), color, 0x18, 0, 0);
        }
      }
    }
  }
}

// OFFSET: 0x0068A420
// FUNCTION: fn_05604
EquipmentProperties::CEquipmentWearable::CEquipmentWearable(const ITEM_INFO* item) : CEquipment(), m_active(true) {
  this->m_id = std::atoi(item->itemId.c_str());
  this->m_type = item->identity[3];
  this->m_info = CEquipmentPropertiesMgr::GetInstance()->FindEquipmentInfo(this->m_id);
  const EquipSlots slots = g_session.GetEquipSlots(this->m_type);
  this->inventoryIndex = std::get<0>(slots);

  for (int index = 0; index < 4; ++index) {
    int card;
    std::memcpy(&card, &item->cards[index], sizeof(card));
    if (card != 0) {
      const CEquipmentAttachable attachable(card, index, this);
      this->m_attachables.push_back(attachable);
    }
  }

  enum RandomOptionId : int {
    ATTR_TOLERACE_NOTHING = 25,
    ATTR_TOLERACE_ALLBUTNOTHING = 35,
  };

  for (int index = 0; index < 5; ++index) {
    const ItemOptionRecord& option = item->options[index];
    const int optionId = option.id;
    EquipmentPropertyDefinition* definition = CEquipmentPropertiesMgr::GetInstance()->FindRandomOptionDefinition(optionId);
    if (definition == nullptr || definition->functions.front().compare("SetWeaponAttr") == 0) {
      continue;
    }

    int multiplier = 1;
    const auto found = definition->formatOptions.find(2);
    if (found != definition->formatOptions.end()) {
      multiplier = found->second;
    }
    if (definition->IsTwoDimensional() == true) {
      CEquipmentProperties2Dim* property = new CEquipmentProperties2Dim(definition);
      property->SetValue(option.parameter, option.value * multiplier, -1);
      this->m_children.push_back(property);
    } else if (definition->mode == EQUIP_PROPERTY_ONE) {
      this->m_children.push_back(new CEquipmentProperties(definition));
    } else {
      CEquipmentProperties1Dim* property = new CEquipmentProperties1Dim(definition);
      property->SetValue(option.value * multiplier, -1);
      this->m_children.push_back(property);
      if (optionId == ATTR_TOLERACE_ALLBUTNOTHING) {
        definition = CEquipmentPropertiesMgr::GetInstance()->FindRandomOptionDefinition(ATTR_TOLERACE_NOTHING);
        if (definition != nullptr) {
          CEquipmentProperties1Dim* additional = new CEquipmentProperties1Dim(definition);
          additional->SetValue(-option.value, -1);
          this->m_children.push_back(additional);
        }
      }
    }
  }
}
