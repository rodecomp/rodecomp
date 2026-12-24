#include "Render/Renderer.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"

#include <algorithm>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <windows.h>

enum HourlyBannerState : char {
  HOURLY_BANNER_HIDDEN = 0,
  HOURLY_BANNER_SHOWING = 1,
  HOURLY_BANNER_FADING_OUT = 2,
};

// GLOBAL: gl_24883
char s_hourlyBannerState;
// GLOBAL: gl_24884
short s_screenShakeStep;
// GLOBAL: gl_24885
int s_hourlyBannerAlpha;

// OFFSET: 0x0055D150
// FUNCTION: fn_02097
float CRenderer::ScaleDistance(float distance) const {
  return (this->viewport.scaleX * distance) / 7.0f;
}

// OFFSET: 0x0055D170
// FUNCTION: fn_02098
float CRenderer::UiScaleX() const {
  return this->viewport.uiScaleX;
}

// OFFSET: 0x0055D180
// FUNCTION: fn_02099
float CRenderer::UiScaleY() const {
  return this->viewport.uiScaleY;
}

// OFFSET: 0x0055A920
// FUNCTION: fn_02081
void CRenderer::DrawBattleFieldIcon() {
  if (g_session.m_score1 < 0 || g_session.m_score2 < 0) {
    return;
  }

  RECT rect;
  rect.left = this->viewport.width - 280;
  rect.top = 26;
  rect.right = this->viewport.width - 232;
  rect.bottom = 74;
  g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, 0xCDFFFFFF, g_texMgr.Load("effect\\사자(A).bmp", 0, false, true, false), UnitTextureRegion());

  rect.left = this->viewport.width - 280;
  rect.top = 84;
  rect.right = this->viewport.width - 232;
  rect.bottom = 132;
  g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, 0xCDFFFFFF, g_texMgr.Load("effect\\독수리(B).bmp", 0, false, true, false), UnitTextureRegion());

  const unsigned char width = g_session.m_score1 > 9 || g_session.m_score2 > 9 ? 2 : 1;
  CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load("이팩트\\RankFont.act"));
  CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("이팩트\\RankFont.spr"));

  int score = g_session.m_score1;
  if (score < 0) {
    score = 0;
  }

  int count = 1;
  if (score > 9) {
    count = 2;
  }

  int digits[3];
  digits[0] = score % 10;
  score /= 10;
  digits[1] = score % 10;

  int x = this->viewport.width - 150;
  for (int i = 0; i < count; ++i) {
    if (width > 1) {
      g_modeMgr.GetGameMode()->DrawActionSprite(x - i * 32 - 25, 50, action, sprite, digits[i], 0, 1.0f, 0.0f, 0xFFFFFFFF, 0x201);
    } else {
      g_modeMgr.GetGameMode()->DrawActionSprite(x - i * 32 - 25 - 32, 50, action, sprite, digits[i], 0, 1.0f, 0.0f, 0xFFFFFFFF, 0x201);
    }
  }

  score = g_session.m_score2;
  if (score < 0) {
    score = 0;
  }

  count = 1;
  if (score > 9) {
    count = 2;
  }

  digits[0] = score % 10;
  score /= 10;
  digits[1] = score % 10;

  x = this->viewport.width - 150;
  for (int i = 0; i < count; ++i) {
    if (width > 1) {
      g_modeMgr.GetGameMode()->DrawActionSprite(x - i * 32 - 25, 108, action, sprite, digits[i], 0, 1.0f, 0.0f, 0xFFFFFFFF, 0x201);
    } else {
      g_modeMgr.GetGameMode()->DrawActionSprite(x - i * 32 - 25 - 32, 108, action, sprite, digits[i], 0, 1.0f, 0.0f, 0xFFFFFFFF, 0x201);
    }
  }
}

// OFFSET: 0x0055A7E0
// FUNCTION: fn_46353
void CRenderer::DrawHourlyBanner() {
  SYSTEMTIME now;
  GetLocalTime(&now);
  if (now.wMinute == 0 && now.wSecond == 0 && s_hourlyBannerState == HOURLY_BANNER_HIDDEN) {
    s_hourlyBannerState = HOURLY_BANNER_SHOWING;
    s_hourlyBannerAlpha = 0;
  } else if (now.wMinute == 0 && now.wSecond >= 10 && s_hourlyBannerState == HOURLY_BANNER_SHOWING) {
    s_hourlyBannerState = HOURLY_BANNER_FADING_OUT;
  } else if (s_hourlyBannerState < HOURLY_BANNER_SHOWING) {
    return;
  }

  CTexture* texture = g_texMgr.Load("유저인터페이스\\T_GameGrade.tga", 0, false, true, false);
  if (texture != nullptr) {
    RECT rect;
    rect.bottom = texture->Height() + 45;
    const int width = this->viewport.width;
    rect.left = width - texture->Width() - 140;
    rect.top = 45;
    rect.right = width - 140;
    if (s_hourlyBannerState == HOURLY_BANNER_SHOWING) {
      if (s_hourlyBannerAlpha < 220) {
        ++s_hourlyBannerAlpha;
      }
    } else if (s_hourlyBannerAlpha > 0) {
      --s_hourlyBannerAlpha;
    } else {
      s_hourlyBannerState = HOURLY_BANNER_HIDDEN;
    }

    const std::uint32_t color = (s_hourlyBannerAlpha << 24) + 0xFFFFFF;
    g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, color, texture, UnitTextureRegion());
  }
}

// OFFSET: 0x0055E840
// FUNCTION: fn_02112
void CRenderer::DrawOverlays() {
  if (g_serviceType == ServiceKorea) {
    this->DrawHourlyBanner();
  }

  if (g_session.showTimer != 0) {
    const float scale = static_cast<float>(this->viewport.height / 700);
    CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load("이팩트\\TimeFont.act"));
    CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("이팩트\\TimeFont.spr"));
    g_modeMgr.GetGameMode()->DrawActionSprite(100, 100, action, sprite, 0, 0, scale * g_depthAverageHalf, 0.0f, 0xFFFFFFFF, 0x201);
    g_modeMgr.GetGameMode()->DrawActionSprite(100, 200, action, sprite, 1, 0, scale, 0.0f, 0xFFFFFFFF, 0x201);
  }

  if (g_session.GetBattleFieldMode() == 1) {
    this->DrawBattleFieldIcon();
  }

  if (!g_serviceOptions.Get(TT_EFFECT_ON_OFF) || g_screenShakeDuration <= 0 || g_screenShakeMode == SCREEN_SHAKE_ILLUSION || !this->LockBackBuffer()) {
    return;
  }

  char* line = static_cast<char*>(std::malloc(this->backBuffer.pitch));
  if (s_screenShakeStep < 2) {
    s_screenShakeStep = 2;
  }

  for (int y = this->viewport.height - 1; y >= 0; --y) {
    char* row = static_cast<char*>(this->backBuffer.pixels) + y * this->backBuffer.pitch;
    unsigned char period;
    if (s_screenShakeStep <= 10) {
      period = static_cast<unsigned char>(s_screenShakeStep);
    } else {
      period = static_cast<unsigned char>(20 - s_screenShakeStep);
    }

    if (y == this->viewport.height - 1) {
      std::memcpy(line, row, this->backBuffer.pitch);
    }

    if (y % period == 0) {
      std::memcpy(line, row, this->backBuffer.pitch);
    } else {
      const int offset = std::rand() % 8 * 16;
      if (g_screenShakeMode == SCREEN_SHAKE_DEFAULT) {
        std::memcpy(row, line, this->backBuffer.pitch);
      } else if (g_screenShakeMode == SCREEN_SHAKE_DARKNESS) {
        std::memcpy(row + offset, line, this->backBuffer.pitch - offset);
      }
    }
  }

  s_screenShakeStep += 2;
  if (s_screenShakeStep < 2) {
    s_screenShakeStep = 2;
  }
  if (s_screenShakeStep > 16) {
    s_screenShakeStep = 2;
    --g_screenShakeDuration;
    if (g_screenShakeDuration < 0) {
      g_screenShakeDuration = 0;
    }
  }

  std::free(line);
  this->UnlockBackBuffer();
}

// OFFSET: 0x00560A40
// FUNCTION: fn_02161
CRenderer::CRenderer() : viewDirectionX(0), viewDirectionY(0), viewDirectionZ(0) {
  this->frame = 0;
  this->twoPass = 0;
  this->unknown_004C = 0;
  this->commands.Init(1024);
  this->primitives.Init(512);
  this->lightmapped.Init(8192);
  this->vertices.Init(10240);
  this->atlas.Initialize(50);
  this->fog.enabled = 0;
  this->fog.dirty = 1;
  this->fog.supported = 0;
  this->ReserveQueues(1000);
}

// OFFSET: 0x00561690
// FUNCTION: fn_02162
RenderVertexPool::~RenderVertexPool() {
  this->Release();
}

// OFFSET: 0x00562090
// FUNCTION: fn_02175
CRenderer::~CRenderer() = default;

// OFFSET: 0x00562290
// FUNCTION: fn_02177
void RenderVertexPool::Release() {
  for (Block* block : this->m_active) {
    delete block;
  }
  this->m_active.clear();

  for (Block* block : this->m_unused) {
    delete block;
  }
  this->m_unused.clear();
}
