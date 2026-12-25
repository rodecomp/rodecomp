#ifndef RAGNAROK_SOURCE_UI_BUTTONS_UIRADIOBUTTON_H
#define RAGNAROK_SOURCE_UI_BUTTONS_UIRADIOBUTTON_H

#include "UI/Window/UIControl.h"

#include <cstddef>
#include <functional>

class CUIRadioButton;

template <>
// OFFSET: 0x009E85D0
// FUNCTION: fn_49430
inline std::_Func_class<void, CUIRadioButton*>::~_Func_class() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x009E8600
// FUNCTION: fn_49431
inline std::_Func_class<void, bool>::~_Func_class() noexcept {
  this->_Tidy();
}

class CUICheckBox : public CUIImageButton {
public:
  /* 0120 */ bool checked;
  /* 0128 */ std::function<void(bool)> onCheck;

  enum NoInlineInitTag { NoInlineInit };
  // INLINED
  __forceinline CUICheckBox(NoInlineInitTag) : CUIImageButton(), checked(false), onCheck() {
  }
  CUICheckBox();
  ~CUICheckBox() override;

  void SetOnCheck(std::function<void(bool)> callback);
  // INLINED
  void SetChecked(bool value) {
    this->checked = value;
    this->Invalidate();
  }
  // INLINED
  void SetChecked(bool value, bool notify) {
    this->checked = value;
    if (notify && this->onCheck != nullptr) {
      this->onCheck(value);
    }
    this->Invalidate();
  }
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
};

class CUIRadioButton : public CUICheckBox {
public:
  /* 0150 */ std::function<void(CUIRadioButton*)> onSelect;

  enum CheckBoxInitTag { CheckBoxInit };
  // INLINED
  __forceinline CUIRadioButton(CheckBoxInitTag) : CUICheckBox(), onSelect() {
  }
  CUIRadioButton();
  ~CUIRadioButton() override;
  void SetOnSelect(std::function<void(CUIRadioButton*)> callback);
  void OnLBtnDown(int x, int y) override;
};

class CUIRadioItem : public CUIControl {
public:
  /* 0080 */ CUIRadioButton* radioButton;
  /* 0088 */ std::function<void(CUIRadioItem*)> onSelect;

  void OnCreate(int width, int height) override;
  bool IsChecked();
  void SetChecked(bool checked, bool notify);
  void SetButtonImages(const std::string& normal, const std::string& hover, const std::string& pressed, const std::string& disabled);
  void OnSelect(CUIRadioButton* button);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CUICheckBox, onCheck) == 0x128);
static_assert(sizeof(CUICheckBox) == 0x150);
static_assert(offsetof(CUIRadioButton, onSelect) == 0x150);
static_assert(sizeof(CUIRadioButton) == 0x178);
static_assert(offsetof(CUIRadioItem, onSelect) == 0x88);
#endif

// OFFSET: 0x00A19D30
// FUNCTION: fn_15347
inline CUIRadioButton::CUIRadioButton() : CUICheckBox(CUICheckBox::NoInlineInit), onSelect() {
}

// OFFSET: 0x00A353D0
// FUNCTION: fn_15426
inline void CUICheckBox::SetOnCheck(std::function<void(bool)> callback) {
  this->onCheck = callback;
}

// OFFSET: 0x00A021D0
// FUNCTION: fn_14838
inline void CUIRadioButton::SetOnSelect(std::function<void(CUIRadioButton*)> callback) {
  this->onSelect = callback;
}

#endif
