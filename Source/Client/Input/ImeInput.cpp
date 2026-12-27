#include "Client/Application/ApplicationWindow.h"
#include "Client/Input/Language.h"
#include "Network/TextEncoding.h"
#include "Utility/Text/LanguageCharset.h"
#include "Utility/Text/TextTokens.h"

#include <algorithm>
#include <cstring>
#include <imm.h>
#include <intrin.h>

// OFFSET: 0x00ACE090
// FUNCTION: fn_51934
void CLanguage::ReadCompositionCursor() {
  HIMC context = ImmGetContext(hWnd);
  if (!context) {
    this->candidate.resize(0);
    return;
  }

  ImmGetCompositionStringA(context, GCS_CURSORPOS, &this->compositionCursor, sizeof(this->compositionCursor));
  ImmReleaseContext(hWnd, context);
}

// OFFSET: 0x00ACE0F0
// FUNCTION: fn_49055
void CLanguage::ReadCompositionResult() {
  HIMC context = ImmGetContext(hWnd);
  if (!context) {
    this->candidate.resize(0);
    return;
  }

  WCHAR wide[256];
  char converted[256];
  const auto bytes = static_cast<std::uint32_t>(ImmGetCompositionStringW(context, GCS_RESULTSTR, wide, sizeof(wide)));
  const unsigned size = WideCharToMultiByte(this->codePage, 0, wide, bytes >> 1, converted, sizeof(converted), nullptr, nullptr);

  converted[size] = 0;
  ImmReleaseContext(hWnd, context);

  this->DeleteSelection();
  this->AppendInput(converted);
}

// OFFSET: 0x00ACDC10
// FUNCTION: fn_49057
void CLanguage::ReadCandidateList() {
  HIMC context = ImmGetContext(hWnd);
  if (context) {
    const auto bytes = ImmGetCandidateListW(context, 0, nullptr, 0);
    if (static_cast<std::int32_t>(bytes) > 0) {
      this->candidateStorage.resize(bytes);
      this->candidateList = reinterpret_cast<CANDIDATELIST*>(this->candidateStorage.empty() ? nullptr : this->candidateStorage.data());
      ImmGetCandidateListW(context, 0, this->candidateList, bytes);
      this->candidateCount = static_cast<int>(this->candidateList->dwCount);
      this->selection = static_cast<int>(this->candidateList->dwSelection);
      this->pageSize = static_cast<int>(std::min<unsigned>(this->candidateList->dwPageSize, 9));
    } else {
      this->candidateCount = 0;
    }

    ImmReleaseContext(hWnd, context);
  } else {
    this->candidateCount = 0;
  }
}

// OFFSET: 0x00ACEF00
// FUNCTION: fn_17793
LRESULT CLanguage::Message(HWND, UINT message, WPARAM value, LPARAM flags, std::uint8_t& handled) {
  switch (message) {
  case WM_INPUTLANGCHANGE: {
    const auto language = static_cast<std::uint16_t>(flags);
    this->language = language;
    this->codePage = g_inlineCharset ? LanguageCodePage(language) : g_textCodePage;
    break;
  }
  case WM_IME_STARTCOMPOSITION:
    this->ResetState();
    this->DeleteSelection();
    break;
  case WM_IME_ENDCOMPOSITION:
    this->EndComposition();
    this->candidate.assign("", 0);
    break;
  case WM_IME_COMPOSITION: {
    if (flags & GCS_COMPSTR) {
      this->RefreshComposition();
      this->ResetCandidate();
    }

    if (flags & GCS_CURSORPOS) {
      HIMC context = ImmGetContext(hWnd);
      if (!context) {
        this->candidate.resize(0);
      } else {
        ImmGetCompositionStringA(context, GCS_CURSORPOS, &this->compositionCursor, sizeof(this->compositionCursor));
        ImmReleaseContext(hWnd, context);
      }
    }

    if (flags & GCS_RESULTSTR) {
      this->ReadCompositionResult();
    }
    break;
  }
  case WM_IME_NOTIFY:
    switch (value) {
    case IMN_CHANGECANDIDATE:
    case IMN_OPENCANDIDATE:
      this->ReadCandidateList();
      break;
    case IMN_CLOSECANDIDATE:
      this->candidateCount = 0;
      break;
    }
    break;
  default:
    handled = 0;
    return 0;
  }

  handled = 1;
  return 0;
}

// OFFSET: 0x00ACD840
// FUNCTION: fn_17770
const char* CLanguage::Candidate(int index) const {
  // STATIC: 0x016D3978
  // GLOBAL: gl_24374
  static char output[256];

  if (index < this->candidateCount) {
    const unsigned char* bytes = this->candidateStorage.data();
    const WCHAR* text = reinterpret_cast<const WCHAR*>(bytes + this->candidateList->dwOffset[index]);
    const unsigned size = WideCharToMultiByte(this->codePage, 0, text, -1, output, sizeof(output), nullptr, nullptr);
    output[std::min<unsigned>(size, 255)] = 0;
    return output;
  }

  return "";
}

// OFFSET: 0x00ACD4B0
// FUNCTION: fn_52069
void CLanguage::CancelComposition() {
  HIMC context = ImmGetContext(hWnd);
  if (context) {
    ImmNotifyIME(context, NI_COMPOSITIONSTR, CPS_CANCEL, 0);
    ImmReleaseContext(hWnd, context);
  }
}

// OFFSET: 0x00ACD8B0
// FUNCTION: fn_17771
unsigned LanguageCharset(std::uint16_t language) {
  switch (PRIMARYLANGID(language)) {
  case LANG_JAPANESE:
    return SHIFTJIS_CHARSET;
  case LANG_KOREAN:
    return HANGUL_CHARSET;
  case LANG_CHINESE:
    switch (SUBLANGID(language)) {
    case SUBLANG_CHINESE_TRADITIONAL:
      return CHINESEBIG5_CHARSET;
    case SUBLANG_CHINESE_SIMPLIFIED:
      return GB2312_CHARSET;
    }
    return GREEK_CHARSET;
  case LANG_GREEK:
    return GREEK_CHARSET;
  case LANG_TURKISH:
    return TURKISH_CHARSET;
  case LANG_HEBREW:
    return HEBREW_CHARSET;
  case LANG_ARABIC:
    return ARABIC_CHARSET;
  case LANG_ESTONIAN:
  case LANG_LATVIAN:
  case LANG_LITHUANIAN:
    return BALTIC_CHARSET;
  case LANG_BULGARIAN:
  case LANG_RUSSIAN:
  case LANG_UKRAINIAN:
  case LANG_BELARUSIAN:
    return RUSSIAN_CHARSET;
  case LANG_THAI:
    return THAI_CHARSET;
  case LANG_CZECH:
  case LANG_HUNGARIAN:
  case LANG_POLISH:
  case LANG_ROMANIAN:
  case LANG_CROATIAN:
  case LANG_SLOVAK:
  case LANG_SLOVENIAN:
  case LANG_MACEDONIAN:
    return EASTEUROPE_CHARSET;
  case LANG_VIETNAMESE:
    return VIETNAMESE_CHARSET;
  case LANG_PORTUGUESE:
  default:
    return ANSI_CHARSET;
  }
}

