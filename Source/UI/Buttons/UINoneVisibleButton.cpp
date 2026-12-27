#include "UI/Buttons/UINoneVisibleButton.h"
#include "UI/Window/UIControl.h"

// OFFSET: 0x0085D460
// FUNCTION: fn_10813
void UINoneVisibleButton::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x0084FF80
// FUNCTION: fn_10669
UINoneVisibleButton::UINoneVisibleButton() : UIButton() {
}

// OFFSET: 0x009EF6E0
// FUNCTION: fn_14641
void CUIControl::OnMouseHover(int x, int y) {
  if (this->parent) {
    this->parent->OnMouseHover(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x009F16F0
// FUNCTION: fn_14695
void CUITabButton::SetSelected(bool selected) {
  this->SetState(selected);
  if (this->page) {
    this->page->Show(selected);
  }
  if (selected && this->onClick) {
    this->onClick();
  }
  this->Invalidate();
}

