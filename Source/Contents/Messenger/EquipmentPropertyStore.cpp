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

template <>
constexpr std::_Alloc_construct_ptr<std::allocator<
// OFFSET: 0x0068AB10
// FUNCTION: fn_49444
  std::_Tree_node<std::pair<const unsigned int, std::map<unsigned int, EquipmentProperties::CEquipmentProperties*>>, void*>>>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}

template <>
inline std::_Tree_temp_node<std::allocator<
// OFFSET: 0x00696390
// FUNCTION: fn_49225
  std::_Tree_node<std::pair<const unsigned int, std::map<unsigned int, EquipmentProperties::CEquipmentProperties*>>, void*>>>::~_Tree_temp_node() {
  if (this->_Ptr) {
    std::_Destroy_in_place(this->_Ptr->_Left);
    std::_Destroy_in_place(this->_Ptr->_Parent);
    std::_Destroy_in_place(this->_Ptr->_Right);
    _Alnode_traits::destroy(this->_Al, std::addressof(this->_Ptr->_Myval));
  }
}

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
