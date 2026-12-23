#ifndef RAGNAROK_SOURCE_UI_EDIT_UIEDITCTRL_H
#define RAGNAROK_SOURCE_UI_EDIT_UIEDITCTRL_H

#include "UI/Window/UIWindow.h"

#include <list>
#include <string>
#include <vector>

struct CLanguageBase;
struct CLanguageBase;
using InputCharset = CLanguageBase;
struct BitmapImage;
#include "UI/Window/WindowManagerWindows.h"
class UINaviLinkButton;
class UIItemTagButton;
struct ITEM_INFO;
class UIItemTagOnChat;

class UIScrollBar;

class UIEditCtrl : public UIWindow {
  friend class UIMacroDetectorWnd;

public:
  UIEditCtrl();
  UIEditCtrl(const UIEditCtrl& other);
  ~UIEditCtrl() override;
  bool IsEditable() override;
  void Paint() override;
  void OnBeginEdit() override;
  void OnFinishEdit(bool retained) override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  int GetWindowType() override;
  virtual void SetText(const char* value);
  virtual void SelectAll();
  virtual void PaintText();
  virtual void Synchronize();
  virtual void Trim();
  int Length() const;

  const char* Text();
  std::string LinkedText();
  void Background(int red, int green, int blue);
  int MeasureText(const std::string& text, const int& bytes);
  void Border(int red, int green, int blue);
  void TextColor(std::uint32_t primary, std::uint32_t secondary);
  void TextColor(int red, int green, int blue, std::uint32_t secondary);
  void UpdateLinks();
  void SetCursor(std::size_t position);
  void MoveCursorToEnd();
  void DrawSelectionAt(int x, int y, int width);
  void DrawSelection(int x, int width);
  void MoveCandidateWindow(int x);
  void MoveReadingWindow(int x);
  bool DecodeItemLink(const std::vector<int>& values, ITEM_INFO& item);
  int HasItemLinkTag(const std::string& text);
  int HasNaviLinkTag(const std::string& text);
  void ClearLinks();
  // INLINED
  void SetTooltip(const char* text) {
    if (text) {
      this->tooltip = text;
    }
  }

  /* 007C */ int anchor;
  /* 0080 */ int cursor;
  /* 0084 */ int mask;
  /* 0088 */ int maximum;
  /* 008C */ int flat;
  /* 0090 */ int red;
  /* 0094 */ int green;
  /* 0098 */ int blue;
  /* 009C */ int borderRed;
  /* 00A0 */ int borderGreen;
  /* 00A4 */ int borderBlue;
  /* 00A8 */ std::uint32_t textColor;
  /* 00AC */ std::uint32_t secondColor;
  /* 00B0 */ int firstVisible;
  /* 00B4 */ int textY;
  /* 00B8 */ int invalidatesParent;
  /* 00BC */ std::string tooltip;
  /* 00D4 */ unsigned char disabled;
  /* 00D8 */ std::string text;
  /* 00F0 */ int tagTextLength;
  /* 00F4 */ int topPadding;
  /* 00F8 */ unsigned char preserveInput;
  /* 00FC */ std::list<UIWindow*> links;
  /* 0104 */ std::string linkedText;

protected:
  void PaintTextWithPolicy(const std::string* placeholder, std::uint32_t placeholderColor, bool placeholderEnabled);
  bool RemoveInvalidLink(int type, std::list<UIWindow*>::iterator& entry);
  void SnapLinkSelection(const std::string& prefix, const int& bytes);
  std::string BracketFittedText(const std::string& name);

private:
  void InsertLink(const char* value);
};

class UIEditCtrlWheel : public UIEditCtrl {
public:
  UIEditCtrlWheel();
  ~UIEditCtrlWheel() override;
  void OnWheel(int value) override;
};

class UIEditCtrl2 : public UIEditCtrl {
public:
  UIEditCtrl2();
  ~UIEditCtrl2() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
};

class UIEditCtrl3 : public UIEditCtrl2 {
public:
  UIEditCtrl3();
  UIEditCtrl3(const UIEditCtrl3& other);
  ~UIEditCtrl3() override;
  void OnCreate(int width, int height) override;
  void Resize(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void SetText(const char* value) override;
  void PaintText() override;
  void SetLinkedText(const char* value);
  void OnWheel(int value) override;
  void Trim() override;
  virtual void UpdateScrollBar();
  virtual void DrawBlinkingCaret(const std::uint32_t& color);
  void HandleInputMessage(unsigned key, std::intptr_t data);

  void PlaceTags(const int& x, const int& y, const int& firstLine, const int& endLine, const int& line, const int& unused);
  void PlaceLinks(const std::string& value, int y, int line, int firstLine, int endLine);
  std::string ResolveItemLinks(const std::string& source);
  std::string PlaceLineLinks(const char* line, std::string& text, const int* lineIndex);
  void WrapText(std::vector<std::string>& lines, const std::string& text);
  void WrapLines(std::vector<std::string>& lines);
  int WrappedTextHeight();
  std::string TakePendingText();
  void SetTagColor(std::uint32_t color);
  void ClearTags();
  void ClearLineState();
  int DecodeLinkNumber(std::string text);
  void DecodeLinkOptions(std::vector<unsigned int>& options, const char* text, int& position, const int& length, const char& separator, const char& alternate);
  int DecodeLinkCards(std::vector<int>& fields, const char* text, int& position, const char& separator, const int& length, int index);
  void DecodeLinkFields(const std::string& link, std::vector<int>& fields);
  bool LinkDisplayName(const std::string& encoded, std::string& output);
  bool ExtractItemLink(std::string& text, std::string& link, int& position, const char* source);

  /* 011C */ std::list<std::vector<UIItemTagButton*>> entries;
  /* 0124 */ std::vector<std::string> pendingText;
  /* 0130 */ UIScrollBar* scrollBar;
  /* 0134 */ unsigned char scrollEnabled;
  /* 0138 */ int lineHeight;
  /* 013C */ int lineCount;
  /* 0140 */ int caretLineLength;
  /* 0144 */ int previousLineLength;
  /* 0148 */ int nextLineLength;
  /* 014C */ int caretPixelX;
  /* 0150 */ int verticalCursorStep;
  /* 0154 */ int previousCursor;
  /* 0158 */ int firstVisibleLine;
  /* 015C */ unsigned char manualScroll;
  /* 015D */ unsigned char movingUp;
  /* 015E */ unsigned char movingDown;
  /* 0160 */ char* previousLineText;
  /* 0164 */ char* nextLineText;
  /* 0168 */ std::vector<std::string> wrappedLines;
  /* 0174 */ std::vector<bool> lineBreaks;
  /* 0184 */ unsigned char caretAtLineEnd;
  /* 0185 */ unsigned char multiline;
};

class CUIEditCtrl : public UIEditCtrl3 {
public:
  ~CUIEditCtrl() override;
  void Paint() override;
  void Invalidate() override;
  void DrawBlinkingCaret(const std::uint32_t& color) override;
};

class UIEditCtrl4 : public UIEditCtrl {
public:
  UIEditCtrl4();
  ~UIEditCtrl4() override;
  void OnBeginEdit() override;
  void PaintText() override;
  void SetPlaceholderEnabled(bool enabled);
  void SetPlaceholderColor(std::uint32_t color);
  void SetPlaceholder(const char* value);

  /* 011C */ std::uint32_t placeholderColor;
  /* 0120 */ std::string placeholder;
  /* 0138 */ unsigned char placeholderEnabled;
};

class UIEditCtrl5 : public UIEditCtrl4 {
public:
  UIEditCtrl5();
  ~UIEditCtrl5() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
};

class UIBitmapEditCtrl : public UIEditCtrl {
public:
  void Paint() override;
  void SetBitmapName(const char* name);

  /* 011C */ std::string bitmapName;
};

class UIChatEditCtrl : public UIEditCtrl {
public:
  UIChatEditCtrl();
  ~UIChatEditCtrl() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void InsertItemTag(int tagId);
  void InsertItemLink(const ITEM_INFO& item);
  void PushHistory();

  /* 011C */ std::vector<std::string> history;
  /* 0128 */ std::string pending;
  /* 0140 */ int historyIndex;
  /* 0144 */ UIItemTagOnChat* itemTags;
  /* 0148 */ int historyLimit;
};

class UIEditCtrl_OldList : public UIEditCtrl {
public:
  UIEditCtrl_OldList();
  ~UIEditCtrl_OldList() override;
  void Paint() override;
  void OnWheel(int value) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  __declspec(noinline) void RecallHistory(int step);
  void RememberText();
  void SetBitmapName(const char* name);
  /* 011C */ std::string bitmapName;
  /* 0134 */ std::vector<std::string> history;
  /* 0140 */ int historyIndex;
};

class UIWhisperEditCtrl : public UIEditCtrl {
public:
  UIWhisperEditCtrl();
  void OnBeginEdit() override;
  void OnFinishEdit(bool retained) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void SetText(const char* value) override;
  void AddHistory();
  /* 011C */ std::vector<std::string> history;
  /* 0128 */ int historyIndex;
};

class UIEditCtrlVarId : public UIEditCtrl {
public:
  // INLINED
  UIEditCtrlVarId() : UIEditCtrl() {}
  ~UIEditCtrlVarId() override;
  void OnFinishEdit(bool retained) override;
  void OnWheel(int value) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void SetText(const char* value) override;
};

class UIShowAndEditTimeCtrl : public UIWindow {
public:
  UIShowAndEditTimeCtrl();
  ~UIShowAndEditTimeCtrl() override;
  void Paint() override;
  void OnCreate(int width, int height) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void SetMinute(int value);
  void SetSecond(int value);
  void Configure();

  /* 007C */ UIEditCtrlVarId* fields[2];

protected:

public:
  /* 0084 */ int minute;
  /* 0088 */ int second;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(UIEditCtrl) == 0x11C);
static_assert(sizeof(UIEditCtrlWheel) == 0x11C);
static_assert(sizeof(UIEditCtrl2) == 0x11C);
static_assert(sizeof(UIEditCtrl3) == 0x188);
static_assert(offsetof(UIEditCtrl3, manualScroll) == 0x15C);
static_assert(offsetof(UIEditCtrl3, movingUp) == 0x15D);
static_assert(offsetof(UIEditCtrl3, movingDown) == 0x15E);
static_assert(offsetof(UIEditCtrl3, previousLineText) == 0x160);
static_assert(offsetof(UIEditCtrl3, caretAtLineEnd) == 0x184);
static_assert(offsetof(UIEditCtrl3, multiline) == 0x185);
static_assert(sizeof(UIEditCtrl4) == 0x13C);
static_assert(sizeof(UIEditCtrl5) == 0x13C);
#endif

extern int g_skillTooltipActive;
extern const std::string g_itemLinkOpen;
extern const std::string g_itemLinkClose;

bool IsInputSuggestionAllowed();

#endif
