#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_NAMEVALIDATOR_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_NAMEVALIDATOR_H

#include <cstddef>
#include <string>

enum NameValidationResult : int {
  NAME_HAS_SPACE = -64,
  NAME_MIXED_CHARACTERS = -32,
  NAME_TOO_LONG = -8,
  NAME_EMPTY = -2,
  NAME_LATIN = 2,
  NAME_CYRILLIC = 4,
};

class NameValidator {
public:
  NameValidator(std::size_t minLength, std::size_t maxLength);
  ~NameValidator();

  bool IsDigit(unsigned char character);
  bool IsLatin(unsigned char character);
  bool IsCyrillic(unsigned char character);
  bool IsSpace(unsigned char character);
  bool IsLatinName(std::string name);
  bool IsCyrillicName(std::string name);
  bool HasSpace(std::string name);
  int Validate(std::string name);

  /* 0000 */ std::size_t minLength;
  /* 0004 */ std::size_t maxLength;
};

#endif
