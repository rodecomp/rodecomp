#include "Contents/Skills/GraffiSkill.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>
#include <cstdint>
#include <cstring>

// OFFSET: 0x00E4A8F0
// FUNCTION: fn_49285
// OFFSET: 0x00E4ABF0
// FUNCTION: fn_24262
CGraffiSkill::~CGraffiSkill() {
  delete this->m_canvas;
}

// OFFSET: 0x00E4B930
// FUNCTION: fn_24275
void CGraffiSkill::ReleaseTexture() {
  delete this->m_canvas;
}

// OFFSET: 0x00E4BAD0
// FUNCTION: fn_24279
void CGraffiSkill::BuildTexture() {
  this->m_penX = 0;
  this->m_penY = 0;

  this->m_font = g_texMgr.Load("effect\\alpabet.bmp", 0, false, true, false);
  this->m_canvas = g_texMgr.CreateTexture(384, 384, 0, false, false);

  int length = static_cast<int>(std::strlen(this->m_text));
  this->m_penY += (0x90 - length) / 24 * 36;

  int width;
  for (int i = 0; i < length; ++i) {
    unsigned char glyph = static_cast<unsigned char>(this->m_text[i]);
    int x = this->m_penX;
    if (static_cast<unsigned char>(glyph - 'a') <= 25) {
      glyph += 26 - 'a';
      width = 32;
    } else if (static_cast<unsigned char>(glyph - 'A') <= 25) {
      glyph -= 'A';
      width = 32;
    } else if (static_cast<unsigned char>(glyph - '0') <= 9) {
      glyph += 54 - '0';
      width = 32;
    } else if (glyph == '?') {
      glyph = 53;
      width = 16;
    } else if (glyph == '!') {
      glyph = 54;
      width = 16;
    } else if (glyph == ' ') {
      for (int next = i + 1; this->m_text[next] != ' ' && this->m_text[next] != '\0'; ++next) {
        x += 32;
      }

      if (x >= 352) {
        this->m_penY += 36;
        this->m_penX = 0;
        x = 0;
      } else {
        x = this->m_penX;
      }

      glyph = 99;
    } else {
      glyph = 99;
      width = 16;
    }

    if (width + x >= 352) {
      this->m_penY += 36;
      this->m_penX = 0;
      x = 0;
    }

    if (glyph != 99) {
      this->m_canvas->CopyTexture(this->m_font, (glyph & 7) * 32, (glyph >> 3) * 32, 32, 32, x, this->m_penY, width, 32);
      x = this->m_penX;
    }

    x += width;
    this->m_penX = x;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  this->m_angle = mode->scene->player->render.angle;
}

// OFFSET: 0x00E4C2E0
// FUNCTION: fn_24283
bool CGraffiSkill::OnProcess() {
  return true;
}

// OFFSET: 0x00E4FD70
// FUNCTION: fn_24291
void CGraffiSkill::Render(int argument) {
  int cellX = this->m_cellX;
  int cellY = this->m_cellY;
  CGameMode* mode = g_modeMgr.GetGameMode();
  GroundGeometry* ground = mode->scene->ground;
  cellX -= 9;
  cellY -= 9;
  const float sine = ClientSin(this->m_angle / 180.0f * 3.141592f);
  const float cosine = ClientCos(this->m_angle / 180.0f * 3.141592f);

  for (int row = 0; row < 18; ++row) {
    for (int column = 0; column < 18; ++column) {
      const int tileX = cellX + column;
      const int tileY = cellY + row;
      const float column0 = static_cast<float>(column) - 9.0f;
      const float row0 = static_cast<float>(row) - 9.0f;
      const float column1 = static_cast<float>(column + 1) - 9.0f;
      const float row1 = static_cast<float>(row + 1) - 9.0f;
      float uv[8];
      uv[0] = column0 * cosine + row0 * sine;
      uv[1] = -column0 * sine + row0 * cosine;
      uv[2] = column1 * cosine + row0 * sine;
      uv[3] = -column1 * sine + row0 * cosine;
      uv[4] = column0 * cosine + row1 * sine;
      uv[5] = -column0 * sine + row1 * cosine;
      uv[6] = column1 * cosine + row1 * sine;
      uv[7] = -column1 * sine + row1 * cosine;
      uv[0] = 1.0f - (uv[0] + 9.0f) / 18.0f;
      uv[1] = (uv[1] + 9.0f) / 18.0f;
      uv[2] = 1.0f - (uv[2] + 9.0f) / 18.0f;
      uv[3] = (uv[3] + 9.0f) / 18.0f;
      uv[4] = 1.0f - (uv[4] + 9.0f) / 18.0f;
      uv[5] = (uv[5] + 9.0f) / 18.0f;
      uv[6] = 1.0f - (uv[6] + 9.0f) / 18.0f;
      uv[7] = (uv[7] + 9.0f) / 18.0f;
      ground->DrawGridDecal(reinterpret_cast<const float*>(argument), tileX, tileY, 0xFFFFFFFF, *this->m_canvas, uv);
    }
  }
}

// OFFSET: 0x00E50D10
// FUNCTION: fn_24298
void CGraffiSkill::SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) {
  const std::uint64_t id = static_cast<std::uint64_t>(message);
  if (id == 22) {
    this->skillAid = static_cast<std::uint32_t>(b);
    return;
  }

  if (id == 117) {
    std::strcpy(this->m_text, reinterpret_cast<const char*>(static_cast<std::intptr_t>(b)));
    this->m_cellX = static_cast<int>(c);
    this->m_cellY = static_cast<int>(d);
    this->BuildTexture();
    return;
  }

  this->CGameActor::SendMsg(sender, message, b, c, d, 0, 0, 0);
}

#include "Contents/Skills/SkillInfo.h"
#include "Contents/UserData/NormalItemSlots.h"

// INLINED
bool CSkillInfo::MatchesShortcut(const NormalItemSlot* slot) const {
  if (!slot || !this->IsValid()) {
    return false;
  }

  const auto requested = slot->value;
  return requested != 0 && (this->id != slot->itemId || this->level >= requested);
}
