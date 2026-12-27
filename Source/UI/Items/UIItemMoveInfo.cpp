#include "UI/Items/UIItemMoveInfo.h"
#include "UI/Achievement/UIAchWnd.h"

#include <algorithm>
#include "UI/Items/UIEquipmentPropertiesWnd.h"

// OFFSET: 0x0086D4D0
// FUNCTION: fn_11046
UIItemMoveInfo::UIItemMoveInfo()
    : UITextButton(), m_item() {
}

// OFFSET: 0x00A0EAF0
// FUNCTION: fn_15151
CUIEquipmentPropertiesWnd::CUIEquipmentPropertiesWnd()
    : titleBar(nullptr), list(nullptr), tabs(nullptr), resizer(nullptr), currentTab(-1) {
}

// OFFSET: 0x00A0EBF0
// FUNCTION: fn_15152
EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine::CUIItemEquipmentPropertiesLine()
    : CUIListItem(), labelText(nullptr), valueText(nullptr), evenRowColor(0), oddRowColor(0) {
}

// OFFSET: 0x007B4370
// FUNCTION: fn_09211
bool UIAchTab::HitTestTab(int x, int y, int* a, int* b) {
  if (x < 0 || this->tabWidth < x || y < 0) {
    return false;
  }

  const int top = (this->selectedGroup + 1) * this->groupHeight;
  const int extent = std::min(this->SubCount(this->selectedGroup), this->visibleSubs) * this->subHeight;
  if (y < top) {
    *a = y / this->groupHeight;
    *b = -1;
    return true;
  } else {
    if (y > top && y < extent + top) {
      *a = this->selectedGroup;
      *b = (y - top) / this->subHeight + this->scrollPos;
      return true;
    }

    y -= extent;
  }

  *a = y / this->groupHeight;
  *b = -1;
  return true;
}

// OFFSET: 0x007B7F10
// FUNCTION: fn_09242
void UIAchTab::UpdateScrollBar() {
  if (!this->scrollBar) {
    return;
  }

  const int count = static_cast<int>(this->groups[this->selectedGroup].subs.size());
  const int visible = this->visibleSubs;
  int overflow = count - visible;
  if (overflow < 0) {
    overflow = 0;
  }
  this->scrollable = overflow > 0;

  if (overflow > 0) {
    this->scrollBar->SetRange(overflow, visible, count);
    if (this->scrollPos < 0) {
      this->scrollPos = 0;
    } else if (this->scrollPos > overflow) {
      this->scrollPos = overflow;
    }
    this->scrollBar->SetPosition(this->scrollPos);
  } else {
    this->scrollPos = 0;
    this->scrollBar->SetRange(0, visible, count);
  }

  this->scrollBar->Move(0, (this->selectedGroup + 1) * this->groupHeight);
  this->scrollBar->Invalidate();
}
