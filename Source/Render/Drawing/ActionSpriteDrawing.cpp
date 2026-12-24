#include "Render/Primitives/RenderPrimitivePool.h"
#include <new>
#include "Client/Input/Mouse.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Client/Mode/CMode.h"
#include "Client/Session/Session.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Math/AffineMatrix.h"

#include <windows.h>
#include <timeapi.h>

namespace {
  struct PrimitivePoolAccess : RenderPrimitivePool {
    // INLINED
  inline RenderPrimitive* AcquireLocal() {
    if (this->m_commands.end() == this->m_current) {
      this->m_commands.emplace_back();
      this->m_current = this->m_commands.end();
      return &this->m_commands.back();
    }

    RenderPrimitive* command = &*this->m_current;
    ++this->m_current;
    new (command) RenderPrimitive;
    return command;
  }
  };
}

// INLINED
static __forceinline void DrawSpriteInl(
  int x, int y, const CActRes* action, const CSprRes* sprite, int animation, int frame, float scale, float angle, std::uint32_t color, int flags
) {
  if (!action || !sprite) {
    return;
  }

  const float align = 0.5f;
  SpriteAtlasRecord record{};
  const ActionFrame& current = action->Frame(animation, frame);
  for (int index = 0; index < current.cellCount; ++index) {
    RenderPrimitive* primitive = static_cast<PrimitivePoolAccess&>(g_renderer->primitives).AcquireLocal();
    RenderVertex* vertices = primitive->quad;
    const SpriteFrameCell& cell = current.Cell(index);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    const float x1 = cell.x * scale * cell.scaleX;
    const float y1 = cell.y * scale * cell.scaleY;
    const float x2 = (cell.x + image->width * (image->doubleWidth + 1) - 1) * scale * cell.scaleX;
    const float y2 = (cell.y + image->height * (image->doubleHeight + 1) - 1) * scale * cell.scaleY;
    CTexture* texture;
    if (cell.imageType == 0) {
      texture = g_renderer->atlas.Find(image, sprite->palette, record);
      if (!texture) {
        texture = g_renderer->atlas.Insert(image, sprite->palette, record);
      }
    } else {
      texture = static_cast<CTexture*>(const_cast<void*>(image->surface));
    }
    primitive->texture = texture;

    if (angle != 0.0f) {
      const float cosine = ClientCosine(static_cast<int>(angle));
      const float sine = ClientSine(static_cast<int>(angle));
      vertices[0].x = x + (x1 * cosine - y1 * sine) + align;
      vertices[0].y = y + (x1 * sine + y1 * cosine) + align;
      vertices[1].x = x + (x2 * cosine - y1 * sine) + align;
      vertices[1].y = y + (x2 * sine + y1 * cosine) + align;
      vertices[2].x = x + (x2 * cosine - y2 * sine) + align;
      vertices[2].y = y + (x2 * sine + y2 * cosine) + align;
      vertices[3].x = x + (x1 * cosine - y2 * sine) + align;
      vertices[3].y = y + (x1 * sine + y2 * cosine) + align;
    } else {
      const int mirrored = cell.mirrored & 1;
      const float x11 = !mirrored ? x1 : x2;
      const float x22 = !mirrored ? x2 : x1;
      vertices[0].x = x + x11 + align;
      vertices[0].y = y + y1 + align;
      vertices[1].x = x + x22 + align;
      vertices[1].y = y + y1 + align;
      vertices[2].x = x + x11 + align;
      vertices[2].y = y + y2 + align;
      vertices[3].x = x + x22 + align;
      vertices[3].y = y + y2 + align;
    }

    vertices[0].z = 0.000001f;
    vertices[0].rhw = 0.999999f;
    vertices[0].u = record.u0;
    vertices[0].v = record.v0;
    vertices[0].diffuse = color;
    vertices[1].z = 0.000001f;
    vertices[1].rhw = 0.999999f;
    vertices[1].u = record.u1;
    vertices[1].v = record.v0;
    vertices[1].diffuse = color;
    vertices[2].z = 0.000001f;
    vertices[2].rhw = 0.999999f;
    vertices[2].u = record.u0;
    vertices[2].v = record.v1;
    vertices[2].diffuse = color;
    vertices[3].z = 0.000001f;
    vertices[3].rhw = 0.999999f;
    vertices[3].u = record.u1;
    vertices[3].v = record.v1;
    vertices[3].diffuse = color;

    g_renderer->Submit(primitive, flags);
  }
}

// OFFSET: 0x00AD5480
// FUNCTION: fn_52118
void CMode::DrawQuitBlockedIcon() {
  if (g_session.quitBlocked == 1 && g_session.quitAllowed != 1) {
    const int height = g_renderer->viewport.height;
    const RECT rect = {113, height - 24, 136, height - 1};
    this->DrawTexture(rect, 0, 0.0999f, 0xEEFFFFFF, g_texMgr.Load("유저인터페이스\\item\\발뭉.bmp", 0, false, true, false), UnitTextureRegion());
  }
}

// OFFSET: 0x00AD5520
// FUNCTION: fn_17824
void CMode::DrawCursor() {
  CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load("cursors.act"));
  CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("cursors.spr"));
  const std::uint32_t ticks = (timeGetTime() - this->cursorTick) / 24;
  action->Speed(this->cursorAction);
  unsigned divisor;
  switch (this->cursorAction) {
  case CURSOR_ACTION_BUTTON:
    divisor = 4;
    break;
  case CURSOR_ACTION_ATTACK:
    divisor = 20;
    break;
  case CURSOR_ACTION_WARP:
    divisor = 10;
    break;
  case CURSOR_ACTION_PICKUP:
    divisor = 1;
    break;
  case CURSOR_ACTION_SKILL:
    divisor = 6;
    break;
  case CURSOR_ACTION_SKILL_TARGET:
    divisor = 3;
    break;
  case CURSOR_ACTION_MOVE_BLOCKED:
    divisor = 2;
    break;
  default:
    divisor = 4;
    break;
  }

  switch (this->cursorAction) {
  case CURSOR_ACTION_BUTTON:
  case CURSOR_ACTION_PICKUP:
    if (g_mouse.buttons[0] != MOUSE_BUTTON_IDLE) {
      const unsigned frame = ticks / divisor;
      this->cursorActionFrame = frame % action->FrameCount(this->cursorAction);
      if (frame / action->FrameCount(this->cursorAction) >= 1) {
        this->cursorActionFrame = action->FrameCount(this->cursorAction) - 1;
      }
    } else {
      this->cursorTick = timeGetTime();
      this->cursorActionFrame = 0;
    }
    break;
  case CURSOR_ACTION_INTERACT:
    this->cursorActionFrame = ticks / divisor % action->FrameCount(this->cursorAction);
    if (ticks / divisor / action->FrameCount(this->cursorAction) >= 1) {
      this->cursorActionFrame = action->FrameCount(this->cursorAction) - 1;
    }
    break;
  default:
    this->cursorActionFrame = ticks / divisor % action->FrameCount(this->cursorAction);
    break;
  }

  g_windowMgr.SendNotice(UIM_SET_CURSOR_ACTION_FRAME, this->cursorActionFrame, 0, 0, 0, 0);
  const int y = static_cast<int>(g_mouse.y + this->cursorOffsetY);
  const int x = static_cast<int>(g_mouse.x + this->cursorOffsetX);
  DrawSpriteInl(x, y, action, sprite, this->cursorAction, this->cursorActionFrame, 1.0f, 0.0f, 0xFAFFFFFF, 0x205);
}

// OFFSET: 0x00AD5A70
// FUNCTION: fn_17825
void CMode::DrawActionSprite(
  int x, int y, const CActRes* action, const CSprRes* sprite, int animation, int frame, float scale, float angle, std::uint32_t color, int flags
) {
  DrawSpriteInl(x, y, action, sprite, animation, frame, scale, angle, color, flags);
}
