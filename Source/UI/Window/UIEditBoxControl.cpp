#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/UIControl.h"
#include "UI/Window/UIWindowMgr.h"

#include <string>
#include <windows.h>

// OFFSET: 0x009ED4B0
// FUNCTION: fn_45741
CUIEditCtrl::~CUIEditCtrl() = default;

// OFFSET: 0x009ED570
// FUNCTION: fn_14578
void CUIEditCtrl::DrawBlinkingCaret(const std::uint32_t& color) {
  if (this == g_windowMgr.GetHoverWindow()) {
    this->UIEditCtrl3::DrawBlinkingCaret(color);
  }
}

// OFFSET: 0x009ED5A0
// FUNCTION: fn_14579
void CUIEditCtrl::Invalidate() {
  UIWindow* window = this;
  while (window->parent != nullptr) {
    window = window->parent;
  }

  window->InvalidateChildren();
}

// OFFSET: 0x009ED5C0
// FUNCTION: fn_14580
void CUIEditBox::OnCreate(int width, int height) {
  this->edit = new CUIEditCtrl;
  this->edit->SetSize(width, height);
  this->edit->invalidatesParent = 1;
  this->edit->multiline = 1;
  this->AddChild(this->edit);
}

// OFFSET: 0x009ED680
// FUNCTION: fn_14581
void CUIEditBox::Paint() {
  if (this->borderWidth > 0) {
    this->ClearSurface(this->borderColor);
    const int border = this->borderWidth;
    this->FillRegion(border, border, this->geometry.width - border * 2, this->geometry.height - border * 2, this->backgroundColor);
  } else {
    this->ClearSurface(this->backgroundColor);
  }
}

// OFFSET: 0x009ED6D0
// FUNCTION: fn_14582
void CUIEditCtrl::Paint() {
  this->ClearSurface(0xFFFF00FF);
  this->PaintText();
}

// OFFSET: 0x009ED6F0
// FUNCTION: fn_14583
void CUIEditBox::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->edit->Resize(width + this->editRight - this->editLeft, height + this->editBottom - this->editTop);
  this->edit->Move(this->editLeft, this->editTop);
}

// OFFSET: 0x009ED750
// FUNCTION: fn_14584
int CUIEditBox::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message == 0 && this->onSubmit) {
    this->onSubmit();
  }
  return UIWindow::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x009ED790
// FUNCTION: fn_14585
void CUIEditBox::SetBackgroundColor(std::uint32_t color) {
  this->backgroundColor = color;
  this->Invalidate();
}

// OFFSET: 0x009ED7B0
// FUNCTION: fn_51444
void CUIEditBox::SetEditFocus() {
  g_windowMgr.SetFocus(this->edit);
}

// OFFSET: 0x009ED7D0
// FUNCTION: fn_14586
void CUIEditBox::SetTextColor(std::uint32_t color) {
  this->edit->TextColor(GetRValue(color), GetGValue(color), GetBValue(color), 0xFFFFFFFFu);
}

// OFFSET: 0x009ED800
// FUNCTION: fn_14587
void CUIEditBox::SetBorderColor(std::uint32_t color) {
  this->borderColor = color;
  this->Invalidate();
}

// OFFSET: 0x009ED820
// FUNCTION: fn_14588
void CUIEditBox::SetBorderWidth(int width) {
  this->borderWidth = width;
  this->Invalidate();
}

// OFFSET: 0x009ED840
// FUNCTION: fn_14589
void CUIEditBox::SetMaximum(int value) {
  this->edit->maximum = value;
  this->edit->SetText(this->edit->Text());
}

// OFFSET: 0x009ED880
// FUNCTION: fn_14590
void CUIEditBox::SetEditBounds(int left, int top, int right, int bottom) {
  this->editLeft = left;
  this->editTop = top;
  this->editRight = right;
  this->editBottom = bottom;
  this->Resize(this->geometry.width, this->geometry.height);
}

// OFFSET: 0x009ED8C0
// FUNCTION: fn_45740
void CUIEditBox::SetMask(char value) {
  this->edit->mask = value;
}

// OFFSET: 0x009ED8E0
// FUNCTION: fn_14591
void CUIEditBox::SetText(const std::string& text) {
  this->edit->SetText(text.c_str());
}
