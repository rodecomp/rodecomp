#include "Render/Text/FontCache.h"
#include "UI/Text/ColoredText.h"

#include <algorithm>
#include <atlconv.h>
#include <cstring>
#include <iterator>
#include <string>

namespace {
  // STATIC: 0x01311F00
  // GLOBAL: gl_21911
  const char* primary[] = {
    "\xB1\xBC\xB8\xB2",
    "Arial",
    "\x82l\x82r \x82o\x83S\x83V\x83"
    "b\x83N",
    "\xCB\xCE\xCC\xE5",
    "\xB2\xD3\xA9\xFA\xC5\xE9",
    "Tahoma",
    "Arial",
    "Verdana",
    "Verdana",
    "Arial",
    "Arial",
    "Tahoma"
  };
  // STATIC: 0x01311ED0
  // GLOBAL: gl_21910
  const char* fallback[] = {"Gulim", "Arial", "MS Gothic", "SimSun", "MingLiU", "Tahoma", "Arial", "Verdana", "Verdana", "Arial", "Arial", "Tahoma"};

  // OFFSET: 0x0054F2C0
  // FUNCTION: fn_01956
  int CALLBACK MatchFont(const LOGFONTA* font, const TEXTMETRICA*, DWORD, LPARAM name) {
    return _stricmp(reinterpret_cast<const char*>(name), font->lfFaceName);
  }
}

// OFFSET: 0x00405400
// FUNCTION: fn_48927
// GLOBAL: gl_24541
FontCache g_fontCache;

// OFFSET: 0x0054D530
// FUNCTION: fn_01935
FontCache::FontCache() {
  Gdiplus::GdiplusStartup(&this->m_gdiplus, &this->m_startup, nullptr);
}

// OFFSET: 0x0054D890
// FUNCTION: fn_46418
FontCache::~FontCache() {
  for (auto entry = this->m_fonts.begin(); entry != this->m_fonts.end(); ++entry) {
    DeleteObject(entry->font);
    entry->RemovePrivateFont();
  }

  this->m_fonts.clear();
  Gdiplus::GdiplusShutdown(this->m_gdiplus);
}

// OFFSET: 0x0054D4F0
// FUNCTION: fn_46417
FontEntry::FontEntry(int family, int height, int charset, unsigned char bold, unsigned char italic)
    : family(family), height(height), charset(charset), bold(bold), italic(italic), font(nullptr), privateResources(0) {
}

// OFFSET: 0x0054D980
// FUNCTION: fn_46419
bool FontEntry::operator==(const FontEntry& other) const {
  return this->family == other.family && this->height == other.height && this->charset == other.charset && this->bold == other.bold &&
         this->italic == other.italic;
}

// OFFSET: 0x0054D9C0
// FUNCTION: fn_46420
bool FontEntry::operator<(const FontEntry& other) const {
  if (this->family < other.family) {
    return true;
  }
  if (this->family > other.family) {
    return false;
  }
  if (this->height < other.height) {
    return true;
  }
  if (this->height > other.height) {
    return false;
  }
  return this->charset < other.charset;
}

// OFFSET: 0x0054F770
// FUNCTION: fn_45913
const char* FontEntry::FindSystemFace() const {
  constexpr DWORD reservedFlags = 0;
  constexpr int matchingFaceResult = 0;
  LOGFONTA description = {};
  description.lfCharSet = static_cast<BYTE>(this->charset);
  if (EnumFontFamiliesExA(GetDC(nullptr), &description, MatchFont, reinterpret_cast<LPARAM>(primary[this->family]), reservedFlags) == matchingFaceResult) {
    return primary[this->family];
  }
  if (EnumFontFamiliesExA(GetDC(nullptr), &description, MatchFont, reinterpret_cast<LPARAM>(fallback[this->family]), reservedFlags) == matchingFaceResult) {
    return fallback[this->family];
  }
  return nullptr;
}

// OFFSET: 0x0054DC90
// FUNCTION: fn_01947
__declspec(noinline) void FontEntry::CreateSystemFont() {
  const char* face = this->FindSystemFace();
  const DWORD italic = this->italic != 0;
  const int weight = this->bold ? FW_BOLD : FW_NORMAL;
  this->font = CreateFontA(
    this->height, 0, 0, 0, weight, italic, 0, 0, this->charset, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
    face
  );
}

// OFFSET: 0x0054DD70
// FUNCTION: fn_01948
HFONT FontEntry::CreateEmbeddedFont(int height, std::int16_t family) {
  constexpr int embeddedPointSize = 13;
  constexpr int embeddedLogicalDpi = 72;
  constexpr int pointsPerInch = 72;
  LOGFONTA description;
  ZeroMemory(&description, sizeof(description));
  description.lfWidth = 0;
  description.lfWeight = FW_NORMAL;
  description.lfItalic = 0;
  description.lfUnderline = 0;
  description.lfStrikeOut = 0;
  description.lfCharSet = DEFAULT_CHARSET;
  description.lfOutPrecision = OUT_RASTER_PRECIS;
  description.lfClipPrecision = CLIP_DEFAULT_PRECIS;
  description.lfQuality = PROOF_QUALITY;
  description.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;

  if (family == TEXT_FONT_FAMILY_RIX_SQUIRREL) {
    std::strcpy(description.lfFaceName, "RixSquirrel_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_LOVEANGEL) {
    std::strcpy(description.lfFaceName, "RixLoveangel_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_NHCGOGO) {
    std::strcpy(description.lfFaceName, "RixNHCgogo_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_DIARY) {
    std::strcpy(description.lfFaceName, "RixDiary_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_MINI_HEART) {
    std::strcpy(description.lfFaceName, "RixMiniHeart_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_FRESHMAN) {
    std::strcpy(description.lfFaceName, "RixFreshman_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_KID) {
    std::strcpy(description.lfFaceName, "RixKid_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_MAGIC) {
    std::strcpy(description.lfFaceName, "RixMagic_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else if (family == TEXT_FONT_FAMILY_RIX_JJANGU) {
    std::strcpy(description.lfFaceName, "RixJJangu_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  } else {
    std::strcpy(description.lfFaceName, "RixNHCgogo_10.eot");
    description.lfHeight = -MulDiv(embeddedPointSize, embeddedLogicalDpi, pointsPerInch);
  }

  return CreateFontIndirectA(&description);
}

// OFFSET: 0x0054DEE0
// FUNCTION: fn_01949
__declspec(noinline) bool FontEntry::CreatePrivateFont() {
  std::string path;
  if (this->family == 29) {
    if (this->bold == 1) {
      const char* file = "system\\font\\SCDream6.otf";
      path = file;
    } else {
      const char* file = "system\\font\\SCDream4.otf";
      path = file;
    }
  }

  this->privateResources = AddFontResourceExA(path.c_str(), FR_PRIVATE, nullptr);
  if (this->privateResources != 0) {
    LOGFONTA description = {};
    description.lfHeight = -MulDiv(this->height, 72, 72);
    description.lfWeight = this->bold ? FW_BOLD : FW_NORMAL;
    description.lfItalic = this->italic ? TRUE : FALSE;
    description.lfCharSet = static_cast<BYTE>(this->charset);
    strncpy_s(description.lfFaceName, this->PrivateFontFamilyName(path).c_str(), _TRUNCATE);
    this->font = CreateFontIndirectA(&description);
  }

  return this->privateResources > 0;
}

// OFFSET: 0x0054E120
// FUNCTION: fn_45912
void FontEntry::LoadEmbeddedFont(std::int16_t familyIndex) {
  constexpr int legacyHeightArgument = 12;
  this->font = this->CreateEmbeddedFont(legacyHeightArgument, familyIndex);
}

// OFFSET: 0x0054E140
// FUNCTION: fn_01950
void FontEntry::RemovePrivateFont() const {
  if (this->privateResources > 0 && this->family == 29) {
    if (this->bold == 1) {
      const std::string path("system\\font\\SCDream6.otf");
      RemoveFontResourceExA(path.c_str(), FR_PRIVATE, nullptr);
    } else {
      const std::string path("system\\font\\SCDream4.otf");
      RemoveFontResourceExA(path.c_str(), FR_PRIVATE, nullptr);
    }
  }
}

// OFFSET: 0x0054F360
// FUNCTION: fn_01958
HFONT FontCache::Get(int family, int height, unsigned charset, unsigned char bold, unsigned char italic) {
  FontEntry entry(family, height, static_cast<int>(charset), bold, italic);
  const auto found = std::find(this->m_fonts.begin(), this->m_fonts.end(), entry);
  if (found != this->m_fonts.end()) {
    return found->font;
  }

  if (family == TEXT_FONT_FAMILY_RIX_SQUIRREL) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_SQUIRREL);
  } else if (family == TEXT_FONT_FAMILY_RIX_LOVEANGEL) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_LOVEANGEL);
  } else if (family == TEXT_FONT_FAMILY_RIX_NHCGOGO) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_NHCGOGO);
  } else if (family == TEXT_FONT_FAMILY_RIX_DIARY) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_DIARY);
  } else if (family == TEXT_FONT_FAMILY_RIX_MINI_HEART) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_MINI_HEART);
  } else if (family == TEXT_FONT_FAMILY_RIX_FRESHMAN) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_FRESHMAN);
  } else if (family == TEXT_FONT_FAMILY_RIX_KID) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_KID);
  } else if (family == TEXT_FONT_FAMILY_RIX_MAGIC) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_MAGIC);
  } else if (family == TEXT_FONT_FAMILY_RIX_JJANGU) {
    entry.LoadEmbeddedFont(TEXT_FONT_FAMILY_RIX_JJANGU);
  } else if (family == 29) {
    if (!entry.CreatePrivateFont()) {
      entry.CreateSystemFont();
    }
  } else {
    entry.CreateSystemFont();
  }

  this->m_fonts.push_back(entry);
  std::sort(this->m_fonts.begin(), this->m_fonts.end());
  return entry.font;
}

// OFFSET: 0x0054F830
// FUNCTION: fn_01959
int FallbackFontIndex(const std::string& name) {
  const char* const* entry = std::begin(fallback);
  for (; entry != std::end(fallback); ++entry) {
    if (name == *entry) {
      break;
    }
  }

  return entry != std::end(fallback) ? static_cast<int>(entry - std::begin(fallback)) : 0;
}

// OFFSET: 0x0054F8A0
// FUNCTION: fn_01960
std::string FontEntry::PrivateFontFamilyName(const std::string& path) const {
  std::wstring wide;
  wide.assign(path.begin(), path.end());
  Gdiplus::PrivateFontCollection collection;
  collection.AddFontFile(wide.c_str());
  Gdiplus::FontFamily family;
  int found = 0;
  collection.GetFamilies(1, &family, &found);
  WCHAR name[LF_FACESIZE];
  std::memset(name, 0, sizeof(name));
  family.GetFamilyName(name, 0);
  return std::string(ATL::CW2A(name, CP_THREAD_ACP));
}
