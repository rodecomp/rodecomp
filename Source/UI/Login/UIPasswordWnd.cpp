#include "UI/Login/UIPasswordWnd.h"
#include "UI/Window/UIEnums.h"

#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Security/SecondPwdRandom.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Text/UIStaticText.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <string>

// OFFSET: 0x008C89F0
// FUNCTION: fn_11965
UIPasswordWnd::UIPasswordWnd() : UIItemDropCntWnd() {}

// OFFSET: 0x00A8A170
// FUNCTION: fn_51359
UISecondPasswordInputWnd::~UISecondPasswordInputWnd() = default;

// OFFSET: 0x0090C970
// FUNCTION: fn_12451
void UISecondPasswordInputWnd::SetInputMode(int value) {
  this->inputMode = value;
  if (value == 0) {
    this->instructionText->SetText(LookupMessage(MSI_SECOND_PASSWORD_INFO_4), 0);
  }
}

// OFFSET: 0x0090C9B0
// FUNCTION: fn_12452
void UIPasswordWnd::sub_90C9B0(int) {}

// OFFSET: 0x0090DE10
// FUNCTION: fn_12454
void UISecondPasswordInputWnd::EnableKeypad() {
  UIBitmapButton** slot = this->keypadButtons;
  for (int remaining = 11; remaining != 0; --remaining) {
    UIButton* button = *slot;
    button->SetDisabled(0);
    button->Invalidate();
    ++slot;
  }

  slot = this->actionButtons;
  for (int remaining = 5; remaining != 0; --remaining) {
    UIButton* button = *slot;
    button->SetDisabled(0);
    button->Invalidate();
    ++slot;
  }

  if (g_session.m_passwordWndMode == PASSWORDWND_MODE_NOTSET || g_session.m_passwordWndMode == PASSWORDWND_MODE_NEW) {
    UIButton* button = this->actionButtons[1];
    button->SetDisabled(1);
    button->Invalidate();
    button = this->actionButtons[2];
    button->SetDisabled(1);
    button->Invalidate();
  }
}

// OFFSET: 0x0096F740
// FUNCTION: fn_13235
UIItemDropCntWnd::~UIItemDropCntWnd() {}
