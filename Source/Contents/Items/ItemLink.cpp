#include "Contents/Items/ItemDescriptionCopy.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemType.h"
#include "Network/TextEncoding.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Navigation/NavigationLink.h"

// OFFSET: 0x0087A700
// FUNCTION: fn_11236
int UIChatHisBox::DecodeLinkNumber(std::string text) {
  char digits[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int result = 0;
  const int size = static_cast<int>(text.size()) + 1;
  char* buffer = new char[size];
  strcpy_s(buffer, size, text.c_str());
  const int length = size - 1;

  for (int index = 0; index < length; ++index) {
    for (int digit = 0; digit < 62; ++digit) {
      if (digits[digit] == buffer[index]) {
        int place = 1;

        for (int exponent = 1; exponent < length - index; ++exponent) {
          place *= 62;
        }

        result += place * digit;
        break;
      }
    }
  }

  if (buffer) {
    delete[] buffer;
  }

  return result;
}

// OFFSET: 0x00893AE0
// FUNCTION: fn_11507
int UIChatHisBox::DecodeCards(std::vector<std::int32_t>& fields, const char* text, int& position, const char& delimiter, const int& length, int field) {
  std::string value("");
  int count = 1;
  std::vector<int> cards;
  bool done = false;

  while (++position < length + 1) {
    const char byte = text[position];

    if (byte >= '0') {
      value.push_back(byte);
      continue;
    } else if (delimiter == byte) {
      ++count;
      cards.push_back(this->DecodeLinkNumber(value));
      value = "";
      continue;
    } else {
      --position;
      cards.push_back(this->DecodeLinkNumber(value));
      fields[field] = count;

      for (unsigned int index = 0; index < cards.size(); ++index) {
        fields[field + 1 + index] = cards[index];
      }

      done = true;
    }
    if (done) {
      break;
    }
  }

  return count;
}

// OFFSET: 0x00893720
// FUNCTION: fn_11506
void UIChatHisBox::DecodeOptions(std::vector<int>& options, const char* text, int& position, const int& length, const char& separator,
                                 const char& recordSeparator) {
  std::string value("");

  for (++position; position < length + 1; ++position) {
    const char byte = text[position];

    if (byte >= '0') {
      value += byte;
    } else if (separator == byte || recordSeparator == byte) {
      options.push_back(this->DecodeLinkNumber(value));
      value.clear();
    } else {
      --position;
      options.push_back(this->DecodeLinkNumber(value));
      break;
    }
  }
}

// OFFSET: 0x0087A810
// FUNCTION: fn_11237
std::string UIItemTagCtrl::ItemLinkNumberText(int value) {
  char digits[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int base = 62;
  int number = value;
  std::vector<char> reversed;

  do {
    reversed.push_back(digits[number % base]);
    number /= base;
  } while (number >= base);

  reversed.push_back(digits[number]);
  std::string text = "";
  for (std::size_t index = 0; index < reversed.size(); ++index) {
    text += reversed[reversed.size() - 1 - index];
  }

  return text;
}

// OFFSET: 0x0087F7D0
// FUNCTION: fn_11274
void UIChatHisBox::DecodeItemLinkFields(const std::string& text, std::vector<std::int32_t>& fields) {
  char delimiters[] = "!#$%&'()*+,-/";
  const int size = static_cast<int>(text.size()) + 1;

  if (size < 6) {
    return;
  }

  char* buffer = new char[size];
  strcpy_s(buffer, size, text.c_str());
  std::string value("");
  int optionCount = 0;
  std::vector<int> options;
  int cardCount = 0;
  fields.resize(260);
  fields[6] = -1;

  value += buffer[0];
  value += buffer[1];
  value += buffer[2];
  value += buffer[3];
  value += buffer[4];

  fields[0] = this->DecodeLinkNumber(value);
  value.clear();
  value += buffer[5];
  fields[1] = this->DecodeLinkNumber(value);
  value.clear();
  int field = 2;

  for (int position = 6; position < text.size() + 1; ++position) {
    if (buffer[position] >= '0') {
      value += buffer[position];
      continue;
    }

    for (unsigned int delimiter = 0; delimiter < sizeof(delimiters); ++delimiter) {
      bool isMismatch = delimiters[delimiter] != buffer[position];
      if (isMismatch) {
        continue;
      }

      switch (delimiter) {
      case 7:
        if (!value.empty()) {
          fields[field] = this->DecodeLinkNumber(value);
        }

        cardCount = this->DecodeCards(fields, buffer, position, delimiters[7], static_cast<int>(text.size()), 6);
        break;
      case 9:
        ++optionCount;

        if (!value.empty()) {
          fields[field] = this->DecodeLinkNumber(value);
        }

        this->DecodeOptions(options, buffer, position, static_cast<int>(text.size()), delimiters[10], delimiters[11]);
        break;
      default:
        if (!value.empty()) {
          fields[field] = this->DecodeLinkNumber(value);
        }

        break;
      }

      value.clear();
      field = delimiter;
      break;
    }
  }

  if (optionCount != 0) {
    fields[cardCount + 8] = optionCount;

    for (std::size_t index = 0; index < options.size(); ++index) {
      fields[cardCount + 9 + index] = options[index];
    }
  }

  delete[] buffer;
}

// OFFSET: 0x008933E0
// FUNCTION: fn_11505
bool UIChatHisBox::ItemFromLinkFields(const std::vector<std::int32_t>& fields, ITEM_INFO& item) {
  if (fields.empty()) {
    return false;
  }

  ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(fields[2]));
  item.SetName(description.identifiedName);
  std::string name = description.identifiedName;
  LowercaseText(name);

  if (name.find("unknown item") != std::string::npos) {
    return false;
  }

  item.location = fields[0];
  item.SetItemId(fields[2]);

  if (fields[1] != 0) {
    item.itemType = TYPE_ARMOR;
  }

  item.refiningLevel = fields[3];
  item.sprite = fields[4];
  item.grade = static_cast<std::int16_t>(fields[5]);
  int cardCount = 0;

  if (fields.size() > 6) {
    cardCount = fields[6];

    for (int card = 1; card < cardCount + 1; ++card) {
      const int index = card - 1;
      item.SetCard(fields[6 + card], index);
    }
  }

  if (static_cast<unsigned int>(cardCount + 8) < fields.size()) {
    const int optionCount = fields[cardCount + 8];
    item.optionCount = optionCount;

    for (int option = 1; option < optionCount + 1; ++option) {
      ItemOptionRecord value;
      value.id = static_cast<std::int16_t>(fields[cardCount + 9 + (option - 1) * 3]);
      const auto parameter = static_cast<unsigned char>(fields[cardCount + 10 + (option - 1) * 3]);
      value.value = static_cast<std::int16_t>(fields[cardCount + 11 + (option - 1) * 3]);
      value.parameter = parameter;
      item.SetOption(value, option - 1);
    }
  }

  item.identified = 1;
  return true;
}

// INLINED
int LinkedItemId(const std::string& text) {
  return g_navigationLinkParser->GetLinkedItemId(text);
}

// OFFSET: 0x008345F0
// FUNCTION: fn_10416
int CTagMgr::GetLinkedItemId(const std::string& text) {
  char delimiters[] = "!#$%&'()*+,-/";
  const std::size_t size = text.size() + 1;
  char* buffer = new char[size];
  strcpy_s(buffer, size, text.c_str());
  std::string value("");

  for (std::size_t position = 6; position < text.size() + 1; ++position) {
    if (buffer[position] >= '0') {
      value += buffer[position];
      continue;
    }

    for (unsigned int delimiter = 0; delimiter < sizeof(delimiters); ++delimiter) {
      if (delimiters[delimiter] == buffer[position] && !value.empty()) {
        return this->DecodeNavigationNumber(value);
      }
    }
  }

  if (buffer) {
    delete[] buffer;
  }

  return -1;
}

// OFFSET: 0x006D8810
// FUNCTION: fn_06597
bool ITEM_INFO::IsEquipment() const {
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

// OFFSET: 0x006D8980
// FUNCTION: fn_06602
bool IsNumericText(const char* text) {
  for (unsigned index = 0; index < std::strlen(text); ++index) {
    if (!g_digitCharacters[static_cast<unsigned char>(text[index])]) {
      return false;
    }
  }

  return true;
}
