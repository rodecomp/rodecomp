#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/UIStaticText.h"

// OFFSET: 0x008D2CE0
// FUNCTION: fn_12098
int UIWindow::DrawTitleBar(bool closeButton, const char* title, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  int left = 0;
  int right = 0;
  int titleHeight = 0;
  auto* leftBar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_left.bmp")));
  if (leftBar) {
    this->DrawBitmap(0, 0, leftBar, false);
    left = leftBar->image.width;
  }

  auto* rightBar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_right.bmp")));
  if (rightBar) {
    right = rightBar->image.width;
    this->DrawBitmap(width - right, 0, rightBar, false);
  }

  auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_mid.bmp")));
  if (middle) {
    const int middleWidth = middle->image.width;
    titleHeight = middle->image.height;
    const int extent = width - right - left;
    const int count = extent / middleWidth + (extent % middleWidth != 0);

    for (int index = 0; index < count; ++index) {
      this->DrawBitmap(left, 0, middle, false);
      left += middleWidth;
    }
  }

  this->DrawTextAt(19, titleHeight - 13, title, 0, TEXT_FONT_FAMILY_DEFAULT, 12, 0xFFFFFF, 0, 0);
  this->DrawTextAt(18, titleHeight - 14, title, 0, TEXT_FONT_FAMILY_DEFAULT, 12, 0, 0, 0);

  if (closeButton) {
    auto* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\sys_base_off.bmp")));
    this->DrawBitmap(3, 3, icon, true);
  }

  return titleHeight;
}

// OFFSET: 0x008D2E50
// FUNCTION: fn_12099
int UIWindow::DrawTitleBarAt(int x, int width, bool closeButton, const char* title) {
  if (width <= 0) {
    width = this->geometry.width - x;
  }

  int left = 0;
  int right = 0;
  int titleHeight = 0;
  auto* leftBar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_left.bmp")));
  if (leftBar) {
    this->DrawBitmap(x, 0, leftBar, false);
    left = leftBar->image.width;
  }

  auto* rightBar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_right.bmp")));
  if (rightBar) {
    right = rightBar->image.width;
    this->DrawBitmap(x - right + width, 0, rightBar, false);
  }

  auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_mid.bmp")));
  if (middle) {
    const int middleWidth = middle->image.width;
    titleHeight = middle->image.height;
    const int extent = width - right - left;
    const int count = extent / middleWidth + (extent % middleWidth != 0);

    const int start = x + left;
    for (int index = 0; index < count; ++index) {
      this->DrawBitmap(start + index * middleWidth, 0, middle, false);
    }
  }

  this->DrawTextAt(x + 19, titleHeight - 13, title, 0, TEXT_FONT_FAMILY_DEFAULT, 12, 0xFFFFFF, 0, 0);
  this->DrawTextAt(x + 18, titleHeight - 14, title, 0, TEXT_FONT_FAMILY_DEFAULT, 12, 0, 0, 0);

  if (closeButton) {
    auto* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\sys_base_off.bmp")));
    if (icon) {
      this->DrawBitmap(x + 3, 3, icon, true);
    }
  }

  return titleHeight;
}

// OFFSET: 0x008D3000
// FUNCTION: fn_51782
void UIWindow::DrawFixedTitleBar(bool closeButton, const char* title, bool showTitle) {
  this->DrawNamed(0, 0, "유저인터페이스\\basic_interface\\titlebar_fix3.bmp", 0xFFFFFFFF, 0, 0);

  if (showTitle) {
    UIStaticText* shadow = new UIStaticText();
    shadow->CreateWithSize(150, 20);
    shadow->SetText(title, 0);
    shadow->SetColor(255, 255, 255);
    shadow->Move(17, 4);
    this->AddChild(shadow);

    UIStaticText* text = new UIStaticText();
    text->CreateWithSize(150, 20);
    text->SetText(title, 0);
    text->Move(16, 3);
    this->AddChild(text);
  }

  if (closeButton) {
    this->DrawNamed(3, 3, "유저인터페이스\\basic_interface\\sys_base_off.bmp", 0xFFFFFFFF, 0, 0);
  }
}
