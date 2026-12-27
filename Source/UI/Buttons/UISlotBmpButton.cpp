#include "UI/Buttons/UISlotBmpButton.h"
#include "UI/Window/UIControl.h"

// OFFSET: 0x0086E840
// FUNCTION: fn_46550
UISlotBmpButton::UISlotBmpButton(int index)
    : UIBitmapButton(), m_index(index), m_selected(false), m_displayMode(0), m_slot(-1), icon(nullptr), m_animationTick(0), m_frameInterval(5) {
}

// OFFSET: 0x0086E8D0
// FUNCTION: fn_11078
UISlotBmpButton::UISlotBmpButton(int index, bool)
    : UIBitmapButton(), m_index(index), m_selected(false), m_displayMode(0), m_slot(-1), icon(nullptr), m_animationTick(0), m_frameInterval(5),
      m_inRange(false) {
}

// OFFSET: 0x009F0F10
// FUNCTION: fn_14685
void CUITab::Select(CUITabButton* button) {
  if (this->current == button) {
    return;
  }

  if (!button) {
    this->current = nullptr;
    for (UIWindow* child : this->m_children) {
      static_cast<CUITabButton*>(child)->SetSelected(false);
    }
  } else {
    if (button->disabled) {
      return;
    }
    if (this->onChanging && !this->onChanging(this->current, button)) {
      return;
    }

    this->current = button;
    for (UIWindow* child : this->m_children) {
      if (this->current != child) {
        static_cast<CUITabButton*>(child)->SetSelected(false);
      }
    }
    this->current->SetSelected(true);
  }

  if (this->onChange) {
    this->onChange(this->current);
  }
}
