#ifndef RAGNAROK_SOURCE_UI_EDIT_UIEDITBOXEX_H
#define RAGNAROK_SOURCE_UI_EDIT_UIEDITBOXEX_H

#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/UIControl.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

struct EditLine {
  /* 0000 */ std::string text;
  /* 0018 */ unsigned char hasCarriageReturn = 0;
  /* 001C */ int selectionBegin = 0;
  /* 0020 */ int selectionEnd = 0;
};

class CUIEditCtrlEx : public UIEditCtrl3 {
public:
  CUIEditCtrlEx();
  ~CUIEditCtrlEx() override;
  CUIEditCtrlEx(const CUIEditCtrlEx& other);
  void SetAlignment(int value);
  void SetTextColor(std::uint32_t color);
  void SetHighlight(int value);
  void Paint() override;
  void Invalidate() override;
  void SelectAll() override;
  void SetText(const char* value) override;
  void Synchronize() override;
  void UpdateScrollBar() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;


  __declspec(noinline) void RefreshPlaceholder();
  __forceinline void SetPlaceholder(const std::string& value, std::uint32_t color);
  void HandleKeyDown(int key, std::intptr_t lparam);
  void ResetSelection();
  int TextAreaWidth() const;
  void ResetDragState();
  void DrawCaret(int x, int y);
  void PaintText() override;
  int LeadingBytesFitting(const std::string& text, int width);
  int TrailingOffsetFitting(const std::string& text, int width);

  /* 0188 */ std::uint32_t normalColor;
  /* 018C */ int outlineColor;
  /* 0190 */ unsigned char drawOutline;
  /* 0194 */ std::string placeholder;
  /* 01AC */ std::uint32_t placeholderColor;
  /* 01B0 */ int alignment;
  /* 01B4 */ int horizontalPadding;
  /* 01B8 */ int verticalPadding;
  /* 01BC */ std::vector<EditLine> lines;
  /* 01C8 */ unsigned char selectedAll;
  /* 01CC */ int column;
  /* 01D0 */ int line;
  /* 01D4 */ int previousCursorLine;
  /* 01D8 */ int cursorAdvance;
  /* 01DC */ unsigned char wrapPending;
  /* 01E0 */ std::chrono::system_clock::time_point caretStart;
  /* 01E8 */ int scrollMaximum;
  /* 01EC */ int visibleLines;
  /* 01F0 */ int scrollStep;
  /* 01F4 */ int scrollPosition;
  /* 01F8 */ int textAlignment;
};

class CUIEditBoxEx : public CUIControl {
public:
  // OFFSET: 0x00A59BB0
  // FUNCTION: fn_16367
  CUIEditBoxEx()
      : CUIControl(), backgroundColor(0xF7F7F7), borderColor(0xC6C6C6), borderWidth(1), editLeft(0), editTop(0), editRight(0), editBottom(0),
        edit(nullptr), onSubmit() {
  }
  CUIEditBoxEx(const CUIEditBoxEx& other);

  ~CUIEditBoxEx() override;
  void Resize(int width, int height) override;
  bool IsEditable() override;
  UIWindow* GetEditWindow() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  void Create(int width, int height, bool withScrollBar);
  void ResetSelection();
  void SetCursor(std::size_t position);
  int Length();
  void SetAlignment(int value);
  void SetPlaceholder(const std::string& value, std::uint32_t color);
  void SetBackgroundColor(std::uint32_t color);
  void SetTextColor(std::uint32_t color);
  void SetHighlight(int value);
  void SetBorderColor(std::uint32_t color);
  void SetBorderWidth(int width);
  void SetMaximum(int value);
  void SetEditBounds(int left, int top, int right, int bottom);
  void SetMask(char value);
  void SetText(const std::string& text);
  void SetFocus();
  void SetDisabled(bool value);
  void SetTextAlignment(int value);
  void SetOnSubmit(std::function<void()> handler);

  /* 0080 */ std::uint32_t backgroundColor;
  /* 0084 */ std::uint32_t borderColor;
  /* 0088 */ int borderWidth;
  /* 008C */ int editLeft;
  /* 0090 */ int editTop;
  /* 0094 */ int editRight;
  /* 0098 */ int editBottom;
  /* 009C */ CUIEditCtrlEx* edit;
  /* 00A0 */ std::function<void()> onSubmit;
};

// OFFSET: 0x00A63B90
// FUNCTION: fn_16440
inline void CUIEditBoxEx::SetOnSubmit(std::function<void()> handler) {
  this->onSubmit = handler;
}

#endif
