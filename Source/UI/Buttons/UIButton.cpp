#include "UI/Buttons/ButtonState.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIColorButton.h"
#include "UI/Buttons/UINoneVisibleButton.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "UI/Window/WindowPolicy.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeEvents.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Buttons/UITextureButton.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include <cstring>

// OFFSET: 0x0084EDD0
// FUNCTION: fn_10653
UIButton::UIButton() : UIWindow(0) {
  this->geometry.state = BUTTON_STATE_NORMAL;
  this->m_disabled = 0;
  this->m_argument = 0;
}

// OFFSET: 0x00851340
// FUNCTION: fn_10690
UIButton::~UIButton() = default;

// OFFSET: 0x00851E80
// FUNCTION: fn_51349
UITextureButton::~UITextureButton() = default;

// OFFSET: 0x00851560
// FUNCTION: fn_45636
UIColorButton::~UIColorButton() = default;

// OFFSET: 0x008511B0
// FUNCTION: fn_10689
UIBitmapButton::~UIBitmapButton() = default;

// OFFSET: 0x00851C70
// FUNCTION: fn_10698
UISpriteButton::~UISpriteButton() = default;

// OFFSET: 0x00851C10
// FUNCTION: fn_10697
UISpriteButton2::~UISpriteButton2() {
  this->m_target = nullptr;
}

// OFFSET: 0x00851A80
// FUNCTION: fn_45650
UINoneVisibleButton::~UINoneVisibleButton() = default;

// OFFSET: 0x0085C450
// FUNCTION: fn_10800
void UIButton::Paint() {
  if (this->m_drawLabel == 0) {
    return;
  }

  CBitmapRes* bitmap;

  switch (this->geometry.state) {
  case BUTTON_STATE_NORMAL:
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\sml_button_up.bmp")));
    break;
  case BUTTON_STATE_HOVER:
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\sml_button_act.bmp")));
    break;
  case BUTTON_STATE_PRESSED:
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\sml_button_down.bmp")));
    break;
  }

  this->DrawBitmap(0, 0, bitmap, false);
  this->DrawTextAt(0, 0, this->label.c_str(), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x0085EB20
// FUNCTION: fn_10839
void UIButton::OnLBtnDown(int, int) {
  if (this->m_disabled != 0) {
    return;
  }

  g_windowMgr.SetCapture(this);
  this->geometry.state = BUTTON_STATE_PRESSED;
  this->Invalidate();
}

// OFFSET: 0x0085ED70
// FUNCTION: fn_10847
void UISpriteButton2::OnLBtnDown(int x, int y) {
  UIButton::OnLBtnDown(x, y);
  if (this->m_target) {
    this->m_target->OnLBtnDown(this->geometry.x + x, this->geometry.y + y);
  }
}

// OFFSET: 0x0085EDC0
// FUNCTION: fn_10848
void UISpriteButton::OnLBtnDown(int x, int y) {
  UIButton::OnLBtnDown(x, y);
  this->Root()->OnLBtnDown(this->geometry.x + x, this->geometry.y + y);
}

// OFFSET: 0x0085E8B0
// FUNCTION: fn_10830
void UIButton::OnLBtnDblClk(int x, int y) {
  this->OnLBtnDown(x, y);
}

// OFFSET: 0x0085F600
// FUNCTION: fn_10868
void UIButton::OnMouseMove(int x, int y) {
  if (this->m_disabled != 0) {
    return;
  }

  if (g_windowMgr.Capture() == this) {
    if (x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height) {
      if (this->geometry.state != BUTTON_STATE_PRESSED) {
        this->geometry.state = BUTTON_STATE_PRESSED;
        this->Invalidate();
      }
    } else if (this->geometry.state != BUTTON_STATE_NORMAL) {
      this->geometry.state = BUTTON_STATE_NORMAL;
      this->Invalidate();
    }
  } else if (x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height) {
    if (this->geometry.state != BUTTON_STATE_HOVER) {
      this->geometry.state = BUTTON_STATE_HOVER;
      this->Invalidate();
    }
  } else if (this->geometry.state != BUTTON_STATE_NORMAL) {
    this->geometry.state = BUTTON_STATE_NORMAL;
    this->Invalidate();
  }

  if (this->parent == g_windowMgr.basicInfoWnd) {
    if (this->geometry.state == BUTTON_STATE_NORMAL) {
      this->parent->SendMsg(this, UM_COMMAND, ID_APPLY, 0, 0, 0);
    } else {
      this->parent->SendMsg(this, UM_COMMAND, ID_APPLY, 1, 0, 0);
    }
  }
}

// OFFSET: 0x0085F7A0
// FUNCTION: fn_10870
void UISpriteButton2::OnMouseMove(int x, int y) {
  UIButton::OnMouseMove(x, y);
  if (this->m_target) {
    this->m_target->OnMouseMove(this->geometry.x + x, this->geometry.y + y);
  }
}

// OFFSET: 0x0085F180
// FUNCTION: fn_10858
void UIButton::OnMouseHover(int x, int y) {
  UIWindow* parent = this->parent;
  if (parent && (this->geometry.id == ID_CLOSE || this->geometry.id == ID_MINI) && parent->geometry.id != 203) {
    if (this->geometry.id == ID_MINI && parent->geometry.id != 0) {
      this->m_tooltip = "";
    } else {
      const char* text = nullptr;
      if (g_session.m_hotkeyScript->Call("GetBeHaviorOfWindow", "d>s", parent->geometry.id, &text)) {
        this->m_tooltip.assign(text, std::strlen(text));
      }
    }
  }

  if (!this->m_tooltip.empty()) {
    int screenX = 0, screenY = -20;
    this->ToScreen(screenX, screenY);
    g_modeMgr.currentMode->ShowTooltip(this->m_tooltip.c_str(), screenX, screenY, -1, false, true);
  }

  if (this->m_disabled == 0) {
    this->OnMouseMove(x, y);
  }
}

// OFFSET: 0x0085F900
// FUNCTION: fn_10874
void UIButton::OnMouseCheck(int x, int y) {
  if (x < this->geometry.x || (this->geometry.x + this->geometry.width) < x || y < this->geometry.y || (this->geometry.y + this->geometry.height) < y) {
    if (this->geometry.state != BUTTON_STATE_NORMAL) {
      this->geometry.state = BUTTON_STATE_NORMAL;
      this->Invalidate();
    }
  }
}

// OFFSET: 0x0085F950
// FUNCTION: fn_10875
void UIButton::ResetCursor(int x, int y) {
  if (this->m_disabled != 0) {
    UIWindow::ResetCursor(x, y);
    return;
  }

  g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
}

// OFFSET: 0x0085EED0
// FUNCTION: fn_10852
void UIButton::OnLBtnUp(int x, int y) {
  if (this->m_disabled != 0) {
    if (this == g_windowMgr.Capture()) {
      g_windowMgr.ReleaseCapture();
    }

    return;
  }

  if (g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;
    if (this->parent) {
      if (g_windowMgr.WindowPolicy(3, this->parent->geometry.id) != 0) {
        int id = this->geometry.id;
        if (id == ID_OK || id == ID_SEARCH) {
          this->parent->RecordEditTexts();
          id = this->geometry.id;
        }

        this->parent->SendMsg(this, UM_COMMAND, id, this->m_argument, 0, 0);
      }
    } else {
      g_modeMgr.currentMode->SendMsg(MM_COMMAND, this->geometry.id, this->m_argument, 0, 0);
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x00867BB0
// FUNCTION: fn_10947
void UIButton::SetState(int state) {
  this->geometry.state = state;
  this->Invalidate();
}

// OFFSET: 0x00867AD0
// FUNCTION: fn_10946
void UISpriteButton::SetSprite(const char* name) {
  char baseName[256];
  std::size_t length = std::strlen(name);
  std::strcpy(baseName, name);
  baseName[length - 3] = '\0';
  this->spriteName = baseName;
  this->spriteName += "spr";
  this->actionName = baseName;
  this->actionName += "act";
}
