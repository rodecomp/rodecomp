#include "Render/DeviceContext/DCSurface.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Items/UICollectionSystemWnd.h"
#include "UI/Items/UIRefiningWnd.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Window/WindowManagerWindows.h"

#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x00910890
// FUNCTION: fn_12504
CUICollectionSystemWnd::CUICollectionSystemWnd()
    : UIFrameWnd(0), m_frameDelay(15), collectionId(-1), animationIndex(0),
      m_frame(0), m_lastFrame(-1), m_paused(false), m_lastTick(0) {
  this->m_action = static_cast<CActRes*>(ResourceMgr::Instance().Load("collection_slotmachine.act"));
  this->m_sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("collection_slotmachine.spr"));
}

// OFFSET: 0x0091EC30
// FUNCTION: fn_12635
void CUICollectionSystemWnd::OnCreate(int, int) {}

// OFFSET: 0x0092B830
// FUNCTION: fn_12658
void CUICollectionSystemWnd::Paint() {
  this->DrawFrame();
  this->AdvanceFrame(timeGetTime());
}

// OFFSET: 0x00918800
// FUNCTION: fn_48992
void CUICollectionSystemWnd::DrawFrame() {
  const ActionFrame& current = this->m_action->Frame(this->animationIndex, this->m_frame);
  const std::uint32_t* palette = this->m_sprite->palette;
  SpriteAtlasRecord record{};

  for (int index = 0; index < current.cellCount; ++index) {
    const SpriteFrameCell& cell = current.Cell(index);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = this->m_sprite->images[0][cell.image];
    CTexture* texture = g_renderer->atlas.Find(image, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, palette, record);
    }
    this->geometry.surface->DrawSurface(
      this->geometry.width / 2 + cell.x, this->geometry.height / 2 + cell.y, texture, static_cast<int>(record.u0 * 256.0f),
      static_cast<int>(record.v0 * 256.0f), image->width, image->height, cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
    );
  }
}

// OFFSET: 0x00916640
// FUNCTION: fn_45675
void CUICollectionSystemWnd::AdvanceFrame(int now) {
  if (!this->m_paused && now - this->m_lastTick > this->m_frameDelay) {
    ++this->m_frame;
    if (this->m_frame >= this->m_action->FrameCount(this->animationIndex)) {
      this->m_frame = 0;
    }
    this->m_lastTick = now;
  }
}

// OFFSET: 0x00930A40
// FUNCTION: fn_12691
void CUICollectionSystemWnd::OnLBtnDown(int, int) {
  if (this->animationIndex == 0) {
    this->animationIndex = 1;
    g_modeMgr.GetGameMode()->SendMsg(MM_TRYCOLLECTION, this->collectionId, 0, 0, 0);
  }
}

// OFFSET: 0x00932E20
// FUNCTION: fn_12717
void CUICollectionSystemWnd::OnProcess() {
  this->Invalidate();
  this->CheckFinalFrame(timeGetTime());
}

// OFFSET: 0x009168D0
// FUNCTION: fn_45676
void CUICollectionSystemWnd::CheckFinalFrame(int now) {
  if (this->m_frame == this->m_lastFrame) {
    if (!this->m_paused) {
      this->m_paused = true;
      this->m_lastTick = now;
    }
    if (now - this->m_lastTick > 2000) {
      g_windowMgr.CloseWindow(WID_COLLECTIONSYSTEMWND);
    }
  }
}

// OFFSET: 0x00934740
// FUNCTION: fn_12741
int CUICollectionSystemWnd::SendMsg(UIWindow*, int message, std::intptr_t a, std::intptr_t b, std::intptr_t, std::intptr_t) {
  if (message == UM_SET_TARGET) {
    if (a == 0) {
      this->collectionId = b;
      return 0;
    }
    this->m_lastFrame = b;
    this->m_frame = 0;
    this->m_frameDelay = 200;
  }
  return 0;
}

// OFFSET: 0x00913D70
// FUNCTION: fn_51262
CUICollectionSystemWnd::~CUICollectionSystemWnd() = default;

// OFFSET: 0x007F8EA0
// FUNCTION: fn_09928
void UIRefining_Notice::SetNotice(const char* value, int duration, unsigned char highlight) {
  this->highlight = highlight;
  this->text = value;
  if (duration == 0) {
    this->saved.text = value;
    this->saved.highlight = highlight;
  } else {
    this->expireTick = timeGetTime() + duration;
    if (this->geometry.visible == 0) {
      this->autoShown = 1;
      this->geometry.visible = 1;
    }
  }
  this->Invalidate();
  if (this->parent) {
    this->parent->Invalidate();
  }
}
