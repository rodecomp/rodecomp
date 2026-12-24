#include "UI/Window/UIFrameWnd.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"

#include <cstdint>
#include <string>
#include <vector>

// OFFSET: 0x005C4640
// FUNCTION: fn_03570
bool UIFrameWnd::IsFrameWnd() {
  return true;
}

// OFFSET: 0x005C4420
// FUNCTION: fn_03559
std::vector<unsigned char> UIFrameWnd::GetReplayData() {
  return {};
}

// OFFSET: 0x005C44F0
// FUNCTION: fn_03562
int UIFrameWnd::GetWindowType() {
  return WINDOW_TYPE_FRAME;
}

// OFFSET: 0x008CEF10
// FUNCTION: fn_12074
UIBitmapButton* UIFrameWnd::AddBaseButton() {
  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_base_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_base_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_base_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(3, 3);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CEFD0
// FUNCTION: fn_12075
UIBitmapButton* UIFrameWnd::AddBigCloseButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\big_sys_close_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\big_sys_close_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\big_sys_close_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - button->BitmapWidth(), 0);
  button->SetId(ID_CLOSE);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CF0C0
// FUNCTION: fn_12076
UIBitmapButton* UIFrameWnd::AddCloseButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_close_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_close_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_close_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - 14, 3);
  button->SetId(ID_CLOSE);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CF1B0
// FUNCTION: fn_45662
UIBitmapButton* UIFrameWnd::AddMaximizeButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\renewalparty\\btn_titlebar_maximum_out.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\renewalparty\\btn_titlebar_maximum_over.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\renewalparty\\btn_titlebar_maximum_press.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - 28, 3);
  button->SetId(ID_RESTORE_PARTY_LIST);
  button->SetTooltip(tooltip);
  this->AddChild(button);
  return button;
}

// OFFSET: 0x008CF2A0
// FUNCTION: fn_12077
UIBitmapButton* UIFrameWnd::AddMinimizeButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_mini_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_mini_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_mini_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - 28, 3);
  button->SetId(ID_MINI);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CF390
// FUNCTION: fn_12078
UIBitmapButton* UIFrameWnd::AddBitmapButton(int id, int x, int y, const char* name, const char* tooltip) {
  if (!name) {
    return nullptr;
  }

  UIBitmapButton* button = new UIBitmapButton();
  std::string path = "유저인터페이스\\";
  path += name;
  button->SetBitmap((path + "_out" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  button->SetBitmap((path + "_over" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  button->SetBitmap((path + "_press" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(x, y);
  button->SetId(id);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CFE50
// FUNCTION: fn_12080
UICheckBox* UIFrameWnd::AddStyledCheckBox(int id, int width, int height, const char* text, int x, int y, bool checked, const char* tooltip, int fontHeight,
  std::uint32_t color, const char* checkedImage, const char* uncheckedImage
) {
  UICheckBox* checkBox = new UICheckBox();
  checkBox->SetSize(width, height);
  checkBox->SetImages(
    checkedImage ? checkedImage : "유저인터페이스\\checkbox_1.bmp", uncheckedImage ? uncheckedImage : "유저인터페이스\\checkbox_0.bmp", text
  );
  checkBox->Move(x, y);
  checkBox->SetId(id);
  checkBox->SetChecked(checked);
  checkBox->SetTooltip(tooltip);
  checkBox->m_fontHeight = fontHeight;
  checkBox->m_color = color;
  this->AddChild(checkBox);

  return checkBox;
}

// OFFSET: 0x008CFF40
// FUNCTION: fn_12081
UICheckBox* UIFrameWnd::AddCheckBox(int id, int width, int height, const char* text, int x, int y, int checked, const char* tooltip) {
  UICheckBox* checkBox = new UICheckBox();
  checkBox->SetSize(width, height);
  checkBox->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", text);
  checkBox->Move(x, y);
  checkBox->SetId(id);
  checkBox->SetChecked(checked);
  checkBox->SetTooltip(tooltip);
  this->AddChild(checkBox);

  return checkBox;
}
