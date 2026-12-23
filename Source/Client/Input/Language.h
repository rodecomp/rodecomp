#ifndef RAGNAROK_SOURCE_CLIENT_INPUT_LANGUAGE_H
#define RAGNAROK_SOURCE_CLIENT_INPUT_LANGUAGE_H

#include <cstdint>
#include <cstring>
#include <deque>
#include <string>
#include <vector>
#include <windows.h>

class UIWindow;
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/WindowManagerWindows.h"

// VTABLE: vt_01604
struct CLanguageBase {
  virtual ~CLanguageBase();
  virtual const char* DisplayText() const;
  virtual int DisplayLength() const;
  virtual void ProcessKey(unsigned char virtualKey);
  virtual LRESULT Message(HWND window, UINT message, WPARAM value, LPARAM flags, std::uint8_t& handled);
  virtual const char* NextChar(const char* current, int remaining);
  virtual void RefreshComposition();
  virtual void ResetState();
  virtual void EndComposition();
  virtual void ResetCandidate();
  /* 0004 */ std::deque<unsigned int> fakeInput;
  /* 0018 */ CANDIDATELIST* candidateList;
  /* 001C */ int candidateCount;
  /* 0020 */ int pageSize;
  /* 0024 */ int selection;
  /* 0028 */ std::vector<unsigned char> candidateStorage;
  /* 0034 */ std::string text;
  /* 004C */ int inputCursor;
  /* 0050 */ int cursor;
  /* 0054 */ int anchor;
  /* 0058 */ std::string composition;
  /* 0070 */ std::string candidate;
  /* 0088 */ int compositionCursor;
  /* 008C */ unsigned char password;
  /* 008D */ unsigned char padding_008D;
  /* 008E */ std::uint16_t language;
  /* 0090 */ unsigned codePage;
  /* 0094 */ int underlineStart;
  /* 0098 */ int underlineEnd;
  /* 009C */ std::string servicePrefix;
  /* 00B4 */ std::uint16_t alternateLanguage;
  /* 00B6 */ unsigned char padding_00B6[2];

  CLanguageBase();
  const char* Candidate(int index) const;
  const char* Prefix(bool alternate) const;
  const char* ServiceName(const char* name);
  unsigned CodePage(unsigned fallback) const;
  void SetServicePrefix(std::string prefix);
  void DeleteSelection();
  void ReadCompositionResult();
  void ReadCompositionCursor();
  void ReadCandidateList();
  void CancelComposition();
  __declspec(noinline) void Insert(const char* value);
  void InsertText(const char* value);
  void ResetInput();
  void Select(int anchor, int cursor);
  void Selection(int& anchor, int& cursor) const;
  void SelectionRange(int& begin, int& end) const;
  void CopyDisplayText(std::string& output) const;
  void AdvanceCursor(int delta);
  void RetreatCursor(int delta);
  void CopySelection();
  void CutSelection();
  void Paste();
  void MoveBack();
  void MoveForward();
  void SetPassword(unsigned char value);
  void Character(unsigned value, LPARAM unused);
  void KeyDown(unsigned key, LPARAM unused);
  void SuggestChatCommand(const char* text);
  // INLINED
  __forceinline void AppendInput(const char* value) {
    this->text.insert(static_cast<std::size_t>(this->cursor), value, std::strlen(value));
    this->anchor = this->cursor + static_cast<int>(std::strlen(value));
    this->cursor = this->anchor;

    this->SuggestChatCommand(this->text.c_str());
  }
  // INLINED
  void ReplaceInput(const char* value) {
    ResetInput();
    Insert(value);
  }
};

// OFFSET: 0x00ACEEB0
// FUNCTION: fn_45450
inline void CLanguageBase::SuggestChatCommand(const char* text) {
  if (text && g_windowMgr.inputSuggestionsEnabled && ChatWindow() && ChatWindow()->m_chatEdit && g_windowMgr.GetHoverWindow() == ChatWindow()->m_chatEdit) {
    g_cashEmotionMgr->ProcessChatCommand(text);
  }
}

// VTABLE: vt_01607
struct CLanguageArabic : CLanguageBase {
  /* 00B8 */ bool arabicInput;

  CLanguageArabic();
  void Character(unsigned value, LPARAM unused);
  void KeyDown(unsigned key, LPARAM unused);
  // OFFSET: 0x00ACD200
  // FUNCTION: fn_17757
  ~CLanguageArabic() override = default;
};

// VTABLE: vt_01606
struct CLanguageTH : CLanguageBase {
  /* 00B8 */ bool lexiconLoaded;

  CLanguageTH();
  // OFFSET: 0x00ACD300
  // FUNCTION: fn_17759
  ~CLanguageTH() override = default;
  const char* NextChar(const char* current, int remaining) override;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CLanguageBase, fakeInput) == 0x0004);
static_assert(offsetof(CLanguageBase, candidateList) == 0x0018);
static_assert(offsetof(CLanguageBase, candidateStorage) == 0x0028);
static_assert(offsetof(CLanguageBase, text) == 0x0034);
static_assert(offsetof(CLanguageBase, cursor) == 0x0050);
static_assert(offsetof(CLanguageBase, anchor) == 0x0054);
static_assert(offsetof(CLanguageBase, composition) == 0x0058);
static_assert(offsetof(CLanguageBase, candidate) == 0x0070);
static_assert(offsetof(CLanguageBase, language) == 0x008E);
static_assert(offsetof(CLanguageBase, codePage) == 0x0090);
static_assert(offsetof(CLanguageBase, servicePrefix) == 0x009C);
static_assert(offsetof(CLanguageBase, alternateLanguage) == 0x00B4);
static_assert(sizeof(CLanguageBase) == 0x00B8);
static_assert(sizeof(CLanguageArabic) == 0x00BC);
static_assert(sizeof(CLanguageTH) == 0x00BC);
#endif

void __stdcall SubACDD10();
int SubACFCE0();
#endif
