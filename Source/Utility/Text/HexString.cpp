#include "Utility/Text/HexString.h"

#include <cstring>

// OFFSET: 0x00AF9F80
// FUNCTION: fn_18285
int ParseHexString(const char* text) {
  constexpr int prefixLength = 2;
  constexpr int bitsPerHexDigit = 4;
  constexpr int firstLetterDigitValue = 10;
  unsigned int value = 0;
  int index = static_cast<int>(std::strlen(text)) - 1;
  if (index >= prefixLength) {
    int shift = 0;
    for (; index >= prefixLength; --index) {
      const int digit = text[index];
      switch (digit) {
      case '0':
      case '1':
      case '2':
      case '3':
      case '4':
      case '5':
      case '6':
      case '7':
      case '8':
      case '9':
        value += (digit - '0') << shift;
        break;
      case 'A':
      case 'B':
      case 'C':
      case 'D':
      case 'E':
      case 'F':
        value += (digit - 'A' + firstLetterDigitValue) << shift;
        break;
      case 'a':
      case 'b':
      case 'c':
      case 'd':
      case 'e':
      case 'f':
        value += (digit - 'a' + firstLetterDigitValue) << shift;
        break;
      }
      shift += bitsPerHexDigit;
    }
  }
  return value;
}

// OFFSET: 0x00AF83B0
// FUNCTION: fn_51578
std::string FormatHexString(std::span<const std::uint8_t> data, bool uppercase) {
  const char lowerDigits[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f', '\0'};
  const char upperDigits[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F', '\0'};
  const char* digits = uppercase ? upperDigits : lowerDigits;

  std::string text;
  text.reserve(data.size() * 2);
  for (unsigned int index = 0; index < data.size(); ++index) {
    text += digits[data[index] >> 4];
    text += digits[data[index] & 0xF];
  }

  return text;
}
