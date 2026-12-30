#include "UI/Lists/UIComboBoxV2Wnd.h"
#include "UI/Window/UIEnums.h"

#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Lists/UIComboBoxEx.h"

// OFFSET: 0x0086CF40
// FUNCTION: fn_11039
UIComboBoxV2Wnd::UIComboBoxV2Wnd() : UIWindow(0), selected(-1), openButton(nullptr), list(nullptr) {
}

// OFFSET: 0x0087C7C0
// FUNCTION: fn_45607
void UIComboBoxV2Wnd::Initialize(int width, int height, std::string prefix) {
  this->openButton = new UIBitmapButton();
  const char* states[4] = {"normal", "mouseon", "pressed", "disabled"};
  for (int state = 0; state <= 3; ++state) {
    this->openButton->SetBitmap((prefix + states[state] + ".bmp").c_str(), state, 0);
  }

  const int buttonWidth = this->openButton->BitmapWidth();
  const int buttonHeight = this->openButton->BitmapHeight();
  this->openButton->CreateWithSize(buttonWidth, buttonHeight);
  this->openButton->Move(width - buttonWidth, 0);
  this->openButton->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->openButton);

  this->list = new UIComboBoxEx();
  this->list->CreateWithSize(width, 20);
  this->list->Move(0, buttonHeight);
  this->AddChild(this->list);
  this->CreateWithSize(width, height);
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
