#include "Utility/Text/TextTokens.h"

#include "UI/Lists/UITagListBox.h"

#include <cstring>

// GLOBAL: gl_24548
unsigned char g_colorHexDigit[256] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// GLOBAL: gl_24543
unsigned char g_inlineCharset;

namespace {
constexpr std::size_t pipeColorTokenLength = 1 + 2;
constexpr int hexColorDigitCount = 6;
}

// OFFSET: 0x0054FF10
// FUNCTION: fn_01963
bool IsPipeColorToken(const char* text) {
  return g_inlineCharset == 0 && std::strlen(text) >= pipeColorTokenLength && *text == '|' && g_colorHexDigit[static_cast<unsigned char>(text[1])] != 0 &&
         g_colorHexDigit[static_cast<unsigned char>(text[2])] != 0;
}

// OFFSET: 0x0054FF60
// FUNCTION: fn_01964
bool IsHexColorToken(const char* text, const char* end) {
  if (*text != '^' || end - text <= hexColorDigitCount) {
    return false;
  }

  for (int index = 1; index <= hexColorDigitCount; ++index) {
    if (g_colorHexDigit[static_cast<signed char>(text[index])] == 0) {
      return false;
    }
  }

  return true;
}

// OFFSET: 0x009BA740
// FUNCTION: fn_13883
std::string UITagListBox::StripColorTokens(TextSpan text) {
  const char* current = text.data;
  std::string result;
  const TextSpan span = text;
  const std::size_t size = span.size;
  result.reserve(size);
  if (current == nullptr) {
    return result;
  }

  const char* end = span.data + size;
  while (current < end) {
    if (IsHexColorToken(current, end)) {
      current += 7;
    } else if (IsPipeColorToken(current)) {
      current += 3;
    } else {
      result.push_back(*current);
      ++current;
    }
  }

  return result;
}
