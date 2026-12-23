#include "Client/Input/InputCharset.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Input/Language.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Network/TextEncoding.h"
#include "Utility/Lexicon/LexiconBoundary.h"
#include "Utility/Text/LanguageCharset.h"
#include "Utility/Text/TextTokens.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Text/UIRoundBoxTooltipWnd.h"
#include "UI/Login/UINewMakeCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowManagerWindows.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fmt/core.h>
#include <imm.h>

// OFFSET: 0x00ACF2A0
// FUNCTION: fn_17794
void CLanguageBase::ResetInput() {
  HIMC context = ImmGetContext(hWnd);
  if (context) {
    ImmNotifyIME(context, NI_COMPOSITIONSTR, CPS_CANCEL, 0);
    ImmReleaseContext(hWnd, context);
  }

  this->text.clear();
  this->cursor = static_cast<int>(this->text.size());
  this->anchor = static_cast<int>(this->text.size());
  this->composition.clear();
  this->candidate.clear();
  this->candidateCount = 0;
}

// OFFSET: 0x00ACD700
// FUNCTION: fn_17767
void CLanguageBase::DeleteSelection() {
  if (this->cursor == this->anchor) {
    return;
  }

  const int begin = std::min(this->anchor, this->cursor);
  this->text.erase(static_cast<std::size_t>(begin), std::abs(this->cursor - this->anchor));
  this->anchor = begin;
  this->cursor = begin;

  this->SuggestChatCommand(this->text.c_str());
}

// OFFSET: 0x00ACD360
// FUNCTION: fn_17760
void CLanguageBase::Insert(const char* value) {
  this->DeleteSelection();
  this->AppendInput(value);
}

// OFFSET: 0x00ACD400
// FUNCTION: fn_51932
void CLanguageBase::InsertText(const char* value) {
  this->DeleteSelection();
  this->AppendInput(value);
}

// OFFSET: 0x00ACF590
// FUNCTION: fn_17797
void CLanguageBase::Select(int anchor, int cursor) {
  this->anchor = anchor;
  this->cursor = cursor;

  if (this->anchor < 0) {
    this->anchor = 0;
  }

  if (static_cast<unsigned>(this->anchor) > this->text.size()) {
    this->anchor = static_cast<int>(this->text.size());
  }

  if (this->cursor < 0) {
    this->cursor = 0;
  } else if (static_cast<unsigned>(this->cursor) > this->text.size()) {
    this->cursor = static_cast<int>(this->text.size());
  }
}

// OFFSET: 0x00ACE3C0
// FUNCTION: fn_17782
void CLanguageBase::CopyDisplayText(std::string& output) const {
  if (&output != &this->text) {
    output = this->text;
  }

  if (!this->candidate.empty()) {
    output.insert(static_cast<std::size_t>(this->cursor), this->candidate.c_str());
  }
}

// OFFSET: 0x00ACE420
// FUNCTION: fn_17783
void CLanguageBase::Selection(int& anchor, int& cursor) const {
  anchor = this->anchor;
  cursor = this->cursor;
}

// OFFSET: 0x00ACDD10
// FUNCTION: fn_17774
void __stdcall SubACDD10() {
}

// OFFSET: 0x00ACD5C0
// FUNCTION: fn_17765
void CLanguageBase::CopySelection() {
  const int length = std::abs(this->cursor - this->anchor);
  if (!length || !OpenClipboard(hWnd)) {
    return;
  }

  HGLOBAL memory = GlobalAlloc(GMEM_DDESHARE, static_cast<std::uint32_t>(std::abs(this->cursor - this->anchor) + 1));
  if (memory) {
    auto* data = static_cast<char*>(GlobalLock(memory));
    if (data) {
      const int begin = this->anchor < this->cursor ? this->anchor : this->cursor;
      const int end = this->anchor < this->cursor ? this->cursor : this->anchor;

      if (!this->password) {
        std::memcpy(data, this->text.c_str() + begin, end - begin);
      } else {
        std::memset(data, '*', static_cast<std::uint32_t>(this->text.size()) - static_cast<std::uint32_t>(begin));
      }

      data[std::abs(this->cursor - this->anchor)] = 0;
      GlobalUnWire(memory);
      EmptyClipboard();
      SetClipboardData(CF_TEXT, memory);
    }
  }

  CloseClipboard();
}

// OFFSET: 0x00ACD6A0
// FUNCTION: fn_52377
void CLanguageBase::CutSelection() {
  this->CopySelection();
  this->DeleteSelection();
}

// OFFSET: 0x00ACD540
// FUNCTION: fn_17764
void CLanguageBase::Paste() {
  if (g_windowMgr.macroDetectorEditWnd == g_windowMgr.GetHoverWindow() || g_windowMgr.LookupWindow(WID_NEWMAKECHARWND) || g_windowMgr.LookupWindow(WID_CHANGENAMEWND)) {
    return;
  }

  if (!OpenClipboard(hWnd)) {
    return;
  }

  HANDLE memory = GetClipboardData(CF_TEXT);
  if (memory) {
    const char* data = static_cast<const char*>(GlobalLock(memory));
    if (data) {
      this->Insert(data);
      GlobalUnWire(memory);
    }
  }

  CloseClipboard();
}

// OFFSET: 0x00ACD6B0
// FUNCTION: fn_17766
void CLanguageBase::MoveBack() {
  if (this->cursor != 0) {
    if (this->cursor < 0) {
      this->cursor = 0;
    } else {
      this->cursor =
        static_cast<int>(CharPrevExA(static_cast<WORD>(this->codePage), this->text.c_str(), this->text.c_str() + this->cursor, 0) - this->text.c_str());
    }
  }
}
// OFFSET: 0x00ACE440
// FUNCTION: fn_45441
void CLanguageBase::SelectionRange(int& begin, int& end) const {
  if (this->anchor < this->cursor) {
    begin = this->anchor;
    end = this->cursor;
  } else {
    begin = this->cursor;
    end = this->anchor;
  }
}
// OFFSET: 0x00ACE4B0
// FUNCTION: fn_17786
void CLanguageBase::SetPassword(unsigned char value) {
  this->password = value;
}
// OFFSET: 0x00ACE4C0
// FUNCTION: fn_17787
void CLanguageBase::MoveForward() {
  const unsigned position = static_cast<unsigned>(this->cursor);
  const unsigned length = static_cast<unsigned>(this->text.size());
  if (position == length) {
    return;
  }
  if (position > length) {
    this->cursor = static_cast<int>(length);
    return;
  }
  this->cursor = static_cast<int>(CharNextExA(static_cast<WORD>(this->codePage), this->text.c_str() + this->cursor, 0) - this->text.c_str());
}
// OFFSET: 0x00ACE5E0
// FUNCTION: fn_17789
void CLanguageBase::AdvanceCursor(int delta) {
  if (static_cast<unsigned>(this->cursor) == this->text.size()) {
    return;
  }

  if (static_cast<unsigned>(this->cursor) > this->text.size()) {
    this->cursor = static_cast<int>(this->text.size());
  } else if (static_cast<unsigned>(this->cursor) + delta <= this->text.size()) {
    this->cursor += delta;
  }

  if (!HIBYTE(GetKeyState(VK_SHIFT))) {
    this->anchor = this->cursor;
  }
}

// OFFSET: 0x00ACE620
// FUNCTION: fn_17790
void CLanguageBase::RetreatCursor(int delta) {
  if (this->cursor == 0) {
    return;
  }

  if (this->cursor < 0) {
    this->cursor = 0;
  } else if (this->cursor - delta >= 0) {
    this->cursor -= delta;
  }

  if (!HIBYTE(GetKeyState(VK_SHIFT))) {
    this->anchor = this->cursor;
  }
}

// OFFSET: 0x00ACE660
// FUNCTION: fn_17791
void CLanguageBase::Character(unsigned value, LPARAM) {
  switch (value) {
  case VK_BACK:
    if (!std::abs(this->cursor - this->anchor)) {
      this->MoveBack();
    }

    this->DeleteSelection();
    return;
  case VK_TAB:
  case '\n':
  case VK_RETURN:
  case VK_ESCAPE:
    return;
  }

  if (value <= 31) {
    return;
  }

  this->DeleteSelection();
  const char* bytes = reinterpret_cast<const char*>(&value);
  this->text.insert(static_cast<std::size_t>(this->cursor), bytes, std::strlen(bytes));
  this->anchor = this->cursor + static_cast<int>(std::strlen(bytes));
  this->cursor = this->anchor;

  this->SuggestChatCommand(this->text.c_str());
}

// OFFSET: 0x00ACE760
// FUNCTION: fn_48581
void CLanguageArabic::Character(unsigned value, LPARAM) {
  switch (value) {
  case VK_BACK:
    if (!std::abs(this->cursor - this->anchor)) {
      this->MoveBack();
    }

    this->DeleteSelection();
    return;
  case VK_TAB:
  case '\n':
  case VK_RETURN:
  case VK_ESCAPE:
    return;
  }

  const char* bytes = reinterpret_cast<const char*>(&value);
  if (value >= 0x20 && value <= 0x7F) {
    this->arabicInput = false;
    this->Insert(bytes);
    return;
  }

  this->arabicInput = true;
  this->DeleteSelection();
  this->AppendInput(bytes);
}

// OFFSET: 0x00ACE880
// FUNCTION: fn_17792
void CLanguageBase::KeyDown(unsigned key, LPARAM) {
  if (HIBYTE(GetKeyState(VK_SHIFT))) {
    switch (key) {
    case VK_LEFT:
      this->MoveBack();
      break;
    case VK_RIGHT:
      this->MoveForward();
      break;
    case VK_END:
      this->cursor = static_cast<int>(this->text.size());
      break;
    case VK_INSERT:
      this->Paste();
      break;
    case VK_HOME:
      this->cursor = 0;
      break;
    case VK_DELETE:
      this->CutSelection();
      break;
    }

    return;
  }

  if (HIBYTE(GetKeyState(VK_CONTROL))) {
    switch (key) {
    case 'X':
      this->CutSelection();
      break;
    case 'C':
      this->CopySelection();
      break;
    case 'V':
      this->Paste();
      break;
    case 'A':
      this->anchor = 0;
      this->cursor = static_cast<int>(this->text.size());
      if (this->cursor < 0) {
        this->cursor = 0;
      }
      break;
    }

    return;
  }

  switch (key) {
  case VK_DELETE:
    if (!std::abs(this->cursor - this->anchor)) {
      this->MoveForward();
    }

    this->DeleteSelection();
    break;
  case VK_LEFT:
    if (UINewChatWnd* chat = ChatWindow()) {
      if (chat->SuggestionsVisible() && chat->m_suggestions) {
        chat->m_suggestions->SendMsg(nullptr, UM_CASH_EMOTION_KEY, VK_LEFT, 0, 0, 0);
        return;
      }
    }

    this->MoveBack();
    this->anchor = this->cursor;
    break;
  case VK_RIGHT:
    if (UINewChatWnd* chat = ChatWindow()) {
      if (chat->SuggestionsVisible() && chat->m_suggestions) {
        chat->m_suggestions->SendMsg(nullptr, UM_CASH_EMOTION_KEY, VK_RIGHT, 0, 0, 0);
        return;
      }
    }

    this->MoveForward();
    this->anchor = this->cursor;
    break;
  case VK_HOME:
    this->cursor = 0;
    this->anchor = 0;
    break;
  case VK_END:
    const auto& length = this->text.size();
    this->cursor = static_cast<int>(length);
    this->anchor = this->cursor;
    break;
  }
}

// OFFSET: 0x00ACEBC0
// FUNCTION: fn_51605
void CLanguageArabic::KeyDown(unsigned key, LPARAM unused) {
  if (!this->arabicInput) {
    CLanguageBase::KeyDown(key, unused);
    return;
  }

  if (HIBYTE(GetKeyState(VK_SHIFT))) {
    switch (key) {
    case VK_LEFT:
      this->MoveBack();
      break;
    case VK_RIGHT:
      this->MoveForward();
      break;
    case VK_HOME:
      this->cursor = static_cast<int>(this->text.size());
      break;
    case VK_INSERT:
      this->Paste();
      break;
    case VK_END:
      this->cursor = 0;
      break;
    case VK_DELETE:
      this->CutSelection();
      break;
    }

    return;
  }

  if (HIBYTE(GetKeyState(VK_CONTROL))) {
    switch (key) {
    case 'X':
      this->CutSelection();
      break;
    case 'C':
      this->CopySelection();
      break;
    case 'V':
      this->Paste();
      break;
    case 'A':
      this->anchor = static_cast<int>(this->text.size());
      this->cursor = 0;
      if (this->anchor < 0) {
        this->anchor = 0;
      }
      break;
    }

    return;
  }

  switch (key) {
  case VK_DELETE:
    if (!std::abs(this->cursor - this->anchor)) {
      this->MoveForward();
    }

    this->DeleteSelection();
    break;
  case VK_LEFT:
    this->MoveBack();
    this->anchor = this->cursor;
    break;
  case VK_RIGHT:
    this->MoveForward();
    this->anchor = this->cursor;
    break;
  case VK_HOME:
    this->cursor = static_cast<int>(this->text.size());
    this->anchor = this->cursor;
    break;
  case VK_END:
    this->cursor = 0;
    this->anchor = 0;
    break;
  }
}

// OFFSET: 0x00ACFCE0
// FUNCTION: fn_17806
int SubACFCE0() {
  return 0;
}

// OFFSET: 0x0086C7B0
// FUNCTION: fn_11030
UIChatHisBox2::UIChatHisBox2()
    : UIChatHisBox(), backgroundRed(255), backgroundGreen(255), backgroundBlue(255) {
}

// OFFSET: 0x00870420
// FUNCTION: fn_47687
UIChatHisBox2::~UIChatHisBox2() {
}

// OFFSET: 0x0086C830
// FUNCTION: fn_11031
UIChatHisBox3::UIChatHisBox3() : UIChatHisBox2(), autoScroll(1), fontHeight(12) {
}

// OFFSET: 0x0086DE10
// FUNCTION: fn_11060
UIMemberListBox::UIMemberListBox() : UIChatHisBox2() {
}

// OFFSET: 0x0099A060
// FUNCTION: fn_13537
UIRoundBoxTooltipWnd::UIRoundBoxTooltipWnd() : UIFrameWnd(0), viewer(nullptr) {
}

// OFFSET: 0x00ACC7F0
// FUNCTION: fn_17750
CLanguageBase::CLanguageBase()
    : fakeInput(), candidateList(nullptr), candidateCount(0), pageSize(0), selection(0),
      candidateStorage(), text(), cursor(0), anchor(0), composition(), candidate(),
      language(static_cast<std::uint16_t>(reinterpret_cast<std::uintptr_t>(GetKeyboardLayout(0)))), underlineStart(0),
      underlineEnd(0), servicePrefix("") {
  this->codePage = g_inlineCharset ? LanguageCodePage(this->language) : g_textCodePage;
  switch (static_cast<std::uint16_t>(GetUserDefaultLangID() & 0x3FF)) {
  case LANG_ITALIAN:
    this->alternateLanguage = 16;
    this->servicePrefix = "italian\\";
    break;
  case LANG_PORTUGUESE:
    this->alternateLanguage = 22;
    this->servicePrefix = "portuguese\\";
    break;
  case LANG_TURKISH:
    this->alternateLanguage = 31;
    this->servicePrefix = "turkish\\";
    break;
  case LANG_GERMAN:
    this->alternateLanguage = 7;
    this->servicePrefix = "german\\";
    break;
  default:
    this->alternateLanguage = 9;
    this->servicePrefix = "english\\";
    break;
  }

  if (g_serviceType == ServiceVietnam) {
    this->codePage = 0x4EA;
  }
}

// OFFSET: 0x00ACCCD0
// FUNCTION: fn_17751
CLanguageArabic::CLanguageArabic() : arabicInput(false) {
}

// OFFSET: 0x004A4CD0
// FUNCTION: fn_49181
// GLOBAL: gl_25168
LexiconBoundary g_lexiconBoundary;

// OFFSET: 0x00ACCF00
// FUNCTION: fn_17753
CLanguageTH::CLanguageTH() : lexiconLoaded(g_lexiconBoundary.InitializeLexicon()) {
}

// OFFSET: 0x00ACD140
// FUNCTION: fn_17755
CLanguageBase::~CLanguageBase() = default;
// OFFSET: 0x00ACDD20
// FUNCTION: fn_17775
void CLanguageBase::RefreshComposition() {
  HIMC context = ImmGetContext(hWnd);
  if (!context) {
    this->candidate.clear();
    return;
  }

  WCHAR wide[256];
  char converted[256];
  const auto bytes = static_cast<std::uint32_t>(ImmGetCompositionStringW(context, GCS_COMPSTR, wide, sizeof(wide)));
  const unsigned size = WideCharToMultiByte(this->codePage, 0, wide, bytes >> 1, converted, sizeof(converted), nullptr, nullptr);
  ImmReleaseContext(hWnd, context);
  this->candidate.assign(converted, size);
  *fmt::format_to_n(converted, sizeof(converted) - 1, "{}{}", this->text, this->candidate).out = 0;
  this->SuggestChatCommand(converted);
}

// OFFSET: 0x00870470
// FUNCTION: fn_51274
UIChatHisBox3::~UIChatHisBox3() = default;

// OFFSET: 0x008712C0
// FUNCTION: fn_51275
UIMemberListBox::~UIMemberListBox() = default;
