#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_NAMEVALIDATOR_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_NAMEVALIDATOR_H

#include <cstddef>
#include <string>

class NameValidator {
public:
  bool IsDigit(unsigned char character);
  bool IsLatin(unsigned char character);
  bool IsCyrillic(unsigned char character);
  bool IsSpace(unsigned char character);
  bool IsLatinName(std::string name);
  bool IsCyrillicName(std::string name);

  /* 0000 */ std::size_t minLength;
  /* 0004 */ std::size_t maxLength;
};

#endif
