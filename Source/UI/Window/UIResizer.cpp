#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UIWindowMgr.h"

// OFFSET: 0x008656E0
// FUNCTION: fn_10929
void UIResizer::SetBitmapName(const char* name) {
  this->bitmapName = name;
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->bitmapName.c_str())));
  this->geometry.width = bitmap->image.width;
  this->geometry.height = bitmap->image.height;
}

// OFFSET: 0x00865970
// FUNCTION: fn_10933
void UIResizer::SetColors(std::uint32_t line, std::uint32_t background) {
  this->Invalidate();
  this->lineColor = line;
  this->backgroundColor = background;
}

// OFFSET: 0x0085D650
// FUNCTION: fn_10815
void UIResizer::Paint() {
  if (!this->bitmapName.empty()) {
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->bitmapName.c_str())));
    this->DrawBitmap(0, 0, bitmap, false);
    return;
  }

  this->ClearSurface(this->backgroundColor);
  this->FillRegion(0, 0, this->geometry.width, 2, this->lineColor);
}

// OFFSET: 0x0085ECE0
// FUNCTION: fn_10845
void UIResizer::OnLBtnDown(int x, int y) {
  g_windowMgr.SetCapture(this);
  this->startX = x;
  this->startY = y;
  if (this->parent) {
    this->parentWidth = this->parent->geometry.width;
    this->parentHeight = this->parent->geometry.height;
  }

  this->ToScreen(this->startX, this->startY);
}

// OFFSET: 0x0085F470
// FUNCTION: fn_10862
void UIResizer::OnMouseHover(int, int) {
}

// INLINED
static __forceinline void DragResizer(UIResizer* self, int x, int y) {
  int screenX = x;
  int screenY = y;
  self->ToScreen(screenX, screenY);
  if (!self->parent) {
    return;
  }

  const int dx = screenX - self->startX;
  int width = self->parentWidth;
  int height = self->parentHeight;
  const int dy = screenY - self->startY;
  switch (self->direction) {
  case RESIZE_LEFT:
    width -= dx;
    break;
  case RESIZE_RIGHT:
    width += dx;
    break;
  case RESIZE_TOP_LEFT:
    width -= dx;
    [[fallthrough]];
  case RESIZE_TOP:
    height -= dy;
    break;
  case RESIZE_TOP_RIGHT:
    width += dx;
    height -= dy;
    break;
  case RESIZE_BOTTOM_LEFT:
    width -= dx;
    height += dy;
    break;
  case RESIZE_BOTTOM_RIGHT:
    width += dx;
    [[fallthrough]];
  case RESIZE_BOTTOM:
    height += dy;
    break;
  }

  self->parent->SendMsg(self, UM_RESIZE, self->direction, width, height, 0);
}

// OFFSET: 0x0085F6D0
// FUNCTION: fn_10869
void UIResizer::OnMouseMove(int x, int y) {
  if (g_windowMgr.Capture() != this) {
    return;
  }

  DragResizer(this, x, y);
}

// OFFSET: 0x0085FA20
// FUNCTION: fn_10879
void UIResizer::ResetCursor(int x, int y) {
  if (g_windowMgr.Capture() == this) {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
  } else if (x >= 0 && x < this->geometry.width && y >= 0 && y <= this->geometry.height) {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
  } else if (g_windowMgr.Capture() != this) {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_DEFAULT);
  }
}

// OFFSET: 0x0085EFD0
// FUNCTION: fn_10853
void UIResizer::OnLBtnUp(int, int) {
  if (g_windowMgr.Capture() != this) {
    return;
  }

  if (this->parent) {
    this->parent->RefreshSnap();
  }

  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x008697F0
// FUNCTION: fn_10971
void UIResizer::SetDirection(int value) {
  this->direction = value;
}

// OFFSET: 0x00850120
// FUNCTION: fn_10671
UIResizer::UIResizer()
    : UIWindow(0), direction(RESIZE_LEFT), parentWidth(0), parentHeight(0), lineColor(0xFFFF00FF), backgroundColor(0xFFFF00FF) {
}
