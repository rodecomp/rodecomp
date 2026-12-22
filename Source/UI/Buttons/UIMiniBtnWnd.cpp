#include "UI/Buttons/UIMiniBtnWnd.h"
#include "UI/Window/UIEnums.h"

#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"

// OFFSET: 0x0092CE50
// FUNCTION: fn_12666
void UIMiniBtnWnd::Paint() {
  if (this->geometry.id < 0) {
    return;
  }

  UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(this->m_windowId));
  CBitmapRes* bitmap;
  if (window && window->geometry.visible != 0) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_activeImage.c_str())));
  } else {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_inactiveImage.c_str())));
  }
  this->DrawBitmap(0, 0, bitmap, false);
}

// OFFSET: 0x00930CD0
// FUNCTION: fn_12694
void UIMiniBtnWnd::OnLBtnDown(int, int) {
  this->Toggle();
}

// OFFSET: 0x0093CAD0
// FUNCTION: fn_45680
void UIMiniBtnWnd::SetImages(const char* activeImage, const char* inactiveImage) {
  const auto* activeBitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(activeImage)));
  const auto* inactiveBitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(inactiveImage)));
  if (activeBitmap && inactiveBitmap) {
    this->m_activeImage = activeImage;
    this->m_inactiveImage = inactiveImage;
  }
}

// OFFSET: 0x00941120
// FUNCTION: fn_12789
void UIMiniBtnWnd::Toggle() {
  bool visible;
  UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(this->m_windowId));
  if (window) {
    visible = window->geometry.visible == 0;
  } else {
    window = g_windowMgr.EnsureWindow(this->m_windowId);
    visible = true;
  }

  if (window) {
    window->Show(visible);
    window->SendMsg(this, UM_COMMAND, ID_APPLY, visible, 0, 0);
  }
  this->Invalidate();
}

// OFFSET: 0x009114F0
// FUNCTION: fn_12516
UIMiniBtnWnd::UIMiniBtnWnd() : UIFrameWnd(0), m_windowId(-1) {
}

// OFFSET: 0x00914210
// FUNCTION: fn_51235
UIMiniBtnWnd::~UIMiniBtnWnd() = default;
