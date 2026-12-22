#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIListBoxID.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Window/UIWindowMgr.h"

#include <algorithm>

// OFFSET: 0x00897C20
// FUNCTION: fn_11543
int UIComboBox::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  const int value = argument1;

  switch (message) {
  case UM_DEFPUSH:
    if (UIWindow* target = g_windowMgr.LookupWindow(static_cast<WindowId>(this->targetId))) {
      target->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->selected, 0, 0, 0);
    }

    if (g_windowMgr.comboBoxWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_COMBOBOXWND);
    }

    return 0;
  case UM_UPPUSH:
    if (this->lines.size() == 0) {
      break;
    }

    --this->selected;
    if (this->selected < 0) {
      this->selected = 0;
    }

    if (this->selected < this->topLine) {
      this->topLine = this->selected;
    }

    this->Refresh();
    this->Invalidate();
    break;
  case UM_DOWNPUSH:
    if (this->lines.size() == 0) {
      return 0;
    }

    ++this->selected;
    if (static_cast<unsigned>(this->selected) >= this->lines.size()) {
      this->selected = static_cast<int>(this->lines.size() - 1);
    }

    if (this->topLine <= this->bottomMargin - this->geometry.height / this->lineHeight + this->selected) {
      this->topLine = this->bottomMargin - this->geometry.height / this->lineHeight + this->selected + 1;
    }

    this->Refresh();
    this->Invalidate();
    break;
  case UM_ADDITEM:
    this->AddLine(reinterpret_cast<const char*>(argument1));
    this->Invalidate();
    break;
  case UM_SET_CALLER_WID:
    this->targetId = value;
    break;
  case UM_SETCURITEM:
    this->selected = value;
    if (value < 0) {
      this->selected = 0;
    }

    if (static_cast<unsigned>(this->selected) > this->lines.size() - 1) {
      this->selected = static_cast<int>(this->lines.size() - 1);
    }

    this->Refresh();
    this->Invalidate();
    break;
  default:
    return UIListBox::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x00898280
// FUNCTION: fn_11546
int UIComboBoxID::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  const int value = argument1;

  switch (message) {
  case UM_DEFPUSH:
    if (UIWindow* target = g_windowMgr.LookupWindow(static_cast<WindowId>(this->targetId))) {
      const auto found = this->lineData.find(this->selected);
      if (found != this->lineData.end()) {
        target->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->lines[this->selected].id, found->second, 0, 0);
      } else {
        target->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->lines[this->selected].id, 0, 0, 0);
      }
    }

    if (g_windowMgr.comboBoxWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_COMBOBOXWND);
    }

    break;
  case UM_UPPUSH:
    if (this->lines.size() == 0) {
      break;
    }

    --this->selected;
    if (this->selected < 0) {
      this->selected = 0;
    }

    if (this->selected < this->topLine) {
      this->topLine = this->selected;
    }

    this->Refresh();
    this->Invalidate();
    break;
  case UM_DOWNPUSH:
    if (this->lines.size() == 0) {
      break;
    }

    ++this->selected;
    if (static_cast<unsigned>(this->selected) >= this->lines.size()) {
      this->selected = static_cast<int>(this->lines.size() - 1);
    }

    if (this->topLine <= this->bottomMargin - this->geometry.height / this->lineHeight + this->selected) {
      this->topLine = this->bottomMargin - this->geometry.height / this->lineHeight + this->selected + 1;
    }

    this->Refresh();
    this->Invalidate();
    break;
  case UM_ADDITEM:
    this->AddLine(reinterpret_cast<const char*>(argument1), argument2, argument3);
    this->Invalidate();
    return 0;
  case UM_SET_CALLER_WID:
    this->targetId = value;
    return 0;
  case UM_SETCURITEM:
    this->selected = value;
    if (value < 0) {
      this->selected = 0;
    }

    if (static_cast<unsigned>(this->selected) > this->lines.size() - 1) {
      this->selected = static_cast<int>(this->lines.size() - 1);
    }

    this->Refresh();
    this->Invalidate();
    break;
  default:
    return UIListBoxID::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x0086CB40
// FUNCTION: fn_11033
UIComboBox::UIComboBox() : UIListBox(), targetId(10041) {
}

// OFFSET: 0x008705B0
// FUNCTION: fn_51356
UIComboBox::~UIComboBox() = default;
