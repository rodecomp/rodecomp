#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/World/World.h"
#include "Render/Renderer.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Dialogs/UIWordDisplayWnd.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowManagerWindows.h"

// OFFSET: 0x00851FC0
// FUNCTION: fn_45648
UIWordDisplayWnd::~UIWordDisplayWnd() = default;

// OFFSET: 0x0085B000
// FUNCTION: fn_10791
void UIWordDisplayWnd::OnCreate(int, int) {
}

// OFFSET: 0x0085E370
// FUNCTION: fn_10825
void UIWordDisplayWnd::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\전장적표시.bmp"))), true);
}

// OFFSET: 0x0085FD30
// FUNCTION: fn_10885
void UIWordDisplayWnd::OnProcess() {
  CRenderObject* actor = g_session.FindGameActor(this->aid);
  if (this->aid == g_session.m_aid) {
    actor = g_modeMgr.GetGameMode()->scene->player;
  }

  if (!actor) {
    return;
  }

  const int screenX = actor->render.screenX;
  const int screenY = actor->render.screenY;
  if (this->screenX == screenX && this->screenX == screenY) {
    return;
  }

  this->screenY = screenY;
  this->screenX = screenX;
  const float scale = actor->render.distanceScale;
  const int y = static_cast<int>(screenY - static_cast<float>(ScaleByScreenHeight(100)) * scale);
  const int x = static_cast<int>(screenX - static_cast<float>(UIWindowMgr::ScaleToViewportWidth(5)) * scale);
  this->Move(x, y);
}

// OFFSET: 0x00865360
// FUNCTION: fn_10923
int UIWordDisplayWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message == UM_SETINFO) {
    this->aid = argument1;
  }

  return 0;
}

// OFFSET: 0x00850910
// FUNCTION: fn_10682
UIWordDisplayWnd::UIWordDisplayWnd() : UIFrameWnd(0), aid(0) {
  this->text.clear();
  this->SetSize(24, 24);
}
