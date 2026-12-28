#include "UI/Buttons/ButtonState.h"
#include "UI/Window/UIControl.h"

#include <map>
#include <string>

// OFFSET: 0x009E7D60
// FUNCTION: fn_14486
CUIImageTextButton::CUIImageTextButton() : CUITextButton(), images(), disabledImage(), imageNames(), disabledName() {
  this->textColors[0] = 0;
  this->textColors[1] = 0;
  this->textColors[2] = 0;
}

// OFFSET: 0x009E7EB0
// FUNCTION: fn_14487
CUIImageTextButton::~CUIImageTextButton() = default;

// OFFSET: 0x009E8070
// FUNCTION: fn_52398
CBitmapRes* CUIImageTextButton::FindImage(const int& state) {
  const auto found = this->images.find(state);
  if (found != this->images.end()) {
    return found->second;
  }
  return nullptr;
}

// OFFSET: 0x009E80C0
// FUNCTION: fn_14489
void CUIImageTextButton::Paint() {
  this->ClearSurface(0xFFFF00FF);

  CBitmapRes* image = nullptr;
  if (this->disabled) {
    image = this->disabledImage;
  } else {
    const auto found = this->images.find(this->state);
    if (found != this->images.end()) {
      image = found->second;
    }
  }

  if (image) {
    this->DrawBitmap(0, 0, image, false);
  }
  this->CUITextButton::DrawLabel();
}

// OFFSET: 0x009E8150
// FUNCTION: fn_14490
void CUIImageTextButton::LoadSkin(bool resolveSkin) {
  this->images[0] = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[0], resolveSkin));
  this->images[1] = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[1], resolveSkin));
  this->images[2] = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[2], resolveSkin));
  this->disabledImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->disabledName, resolveSkin));
}

// OFFSET: 0x009E8350
// FUNCTION: fn_14491
void CUIImageTextButton::SetImages(const std::string& normal, const std::string& hover, const std::string& pressed, const std::string& inactive) {
  this->imageNames[BUTTON_STATE_NORMAL] = normal;
  this->imageNames[BUTTON_STATE_HOVER] = hover;
  this->imageNames[BUTTON_STATE_PRESSED] = pressed;
  this->disabledName = inactive;
  this->LoadSkin(0);
  this->Invalidate();
}

// OFFSET: 0x009EF860
// FUNCTION: fn_14649
void CUIImageButton::Paint() {
  this->ClearSurface(0xFFFF00FF);

  CBitmapRes* image;
  if (this->disabled) {
    image = this->disabledImage;
  } else {
    const auto found = this->images.find(this->state);
    if (found == this->images.end()) {
      return;
    }
    image = found->second;
  }

  if (image) {
    if (this->transparent) {
      this->DrawAuxiliary(1, 0, 0, image, true, false);
      return;
    }
    this->DrawBitmap(0, 0, image, false);
  }
}

// OFFSET: 0x009E31B0
// FUNCTION: fn_14411
void CUICheckBox::Paint() {
  const auto drawState = [this](const int& state) {
    const auto& images = this->images;
    const auto found = images.find(state);
    if (found != images.end() && found->second) {
      this->DrawBitmap(0, 0, found->second, false);
    }
  };

  if (this->checked) {
    drawState(1);
  } else if (this->disabled) {
    if (this->disabledImage) {
      this->DrawBitmap(0, 0, this->disabledImage, false);
    }
  } else {
    drawState(this->state);
  }
}

// OFFSET: 0x009EF900
// FUNCTION: fn_14650
void CUIImageButton::LoadSkin(bool resolveSkin) {
  this->images[0] = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[0], resolveSkin));
  this->images[1] = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[1], resolveSkin));
  this->images[2] = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[2], resolveSkin));
  this->disabledImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->disabledName, resolveSkin));
}

// OFFSET: 0x009EFB00
// FUNCTION: fn_14651
void CUIImageButton::SetImages(const std::string& normal, const std::string& hover, const std::string& pressed, const std::string& inactive) {
  this->imageNames[BUTTON_STATE_NORMAL] = normal;
  this->imageNames[BUTTON_STATE_HOVER] = hover;
  this->imageNames[BUTTON_STATE_PRESSED] = pressed;
  this->disabledName = inactive;
  this->LoadSkin(0);
  this->Invalidate();
}

// OFFSET: 0x009E3230
// FUNCTION: fn_14412
void CUICheckBox::OnLBtnDown(int, int) {
  if (this->disabled) {
    return;
  }

  g_windowMgr.SetCapture(this);
  this->checked = !this->checked;
  this->Invalidate();
  if (this->onCheck) {
    this->onCheck(this->checked);
  }
}

// OFFSET: 0x009E3290
// FUNCTION: fn_14413
void CUICheckBox::OnLBtnUp(int, int) {
  if (this == g_windowMgr.Capture()) {
    g_windowMgr.ReleaseCapture();
  }
}

// OFFSET: 0x009E86F0
// FUNCTION: fn_45735
CUICheckBox::~CUICheckBox() = default;

// OFFSET: 0x009E8770
// FUNCTION: fn_45736
CUIRadioButton::~CUIRadioButton() = default;

// OFFSET: 0x009E1840
// FUNCTION: fn_14396
CUITextButton::~CUITextButton() = default;
