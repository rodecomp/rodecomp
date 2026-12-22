#include "UI/Lists/UIComboBoxV2Wnd.h"
#include "UI/Window/UIEnums.h"

#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Lists/UIComboBoxEx.h"

// OFFSET: 0x0086CF40
// FUNCTION: fn_11039
UIComboBoxV2Wnd::UIComboBoxV2Wnd() : UIWindow(0), selected(-1), auxiliaryWindow(nullptr), list(nullptr) {
}

// OFFSET: 0x0087C7C0
// FUNCTION: fn_45607
void UIComboBoxV2Wnd::Initialize(int width, int height, std::string prefix) {
  this->auxiliaryWindow = new UIBitmapButton();
  const char* states[4] = {"normal", "mouseon", "pressed", "disabled"};
  for (int state = 0; state <= 3; ++state) {
    this->auxiliaryWindow->SetBitmap((prefix + states[state] + ".bmp").c_str(), state, 0);
  }

  const int buttonWidth = this->auxiliaryWindow->BitmapWidth();
  const int buttonHeight = this->auxiliaryWindow->BitmapHeight();
  this->auxiliaryWindow->SetSize(buttonWidth, buttonHeight);
  this->auxiliaryWindow->Move(width - buttonWidth, 0);
  this->auxiliaryWindow->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->auxiliaryWindow);

  this->list = new UIComboBoxEx();
  this->list->SetSize(width, 20);
  this->list->Move(0, buttonHeight);
  this->AddChild(this->list);
  this->SetSize(width, height);
}

// OFFSET: 0x008708B0
// FUNCTION: fn_51273
UIComboBoxV2Wnd::~UIComboBoxV2Wnd() = default;

// OFFSET: 0x0089F5D0
// FUNCTION: fn_52168
void UIComboBoxV2Wnd::Clear() {
  this->list->Clear();
  this->list->Resize(this->list->geometry.width, 20);
  this->list->SendMsg(nullptr, UM_SETCURITEM, -1, 0, 0, 0);
}

// OFFSET: 0x008A2660
// FUNCTION: fn_52172
void UIComboBoxV2Wnd::AddOption(std::string text, std::uint32_t color) {
  this->list->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(text.c_str()), color, 0, 0);
  const int count = static_cast<int>(this->list->lines.size());
  this->list->Resize(this->list->geometry.width, count < 1 ? 16 : count * 16);
}
