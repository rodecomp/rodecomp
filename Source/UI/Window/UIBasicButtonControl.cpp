#include "UI/Window/UIControl.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Window/UIWindowMgr.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"

#include <functional>
#include <string>

// OFFSET: 0x009E1730
// FUNCTION: fn_14395
CUIBasicButton::~CUIBasicButton() = default;

// OFFSET: 0x009E1250
// FUNCTION: fn_14394
CUIBasicButton::CUIBasicButton()
    : CUITextButton(), enabledState(0), defaultWidth(0), leftImages(), disabledLeft(), middleImages(), disabledMiddle(), rightImages(),
      disabledRight() {
  this->textColors[0] = 0;
  this->textColors[1] = 0;
  this->textColors[2] = 0;
}

// OFFSET: 0x009E1DE0
// FUNCTION: fn_14403
void CUIBasicButton::Create(int width, int height) {
  this->defaultWidth = width;
  this->SetAlign(TA_CENTER, TA_CENTER);
  this->Resize(width, height);
  this->OnCreate(width, height);
  this->OnInit();
}

// OFFSET: 0x009E1E20
// FUNCTION: fn_14404
void CUIBasicButton::DrawLabel() {
  constexpr int labelFontHeight = 12;
  if (this->displayText.size() == 0) {
    return;
  }

  if (this->disabled) {
    this->DrawTextAt(this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, 0, labelFontHeight, 0xE2E2E2, 0, 0);
    this->DrawTextAt(this->textX, this->textY, this->displayText.c_str(), 0, 0, labelFontHeight, 0x6F6F6F, 0, 0);
    return;
  }

  switch (this->state) {
  case BUTTON_STATE_NORMAL:
    this->DrawTextAt(this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, 0, labelFontHeight, 0xD7D7D7, 0, 0);
    this->DrawTextAt(this->textX, this->textY, this->displayText.c_str(), 0, 0, labelFontHeight, 0, 0, 0);
    break;
  case BUTTON_STATE_HOVER:
    this->DrawTextAt(this->textX, this->textY, this->displayText.c_str(), 0, 0, labelFontHeight, 0xFFFFFF, 0, 0);
    this->DrawTextAt(this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, 0, labelFontHeight, 0, 0, 0);
    break;
  case BUTTON_STATE_PRESSED:
    this->DrawTextAt(this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, 0, labelFontHeight, 0xC7A796, 0, 0);
    this->DrawTextAt(this->textX, this->textY, this->displayText.c_str(), 0, 0, labelFontHeight, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x009E1F90
// FUNCTION: fn_14405
void CUIBasicButton::Paint() {
  this->ClearSurface(0xFFFF00FF);
  CBitmapRes* left;
  if (this->disabled) {
    left = this->disabledLeft;
  } else {
    left = this->leftImages[this->state];
  }
  CBitmapRes* middle;
  if (this->disabled) {
    middle = this->disabledMiddle;
  } else {
    middle = this->middleImages[this->state];
  }
  CBitmapRes* right;
  if (this->disabled) {
    right = this->disabledRight;
  } else {
    right = this->rightImages[this->state];
  }
  int x = 0;
  const int end = this->geometry.width - (right ? right->image.width : 0);

  if (left) {
    this->DrawBitmap(0, 0, left, false);
    x = left->image.width;
  }

  if (middle) {
    for (; x < end; x += middle->image.width) {
      this->DrawBitmap(x, 0, middle, false);
    }
  }

  if (right) {
    this->DrawBitmap(this->geometry.width - right->image.width, 0, right, false);
  }

  this->DrawLabel();
}

// OFFSET: 0x009E20B0
// FUNCTION: fn_14406
void CUIBasicButton::LoadSkin(bool resolveSkin) {
  this->leftImages[0] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_out_left.bmp", resolveSkin));
  this->leftImages[1] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_press_left.bmp", resolveSkin));
  this->leftImages[2] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_over_left.bmp", resolveSkin));
  this->disabledLeft = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_disable_left.bmp", resolveSkin));
  this->middleImages[0] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_out_mid.bmp", resolveSkin));
  this->middleImages[1] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_press_mid.bmp", resolveSkin));
  this->middleImages[2] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_over_mid.bmp", resolveSkin));
  this->disabledMiddle = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_disable_mid.bmp", resolveSkin));
  this->rightImages[0] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_out_right.bmp", resolveSkin));
  this->rightImages[1] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_press_right.bmp", resolveSkin));
  this->rightImages[2] = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_over_right.bmp", resolveSkin));
  this->disabledRight = CResPtr<CBitmapRes>(this->LoadBitmapResource("유저인터페이스\\basic_interface\\btn_disable_right.bmp", resolveSkin));
}

// OFFSET: 0x009E2CE0
// FUNCTION: fn_14407
void CUIBasicButton::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->LoadSkin(0);
}

// OFFSET: 0x009E2D10
// FUNCTION: fn_14408
void CUIBasicButton::SetAutoWidth(bool enabled) {
  this->enabledState = enabled;
  if (enabled) {
    const int width = this->TextWidth(this->text.c_str(), 0, 0, 12, 0, 0) + 8;
    if (width > this->geometry.width) {
      this->Resize(width, this->geometry.height);
    }
    this->SetFitText(false);
  } else {
    this->Resize(this->defaultWidth, this->geometry.height);
    this->SetFitText(true);
  }
  this->SetText(this->text);
}

// OFFSET: 0x009EE8F0
// FUNCTION: fn_14626
void CUIButton::SetState(int value) {
  if (this->state != value) {
    this->state = value;
    if (!this->disabled) {
      this->Invalidate();
    }
  }
}

// OFFSET: 0x009D3050
// FUNCTION: fn_14027
void CUIButton::SetOnClick(std::function<void()> handler) {
  this->onClick = handler;
}

// OFFSET: 0x009EE920
// FUNCTION: fn_14627
void CUIButton::OnLBtnDblClk(int x, int y) {
  this->OnLBtnDown(x, y);
}

// OFFSET: 0x009EE930
// FUNCTION: fn_14628
void CUIButton::OnLBtnDown(int, int) {
  this->SetState(1);
  if (!this->disabled) {
    g_windowMgr.SetCapture(this);
  }
}

// OFFSET: 0x009EE970
// FUNCTION: fn_14629
void CUIButton::OnLBtnUp(int, int) {
  this->SetState(2);
  if (this == g_windowMgr.Capture()) {
    if (!this->disabled && this->onClick) {
      this->onClick();
    }
    g_windowMgr.ReleaseCapture();
  }
}

// OFFSET: 0x009EE9D0
// FUNCTION: fn_14630
void CUIButton::OnMouseEnter() {
  this->SetState(2);
}

// OFFSET: 0x009EEA00
// FUNCTION: fn_14631
void CUIButton::OnMouseHover(int, int) {
  if (this->onHover) {
    this->onHover();
  }

  if (this->tooltip.empty()) {
    return;
  }

  int screenX = 0;
  int screenY = -20;

  this->ToScreen(screenX, screenY);

  g_modeMgr.currentMode->ShowTooltip(this->tooltip.c_str(), screenX, screenY, 0xFFFFFFFFu, 0, 1);
}

// OFFSET: 0x009EEA70
// FUNCTION: fn_14632
void CUIButton::OnMouseLeave() {
  this->SetState(0);
}

// OFFSET: 0x009EEAA0
// FUNCTION: fn_14633
void CUIButton::ResetCursor(int, int) {
  if (this->disabled) {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_DEFAULT);
  } else {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
  }
}
