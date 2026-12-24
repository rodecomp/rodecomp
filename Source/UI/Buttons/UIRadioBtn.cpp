#include "Client/Mode/ModeMgr.h"
#include "UI/Window/UIEnums.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UIRadioBtn.h"

// OFFSET: 0x00851B00
// FUNCTION: fn_10696
UIRadioBtn::~UIRadioBtn() = default;

// OFFSET: 0x0085D470
// FUNCTION: fn_10814
void UIRadioBtn::Paint() {

  if (this->checkedBitmap.size() > 0 && this->uncheckedBitmap.size() > 0) {
    this->ClearSurface(0xFFFF00FF);
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->checkedBitmap.c_str())));
    if (this->geometry.state == 0) {
      bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->uncheckedBitmap.c_str())));
    }

    if (bitmap) {
      this->DrawBitmap(0, static_cast<int>((this->geometry.height - bitmap->image.height) * 0.5f), bitmap, true);
    }

    const int textHeight = this->TextHeight(this->text.c_str(), 0, 0, this->fontHeight, 0, 0);
    if (this->enabled == 1) {
      this->DrawTextAt(bitmap->image.width + 3, static_cast<int>((this->geometry.height - textHeight) * 0.5f), this->text.c_str(), 0, 0,
        this->fontHeight, this->textColor, 0, 0
      );
    } else {
      this->DrawTextAt(bitmap->image.width + 3, static_cast<int>((this->geometry.height - textHeight) * 0.5f), this->text.c_str(), 0, 0,
        this->fontHeight, 0xB5B5B5, 0, 0
      );
    }
    return;
  }

  this->ClearSurface(0xFFFF00FF);
  const char* name;
  if (this->geometry.state == 0) {
    name = "유저인터페이스\\radiobtn_off.bmp";
  } else {
    name = this->highlighted == 0 ? "유저인터페이스\\radiobtn_on.bmp" : "유저인터페이스\\radiobtn_on1.bmp";
  }

  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  this->DrawBitmap(0, 0, bitmap, false);
  if (this->enabled != 0) {
    this->DrawTextAt(13, 0, this->text.c_str(), 0, 0, this->fontHeight, this->textColor, 0, 0);
  } else {
    this->DrawTextAt(13, 0, this->text.c_str(), 0, 0, this->fontHeight, 0xB5B5B5, 0, 0);
  }
}

// OFFSET: 0x0085ECB0
// FUNCTION: fn_10844
void UIRadioBtn::OnLBtnDown(int, int) {
  if (this->parent && this->enabled != 0) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->value, 0, 0);
  }
}

// OFFSET: 0x0085F400
// FUNCTION: fn_10861
void UIRadioBtn::OnMouseHover(int x, int y) {
  this->OnMouseMove(x, y);
  if (this->tooltip.size()) {
    x = 10;
    y = -20;
    this->ToScreen(x, y);
    g_modeMgr.currentMode->ShowTooltip(this->tooltip.c_str(), x, y, 0xFFFFFFFFu, 0, 1);
  }
}

// OFFSET: 0x00865180
// FUNCTION: fn_10919
int UIRadioBtn::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message == UM_SETSTATE) {
    this->geometry.state = argument1;
    this->Invalidate();
  }

  return 0;
}

// OFFSET: 0x00868180
// FUNCTION: fn_10954
void UIRadioBtn::SetText(const char* value) {
  this->text = value;
  this->Invalidate();
}

// OFFSET: 0x0084FFE0
// FUNCTION: fn_10670
UIRadioBtn::UIRadioBtn() : UIWindow(0) {
  this->geometry.state = 0;
  this->enabled = 1;
  this->geometry.id = ID_RADIOBTN;
  this->highlighted = 0;
  this->value = 0;
  this->fontHeight = 12;
  this->textColor = 0;
}
