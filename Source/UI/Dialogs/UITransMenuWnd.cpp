#include "UI/Dialogs/UITransMenuWnd.h"
#include "UI/Window/UIEnums.h"
#include "UI/Buttons/UIButton.h"
#include <cstring>

// OFFSET: 0x00947C80
// FUNCTION: fn_51248
UITransMenuWnd::~UITransMenuWnd() {
  this->m_items.clear();
}

// OFFSET: 0x0094ED40
// FUNCTION: fn_12916
void UITransMenuWnd::Paint() {
  constexpr std::uint32_t enabledTextColor = 0xFFFFFF;
  constexpr std::uint32_t disabledTextColor = 0x646464;
  constexpr std::uint32_t selectedTextColor = 0x282828;
  constexpr std::uint32_t selectedFillColor = 0xC8C8C8;
  this->ClearSurface(0xFFFF00FF);
  if (this->m_items.begin() == this->m_items.end()) {
    return;
  }

  const int cellHeight = (this->geometry.height - 2 * this->m_margin) / this->m_items.size();
  for (unsigned i = 0; i < this->m_items.size(); ++i) {
    std::uint32_t color = this->m_items[i].enabled ? enabledTextColor : disabledTextColor;
    if (i == this->m_selected) {
      color = selectedTextColor;
      this->FillRegion(
        0, (i - 1) * (this->m_margin / 2) + cellHeight * i + this->m_margin, this->geometry.width, cellHeight + this->m_margin / 2, selectedFillColor
      );
    }

    const int margin = this->m_margin;
    this->DrawTextAt(margin, (margin / 2 + cellHeight) * i + margin, this->m_items[i].text, 0, 0, this->m_lineHeight, color, 0, 0);
  }
}

// OFFSET: 0x0094EEC0
// FUNCTION: fn_12921
void UITransMenuWnd::OnLBtnDown(int x, int y) {
  if (this->m_selected == -1) {
    return;
  }

  const TransMenuItem& item = this->m_items[this->m_selected];
  if (item.enabled) {
    this->SendMsg(nullptr, UM_MENU_SELECTED, item.command, 0, 0, 0);
  }
}

// OFFSET: 0x00949A40
// FUNCTION: fn_45703
__forceinline int UITransMenuWnd::ItemIndexAt(const int& x, const int& y) const {
  const int margin = this->m_margin;
  if (margin <= y && (this->m_lineHeight + margin / 2) * this->m_items.size() + margin >= static_cast<unsigned>(y)) {
    const int cellHeight = (this->geometry.height - 2 * margin) / this->m_items.size();
    return (y - margin) / cellHeight;
  }

  return -1;
}

// OFFSET: 0x0094F050
// FUNCTION: fn_12930
void UITransMenuWnd::OnMouseMove(int x, int y) {
  const int previous = this->m_selected;
  const int selected = this->ItemIndexAt(x, y);
  this->m_selected = selected;
  if (previous != selected && selected != -1) {
    this->Invalidate();
  }
}

// OFFSET: 0x0094F380
// FUNCTION: fn_12937
void UITransMenuWnd::Resize(int width, int height) {
  this->UIWindow::Resize(width, height);
  this->m_rectangle.width = this->geometry.width;
  this->m_rectangle.height = this->geometry.height;
}

// OFFSET: 0x0094CF00
// FUNCTION: fn_12900
void UITransMenuWnd::OnCreate(int width, int height) {
  this->m_rectangle.x = this->geometry.x;
  this->m_rectangle.y = this->geometry.y;
  this->m_rectangle.width = this->geometry.width;
  this->m_rectangle.borderStyle = 0;
  this->m_rectangle.height = this->geometry.height;
  this->m_rectangle.color = 0x66000000;
  this->m_rectangle.flags = 0;
}

// OFFSET: 0x00949B70
// FUNCTION: fn_12884
bool UITransMenuWnd::GetTransBoxInfo(void* output) {
  std::memcpy(output, &this->m_rectangle, sizeof(this->m_rectangle));
  return true;
}

// OFFSET: 0x0094A420
// FUNCTION: fn_12889
void UITransMenuWnd::Move(int x, int y) {
  this->UIWindow::Move(x, y);
  this->m_rectangle.x = this->geometry.x;
  this->m_rectangle.y = this->geometry.y;
}

// OFFSET: 0x00951440
// FUNCTION: fn_12950
int UITransMenuWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_MENU_SELECTED) {
    this->UIWindow::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x009471E0
// FUNCTION: fn_12859
UITransMenuWnd::UITransMenuWnd() : UIFrameWnd(0) {
  this->m_margin = 5;
  this->m_lineHeight = 12;
  this->m_selected = -1;
  this->m_items.reserve(8);
}

// OFFSET: 0x00948640
// FUNCTION: fn_52335
void UITransMenuWnd::AddItem(const char* text, const int& command, const bool& enabled) {
  if (std::strlen(text) < sizeof(TransMenuItem::text)) {
    TransMenuItem item;
    strcpy_s(item.text, sizeof(item.text), text);
    item.command = command;
    item.enabled = enabled;
    this->m_items.push_back(item);

    int maxWidth = 0;
    for (unsigned i = 0; i < this->m_items.size(); ++i) {
      const int width = this->TextWidth(this->m_items[i].text, 0, 0, this->m_lineHeight, 0, 0);
      this->TextHeight(this->m_items[i].text, 0, 0, this->m_lineHeight, 0, 0);
      if (maxWidth < width) {
        maxWidth = width;
      }
    }

    this->Resize(maxWidth + this->m_margin, (this->m_margin / 2 + this->m_lineHeight) * static_cast<int>(this->m_items.size()) + this->m_margin * 2);
  }
}

// OFFSET: 0x009487A0
// FUNCTION: fn_12879
void UITransMenuWnd::ClearItems() {
  this->m_items.clear();
}

// OFFSET: 0x00951A20
// FUNCTION: fn_48919
void UITransMenuWnd::SetCommandEnabled(const int& command, const bool& enabled) {
  for (unsigned i = 0; i < this->m_items.size(); ++i) {
    if (command == this->m_items[i].command) {
      this->m_items[i].enabled = enabled;
    }
  }
}
