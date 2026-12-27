#include "Utility/Text/LanguageCharset.h"

#include <windows.h>

// OFFSET: 0x00ACDAE0
// FUNCTION: fn_17773
unsigned LanguageCodePage(std::uint16_t language) {
  switch (LanguageCharset(language)) {
  case SHIFTJIS_CHARSET:
    return 932;
  case HANGUL_CHARSET:
    return 949;
  case GB2312_CHARSET:
    return 936;
  case CHINESEBIG5_CHARSET:
    return 950;
  case GREEK_CHARSET:
    return 1253;
  case TURKISH_CHARSET:
    return 1254;
  case RUSSIAN_CHARSET:
    return 1251;
  case VIETNAMESE_CHARSET:
    return 1258;
  case HEBREW_CHARSET:
    return 1255;
  case ARABIC_CHARSET:
    return 1256;
  case BALTIC_CHARSET:
    return 1257;
  case THAI_CHARSET:
    return 874;
  case EASTEUROPE_CHARSET:
    return 1250;
  default:
    return 1252;
  }
}
