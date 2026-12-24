#include "Client/Replay/Replay.h"
#include "Contents/Items/ItemId.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "UI/Text/UITextViewer.h"

#include <cstdlib>
#include <cstring>
#include <vector>
#include "Resource/MSGSTRINGID.h"

template <>
// OFFSET: 0x006D4B60
// FUNCTION: fn_49399
inline std::map<int, std::vector<const char*>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

static_assert(sizeof(ReplayTaggedRecordHeader) == 6);

// OFFSET: 0x0042BBC0
// FUNCTION: fn_49041
// GLOBAL: gl_24725
std::map<int, ItemMoveInfo> g_itemMoveInfo;

// OFFSET: 0x0042BC20
// FUNCTION: fn_49042
// GLOBAL: gl_24726
std::map<int, std::vector<const char*>> g_metalProcessItems;

// OFFSET: 0x0042BB00
// FUNCTION: fn_49040
// GLOBAL: gl_24675
std::map<int, ItemCardName> g_itemCardNames;

// OFFSET: 0x0042BAA0
// FUNCTION: fn_49039
// GLOBAL: gl_24727
std::map<int, std::vector<const char*>> g_bookItemNames;

// GLOBAL: gl_26037
const char g_emptyItemName[] = " ";

// OFFSET: 0x006D8810
// FUNCTION: fn_06597
__declspec(noinline) bool ITEM_INFO::IsEquipment() const {
  switch (this->itemType) {
  case TYPE_ARMOR:
  case TYPE_WEAPON:
  case TYPE_BOW:
  case TYPE_BOTHHAND:
  case TYPE_ARMORTM:
  case TYPE_ARMORTB:
  case TYPE_ARMORMB:
  case TYPE_ARMORTMB:
  case TYPE_GUN:
  case TYPE_UNKNOWN_21:
    return true;
  default:
    return false;
  }
}

namespace {
  // GLOBAL: gl_25966
  const char* const s_unknownItemName = "Unknown Item";

  // INLINED
  int CardId(const ITEM_INFO& item, int index) {
    int id;
    std::memcpy(&id, &item.cards[index], sizeof(id));
    return id;
  }

  // INLINED
  ItemCardName MakeEmptyItemCardName() {
    return ItemCardName{nullptr, nullptr, nullptr};
  }

  // INLINED
  static bool IsDecimalText(const char* text) {
    for (unsigned index = 0; index < std::strlen(text); ++index) {
      if (!g_digitCharacters[static_cast<unsigned char>(text[index])]) {
        return false;
      }
    }

    return true;
  }
}

// OFFSET: 0x006D95D0
// FUNCTION: fn_52149
__forceinline int ITEM_INFO::WriteText(char* output, int& capacity, const char* text, unsigned char consume) const {
  const int error = strncpy_s(output, capacity, text, _TRUNCATE);
  if (error != 0 && error != 80) {
    return 0;
  }

  const int written = !output ? 0 : static_cast<int>(strnlen(output, capacity));
  if (consume) {
    capacity -= written;
  }
  return written;
}

// OFFSET: 0x006D5810
// FUNCTION: fn_06578
int ITEM_INFO::GetIdDisplayName(char* output, int& capacity, unsigned char consume) const {
  const int id = std::atoi(this->itemId.c_str());
  const ITEM_DESC& desc = FindItemDescription(id, g_itemDescriptions);
  if (desc.identifiedName) {
    return this->WriteText(output, capacity, desc.identifiedName, consume);
  }
  return this->WriteText(output, capacity, " ", consume);
}

// OFFSET: 0x006D89D0
// FUNCTION: fn_06603
bool ITEM_INFO::IsApprenticeItem() const {
  const int id = std::atoi(this->itemId.c_str());
  if (id >= 9001 && id < 9500) {
    return true;
  }
  if (id >= 10000 && id < 11000) {
    return true;
  }
  return false;
}

// OFFSET: 0x006D77E0
// FUNCTION: fn_06595
bool ITEM_INFO::HasCards() const {
  const bool first = g_itemCardNames.find(CardId(*this, 0)) != g_itemCardNames.end();

  if (this->IsApprenticeItem() || CardId(*this, 0) == 254 || CardId(*this, 0) == 255 || this->IsEquipment() != true) {
    return first;
  }

  return first || IsItemCard(CardId(*this, 1)) || IsItemCard(CardId(*this, 2)) || IsItemCard(CardId(*this, 3));
}

// OFFSET: 0x006D5780
// FUNCTION: fn_06577
__declspec(noinline) int ITEM_INFO::Grade(char* output, int& capacity, unsigned char consume) const {
  char grade[2] = {};
  if (1 == this->grade) {
    grade[0] = 'D';
  } else if (2 == this->grade) {
    grade[0] = 'C';
  } else if (3 == this->grade) {
    grade[0] = 'B';
  } else if (4 == this->grade) {
    grade[0] = 'A';
  }

  const int bytes = StringFormat(output, capacity, _TRUNCATE, "[%s] ", grade);
  if (bytes > 0) {
    if (consume) {
      capacity -= bytes;
    }
    return bytes;
  }

  return 0;
}

// OFFSET: 0x006D6C10
// FUNCTION: fn_06585
int ITEM_INFO::Creator(char* output, int& capacity, unsigned char consume) const {
  std::string name = LookupPlayerName(static_cast<unsigned>(CardId(*this, 2)) + (static_cast<unsigned>(CardId(*this, 3)) << 16));

  if (name.empty()) {
    name = LookupMessage(MSI_NAMELESS_USER);
  }

  return this->WriteText(output, capacity, name.c_str(), consume);
}

// OFFSET: 0x006D6F50
// FUNCTION: fn_06588
__declspec(noinline) int ITEM_INFO::Prefixes(char* output, int& capacity, unsigned char consume) const {
  char* cursor = output;
  int ids[4] = {CardId(*this, 0), CardId(*this, 1), CardId(*this, 2), CardId(*this, 3)};
  int remaining = capacity;

  for (int index = 0; index < 4; ++index) {
    if (ids[index] <= 0) {
      continue;
    }

    const char* prefix = FindItemCardName(ids[index], g_itemCardNames).prefix;
    if (!prefix || !*prefix) {
      continue;
    }

    int count = 1;

    for (int next = index + 1; next < 4; ++next) {
      if (ids[next] == ids[index]) {
        ids[next] = 0;
        ++count;
      }
    }

    int bytes = 0;
    switch (count) {
    case 2:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", LookupMessage(MSI_DOUBLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 3:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", LookupMessage(MSI_TRIPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 4:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", LookupMessage(MSI_QUADROPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    }

    bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", FindItemCardName(ids[index], g_itemCardNames).prefix);
    if (bytes > 0) {
      cursor += bytes;
      remaining -= bytes;
    }
  }

  const int bytes = static_cast<int>(cursor - output);
  if (consume) {
    capacity -= bytes;
  }

  return bytes;
}

// OFFSET: 0x006D6DB0
// FUNCTION: fn_06587
int ITEM_INFO::Suffixes(char* output, int& capacity, unsigned char consume) const {
  char* cursor = output;
  int ids[4] = {CardId(*this, 0), CardId(*this, 1), CardId(*this, 2), CardId(*this, 3)};
  int remaining = capacity;

  for (int index = 0; index < 4; ++index) {
    if (ids[index] <= 0) {
      continue;
    }

    const char* suffix = FindItemCardName(ids[index], g_itemCardNames).suffix;
    if (!suffix || !*suffix) {
      continue;
    }

    int count = 1;

    for (int next = index + 1; next < 4; ++next) {
      if (ids[next] == ids[index]) {
        ids[next] = 0;
        ++count;
      }
    }

    int bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", FindItemCardName(ids[index], g_itemCardNames).suffix);
    if (bytes > 0) {
      cursor += bytes;
      remaining -= bytes;
    }

    switch (count) {
    case 2:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", LookupMessage(MSI_DOUBLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 3:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", LookupMessage(MSI_TRIPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 4:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", LookupMessage(MSI_QUADROPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    }
  }

  const int bytes = static_cast<int>(cursor - output);
  if (consume) {
    capacity -= bytes;
  }

  return bytes;
}

// OFFSET: 0x006D76E0
// FUNCTION: fn_06593
int ITEM_INFO::Slots(char* output, int& capacity, unsigned char consume) const {
  const int id = std::atoi(this->itemId.c_str());
  const int slots = FindItemDescription(id, g_itemDescriptions).slots;
  if (slots == 0) {
    return 0;
  }

  const int bytes = StringFormat(output, capacity, _TRUNCATE, " [%d]", slots);
  if (bytes > 0) {
    if (consume) {
      capacity -= bytes;
    }

    return bytes;
  }

  return 0;
}

namespace {
  // INLINED
  __forceinline int IdentifiedName(const ITEM_INFO& item, char* output, int& capacity, unsigned char consume) {
    const int id = std::atoi(item.itemId.c_str());
    const char* name = FindItemDescription(id, g_itemDescriptions).identifiedName;
    if (name) {
      return item.WriteText(output, capacity, name, consume);
    }
    return item.WriteText(output, capacity, g_emptyItemName, consume);
  }
}

namespace {
  // INLINED
  __forceinline void AppendText(std::string& result, const char* text) {
    result.append(text, std::strlen(text));
  }
}

// OFFSET: 0x006D59A0
// FUNCTION: fn_06581
std::string ITEM_INFO::DisplayName(unsigned char detailed) const {
  char text[128] = {};
  int capacity = 128;
  std::string result;
  result.reserve(150);

  if (this->identified == 1) {
    if (this->IsApprenticeItem() && CardId(*this, 3) == 1) {
      AppendText(result, this->Apprentice(text, capacity, 0) <= 0 ? "" : text);
      AppendText(result, IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text);
    } else if (CardId(*this, 0) == 254 && CardId(*this, 1) == 0) {
      if (this->refiningLevel > 0) {
        AppendText(result, this->Refine(text, capacity, 0) <= 0 ? "" : text);
      }

      if (0 < this->grade) {
        AppendText(result, this->Grade(text, capacity, 0) > 0 ? text : "");
      }

      if (g_serviceType != ServiceBrazil && g_serviceType != ServiceRussia) {
        result += this->Creator(text, capacity, 0) > 0 ? text : "";
        result += this->Element(text, capacity, 0) <= 0 ? "" : text;
        result += IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text;
      } else {
        AppendText(result, IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text);
        AppendText(result, this->Element(text, capacity, 0) <= 0 ? "" : text);
        AppendText(result, this->Creator(text, capacity, 0) > 0 ? text : "");
      }
    } else {
      bool equipment = true;
      switch (this->itemType) {
      case TYPE_ARMOR:
      case TYPE_WEAPON:
      case TYPE_BOW:
      case TYPE_BOTHHAND:
      case TYPE_ARMORTM:
      case TYPE_ARMORTB:
      case TYPE_ARMORMB:
      case TYPE_ARMORTMB:
      case TYPE_GUN:
      case TYPE_UNKNOWN_21:
        break;
      default:
        equipment = false;
        break;
      }
      if (!equipment && detailed == 0) {
        AppendText(result, IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text);
      } else {
        if (this->refiningLevel > 0) {
          AppendText(result, this->Refine(text, capacity, 0) <= 0 ? "" : text);
        }

        if (0 < this->grade) {
          AppendText(result, this->Grade(text, capacity, 0) > 0 ? text : "");
        }

        if (this->HasCards() == true) {
          AppendText(result, this->Prefixes(text, capacity, 0) > 0 ? text : "");
          AppendText(result, IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text);
          AppendText(result, this->Suffixes(text, capacity, 0) > 0 ? text : "");
          AppendText(result, this->Slots(text, capacity, 0) <= 0 ? "" : text);
        } else if (CardId(*this, 0) != 254 && CardId(*this, 0) != 255) {
          AppendText(result, IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text);
          AppendText(result, this->Slots(text, capacity, 0) > 0 ? text : "");
        } else {
          if (g_serviceType == ServiceBrazil) {
            result += IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text;
            result += this->Element(text, capacity, 0) <= 0 ? "" : text;
            result += this->Star(text, capacity, 0) <= 0 ? "" : text;
            result += this->Creator(text, capacity, 0) > 0 ? text : "";
            goto finished;
          }
          if (g_serviceType == ServiceRussia) {
            result += this->Star(text, capacity, 0) <= 0 ? "" : text;
            result += IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text;
            result += this->Element(text, capacity, 0) <= 0 ? "" : text;
            result += this->Creator(text, capacity, 0) > 0 ? text : "";
            goto finished;
          }
          result += this->Star(text, capacity, 0) <= 0 ? "" : text;
          result += this->Creator(text, capacity, 0) > 0 ? text : "";
          result += this->Element(text, capacity, 0) <= 0 ? "" : text;
          result += IdentifiedName(*this, text, capacity, 0) <= 0 ? "" : text;
        }
      }
    }
  } else {
    AppendText(result, this->UnidentifiedName(text, capacity, 0) <= 0 ? "" : text);
  }

finished:
  return result;
}

#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Client/Application/ErrorDialog.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "File/CommonObject.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Contents/Items/ItemInfoMgr.h"

// OFFSET: 0x0042BC80
// FUNCTION: fn_49043
// GLOBAL: gl_24730
CCommonObject g_tableStorage;

// OFFSET: 0x005E11E0
// FUNCTION: fn_03873
std::string ItemDisplayName(int id) {
  ITEM_INFO item;
  item.SetItemId(id);
  item.identified = 1;
  return item.DisplayName(0);
}

// OFFSET: 0x006D3930
// FUNCTION: fn_49011
std::vector<const char*>& FindItemDescriptionLines(int id, std::map<int, std::vector<const char*>>& values) {
  // GLOBAL: gl_24728
  static std::vector<const char*> missingLines;
  const auto entry = values.find(id);
  if (entry == values.end()) {
    return missingLines;
  }

  return entry->second;
}

// OFFSET: 0x006D69C0
// FUNCTION: fn_06582
const std::vector<const char*>& FindMetalProcessItems(int id) {
  return FindItemDescriptionLines(id, g_metalProcessItems);
}

// INLINED
static void AppendReplayRecord(std::vector<unsigned char>& records, const std::vector<unsigned char>& record) {
  records.insert(records.end(), record.begin(), record.end());
}

// OFFSET: 0x006D70E0
// FUNCTION: fn_06590
std::vector<unsigned char> ITEM_INFO::Serialize() const {
  std::vector<unsigned char> result;
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_BEGIN, nullptr, 0));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_TYPE, &this->itemType, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_INDEX, &this->itemIndex, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_LOCATION, &this->location, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_WEAR_LOCATION, &this->wearLocation, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_QUANTITY, &this->quantity, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_PRICE, &this->price, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_REAL_PRICE, &this->realPrice, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_CARDS, this->cards, 16));
  const int id = std::atoi(this->itemId.c_str());
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_ID, &id, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_DISPLAY_NAME, this->displayName.c_str(), static_cast<std::uint32_t>(this->displayName.size())));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_IDENTIFIED, &this->identified, 1));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_DAMAGED, &this->damaged, 1));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_REFINING_LEVEL, &this->refiningLevel, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_BIND_ON_EQUIP, &this->bindOnEquip, 2));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_EXPIRE_TIME, &this->expireTime, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_SPRITE, &this->sprite, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_GRADE, &this->grade, 2));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_OPTION_COUNT, &this->optionCount, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_OPTIONS, this->options, 25));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_END, nullptr, 0));
  return result;
}

// OFFSET: 0x006D8850
// FUNCTION: fn_06598
bool IsBookItem(int id) {
  return g_bookItemNames.find(id) != g_bookItemNames.end();
}

// OFFSET: 0x006D8890
// FUNCTION: fn_06599
bool IsItemCard(int id) {
  return g_itemCardNames.find(id) != g_itemCardNames.end();
}

// OFFSET: 0x006D7660
// FUNCTION: fn_06591
const char* ITEM_INFO::ResourcePath() const {
  if (this->identified == 1) {
    const int id = std::atoi(this->itemId.c_str());
    return FindItemDescription(id, g_itemDescriptions).identifiedResource;
  }

  const int id = std::atoi(this->itemId.c_str());
  return FindItemDescription(id, g_itemDescriptions).unidentifiedResource;
}

// OFFSET: 0x006D76B0
// FUNCTION: fn_06592
int ITEM_INFO::SlotCount() const {
  int id = std::atoi(this->itemId.c_str());
  return FindItemDescription(id, g_itemDescriptions).slots;
}

// OFFSET: 0x006D7740
// FUNCTION: fn_52150
const char* TextIfPositive(int count, const char* text) {
  return count > 0 ? text : "";
}

// OFFSET: 0x006D7760
// FUNCTION: fn_06594
int ITEM_INFO::UnidentifiedName(char* output, int& capacity, unsigned char consume) const {
  const int id = std::atoi(this->itemId.c_str());
  const ITEM_DESC& desc = FindItemDescription(id, g_itemDescriptions);
  if (desc.unidentifiedName) {
    return this->WriteText(output, capacity, desc.unidentifiedName, consume);
  }
  return this->WriteText(output, capacity, " ", consume);
}

// OFFSET: 0x006D3770
// FUNCTION: fn_06544
__declspec(noinline) ItemCardName& FindItemCardName(int id, std::map<int, ItemCardName>& values) {
  // GLOBAL: gl_24676
  static ItemCardName missing = MakeEmptyItemCardName();
  const auto entry = values.find(id);
  return entry == values.end() ? missing : entry->second;
}

// OFFSET: 0x006D3AE0
// FUNCTION: fn_06546
ItemCardName& EnsureItemCardName(int id, std::map<int, ItemCardName>& values) {
  const auto entry = values.find(id);
  if (entry != values.end()) {
    return entry->second;
  }

  const auto inserted = values.insert({id, ItemCardName{nullptr, nullptr, nullptr}});
  return inserted.first->second;
}

// OFFSET: 0x006D3850
// FUNCTION: fn_45456
ItemMoveInfo& FindItemMoveInfo(int id, std::map<int, ItemMoveInfo>& values) {
  // GLOBAL: gl_24789
  static ItemMoveInfo missingMoveInfo;
  const auto entry = values.find(id);
  return entry == values.end() ? missingMoveInfo : entry->second;
}

// OFFSET: 0x006D5630
// FUNCTION: fn_06574
ItemCardName& FindItemCardName(int id) {
  return FindItemCardName(id, g_itemCardNames);
}

// OFFSET: 0x006D58B0
// FUNCTION: fn_06580
ItemMoveInfo& FindItemMoveInfo(int id) {
  return FindItemMoveInfo(id, g_itemMoveInfo);
}

// OFFSET: 0x006D5150
// FUNCTION: fn_06567
void __fastcall DestroyReplayTaggedRecordHeader(ReplayTaggedRecordHeader* value) {
  value->id = 0;
  value->bytes = 0;
}

// OFFSET: 0x006D78C0
// FUNCTION: fn_06596
__declspec(noinline) void LoadItemNameTables() {
  std::vector<char*> tokens;
  g_itemDescriptions.clear();
  g_itemCardNames.clear();
  g_metalProcessItems.clear();
  g_tableStorage.Clear();
  g_bookItemNames.clear();

  if (tokens.capacity() < 20000) {
    tokens.reserve(20000);
  }

  unsigned char loaded = 0;
  const char* itemFiles[2] = {"item.txt", "eventItem.txt"};

  for (int index = 0; index < 2; ++index) {
    if (!ResourceExists(itemFiles[index], 0)) {
      continue;
    }

    g_tableStorage.LoadTokens(tokens, itemFiles[index], COMMON_OBJECT_TOKENS_HASH_OR_LINE_WITH_SENTINEL);
    std::vector<char*>::iterator cursor = tokens.begin();

    while (cursor < tokens.end()) {
      ITEM_DESC& desc = EnsureItemDescription(std::atoi(*cursor), g_itemDescriptions);
      cursor += 2;
      if (cursor >= tokens.end()) {
        ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
      }

      char* name = *cursor;
      if (name != nullptr) {
        g_session.ConvertTooltipText(name, name);
        name = *cursor;
      }
      desc.identifiedName = name;
      cursor += 2;
      if (cursor >= tokens.end()) {
        ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
      }

      while (*cursor != nullptr) {
        desc.identifiedDescription.push_back(*cursor);
        ++cursor;
      }

      ++cursor;
      if (cursor >= tokens.end()) {
        ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
      }

      if (*cursor == nullptr || std::strstr(*cursor, "idenitfied equal unidentified") != nullptr) {
        desc.unidentifiedName = desc.identifiedName;
        desc.unidentifiedDescription = desc.identifiedDescription;
        ++cursor;
      } else {
        g_session.ConvertTooltipText(*cursor, *cursor);
        desc.unidentifiedName = *cursor;
        cursor += 2;
        if (cursor >= tokens.end()) {
          ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
        }

        while (*cursor != nullptr) {
          desc.unidentifiedDescription.push_back(*cursor);
          ++cursor;
        }
      }

      ++cursor;
    }

    loaded = 1;
  }

  if (loaded == 0) {
    if (ResourceExists("EventNum2ItemDisplayNameTable.txt", 0)) {
      g_tableStorage.LoadTokens(tokens, "EventNum2ItemDisplayNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
        ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
        g_session.ConvertTooltipText(token[1], token[1]);
        desc.unidentifiedName = token[1];
      }
    }

    if (ResourceExists("EventNum2itemDescTable.txt", 0)) {
      int id = 0;
      g_tableStorage.LoadTokens(tokens, "EventNum2itemDescTable.txt", COMMON_OBJECT_TOKENS_HASH_OR_LINE);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
        char* text = *token;
        if (text == nullptr || *text == '\0') {
          continue;
        }

        if (IsDecimalText(text)) {
          id = std::atoi(text);
        } else {
          DecodeMessageRot(text);
          EnsureItemDescription(id, g_itemDescriptions).unidentifiedDescription.push_back(*token);
        }
      }
    }

    if (ResourceExists("EventIdNum2ItemDisplayNameTable.txt", 0)) {
      g_tableStorage.LoadTokens(tokens, "EventIdNum2ItemDisplayNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
        ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
        g_session.ConvertTooltipText(token[1], token[1]);
        desc.identifiedName = token[1];
      }
    }

    if (ResourceExists("EventIdNum2itemDescTable.txt", 0)) {
      int id = 0;
      g_tableStorage.LoadTokens(tokens, "EventIdNum2itemDescTable.txt", COMMON_OBJECT_TOKENS_HASH_OR_LINE);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
        char* text = *token;
        if (text == nullptr || *text == '\0') {
          continue;
        }

        if (IsDecimalText(text)) {
          id = std::atoi(text);
        } else {
          DecodeMessageRot(text);
          EnsureItemDescription(id, g_itemDescriptions).identifiedDescription.push_back(*token);
        }
      }
    }

    g_itemInfoMgr->SetItemInfo(g_itemDescriptions);
  }

  if (ResourceExists("EventNum2ItemResNameTable.txt", 0)) {
    g_tableStorage.LoadTokens(tokens, "EventNum2ItemResNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
    for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
      ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
      desc.unidentifiedResource = token[1];
    }
  }

  if (ResourceExists("EventIdNum2ItemResNameTable.txt", 0)) {
    g_tableStorage.LoadTokens(tokens, "EventIdNum2ItemResNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
    for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
      ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
      desc.identifiedResource = token[1];
    }
  }

  g_tableStorage.LoadTokens(tokens, "itemSlotTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
    ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
    desc.descriptionFlags = std::atoi(token[1]);
  }

  g_tableStorage.LoadTokens(tokens, "itemParamTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 3) {
    ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
    desc.descriptionValues.push_back(std::atoi(token[1]));
    desc.descriptionValues.push_back(std::atoi(token[2]));
  }

  g_tableStorage.LoadTokens(tokens, "CardItemNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    EnsureItemCardName(std::atoi(*token), g_itemCardNames);
  }

  g_tableStorage.LoadTokens(tokens, "Num2CardIllustNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
    ItemCardName& card = EnsureItemCardName(std::atoi(*token), g_itemCardNames);
    card.name = token[1];
  }

  g_tableStorage.LoadTokens(tokens, "CardPrefixNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
    ItemCardName& card = EnsureItemCardName(std::atoi(*token), g_itemCardNames);
    card.prefix = token[1];
  }

  g_tableStorage.LoadTokens(tokens, "CardPostfixNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    ItemCardName& card = EnsureItemCardName(std::atoi(*token), g_itemCardNames);
    card.suffix = card.prefix;
    card.prefix = "";
  }

  g_tableStorage.LoadTokens(tokens, "BookItemNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    EnsureItemDescriptionLines(std::atoi(*token), g_bookItemNames).push_back(*token);
  }

  int metalId = 0;
  g_tableStorage.LoadTokens(tokens, "MetalProcessItemList.txt", COMMON_OBJECT_TOKENS_HASH_OR_LINE);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    char* text = *token;
    if (text == nullptr || *text == '\0') {
      continue;
    }

    if (IsNumericText(text)) {
      metalId = std::atoi(text);
    } else {
      if (std::strlen(text) != 0) {
        EnsureItemDescriptionLines(metalId, g_metalProcessItems).push_back(*token);
      }
    }
  }

  ITEM_DESC& unknownItemDesc = FindItemDescription(0, g_itemDescriptions);
  unknownItemDesc.identifiedName = s_unknownItemName;
  unknownItemDesc.identifiedResource = "사과";
  unknownItemDesc.identifiedDescription.push_back(s_unknownItemName);
  unknownItemDesc.unidentifiedName = s_unknownItemName;
  unknownItemDesc.unidentifiedResource = "사과";
  unknownItemDesc.unidentifiedDescription.push_back(s_unknownItemName);
  ITEM_DESC& invalidItemDesc = FindItemDescription(-1, g_itemDescriptions);
  invalidItemDesc = unknownItemDesc;

  ItemCardName& sorry = FindItemCardName(0, g_itemCardNames);
  sorry.name = "sorry";
  sorry.prefix = "";
  sorry.suffix = "";
  ItemCardName& fallback = FindItemCardName(-1, g_itemCardNames);
  fallback = sorry;

  std::vector<int> moveInfo;
  if (LoadItemIntegerTable(moveInfo, "ItemMoveInfoV5.txt") && !moveInfo.empty()) {
    for (std::vector<int>::iterator value = moveInfo.begin(); value != moveInfo.end(); ++value) {
      ItemMoveInfo flags;
      flags.itemId = *value;
      if (*(++value) != 0) {
        flags.drop = true;
      }
      if (*(++value) != 0) {
        flags.trade = true;
      }
      if (*(++value) != 0) {
        flags.storage = true;
      }
      if (*(++value) != 0) {
        flags.cart = true;
      }
      if (*(++value) != 0) {
        flags.sellToNpc = true;
      }
      if (*(++value) != 0) {
        flags.mail = true;
      }
      if (*(++value) != 0) {
        flags.auction = true;
      }
      if (*(++value) != 0) {
        flags.guildStorage = true;
      }
      g_itemMoveInfo.insert(std::make_pair(flags.itemId, flags));
    }
  }
}

// OFFSET: 0x006D5650
// FUNCTION: fn_06575
std::uint32_t ITEM_INFO::CardColor() const {
  const std::uint32_t colors[5] = {0, 0x00ADFF2F, 0x0000BFFF, 0x00FFA500, 0x009400D3};
  if (this->HasCards() == true) {
    int count = 0;
    const int id = std::atoi(this->itemId.c_str());
    const int slots = FindItemDescription(id, g_itemDescriptions).slots;
    for (int index = 0; index < 4; ++index) {
      if (index >= slots && IsItemCard(CardId(*this, index))) {
        ++count;
      }
    }
    return colors[count];
  }

  return 0;
}

struct ForgedItemCards {
  /* 0000 */ unsigned char unknown_0000[4];
  /* 0004 */ unsigned char element;
  /* 0005 */ unsigned char star;
  /* 0006 */ unsigned char unknown_0006[10];
};

static_assert(sizeof(ForgedItemCards) == sizeof(ITEM_INFO::cards));

// OFFSET: 0x006D6AA0
// FUNCTION: fn_06583
int ITEM_INFO::Element(char* output, int& capacity, unsigned char consume) const {
  switch (reinterpret_cast<const ForgedItemCards*>(this->cards)->element) {
  case ELE_NEUTRAL: {
    const int id = std::atoi(this->itemId.c_str());
    if (id == 2634 || id == 2635) {
      return this->WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_MARRIAGERING_ITEM), consume);
    }
    return this->WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_NORMAL_ITEM), consume);
  }
  case ELE_WATER:
    return this->WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_ICE_ITEM), consume);
  case ELE_EARTH:
    return this->WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_EARTH_ITEM), consume);
  case ELE_FIRE:
    return this->WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_FIRE_ITEM), consume);
  case ELE_WIND:
    return this->WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_WIND_ITEM), consume);
  default:
    return 0;
  }
}

// OFFSET: 0x006D6B90
// FUNCTION: fn_06584
int ITEM_INFO::Star(char* output, int& capacity, unsigned char consume) const {
  switch (reinterpret_cast<const ForgedItemCards*>(this->cards)->star) {
  case 5:
    return this->WriteText(output, capacity, LookupMessage(MSI_ONE_STARPIECE), consume);
  case 10:
    return this->WriteText(output, capacity, LookupMessage(MSI_TWO_STARPIECE), consume);
  case 15:
    return this->WriteText(output, capacity, LookupMessage(MSI_THREE_STARPIECE), consume);
  default:
    return 0;
  }
}

// OFFSET: 0x006D6D00
// FUNCTION: fn_52151
int ITEM_INFO::FormatText(char* output, int& capacity, unsigned char consume, const char* format, ...) const {
  if (!output) {
    return 0;
  }

  va_list arguments;
  va_start(arguments, format);
  _vsnprintf_s(output, capacity, _TRUNCATE, format, arguments);
  va_end(arguments);

  const int written = static_cast<int>(strnlen(output, capacity));
  if (consume) {
    capacity -= written;
  }
  return written;
}

// OFFSET: 0x006D6D50
// FUNCTION: fn_06586
int ITEM_INFO::Apprentice(char* output, int& capacity, unsigned char consume) const {
  const char* text = LookupMessage(MSI_NAMED_PET);
  const int error = strncpy_s(output, capacity, text, _TRUNCATE);
  if (error != 0 && error != 80) {
    return 0;
  }

  const int written = !output ? 0 : static_cast<int>(strnlen(output, capacity));
  if (consume) {
    capacity -= written;
  }
  return written;
}

// OFFSET: 0x006D70A0
// FUNCTION: fn_06589
int ITEM_INFO::Refine(char* output, int& capacity, unsigned char consume) const {
  const int bytes = StringFormat(output, capacity, static_cast<std::size_t>(-1), "+%d ", this->refiningLevel);

  if (bytes > 0) {
    if (consume) {
      capacity -= bytes;
    }

    return bytes;
  }
  return 0;
}
