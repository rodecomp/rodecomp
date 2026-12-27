#include "Client/Input/InputCharset.h"
#include "Utility/Text/LanguageCharset.h"
#include "Utility/Text/TextTokens.h"

#include <cstdio>
#include <cstring>

// OFFSET: 0x00ACE360
// FUNCTION: fn_17781
const char* CLanguage::Prefix(bool alternate) const {
  // STATIC: 0x016D3964
  // GLOBAL: gl_24373
  static char prefix[8];

  if (g_inlineCharset) {
    std::sprintf(prefix, "|%02x", LanguageCharset(alternate ? this->alternateLanguage : this->language));
  } else {
    prefix[0] = '\0';
  }

  return prefix;
}

// INLINED
unsigned CLanguage::CodePage(unsigned fallback) const {
  return g_inlineCharset ? LanguageCodePage(this->language) : fallback;
}

// OFFSET: 0x00D9CE80
// FUNCTION: fn_22314
void CLanguage::SetServicePrefix(std::string prefix) {
  this->servicePrefix = prefix;
}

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

