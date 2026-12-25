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
