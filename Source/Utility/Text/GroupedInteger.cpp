#include "Utility/Text/GroupedInteger.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <string>
#include <string_view>

namespace {
  // OFFSET: 0x00AF8730
  // FUNCTION: fn_18263
  void GroupDigits(const char* digits, int length, char* output, int capacity) {
    int written = 0;

    if (digits[0] == '-') {
      written = 1;
      output[0] = '-';
      --length;
    }

    int phase = 3 * (length / 3) - length + 2;
    for (int index = written; digits[index] != '\0'; phase = (phase + 1) % 3) {
      if (capacity <= written) {
        break;
      }

      output[written++] = digits[index++];

      if (phase == 1) {
        if (capacity <= written) {
          break;
        }

        output[written++] = ',';
      }
    }

    output[written - 1] = '\0';
  }
}

// OFFSET: 0x00AF4E00
// FUNCTION: fn_51888
std::string FormatByteSize(std::uint64_t bytes, unsigned int precision) {
  const std::string_view units[] = {"Bytes", "KB", "MB", "GB", "TB"};
  double value = static_cast<double>(bytes);
  unsigned int unit = 0;
  while (value >= 1024.0 && unit < 4) {
    value /= 1024.0;
    ++unit;
  }

  return std::format("{:.{}f} {}", value, unit == 0 ? 0 : precision, units[unit]);
}

// OFFSET: 0x00AF5AB0
// FUNCTION: fn_51967
int ParseGroupedInteger(const char* text) {
  int value;
  const int length = static_cast<int>(std::strlen(text));
  if (length > 3) {
    std::string filtered = "";
    std::string character = "";
    for (int index = 0; index < length; ++index) {
      character = text[index];
      if (std::strcmp(character.c_str(), ",") != 0 && std::strcmp(character.c_str(), "-") != 0) {
        filtered += text[index];
      }
    }

    const int count = static_cast<int>(std::strlen(filtered.c_str()));
    std::string digits = filtered;
    if (count > 9) {
      char* buffer = new char[count];
      std::strcpy(buffer, digits.c_str());
      digits.clear();
      for (int index = 0; index < 9; ++index) {
        digits += buffer[index];
      }
    }

    value = std::atoi(digits.c_str());
  } else {
    value = std::atoi(text);
  }

  return value;
}

// OFFSET: 0x00AF60E0
// FUNCTION: fn_18249
char* FormatGroupedInteger(std::int64_t value, char* output, int capacity) {
  if (output && capacity > 0) {
    char digits[32];
    const int length = _snprintf_s(digits, _TRUNCATE, "%I64d", value);
    GroupDigits(digits, length, output, capacity);
  }

  return output;
}

// OFFSET: 0x00AF6140
// FUNCTION: fn_18250
char* FormatGroupedInteger(int value, char* output, int capacity) {
  if (output && capacity > 0) {
    char digits[32];
    const int length = _snprintf_s(digits, _TRUNCATE, "%d", value);
    GroupDigits(digits, length, output, capacity);
  }

  return output;
}

// OFFSET: 0x00AF82D0
// FUNCTION: fn_18262
const char* ReverseFindChar(const char* text, char target) {
  for (const char* current = text + std::strlen(text) - 1; current >= text; --current) {
    if (*current == target) {
      return current;
    }
  }

  return nullptr;
}
