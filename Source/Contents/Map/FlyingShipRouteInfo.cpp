#include "Contents/Map/FlyingShipRouteInfo.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/World/World.h"
#include "Render/Renderer.h"
#include "Render/Projection/ScreenGeometry.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Navigation/UIRoMapWnd.h"

#include <cstring>
#include <map>

// OFFSET: 0x009105F0
// FUNCTION: fn_12503
CFlyingShipRouteInfo::CFlyingShipRouteInfo()
    : unknown_0010(0), unknown_0014(0), segmentIndex(0), segmentProgress(0), segmentLength(0), travelledDistance(0), routeReset(1), routeType(0), lineColor(0),
      m_moving(0), m_routeBuilt(0) {
}

// OFFSET: 0x00910A70
// FUNCTION: fn_12507
RoMapMarker::RoMapMarker(RoMapMarker&& other) noexcept = default;

// OFFSET: 0x0092B000
// FUNCTION: fn_12657
void CFlyingShipRouteInfo::Draw(UIRoMapWnd* wnd) {
  if (this->lineTextureName.empty()) {
    return;
  }

  std::map<std::string, RoMapMarker> targets;
  for (std::size_t i = 0; i < this->entries.size() - 1; ++i) {
    const RoMapMarker& from = this->entries[i];
    const RoMapMarker& entry = this->entries[i + 1];
    targets.insert(std::pair<const std::string, RoMapMarker>(entry.name, entry));

    DrawScreenLine(
      from.center, entry.center, 2,
      g_texMgr.Load(this->lineTextureName.c_str(), 0, true, true, false), static_cast<std::uint32_t>(this->lineColor)
    );
  }

  const RoMapMarker& from = this->entries[this->segmentIndex];
  const RoMapMarker& to = this->entries[this->segmentIndex + 1];
  wnd->DrawDashedArrow(
    from.center, to.center, 16, 16,
    g_texMgr.Load("유저인터페이스\\worldview_interface\\wv_Airf.bmp", 0, true, true, false), 20,
    g_texMgr.Load("유저인터페이스\\worldview_interface\\wv_airplen32.bmp", 0, true, true, false), this->segmentProgress, 0xFFFFFFFF, 6
  );

  for (std::map<std::string, RoMapMarker>::iterator it = targets.begin(); it != targets.end(); ++it) {
    wnd->DrawMapMarker(it->second, 1);
  }
}

// OFFSET: 0x00C7B790
// FUNCTION: fn_20367
void CWeatherEffect::Play(char kind) {
  if (this->effect) {
    if (this->effect->GetDuration() - this->effect->stateCnt <= 300) {
      return;
    }
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  this->actor = mode->scene->player;

  if (kind == WEATHER_EFFECT_CLOUD) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD2) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD2, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD3) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD3, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD4) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD4, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD5) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD5, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD6) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD6, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD7) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD7, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD8) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD8, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_STARS) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD9, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CLOUD10) {
    this->effect = this->actor->LaunchEffect(EF_CLOUD10, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_CN_METEOR) {
    this->effect = this->actor->LaunchEffect(EF_SU_CN_METEOR, vector3d(), 0.0f);
  } else if (kind == WEATHER_EFFECT_HAMMER_OF_GOD) {
    this->effect = this->actor->LaunchEffect(EF_RL_HAMMER_OF_GOD, vector3d(), 0.0f);
  }
}

