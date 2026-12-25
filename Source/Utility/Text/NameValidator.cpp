#include "Utility/Text/NameValidator.h"

// OFFSET: 0x00BA7BD0
// FUNCTION: fn_19714
NameValidator::NameValidator(std::size_t minLength, std::size_t maxLength) : minLength(minLength), maxLength(maxLength) {
}

// OFFSET: 0x00BA7BF0
// FUNCTION: fn_19715
NameValidator::~NameValidator() {
}

// OFFSET: 0x00BA7C00
// FUNCTION: fn_52231
bool NameValidator::IsDigit(unsigned char character) {
  return character >= '0' && character <= '9';
}

// OFFSET: 0x00BA7C20
// FUNCTION: fn_52232
bool NameValidator::IsLatin(unsigned char character) {
  return (character >= 'A' && character <= 'Z') || (character >= 'a' && character <= 'z');
}

// OFFSET: 0x00BA7C40
// FUNCTION: fn_52235
bool NameValidator::IsCyrillic(unsigned char character) {
  return character >= 0xC0 || character == 0xA8 || character == 0xB8;
}

// OFFSET: 0x00BA7C60
// FUNCTION: fn_52237
bool NameValidator::IsSpace(unsigned char character) {
  return character == ' ';
}

// OFFSET: 0x00BA7C70
// FUNCTION: fn_52239
bool NameValidator::IsLatinName(std::string name) {
  for (std::string::iterator it = name.begin(); it != name.end(); ++it) {
    if (!this->IsLatin(*it) && !this->IsDigit(*it)) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00BA7D10
// FUNCTION: fn_52241
bool NameValidator::IsCyrillicName(std::string name) {
  for (std::string::iterator it = name.begin(); it != name.end(); ++it) {
    if (!this->IsCyrillic(*it) && !this->IsDigit(*it)) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00BA7DA0
// FUNCTION: fn_52337
bool NameValidator::HasSpace(std::string name) {
  for (std::string::iterator it = name.begin(); it != name.end(); ++it) {
    if (this->IsSpace(*it)) {
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00BA7E20
// FUNCTION: fn_52338
int NameValidator::Validate(std::string name) {
  if (name.empty()) {
    return NAME_EMPTY;
  }
  if (this->maxLength <= name.size()) {
    return NAME_TOO_LONG;
  }
  if (this->HasSpace(name)) {
    return NAME_HAS_SPACE;
  }
  if (this->IsLatinName(name)) {
    return NAME_LATIN;
  }
  if (this->IsCyrillicName(name)) {
    return NAME_CYRILLIC;
  }
  return NAME_MIXED_CHARACTERS;
}
