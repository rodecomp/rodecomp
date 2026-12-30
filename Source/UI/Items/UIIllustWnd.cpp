#include "UI/Items/UIIllustWnd.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Window/UIWindowMgr.h"

// OFFSET: 0x0096C8D0
// FUNCTION: fn_13177
UIIllustWnd::UIIllustWnd() : UIFrameWnd(0) {
  this->m_titled = 0;
  this->m_closable = 0;
  this->geometry.currentAlpha = 32;
}

// OFFSET: 0x0096C970
// FUNCTION: fn_13178
UIMultiIllustWnd::UIMultiIllustWnd() : UIFrameWnd(0) {
  this->m_titled = 0;
  this->m_closable = 0;
  this->geometry.currentAlpha = 32;
}

// OFFSET: 0x0096CBD0
// FUNCTION: fn_13181
void UIIllustWnd::OnCreate(int, int) {}

// OFFSET: 0x0096CBE0
// FUNCTION: fn_13182
void UIMultiIllustWnd::OnCreate(int, int) {}

// OFFSET: 0x0096CBF0
// FUNCTION: fn_13183
void UIIllustWnd::OnDestroy() {
  if (this->m_bitmapName.size() != 0) {
    CRes* bitmap = ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str()));
    ResourceMgr::Instance().Remove(bitmap);
  }
}

// OFFSET: 0x0096CC40
// FUNCTION: fn_13184
void UIMultiIllustWnd::OnDestroy() {
  if (this->m_bitmapName.size() != 0) {
    CRes* bitmap = ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str()));
    ResourceMgr::Instance().Remove(bitmap);
  }
}

// OFFSET: 0x0096CC90
// FUNCTION: fn_13185
void UIIllustWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  int top = 0;
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str())));
  if (this->m_titled != 0) {
    top = this->DrawTitleBar(false, "", 0);
  }
  this->DrawBitmap(0, top, bitmap, true);
}

// OFFSET: 0x0096CD00
// FUNCTION: fn_13186
void UIMultiIllustWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  int top = 0;
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str())));
  if (this->m_titled != 0) {
    top = this->DrawTitleBar(false, "", 0);
  }
  this->DrawBitmap(0, top, bitmap, true);
}

// OFFSET: 0x0096CD70
// FUNCTION: fn_13187
void UIMultiIllustWnd::OnLBtnDown(int, int) {}

// OFFSET: 0x0096CD80
// FUNCTION: fn_13188
void UIIllustWnd::OnMouseMove(int x, int y) {
  if (this->m_closable != 0) {
    UIFrameWnd::OnMouseMove(x, y);
  }
}

// OFFSET: 0x0096CDA0
// FUNCTION: fn_13189
void UIMultiIllustWnd::OnMouseMove(int x, int y) {
  if (this->m_closable != 0) {
    UIFrameWnd::OnMouseMove(x, y);
  }
}

// OFFSET: 0x0096CDC0
// FUNCTION: fn_13190
int UIIllustWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
    case UM_COMMAND:
      if (argument1 == ID_CLOSE) {
        g_modeMgr.GetGameMode()->SendMsg(MM_SHOW_IMAGE, reinterpret_cast<int>(""), ILLUSTRATION_CLEAR, 1, 0);
        g_windowMgr.ReleaseCapture();
      }
      return 0;
    case UM_SETINFO:
      if (argument1 == ILLUSTRATION_CLEAR) {
        this->m_titled = 0;
        this->m_closable = 0;
        this->DeleteChildren();
        return 0;
      }
      if (argument1 == ILLUSTRATION_INFO_ENABLE_TITLE) {
        this->m_titled = 1;
        return 0;
      }
      this->AddCloseButton("", 0)->Move(this->geometry.width - 16, 3);
      this->m_closable = 1;
      this->Invalidate();
      return 0;
    case UM_SET_BITMAP: {
      const char* name = reinterpret_cast<const char*>(argument1);
      this->m_bitmapName = "유저인터페이스\\Illust\\";
      this->m_bitmapName += name;
      CBitmapRes* bitmap;
      if (!ResourceMgr::Instance().Exists(this->m_bitmapName.c_str()) ||
          (bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str())))) == nullptr) {
        this->m_bitmapName = "유저인터페이스\\cardbmp\\";
        this->m_bitmapName += name;
        bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str())));
        if (bitmap == nullptr) {
          this->Invalidate();
          return 0;
        }
      }
      if (this->geometry.height != bitmap->image.height || this->geometry.width != bitmap->image.width) {
        if (this->m_titled != 0) {
          CBitmapRes* titlebar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_left.bmp")));
          this->Resize(bitmap->image.width, titlebar->image.height + bitmap->image.height);
        } else {
          this->Resize(bitmap->image.width, bitmap->image.height);
        }
      }
      this->Invalidate();
      return 0;
    }
    default:
      if (this->m_closable != 0) {
        return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
      }
      return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x0096D010
// FUNCTION: fn_13191
int UIMultiIllustWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
    case UM_COMMAND:
      if (argument1 == ID_CLOSE) {
        g_modeMgr.GetGameMode()->SendMsg(MM_SHOW_IMAGE, reinterpret_cast<int>(""), ILLUSTRATION_CLEAR, 0, 0);
        g_windowMgr.ReleaseCapture();
      }
      return 0;
    case UM_SETINFO:
      switch (argument1) {
        case ILLUSTRATION_MULTI_CENTER:
          this->m_closable = 0;
          break;
        case ILLUSTRATION_MULTI_BOTTOM_LEFT:
          this->m_titled = 0;
          this->geometry.currentAlpha = 128;
          this->m_state = -1;
          this->m_closable = 0;
          break;
        default:
          if (argument1 == ILLUSTRATION_CLEAR) {
            this->m_titled = 0;
            this->m_closable = 0;
            this->DeleteChildren();
            return 0;
          }
          if (argument1 == ILLUSTRATION_INFO_ENABLE_TITLE) {
            this->m_titled = 1;
            return 0;
          }
          if (argument1 == ILLUSTRATION_INFO_HIDE_CHROME) {
            this->m_state = ILLUSTRATION_INFO_HIDE_CHROME;
            this->m_titled = 0;
            this->m_closable = 0;
            return 0;
          }
          break;
      }
      this->AddCloseButton("", 0)->Move(this->geometry.width - 16, 3);
      this->m_closable = 1;
      this->Invalidate();
      return 0;
    case UM_SET_BITMAP: {
      const char* name = reinterpret_cast<const char*>(argument1);
      this->m_bitmapName = "유저인터페이스\\Illust\\";
      this->m_bitmapName += name;
      CBitmapRes* bitmap;
      if (!ResourceMgr::Instance().Exists(this->m_bitmapName.c_str()) ||
          (bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str())))) == nullptr) {
        this->m_bitmapName = "유저인터페이스\\cardbmp\\";
        this->m_bitmapName += name;
        bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_bitmapName.c_str())));
        if (bitmap == nullptr) {
          this->Invalidate();
          return 0;
        }
      }
      if (this->geometry.height != bitmap->image.height || this->geometry.width != bitmap->image.width) {
        if (this->m_titled != 0) {
          CBitmapRes* titlebar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\titlebar_left.bmp")));
          this->Resize(bitmap->image.width, titlebar->image.height + bitmap->image.height);
        } else {
          this->Resize(bitmap->image.width, bitmap->image.height);
        }
      }
      this->Invalidate();
      return 0;
    }
    default:
      if (this->m_closable != 0) {
        return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
      }
      return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x0096D2C0
// FUNCTION: fn_13192
bool UIIllustWnd::CanHitTest() {
  return this->m_titled != 0 || this->m_closable != 0;
}

// OFFSET: 0x0096D2E0
// FUNCTION: fn_13193
bool UIMultiIllustWnd::CanHitTest() {
  return this->m_titled != 0 || this->m_closable != 0;
}

// OFFSET: 0x0096CA10
// FUNCTION: fn_51265
UIIllustWnd::~UIIllustWnd() = default;

// OFFSET: 0x0096CA70
// FUNCTION: fn_51266
UIMultiIllustWnd::~UIMultiIllustWnd() = default;
