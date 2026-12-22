#include "Client/Session/Session.h"
#include "Resource/ResourcePreload.h"
#include "Resource/Resource.h"
#include "Resource/ResourceMgr.h"

// GLOBAL: gl_25068
int g_spriteHalfWidth;

// GLOBAL: gl_25069
int g_spriteHalfHeight;

// OFFSET: 0x00DFCDA0
// FUNCTION: fn_23602
void CSession::PreloadCommonSprites() {
  CRes* shadowAction = ResourceMgr::Instance().Load("shadow.act");
  CRes* shadowSprite = ResourceMgr::Instance().Load("shadow.spr");
  if (shadowAction) {
    shadowAction->Lock();
  }
  if (shadowSprite) {
    shadowSprite->Lock();
  }

  const int halfWidth = g_spriteHalfWidth;
  const int halfHeight = g_spriteHalfHeight;
  g_spriteHalfWidth = 0;
  g_spriteHalfHeight = 0;

  CRes* cursorAction = ResourceMgr::Instance().Load("cursors.act");
  CRes* cursorSprite = ResourceMgr::Instance().Load("cursors.spr");
  if (cursorAction) {
    cursorAction->Lock();
  }
  if (cursorSprite) {
    cursorSprite->Lock();
  }

  CRes* numberAction = ResourceMgr::Instance().Load("이팩트\\숫자.act");
  CRes* numberSprite = ResourceMgr::Instance().Load("이팩트\\숫자.spr");
  if (numberAction) {
    numberAction->Lock();
  }
  if (numberSprite) {
    numberSprite->Lock();
  }

  g_spriteHalfWidth = halfWidth;
  g_spriteHalfHeight = halfHeight;
}

// OFFSET: 0x00DFCEA0
// FUNCTION: fn_52088
void CSession::ReloadCommonSprites() {
  CRes* shadowAction = ResourceMgr::Instance().Load("shadow.act");
  CRes* shadowSprite = ResourceMgr::Instance().Load("shadow.spr");
  ResourceMgr::Instance().Remove(shadowAction);
  ResourceMgr::Instance().Remove(shadowSprite);

  CRes* cursorAction = ResourceMgr::Instance().Load("cursors.act");
  CRes* cursorSprite = ResourceMgr::Instance().Load("cursors.spr");
  ResourceMgr::Instance().Remove(cursorAction);
  ResourceMgr::Instance().Remove(cursorSprite);

  CRes* numberAction = ResourceMgr::Instance().Load("이팩트\\숫자.act");
  CRes* numberSprite = ResourceMgr::Instance().Load("이팩트\\숫자.spr");
  ResourceMgr::Instance().Remove(numberAction);
  ResourceMgr::Instance().Remove(numberSprite);

  shadowAction = ResourceMgr::Instance().Load("shadow.act");
  shadowSprite = ResourceMgr::Instance().Load("shadow.spr");
  if (shadowAction) {
    shadowAction->Lock();
  }
  if (shadowSprite) {
    shadowSprite->Lock();
  }

  const int halfWidth = g_spriteHalfWidth;
  const int halfHeight = g_spriteHalfHeight;
  g_spriteHalfWidth = 0;
  g_spriteHalfHeight = 0;

  cursorAction = ResourceMgr::Instance().Load("cursors.act");
  cursorSprite = ResourceMgr::Instance().Load("cursors.spr");
  if (cursorAction) {
    cursorAction->Lock();
  }
  if (cursorSprite) {
    cursorSprite->Lock();
  }

  numberAction = ResourceMgr::Instance().Load("이팩트\\숫자.act");
  numberSprite = ResourceMgr::Instance().Load("이팩트\\숫자.spr");
  if (numberAction) {
    numberAction->Lock();
  }
  if (numberSprite) {
    numberSprite->Lock();
  }

  g_spriteHalfWidth = halfWidth;
  g_spriteHalfHeight = halfHeight;
}
