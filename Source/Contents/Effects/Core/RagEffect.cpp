#include "Render/Primitives/RenderPrimitivePool.h"
#include <new>
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Jobs/JobId.h"
#include "Render/Primitives/RenderQueues.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Resource/Resource.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Renderer.h"
#include "Contents/Actors/GroundScope.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Resource/Effects/EZeffectResource.h"
#include "Resource/World/TerrainResource.h"
#include "Render/Textures/Texture.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Actors/Npc.h"
#include "Render/Primitives/TextureQuad.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Client/Application/ErrorDialog.h"
#include "Render/DeviceContext/DCSurface.h"
#include <algorithm>
#include <atomic>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <sstream>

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
static RagEffectFaceVertex ProjectFaceVertex(const float* view, const vector3d& position) {
  RagEffectFaceVertex vertex;
  g_renderer->Project(&position.x, view, reinterpret_cast<RenderVertex&>(vertex));
  return vertex;
}

// OFFSET: 0x00BF84B0
// FUNCTION: fn_20007
CRagEffect::CRagEffect() {
  this->visibilityFlags = 0;
  this->parent = nullptr;
  this->count = 0;
  this->stateCnt = 0;
  this->type = 0;
  this->level = 1;
  this->flag = 0;
  this->defZ = 0;
  this->isDirection = 0;
  this->deltaPos = {0.0f, 0.0f, 0.0f};
  this->deltaPos2 = {0.0f, 0.0f, 0.0f};
  this->deltaPos3 = {0.0f, 0.0f, 0.0f};
  this->resource = nullptr;
  this->resourceData = nullptr;
  this->currentLayer = 0;
  std::memset(this->currentKey, 0, sizeof(this->currentKey));
  std::memset(this->vertices, 0, sizeof(this->vertices));
  *(this->colorChannels + 0) = -1;
  *(this->colorChannels + 1) = -1;
  *(this->colorChannels + 2) = -1;
  *(this->colorChannels + 3) = -1;
  this->loopCount = 0;
  this->loopLimit = 0;
  this->forceRender = 0;
  this->lastPrim = nullptr;
  this->tag = 0;
}

// OFFSET: 0x00BF8AC0
// FUNCTION: fn_20011
CRagEffect::~CRagEffect() {
  if (!this->primList.empty()) {
    for (auto it = this->primList.begin(); it != this->primList.end(); ++it) {
      (*it)->HandleMasterMessage(nullptr, 24, 0, 0, 0, 0, 0, 0, 0);
    }

    this->primList.erase(this->primList.begin(), this->primList.end());
  }

  if (this->parent) {
    this->parent->SendMsg(this, AM_EFFECT_DEAD, 0, 0, 0, 0, 0, 0);
  }

  if (this->resource) {
    this->resource->Unlock();
  }
}

// INLINED
static vector3d RotatedForward(const float* matrix, float distance) {
  return {
    ((matrix[3] * 0.0f + matrix[0] * 0.0f) + matrix[6] * distance) + matrix[9],
    ((matrix[4] * 0.0f + matrix[1] * 0.0f) + matrix[7] * distance) + matrix[10],
    ((matrix[5] * 0.0f + matrix[2] * 0.0f) + matrix[8] * distance) + matrix[11]
  };
}

// INLINED
static void MatrixMult(vector3d& result, const vector3d& v, const float* m) {
  result.x = v.x * m[0] + v.y * m[3] + v.z * m[6] + m[9];
  result.y = v.x * m[1] + v.y * m[4] + v.z * m[7] + m[10];
  result.z = v.x * m[2] + v.y * m[5] + v.z * m[8] + m[11];
}

// INLINED
static void TransformVector(vector3d& result, const vector3d& v, const float* m) {
  float x = v.y * m[3];
  x += v.x * m[0];
  x += v.z * m[6];
  x += m[9];
  result.x = x;
  float y = v.y * m[4];
  y += v.x * m[1];
  y += v.z * m[7];
  y += m[10];
  result.y = y;
  float z = v.y * m[5];
  z += v.x * m[2];
  z += v.z * m[8];
  z += m[11];
  result.z = z;
}

// INLINED
static void PlayEffectWave(const CRagEffect& effect, const char* name) {
  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  g_soundMgr->PlayWave(
    name, effect.placement.position.x - player->placement.position.x, 0.0f, effect.placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
  );
}

// INLINED
template <int Site>
static inline void PlayEffectWaveAt(const CRagEffect& effect, const char* name, float height) {
  const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
  g_soundMgr->PlayWave(name, effect.placement.position.x - player.x, height, effect.placement.position.z - player.z, 250, 40, 1.0f, 0);
}

// INLINED
static int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}

// INLINED
static RagEffectFaceVertex ProjectToScreen(const matrix& view, const vector3d& position) {
  RagEffectFaceVertex vertex;
  g_renderer->Project(&position.x, view.values, reinterpret_cast<RenderVertex&>(vertex));
  return vertex;
}

// INLINED
static std::string GetMapName(const CGameMode* mode) {
  return mode->mapName;
}

// INLINED
static int ClampedRandomAtZero(int range) {
  const int value = rand() % range;
  if (value < 0) {
    return 0;
  }
  return value;
}

// INLINED
static void CopyVector(vector3d& to, const vector3d& from) {
  to = from;
}

// INLINED
template <int Site>
static inline std::list<CGameObject*>& WorldObjects() {
  return g_modeMgr.GetGameMode()->scene->objects;
}

// INLINED
static bool HasTint(const CRenderObject& parent) {
  return parent.render.savedTintChannels.alpha != 0;
}

// INLINED
static inline void SetBlendedTint(CRenderObject& target, const CRenderObject& parent, const vector3d& color) {
  target.SetColor(
    -1, static_cast<int>(parent.render.targetTintChannels.red + color.x) >> 1, static_cast<int>(parent.render.targetTintChannels.green + color.y) >> 1,
    static_cast<int>(parent.render.targetTintChannels.blue + color.z) >> 1
  );
}

// OFFSET: 0x00C11C60
// FUNCTION: fn_20039
__declspec(safebuffers) void CRagEffect::Endure() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex screen{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, screen);
  this->tlvertX = screen.x;
  this->tlvertY = screen.y;

  if (this->stateCnt == 0) {
    PlayEffectWaveAt<0>(*this, "effect\\EF_Endure.wav", 0.0f);

    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->pattern |= 2;
    this->lastPrim->deltaPos2.y = -20.0f;
    this->lastPrim->widthSize = 150.0f;
    this->lastPrim->heightSize = 150.0f;
    this->lastPrim->widthSpeed = -5.0f;
    this->lastPrim->heightSpeed = -5.0f;
    this->lastPrim->chCnt = this->lastPrim->duration - 35;
    CEffectPrim& shrinkWidth = *this->lastPrim;
    shrinkWidth.widthAccel = -shrinkWidth.widthSpeed / shrinkWidth.chCnt;
    CEffectPrim& shrinkHeight = *this->lastPrim;
    shrinkHeight.heightAccel = -shrinkHeight.heightSpeed / shrinkHeight.chCnt;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\endure.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }

  if (this->stateCnt >= 50) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;
  const float heading = static_cast<float>(ClampedRandom(360));
  this->lastPrim->roll = heading;
  this->lastPrim->longitude = heading;
  this->lastPrim->speed = -4.0f;
  CEffectPrim& streak = *this->lastPrim;
  streak.accel = -(streak.speed / static_cast<float>(streak.duration));
  this->lastPrim->widthSize = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
  this->lastPrim->heightSize = static_cast<float>(ClampedRandom(20) + 30);
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;

  const float radius = static_cast<float>(ClampedRandom(40) + 100);
  this->lastPrim->deltaPos2.x = ClientSine(static_cast<int>(this->lastPrim->longitude)) * radius;
  this->lastPrim->deltaPos2.y = ClientCosine(static_cast<int>(this->lastPrim->longitude)) * -radius;
  this->lastPrim->deltaPos2.y -= 20.0f;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
}

// OFFSET: 0x00C121A0
// FUNCTION: fn_20040
void CRagEffect::BloodDrain() {
  if (this->stateCnt != 0) {
    return;
  }

  vector3d origin{0.0f, 0.0f, 0.0f};
  for (int angle = -90; angle < 180; angle += 90) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLESPLINE, origin);
    this->lastPrim->duration = 60;
    this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
    this->lastPrim->radius = this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z);
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    this->lastPrim->longitude = -this->lastPrim->render.angle;
    const float speed = this->lastPrim->radius / this->lastPrim->duration;
    this->lastPrim->speed = speed + speed;
    this->lastPrim->gravSpeed = 2.0f;
    const float rise = -(this->lastPrim->gravSpeed / this->lastPrim->duration);
    this->lastPrim->gravAccel = rise + rise;
    this->lastPrim->latiSpeed = -2.0f;
    const float spread = -(this->lastPrim->latiSpeed / this->lastPrim->duration);
    this->lastPrim->latiAccel = spread + spread;
    this->lastPrim->roll = static_cast<float>(angle);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    const vector3d forward{0.0f, 0.0f, 1.0f};
    MatrixMult(this->lastPrim->deltaPos3, forward, this->lastPrim->transform.values);
    this->lastPrim->rotAxis[0] = this->lastPrim->deltaPos3.x;
    this->lastPrim->rotAxis[1] = this->lastPrim->deltaPos3.y;
    this->lastPrim->rotAxis[2] = this->lastPrim->deltaPos3.z;
    this->lastPrim->red = 100;
    this->lastPrim->green = 100;
    this->lastPrim->blue = 250;
    this->lastPrim->size = 1.7f;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 7;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C14510
// FUNCTION: fn_20046
void CRagEffect::FireBall() {
  const int frame = this->stateCnt;

  if (frame != 20 && frame != 24 && frame != 28 && frame != 32) {
    return;
  }

  PlayEffectWaveAt<1>(*this, "effect\\EF_FireBall.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 20;
  this->lastPrim->pattern |= 0x120u;
  this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
  this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->longitude = -this->lastPrim->render.angle;
  this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;

  if (this->lastPrim->render.angle < 0.0f) {
    this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
  }

  this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->size = 1.3f;
  this->lastPrim->animSpeed = 1;

  if (this->stateCnt != 20) {
    this->lastPrim->red = 246;
    this->lastPrim->green = 199;
    this->lastPrim->blue = 76;

    if (this->stateCnt == 24) {
      this->lastPrim->alpha = 180.0f;
    } else if (this->stateCnt == 28) {
      this->lastPrim->alpha = 130.0f;
    } else {
      this->lastPrim->alpha = 80.0f;
    }
  }

  this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
  this->lastPrim->SetActionName("이팩트\\fireball.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C147D0
// FUNCTION: fn_20047
void CRagEffect::FireSparks() {
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->pattern |= 4u;
  this->lastPrim->pattern |= 0x80u;
  this->lastPrim->duration = 140;
  this->duration = 140;
  this->lastPrim->speed = static_cast<float>(ClampedRandom(35) + 15) / 100.0f;
  this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
  this->lastPrim->latitude = static_cast<float>(ClampedRandom(360));
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  const float* m = this->lastPrim->transform.values;
  const float distance = static_cast<float>(ClampedRandom(13) + 2);
  vector3d forward;
  const vector3d local{0.0f, 0.0f, distance};
  float x = local.y * m[3];
  x += local.x * m[0];
  x += local.z * m[6];
  forward.x = x + m[9];
  float y = local.x * m[1];
  y += local.y * m[4];
  y += local.z * m[7];
  forward.y = y + m[10];
  float z = local.y * m[5];
  z += local.x * m[2];
  z += local.z * m[8];
  forward.z = z + m[11];
  CEffectPrim& moving = *this->lastPrim;
  moving.deltaPos2.x = forward.x + 0.0f;
  moving.deltaPos2.y = forward.y - 10.0f;
  moving.deltaPos2.z = forward.z + 0.0f;
  this->lastPrim->chCnt = ClampedRandom(25) + 5;
  this->lastPrim->size = static_cast<float>(ClampedRandom(70) + 30) / 100.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 80.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 1.5f;
  this->lastPrim->alphaCycle = 1;
  this->lastPrim->colorCycleIndex = 0;
  this->lastPrim->chPoint.push_back(40.0f);
  this->lastPrim->chVal1.push_back(120.0f);
  this->lastPrim->chVal2.push_back(200.0f);
  this->lastPrim->chPoint.push_back(100.0f);
  this->lastPrim->chVal1.push_back(0.0f);
  this->lastPrim->chVal2.push_back(80.0f);
  this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
  this->lastPrim->SetActionName("이팩트\\particle1.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C15AB0
// FUNCTION: fn_20053
void CRagEffect::FrostDiver2() {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<2>(*this, "effect\\EF_FrostDiver2.wav", 0.0f);

  vector3d origin{0.0f, 0.0f, 0.0f};
  for (int index = 0; index < 8; ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, origin);
    this->lastPrim->duration = 40;
    this->lastPrim->pattern |= 1u;
    const int angle = ClampedRandom(360);
    const float length = static_cast<float>(ClampedRandom(4) + 1) / 10.0f;
    const float sine = ClientSine(angle);
    const float cosine = ClientCosine(angle);
    vector3d& drift = this->lastPrim->deltaPos2;
    drift.y = 30.0f;
    drift.x = sine * length;
    drift.z = -length * cosine;
    this->lastPrim->size = static_cast<float>(ClampedRandom(250) + 100) / 100.0f;
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(100) + 200) / 10.0f;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(20) + 80);
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    CEffectPrim& copy = *this->lastPrim;
    copy.rotTransform = copy.transform;
    this->lastPrim->speed = 3.0f;
    CEffectPrim& slow = *this->lastPrim;
    const float decay = -(slow.speed / slow.duration);
    slow.accel = decay + decay;
    this->lastPrim->chCnt = 20;
    this->lastPrim->alpha = 200.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ice.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C15E40
// FUNCTION: fn_20054
void CRagEffect::FrostDiver(char type) {
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0) {
    return;
  }

  if (this->stateCnt == 0) {
    this->Face(this->deltaPos.x, this->deltaPos.z);
    matrix rotation;
    rotation.MakeYRotation(GetRadian(static_cast<int>(-this->render.angle)));
    this->deltaPos2.MatrixMult(vector3d(0.0f, 0.0f, 5.0f), rotation);
    this->deltaPos3 -= this->deltaPos2;
    this->deltaPos2.MatrixMult(vector3d(0.0f, 0.0f, 2.0f), rotation);
  }

  if (this->flag != 0) {
    return;
  }

  const vector3d saved = this->placement.position;
  this->placement.position = this->placement.position + this->deltaPos3;

  if (this->CalcDist(this->deltaPos.x, this->deltaPos.z) <= 2.5f) {
    this->flag = 1;
  }

  this->placement.position = saved;
  this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;
  this->lastPrim->pattern |= 1u;
  if (type == 3) {
    this->lastPrim->slots[0].flag1[0] = 3;
  } else {
    this->lastPrim->slots[0].flag1[0] = 0;
  }
  const int angle = ClampedRandom(360);
  const float distance = static_cast<float>(ClampedRandom(10) + 5) / 10.0f;
  const float sine = ClientSine(angle);
  const float cosine = ClientCosine(angle);
  this->lastPrim->deltaPos2.Set(distance * sine, 30.0f, -distance * cosine);
  this->lastPrim->deltaPos2 += this->deltaPos3;
  this->lastPrim->size = static_cast<float>(ClampedRandom(40) + 60) / 100.0f;
  this->lastPrim->heightSize = static_cast<float>(ClampedRandom(30) + 150) / 10.0f;
  this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
  this->lastPrim->latitude = static_cast<float>(ClampedRandom(30) + 75);
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->rotTransform = this->lastPrim->transform;
  this->lastPrim->speed = 3.0f;
  this->lastPrim->accel = -(this->lastPrim->speed / this->lastPrim->duration) * 2.0f;
  this->lastPrim->chCnt = 20;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ice.tga", 0, false, true, false);
  this->deltaPos3 -= this->deltaPos2;
}

// OFFSET: 0x00C16C70
// FUNCTION: fn_20058
void CRagEffect::GrimTooth() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<3>(*this, "effect\\EF_FrostDiver.wav", 0.0f);
    this->Face(this->deltaPos.x, this->deltaPos.z);
    matrix rotation;
    rotation.MakeYRotation(GetRadian(static_cast<int>(-this->render.angle)));
    TransformVector(this->deltaPos2, vector3d{0.0f, 0.0f, 2.0f}, rotation.values);
    this->deltaPos3 -= this->deltaPos2;
  }

  if (this->flag != 0) {
    return;
  }

  if (this->stateCnt % 3 == 0) {
    const vector3d saved = this->placement.position;

    if (this->CalcDist(this->deltaPos.x, this->deltaPos.z) <= 2.5f) {
      this->flag = 1;
    }

    CopyVector(this->placement.position, saved);
    this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->pattern |= 1u;
    this->lastPrim->duration = 40;
    const int angle = ClampedRandom(360);
    rand();
    ClientSine(angle);
    ClientCosine(angle);
    this->lastPrim->deltaPos2 = {0.0f, 20.0f, 0.0f};
    vector3d& velocity = this->lastPrim->deltaPos2;
    velocity.x = this->deltaPos3.x + velocity.x;
    velocity.y = this->deltaPos3.y + velocity.y;
    velocity.z = this->deltaPos3.z + velocity.z;
    this->lastPrim->size = static_cast<float>(ClampedRandom(40) + 60) / 100.0f;
    this->lastPrim->heightSize = 10.0f;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(30) + 75);
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->rotTransform = this->lastPrim->transform;
    this->lastPrim->speed = 3.0f;
    const float decay = -(this->lastPrim->speed / this->lastPrim->duration);
    this->lastPrim->accel = decay + decay;
    this->lastPrim->chCnt = 6;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\stone.bmp", 0, false, true, false);
    this->deltaPos3 -= this->deltaPos2;
  } else {
    this->deltaPos3 -= this->deltaPos2;
  }
}

// OFFSET: 0x00C1B490
// FUNCTION: fn_20071
void CRagEffect::IceWall() {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<4>(*this, "effect\\wizard_icewall.wav", 0.0f);
  this->duration = 9999;

  vector3d origin{0.0f, 0.0f, 0.0f};
  for (int offset = -2; offset < 4; offset += 2) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, origin);
    this->lastPrim->duration = this->duration;
    this->lastPrim->pattern |= 1u;
    const int angle = ClampedRandom(360);
    const float sine = ClientSine(angle);
    const float cosine = ClientCosine(angle);
    vector3d& drift = this->lastPrim->deltaPos2;
    drift.y = 30.0f;
    drift.x = sine * 0.0f;
    drift.z = -static_cast<float>(offset) * cosine;
    this->lastPrim->size = static_cast<float>(ClampedRandom(40) / 100) + 2.5f;
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(100) + 300) / 10.0f;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(6) + 87);
    this->lastPrim->chCnt = 20;
    this->lastPrim->alpha = 200.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->rotTransform = this->lastPrim->transform;
    this->lastPrim->speed = 3.0f;
    const float decay = -(this->lastPrim->speed / 40.0f);
    this->lastPrim->accel = decay + decay;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ice.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C1B8B0
// FUNCTION: fn_20072
__declspec(safebuffers) void CRagEffect::IncAgiDex() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    PlayEffectWaveAt<5>(*this, "effect\\EF_IncAgiDex.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->longitude = 0.0f;
    this->lastPrim->speed = 1.5f;
    CEffectPrim& slow = *this->lastPrim;
    slow.accel = -(slow.speed / static_cast<float>(slow.duration)) * 1.2f;
    this->lastPrim->widthSize = 40.0f;
    this->lastPrim->heightSize = 20.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 200.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\dex_agi_up.bmp", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }

  if ((this->stateCnt & 1) != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 50;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& moving = *this->lastPrim;
  const vector3d forward{0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 2)};
  MatrixMult(moving.deltaPos2, forward, moving.transform.values);
  this->lastPrim->transform.MakeXRotation(GetRadian(90));
  this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 20) / 100.0f;
  this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
  this->lastPrim->heightSize = 0.18f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 200.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
}

// OFFSET: 0x00C1BDC0
// FUNCTION: fn_20073
__declspec(safebuffers) void CRagEffect::IncAgility() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    PlayEffectWaveAt<6>(*this, "effect\\EF_IncAgility.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->longitude = 0.0f;
    this->lastPrim->speed = 1.5f;
    this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 1.2f;
    this->lastPrim->widthSize = 40.0f;
    this->lastPrim->heightSize = 20.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 200.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\agi_up.bmp", 0, false, true, false);
    this->lastPrim->slots[0].life = 99;
  }

  if ((this->stateCnt & 1) != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 50;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& moving = *this->lastPrim;
  const vector3d forward{0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 2)};
  MatrixMult(moving.deltaPos2, forward, moving.transform.values);
  this->lastPrim->transform.MakeXRotation(GetRadian(90));
  this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 20) / 100.0f;
  this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
  this->lastPrim->heightSize = 0.18f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 200.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 99;
}

// OFFSET: 0x00C18490
// FUNCTION: fn_20063
void CRagEffect::Hit1() {
  if (this->stateCnt != 0) {
    return;
  }

  int facing = static_cast<int>(180.0f - this->parent->render.angle);

  if (facing < 0) {
    facing += 360;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 10;
  this->lastPrim->longitude = static_cast<float>(facing);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->speed = 0.7f;
  this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
  this->lastPrim->outerSize = 10.0f;
  this->lastPrim->innerSize = 5.0f;
  this->lastPrim->heightSize = 3.5f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);

  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0) {
    return;
  }

  for (int count = 0; count < 2; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(80) + (facing - 40));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    vector3d& forward = this->lastPrim->deltaPos3;
    MatrixMult(forward, {0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, this->lastPrim->transform.values);
    this->lastPrim->deltaPos2 = {this->lastPrim->deltaPos3.x + 0.0f, this->lastPrim->deltaPos3.y - 10.0f, this->lastPrim->deltaPos3.z + 0.0f};
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    this->lastPrim->duration = ClampedRandom(24) + 6;
    this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }

  for (int count = 0; count < 2; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEGRAVITY, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(80) + (facing + 140));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    vector3d& forward = this->lastPrim->deltaPos3;
    MatrixMult(forward, {0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, this->lastPrim->transform.values);
    this->lastPrim->deltaPos2 = {this->lastPrim->deltaPos3.x + 0.0f, this->lastPrim->deltaPos3.y - 10.0f, this->lastPrim->deltaPos3.z + 0.0f};
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->duration = ClampedRandom(24) + 6;
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
    this->lastPrim->gravSpeed = -static_cast<float>(ClampedRandom(90) + 30) / 100.0f;
    this->lastPrim->gravAccel = -(this->lastPrim->gravSpeed / static_cast<float>(this->lastPrim->duration) * 2.0f);
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C18D90
// FUNCTION: fn_20064
__declspec(safebuffers) void CRagEffect::Hit2(int option) {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex screen{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, screen);
  this->tlvertX = screen.x;
  this->tlvertY = screen.y;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<7>(*this, "effect\\EF_hit2.wav", 0.0f);

  int index = 0;

  for (float degree = 0.0f; degree < 360.0f; degree += 45.0f, ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->pattern = 1;
    this->lastPrim->duration = ClampedRandom(20) + 10;
    const float heading = (degree - 15.0f) + static_cast<float>(ClampedRandom(30));
    this->lastPrim->roll = heading;
    this->lastPrim->longitude = heading;
    this->lastPrim->speed = static_cast<float>(ClampedRandom(45) + 5) / 10.0f;
    CEffectPrim& moving = *this->lastPrim;
    moving.accel = -(moving.speed / static_cast<float>(moving.duration)) * 0.5f;
    this->lastPrim->widthSize = static_cast<float>(ClampedRandom(15) + 5);
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(20) + 20);
    CEffectPrim& narrowing = *this->lastPrim;
    narrowing.widthSpeed = -(narrowing.widthSize / static_cast<float>(narrowing.duration));
    this->lastPrim->heightSpeed = 1.5f;
    this->lastPrim->heightAccel = 0.25f;

    const float spread = static_cast<float>(ClampedRandom(5));
    this->lastPrim->deltaPos2.x = ClientSine(static_cast<int>(degree)) * spread;
    this->lastPrim->deltaPos2.y = ClientCosine(static_cast<int>(degree)) * -spread;
    this->lastPrim->deltaPos2.y -= 20.0f;

    if (option != 0) {
      this->lastPrim->red = 120;
      this->lastPrim->green = 120;
    }

    this->lastPrim->alpha = 0.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha * 0.125f;
    this->lastPrim->slots[0].life = 0;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    if ((index & 1) == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\lens1.tga", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\lens2.tga", 0, false, true, false);
    }
  }
}

// OFFSET: 0x00C191D0
// FUNCTION: fn_20065
void CRagEffect::Hit3() {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<8>(*this, "effect\\EF_hit3.wav", 0.0f);

  int facing = static_cast<int>(180.0f - this->parent->render.angle);

  if (facing < 0) {
    facing += 360;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 15;
  this->lastPrim->longitude = static_cast<float>(facing);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->speed = 0.7f;
  CEffectPrim& smallRing = *this->lastPrim;
  smallRing.accel = -(smallRing.speed / static_cast<float>(smallRing.duration)) * 0.5f;
  this->lastPrim->outerSize = 1.5f;
  this->lastPrim->innerSize = 1.5f;
  this->lastPrim->heightSpeed = 0.5f;
  this->lastPrim->heightAccel = 0.2f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\lens2.tga", 0, false, true, false);

  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 15;
  this->lastPrim->longitude = static_cast<float>(facing);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->speed = 0.7f;
  CEffectPrim& wideRing = *this->lastPrim;
  wideRing.accel = -(wideRing.speed / static_cast<float>(wideRing.duration)) * 0.5f;
  this->lastPrim->outerSize = 4.0f;
  this->lastPrim->innerSize = 1.5f;
  this->lastPrim->heightSpeed = 0.25f;
  this->lastPrim->heightAccel = 0.2f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\lens2.tga", 0, false, true, false);

  for (int count = 0; count < 8; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(80) + (facing - 40));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    CEffectPrim& launched = *this->lastPrim;
    MatrixMult(launched.deltaPos3, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, launched.transform.values);
    CEffectPrim& placed = *this->lastPrim;
    placed.deltaPos2 = {placed.deltaPos3.x + 0.0f, placed.deltaPos3.y - 10.0f, placed.deltaPos3.z + 0.0f};
    this->lastPrim->speed = static_cast<float>(ClampedRandom(120) + 80) / 100.0f;
    this->lastPrim->duration = ClampedRandom(24) + 6;
    CEffectPrim& braking = *this->lastPrim;
    braking.accel = -(braking.speed / static_cast<float>(braking.duration)) * 0.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    CEffectPrim& fading = *this->lastPrim;
    fading.sizeSpeed = -(fading.size / static_cast<float>(fading.duration));
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C19980
// FUNCTION: fn_20066
__declspec(safebuffers) void CRagEffect::Hit4() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<9>(*this, "effect\\EF_hit4.wav", 0.0f);
  int direction = static_cast<int>(180.0f - this->parent->render.angle);
  if (direction < 0) {
    direction += 360;
  }
  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 15;
  this->lastPrim->longitude = static_cast<float>(direction);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->speed = 0.7f;
  CEffectPrim& slow = *this->lastPrim;
  slow.accel = -(slow.speed / slow.duration) * 0.5f;
  this->lastPrim->outerSize = 4.0f;
  this->lastPrim->innerSize = 0.5f;
  this->lastPrim->heightSpeed = 0.25f;
  this->lastPrim->heightAccel = 0.15f;
  const int lifetime = this->lastPrim->duration;
  this->lastPrim->fadeOutCnt = lifetime - lifetime / 3;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  CTexture* texture = g_texMgr.Load("effect\\lens2.tga", 0, false, true, false);
  this->lastPrim->textures[0] = texture;

  for (int count = 0; count < 5; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(direction - 40 + ClampedRandom(80));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    CEffectPrim& spark = *this->lastPrim;
    MatrixMult(spark.deltaPos3, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, spark.transform.values);
    CEffectPrim& moving = *this->lastPrim;
    moving.deltaPos2 = {moving.deltaPos3.x + 0.0f, moving.deltaPos3.y - 10.0f, moving.deltaPos3.z + 0.0f};
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    this->lastPrim->duration = ClampedRandom(24) + 6;
    CEffectPrim& fading = *this->lastPrim;
    fading.accel = -(fading.speed / fading.duration) * 0.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    CEffectPrim& shrinking = *this->lastPrim;
    shrinking.sizeSpeed = -(shrinking.size / shrinking.duration);
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C3B2E0
// FUNCTION: fn_20106
void CRagEffect::SoulStrike(char F1) {
  int base = 0;
  int step = 0;
  int total = 0;

  switch (this->count) {
  case 1:
    total = 1;
    base = 0;
    step = 1;
    break;
  case 2:
    total = 2;
    step = 180;
    base = -90;
    break;
  case 3:
    total = 3;
    step = 90;
    base = -90;
    break;
  case 4:
    total = 4;
    step = 60;
    base = -90;
    break;
  case 5:
    total = 5;
    step = 45;
    base = -90;
    break;
  case 6:
    total = 6;
    step = 30;
    base = -90;
    break;
  case 7:
    total = 7;
    step = 25;
    base = -90;
    break;
  default:
    break;
  }

  int dist = 11;
  int delay = 5;

  if ((this->stateCnt + delay) % dist != 0 || (this->stateCnt + delay) / dist > total) {
    return;
  }

  const int angle = base + (this->stateCnt + delay) / dist * step;
  PlayEffectWaveAt<10>(*this, "effect\\EF_SoulStrike.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLESPLINE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->radius = this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->longitude = -this->lastPrim->render.angle;
  this->lastPrim->speed = this->lastPrim->radius / this->lastPrim->duration;
  this->lastPrim->gravSpeed = 3.5f;
  const float rise = -(this->lastPrim->gravSpeed / this->lastPrim->duration);
  this->lastPrim->gravAccel = rise + rise;
  this->lastPrim->latiSpeed = -2.0f;
  const float spread = -(this->lastPrim->latiSpeed / this->lastPrim->duration);
  this->lastPrim->latiAccel = spread + spread;
  this->lastPrim->roll = static_cast<float>(angle);
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  const vector3d forward{0.0f, 0.0f, 1.0f};
  MatrixMult(this->lastPrim->deltaPos3, forward, this->lastPrim->transform.values);
  this->lastPrim->rotAxis[0] = this->lastPrim->deltaPos3.x;
  this->lastPrim->rotAxis[1] = this->lastPrim->deltaPos3.y;
  this->lastPrim->rotAxis[2] = this->lastPrim->deltaPos3.z;
  this->lastPrim->size = 2.75f;
  if (F1 == 0) {
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
  } else {
    this->lastPrim->SetSpriteName("이팩트\\particle5.spr");
    this->lastPrim->SetActionName("이팩트\\particle5.act");
  }

  this->lastPrim->numSegment = 12;
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C3B730
// FUNCTION: fn_20107
void CRagEffect::SpearBmr() {
  const int frame = this->stateCnt;

  if (frame != 0 && frame != 4 && frame != 8 && frame != 12) {
    return;
  }

  PlayEffectWaveAt<11>(*this, "effect\\EF_FireBall.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 15;
  this->lastPrim->pattern |= 0x120u;
  this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
  this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->longitude = -this->lastPrim->render.angle;
  this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;

  if (this->lastPrim->render.angle < 0.0f) {
    this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
  }

  this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->size = 1.0f;
  this->lastPrim->animSpeed = 1;

  if (this->stateCnt != 0) {
    if (this->stateCnt == 4) {
      this->lastPrim->alpha = 180.0f;
    } else if (this->stateCnt == 8) {
      this->lastPrim->alpha = 130.0f;
    } else {
      this->lastPrim->alpha = 80.0f;
    }
  }

  const int direction = this->Get8Dir2(this->parent->render.angle, 1);
  this->SetAction(direction, 1, 1);
  this->lastPrim->SetSpriteName("이팩트\\창.spr");
  this->lastPrim->SetActionName("이팩트\\창.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C3BD40
// FUNCTION: fn_20109
void CRagEffect::SprayPond() {
  if (this->stateCnt == 0) {
    for (int angle = 0; angle < 360; angle += 45) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->pattern = 2;
      this->lastPrim->duration = 130;
      this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(angle + 22.5f)));
      const vector3d edge = RotatedForward(this->lastPrim->transform.values, 12.2f);
      this->lastPrim->deltaPos2 = vector3d{edge.x + 0.0f, edge.y - 2.0f, edge.z + 0.0f};
      this->lastPrim->rotTransform.MakeYRotation(GetRadian(static_cast<int>(angle + 90 + 22.5f)));
      this->lastPrim->alpha = 120.0f;
      this->lastPrim->widthSize = 5.0f;
      this->lastPrim->heightSize = 2.7f;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\pond_water.bmp", 0, false, true, false);
    }
  }

  if (this->stateCnt % 10 == 0) {
    for (int angle = 0; angle < 360; angle += 45) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 30;
      this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(angle + 22.5f)));
      MatrixMult(this->lastPrim->deltaPos2, vector3d{0.0f, 0.0f, 13.8f}, this->lastPrim->transform.values);
      this->lastPrim->rotTransform.MakeZRotation(GetRadian(90));
      this->lastPrim->rotTransform.AppendYRotation(GetRadian(static_cast<int>(angle + 90 + 22.5f)));
      this->lastPrim->alpha = 100.0f;
      this->lastPrim->fadeOutCnt = 0;
      this->lastPrim->widthSize = 5.5f;
      this->lastPrim->heightSize = 1.0f;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
    }
  }

  if (this->stateCnt % 20 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 25;
    this->lastPrim->radius = 13.0f;
    this->lastPrim->arcAngle = 10.0f;
    this->lastPrim->size = 1.25f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->radiusSpeed = 0.25f;
    this->lastPrim->radiusAccel = -(this->lastPrim->radiusSpeed / this->lastPrim->duration);
    this->lastPrim->alpha = 100.0f;
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_center.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C3F440
// FUNCTION: fn_20120
void CRagEffect::WaterBall2() {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<12>(*this, "effect\\wizard_waterball_chulung.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLESPLINE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->SetSpriteName("이팩트\\Waterball.spr");
  this->lastPrim->SetActionName("이팩트\\Waterball.act");
  this->lastPrim->duration = 40;
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->radius = this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->longitude = -this->lastPrim->render.angle;
  this->lastPrim->speed = this->lastPrim->radius / this->lastPrim->duration;
  this->lastPrim->gravSpeed = 3.5f;
  const float rise = -(this->lastPrim->gravSpeed / this->lastPrim->duration);
  this->lastPrim->gravAccel = rise + rise;
  this->lastPrim->latiSpeed = -2.0f;
  const float spread = -(this->lastPrim->latiSpeed / this->lastPrim->duration);
  this->lastPrim->latiAccel = spread + spread;
  this->lastPrim->roll = 0.0f;
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  MatrixMult(this->lastPrim->deltaPos3, vector3d{0.0f, 0.0f, 1.0f}, this->lastPrim->transform.values);
  this->lastPrim->rotAxis[0] = this->lastPrim->deltaPos3.x;
  this->lastPrim->rotAxis[1] = this->lastPrim->deltaPos3.y;
  this->lastPrim->rotAxis[2] = this->lastPrim->deltaPos3.z;
  this->lastPrim->size = 0.75f;
  this->lastPrim->numSegment = 12;
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C3FE30
// FUNCTION: fn_20124
void CRagEffect::Yufitel(char F1) {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<13>(*this, "effect\\hunter_shockwavetrap.wav", 0.0f);
  }

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x40u;
    this->lastPrim->pattern |= 0x400u;
    this->lastPrim->renderFlag |= 2u;
    this->lastPrim->widthSize = 3.5f;
    this->lastPrim->heightSize = 3.5f;
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle += 360.0f;
    }
    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->deltaPos2.y = -5.0f;
    this->lastPrim->alpha = 170.0f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    if (F1 == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_center.bmp", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\twirl_soft.bmp", 0, false, true, false);
    }

    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    this->lastPrim->pattern = 0x40u;
    this->lastPrim->pattern |= 0x400u;
    this->lastPrim->renderFlag |= 2u;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->widthSize = 4.5f;
    this->lastPrim->heightSize = 4.5f;
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle += 360.0f;
    }
    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->deltaPos2.y = -5.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->totalTexture = 6;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    if (F1 == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_ball_a.bmp", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\thunder_ball_b.bmp", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\thunder_ball_c.bmp", 0, false, true, false);
      this->lastPrim->textures[3] = g_texMgr.Load("effect\\thunder_ball_d.bmp", 0, false, true, false);
      this->lastPrim->textures[4] = g_texMgr.Load("effect\\thunder_ball_e.bmp", 0, false, true, false);
      this->lastPrim->textures[5] = g_texMgr.Load("effect\\thunder_ball_f.bmp", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\twirl_soft.bmp", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\thunder_ball_b.bmp", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\twirl_soft.bmp", 0, false, true, false);
      this->lastPrim->textures[3] = g_texMgr.Load("effect\\thunder_ball_d.bmp", 0, false, true, false);
      this->lastPrim->textures[4] = g_texMgr.Load("effect\\twirl_soft.bmp", 0, false, true, false);
      this->lastPrim->textures[5] = g_texMgr.Load("effect\\thunder_ball_f.bmp", 0, false, true, false);
    }
  }
}

// OFFSET: 0x00C40E70
// FUNCTION: fn_20132
void CRagEffect::AirTexture(const char* name) {
  const int frame = this->stateCnt;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (frame != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_AIRTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 5.0f;
  this->lastPrim->slots[0].alphaB = 0;
  EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
  slot.vecBNow = this->deltaPos;
  this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->Get_Angle(
    this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[0].riseAngle
  );
  this->lastPrim->slots[0].riseAngle += 90;
  EffectPrimitiveSlot& rise = this->lastPrim->slots[0];

  if (rise.riseAngle >= 360) {
    rise.riseAngle -= 360;
  }

  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C4F250
// FUNCTION: fn_20181
void CRagEffect::EnergyDrain2() {
  if (this->stateCnt != 0) {
    return;
  }

  const vector3d origin{0.0f, 0.0f, 0.0f};
  for (int angle = -90; angle < 180; angle += 90) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLESPLINE, origin);
    this->lastPrim->duration = 60;
    const float deltaZ = this->deltaPos.z - this->placement.position.z;
    CEffectPrim& launched = *this->lastPrim;
    launched.deltaPos2.x = this->deltaPos.x - this->placement.position.x;
    launched.deltaPos2.z = deltaZ;
    launched.deltaPos2.y = -10.0f;
    this->lastPrim->radius = this->lastPrim->CalcDist(
      this->deltaPos.x - (this->deltaPos.x - this->placement.position.x) * 0.5f,
      this->deltaPos.z - (this->deltaPos.z - this->placement.position.z) * 0.5f
    );
    this->lastPrim->Face(
      (this->placement.position.x + this->placement.position.x) - this->deltaPos.x,
      (this->placement.position.z + this->placement.position.z) - this->deltaPos.z
    );
    this->lastPrim->longitude = -this->lastPrim->render.angle;
    const float speed = this->lastPrim->radius / this->lastPrim->duration;
    this->lastPrim->speed = speed + speed;
    this->lastPrim->gravSpeed = 2.0f;
    const float rise = -(this->lastPrim->gravSpeed / this->lastPrim->duration);
    this->lastPrim->gravAccel = rise + rise;
    this->lastPrim->latiSpeed = -2.0f;
    const float spread = -(this->lastPrim->latiSpeed / this->lastPrim->duration);
    this->lastPrim->latiAccel = spread + spread;
    this->lastPrim->roll = static_cast<float>(angle);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    MatrixMult(this->lastPrim->deltaPos3, vector3d{0.0f, 0.0f, 1.0f}, this->lastPrim->transform.values);
    this->lastPrim->rotAxis[0] = this->lastPrim->deltaPos3.x;
    this->lastPrim->rotAxis[1] = this->lastPrim->deltaPos3.y;
    this->lastPrim->rotAxis[2] = this->lastPrim->deltaPos3.z;
    this->lastPrim->red = ClampedRandom(81) + 160;
    this->lastPrim->green = ClampedRandom(81) + 160;
    this->lastPrim->blue = 255;
    this->lastPrim->size = static_cast<float>(ClampedRandom(6)) * 0.1f + 1.5f;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 7;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C1DC70
// FUNCTION: fn_20075
void CRagEffect::InitEZ2STRFrame() {
  this->currentLayer = 0;
  this->stateCnt = 0;
  this->endLayer = this->resourceData->clipCount;

  if (this->resourceData->clips[0].frameCount == 0) {
    --this->endLayer;
  }

  for (int layer = 0; layer < this->resourceData->clipCount; ++layer) {
    this->currentKey[layer] = 0;
  }
}

// OFFSET: 0x00C36FC0
// FUNCTION: fn_20095
bool CRagEffect::ProcessEZ2STR(float x, float y, float z) {
  if (this->resource == nullptr) {
    return false;
  }

  if (this->currentLayer >= this->endLayer) {
    ++this->loopCount;

    if (this->loopCount > this->loopLimit) {
      return false;
    }

    this->InitEZ2STRFrame();
  }

  const RagEffectFaceVertex vertex = TransformVert(g_modeMgr.GetGameMode()->camera->frame.view, this->parent->placement.position);
  this->tlvertX = vertex.x + x;
  this->tlvertY = vertex.y + y;
  this->tlvertZ = vertex.z + z;
  this->defZ = x == 0.0f && y == -80.0f && z == 0.0f ? 0 : 1;

  float ratio;

  for (int layer = 0; layer < this->resourceData->clipCount; ++layer) {
    this->layerDrawn[layer] = false;

    const EZeffectClip* clip = &this->resourceData->clips[layer];

    if (clip == nullptr) {
      continue;
    }

    if (clip->frameCount == 0) {
      continue;
    }

    if (this->currentKey[layer] == -1) {
      continue;
    }

    const EZeffectKeyFrame* key = &clip->frames[this->currentKey[layer]];
    const int elapsed = this->stateCnt - key->frame;

    if (elapsed < 0) {
      continue;
    }

    EZeffectTransform* current = &this->transforms[layer];

    if (elapsed != 0 && (key + 1)->frame == this->stateCnt) {
      ++this->currentKey[layer];

      if (this->currentKey[layer] >= clip->frameCount - 1) {
        this->currentKey[layer] = -1;
        ++this->currentLayer;
      }

      ++key;
    }

    if (key->type == 0) {
      std::memcpy(current, &key->transform, sizeof(EZeffectTransform));

      if (this->currentKey[layer] != -1) {
        if ((key + 1)->frame == key->frame) {
          ++this->currentKey[layer];
        }
      }
    } else {
      current->x += key->transform.x;
      current->y += key->transform.y;
      current->u += key->transform.u;
      current->v += key->transform.v;
      current->us += key->transform.us;
      current->vs += key->transform.vs;
      current->u2 += key->transform.u2;
      current->v2 += key->transform.v2;
      current->us2 += key->transform.us2;
      current->vs2 += key->transform.vs2;
      for (int i = 0; i < 4; ++i) {
        current->ax[i] += key->transform.ax[i];
      }
      for (int i = 0; i < 4; ++i) {
        current->ay[i] += key->transform.ay[i];
      }
      current->crR += key->transform.crR;
      current->crG += key->transform.crG;
      current->crB += key->transform.crB;
      current->crA += key->transform.crA;
      current->rz += key->transform.rz;

      switch (key->transform.anitype) {
      case EZ_ANIMATION_NONE:
        break;

      case EZ_ANIMATION_FRAME_OFFSET:
        current->aniframe += key->transform.aniframe;
        break;

      case EZ_ANIMATION_FORWARD_CLAMP:
        current->aniframe += key->transform.anidelta;
        if (current->aniframe >= static_cast<float>(clip->textureCount)) {
          current->aniframe = static_cast<float>(clip->textureCount) - 1;
        }

        break;

      case EZ_ANIMATION_PING_PONG: {
        int frame = static_cast<int>(current->aniframe + key->transform.anidelta * static_cast<float>(elapsed));
        const int count = clip->textureCount - 1;
        const int turns = frame / count;

        if (turns & 1) {
          frame = count - (frame - turns * count);
        } else {
          frame = frame - turns * count;
        }

        current->aniframe = static_cast<float>(frame);
      } break;

      case EZ_ANIMATION_FORWARD_LOOP: {
        float frame = current->aniframe += key->transform.anidelta;

        if (current->aniframe >= static_cast<float>(clip->textureCount)) {
          ratio = static_cast<float>(static_cast<int>(frame / clip->textureCount));
          frame -= ratio * static_cast<float>(clip->textureCount);

          current->aniframe = frame;
        }
      } break;

      case EZ_ANIMATION_REVERSE_LOOP: {
        float frame = current->aniframe -= key->transform.anidelta;

        if (frame < 0.0f) {
          frame -= ratio * static_cast<float>(clip->textureCount);
          ratio = static_cast<float>(static_cast<int>(frame / clip->textureCount));

          if (frame < 0.0f) {
            frame += static_cast<float>(clip->textureCount);
          }

          current->aniframe = frame;
        }
      } break;
      }
    }

    this->layerDrawn[layer] = true;
  }

  return true;
}


// OFFSET: 0x00C0B040
// FUNCTION: fn_46634
inline bool CRagEffect::Offertorium() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<14>(*this, "effect\\ab_offertorium.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0B0E0
// FUNCTION: fn_46635
inline bool CRagEffect::FullThrottle() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<15>(*this, "effect\\all_full_throttle.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0B180
// FUNCTION: fn_46636
inline bool CRagEffect::Angelus() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<16>(*this, "effect\\EF_Angelus.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0B620
// FUNCTION: fn_46637
inline bool CRagEffect::AutoCounter() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<17>(*this, "effect\\knight_autocounter.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0E6F0
// FUNCTION: fn_46638
inline bool CRagEffect::ClaymoreTrap() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<18>(*this, "effect\\hunter_claymoretrap.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0F530
// FUNCTION: fn_46639
inline bool CRagEffect::Cure() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<19>(*this, "effect\\Acolyte_cure.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C15A10
// FUNCTION: fn_46640
inline bool CRagEffect::FreezingTrap() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<20>(*this, "effect\\hunter_freezingtrap.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C16BD0
// FUNCTION: fn_46641
inline bool CRagEffect::IllusionDoping() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<21>(*this, "effect\\gn_illusiondoping.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1EB90
// FUNCTION: fn_46642
inline bool CRagEffect::Magnificat() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<22>(*this, "effect\\priest_magnificat.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1FDE0
// FUNCTION: fn_46643
inline bool CRagEffect::Mvp() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<23>(*this, "effect\\st_mvp.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C35570
// FUNCTION: fn_46644
inline bool CRagEffect::WeaponPerfection() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<24>(*this, "effect\\black_weapon_perfection.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C36070
// FUNCTION: fn_46645
bool CRagEffect::PoisonReact2() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<25>(*this, "effect\\assasin_poisonreact.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C37880
// FUNCTION: fn_46646
inline bool CRagEffect::Recovery() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<26>(*this, "effect\\priest_recovery.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C38450
// FUNCTION: fn_46647
inline bool CRagEffect::Resurrection() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<27>(*this, "effect\\priest_resurrection.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C38710
// FUNCTION: fn_46648
inline bool CRagEffect::LuxAnima() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<28>(*this, "effect\\rk_luxanima.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C38A30
// FUNCTION: fn_46649
inline bool CRagEffect::Sanctuary() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<29>(*this, "effect\\priest_sanctuary.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3AC40
// FUNCTION: fn_46650
inline bool CRagEffect::ElementalShield() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<30>(*this, "effect\\so_elemental_shield.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3C3A0
// FUNCTION: fn_46651
inline bool CRagEffect::SpringTrap() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<31>(*this, "effect\\hunter_springtrap.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3C440
// FUNCTION: fn_46652
inline bool CRagEffect::FlashCombo() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<32>(*this, "effect\\sr_flashcombo.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3DBF0
// FUNCTION: fn_46653
inline bool CRagEffect::Thunderstorm() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<33>(*this, "effect\\magician_thunderstorm.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0B360
// FUNCTION: fn_20016
bool CRagEffect::Aspersio() {
  if (this->stateCnt == 70) {
    PlayEffectWaveAt<34>(*this, "effect\\priest_aspersio.wav", 0.0f);
  }

  if (this->stateCnt % 5 == 0 && this->stateCnt > 60 && this->stateCnt < 140) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
    this->duration = 400;
    this->lastPrim->duration = 40;
    this->lastPrim->radius = 1.5f;
    this->lastPrim->gravSpeed = 0.19f;
    this->lastPrim->gravAccel = 0.01f;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->size = 1.2f;
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    const vector3d offset{0.0f, -30.0f, this->lastPrim->radius};
    MatrixMult(this->lastPrim->deltaPos2, offset, this->lastPrim->transform.values);
    this->lastPrim->fadeOutCnt = 30;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt == this->duration) {
    return false;
  }

  this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
  return true;
}

// OFFSET: 0x00C0B910
// FUNCTION: fn_20017
void CRagEffect::Bash() {
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  const RagEffectFaceVertex screen = TransformVert(mode->camera->frame.view, this->parent->placement.position);
  this->tlvertX = screen.x;
  this->tlvertY = screen.y;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<35>(*this, "effect\\EF_Bash.wav", 0.0f);

  this->lastPrim = this->LaunchEffectPrim(PP_2DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;
  this->lastPrim->pattern |= 1;
  this->lastPrim->deltaPos2.y = -40.0f;
  this->lastPrim->radius = 100.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 170.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);

  int sparkCount = 20;
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0) {
    sparkCount = 10;
  }

  for (int spark = 0; spark < sparkCount; ++spark) {
    this->lastPrim = this->LaunchEffectPrim(PP_2DFLASH, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 40;
    this->lastPrim->deltaPos2.y = -40.0f;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->longSpeed = static_cast<float>(ClampedRandom(60) + 10) / 10.0f;
    CEffectPrim& current = *this->lastPrim;
    current.longAccel = -(current.longSpeed / static_cast<float>(current.duration)) / 1.5f;
    this->lastPrim->arcAngle = static_cast<float>(ClampedRandom(25) + 5) / 10.0f;
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(40) + 20);
    this->lastPrim->heightSpeed = static_cast<float>(ClampedRandom(30) + 20) / 10.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 200.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("EFFECT\\alpha_center.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C0C4A0
// FUNCTION: fn_20018
void Nullsub432() {
}

// OFFSET: 0x00C0C550
// FUNCTION: fn_20019
void CRagEffect::Blessing() {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 0) {
    PlayEffectWaveAt<36>(*this, "effect\\EF_Blessing.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->pattern |= 1u;
    this->lastPrim->renderFlag |= 0x200u;
    this->lastPrim->radius = 10.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->red = 32;
    this->lastPrim->green = 176;
    this->lastPrim->blue = 232;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 100.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 30.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 30;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
  }

  if (this->stateCnt % 3 == 0 && this->stateCnt < 10) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->animSpeed = 2;
    this->lastPrim->alpha = static_cast<float>(this->stateCnt * -6 + 200);
    this->lastPrim->deltaPos2 = {0.0f, -25.0f, 0.0f};
    this->lastPrim->SetSpriteName("이팩트\\축복.spr");
    this->lastPrim->SetActionName("이팩트\\축복.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt % 4 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 80;
    this->lastPrim->pattern |= 0x80u;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    CEffectPrim& launched = *this->lastPrim;
    MatrixMult(launched.deltaPos2, vector3d{0.0f, -25.0f, static_cast<float>(ClampedRandom(7) + 2)}, launched.transform.values);
    this->lastPrim->transform.MakeXRotation(GetRadian(-90));
    this->lastPrim->speed = static_cast<float>(ClampedRandom(20) + 20) / 100.0f;
    this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->size = 0.5f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 5;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    this->lastPrim->SetActionName("이팩트\\particle6.act");
    this->lastPrim->SetSpriteName("이팩트\\particle6.spr");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C0D630
// FUNCTION: fn_20022
void CRagEffect::Bottom2() {
  if (this->stateCnt == 0) {
    int angle = static_cast<int>(180.0f - this->parent->render.angle);
    matrix yaw;

    if (angle < 0) {
      angle += 360;
    }

    yaw.MakeYRotation(GetRadian(angle));

    this->duration = 9999;
    const float widthSize = 2.5f;

    for (int i = 1; i >= -1; i -= 2) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 9999;
      this->lastPrim->commonPattern = 1;
      this->lastPrim->pattern = 40;
      this->lastPrim->type = 50;
      TransformVector(this->lastPrim->deltaPos2, vector3d{0.0f, 0.0f, widthSize * static_cast<float>(i)}, yaw.values);
      this->lastPrim->longitude = static_cast<float>(angle + 90);
      this->lastPrim->widthSize = widthSize;
      this->lastPrim->heightSize = 15.0f;
      this->lastPrim->heightSpeed = 0.25f;
      this->lastPrim->alpha = 180.0f;
      this->lastPrim->fadeOutCnt = 9999 - 35;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_green.tga", 0, false, true, false);

      this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 9999;
      this->lastPrim->commonPattern = 1;
      this->lastPrim->pattern = 40;
      this->lastPrim->type = 50;
      MatrixMult(this->lastPrim->deltaPos2, vector3d{widthSize * static_cast<float>(i), 0.0f, 0.0f}, yaw.values);
      this->lastPrim->longitude = static_cast<float>(angle);
      this->lastPrim->widthSize = widthSize;
      this->lastPrim->heightSize = 15.0f;
      this->lastPrim->heightSpeed = 0.25f;
      this->lastPrim->alpha = 180.0f;
      this->lastPrim->fadeOutCnt = 9999 - 35;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_green.tga", 0, false, true, false);
    }
  }
}

// OFFSET: 0x00C0DA60
// FUNCTION: fn_20023
void CRagEffect::Bottom() {
  if (this->stateCnt != 0) {
    return;
  }

  int angle = static_cast<int>(180.0f - this->parent->render.angle);

  if (angle < 0) {
    angle += 360;
  }

  matrix rotation;
  rotation.MakeYRotation(GetRadian(angle));
  const float* m = rotation.values;
  this->duration = 9999;

  for (int side = 1; side >= -1; side -= 2) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 9999;
    this->lastPrim->commonPattern = 1;
    this->lastPrim->pattern = 40;
    this->lastPrim->type = 50;
    TransformVector(this->lastPrim->deltaPos2, {0.0f, 0.0f, static_cast<float>(side) * 5.0f}, m);
    this->lastPrim->longitude = static_cast<float>(angle + 90);
    this->lastPrim->widthSize = 5.0f;
    this->lastPrim->heightSize = 15.0f;
    this->lastPrim->heightSpeed = 0.25f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 180.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 35;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_violet.tga", 0, false, true, false);

    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 9999;
    this->lastPrim->commonPattern = 1;
    this->lastPrim->pattern = 40;
    this->lastPrim->type = 50;
    MatrixMult(this->lastPrim->deltaPos2, {static_cast<float>(side) * 5.0f, 0.0f, 0.0f}, m);
    this->lastPrim->longitude = static_cast<float>(angle);
    this->lastPrim->widthSize = 5.0f;
    this->lastPrim->heightSize = 15.0f;
    this->lastPrim->heightSpeed = 0.25f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 180.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 35;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_violet.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C10830
// FUNCTION: fn_20034
bool CRagEffect::EZ2STROnlyEffect() {
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C153A0
// FUNCTION: fn_20049
bool CRagEffect::ProcessEZ2STRC153A0() {
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3C7E0
// FUNCTION: fn_20111
void CRagEffect::Steal() {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<37>(*this, "effect\\EF_Steal.wav", 0.0f);

  for (int count = 0; count < 10; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEGRAVITY, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    CEffectPrim& launched = *this->lastPrim;
    MatrixMult(launched.deltaPos3, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, launched.transform.values);
    CEffectPrim& placed = *this->lastPrim;
    placed.deltaPos2 = {placed.deltaPos3.x + 0.0f, placed.deltaPos3.y - 10.0f, placed.deltaPos3.z + 0.0f};
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->duration = this->duration;
    this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 50) / 100.0f;
    CEffectPrim& braking = *this->lastPrim;
    braking.accel = -(braking.speed / static_cast<float>(braking.duration)) * 0.5f;
    this->lastPrim->gravSpeed = -static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    CEffectPrim& falling = *this->lastPrim;
    falling.gravAccel = -(falling.gravSpeed / static_cast<float>(falling.duration)) * 2.0f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 100) / 100.0f;
    CEffectPrim& shrinking = *this->lastPrim;
    shrinking.sizeSpeed = -(shrinking.size / static_cast<float>(shrinking.duration));
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->SetSpriteName("이팩트\\particle7.spr");
    this->lastPrim->SetActionName("이팩트\\particle7.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C3CC40
// FUNCTION: fn_20112
bool CRagEffect::ProcessEZ2STRC3CC40() {
  return this->EZ2STROnlyEffect();
}

// OFFSET: 0x00C3FE00
// FUNCTION: fn_20123
bool CRagEffect::ProcessEZ2STRC3FE00() {
  return this->ProcessEZ2STR(0.0f, 0.0f, 0.0f) ? true : false;
}


// OFFSET: 0x00C15990
// FUNCTION: fn_20051
bool CRagEffect::ProcessEZ2STRC15990() {
  if (!this->ProcessEZ2STR(0.0f, -80.0f, 0.0f)) {
    this->stateCnt = 9999;
    return false;
  }

  return true;
}

// OFFSET: 0x00C159D0
// FUNCTION: fn_20052
bool CRagEffect::ProcessEZ2STRC159D0() {
  if (!this->ProcessEZ2STR(0.0f, -80.0f, 0.0f)) {
    this->stateCnt = 9999;
    return false;
  }

  return true;
}



// OFFSET: 0x00C1E050
// FUNCTION: fn_20077
bool CRagEffect::LexDivina() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<38>(*this, "effect\\priest_lexdivina.wav", 0.0f);
  }

  if (this->stateCnt == 20) {
    PlayEffectWaveAt<39>(*this, "effect\\priest_lexdivina.wav", 0.0f);
  }

  if (this->stateCnt == 35) {
    PlayEffectWaveAt<40>(*this, "effect\\priest_lexdivina.wav", 0.0f);
  }

  if (this->stateCnt == 60) {
    PlayEffectWaveAt<41>(*this, "effect\\priest_lexdivina.wav", 0.0f);
  }

  if (this->stateCnt == 70) {
    PlayEffectWaveAt<42>(*this, "effect\\priest_lexdivina.wav", 0.0f);
  }

  return this->EZ2STROnlyEffect();
}

// OFFSET: 0x00C37A60
// FUNCTION: fn_20096
void CRagEffect::RemoveTrap() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<43>(*this, "effect\\hunter_removetrap.wav", 0.0f);
  }

  if (this->stateCnt != 0 && this->stateCnt != 7) {
    return;
  }

  vector3d origin{0.0f, 0.0f, 0.0f};
  for (int count = 12; count != 0; --count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, origin);
    this->lastPrim->duration = 50;
    this->lastPrim->radiusSpeed = 0.2f;
    rand();
    this->lastPrim->gravSpeed = -2.0f;
    this->lastPrim->gravAccel = static_cast<float>(ClampedRandom(10)) / 1000.0f + 0.08f;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->size = 0.8f;
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    const vector3d forward{0.0f, 0.0f, this->lastPrim->radius};
    MatrixMult(this->lastPrim->deltaPos2, forward, this->lastPrim->transform.values);
    this->lastPrim->fadeOutCnt = 35;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C3B9E0
// FUNCTION: fn_20108
void CRagEffect::Sphere() {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt % 10 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
  this->duration = 500 - this->stateCnt;
  this->lastPrim->duration = 300;
  this->lastPrim->radius = 0.1f;
  this->lastPrim->radiusSpeed = 0.15f;
  this->lastPrim->gravSpeed = 0.15f;
  this->lastPrim->longitude = 2.0f;
  this->lastPrim->longSpeed = 8.0f;
  this->lastPrim->longAccel = -0.01f;
  this->lastPrim->size = 1.2f;
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  const vector3d offset{0.0f, -30.0f, this->lastPrim->radius};
  MatrixMult(this->lastPrim->deltaPos2, offset, this->lastPrim->transform.values);
  this->lastPrim->chRadiSpeed = 1;
  this->lastPrim->colorCycleIndex = 0;
  this->lastPrim->chPoint.push_back(95.0f);
  this->lastPrim->chVal1.push_back(-0.15f);
  this->lastPrim->chVal2.push_back(this->lastPrim->radiusAccel);
  this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
  this->lastPrim->SetActionName("이팩트\\particle1.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C17220
// FUNCTION: fn_20059
void CRagEffect::GrimToothAtk() {
  if (this->stateCnt != 0) {
    return;
  }

  for (int index = 0; index < 3; ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->pattern |= 1u;
    this->lastPrim->renderFlag |= 0x200u;
    this->duration = 1000;
    this->lastPrim->duration = 1000;
    ClientSine(index * 120);
    ClientCosine(index * 120);

    switch (index) {
    case 0:
      this->lastPrim->deltaPos2 = {0.0f, 40.0f, -12.0f};
      break;
    case 1:
      this->lastPrim->deltaPos2 = {12.0f, 40.0f, 6.0f};
      break;
    case 2:
      this->lastPrim->deltaPos2 = {-12.0f, 40.0f, 6.0f};
      break;
    }

    this->lastPrim->size = 0.9f;
    this->lastPrim->heightSize = 25.0f;
    this->lastPrim->longitude = static_cast<float>((6 - index) * 120);
    this->lastPrim->latitude = 75.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->rotTransform = this->lastPrim->transform;
    this->lastPrim->speed = 3.5f;
    this->lastPrim->accel = 0.001f;
    this->lastPrim->chCnt = 10;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\stone.bmp", 0, false, true, false);
    this->deltaPos3 -= this->deltaPos2;
  }
}

// OFFSET: 0x00C16430
// FUNCTION: fn_20055
int CRagEffect::GetDuration() {
  return this->duration;
}

// OFFSET: 0x00612780
// FUNCTION: fn_04342
void CRagEffect::SetStateDuration(int duration) {
  this->duration = duration;
}

// OFFSET: 0x00C39EC0
// FUNCTION: fn_20103
__declspec(safebuffers) bool CRagEffect::Signum() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex screen{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, screen);
  this->tlvertX = screen.x;
  this->tlvertY = screen.y;

  if (this->stateCnt == 30) {
    const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
    g_soundMgr->PlayWave(
      "effect\\EF_Signum.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z, 250,
      40, 1.0f, 0
    );
    g_soundMgr->PlayWave(
      "effect\\EF_Bash.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z, 250,
      40, 1.0f, 0
    );

    this->lastPrim = this->LaunchEffectPrim(PP_2DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 40;
    this->lastPrim->pattern |= 1;
    this->lastPrim->deltaPos2.y = -40.0f;
    this->lastPrim->radius = 100.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 170.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);

    for (int ray = 0; ray < 20; ++ray) {
      this->lastPrim = this->LaunchEffectPrim(PP_2DFLASH, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 35;
      this->lastPrim->deltaPos2.y = -40.0f;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
      this->lastPrim->longSpeed = static_cast<float>(ClampedRandom(60) + 10) / 10.0f;
      CEffectPrim& turning = *this->lastPrim;
      turning.longAccel = -(turning.longSpeed / static_cast<float>(turning.duration)) / 1.5f;
      this->lastPrim->arcAngle = static_cast<float>(ClampedRandom(25) + 15) / 10.0f;
      this->lastPrim->heightSize = static_cast<float>(ClampedRandom(60) + 30);
      this->lastPrim->heightSpeed = static_cast<float>(ClampedRandom(35) + 95) / 10.0f;
      this->lastPrim->maxAlpha = 200.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("EFFECT\\alpha_center.tga", 0, false, true, false);
    }
  }

  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3A400
// FUNCTION: fn_48588
void CRagEffect::PoisonDrip() {
  if (this->stateCnt % 5 != 0) {
    return;
  }

  if (this->stateCnt == 0) {
    const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
    g_soundMgr->PlayWave(
      "effect\\EF_PoisonAttack.wav", this->placement.position.x - player->placement.position.x, 0.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& launched = *this->lastPrim;
  MatrixMult(launched.deltaPos2, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(6) + 2)}, launched.transform.values);
  this->lastPrim->transform.MakeXRotation(GetRadian(90));
  this->lastPrim->deltaPos2.y = -20.0f;
  this->lastPrim->speed = static_cast<float>(ClampedRandom(30) + 30) / 100.0f * -1.0f;
  this->lastPrim->accel =
    -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
  this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 40) / 100.0f;
  this->lastPrim->rollSpeed = 3.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 5;
  this->lastPrim->SetSpriteName("이팩트\\particle3.spr");
  this->lastPrim->SetActionName("이팩트\\particle3.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C3A920
// FUNCTION: fn_20104
void CRagEffect::Snow() {
  CWorld* world = g_modeMgr.GetGameMode()->scene;
  const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
  this->placement.position = player;

  if (this->GetDuration() - this->stateCnt > 160) {
    for (int i = 0; i < 2; ++i) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE_NOMASTER, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->orgPos = this->placement.position;
      this->lastPrim->duration = 320;
      this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
      CEffectPrim& launched = *this->lastPrim;
      const float z = static_cast<float>(ClampedRandom(300) - 300);
      const float y = world->terrain->Height(this->placement.position.x, this->placement.position.z) - 100.0f;
      MatrixMult(launched.deltaPos2, vector3d{0.0f, y, z}, launched.transform.values);
      this->lastPrim->transform.MakeXRotation(GetRadian(90));
      this->lastPrim->speed = -0.5f;
      this->lastPrim->accel = 0.0f;
      this->lastPrim->size = static_cast<float>(ClampedRandom(15) + 25) / 50.0f;
      this->lastPrim->rollSpeed = 0.0f;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 5;
      this->lastPrim->SetSpriteName("이팩트\\ef_snow.spr");
      this->lastPrim->SetActionName("이팩트\\ef_snow.act");
      this->lastPrim->InitSegment();
    }
  }
}

// OFFSET: 0x00C12B90
// FUNCTION: fn_20042
void CRagEffect::Entry() {
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 55;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->accel = -0.00007f;
    this->lastPrim->longSpeed = -10.0f;
    this->lastPrim->outerSize = 6.0f;
    this->lastPrim->outerSpeed = 0.08f;
    this->lastPrim->innerSize = 5.0f;
    this->lastPrim->heightSize = 6.5f;
    this->lastPrim->heightSpeed = -0.1f;
    this->lastPrim->alpha = 5.0f;
    this->lastPrim->maxAlpha = 245.0f;
    this->lastPrim->alphaSpeed = 10.0f;
    int duration = this->lastPrim->duration;
    this->lastPrim->fadeOutCnt = duration - duration / 5;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 55;
    this->lastPrim->arcAngle = 45.0f;
    this->lastPrim->longSpeed = 10.0f;
    this->lastPrim->outerSize = 4.5f;
    this->lastPrim->innerSize = 4.5f;
    this->lastPrim->heightSpeed = 2.5f;
    CEffectPrim& shrink = *this->lastPrim;
    const float accel = -(shrink.heightSpeed / static_cast<float>(shrink.duration));
    shrink.heightAccel = accel + accel;
    this->lastPrim->alpha = 160.0f;
    int duration = this->lastPrim->duration;
    this->lastPrim->fadeOutCnt = duration - duration / 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C12EC0
// FUNCTION: fn_51798
void CRagEffect::Escape() {
  vector3d direction = this->parent->placement.position - this->deltaPos;
  const float step = SquareRoot(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z) * 0.5f;
  direction *= 1.0f / SquareRoot(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
  this->parent->SetColor(-1, 200, 200, 0);
  if (this->stateCnt % 5 == 0) {
    CHalluPC* hallu = new CHalluPC(static_cast<CPc*>(this->parent));
    hallu->placement.position = this->deltaPos;
    hallu->SendMsg(this, 0, 200, 200, 0, 0, 0, 0);
    WorldObjects<1>().push_back(hallu);
    this->deltaPos += direction * step;
  }
}

// OFFSET: 0x00C0E280
// FUNCTION: fn_20025
bool CRagEffect::CartRevolution() {
  if (this->stateCnt == 7 || this->stateCnt == 20) {
    PlayEffectWaveAt<44>(*this, "effect\\EF_MagnumBreak.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    this->lastPrim->renderFlag |= 0x200u;
    this->lastPrim->maxAlpha = 180.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->radiusSpeed = 1.75f;
    CEffectPrim& ring = *this->lastPrim;
    ring.radiusAccel = -(ring.radiusSpeed / static_cast<float>(ring.duration)) * 0.5f;
    this->lastPrim->innerSize = 5.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);

    this->lastPrim = this->LaunchEffectPrim(PP_3DSPHERE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    this->lastPrim->radiusSpeed = 1.35f;
    CEffectPrim& blast = *this->lastPrim;
    blast.radiusAccel = -(blast.radiusSpeed / static_cast<float>(blast.duration)) * 0.5f;
    this->lastPrim->longSpeed = 3.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 240.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 7.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\대폭발.tga", 0, false, true, false);
  }

  if (this->stateCnt >= 300) {
    return false;
  }

  this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
  return true;
}

// OFFSET: 0x00C0DEF0
// FUNCTION: fn_20024
void CRagEffect::BowlingBash() {
  if (this->stateCnt != 0 && this->stateCnt != 5) {
    return;
  }

  const int facing = static_cast<int>(180.0f - this->parent->render.angle);
  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 20 - this->stateCnt;
  const int angle = facing < 0 ? facing + 360 : facing;
  this->lastPrim->longitude = static_cast<float>(angle + this->stateCnt * 20);
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->outerSize = 8.0f;
  this->lastPrim->outerSpeed = 0.5f;
  this->lastPrim->outerAccel = -0.03f;
  this->lastPrim->innerSize = 3.0f;
  this->lastPrim->innerSpeed = 0.5f;
  this->lastPrim->innerAccel = -0.03f;
  this->lastPrim->heightSize = 3.5f;
  this->lastPrim->alpha = static_cast<float>(this->stateCnt * -7 + 240);
  const int duration = this->lastPrim->duration;
  this->lastPrim->fadeOutCnt = duration - duration / 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 50;
    this->lastPrim->renderFlag |= 0x200u;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->radius = 8.0f;
    this->lastPrim->radiusSpeed = 0.7f;
    this->lastPrim->radiusAccel = -(this->lastPrim->radiusSpeed / 30.0f);
    this->lastPrim->innerSize = 5.0f;
    this->lastPrim->changePoint = 20;
    this->lastPrim->changeAccel = 0.0f;
    this->lastPrim->changeSpeed = 0.08f;
    this->lastPrim->alpha = 45.0f;
    this->lastPrim->fadeOutCnt = 35;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C3AF00
// FUNCTION: fn_20105
void CRagEffect::SonicBlowHit() {
  switch (this->stateCnt) {
  case 0:
    PlayEffectWaveAt<45>(*this, "effect\\assasin_sonicblow.wav", 0.0f);
    break;
  }

  if (this->stateCnt != 0) {
    return;
  }

  const int facing = static_cast<int>(180.0f - this->parent->render.angle);
  const int spreadX = ClampedRandom(10);
  const int spreadY = ClampedRandom(20);
  rand();
  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 12;
  this->lastPrim->longitude = static_cast<float>(facing < 0 ? facing + 360 : facing);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  MatrixMult(this->lastPrim->speed3d, vector3d{0.0f, -2.0f, 0.0f}, this->lastPrim->transform.values);
  CEffectPrim& lift = *this->lastPrim;
  lift.deltaPos.x = lift.speed3d.x + lift.deltaPos.x;
  lift.deltaPos.y = lift.speed3d.y + lift.deltaPos.y;
  lift.deltaPos.z = lift.speed3d.z + lift.deltaPos.z;
  vector3d& spread = this->lastPrim->deltaPos2;
  spread.z = 0.0f;
  spread.x = static_cast<float>((spreadX + 1) / 4);
  spread.y = static_cast<float>((spreadY + 1) / 2 - 11);
  this->lastPrim->speed = 0.4f;
  CEffectPrim& slow = *this->lastPrim;
  slow.accel = -(slow.speed / static_cast<float>(slow.duration)) * 0.5f;
  this->lastPrim->outerSize = 7.0f;
  this->lastPrim->innerSize = 4.0f;
  this->lastPrim->heightSize = 3.5f;
  const int duration = this->lastPrim->duration;
  this->lastPrim->fadeOutCnt = duration - duration / 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_red.tga", 0, false, true, false);
}

// OFFSET: 0x00C130D0
// FUNCTION: fn_20043
void CRagEffect::Exit() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->duration = 100;
    this->lastPrim->duration = 100;
    this->lastPrim->outerSize = 4.5f;
    this->lastPrim->innerSize = 4.5f;
    this->lastPrim->heightSize = 35.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 90.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 30.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
    PlayEffectWaveAt<46>(*this, "_heal_effect.wav", 0.0f);
  }

  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0) {
    return;
  }

  if (this->stateCnt % 9 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
    rand();
    this->lastPrim->radius = 3.0f;
    this->lastPrim->duration = 50;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->gravSpeed = -1.2f;
    this->lastPrim->gravAccel = -(this->lastPrim->gravSpeed / static_cast<float>(this->lastPrim->duration)) / 1.5f;
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    const vector3d forward{0.0f, 0.0f, this->lastPrim->radius};
    MatrixMult(this->lastPrim->deltaPos2, forward, this->lastPrim->transform.values);
    this->lastPrim->size = 0.55f;
    const int duration = this->lastPrim->duration;
    this->lastPrim->fadeOutCnt = duration - duration / 3;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C3E9C0
// FUNCTION: fn_20118
void CRagEffect::Warp() {
  if (this->stateCnt % 20 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->renderFlag |= 0x200u;
    this->lastPrim->radius = 2.0f;
    this->lastPrim->arcAngle = 22.5f;
    this->lastPrim->innerSize = 10.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->transform.MakeXRotation(this->lastPrim->latitude / 180.0f * 3.141592f);
    this->lastPrim->radiusSpeed = 1.25f;
    CEffectPrim& ring = *this->lastPrim;
    ring.radiusAccel = -(ring.radiusSpeed / static_cast<float>(ring.duration)) * 0.5f;
    this->lastPrim->alpha = 200.0f;
    const int duration = this->lastPrim->duration;
    this->lastPrim->fadeOutCnt = duration - duration / 2;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("EFFECT\\RING_YELLOW.TGA", 0, false, true, false);
  }

  if ((this->stateCnt & 1) == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
    const int band = ClampedRandom(200) / 100;
    this->lastPrim->radius = static_cast<float>(band) * 0.7f + 1.0f;
    this->lastPrim->duration = 40;
    const int longitude = ClampedRandom(360);
    const float spin = static_cast<float>(band) * 3.0f + 3.0f;
    this->lastPrim->longitude = static_cast<float>(longitude);
    this->lastPrim->longSpeed = spin;
    this->lastPrim->gravSpeed = static_cast<float>(60 - ClampedRandom(240)) / 100.0f;
    CEffectPrim& rise = *this->lastPrim;
    rise.gravAccel = -(rise.gravSpeed / static_cast<float>(rise.duration)) * 0.5f;
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    MatrixMult(this->lastPrim->deltaPos2, vector3d{0.0f, 0.0f, this->lastPrim->radius}, this->lastPrim->transform.values);
    this->lastPrim->size = 0.2f;
    const int life = this->lastPrim->duration;
    this->lastPrim->fadeOutCnt = life - life / 3;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->InitSegment();
  }
}


// OFFSET: 0x00C36B00
// FUNCTION: fn_20094
bool CRagEffect::Potion_Berserk() {
  if (this->stateCnt == 0) {
    this->parent->SendMsg(nullptr, AM_CHANGE_COLOR, 250, 120, 120, 0, 0, 0);
    this->PotionPillar(1.0f, 50);
  }

  if (this->stateCnt == 18) {
    g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_SHORT, 0, 0, 0);
    g_soundMgr->PlayWave("effect\\ac_concentration.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt >= 13 && this->stateCnt <= 109 && this->stateCnt % 4 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 40;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    CEffectPrim& spot = *this->lastPrim;
    const vector3d forward{0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 2)};
    MatrixMult(spot.deltaPos2, forward, spot.transform.values);
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 20) / 60.0f;
    this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
    this->lastPrim->heightSize = 0.2f;
    this->lastPrim->red = 240;
    this->lastPrim->green = 0;
    this->lastPrim->blue = 0;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 180.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }

  this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
  if (this->stateCnt > 150) {
    this->parent->SendMsg(nullptr, AM_RETURN_COLOR, 0, 0, 0, 0, 0, 0);
    return false;
  }

  return true;
}




// OFFSET: 0x00C629D0
// FUNCTION: fn_20252
bool CRagEffect::RunStop(short angle) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_SLASH1, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_blue.tga", 0, false, true, false);
    this->lastPrim->size = 4.0f;

    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = 0;
      this->lastPrim->slots[i].distance = 2.0f;
      this->lastPrim->slots[i].height[0] = 1.0f;
      this->lastPrim->slots[i].maxHeight = 0.0f;
      this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(i * 90 + angle);
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].flag1[0] = 1;
    }
  }

  return true;
}

// OFFSET: 0x00C63860
// FUNCTION: fn_20256
void CRagEffect::SMA(char flag) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_SMA, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 0;
    this->lastPrim->size = 0.0f;
    this->lastPrim->deltaPos = this->deltaPos;
    CopyVector(this->lastPrim->placement.position, this->placement.position);

    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = i - 3;
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].vecBNow.x = this->placement.position.x;
      this->lastPrim->slots[i].vecBNow.z = this->placement.position.z;
      this->lastPrim->slots[i].vecBNow.y = (this->placement.position.y - 10.0f) + static_cast<float>(ClampedRandom(5));
      this->lastPrim->slots[i].rotStart = 0;
      this->lastPrim->slots[i].height[1] = 0.8f;
      this->lastPrim->slots[i].flag1[0] = flag;
    }
  }
}






// OFFSET: 0x00C47E10
// FUNCTION: fn_20160
void CRagEffect::ShockwaveRing(std::int16_t angle) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHEMICALPROTECTION, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\shockwave_c.bmp", 0, false, true, false);
  this->placement.position.y -= 9.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = 100.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 90 + angle);
    this->lastPrim->slots[index].alphaB = 0;
  }
}

// OFFSET: 0x00C552F0
// FUNCTION: fn_20202
void CRagEffect::TexturedPulse(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HALFSPHERE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ALPHA_BLEND;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 8.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 8.0f;
  this->lastPrim->slots[0].fullDisplayAngle = 180;
}






// OFFSET: 0x00C63240
// FUNCTION: fn_20254
void CRagEffect::ColoredFlash(unsigned char flag, unsigned char red, unsigned char green, unsigned char blue) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_COLORED_FLASH, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag |= RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);
  this->placement.position.y -= 9.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->argb = red | (green << 8) | (blue << 16);
  this->lastPrim->slots[0].flag1[10] = static_cast<char>(flag);
}

// OFFSET: 0x00C6F710
// FUNCTION: fn_20309
void CRagEffect::TexturedBeam(char flag, const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_BLADE_FINS, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 100.0f;
  this->lastPrim->slots[0].height[0] = 50.0f;
  this->lastPrim->slots[0].maxHeight = 5.0f;
  this->lastPrim->slots[0].height[2] = 80.0f;
  this->lastPrim->Get_Angle(
    this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[0].riseAngle
  );
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].flag1[0] = flag;
}

// OFFSET: 0x00C6F8D0
// FUNCTION: fn_51805
void CRagEffect::ElementalOrbitSquares(char kind) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt != 0) {
    return;
  }

  int count = static_cast<int>(this->deltaPos.x);

  if (count > 5) {
    count = 5;
  } else if (count <= 0) {
    return;
  }

  const vector3d offset = {0.0f, 0.0f, 0.0f};

  for (int index = 0; index < count; ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_TWIN_FACING_SQUARES, vector3d{offset.x, offset.y, offset.z});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].height[0] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[0].height[1] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[0].height[3] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[0].height[4] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[0].height[5] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[0].height[6] = static_cast<float>(index * 72);
    this->lastPrim->slots[0].height[7] = -15.0f;
    this->lastPrim->slots[0].distance = 1.5f;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].height[6] += static_cast<float>(rand() % 360);
    if (this->lastPrim->slots[0].height[6] >= 360.0f) {
      this->lastPrim->slots[0].height[6] -= 360.0f;
    }
    this->lastPrim->slots[0].flag1[0] = kind;
    this->lastPrim->slots[0].height[8] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[0].alphaB = 0;
    this->lastPrim->slots[0].process = 0;
    this->lastPrim->totalTexture = 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\EI_홍색구슬.bmp", 0, false, true, false);
    if (kind == ELEMENTAL_ORBIT_FIRE) {
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\구체3.bmp", 0, false, true, false);
    }
  }
}






// OFFSET: 0x00C6E370
// FUNCTION: fn_20302
void CRagEffect::TorchDustRing(const char* name, char kind, std::int16_t angle) {
  char path[64];

  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TEXTURE_SPIN, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;

  if (kind == 1) {
    this->lastPrim->totalTexture = 13;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    for (int frame = 0; frame < 13; ++frame) {
      std::sprintf(path, "effect\\torch_red%02d.bmp", frame + 1);
      this->lastPrim->textures[frame] = g_texMgr.Load(path, 0, false, true, false);
    }
  } else if (kind == 2) {
    this->lastPrim->totalTexture = 51;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    for (int frame = 0; frame < 51; ++frame) {
      std::sprintf(path, "effect\\W_c_%02d.tga", frame);
      this->lastPrim->textures[frame] = g_texMgr.Load(path, 0, false, true, false);
    }
  } else {
    this->lastPrim->totalTexture = 9;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    for (int frame = 0; frame < 9; ++frame) {
      std::sprintf(path, "effect\\dust%02d.bmp", frame + 1);
      this->lastPrim->textures[frame] = g_texMgr.Load(path, 0, false, true, false);
    }
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].process = 0;

  if (kind == 2) {
    const float radius = this->param[0];
    if (radius < 5.0f) {
      this->lastPrim->slots[0].distance = 20.0f;
    } else {
      this->lastPrim->slots[0].distance = radius;
    }
    const float start = this->param[1];
    this->lastPrim->slots[0].rotStart = (start < 0.0f || start >= 360.0f) ? 45 : static_cast<int>(start);
    this->lastPrim->slots[0].alphaB = 200;
    this->lastPrim->slots[0].height[2] = 1.0f;
  } else {
    this->lastPrim->slots[0].distance = 18.0f;
    this->lastPrim->slots[0].rotStart = angle;
    this->lastPrim->slots[0].alphaB = 200;
    this->lastPrim->slots[0].height[2] = 0.0f;
  }

  this->lastPrim->slots[0].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].height[0] = -2.0f;
  this->lastPrim->slots[0].height[1] = 0.0f;
}


// OFFSET: 0x00C6E8F0
// FUNCTION: fn_20304
void CRagEffect::TexturedDrop(const char* name, char flag) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HOVER_FOLLOW, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 6.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 120;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 6.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].fullDisplayAngle = 45;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[1] = flag;
}



// OFFSET: 0x00C549C0
// FUNCTION: fn_20199
void CRagEffect::BlackMaximize(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<47>(*this, "effect\\black_maximize_power_sword_bic.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_GUARD, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\a01.bmp", 0, false, true, false);
  this->lastPrim->size = 11.0f;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 10.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 1.0f;
  this->lastPrim->slots[0].height[0] = 0.0f;
  this->lastPrim->slots[0].flag1[0] = 1;
}

// OFFSET: 0x00C3F7A0
// FUNCTION: fn_20121
void CRagEffect::WaterBallBurst() {
  if (this->stateCnt != 0) {
    return;
  }

  g_modeMgr.GetGameMode();
  g_soundMgr->PlayWave("effect\\wizard_waterball_chulung.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);

  this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 30;
  this->lastPrim->renderFlag |= 0x200u;
  this->lastPrim->latitude = 90.0f;
  this->lastPrim->radiusSpeed = 1.75f;
  CEffectPrim& firstRing = *this->lastPrim;
  firstRing.radiusAccel = -(firstRing.radiusSpeed / static_cast<float>(firstRing.duration)) * 0.5f;
  this->lastPrim->innerSize = 12.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
  this->lastPrim->fadeOutCnt = 10;
  this->lastPrim->InitSegment();
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);

  this->lastPrim = this->LaunchEffectPrim(PP_3DSPHERE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 30;
  this->lastPrim->radiusSpeed = 1.15f;
  CEffectPrim& droplets = *this->lastPrim;
  droplets.radiusAccel = -(droplets.radiusSpeed / static_cast<float>(droplets.duration)) * 0.5f;
  this->lastPrim->longSpeed = 3.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
  this->lastPrim->fadeOutCnt = 10;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ice.tga", 0, false, true, false);

  this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 20;
  this->lastPrim->renderFlag |= 0x200u;
  this->lastPrim->latitude = 90.0f;
  this->lastPrim->radiusSpeed = 1.75f;
  CEffectPrim& secondRing = *this->lastPrim;
  secondRing.radiusAccel = -(secondRing.radiusSpeed / static_cast<float>(secondRing.duration)) * 0.5f;
  this->lastPrim->innerSize = 12.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
  this->lastPrim->fadeOutCnt = 10;
  this->lastPrim->InitSegment();
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
}


// OFFSET: 0x00C5A550
// FUNCTION: fn_20218
void CRagEffect::TexturedDoubleRing(const char* name, char level) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DAURA, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (level == 1) {
    this->lastPrim->size = 15.0f;
  } else if (level == 2) {
    this->lastPrim->size = 17.0f;
  } else if (level == 3) {
    this->lastPrim->size = 18.0f;
  } else {
    this->lastPrim->size = 4.0f;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  float& distance = this->lastPrim->slots[0].distance;
  if (level == 3) {
    distance = 24.0f;
  } else {
    distance = 15.0f;
  }
  this->lastPrim->slots[1].distance = this->lastPrim->slots[0].distance;
  this->lastPrim->slots[0].riseAngle = 0;
  this->lastPrim->slots[1].riseAngle = 180;
  this->lastPrim->slots[0].alphaB = 200;
  this->lastPrim->slots[1].alphaB = 200;
  this->lastPrim->slots[0].height[0] = -1.0f;
  this->lastPrim->slots[1].height[0] = -1.0f;
}

// OFFSET: 0x00C41470
// FUNCTION: fn_20136
void CRagEffect::TexturedQuadSpin(const char* name, char phase, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_BASH3D, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  for (int slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].height[4] = static_cast<float>(kind);

    if (kind == 2 || kind == 3 || kind == 6) {
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].distance = 2.0f;
    } else {
      this->lastPrim->slots[slot].process = -24;
      this->lastPrim->slots[slot].distance = 2.0f;
    }

    if (kind == 3) {
      this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>(90 * slot + phase * 7);
    } else {
      this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>(90 * slot + phase * 22);
    }
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].height[0] = -12.0f;
  }
}

// OFFSET: 0x00C425A0
// FUNCTION: fn_45478
void CRagEffect::TexturedFourRing(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_RECT_UP2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA;
  this->lastPrim->renderFlag |= 5u;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  int index;

  for (index = 0; index < 2; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;

    if (kind == 0 || kind == 10 || kind == 20) {
      this->lastPrim->slots[index].maxHeight = static_cast<float>(index) + 30.0f;
    } else {
      this->lastPrim->slots[index].maxHeight = static_cast<float>(index) + 20.0f;
    }

    if (kind == 0 || kind == 10) {
      this->lastPrim->slots[index].alphaB = 65;
      this->lastPrim->slots[index].alphaT = 2415;
    } else if (kind == 20) {
      this->lastPrim->slots[index].alphaB = 65;
      this->lastPrim->slots[index].alphaT = 2170;
    } else if (kind == 21) {
      this->lastPrim->slots[index].alphaB = 32;
      this->lastPrim->slots[index].alphaT = 2140;
    } else {
      this->lastPrim->slots[index].alphaB = 32;
      this->lastPrim->slots[index].alphaT = 2385;
    }

    if (kind >= 10 && kind < 20) {
      if (this->duration > 30000) {
        this->lastPrim->slots[index].alphaT = 30000;
      } else {
        this->lastPrim->slots[index].alphaT = static_cast<std::int16_t>(this->duration - 90);
      }
    }

    if (kind == 10 || kind == 20) {
      this->lastPrim->slots[index].height[0] = static_cast<float>(index) * 0.4f + 7.0f;
    } else if (kind == 11 || kind == 21) {
      this->lastPrim->slots[index].height[0] = static_cast<float>(index) * 0.4f + 8.5f;
    } else if (kind == 0) {
      this->lastPrim->slots[index].height[0] = static_cast<float>(index) * 0.4f + 12.5f;
    } else {
      this->lastPrim->slots[index].height[0] = static_cast<float>(index) * 0.4f + 14.0f;
    }

    this->lastPrim->slots[index].height[1] = this->lastPrim->slots[index].height[0];
    this->lastPrim->slots[index].height[4] = kind;
  }

  for (index = 2; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;

    if (kind == 0 || kind == 10 || kind == 20) {
      this->lastPrim->slots[index].maxHeight = static_cast<float>(index) + 30.0f;
    } else {
      this->lastPrim->slots[index].maxHeight = static_cast<float>(index) + 20.0f;
    }

    if (kind == 10 || kind == 20) {
      this->lastPrim->slots[index].distance = static_cast<float>(index - 2) * 30.2f;
    } else if (kind == 11 || kind == 21) {
      this->lastPrim->slots[index].distance = static_cast<float>(index - 2) * 30.2f + 15.1f;
    } else if (kind == 0) {
      this->lastPrim->slots[index].distance = static_cast<float>(index - 2) * 53.2f;
    } else {
      this->lastPrim->slots[index].distance = static_cast<float>(index - 2) * 53.2f + 26.6f;
    }

    if (kind == 10 || kind == 20) {
      this->lastPrim->slots[index].height[0] = 7.8f;
    } else if (kind == 11 || kind == 21) {
      this->lastPrim->slots[index].height[0] = 9.3f;
    } else if (kind == 0) {
      this->lastPrim->slots[index].height[0] = 13.3f;
    } else {
      this->lastPrim->slots[index].height[0] = 14.8f;
    }

    this->lastPrim->slots[index].height[1] = this->lastPrim->slots[index].height[0];
    if (kind >= 10) {
      this->lastPrim->slots[index].height[3] = 18.6f;
    } else {
      this->lastPrim->slots[index].height[3] = 26.6f;
    }

    if (kind == 0 || kind == 10 || kind == 20) {
      this->lastPrim->slots[index].alphaB = 15;
    } else {
      this->lastPrim->slots[index].alphaB = 15;
    }

    if (kind >= 20) {
      this->lastPrim->slots[index].alphaT = 2170;
    } else {
      this->lastPrim->slots[index].alphaT = 2415;
    }

    if (kind >= 10 && kind < 20) {
      if (this->duration > 30000) {
        this->lastPrim->slots[index].alphaT = 30000;
      } else {
        this->lastPrim->slots[index].alphaT = static_cast<std::int16_t>(this->duration - 90);
      }
    }

    this->lastPrim->slots[index].height[4] = kind;
  }
}

// OFFSET: 0x00C42B40
// FUNCTION: fn_20139
void CRagEffect::TexturedSkillIcon(const char* name, std::int16_t level, std::int16_t mode) {
  char iconName[64];
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != (level == 0 ? 0 : level)) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ASURACASTING, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  if (mode == 2) {
    std::sprintf(iconName, "유저인터페이스\\item\\%s.bmp", CSkillInfo::IdName(2285));
    this->lastPrim->textures[0] = g_texMgr.Load(iconName, 0, false, true, false);
  } else if (level > 0) {
    int skillId;
    if (rand() % 2 == 0) {
      skillId = rand() % 12 + 9;
    } else {
      skillId = rand() % 13 + 80;
    }

    std::sprintf(iconName, "유저인터페이스\\item\\%s.bmp", CSkillInfo::IdName(skillId));
    this->lastPrim->textures[0] = g_texMgr.Load(iconName, 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  }

  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  for (int ec = 0; ec < 1; ++ec) {
    this->lastPrim->slots[ec].life = 1;
    this->lastPrim->slots[ec].process = 0;

    if (level > 0) {
      this->lastPrim->slots[ec].distance = 5.0f;
      this->lastPrim->slots[ec].height[0] = 1.0f;
      this->lastPrim->slots[ec].flag1[4] = 4;
    } else {
      if (mode == 3) {
        this->lastPrim->slots[ec].distance = 7.0f;
      } else {
        this->lastPrim->slots[ec].distance = 18.0f;
      }
      this->lastPrim->slots[ec].height[0] = 0.0f;
      this->lastPrim->slots[ec].flag1[4] = 1;
    }

    this->lastPrim->slots[ec].alphaB = 0;
    this->lastPrim->slots[ec].flag1[0] = 0;

    for (int index = 1; index < 21; ++index) {
      this->lastPrim->slots[ec].height[index] = 0.0f;
    }

    this->lastPrim->slots[ec].flag1[5] = 0;
  }
}

// OFFSET: 0x00C59960
// FUNCTION: fn_20214
void CRagEffect::TrackTarget() {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  const CRenderObject* target = nullptr;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_LINELINK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_center.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 0.0f;
  this->lastPrim->slots[0].maxHeight = 0.2f;
  this->lastPrim->slots[0].height[4] = 2.0f;
  this->lastPrim->slots[0].vecTNow = this->placement.position;
  this->lastPrim->slots[0].height[0] = this->deltaPos.y;

  if (this->lastPrim->slots[0].height[0] > 0.0f) {
    if (this->lastPrim->slots[0].height[0] == static_cast<float>(g_session.m_aid)) {
      target = static_cast<const CRenderObject*>(gameMode->scene->player);
    } else {
      target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->lastPrim->slots[0].height[0]));
    }
  }

  if (target != nullptr) {
    this->lastPrim->slots[0].vecTPre = target->placement.position;
  } else {
    this->lastPrim->slots[0].life = 0;
  }

  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C59B80
// FUNCTION: fn_20215
void CRagEffect::TrackTargetWide() {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  const CRenderObject* target = nullptr;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_LINELINK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_center.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 0.0f;
  this->lastPrim->slots[0].maxHeight = 0.7f;
  this->lastPrim->slots[0].height[4] = 3.0f;
  this->lastPrim->slots[0].vecTNow = this->placement.position;
  this->lastPrim->slots[0].height[0] = this->deltaPos.y;

  if (this->lastPrim->slots[0].height[0] > 0.0f) {
    if (this->lastPrim->slots[0].height[0] == static_cast<float>(g_session.m_aid)) {
      target = static_cast<const CRenderObject*>(gameMode->scene->player);
    } else {
      target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->lastPrim->slots[0].height[0]));
    }
  }

  if (target != nullptr) {
    this->lastPrim->slots[0].vecTPre = target->placement.position;
  } else {
    this->lastPrim->slots[0].life = 0;
  }

  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C59DA0
// FUNCTION: fn_20216
void CRagEffect::TrackCloud(char kind) {
  float scale = 0.0f;
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  const CRenderObject* target = nullptr;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_LINELINK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].alphaB = 45;
  this->lastPrim->slots[0].distance = 0.0f;
  this->lastPrim->slots[0].maxHeight = 0.4f;

  if (kind == 2) {
    this->lastPrim->slots[0].height[4] = 4.0f;
  } else {
    this->lastPrim->slots[0].height[4] = scale;
  }
  this->lastPrim->slots[0].vecTNow = this->placement.position;
  this->lastPrim->slots[0].height[0] = this->deltaPos.y;

  if (this->lastPrim->slots[0].height[0] > 0.0f) {
    if (this->lastPrim->slots[0].height[0] == static_cast<float>(g_session.m_aid)) {
      target = static_cast<const CRenderObject*>(gameMode->scene->player);
    } else {
      target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->lastPrim->slots[0].height[0]));
    }
  }

  if (target != nullptr) {
    this->lastPrim->slots[0].vecTPre = target->placement.position;
  } else {
    this->lastPrim->slots[0].life = 0;
  }

  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C64590
// FUNCTION: fn_20261
void CRagEffect::TexturedSlashFan(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_STIN, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  CRenderObject& primRender = *this->lastPrim;
  primRender.placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = index - 3;
    this->lastPrim->slots[index].distance = 20.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandom(5)) + (this->placement.position.y - 10.0f);
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index);
    this->lastPrim->slots[index].height[1] = 0.8f;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[3] = 0;
  }
}

// OFFSET: 0x00C66460
// FUNCTION: fn_20274
void CRagEffect::TexturedMark(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_STORMKICK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 40.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].distance = 2.0f;
  this->lastPrim->slots[0].height[0] = 50.0f;
  this->lastPrim->slots[0].height[1] = 5.0f;
  this->lastPrim->slots[0].flag1[0] = 10;
  this->lastPrim->slots[0].flag1[4] = kind;
  this->lastPrim->slots[0].flag1[5] = 0;

  if (kind == 10) {
    this->lastPrim->slots[0].maxHeight = 14.0f;
    this->lastPrim->slots[0].height[0] = 70.0f;
    this->lastPrim->slots[0].flag1[0] = 14;
    this->lastPrim->slots[0].distance = 0.0f;
    this->lastPrim->slots[0].flag1[5] = 1;
    return;
  }

  if (kind == 2) {
    this->lastPrim->slots[0].flag1[5] = 10;
  }
}

// OFFSET: 0x00C61830
// FUNCTION: fn_20247
void CRagEffect::TexturedSpray(const char* name) {
  if (this->stateCnt != 0) {
    return;
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_INTIMIDATE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->placement.position.y -= 12.0f;

  for (int index = 0; index < 4; ++index) {
    int slot = index;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].vecBNow = this->deltaPos;
    this->lastPrim->slots[slot].process = -18 - ClampedRandom(30);
    this->lastPrim->slots[slot].distance = 12.0f;
    this->lastPrim->slots[slot].height[0] = 1.5f;
    this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[slot].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[slot].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot].height[1] = 3.5f;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].flag1[0] = 1;
  }
}

// OFFSET: 0x00C54770
// FUNCTION: fn_20198
void CRagEffect::TexturedLevelRing(const char* name, int process, char level) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GROUNDSHAKE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (level == 1) {
    this->lastPrim->size = 101.0f;
  } else if (level == 2) {
    this->lastPrim->size = 102.0f;
  } else if (level == 3) {
    this->lastPrim->size = 111.0f;
  } else if (level == 4) {
    this->lastPrim->size = 113.0f;
  } else if (level == 10) {
    this->lastPrim->size = 114.0f;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = process;
  if (level == 3) {
    this->lastPrim->slots[0].distance = 13.0f;
    this->lastPrim->slots[0].height[0] = -5.0f - static_cast<float>(rand() % 6);
  } else {
    this->lastPrim->slots[0].distance = 15.0f;
    this->lastPrim->slots[0].height[0] = -5.0f;
  }

  this->lastPrim->slots[0].riseAngle = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}


// OFFSET: 0x00C65F80
// FUNCTION: fn_20272
void CRagEffect::FeatherBurst(const char* name, std::int16_t angle, char) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SPHEREWIND2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_ROSE_PINK;

  int slot;
  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 0;
  }

  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = -ClampedRandom(20);
    this->lastPrim->slots[slot].maxHeight = static_cast<float>(ClampedRandom(11)) * 0.2f + 2.0f;
    this->lastPrim->slots[slot].distance = 5.0f;
    this->lastPrim->slots[slot].height[0] = -10.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>(slot * 45 + angle);
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(91) + 180);
    this->lastPrim->slots[slot].height[1] = static_cast<float>(ClampedRandom(4) + 3);
  }
}

// OFFSET: 0x00C661F0
// FUNCTION: fn_20273
void CRagEffect::FeatherRing(const char* name, std::int16_t angle, char large) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SPHEREWIND, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  if (large == 1) {
    this->lastPrim->size = TEI_RECT_ROSE_PINK;
  } else {
    this->lastPrim->size = TEI_RECT_SOFT_BLUE;
  }

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = static_cast<float>(ClampedRandom(11)) * 0.2f + 4.0f;
    this->lastPrim->slots[index].distance = 14.0f;
    this->lastPrim->slots[index].height[0] = -14.0f;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 45 + angle);
    this->lastPrim->slots[index].alphaB = 100;
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(91) + 180);
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandom(4) + 3);
  }
}

// OFFSET: 0x00C6CB70
// FUNCTION: fn_20297
void CRagEffect::TexturedSlam(const char* name, std::int16_t kind, char) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_RISING_FAN, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  for (int ec = 0; ec < 1; ++ec) {
    this->lastPrim->slots[ec].life = 1;
    this->lastPrim->slots[ec].process = 0;

    if (kind == 1) {
      this->lastPrim->slots[ec].distance = 21.0f;
      this->lastPrim->slots[ec].flag1[4] = 6;
    } else if (kind == 2) {
      this->lastPrim->slots[ec].distance = 21.0f;
      this->lastPrim->slots[ec].flag1[4] = 7;
    } else {
      this->lastPrim->slots[ec].distance = 13.0f;
      this->lastPrim->slots[ec].flag1[4] = 5;
    }

    this->lastPrim->slots[ec].height[0] = 0.0f;
    this->lastPrim->slots[ec].alphaB = 0;
    this->lastPrim->slots[ec].flag1[0] = 0;

    for (int step = 1; step < 21; ++step) {
      this->lastPrim->slots[ec].height[step] = 0.0f;
    }
  }
}

// OFFSET: 0x00C6CDE0
// FUNCTION: fn_20298
void CRagEffect::BubbleSpiral(std::int16_t angle, const char*, char flag) {
  char name[64];

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  if (this->duration < 100) {
    this->duration = 100;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GROUND_ARC, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 27;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  for (int index = 0; index < 27; ++index) {
    std::sprintf(name, "effect\\W_bubble%02d.tga", index + 1);
    this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
  }

  if (flag == 1) {
    this->lastPrim->size = 4.0f;
  } else {
    this->lastPrim->size = 0.0f;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 30.0f;
  this->lastPrim->slots[0].rotStart = 180;
  this->lastPrim->slots[0].alphaB = angle + 135;
  this->lastPrim->slots[0].distance = 3.5f;
  this->lastPrim->slots[0].riseAngle = 80;
  this->lastPrim->slots[0].alphaT = flag;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 360;
  this->lastPrim->slots[1].maxHeight = 29.0f;
  this->lastPrim->slots[1].rotStart = 270;
  this->lastPrim->slots[1].alphaB = angle + 90;
  this->lastPrim->slots[1].distance = 3.5f;
  this->lastPrim->slots[1].riseAngle = 80;
  this->lastPrim->slots[1].alphaT = flag;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 28.0f;
  this->lastPrim->slots[2].rotStart = 0;
  this->lastPrim->slots[2].alphaB = angle + 45;
  this->lastPrim->slots[2].distance = 3.5f;
  this->lastPrim->slots[2].riseAngle = 80;
  this->lastPrim->slots[2].alphaT = flag;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 360;
  this->lastPrim->slots[3].maxHeight = 27.0f;
  this->lastPrim->slots[3].rotStart = 90;
  this->lastPrim->slots[3].alphaB = angle;
  this->lastPrim->slots[3].distance = 3.5f;
  this->lastPrim->slots[3].riseAngle = 80;
  this->lastPrim->slots[3].alphaT = flag;
  this->lastPrim->slots[3].vecBNow.y = 0.0f;

  for (int index = 0; index < 4; ++index) {
    for (int step = 0; step < 21; ++step) {
      this->lastPrim->slots[index].height[step] = 0.0f;
      this->lastPrim->slots[index].flag1[step] = 0;
    }
  }
}

// OFFSET: 0x00C6D2C0
// FUNCTION: fn_20299
void CRagEffect::BubbleSpiralKind(std::int16_t angle, const char*, char kind) {
  char name[64];

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  if (this->duration < 100) {
    this->duration = 100;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GROUND_ARC_STEP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;

  if (kind <= 1) {
    this->lastPrim->totalTexture = 27;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    for (int index = 0; index < 27; ++index) {
      std::sprintf(name, "effect\\W_bubble%02d.tga", index + 1);
      this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
    }

    if (kind == 1) {
      this->lastPrim->size = 4.0f;
    } else {
      this->lastPrim->size = 0.0f;
    }
  } else if (kind <= 3) {
    this->lastPrim->totalTexture = 29;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    for (int index = 0; index < 29; ++index) {
      std::sprintf(name, "effect\\W_A_top%02d.tga", index + 1);
      this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
    }

    if (kind == 3) {
      this->lastPrim->size = 4.0f;
    } else {
      this->lastPrim->size = 0.0f;
    }
  }

  int slot0 = 0;
  this->lastPrim->slots[slot0].life = 1;
  this->lastPrim->slots[slot0].process = 0;
  this->lastPrim->slots[slot0].fullDisplayAngle = 360;
  this->lastPrim->slots[slot0].maxHeight = 30.0f;
  this->lastPrim->slots[slot0].rotStart = 180;
  this->lastPrim->slots[slot0].alphaB = angle + 135;
  this->lastPrim->slots[slot0].distance = 4.1f;
  this->lastPrim->slots[slot0].riseAngle = 80;
  this->lastPrim->slots[slot0].alphaT = kind;
  this->lastPrim->slots[slot0].vecBNow.y = 0.0f;

  int slot1 = 1;
  this->lastPrim->slots[slot1].life = 1;
  this->lastPrim->slots[slot1].process = 0;
  this->lastPrim->slots[slot1].fullDisplayAngle = 360;
  this->lastPrim->slots[slot1].maxHeight = 29.0f;
  this->lastPrim->slots[slot1].rotStart = 270;
  this->lastPrim->slots[slot1].alphaB = angle + 90;
  this->lastPrim->slots[slot1].distance = 4.1f;
  this->lastPrim->slots[slot1].riseAngle = 80;
  this->lastPrim->slots[slot1].alphaT = kind;
  this->lastPrim->slots[slot1].vecBNow.y = 0.0f;

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 28.0f;
  this->lastPrim->slots[2].rotStart = 0;
  this->lastPrim->slots[2].alphaB = angle + 45;
  this->lastPrim->slots[2].distance = 4.1f;
  this->lastPrim->slots[2].riseAngle = 80;
  this->lastPrim->slots[2].alphaT = kind;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 360;
  this->lastPrim->slots[3].maxHeight = 27.0f;
  this->lastPrim->slots[3].rotStart = 90;
  this->lastPrim->slots[3].alphaB = angle;
  this->lastPrim->slots[3].distance = 4.1f;
  this->lastPrim->slots[3].riseAngle = 80;
  this->lastPrim->slots[3].alphaT = kind;
  this->lastPrim->slots[3].vecBNow.y = 0.0f;

  for (int index = 0; index < 4; ++index) {
    int slot = index;
    for (int step = 0; step < 21; ++step) {
      this->lastPrim->slots[slot].height[step] = 0.0f;
      this->lastPrim->slots[slot].flag1[step] = 0;
    }

    if (this->duration <= 60) {
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].process = index * -5;
    }
  }
}

// OFFSET: 0x00C54BE0
// FUNCTION: fn_20200
void CRagEffect::KyrieGuard(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<48>(*this, "effect\\kyrie_guard.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_GUARD, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\guardK2.tga", 0, false, true, false);
  this->lastPrim->size = 11.0f;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 7.8f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 1.0f;
  this->lastPrim->slots[0].height[0] = 0.0f;

  if (kind == 2) {
    this->lastPrim->slots[0].flag1[0] = 2;
    return;
  }

  if (kind == 4) {
    this->lastPrim->slots[0].flag1[0] = 4;
    return;
  }

  if (kind == 5) {
    this->lastPrim->slots[0].flag1[0] = 5;
    return;
  }

  this->lastPrim->slots[0].flag1[0] = 0;

  if (kind == 3) {
    this->lastPrim->slots[0].flag1[0] = 3;
  }
}

// OFFSET: 0x00C719E0
// FUNCTION: fn_20320
void CRagEffect::TexturedColumn(const char* name, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_GLOW_FOLLOW, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;

  if (kind == 30) {
    this->lastPrim->slots[0].distance = 36.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = POLYGON_FRAME_GREEN;
  } else if (kind == 31) {
    this->lastPrim->slots[0].distance = 36.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = POLYGON_FRAME_PALE_GREEN;
  } else {
    this->lastPrim->slots[0].distance = 5.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 10.0f;
    this->lastPrim->slots[0].flag1[2] = POLYGON_FRAME_UNKNOWN_2;
  }

  this->lastPrim->slots[0].height[10] = 0.0f;
  this->lastPrim->slots[0].fullDisplayAngle = 135;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[4] = kind;
}

// OFFSET: 0x00C5B2F0
// FUNCTION: fn_20220
void CRagEffect::TexturedSparkle(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_LIGHTSPHERE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].alphaB = 40;
    this->lastPrim->slots[index].distance = 1.0f;
    this->lastPrim->slots[index].height[3] = 10.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].maxHeight = static_cast<float>(ClampedRandom(2) + 1);

    if (ClampedRandom(2) == 0) {
      this->lastPrim->slots[index].height[0] = 105.0f;
      this->lastPrim->slots[index].height[1] = 105.0f;
      this->lastPrim->slots[index].height[2] = 255.0f;
    } else {
      this->lastPrim->slots[index].height[0] = 55.0f;
      this->lastPrim->slots[index].height[1] = 55.0f;
      this->lastPrim->slots[index].height[2] = 225.0f;
    }
  }
}

// OFFSET: 0x00C615A0
// FUNCTION: fn_20246
void CRagEffect::TexturedSprayKind(const char* name, float spin, char kind) {
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_INTIMIDATE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->placement.position.y -= 12.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    vector3d& target = this->lastPrim->slots[index].vecBNow;
    target = this->deltaPos;
    this->lastPrim->slots[index].process = -18 - ClampedRandom(30);
    this->lastPrim->slots[index].distance = 12.0f;
    this->lastPrim->slots[index].height[0] = 1.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[index].height[1] = spin;
    this->lastPrim->slots[index].alphaB = 0;

    if (kind == 1) {
      this->lastPrim->slots[index].flag1[0] = 6;
    } else if (kind == 7) {
      this->lastPrim->slots[index].flag1[0] = 7;
    } else if (kind == 8) {
      this->lastPrim->slots[index].flag1[0] = 8;
    } else {
      if (kind == 9) {
        this->lastPrim->slots[index].flag1[0] = 9;
      } else {
        this->lastPrim->slots[index].flag1[0] = 2;
      }
    }
  }
}

// OFFSET: 0x00C64040
// FUNCTION: fn_20259
void CRagEffect::TexturedSlashWave(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_STIN4, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  CRenderObject& primRender = *this->lastPrim;
  primRender.placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(11)) * 0.5f + 10.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[index].vecBNow.y = this->placement.position.y - 10.0f;
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index);
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandom(21)) * 0.1f + 1.0f;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = 0;

    if (kind == 0) {
      this->lastPrim->slots[index].flag1[2] = 0;
    } else if (kind == 1) {
      this->lastPrim->slots[index].flag1[2] = 1;
    }

    this->lastPrim->slots[index].flag1[3] = 1;
  }
}


// OFFSET: 0x00C6F4B0
// FUNCTION: fn_20308
void CRagEffect::TexturedSwirl(unsigned char clockwise, const char* name) {
  if (name == nullptr) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  const int direction = clockwise * 2 - 1;

  for (EffectPrimitiveSlot& slot : this->lastPrim->slots) {
    slot.life = 1;
    slot.process = 0;
    slot.distance = 100.0f;
    slot.maxHeight = static_cast<float>(ClampedRandom(6)) * 0.1f + 0.5f;
    slot.flag1[0] = static_cast<char>(ClampedRandom(3) + 125);
    slot.height[0] = (static_cast<float>(ClampedRandom(11)) + 15.0f) * static_cast<float>(direction);
    slot.height[1] = static_cast<float>(ClampedRandom(200));
    slot.height[2] = static_cast<float>(ClampedRandom(31)) + 40.0f;
    slot.height[3] = static_cast<float>(ClampedRandom(11)) * 0.1f + 1.0f;
    this->lastPrim->Get_Angle(this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &slot.riseAngle);
    slot.alphaB = 0;
  }
}

// OFFSET: 0x00C470D0
// FUNCTION: fn_20155
void CRagEffect::TexturedFlare(const char* name, char size, float, float) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GI_4, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = static_cast<float>(size);
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 15.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].alphaB = static_cast<std::int16_t>(ClampedRandom(100));
  this->lastPrim->slots[0].distance = 2.6f;
  this->lastPrim->slots[0].riseAngle = 80;

  int slot = 0;
  for (int index = 0; index < 21; ++index) {
    this->lastPrim->slots[slot].height[index] = 0.0f;
    this->lastPrim->slots[slot].flag1[index] = 0;
  }
}

// OFFSET: 0x00C45200
// FUNCTION: fn_20148
void CRagEffect::TexturedHalo(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_LANDPROTECTOR, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;

  if (kind == 2) {
    this->lastPrim->slots[0].distance = 12.0f;
  } else if (kind == 3) {
    this->lastPrim->slots[0].distance = 10.0f;
  } else if (kind == 4) {
    this->lastPrim->slots[0].distance = 12.0f;
  } else if (kind == 10) {
    this->lastPrim->slots[0].distance = 30.0f;
  } else if (kind == 11) {
    this->lastPrim->slots[0].distance = 28.0f;
  } else if (kind == 12) {
    this->lastPrim->slots[0].distance = 20.0f;
  } else {
    this->lastPrim->slots[0].distance = 7.0f;
  }

  if (kind == 3) {
    this->lastPrim->slots[0].rotStart = 225;
    this->lastPrim->slots[0].alphaB = 250;
    this->lastPrim->size = 111.0f;
  } else if (kind == 4) {
    this->lastPrim->slots[0].rotStart = 0;
    this->lastPrim->slots[0].alphaB = 200;
    this->lastPrim->size = 4.0f;
  } else if (kind == 10 || kind == 11 || kind == 12) {
    this->lastPrim->slots[0].rotStart = 0;
    this->lastPrim->slots[0].alphaB = 200;
    this->lastPrim->size = 10.0f;
  } else {
    this->lastPrim->slots[0].rotStart = 0;
    this->lastPrim->slots[0].alphaB = 100;
    this->lastPrim->size = 5.0f;
  }

  this->lastPrim->slots[0].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].height[0] = -2.0f;
  this->lastPrim->slots[0].height[4] = static_cast<float>(kind);

  if (kind == 10 || kind == 11 || kind == 12) {
    this->lastPrim->slots[0].riseAngle = 360;
  }
}

// OFFSET: 0x00C642E0
// FUNCTION: fn_20260
void CRagEffect::TexturedSlashCross(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt >= 5) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_STIN5, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  CRenderObject& primRender = *this->lastPrim;
  primRender.placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = index - 3;
    this->lastPrim->slots[index].distance = 20.0f;
    this->lastPrim->slots[index].alphaB = 0;

    if (this->stateCnt == 0) {
      this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
      this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    } else if (this->stateCnt == 1) {
      this->lastPrim->slots[index].vecBNow.x = this->placement.position.x + 5.0f;
      this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    } else if (this->stateCnt == 2) {
      this->lastPrim->slots[index].vecBNow.x = this->placement.position.x - 5.0f;
      this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    } else if (this->stateCnt == 3) {
      this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
      this->lastPrim->slots[index].vecBNow.z = this->placement.position.z + 5.0f;
    } else {
      this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
      this->lastPrim->slots[index].vecBNow.z = this->placement.position.z - 5.0f;
    }

    this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandom(5)) + (this->placement.position.y - 10.0f);
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index);
    int slot = index;
    this->lastPrim->slots[slot].height[1] = 1.5f;
    this->lastPrim->slots[slot].flag1[0] = 0;
    this->lastPrim->slots[slot].flag1[3] = 1;
  }
}

// OFFSET: 0x00C65820
// FUNCTION: fn_20270
void CRagEffect::TexturedOrbit(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SOULLINK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 2.5f;
  this->lastPrim->slots[0].height[10] = this->deltaPos.y;
  this->lastPrim->slots[0].height[13] = 0.0f;
  this->lastPrim->slots[0].height[14] = 0.0f;
  this->lastPrim->slots[0].height[15] = 0.0f;
  this->lastPrim->slots[0].height[0] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[1] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[3] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].vecTNow.x = 0.0f;
  this->lastPrim->slots[0].vecBPre.x = -g_sinTable[90] * 30.0f;
  this->lastPrim->slots[0].vecBPre.y = -(g_sinTable[0] * 20.0f) - 40.0f;
  this->lastPrim->slots[0].vecBPre.z = 0.0f;
}

// OFFSET: 0x00C612D0
// FUNCTION: fn_20245
void CRagEffect::TexturedCross(const char* name, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_MAPPILLAR, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ADDITIVE;

  if (kind != 0) {
    return;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 200;
    this->lastPrim->slots[index].fullDisplayAngle = 360;
    this->lastPrim->slots[index].maxHeight = 120.0f;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 90);
    this->lastPrim->slots[index].alphaB = 40;
    this->lastPrim->slots[index].distance = static_cast<float>(index) * 0.5f + 6.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(83 - index);
    this->lastPrim->slots[index].alphaT = 1;
    this->lastPrim->slots[index].vecBNow.y = 0.0f;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }
  }
}

// OFFSET: 0x00C63D60
// FUNCTION: fn_20258
void CRagEffect::TexturedSlashLevel(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_STIN2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  CRenderObject& primRender = *this->lastPrim;
  primRender.placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;

    if (kind == 4 || kind == 5) {
      this->lastPrim->slots[index].distance = 25.0f;
      this->lastPrim->slots[index].flag1[3] = 3;
    } else if (kind > 1) {
      this->lastPrim->slots[index].distance = 6.0f;
      this->lastPrim->slots[index].flag1[3] = 2;
    } else {
      this->lastPrim->slots[index].distance = 25.0f;
      this->lastPrim->slots[index].flag1[3] = 0;
    }

    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[index].vecBNow.y = this->placement.position.y - 10.0f;
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index);
    this->lastPrim->slots[index].height[1] = 2.0f;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = 0;

    if (kind == 0 || kind == 2 || kind == 4) {
      this->lastPrim->slots[index].flag1[2] = 0;
    } else if (kind == 1 || kind == 3 || kind == 5) {
      this->lastPrim->slots[index].flag1[2] = 1;
    }

    if (kind == 2 || kind == 3) {
      this->lastPrim->slots[index].flag1[4] = 1;
    } else {
      this->lastPrim->slots[index].flag1[4] = 0;
    }
  }
}



// OFFSET: 0x00C51D80
// FUNCTION: fn_20191
void CRagEffect::GRANDCROSS2(char flag) {
  this->placement.position.x = this->parent->placement.position.x;
  this->placement.position.y = this->parent->placement.position.y;
  this->placement.position.z = this->parent->placement.position.z;
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GRANDCROSS2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (flag == 0) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_black.tga", 0, false, true, false);
  }
  this->lastPrim->size = 1.0f;
  for (int i = 0; i < 2; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    this->lastPrim->slots[i].maxHeight = 60.0f;
    this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(i * 90);
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].height[0] = 24.0f;
    this->lastPrim->slots[i].height[1] = 3.2f;
    this->lastPrim->slots[i].height[2] = 0.0f;
  }
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C5B940
// FUNCTION: fn_20223
void CRagEffect::Magnum2(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->flag = 0;
  }

  if (this->stateCnt == 20) {
    PlayEffectWaveAt<49>(*this, "permeter_attack.wav", 0.0f);
  } else if (this->stateCnt == 30) {
    PlayEffectWaveAt<50>(*this, "effect\\EF_MagnumBreak.wav", 0.0f);
  }

  if (this->stateCnt >= 25 && this->stateCnt <= 55 && this->stateCnt % 3 == 0) {
    ++this->flag;

    if (this->flag < 11) {
      const int time = this->stateCnt - 25;

      this->lastPrim = this->LaunchEffectPrim(PP_MAGNUM2, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->totalTexture = 1;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
      this->lastPrim->size = TEI_RECT_WHITE_ADDITIVE;

      int i;
      for (i = 0; i < 4; ++i) {
        this->lastPrim->slots[i].life = 0;
      }

      for (i = 0; i < 2; ++i) {
        this->lastPrim->slots[i].life = 1;
        this->lastPrim->slots[i].process = 0;
        this->lastPrim->slots[i].fullDisplayAngle = 360;
        this->lastPrim->slots[i].maxHeight = 20.0f - static_cast<float>(time) * 0.7f;
        this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(i * 9 + time * 6);
        this->lastPrim->slots[i].alphaB = 0;
        this->lastPrim->slots[i].distance = static_cast<float>(time) * 0.2f + 5.0f;
        this->lastPrim->slots[i].riseAngle = static_cast<std::int16_t>(70 - i * 8 - time * 2);
        this->lastPrim->slots[i].alphaT = static_cast<std::int16_t>(i);
      }
    }
  }
}

// OFFSET: 0x00C69350
// FUNCTION: fn_20288
void CRagEffect::TexturedCrossLevel(const char* name, char level) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GI_2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ALPHA_BLEND;
  this->lastPrim->accel = 99.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].fullDisplayAngle = 360;
    this->lastPrim->slots[index].maxHeight = 25.0f;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 90);
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].distance = static_cast<float>(index) + 1.0f;
    this->lastPrim->slots[index].riseAngle = 80;
    this->lastPrim->slots[index].alphaT = level;
    this->lastPrim->slots[index].vecBNow.y = 0.0f;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }
  }
}

// OFFSET: 0x00C51AA0
// FUNCTION: fn_20190
void CRagEffect::TexturedCrossFade(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_GI_EXPLOSION, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_SOFT_BLUE;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].fullDisplayAngle = 315;
    this->lastPrim->slots[index].maxHeight = 15.0f;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].distance = 20.0f - static_cast<float>(index) * 0.5f;
    this->lastPrim->slots[index].riseAngle = 50;
    this->lastPrim->slots[index].vecBNow.y = 0.0f;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }
  }
}

// OFFSET: 0x00C5D540
// FUNCTION: fn_20234
void CRagEffect::TexturedRain(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PRESSURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;

  if (kind == 0) {
    this->lastPrim->slots[0].distance = 12.0f;
  } else if (kind == 4) {
    this->lastPrim->slots[0].distance = 14.0f;
  } else {
    this->lastPrim->slots[0].distance = 8.0f;
  }

  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].vecBPre.x = 0.0f;
  this->lastPrim->slots[0].vecBPre.z = 0.0f;

  if (kind == 0) {
    this->lastPrim->slots[0].vecBPre.y = -115.0f;
  } else if (kind == 4) {
    this->lastPrim->slots[0].vecBPre.y = -115.0f - static_cast<float>(rand() % 56);
  } else {
    this->lastPrim->slots[0].vecBPre.y = -80.0f;
  }

  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].height[1] = 3.0f;
  this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_REVERSED_WHITE;

  if (kind == 1) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_SELECTED_TINT;
    this->lastPrim->slots[0].flag1[3] = FIELD_PANEL_TINT_RED;
  } else if (kind == 2) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_SELECTED_TINT;
    this->lastPrim->slots[0].flag1[3] = FIELD_PANEL_TINT_YELLOW;
  } else if (kind == 3) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_SELECTED_TINT;
    this->lastPrim->slots[0].flag1[3] = FIELD_PANEL_TINT_WHITE_ALPHA_BLEND;
  }

  this->lastPrim->slots[0].flag1[4] = kind;
  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C65540
// FUNCTION: fn_20269
void CRagEffect::SonicWave(char sonic) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SOULBREAKER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  if (sonic == 1) {
    this->lastPrim->totalTexture = 4;
  } else {
    this->lastPrim->totalTexture = 1;
  }
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  if (sonic == 1) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\sonic_wave1.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\sonic_wave2.tga", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\sonic_wave3.tga", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\sonic_wave4.tga", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\purpleslash.tga", 0, false, true, false);
  }

  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  CRenderObject& primRender = *this->lastPrim;
  primRender.placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].process = index - 28;
    this->lastPrim->slots[index].distance = 20.0f;
    this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandom(5)) + (this->placement.position.y - 10.0f);
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].height[1] = 0.8f;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = sonic;
  }
}


// OFFSET: 0x00C69620
// FUNCTION: fn_20289
void CRagEffect::TexturedCrossKind(const char* name, char level) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GI_2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ALPHA_BLEND;

  if (level == 3) {
    this->lastPrim->size = TEI_RECT_BLUE;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].fullDisplayAngle = 360;

    if (level == 2) {
      this->lastPrim->slots[index].maxHeight = 15.0f;
      this->lastPrim->slots[index].riseAngle = 70;
    } else {
      this->lastPrim->slots[index].maxHeight = 25.0f;
      this->lastPrim->slots[index].riseAngle = 80;
    }

    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 90);
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].distance = static_cast<float>(index) + 1.0f;
    this->lastPrim->slots[index].alphaT = level;
    this->lastPrim->slots[index].vecBNow.y = 0.0f;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }
  }
}

// OFFSET: 0x00C454C0
// FUNCTION: fn_20149
void CRagEffect::TexturedGlow(const char* name, char size) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GI_5, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = static_cast<float>(size);
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 315;
  this->lastPrim->slots[0].maxHeight = static_cast<float>(ClampedRandom(10)) + 25.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].alphaB = static_cast<std::int16_t>(50 - ClampedRandom(10));
  this->lastPrim->slots[0].riseAngle = 90;
  this->lastPrim->slots[0].alphaT = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  for (int index = 0; index < 21; ++index) {
    this->lastPrim->slots[0].height[index] = 0.0f;
    this->lastPrim->slots[0].flag1[index] = 0;
  }
}

// OFFSET: 0x00C5E240
// FUNCTION: fn_20238
void CRagEffect::TexturedScatterArc(const char* name, std::int16_t angle, char phase) {
  std::int16_t startCnt;
  const char kind = phase;
  if (kind == 0) {
    startCnt = 35;
  } else if (kind == 1) {
    startCnt = 0;
  }
  if (this->stateCnt != startCnt) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PEONG, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(11)) * 0.2f + 2.5f;
    this->lastPrim->slots[index].alphaB = 0;
    std::int16_t direction = static_cast<std::int16_t>(ClampedRandomAtZero(90) + angle);

    if (direction >= 360) {
      direction -= 360;
    }

    const float cosine = g_cosTable[direction];
    const float sine = g_sinTable[direction];
    this->lastPrim->slots[index].process = -ClampedRandomAtZero(11);
    this->lastPrim->slots[index].riseAngle = direction;
    this->lastPrim->slots[index].maxHeight = 0.03f;
    this->lastPrim->slots[index].vecBPre.x = cosine * 4.0f;
    this->lastPrim->slots[index].vecBPre.z = sine * 4.0f;
    this->lastPrim->slots[index].vecBPre.y = 0.0f;
    this->lastPrim->slots[index].vecBNow.y = -4.0f;
    this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[3] = static_cast<float>(ClampedRandomAtZero(360));
  }
}

// OFFSET: 0x00C5E540
// FUNCTION: fn_48557
void CRagEffect::TexturedLateDrop(const char* name) {
  if (this->stateCnt != 35) {
    return;
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_EFFECTTEXTURE2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 22.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 8.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].fullDisplayAngle = 135;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[2] = 2;
  this->lastPrim->slots[0].height[10] = 0.0f;
}

// OFFSET: 0x00C6F190
// FUNCTION: fn_20307
void CRagEffect::LineStreak(std::int16_t kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\line3y.tga", 0, false, true, false);
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = 100.0f;

    if (kind % 10 == 0) {
      this->lastPrim->slots[index].height[0] = -15.0f - static_cast<float>(ClampedRandom(11));
    } else if (kind % 10 == 1) {
      this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandom(11)) + 15.0f;
    }

    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandom(200));
    this->lastPrim->slots[index].maxHeight = static_cast<float>(ClampedRandom(4)) * 0.1f + 0.3f;
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(31)) + 20.0f;
    this->lastPrim->slots[index].flag1[0] = static_cast<char>(ClampedRandom(3) + 0);
    this->lastPrim->slots[index].height[3] = static_cast<float>(ClampedRandom(21)) * 0.1f + 1.5f;
    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[index].riseAngle
    );
    this->lastPrim->slots[index].alphaB = 0;
  }
}

// OFFSET: 0x00C6EAF0
// FUNCTION: fn_20305
void CRagEffect::LineStreakKind(std::int16_t kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (kind < 10) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\line3.tga", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\line3y.tga", 0, false, true, false);
  }
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = 100.0f;

    if (kind % 10 == 0) {
      this->lastPrim->slots[index].height[0] = -15.0f - static_cast<float>(ClampedRandom(11));
    } else if (kind % 10 == 1) {
      this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandom(11)) + 15.0f;
    }

    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandom(200));
    if (kind < 10) {
      this->lastPrim->slots[index].maxHeight = static_cast<float>(ClampedRandom(4)) * 0.1f + 0.3f;
      this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(31)) + 20.0f;
      this->lastPrim->slots[index].flag1[0] = static_cast<char>(ClampedRandom(3) + 30);
      this->lastPrim->slots[index].height[3] = static_cast<float>(ClampedRandom(21)) * 0.1f + 1.5f;
    }
    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[index].riseAngle
    );
    this->lastPrim->slots[index].alphaB = 0;
  }
}

// OFFSET: 0x00C64FD0
// FUNCTION: fn_20266
void CRagEffect::TexturedShieldThrow(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<51>(*this, "effect\\cru_shield boomerang.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_SHIELDBOOMERANG, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  const float deltaX = this->deltaPos.x - this->placement.position.x;
  const float deltaZ = this->deltaPos.z - this->placement.position.z;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
  this->lastPrim->slots[0].distance = 7.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 255;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 8.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].height[1] = 2.0f;
  this->lastPrim->slots[0].height[2] =
    (this->lastPrim->slots[0].height[1] / this->lastPrim->slots[0].maxHeight) * (this->deltaPos.y - this->placement.position.y);
  this->lastPrim->slots[0].fullDisplayAngle = 0;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[1] = 0;
  this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_WHITE_ALPHA_BLEND;
  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C5B580
// FUNCTION: fn_20221
void CRagEffect::TexturedCrossStaged(const char* name, char level) {
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_MAPPILLAR, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (level <= 1) {
    this->lastPrim->size = TEI_RECT_SOFT_BLUE;
  } else if (level == 2) {
    this->lastPrim->size = TEI_RECT_SOFT_GREEN;
  } else if (level == 3) {
    this->lastPrim->size = TEI_RECT_SOFT_RED;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = index * 30;
    this->lastPrim->slots[index].fullDisplayAngle = 360;
    this->lastPrim->slots[index].maxHeight = 120.0f;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 90);
    this->lastPrim->slots[index].alphaB = 50;
    this->lastPrim->slots[index].vecBNow.y = 0.0f;

    if (level == 0 || level > 1) {
      this->lastPrim->slots[index].alphaB = 50;
      this->lastPrim->slots[index].distance = static_cast<float>(index) * 0.5f + 2.0f;
    } else {
      this->lastPrim->slots[index].alphaB = 70;
      this->lastPrim->slots[index].distance = static_cast<float>(index) * 0.5f + 11.0f;
    }

    this->lastPrim->slots[index].alphaT = 0;
    this->lastPrim->slots[index].riseAngle = 89;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }
  }
}

// OFFSET: 0x00C4E3F0
// FUNCTION: fn_20177
void CRagEffect::ElectricArc(char kind, std::int16_t) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ELECTRIC2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\elec1.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = 0.1f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[index].riseAngle
    );
    this->lastPrim->slots[index].distance = 0.0f;
    if (index < 2) {
      this->lastPrim->slots[index].height[0] = static_cast<float>(index * 180);
    } else {
      this->lastPrim->slots[index].height[0] = static_cast<float>(index * 180 - 360);
    }
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandom(6)) * 0.01f + 0.2f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;
    this->lastPrim->slots[index].vecTNow.y = 20.0f;

    for (int height = 20; height > 0; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
    }

    this->lastPrim->slots[index].alphaT = kind;  }
}

// OFFSET: 0x00C63A10
// FUNCTION: fn_20257
void CRagEffect::BlueRingStack() {
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SMA2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  this->lastPrim->size = 4.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  this->lastPrim->deltaPos2 = this->deltaPos2;

  for (int index = 0; index < 4; ++index) {
    if (index == 3) {
      this->lastPrim->slots[index].life = 0;
    } else {
      const float step = static_cast<float>(index);
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = 0;
      this->lastPrim->slots[index].fullDisplayAngle = 315;
      this->lastPrim->slots[index].maxHeight = 13.0f - (step + step);
      this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 90);
      this->lastPrim->slots[index].alphaB = 0;
      if (0.0f == this->deltaPos2.y) {
        this->lastPrim->slots[index].distance = step * 0.2f + 3.4f;
      } else {
        this->lastPrim->slots[index].distance = step * 0.2f + 2.4f;
      }
      this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>((11 - index) * 5);
      this->lastPrim->slots[index].vecBNow.y = 0.0f;

      for (int height = 0; height < 21; ++height) {
        this->lastPrim->slots[index].height[height] = 0.0f;
        this->lastPrim->slots[index].flag1[height] = 0;
      }
      this->lastPrim->slots[index].alphaT = 99;
    }
  }
}

// OFFSET: 0x00C58F80
// FUNCTION: fn_20210
void CRagEffect::WhiteSpray(char kind) {
  if (this->stateCnt != 0) {
    return;
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_INTIMIDATE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (kind == 4) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\white03.bmp", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\white01.bmp", 0, false, true, false);
  }
  this->placement.position.y -= 9.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].vecBNow = this->deltaPos;

    if (kind == 2) {
      this->lastPrim->slots[index].process = ClampedRandom(26) * -2;
      this->lastPrim->slots[index].flag1[0] = 2;
      this->lastPrim->slots[index].height[1] = 2.5f;
    } else if (kind == 3) {
      this->lastPrim->slots[index].process = -70 - ClampedRandom(30);
      this->lastPrim->slots[index].flag1[0] = static_cast<char>(rand() % 3 + 3);
      this->lastPrim->slots[index].height[1] = 4.0f;
    } else if (kind == 4) {
      this->lastPrim->slots[index].process = -30 - ClampedRandom(20);
      this->lastPrim->slots[index].flag1[0] = static_cast<char>(rand() % 3 + 3);
      this->lastPrim->slots[index].height[1] = 3.0f;
    } else {
      this->lastPrim->slots[index].process = -70 - ClampedRandom(30);
      this->lastPrim->slots[index].flag1[0] = 0;
      this->lastPrim->slots[index].height[1] = 3.5f;
    }

    this->lastPrim->slots[index].distance = 12.0f;
    this->lastPrim->slots[index].height[0] = 1.5f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[index].alphaB = 0;
  }
}

// OFFSET: 0x00C5D810
// FUNCTION: fn_20235
void CRagEffect::TexturedComet(const char* name, char kind) {
  if (static_cast<std::uint32_t>(this->stateCnt) > 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  if (kind == 1) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_ball_0002.bmp", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\thunder_ball_0003.bmp", 0, false, true, false);
  } else if (kind == 2) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\meteo_comet_b.bmp", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\meteo_comet_c.bmp", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);
  }

  this->lastPrim->size = 0.0f;
  CRenderObject& primRender = *this->lastPrim;
  primRender.placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(10)) * 0.08f + 1.2f;
    this->lastPrim->slots[index].height[8] = 0.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].vecBNow.x = (static_cast<float>(ClampedRandom(9)) + this->deltaPos.x) - 4.0f;
    this->lastPrim->slots[index].vecBNow.z = (static_cast<float>(ClampedRandom(9)) + this->deltaPos.z) - 4.0f;
    this->lastPrim->slots[index].vecBNow.y = this->deltaPos.y - 6.0f;
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].height[1] = 0.0f;
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(20)) * 0.01f + 0.1f;
    this->lastPrim->slots[index].fullDisplayAngle = 0;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = 1;

    if (kind == 0) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_MINT;
    } else if (kind == 1) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_BLUE;
    } else if (kind == 2) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_REVERSED_WHITE;
    }

    this->lastPrim->slots[index].height[7] = 0.0f;
  }
}

// OFFSET: 0x00C5EC40
// FUNCTION: fn_20240
void CRagEffect::PokBurst() {
  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  this->placement.position = player->placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_POKJUK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 3;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);
  this->lastPrim->textures[2] = g_texMgr.Load("effect\\pok2.tga", 0, false, true, false);
  this->placement.position.x -= 15.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = -300 - ClampedRandom(50);
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].vecBNow = this->placement.position;
    this->lastPrim->slots[index].vecTPre = this->placement.position;
    this->lastPrim->slots[index].vecTNow = this->placement.position;
    this->lastPrim->slots[index].vecBPre = this->placement.position;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].maxHeight = 2.0f;
    this->lastPrim->slots[index].flag1[0] = static_cast<char>(ClampedRandom(5));
    this->lastPrim->slots[index].flag1[1] = 0;
    this->lastPrim->slots[index].flag1[3] = 0;
    this->lastPrim->slots[index].flag1[2] = static_cast<char>(ClampedRandom(4) * 20);
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(100)) * 0.004f + 0.4f;
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
  }
}

// OFFSET: 0x00C5DB70
// FUNCTION: fn_20236
void CRagEffect::TexturedTumble(const char* name, char) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt != 30) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DAURA_3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;

  for (int slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].maxHeight = 1.0f;
    this->lastPrim->slots[slot].distance = static_cast<float>(ClampedRandom(6)) * 0.1f + 2.5f;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].vecBPre.x = 0.0f;
    this->lastPrim->slots[slot].vecBPre.y = 0.0f;
    this->lastPrim->slots[slot].vecBPre.z = 0.0f;
    this->lastPrim->slots[slot].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot].height[2] = static_cast<float>(ClampedRandom(180));
    this->lastPrim->slots[slot].height[12] = 230.0f;
    this->lastPrim->slots[slot].vecBNow.x = 0.0f;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    this->lastPrim->slots[slot].vecBNow.z = 0.0f;
    this->lastPrim->slots[slot].height[4] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot].height[6] = static_cast<float>(ClampedRandom(180));
    this->lastPrim->slots[slot].height[13] = 230.0f;
    this->lastPrim->slots[slot].vecTPre.x = 0.0f;
    this->lastPrim->slots[slot].vecTPre.y = 0.0f;
    this->lastPrim->slots[slot].vecTPre.z = 0.0f;
    this->lastPrim->slots[slot].height[8] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot].height[10] = static_cast<float>(ClampedRandom(180));
    this->lastPrim->slots[slot].height[14] = 230.0f;
    this->lastPrim->slots[slot].height[15] = static_cast<float>(ClampedRandom(3) + 1);
  }
}

// OFFSET: 0x00C6EE30
// FUNCTION: fn_20306
void CRagEffect::LineStreakTextured(std::int16_t kind, const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  const int mode = kind % 10;

  for (int index = 0; index < 4; ++index) {
    int slot = index;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].distance = 100.0f;

    if (mode == 0) {
      this->lastPrim->slots[slot].height[0] = -15.0f - static_cast<float>(ClampedRandomAtZero(11));
    } else if (mode == 1) {
      this->lastPrim->slots[slot].height[0] = static_cast<float>(ClampedRandomAtZero(11)) + 15.0f;
    }

    this->lastPrim->slots[slot].height[1] = static_cast<float>(ClampedRandomAtZero(200));
    this->lastPrim->slots[slot].maxHeight = static_cast<float>(ClampedRandomAtZero(6)) * 0.1f + 0.5f;
    this->lastPrim->slots[slot].height[2] = static_cast<float>(ClampedRandomAtZero(31)) + 40.0f;
    this->lastPrim->slots[slot].flag1[0] = static_cast<char>(ClampedRandomAtZero(3) + 10);
    this->lastPrim->slots[slot].height[3] = static_cast<float>(ClampedRandomAtZero(11)) * 0.1f + 1.0f;

    if (kind / 10 == 2) {
      this->lastPrim->slots[slot].flag1[0] = static_cast<char>(ClampedRandomAtZero(3) + 33);
    } else if (kind / 10 == 3) {
      this->lastPrim->slots[slot].flag1[0] = static_cast<char>(ClampedRandomAtZero(3) + 36);
    }

    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[slot].riseAngle
    );
    this->lastPrim->slots[slot].alphaB = 0;
  }
}

// OFFSET: 0x00C6FC10
// FUNCTION: fn_20310
void CRagEffect::ThunderFreeze(int) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt != 0) {
    return;
  }

  int total = static_cast<int>(this->deltaPos.x);

  if (total > 5) {
    total = 5;
  } else if (total <= 0) {
    return;
  }

  const vector3d offset = {0.0f, 0.0f, 0.0f};

  for (int bolt = 0; bolt < total; ++bolt) {
    this->lastPrim = this->LaunchEffectPrim(PP_DRIFTING_SPARKS, vector3d{offset.x, offset.y, offset.z});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[1] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[3] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[4] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[5] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[6] = static_cast<float>(bolt * 360) / this->deltaPos.x;
    this->lastPrim->slots[0].height[7] = -15.0f;
    this->lastPrim->slots[0].distance = 1.0f;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].flag1[0] = 1;
    this->lastPrim->slots[0].height[8] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].alphaB = 0;
    this->lastPrim->totalTexture = 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_center.bmp", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\freeze_a.bmp", 0, false, true, false);

    for (int slot = 0; slot < 4; ++slot) {
      this->lastPrim->slots[slot].process = -20 * slot;
      this->lastPrim->slots[slot].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[slot].maxHeight = 3.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[slot].riseAngle = 200;
    }
  }
}

// OFFSET: 0x00C4A220
// FUNCTION: fn_20168
void CRagEffect::WeddingBurst(const char* name, char silent) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  if (silent == 0) {
    PlayEffectWaveAt<52>(*this, "effect\\wedding.wav", 0.0f);
  }

  this->lastPrim = this->LaunchEffectPrim(PP_COLORPAPER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = static_cast<float>(ClampedRandom(31)) * 0.01f + 0.3f;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 45);
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandom(101) - 50);
    this->lastPrim->slots[index].vecBNow.y = static_cast<float>(-110 - ClampedRandom(50));
    this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandom(101) - 50);
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(26)) * 0.01f + 0.25f;
    this->lastPrim->slots[index].fullDisplayAngle = 0;
  }
}

// OFFSET: 0x00C5C6B0
// FUNCTION: fn_20228
void CRagEffect::TexturedOrbitDust(const char* name, char rise, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_MAPPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  const float lift = static_cast<float>(rise * 2);

  for (int ec = 0; ec < 4; ++ec) {
    this->lastPrim->slots[ec].life = 1;
    this->lastPrim->slots[ec].maxHeight = 0.15f;
    this->lastPrim->slots[ec].distance = 1.0f;
    this->lastPrim->slots[ec].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].height[1] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].height[3] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].vecBPre.x = 0.0f;
    this->lastPrim->slots[ec].vecBPre.y = -lift;
    this->lastPrim->slots[ec].vecBPre.z = 0.0f;
    this->lastPrim->slots[ec].height[4] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].vecBNow.x = 0.0f;
    this->lastPrim->slots[ec].vecBNow.y = -lift;
    this->lastPrim->slots[ec].vecBNow.z = 0.0f;
    this->lastPrim->slots[ec].height[5] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].vecTPre.x = 0.0f;
    this->lastPrim->slots[ec].vecTPre.y = -lift;
    this->lastPrim->slots[ec].vecTPre.z = 0.0f;
    this->lastPrim->slots[ec].height[6] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].vecTNow.x = 0.0f;
    this->lastPrim->slots[ec].vecTNow.y = -lift;
    this->lastPrim->slots[ec].vecTNow.z = 0.0f;
    this->lastPrim->slots[ec].height[7] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[ec].flag1[0] = 1;
    if (kind == 2) {
    this->lastPrim->slots[ec].flag1[1] = 2;
    } else {
    this->lastPrim->slots[ec].flag1[1] = 0;
    }
  }
}


// OFFSET: 0x00C74DF0
// FUNCTION: fn_20336
void CRagEffect::TexturedScatterSphere(const char* name, char flag, int) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SPIRAL_COLLAPSE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].height[4] = 0.0f;
    this->lastPrim->slots[index].process = -rand() % 101;
    this->lastPrim->slots[index].distance = 4.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].height[0] = -5.0f;
    this->lastPrim->slots[index].height[1] = 0.5f;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = 0;
    this->lastPrim->slots[index].flag1[2] = flag;
    const float radius = g_cosTable[this->lastPrim->slots[index].riseAngle] * 70.0f;
    const float z = g_sinTable[this->lastPrim->slots[index].riseAngle] * 70.0f;
    const float x = radius * g_cosTable[this->lastPrim->slots[index].rotStart];
    const float y = radius * g_sinTable[this->lastPrim->slots[index].rotStart] + this->lastPrim->slots[index].height[0];
    vector3d& position = this->lastPrim->slots[index].vecBNow;
    position.y = y;
    position.x = x;
    position.z = z;
  }
}


// OFFSET: 0x00C75AC0
// FUNCTION: fn_20339
void CRagEffect::TexturedFloatingDust(const char* name, int) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt >= 1000 || this->stateCnt % 10 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ORBIT_FADE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].maxHeight = static_cast<float>(ClampedRandom(51)) * 0.01f + 2.5f;
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(31)) * 0.1f + 7.0f;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(rand() % 360);
    this->lastPrim->slots[index].height[0] = static_cast<float>(rand() % 33);
    this->lastPrim->slots[index].vecBNow.y = static_cast<float>(rand() % 21 - 80);
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].flag1[0] = static_cast<char>(rand() % 3);
  }
}

// OFFSET: 0x00C77D00
// FUNCTION: fn_20348
void CRagEffect::Mavka(char flag) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt >= 10) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_WANDERING_SLOTS, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->size = 0.3f;
    this->lastPrim->slots[index].vecBPre.x = 0.0f;
    this->lastPrim->slots[index].vecBPre.y = 0.0f;
    this->lastPrim->slots[index].vecBNow.x = 0.0f;
    this->lastPrim->slots[index].vecBNow.y = 0.0f;
    this->lastPrim->slots[index].vecTPre.x = 0.0f;
    this->lastPrim->slots[index].vecTPre.y = 0.0f;
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].riseAngle = 0;
    this->lastPrim->slots[index].distance = 2.0f;

    for (int height = 0; height < 6; ++height) {
      this->lastPrim->slots[index].height[height] = static_cast<float>(rand() % 360);
    }

    for (int height = 6; height < 12; ++height) {
      this->lastPrim->slots[index].height[height] = static_cast<float>(rand() % 360);
    }

    this->lastPrim->slots[index].flag1[0] = flag;
  }

  this->lastPrim->alpha = 0.0f;
  this->lastPrim->SetSpriteName("몬스터\\mavka.spr");
  this->lastPrim->SetActionName("몬스터\\mavka.act");
  this->lastPrim->animSpeed = 8;
  this->lastPrim->renderFlag |= RSF_NO_DEPTH;
  this->lastPrim->SetAction(0, 16, 1);
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C77600
// FUNCTION: fn_20345
void CRagEffect::TexturedFanSweep(const char* name, char wide) {
  if (this->stateCnt != 0 && this->stateCnt != 20 && this->stateCnt != 40) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_DRIFTING_RINGS, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = index * -8;
    if (!wide) {
      this->lastPrim->slots[index].maxHeight = 30.0f;
    } else {
      this->lastPrim->slots[index].maxHeight = 20.0f;
    }
    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[index].rotStart
    );
    this->lastPrim->slots[index].fullDisplayAngle = 315;
    this->lastPrim->slots[index].rotStart += 195;

    if (this->lastPrim->slots[index].rotStart >= 360) {
      this->lastPrim->slots[index].rotStart -= 360;
    }

    this->lastPrim->slots[index].alphaB = 0;
    if (!wide) {
      this->lastPrim->slots[index].distance = 6.0f - static_cast<float>(index) * 0.1f;
    } else {
      this->lastPrim->slots[index].distance = 9.0f - static_cast<float>(index) * 0.1f;
    }
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>((14 - index) * 5);
    this->lastPrim->slots[index].vecBNow.y = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = 0.0f;
    this->lastPrim->slots[index].vecTNow.z = 0.0f;
    this->lastPrim->slots[index].vecTPre.x = 0.0f;
  }
}

// OFFSET: 0x00C740E0
// FUNCTION: fn_20331
void CRagEffect::BubbleFanSweep(const char*, char rising) {
  char name[64];

  if (this->stateCnt != 0) {
    return;
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_DRIFTING_RINGS, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 13;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  for (int index = 0; index < 13; ++index) {
    std::sprintf(name, "effect\\W_bubble%02d.tga", index * 2 + 2);
    this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = index * -8;
    this->lastPrim->slots[index].maxHeight = 30.0f;
    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[index].rotStart
    );
    this->lastPrim->slots[index].fullDisplayAngle = 315;
    this->lastPrim->slots[index].rotStart += 195;

    if (this->lastPrim->slots[index].rotStart >= 360) {
      this->lastPrim->slots[index].rotStart -= 360;
    }

    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].distance = 3.0f - static_cast<float>(index) * 0.1f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>((14 - index) * 5);
    this->lastPrim->slots[index].vecBNow.y = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = 0.0f;
    this->lastPrim->slots[index].vecTNow.z = 0.0f;
    if (rising == 1) {
      this->lastPrim->slots[index].vecTPre.x = 7.0f;
    } else {
      this->lastPrim->slots[index].vecTPre.x = 0.0f;
    }
  }
}

// OFFSET: 0x00C76820
// FUNCTION: fn_20342
void CRagEffect::TexturedDoubleSpiral(const char* name, int, int) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt > 1) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FOLDING_RIBBON, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = 6.0f;
    this->lastPrim->slots[index].alphaB = 205;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>((this->stateCnt * 4 + index) * 45);
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].height[0] = -5.0f;
    this->lastPrim->slots[index].height[1] = 0.0f;
    this->lastPrim->slots[index].height[9] = 0.0f;
    this->lastPrim->slots[index].height[2] = 0.01f;
    this->lastPrim->slots[index].height[3] = 0.0f;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FOLDING_RIBBON, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int slot;
  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 0;
  }

  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].distance = 10.5f;
    this->lastPrim->slots[slot].alphaB = 255;
    this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>((this->stateCnt * 4 + slot) * 45);
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].height[0] = -5.0f;
    this->lastPrim->slots[slot].height[1] = 0.0f;
    this->lastPrim->slots[slot].height[9] = 0.0f;
    this->lastPrim->slots[slot].height[2] = 0.015f;
    this->lastPrim->slots[slot].height[3] = 1.0f;
  }
}

// OFFSET: 0x00C77260
// FUNCTION: fn_20344
void CRagEffect::SnowFall(const char*, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (static_cast<std::uint32_t>(this->stateCnt) > 100 || this->stateCnt % 8 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\E9_snow03.tga", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\E9_snow02.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(6)) * 0.1f + 1.5f;
    this->lastPrim->slots[index].height[8] = 0.0f;
    this->lastPrim->slots[index].alphaB = 0;
    const float radius = static_cast<float>(ClampedRandom(41));
    const std::int16_t angle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[index].vecBNow.x += radius * g_cosTable[angle];
    this->lastPrim->slots[index].vecBNow.z += radius * g_sinTable[angle];
    this->lastPrim->slots[index].vecBNow.y = this->placement.position.y - 6.0f - static_cast<float>(ClampedRandom(31));
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].height[1] = 0.0f;
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(20)) * 0.01f + 0.1f;
    this->lastPrim->slots[index].fullDisplayAngle = 0;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = 1;

    if (kind == 0) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_MINT;
    } else if (kind == 1) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_BLUE;
    } else if (kind == 2) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_BLUE;
    } else if (kind == 3) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_SOFT_RED;
    }

    this->lastPrim->slots[index].height[7] = 0.0f;
  }
}

// OFFSET: 0x00C74750
// FUNCTION: fn_20333
void CRagEffect::ElectricFan(const char*, std::int16_t fade) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TRAIL_SHIFT, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\elec1.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = 0.1f;

    if (index == 0) {
      this->lastPrim->slots[index].alphaB = 250;
    } else {
      this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(140 - index * 30);
    }

    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(this->parent->render.angle - 90.0f);

    if (this->lastPrim->slots[index].riseAngle < 0) {
      this->lastPrim->slots[index].riseAngle += 360;
    }

    this->lastPrim->slots[index].distance = 20.0f;
    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandomAtZero(11)) * 0.01f + 0.0f;
    CopyVector(this->lastPrim->slots[index].vecBNow, this->placement.position);
    this->lastPrim->slots[index].vecBNow.y -= 10.0f;
    this->lastPrim->slots[index].vecTNow.y = 20.0f;

    for (int step = 20; step >= 1; --step) {
      this->lastPrim->slots[index].height[step] = 0.0f;
      this->lastPrim->slots[index].flag1[step] = 0;
    }

    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].alphaT = fade;
    this->lastPrim->slots[index].fullDisplayAngle = 0;
  }
}

// OFFSET: 0x00C778B0
// FUNCTION: fn_20346
void CRagEffect::TexturedTumbleOrb(const char* name, char flag) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SPIRAL_FADE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 2.5f;
  this->lastPrim->slots[0].height[10] = this->deltaPos.y;
  this->lastPrim->slots[0].height[13] = 0.0f;
  this->lastPrim->slots[0].height[14] = 0.0f;
  this->lastPrim->slots[0].height[15] = 0.0f;
  this->lastPrim->slots[0].height[0] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[1] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[3] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].vecTNow.x = 5.0f;
  this->lastPrim->slots[0].vecBPre.x = -g_sinTable[90] * 30.0f;
  this->lastPrim->slots[0].vecBPre.y = -(g_sinTable[0] * 20.0f) - 40.0f;
  this->lastPrim->slots[0].vecBPre.z = 0.0f;
  this->lastPrim->slots[0].flag1[0] = flag;
}

// OFFSET: 0x00C755E0
// FUNCTION: fn_20338
void CRagEffect::TexturedSpread(const char* name, char kind) {
  if (this->stateCnt != 0) {
    return;
  }

  this->placement.position = this->parent->placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_HEIGHT_RAMP, vector3d());
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (kind <= 1) {
    this->lastPrim->size = 4.0f;
  } else if (kind == 2) {
    this->lastPrim->size = 7.0f;
  } else if (kind == 3) {
    this->lastPrim->size = 6.0f;
  } else if (kind == 10) {
    this->lastPrim->size = static_cast<float>(rand() % 5 + 4);
  } else if (kind == 11) {
    this->lastPrim->size = 5.0f;
  }

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].fullDisplayAngle = 360;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 90);
    float radius;

    if (kind == 11) {
      this->lastPrim->slots[index].alphaB = 50;
      this->lastPrim->slots[index].maxHeight = static_cast<float>(index * 20) + 60.0f;
    } else {
      this->lastPrim->slots[index].alphaB = 150;
      this->lastPrim->slots[index].maxHeight = 120.0f;
    }

    this->lastPrim->slots[index].vecBNow.y = 0.0f;

    if (kind == 10) {
      this->lastPrim->slots[index].process = rand() % 100;
      radius = static_cast<float>(rand() % 41);
    } else if (kind == 11) {
      this->lastPrim->slots[index].process = rand() % 40 + 60;
      radius = static_cast<float>(rand() % 31) * 0.1f + 6.0f;
    } else {
      this->lastPrim->slots[index].process = rand() % 40 + 60;
      radius = 5.0f;
    }

    const std::int16_t angle = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].vecBNow.x = radius * g_cosTable[angle];
    this->lastPrim->slots[index].vecBNow.z = radius * g_sinTable[angle];
    this->lastPrim->slots[index].distance = static_cast<float>(rand() % 11) * 0.015f + 0.15f;
    this->lastPrim->slots[index].alphaT = 0;
    this->lastPrim->slots[index].riseAngle = 90;

    for (int step = 0; step < 21; ++step) {
      this->lastPrim->slots[index].height[step] = 0.0f;
      this->lastPrim->slots[index].flag1[step] = 0;
    }

    this->lastPrim->slots[index].vecTPre = this->deltaPos - this->placement.position;
  }
}

// OFFSET: 0x00C75D20
// FUNCTION: fn_20340
void CRagEffect::WhiteRingRipple(char size) {
  if (this->stateCnt % 100 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PORTAL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_white.tga", 0, false, true, false);

  if (size == 1) {
    this->lastPrim->size = TEI_RECT_PALE_YELLOW;
  } else if (size == 2) {
    this->lastPrim->size = TEI_RECT_SOFT_RED;
  } else {
    this->lastPrim->size = TEI_RECT_SOFT_BLUE;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 6.001f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 0.0f;
  this->lastPrim->slots[0].riseAngle = 2;
  this->lastPrim->slots[0].alphaT = 100;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  int slot0 = 0;
  for (int step = 0; step < 21; ++step) {
    this->lastPrim->slots[slot0].height[step] = 0.0f;
    this->lastPrim->slots[slot0].flag1[step] = 1;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = -10;
  this->lastPrim->slots[1].fullDisplayAngle = 360;
  this->lastPrim->slots[1].maxHeight = 6.001f;
  this->lastPrim->slots[1].rotStart = 25;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[1].distance = 0.0f;
  this->lastPrim->slots[1].riseAngle = 3;
  this->lastPrim->slots[1].alphaT = 100;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  int slot1 = 1;
  for (int step = 0; step < 21; ++step) {
    this->lastPrim->slots[slot1].height[step] = 0.0f;
    this->lastPrim->slots[slot1].flag1[step] = 1;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = -20;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 6.001f;
  this->lastPrim->slots[2].rotStart = 50;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].distance = 0.0f;
  this->lastPrim->slots[2].riseAngle = 4;
  this->lastPrim->slots[2].alphaT = 100;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  for (int step = 0; step < 21; ++step) {
    this->lastPrim->slots[2].height[step] = 0.0f;
    this->lastPrim->slots[2].flag1[step] = 1;
  }

  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].alphaT = 4;
}

// OFFSET: 0x00C762A0
// FUNCTION: fn_20341
void CRagEffect::WhiteRingRippleSized(char size) {
  if (this->stateCnt % 100 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PORTAL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_white.tga", 0, false, true, false);

  this->lastPrim->size = static_cast<float>(size);
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 6.001f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 0.0f;
  this->lastPrim->slots[0].riseAngle = 2;
  this->lastPrim->slots[0].alphaT = 100;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  for (int step = 0; step < 21; ++step) {
    this->lastPrim->slots[0].height[step] = 0.0f;
    this->lastPrim->slots[0].flag1[step] = 1;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = -10;
  this->lastPrim->slots[1].fullDisplayAngle = 360;
  this->lastPrim->slots[1].maxHeight = 6.001f;
  this->lastPrim->slots[1].rotStart = 25;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[1].distance = 0.0f;
  this->lastPrim->slots[1].riseAngle = 3;
  this->lastPrim->slots[1].alphaT = 100;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  int slot1 = 1;
  for (int step = 0; step < 21; ++step) {
    this->lastPrim->slots[slot1].height[step] = 0.0f;
    this->lastPrim->slots[slot1].flag1[step] = 1;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = -20;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 6.001f;
  this->lastPrim->slots[2].rotStart = 50;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].distance = 0.0f;
  this->lastPrim->slots[2].riseAngle = 4;
  this->lastPrim->slots[2].alphaT = 100;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  for (int step = 0; step < 21; ++step) {
    this->lastPrim->slots[2].height[step] = 0.0f;
    this->lastPrim->slots[2].flag1[step] = 1;
  }

  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[3].process = 0;
  if (size != 29) {
    this->lastPrim->slots[3].alphaT = 1;
  } else {
    this->lastPrim->slots[3].alphaT = 5;
  }
}

// OFFSET: 0x00C75050
// FUNCTION: fn_20337
void CRagEffect::TexturedSpreadFlat(const char* name, char kind) {
  if (this->stateCnt != 0) {
    return;
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_HEIGHT_RAMP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (kind <= 1) {
    this->lastPrim->size = 4.0f;
  } else if (kind == 2) {
    this->lastPrim->size = 7.0f;
  } else if (kind == 3) {
    this->lastPrim->size = 6.0f;
  } else if (kind == 10) {
    this->lastPrim->size = static_cast<float>(rand() % 5 + 4);
  } else if (kind == 11) {
    this->lastPrim->size = 5.0f;
  } else if (kind == 12) {
    const std::int16_t pick = static_cast<std::int16_t>(rand() % 3);

    if (pick == 0) {
      this->lastPrim->size = 4.0f;
    } else if (pick == 1) {
      this->lastPrim->size = 40.0f;
    } else {
      this->lastPrim->size = 41.0f;
    }
  }

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].fullDisplayAngle = 360;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 90);
    float radius;

    if (kind == 11) {
      this->lastPrim->slots[index].alphaB = 50;
      this->lastPrim->slots[index].maxHeight = static_cast<float>(index * 20) + 60.0f;
      this->lastPrim->slots[index].vecBNow.y = 0.0f;
      this->lastPrim->slots[index].process = rand() % 40 + 60;
      radius = static_cast<float>(rand() % 31) * 0.1f + 6.0f;
    } else if (kind == 12) {
      this->lastPrim->slots[index].alphaB = 130;
      this->lastPrim->slots[index].maxHeight = static_cast<float>(index * 30) + 30.0f;
      this->lastPrim->slots[index].vecBNow.y = 0.0f;
      this->lastPrim->slots[index].process = rand() % 50 + 50;
      radius = static_cast<float>(rand() % 17);
    } else {
      this->lastPrim->slots[index].alphaB = 150;
      this->lastPrim->slots[index].maxHeight = 120.0f;
      this->lastPrim->slots[index].vecBNow.y = 0.0f;

      if (kind == 10) {
        this->lastPrim->slots[index].process = rand() % 100;
        radius = static_cast<float>(rand() % 41);
      } else {
        this->lastPrim->slots[index].process = rand() % 40 + 60;
        radius = 5.0f;
      }
    }

    const std::int16_t angle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].vecBNow.x = radius * g_cosTable[angle];
    this->lastPrim->slots[index].vecBNow.z = radius * g_sinTable[angle];
    this->lastPrim->slots[index].distance = static_cast<float>(rand() % 11) * 0.015f + 0.15f;
    this->lastPrim->slots[index].alphaT = 0;
    this->lastPrim->slots[index].riseAngle = 90;

    int heightSlot = index;
    int flagSlot = index;
    for (int step = 0; step < 21; ++step) {
      this->lastPrim->slots[heightSlot].height[step] = 0.0f;
      this->lastPrim->slots[flagSlot].flag1[step] = 0;
    }

    this->lastPrim->slots[index].vecTPre.x = 0.0f;
    this->lastPrim->slots[index].vecTPre.y = 0.0f;
    this->lastPrim->slots[index].vecTPre.z = 0.0f;
  }
}

// OFFSET: 0x00C74390
// FUNCTION: fn_20332
__declspec(safebuffers) void CRagEffect::RisingSparkles(char colorMode) {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if ((this->stateCnt & 1) != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 50;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& launched = *this->lastPrim;
  MatrixMult(launched.deltaPos2, {0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 3)}, launched.transform.values);
  this->lastPrim->deltaPos2.y -= 5.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(-90));
  this->lastPrim->accel = -0.015f;
  this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
  this->lastPrim->heightSize = 0.18f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 200.0f;

  if (colorMode == 2) {
    this->lastPrim->red = rand() % 256;
    this->lastPrim->green = this->lastPrim->red;
    this->lastPrim->blue = 255;
  } else {
    this->lastPrim->red = 255;
    this->lastPrim->green = rand() % 256;
    this->lastPrim->blue = this->lastPrim->green;
  }

  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
}

// OFFSET: 0x00C735B0
// FUNCTION: fn_20328
void CRagEffect::TexturedTripleOrbit(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_LIME_GREEN;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 74.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 1.3f;
  this->lastPrim->slots[0].riseAngle = 90;
  this->lastPrim->slots[0].alphaT = 3080;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;
  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[0].height[i] = 0.0f;
    this->lastPrim->slots[0].flag1[i] = 0;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 360;
  this->lastPrim->slots[1].maxHeight = 77.0f;
  this->lastPrim->slots[1].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[1].distance = 1.0f;
  this->lastPrim->slots[1].riseAngle = 90;
  this->lastPrim->slots[1].alphaT = 3080;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;
  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[1].height[i] = 0.0f;
    this->lastPrim->slots[1].flag1[i] = 0;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 80.0f;
  this->lastPrim->slots[2].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].distance = 0.7f;
  this->lastPrim->slots[2].riseAngle = 90;
  this->lastPrim->slots[2].alphaT = 3080;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;
  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[2].height[i] = 0.0f;
    this->lastPrim->slots[2].flag1[i] = 0;
  }

  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C73BF0
// FUNCTION: fn_20330
void CRagEffect::TexturedRisingOrbs(const char* name, char kind) {
  CRenderObject& render = *this;
  CopyVector(render.placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
    if (kind == 0) {
      g_soundMgr->PlayWave(
        "_heal_effect.wav", render.placement.position.x - player->placement.position.x, -40.0f, render.placement.position.z - player->placement.position.z, 250,
        40, 1.0f, 0
      );
    } else if (kind == 1) {
      g_soundMgr->PlayWave(
        "effect\\흡기.wav", render.placement.position.x - player->placement.position.x, -80.0f, render.placement.position.z - player->placement.position.z, 250,
        40, 1.0f, 0
      );
    }
  }

  if (this->stateCnt > 20 || this->stateCnt % 4 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (kind == 2) {
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load(name, 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);
  }

  this->lastPrim->size = 0.0f;
  CopyVector(this->lastPrim->placement.position, render.placement.position);

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    if (kind == 2) {
      if (i >= 2) {
        this->lastPrim->slots[i].life = 0;
      } else {
        this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(11)) * 0.1f + 2.0f;
      }

      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(19)) + render.placement.position.x - 9.0f;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(19)) + render.placement.position.z - 9.0f;
    } else {
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(10)) * 0.1f + 1.5f;
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(7)) + render.placement.position.x - 3.0f;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(7)) + render.placement.position.z - 3.0f;
    }

    this->lastPrim->slots[i].height[8] = 0.0f;
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].vecBNow.y = render.placement.position.y - 6.0f;
    this->lastPrim->slots[i].rotStart = 0;
    this->lastPrim->slots[i].height[1] = 0.0f;
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(20)) * 0.01f + 0.2f;
    this->lastPrim->slots[i].fullDisplayAngle = 0;
    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].flag1[1] = 1;
    if (kind == 0 || kind == 2) {
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_MINT;
    } else {
      if (kind == 3) {
        this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_HALF_ALPHA_WHITE;
      } else {
        this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_BLUE;
      }
    }

    this->lastPrim->slots[i].height[7] = 0.0f;
  }
}

// OFFSET: 0x00C76BE0
// FUNCTION: fn_20343
void CRagEffect::TexturedForkBolt(const char* name, char flag) {
  this->placement.position = this->parent->placement.position;

  if (this->stateCnt >= 30 || this->stateCnt % 10 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_WANDERING_FLAMES, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  const float x = this->placement.position.x;
  const float z = this->placement.position.z;
  const float y = this->placement.position.y - 5.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].maxHeight = static_cast<float>(ClampedRandom(21)) * 0.01f + 0.8f;
  this->lastPrim->slots[0].distance = static_cast<float>(ClampedRandom(21)) * 0.1f + 3.0f;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->Get_Angle(
    this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[0].riseAngle
  );
  this->lastPrim->slots[0].vecBPre = {x - this->placement.position.x, y - this->placement.position.y, z - this->placement.position.z};
  this->lastPrim->slots[0].height[0] = static_cast<float>(this->lastPrim->slots[0].riseAngle);
  this->lastPrim->slots[0].height[1] = static_cast<float>(this->lastPrim->slots[0].riseAngle - 45 + rand() % 91);
  this->lastPrim->slots[0].height[2] = static_cast<float>(this->lastPrim->slots[0].riseAngle - 45 + rand() % 91);
  this->lastPrim->slots[0].height[3] = 180.0f;
  this->lastPrim->slots[0].height[4] = 180.0f;
  this->lastPrim->slots[0].height[12] = 0.0f;
  this->lastPrim->slots[0].vecBNow = {x - this->placement.position.x, y - this->placement.position.y, z - this->placement.position.z};
  this->lastPrim->slots[0].height[5] = static_cast<float>(this->lastPrim->slots[0].riseAngle);
  this->lastPrim->slots[0].height[6] = static_cast<float>(this->lastPrim->slots[0].riseAngle - 45 + rand() % 91);
  this->lastPrim->slots[0].height[7] = static_cast<float>(this->lastPrim->slots[0].riseAngle - 45 + rand() % 91);
  this->lastPrim->slots[0].height[8] = 180.0f;
  this->lastPrim->slots[0].height[9] = 180.0f;
  for (int i = 0; i < 10; ++i) {
    if (this->lastPrim->slots[0].height[i] < 0.0f) {
      this->lastPrim->slots[0].height[i] += 360.0f;
    }

    if (this->lastPrim->slots[0].height[i] >= 360.0f) {
      this->lastPrim->slots[0].height[i] -= 360.0f;
    }
  }

  this->lastPrim->slots[0].height[13] = 0.0f;
  this->lastPrim->slots[0].flag1[0] = flag;
}

// OFFSET: 0x00C77F50
// FUNCTION: fn_20349
void CRagEffect::MonsterSpriteBurst(char kind) {
  auto stored = [&]() -> CEffectPrim* { return this->lastPrim; };
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  int limit;
  if (kind == 13 || kind == 14) {
    limit = 30;
  } else if (kind >= 9) {
    limit = 20;
  } else {
    limit = kind >= 2 ? 10 : 50;
  }

  if (this->stateCnt >= limit) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SEGMENT_SPRITE_GLOW, vector3d{0.0f, 0.0f, 0.0f});
  stored()->duration = this->duration - this->stateCnt;
  for (int i = 0; i < 4; ++i) {
    stored()->slots[i].life = 0;
  }

  stored()->slots[0].process = 0;
  stored()->slots[0].life = 1;

  std::int16_t angle;
  float radius;
  if (kind == 2) {
    stored()->size = 0.6f;
    angle = static_cast<std::int16_t>(this->stateCnt * 36);
    radius = 40.0f;
  } else if (kind == 13) {
    angle = static_cast<std::int16_t>(this->stateCnt * 12);
    const int ring = this->stateCnt % 3;
    if (ring == 0) {
      stored()->size = 0.9f;
      radius = 8.0f;
    } else if (ring == 1) {
      stored()->size = 1.0f;
      radius = 15.0f;
    } else {
      stored()->size = 1.1f;
      radius = 22.0f;
    }
  } else if (kind == 14) {
    angle = static_cast<std::int16_t>(this->stateCnt * 12);
    const int ring = this->stateCnt % 3;
    if (ring == 0) {
      stored()->size = 0.5f;
      radius = 8.0f;
    } else if (ring == 1) {
      stored()->size = 0.65f;
      radius = 14.0f;
    } else {
      stored()->size = 0.8f;
      radius = 20.0f;
    }
  } else if (kind == 15) {
    angle = static_cast<std::int16_t>(this->stateCnt * 18);
    if (this->stateCnt % 2 == 0) {
      radius = 4.0f;
      stored()->size = static_cast<float>(rand() % 11) * 0.05f + 1.5f;
    } else {
      radius = 10.0f;
      stored()->size = static_cast<float>(rand() % 11) * 0.05f + 2.0f;
    }
  } else if (kind == 9) {
    angle = static_cast<std::int16_t>(this->stateCnt * 18);
    if (this->stateCnt % 2 == 0) {
      stored()->size = 0.85f;
      radius = 12.0f;
    } else {
      stored()->size = 0.95f;
      radius = 24.0f;
    }
  } else if (kind >= 10) {
    angle = static_cast<std::int16_t>(this->stateCnt * 18);
    if (this->stateCnt % 2 == 0) {
      radius = 6.0f;
      stored()->size = static_cast<float>(rand() % 11) * 0.03f + 0.4f;
    } else {
      radius = 12.0f;
      stored()->size = static_cast<float>(rand() % 11) * 0.03f + 0.5f;
    }
  } else if (kind >= 3) {
    stored()->size = 1.0f;
    angle = static_cast<std::int16_t>(this->stateCnt * 36);
    radius = 40.0f;
  } else {
    stored()->size = 0.7f;
    angle = static_cast<std::int16_t>(rand() % 360);
    radius = static_cast<float>(rand() % 45 + 5);
  }

  stored()->placement.position = stored()->master->placement.position;
  stored()->placement.position.x = radius * g_sinTable[angle] + stored()->placement.position.x;
  stored()->placement.position.z = radius * g_cosTable[angle] + stored()->placement.position.z;
  CWorld* world = g_modeMgr.GetGameMode()->scene;
  this->lastPrim->placement.position.y =
    world->terrain->Height(this->lastPrim->placement.position.x, this->lastPrim->placement.position.z);

  if (kind == 5 || kind == 10) {
    stored()->slots[0].flag1[0] = 4;
  } else if (kind == 11) {
    stored()->slots[0].flag1[0] = 6;
  } else if (kind == 12 || kind == 14 || kind == 15) {
    stored()->slots[0].flag1[0] = 8;
  } else {
    stored()->slots[0].flag1[0] = kind;
  }

  if (kind == 15) {
    stored()->slots[0].flag1[2] = 1;
  } else {
    stored()->slots[0].flag1[2] = 0;
  }
  stored()->alpha = 0.0f;
  stored()->slots[1].flag1[1] = static_cast<char>(rand() % 3);

  if (kind == 2) {
    stored()->SetSpriteName("몬스터\\워그.spr");
    stored()->SetActionName("몬스터\\워그.act");
    stored()->animSpeed = rand() % 3 + 6;
    stored()->SetAction(rand() % 8, 16, 1);
  } else if (kind == 3) {
    stored()->SetSpriteName("몬스터\\violy.spr");
    stored()->SetActionName("몬스터\\violy.act");
    stored()->animSpeed = rand() % 3 + 6;
    stored()->SetAction(rand() % 8, 16, 1);
  } else if (kind == 4) {
    stored()->animSpeed = rand() % 3 + 6;
    const std::int16_t pose = static_cast<std::int16_t>(rand() % 3);
    stored()->SetSpriteName("몬스터\\succubus.spr");
    stored()->SetActionName("몬스터\\succubus.act");
    if (pose == 0) {
      this->lastPrim->SetAction(rand() % 8 + 56, 16, 1);
    } else if (pose == 1) {
      this->lastPrim->SetAction(rand() % 8 + 48, 16, 1);
    } else {
      this->lastPrim->SetAction(rand() % 8 + 40, 16, 1);
    }
  } else if (kind == 5) {
    stored()->SetSpriteName("몬스터\\mineral.spr");
    stored()->SetActionName("몬스터\\mineral.act");
    stored()->animSpeed = rand() % 3 + 6;
    stored()->SetAction(rand() % 8, 16, 1);
  } else if (kind == 6) {
    stored()->SetSpriteName("몬스터\\ktullanux.spr");
    stored()->SetActionName("몬스터\\ktullanux.act");
    stored()->animSpeed = rand() % 3 + 6;
    stored()->SetAction(rand() % 8, 16, 1);
  } else if (kind == 7) {
    stored()->SetSpriteName("몬스터\\garm.spr");
    stored()->SetActionName("몬스터\\garm.act");
    stored()->animSpeed = rand() % 3 + 6;
    stored()->SetAction(rand() % 8, 16, 1);
  } else if (kind == 8) {
    stored()->SetSpriteName("몬스터\\miyabi_ningyo.spr");
    stored()->SetActionName("몬스터\\miyabi_ningyo.act");
    stored()->animSpeed = rand() % 3 + 6;
    stored()->SetAction(rand() % 8 + 48, 16, 1);
  } else if (kind == 9) {
    stored()->SetSpriteName("몬스터\\garden_keeper.spr");
    stored()->SetActionName("몬스터\\garden_keeper.act");
    stored()->animSpeed = 4;
    stored()->SetAction(rand() % 8 + 16, 16, 1);
  } else if (kind == 13) {
    stored()->SetSpriteName("몬스터\\ginseng_bullet.spr");
    stored()->SetActionName("몬스터\\ginseng_bullet.act");
    stored()->animSpeed = 3;
    stored()->SetAction(rand() % 8, 16, 1);
  } else if (kind == 14) {
    stored()->SetSpriteName("몬스터\\nepenthes2_bullet.spr");
    stored()->SetActionName("몬스터\\nepenthes2_bullet.act");
    stored()->animSpeed = 4;
    stored()->SetAction(0, 16, 1);
  } else if (kind == 15) {
    stored()->SetSpriteName("몬스터\\imp.spr");
    stored()->SetActionName("몬스터\\imp.act");
    stored()->animSpeed = 4;
    stored()->SetAction(rand() % 8, 16, 1);
  } else if (kind >= 10) {
    stored()->SetSpriteName("몬스터\\ifrit.spr");
    stored()->SetActionName("몬스터\\ifrit.act");
    stored()->animSpeed = 4;
    stored()->SetAction(rand() % 8 + 32, 16, 1);
  } else {
    stored()->SetSpriteName("몬스터\\geographer.spr");
    stored()->SetActionName("몬스터\\geographer.act");
    stored()->animSpeed = 4;
    stored()->SetAction(0, 16, 1);
  }

  stored()->InitSegment();
}

// OFFSET: 0x00C78A40
// FUNCTION: fn_20350
__declspec(safebuffers) bool CRagEffect::AgilityChange(char increase, const std::string& textureName) {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 0) {
    CWorld* world = g_modeMgr.GetGameMode()->scene;
    const auto* player = static_cast<const CRenderObject*>(world->player);
    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(textureName.c_str(), 0, false, true, false);
    CTexture* texture = this->lastPrim->textures[0];
    if (texture == nullptr) {
      return false;
    }

    this->lastPrim->widthSize = static_cast<float>(texture->Width()) * 0.625f;
    this->lastPrim->heightSize = static_cast<float>(this->lastPrim->textures[0]->Height()) * 0.625f;
    this->lastPrim->duration = this->duration;
    this->lastPrim->slots[0].life = 99;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 200.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;

    if (increase == 1) {
      this->lastPrim->speed = 1.5f;
      CEffectPrim& rising = *this->lastPrim;
      rising.accel = -(rising.speed / rising.duration) * 1.2f;
      g_soundMgr->PlayWave(
        "effect\\EF_IncAgility.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z,
        250, 40, 1.0f, 0
      );
    } else {
      this->lastPrim->deltaPos2.y -= 80.0f;
      this->lastPrim->longitude = 180.0f;
      this->lastPrim->speed = 1.0f;
      CEffectPrim& falling = *this->lastPrim;
      falling.accel = -(falling.speed / falling.duration);
      g_soundMgr->PlayWave(
        "effect\\EF_DecAgility.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z,
        250, 40, 1.0f, 0
      );
    }

  }

  if ((this->stateCnt & 1) != 0) {
    return true;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
  if (this->lastPrim->textures[0] == nullptr) {
    return false;
  }

  this->lastPrim->duration = 50;
  this->lastPrim->slots[0].life = 99;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 200.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
  this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
  this->lastPrim->heightSize = 0.18f;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& moving = *this->lastPrim;
  const vector3d forward{0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 2)};
  MatrixMult(moving.deltaPos2, forward, moving.transform.values);

  if (increase == 1) {
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 20) / 100.0f;
    this->lastPrim->red = 0;
    this->lastPrim->green = 255;
    this->lastPrim->blue = 255;
    return true;
  }

  this->lastPrim->deltaPos2.y -= 20.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(-90));
  this->lastPrim->accel = 0.015f;
  this->lastPrim->red = 255;
  this->lastPrim->green = 0;
  this->lastPrim->blue = 0;
  return true;
}

// OFFSET: 0x00C79130
// FUNCTION: fn_20351
void CRagEffect::TexturedDescendingRings(const char* name, char flag) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_RISE_FOLLOW, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = i * -10;
    this->lastPrim->slots[i].distance = 20.0f;
    this->lastPrim->slots[i].flag1[2] = 2;
    float height = this->placement.position.y;
    EffectPrimitiveSlot* slots = this->lastPrim->slots;
    if (i == 0) {
      height -= 30.0f;
    } else if (i == 1) {
      height -= 20.0f;
    } else if (i == 2) {
      height -= 10.0f;
    } else {
      height -= 0.0f;
    }
    slots[i].vecBPre.y = height;

    this->lastPrim->slots[i].fullDisplayAngle = 215;
    this->lastPrim->slots[i].height[8] = 0.0f;
    this->lastPrim->slots[i].alphaB = 255;
    this->lastPrim->slots[i].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[i].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[i].rotStart = 0;
    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].flag1[4] = flag;
  }
}


// OFFSET: 0x00C79F10
// FUNCTION: fn_20355
void CRagEffect::TexturedRisingPillar(const char* name, char) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_RANDOM_SPIN, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  CopyVector(this->lastPrim->placement.position, this->placement.position);
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 1.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBNow.y = this->placement.position.y;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].height[1] = 0.0f;
  this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandom(20)) * 0.01f + 0.1f;
  this->lastPrim->slots[0].fullDisplayAngle = 45;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[1] = 1;
  this->lastPrim->slots[0].flag1[2] = 1;
  this->lastPrim->slots[0].height[7] = 0.0f;
}

// OFFSET: 0x00C793A0
// FUNCTION: fn_20352
void CRagEffect::CloudBurst() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt <= 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->deltaPos = this->deltaPos;

    const float dx = this->deltaPos.x - this->placement.position.x;
    const float dz = this->deltaPos.z - this->placement.position.z;
    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = -ClampedRandom(20);
      this->lastPrim->Get_Angle(dx, dz, &this->lastPrim->slots[i].rotStart);
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandom(100)) * 0.06f - 3.0f + this->placement.position.x;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandom(100)) * 0.06f - 3.0f + this->placement.position.z;
      this->lastPrim->slots[i].vecBNow.y = this->placement.position.y;
      this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandom(100)) * 0.15f;
      this->lastPrim->slots[i].vecBNow.x -=
        g_cosTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
      this->lastPrim->slots[i].vecBNow.z -=
        g_sinTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
      this->lastPrim->slots[i].vecTNow.x = this->lastPrim->slots[i].vecBNow.x;
      this->lastPrim->slots[i].vecTNow.z = this->lastPrim->slots[i].vecBNow.z;
      this->lastPrim->slots[i].vecTNow.y = this->placement.position.y;
      this->lastPrim->slots[i].maxHeight = 0.25f;
      this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandom(100)) * 0.04f + 8.0f;
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandom(100)) * 0.2f + 20.0f;
      this->lastPrim->slots[i].height[4] = 4.0f;
    }
  }

  if (this->stateCnt == 10) {
    PlayEffectWaveAt<53>(*this, "effect\\EF_hit2.wav", 0.0f);
  }

  if (this->stateCnt == 20) {
    PlayEffectWaveAt<54>(*this, "effect\\EF_hit4.wav", 0.0f);
  }
}

// OFFSET: 0x00C79820
// FUNCTION: fn_20353
void CRagEffect::CloudSpread() {
  this->placement.position.x = this->parent->placement.position.x;
  this->placement.position.y = this->parent->placement.position.y;
  this->placement.position.z = this->parent->placement.position.z;

  if (this->stateCnt <= 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->deltaPos = this->deltaPos;

    const float dx = this->deltaPos.x - this->placement.position.x;
    const float dz = this->deltaPos.z - this->placement.position.z;
    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = -ClampedRandom(20);
      this->lastPrim->Get_Angle(dx, dz, &this->lastPrim->slots[i].rotStart);
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandom(100)) * 0.3f - 15.0f + this->placement.position.x;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandom(100)) * 0.3f - 15.0f + this->placement.position.z;
      this->lastPrim->slots[i].vecBNow.y = this->placement.position.y;
      this->lastPrim->slots[i].height[1] = 100.0f;
      this->lastPrim->slots[i].vecBNow.x -=
        g_cosTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
      this->lastPrim->slots[i].vecBNow.z -=
        g_sinTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
      this->lastPrim->slots[i].vecTNow.x = this->lastPrim->slots[i].vecBNow.x;
      this->lastPrim->slots[i].vecTNow.z = this->lastPrim->slots[i].vecBNow.z;
      this->lastPrim->slots[i].vecTNow.y = this->placement.position.y;
      this->lastPrim->slots[i].maxHeight = 0.25f;
      this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandom(100)) * 0.04f + 8.0f;
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandom(100)) * 0.5f + 100.0f;
      this->lastPrim->slots[i].height[4] = 5.0f;
    }
  }

  if (this->stateCnt == 10) {
    PlayEffectWaveAt<55>(*this, "effect\\EF_hit2.wav", 0.0f);
  }

  if (this->stateCnt == 20) {
    PlayEffectWaveAt<56>(*this, "effect\\EF_hit4.wav", 0.0f);
  }
}

// OFFSET: 0x00C79C90
// FUNCTION: fn_51808
void CAbleToMakeEffect::LaunchGreenCasting() {
  this->LaunchEffect(EF_GREENCASTING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
}

// OFFSET: 0x00C7A170
// FUNCTION: fn_20356
void CRagEffect::FrostSplash(int, int) {
  if (this->stateCnt != 0) {
    return;
  }

  this->placement.position = this->parent->placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_FALLING_PETALS2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  bool water;
  if (ClampedRandomAtZero(10) > 0) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\freeze_a_small.bmp", 0, false, true, false);
    water = false;
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\waterp1.tga", 0, false, true, false);
    water = true;
  }

  this->lastPrim->size = 4.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(this->param[1]);
    this->lastPrim->slots[index].fullDisplayAngle %= 360;
    const std::int16_t angle = this->lastPrim->slots[index].fullDisplayAngle;

    if (this->param[0] < 10.0f) {
      this->param[0] = 10.0f;
    }

    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(this->param[0]);
    const float scale = static_cast<float>(this->lastPrim->slots[index].riseAngle) / 10.0f;
    unsigned color = static_cast<unsigned>(this->param[2]);
    color %= 1000000;
    this->lastPrim->slots[index].flag1[10] = static_cast<char>(color / 10000);
    this->lastPrim->slots[index].flag1[11] = static_cast<char>((color - this->lastPrim->slots[index].flag1[12] * 10000) / 100);
    this->lastPrim->slots[index].flag1[12] = static_cast<char>(color - static_cast<char>(color / 100) * 100);
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].maxHeight = 0.05f;
    if (water == true) {
      this->lastPrim->slots[index].distance = scale * 7.0f;
    } else {
      this->lastPrim->slots[index].distance = scale * 4.5f;
    }

    this->lastPrim->slots[index].vecBPre.y = static_cast<float>(ClampedRandomAtZero(30));
    this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[3] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].vecBPre.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
    this->lastPrim->slots[index].vecBPre.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
    this->lastPrim->slots[index].vecBPre.x *= scale;
    this->lastPrim->slots[index].vecBPre.z *= scale;
    this->lastPrim->slots[index].vecBPre.y *= scale;
    {
      const float x = g_cosTable[angle] * this->lastPrim->slots[index].vecBPre.x - g_sinTable[angle] * this->lastPrim->slots[index].vecBPre.z;
      const float z = g_sinTable[angle] * this->lastPrim->slots[index].vecBPre.x + g_cosTable[angle] * this->lastPrim->slots[index].vecBPre.z;
      this->lastPrim->slots[index].vecBPre.x = x;
      this->lastPrim->slots[index].vecBPre.z = z;
    }

    this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
    this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandomAtZero(30));
    this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
    this->lastPrim->slots[index].height[4] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[5] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[6] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[7] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].vecBNow.x *= scale;
    this->lastPrim->slots[index].vecBNow.z *= scale;
    this->lastPrim->slots[index].vecBNow.y *= scale;
    {
      const float x = g_cosTable[angle] * this->lastPrim->slots[index].vecBNow.x - g_sinTable[angle] * this->lastPrim->slots[index].vecBNow.z;
      const float z = g_sinTable[angle] * this->lastPrim->slots[index].vecBNow.x + g_cosTable[angle] * this->lastPrim->slots[index].vecBNow.z;
      this->lastPrim->slots[index].vecBNow.x = x;
      this->lastPrim->slots[index].vecBNow.z = z;
    }

    this->lastPrim->slots[index].vecTPre.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
    this->lastPrim->slots[index].vecTPre.y = static_cast<float>(ClampedRandomAtZero(30));
    this->lastPrim->slots[index].vecTPre.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
    this->lastPrim->slots[index].height[8] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[9] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[10] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[11] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].vecTPre.x *= scale;
    this->lastPrim->slots[index].vecTPre.z *= scale;
    this->lastPrim->slots[index].vecTPre.y *= scale;
    {
      const float x = g_cosTable[angle] * this->lastPrim->slots[index].vecTPre.x - g_sinTable[angle] * this->lastPrim->slots[index].vecTPre.z;
      const float z = g_sinTable[angle] * this->lastPrim->slots[index].vecTPre.x + g_cosTable[angle] * this->lastPrim->slots[index].vecTPre.z;
      this->lastPrim->slots[index].vecTPre.x = x;
      this->lastPrim->slots[index].vecTPre.z = z;
    }

    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
    this->lastPrim->slots[index].vecTNow.y = static_cast<float>(ClampedRandomAtZero(30));
    this->lastPrim->slots[index].vecTNow.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
    this->lastPrim->slots[index].height[12] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[13] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[14] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[15] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].vecTNow.x *= scale;
    this->lastPrim->slots[index].vecTNow.z *= scale;
    this->lastPrim->slots[index].vecTNow.y *= scale;
    {
      const float x = g_cosTable[angle] * this->lastPrim->slots[index].vecTNow.x - g_sinTable[angle] * this->lastPrim->slots[index].vecTNow.z;
      const float z = g_sinTable[angle] * this->lastPrim->slots[index].vecTNow.x + g_cosTable[angle] * this->lastPrim->slots[index].vecTNow.z;
      this->lastPrim->slots[index].vecTNow.x = x;
      this->lastPrim->slots[index].vecTNow.z = z;
    }

    this->lastPrim->slots[index].flag1[0] = 2;
  }
}


// OFFSET: 0x00C710C0
// FUNCTION: fn_20318
__declspec(safebuffers) void CRagEffect::TintedRisingSparkles(char) {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  auto& state = *this;
  g_renderer->Project(&state.parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if ((state.stateCnt & 1) != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 50;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& launched = *this->lastPrim;
  MatrixMult(launched.deltaPos2, {0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 3)}, launched.transform.values);
  this->lastPrim->deltaPos2.y -= 20.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(-90));
  this->lastPrim->accel = 0.015f;
  this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
  this->lastPrim->heightSize = 0.18f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 200.0f;
  if (rand() % 3 == 0) {
    this->lastPrim->red = 255;
  } else {
    this->lastPrim->red = 140;
  }
  if (rand() % 3 == 0) {
    this->lastPrim->green = 255;
  } else {
    this->lastPrim->green = 140;
  }
  if (rand() % 3 == 0) {
    this->lastPrim->blue = 255;
  } else {
    this->lastPrim->blue = 140;
  }
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
}

// OFFSET: 0x00C71C60
// FUNCTION: fn_20321
void CRagEffect::SpriteRing(char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt > 1) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3D_SLOT_PARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->deltaPos2.y = 0.0f;
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->pattern |= 0x200u;
  this->lastPrim->animSpeed = 2;
  this->lastPrim->repeatAnim = 0;

  if (kind == 20) {
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef05.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef05.act");
  } else {
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef03.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef03.act");
  }
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].rotStart =
      static_cast<std::int16_t>((this->stateCnt * 4 + i) * 45);
    this->lastPrim->slots[i].height[0] = 0.3f;
    this->lastPrim->slots[i].vecBNow.x = 0.0f;
    this->lastPrim->slots[i].vecBNow.y = -5.0f;
    this->lastPrim->slots[i].vecBNow.z = 0.0f;
    this->lastPrim->slots[i].vecBNow.x += g_cosTable[this->lastPrim->slots[i].rotStart] * 5.0f;
    this->lastPrim->slots[i].vecBNow.z += g_sinTable[this->lastPrim->slots[i].rotStart] * 5.0f;
    if (kind == 9) {
      this->lastPrim->slots[i].flag1[0] = 0;
    } else if (kind == 10) {
      this->lastPrim->slots[i].flag1[0] = 1;
    } else if (kind == 20) {
      this->lastPrim->slots[i].flag1[0] = 4;
    }
  }

  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C71EA0
// FUNCTION: fn_20322
void CRagEffect::RocketPunch() {
  const int frame = this->stateCnt;
  if (frame != 0 && frame != 2 && frame != 4 && frame != 6) {
    return;
  }

  CGameMode* gameMode = g_modeMgr.GetGameMode();
  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 20;
  this->lastPrim->pattern |= 0x100u;
  this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
  this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->longitude = -this->lastPrim->render.angle;
  if (this->lastPrim->render.angle < 0.0f) {
    this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
  }

  this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->size = 1.0f;
  this->lastPrim->animSpeed = 1;
  if (this->stateCnt == 0) {
    this->lastPrim->pattern |= 0x200u;
  } else {
    this->lastPrim->alpha = static_cast<float>((8 - this->stateCnt) * 10);
  }

  this->lastPrim->SetSpriteName("이팩트\\남_로켓트펀치.spr");
  this->lastPrim->SetActionName("이팩트\\남_로켓트펀치.act");
  std::int16_t angle;
  this->lastPrim->Get_Angle(this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z, &angle);
  const CView* camera = g_modeMgr.GetGameMode()->camera;
  angle = static_cast<std::int16_t>(static_cast<int>(camera->camera.yaw) + angle) % 360;
  if (angle < 0) {
    angle += 360;
  }

  if (angle >= 180 && angle < 270) {
    this->lastPrim->SetAction(4, 16, 1);
  } else if (angle >= 90 && angle < 180) {
    this->lastPrim->SetAction(6, 16, 1);
  } else if (angle >= 0 && angle < 90) {
    this->lastPrim->SetAction(0, 16, 1);
  } else {
    this->lastPrim->SetAction(2, 16, 1);
  }

  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C73120
// FUNCTION: fn_20325
void CRagEffect::GreenRocketPunch() {
  const int frame = this->stateCnt;
  if (frame != 0 && frame != 2 && frame != 4 && frame != 6) {
    return;
  }

  g_modeMgr.GetGameMode();
  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = 20;
  this->lastPrim->pattern |= 0x100u;
  this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
  this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
  this->lastPrim->longitude = -this->lastPrim->render.angle;
  if (this->lastPrim->render.angle < 0.0f) {
    this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
  }

  this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->size = 1.0f;
  this->lastPrim->animSpeed = 1;
  if (this->stateCnt == 0) {
    this->lastPrim->pattern |= 0x200u;
  } else {
    this->lastPrim->alpha = static_cast<float>((8 - this->stateCnt) * 10);
  }

  this->lastPrim->SetSpriteName("이팩트\\남_로켓트펀치.spr");
  this->lastPrim->SetActionName("이팩트\\남_로켓트펀치.act");
  std::int16_t angle;
  this->lastPrim->Get_Angle(this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z, &angle);
  const CView* camera = g_modeMgr.GetGameMode()->camera;
  angle = static_cast<std::int16_t>(static_cast<int>(camera->camera.yaw) + angle) % 360;
  if (angle < 0) {
    angle += 360;
  }

  this->lastPrim->red = 105;
  this->lastPrim->green = 255;
  this->lastPrim->blue = 105;
  this->lastPrim->alpha = static_cast<float>((5 - this->stateCnt) * 40);
  if (angle >= 180 && angle < 270) {
    this->lastPrim->SetAction(4, 16, 1);
  } else if (angle >= 90 && angle < 180) {
    this->lastPrim->SetAction(6, 16, 1);
  } else if (angle >= 0 && angle < 90) {
    this->lastPrim->SetAction(0, 16, 1);
  } else {
    this->lastPrim->SetAction(2, 16, 1);
  }

  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C6FF90
// FUNCTION: fn_20311
void CRagEffect::TexturedQuadRing(std::int16_t baseAlpha, const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  if (this->duration < 56) {
    this->duration = 56;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_BREATHING_WAVE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_SOFT_BLUE;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[0].maxHeight = 25.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[0].maxHeight = 15.0f;
  } else {
    this->lastPrim->slots[0].maxHeight = 20.0f;
  }

  this->lastPrim->slots[0].rotStart = 180;
  this->lastPrim->slots[0].alphaB = baseAlpha + 135;
  this->lastPrim->slots[0].distance = 4.1f;
  this->lastPrim->slots[0].riseAngle = 80;
  this->lastPrim->slots[0].alphaT = kind;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  int slot1 = 1;
  this->lastPrim->slots[slot1].life = 1;
  this->lastPrim->slots[slot1].process = 0;
  this->lastPrim->slots[slot1].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[slot1].maxHeight = 24.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[slot1].maxHeight = 14.0f;
  } else {
    this->lastPrim->slots[slot1].maxHeight = 19.0f;
  }

  this->lastPrim->slots[slot1].rotStart = 270;
  this->lastPrim->slots[slot1].alphaB = baseAlpha + 90;
  this->lastPrim->slots[slot1].distance = 4.1f;
  this->lastPrim->slots[slot1].riseAngle = 80;
  this->lastPrim->slots[slot1].alphaT = kind;
  this->lastPrim->slots[slot1].vecBNow.y = 0.0f;

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[2].maxHeight = 23.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[2].maxHeight = 13.0f;
  } else {
    this->lastPrim->slots[2].maxHeight = 18.0f;
  }

  this->lastPrim->slots[2].rotStart = 0;
  this->lastPrim->slots[2].alphaB = baseAlpha + 45;
  this->lastPrim->slots[2].distance = 4.1f;
  this->lastPrim->slots[2].riseAngle = 80;
  this->lastPrim->slots[2].alphaT = kind;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[3].maxHeight = 22.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[3].maxHeight = 12.0f;
  } else {
    this->lastPrim->slots[3].maxHeight = 17.0f;
  }

  this->lastPrim->slots[3].rotStart = 90;
  this->lastPrim->slots[3].alphaB = baseAlpha;
  this->lastPrim->slots[3].distance = 4.1f;
  this->lastPrim->slots[3].riseAngle = 80;
  this->lastPrim->slots[3].alphaT = kind;
  this->lastPrim->slots[3].vecBNow.y = 0.0f;

  for (int i = 0; i < 4; ++i) {
    int slot = i;
    for (int j = 0; j < 21; ++j) {
      this->lastPrim->slots[slot].height[j] = 0.0f;
      this->lastPrim->slots[slot].flag1[j] = 0;
    }

    if (this->duration <= 60) {
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].process = i * -5;
    }
  }
}


// OFFSET: 0x00C704E0
// FUNCTION: fn_20312
void CRagEffect::TexturedTwinkleRing(const char* name, char level) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_COLOR_PANEL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = 0;
    this->lastPrim->renderFlag |= 1u;
    this->lastPrim->renderFlag |= 5u;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = 1.0f;
    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = i * -20;
      this->lastPrim->slots[i].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].maxHeight = 10.0f;
      this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].alphaB = 100;
      this->lastPrim->slots[i].height[4] = 10.0f;
      this->lastPrim->slots[i].height[3] = static_cast<float>(i);
      this->lastPrim->slots[i].height[5] = static_cast<float>(level);
    }
  }

  if (this->stateCnt == 10) {
    this->lastPrim = this->LaunchEffectPrim(PP_COLOR_PANEL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = 0;
    this->lastPrim->renderFlag |= 1u;
    this->lastPrim->renderFlag |= 5u;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = 1.0f;
    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = i * -20;
      this->lastPrim->slots[i].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].maxHeight = 10.0f;
      this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].alphaB = 100;
      this->lastPrim->slots[i].height[4] = 10.0f;
      this->lastPrim->slots[i].height[3] = static_cast<float>(i);
      this->lastPrim->slots[i].height[5] = static_cast<float>(level);
    }
  }
}

// OFFSET: 0x00C71460
// FUNCTION: fn_20319
void CRagEffect::TetraVortexPillar(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  switch (this->stateCnt) {
  case 0:
    g_soundMgr->PlayWave(
      "effect\\wizard_meteo.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z,
      250, 40, 1.0f, 0
    );
    g_soundMgr->PlayWave(
      "effect\\hunter_blastmine.wav", this->placement.position.x - player->placement.position.x, 0.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
    break;
  case 10:
  case 20:
  case 50:
  case 80:
    g_soundMgr->PlayWave(
      "effect\\wl_tetravortex.wav", this->placement.position.x - player->placement.position.x, 0.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
    break;
  }

  if (this->stateCnt > 80 || this->stateCnt % 25 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FRAME_FADE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  if (kind == 4) {
    this->lastPrim->totalTexture = 8;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\tv-1.bmp", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\tv-2.bmp", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\tv-3.bmp", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\tv-4.bmp", 0, false, true, false);
    this->lastPrim->textures[4] = g_texMgr.Load("effect\\tv-5.bmp", 0, false, true, false);
    this->lastPrim->textures[5] = g_texMgr.Load("effect\\tv-6.bmp", 0, false, true, false);
    this->lastPrim->textures[6] = g_texMgr.Load("effect\\tv-7.bmp", 0, false, true, false);
    this->lastPrim->textures[7] = g_texMgr.Load("effect\\tv-8.bmp", 0, false, true, false);
  }

  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].life = 1;
  if (this->param[0] <= 0.0f) {
    this->lastPrim->slots[0].distance = 30.0f;
  } else {
    this->lastPrim->slots[0].distance = this->param[0];
  }

  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 10.0f;
  if (kind == 4) {
    switch (this->type) {
    case EF_TETRA_WIND:
      this->lastPrim->slots[0].flag1[2] = TEI_FACING_RAISED_WHITE;
      break;
    case EF_TETRA_WATER:
      this->lastPrim->slots[0].flag1[2] = TEI_FACING_RAISED_BLUE_GLOW;
      break;
    case EF_TETRA_GROUND:
      this->lastPrim->slots[0].flag1[2] = TEI_FACING_RAISED_GREEN_GLOW;
      break;
    case EF_TETRA_FIRE:
      this->lastPrim->slots[0].flag1[2] = TEI_FACING_RAISED_RED_GLOW;
      break;
    }

    this->lastPrim->slots[0].fullDisplayAngle = 120;
    this->lastPrim->slots[0].height[10] = 1.0f;
  } else {
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_RAISED_WHITE;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
    this->lastPrim->slots[0].height[10] = 0.0f;
  }

  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 200;
  this->lastPrim->slots[0].vecBNow.x = this->deltaPos.x;
  this->lastPrim->slots[0].vecBNow.z = this->deltaPos.z;
  this->lastPrim->slots[0].vecBNow.y = this->deltaPos.y - 35.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[4] = kind;
}


// OFFSET: 0x00C721A0
// FUNCTION: fn_20323
void CRagEffect::BlueFireballVolley() {
  if (this->stateCnt == 5) {
    g_soundMgr->PlayWave("effect\\EF_FireBall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  if (this->stateCnt == 0 || this->stateCnt == 1 || this->stateCnt == 2 || this->stateCnt == 3) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (0 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(0);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 55;
    this->lastPrim->green = 55;
    this->lastPrim->blue = 255;
    this->lastPrim->alpha = static_cast<float>((5 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt == 6 || this->stateCnt == 7 || this->stateCnt == 8 || this->stateCnt == 9) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (-5 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(-5);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 30;
    this->lastPrim->green = 30;
    this->lastPrim->blue = 255;
    this->lastPrim->alpha = static_cast<float>((11 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt == 12 || this->stateCnt == 13 || this->stateCnt == 14 || this->stateCnt == 15) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (5 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(5);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 5;
    this->lastPrim->green = 5;
    this->lastPrim->blue = 255;
    this->lastPrim->alpha = static_cast<float>((17 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C72960
// FUNCTION: fn_20324
void CRagEffect::PaleFireballVolley() {
  if (this->stateCnt == 5) {
    g_soundMgr->PlayWave("effect\\EF_FireBall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  if (this->stateCnt == 0 || this->stateCnt == 1 || this->stateCnt == 2 || this->stateCnt == 3) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (0 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(0);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 155;
    this->lastPrim->green = 155;
    this->lastPrim->blue = 255;
    this->lastPrim->alpha = static_cast<float>((5 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt == 6 || this->stateCnt == 7 || this->stateCnt == 8 || this->stateCnt == 9) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (-5 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(-5);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 130;
    this->lastPrim->green = 130;
    this->lastPrim->blue = 255;
    this->lastPrim->alpha = static_cast<float>((11 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt == 12 || this->stateCnt == 13 || this->stateCnt == 14 || this->stateCnt == 15) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (5 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(5);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 105;
    this->lastPrim->green = 105;
    this->lastPrim->blue = 255;
    this->lastPrim->alpha = static_cast<float>((17 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }
}


// OFFSET: 0x00C68200
// FUNCTION: fn_20283
void CRagEffect::AlphaCenterStream() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt > 8) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_center.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;

  const float dx = this->deltaPos.x - this->placement.position.x;
  const float dz = this->deltaPos.z - this->placement.position.z;
  const float range = SquareRoot(dz * dz + dx * dx);
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = -30 - ClampedRandomAtZero(110);
    this->lastPrim->Get_Angle(dx, dz, &this->lastPrim->slots[i].rotStart);
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(100)) * 0.08f - 4.0f + this->placement.position.x;
    this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(100)) * 0.08f - 4.0f + this->placement.position.z;
    this->lastPrim->slots[i].vecBNow.y = this->placement.position.y;
    this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandomAtZero(100)) * 0.15f;
    this->lastPrim->slots[i].vecBNow.x -=
      g_cosTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
    this->lastPrim->slots[i].vecBNow.z -=
      g_sinTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
    this->lastPrim->slots[i].vecTNow.x = this->lastPrim->slots[i].vecBNow.x;
    this->lastPrim->slots[i].vecTNow.z = this->lastPrim->slots[i].vecBNow.z;
    this->lastPrim->slots[i].vecTNow.y = this->placement.position.y;
    this->lastPrim->slots[i].maxHeight = static_cast<float>(ClampedRandomAtZero(11)) * 0.008f + 0.02f;
    this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandomAtZero(100)) * 0.06f + 4.0f;
    this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(100)) * 0.3f + range;
    this->lastPrim->slots[i].height[4] = 3.0f;
  }
}

// OFFSET: 0x00C68600
// FUNCTION: fn_20284
void CRagEffect::CloudDrift() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt <= 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->deltaPos = this->deltaPos;

    const float dx = this->deltaPos.x - this->placement.position.x;
    const float dz = this->deltaPos.z - this->placement.position.z;
    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = -ClampedRandom(20);
      this->lastPrim->Get_Angle(dx, dz, &this->lastPrim->slots[i].rotStart);
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandom(100)) * 0.06f - 3.0f + this->placement.position.x;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandom(100)) * 0.06f - 3.0f + this->placement.position.z;
      this->lastPrim->slots[i].vecBNow.y = this->placement.position.y;
      this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandom(100)) * 0.15f;
      this->lastPrim->slots[i].vecBNow.x -=
        g_cosTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
      this->lastPrim->slots[i].vecBNow.z -=
        g_sinTable[this->lastPrim->slots[i].rotStart] * this->lastPrim->slots[i].height[1];
      this->lastPrim->slots[i].vecTNow.x = this->lastPrim->slots[i].vecBNow.x;
      this->lastPrim->slots[i].vecTNow.z = this->lastPrim->slots[i].vecBNow.z;
      this->lastPrim->slots[i].vecTNow.y = this->placement.position.y;
      this->lastPrim->slots[i].maxHeight = 0.25f;
      this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandom(100)) * 0.04f + 8.0f;
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandom(100)) * 0.2f + 20.0f;
      this->lastPrim->slots[i].height[4] = 0.0f;
    }
  }

  if (this->stateCnt == 10) {
    PlayEffectWaveAt<57>(*this, "effect\\EF_hit2.wav", 0.0f);
  }

  if (this->stateCnt == 20) {
    PlayEffectWaveAt<58>(*this, "effect\\EF_hit4.wav", 0.0f);
  }

  if (this->stateCnt == 30) {
    PlayEffectWaveAt<59>(*this, "effect\\EF_hit2.wav", 0.0f);
  }
}


// OFFSET: 0x00C68F20
// FUNCTION: fn_20287
void CRagEffect::ScatterItemIcons(char kind) {
  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  this->placement.position.x = player->placement.position.x;
  this->placement.position.y = player->placement.position.y;
  this->placement.position.z = player->placement.position.z;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TWILIGHT, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (kind == 0) {
    this->lastPrim->textures[0] = g_texMgr.Load("유저인터페이스\\item\\하얀허브.bmp", 0, false, true, false);
  } else if (kind == 1) {
    this->lastPrim->textures[0] = g_texMgr.Load("유저인터페이스\\item\\화이트슬림포션.bmp", 0, false, true, false);
  } else if (kind == 2) {
    const char pick = static_cast<char>(ClampedRandomAtZero(3));
    if (pick == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("유저인터페이스\\item\\화염병.bmp", 0, false, true, false);
    } else if (pick == 1) {
      this->lastPrim->textures[0] = g_texMgr.Load("유저인터페이스\\item\\염산병.bmp", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("유저인터페이스\\item\\알코올.bmp", 0, false, true, false);
    }
  }

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    this->lastPrim->slots[i].height[7] = 3.0f;
    this->lastPrim->slots[i].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(this->duration - 50);
    this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(160) - 80);
    this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(160) - 80);
    C3dAttr* terrain = g_modeMgr.GetGameMode()->scene->terrain;
    const int drop = ClampedRandomAtZero(66);
    this->lastPrim->slots[i].vecBNow.y =
      terrain->Height(
        this->lastPrim->slots[i].vecBNow.x + this->placement.position.x, this->lastPrim->slots[i].vecBNow.z + this->placement.position.z
      ) -
      5.0f - static_cast<float>(drop);
    this->lastPrim->slots[i].vecBNow.x = this->placement.position.x + this->lastPrim->slots[i].vecBNow.x;
    this->lastPrim->slots[i].vecBNow.z = this->placement.position.z + this->lastPrim->slots[i].vecBNow.z;
    this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(11)) * 0.1f + 3.0f;
    this->lastPrim->slots[i].height[8] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_REVERSED_WHITE;
  }
}

// OFFSET: 0x00C69910
// FUNCTION: fn_20290
void CRagEffect::Vallentine(char kind) {
  auto stored = [&]() -> CEffectPrim* { return this->lastPrim; };
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<60>(*this, "effect\\vallentine.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  stored()->pattern |= 0x200u;
  stored()->duration = this->duration;
  stored()->deltaPos2.y = 0.0f;
  stored()->animSpeed = 2;
  stored()->repeatAnim = 0;
  if (kind == 2) {
    stored()->SetSpriteName("이팩트\\05vallentine.spr");
    stored()->SetActionName("이팩트\\05vallentine.act");
    stored()->SetAction(0, 16, 1);
  } else if (kind == 3) {
    stored()->SetSpriteName("이팩트\\fast.spr");
    stored()->SetActionName("이팩트\\fast.act");
    stored()->animSpeed = 4;
    stored()->SetAction(0, 16, 1);
  } else if (kind == 4) {
    stored()->renderFlag |= 0x200u;
    stored()->SetSpriteName("이팩트\\ro2effect.spr");
    stored()->SetActionName("이팩트\\ro2effect.act");
    stored()->animSpeed = 4;
    stored()->SetAction(0, 16, 1);
  } else {
    stored()->SetSpriteName("이팩트\\vallentine.spr");
    stored()->SetActionName("이팩트\\vallentine.act");
    stored()->SetAction(kind, 16, 1);
  }

  stored()->InitSegment();
}

// OFFSET: 0x00C6C6A0
// FUNCTION: fn_20296
void CRagEffect::TexturedSpinShards(const char* name, char kind) {
  this->placement.position.x = this->parent->placement.position.x;
  this->placement.position.y = this->parent->placement.position.y;
  this->placement.position.z = this->parent->placement.position.z;

  if (this->stateCnt >= 30 || this->stateCnt % 10 != 0) {
    return;
  }

  CEffectPrim* prim = this->LaunchEffectPrim(PP_WANDERING_FLAMES2, vector3d{0.0f, 0.0f, 0.0f});
  if (prim == nullptr) {
    return;
  }

  CEffectPrim& particle = *prim;
  particle.renderFlag = 5;
  particle.duration = this->duration;
  if (particle.totalTexture > 0) {
    particle.textures = new CTexture*[particle.totalTexture];
    if (particle.textures != nullptr) {
      particle.textures[0] = g_texMgr.Load(name, 0, false, true, false);
    }
  }

  particle.size = 0.0f;
  for (int index = 0; index < 4; ++index) {
    particle.slots[index].life = 0;
  }

  const float x = this->placement.position.x;
  const float z = this->placement.position.z;
  const float y = this->placement.position.y - 5.0f;
  for (int i = 0; i < 4; ++i) {
    EffectPrimitiveSlot& slot = particle.slots[i];
    slot.life = 1;
    slot.maxHeight = static_cast<float>(ClampedRandom(21)) * 0.001f + 0.4f;
    if (kind == 3) {
      slot.distance = static_cast<float>(ClampedRandom(41)) * 0.1f + 1.0f;
    } else {
      slot.distance = static_cast<float>(ClampedRandom(21)) * 0.1f + 3.0f;
    }

    slot.process = 0;
    prim->Get_Angle(this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &slot.riseAngle);
    slot.vecBPre = vector3d{x - this->placement.position.x, y - this->placement.position.y, z - this->placement.position.z};
    slot.height[0] = static_cast<float>(slot.riseAngle);
    slot.height[1] = static_cast<float>(slot.riseAngle + rand() % 360);
    slot.height[2] = static_cast<float>(rand() % 360 + slot.riseAngle);
    slot.height[3] = 180.0f;
    slot.height[4] = 180.0f;
    slot.height[12] = 0.0f;
    slot.vecBNow = vector3d{x - this->placement.position.x, y - this->placement.position.y, z - this->placement.position.z};
    slot.height[5] = static_cast<float>(slot.riseAngle);
    slot.height[6] = static_cast<float>(slot.riseAngle + rand() % 360);
    const int spin = slot.riseAngle + rand() % 360;
    slot.height[8] = 180.0f;
    slot.height[9] = 180.0f;
    slot.height[7] = static_cast<float>(spin);
    for (unsigned int j = 0; j < 10; ++j) {
      if (slot.height[j] < 0.0f) {
        slot.height[j] += 360.0f;
      }

      if (slot.height[j] >= 360.0f) {
        slot.height[j] -= 360.0f;
      }
    }

    slot.height[13] = 0.0f;
    slot.flag1[0] = kind;
  }
}

// OFFSET: 0x00C69B00
// FUNCTION: fn_20291
void CRagEffect::HealCloudRings() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_WIND, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
  this->lastPrim->size = TEI_RECT_SOFT_BLUE;

  int slot = 0;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 90;
  this->lastPrim->slots[slot].maxHeight = 8.0f;
  this->lastPrim->slots[slot].rotStart = 0;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 3.0f;
  this->lastPrim->slots[slot].riseAngle = 90;
  for (int j = 0; j < 21; ++j) {
    this->lastPrim->slots[slot].height[j] = 3.0f;
    this->lastPrim->slots[slot].flag1[j] = 0;
  }

  this->lastPrim->slots[slot].alphaT = 0;

  slot = 1;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 70;
  this->lastPrim->slots[slot].maxHeight = 8.0f;
  this->lastPrim->slots[slot].rotStart = 10;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 3.2f;
  this->lastPrim->slots[slot].riseAngle = 90;
  for (int j = 0; j < 21; ++j) {
    this->lastPrim->slots[slot].height[j] = 2.5f;
    this->lastPrim->slots[slot].flag1[j] = 0;
  }

  this->lastPrim->slots[slot].alphaT = 0;

  slot = 2;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 50;
  this->lastPrim->slots[slot].maxHeight = 8.0f;
  this->lastPrim->slots[slot].rotStart = 20;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 3.4f;
  this->lastPrim->slots[slot].riseAngle = 90;
  for (int j = 0; j < 21; ++j) {
    this->lastPrim->slots[slot].height[j] = 2.0f;
    this->lastPrim->slots[slot].flag1[j] = 0;
  }

  this->lastPrim->slots[slot].alphaT = 0;

  slot = 3;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 30;
  this->lastPrim->slots[slot].maxHeight = 8.0f;
  this->lastPrim->slots[slot].rotStart = 30;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 3.6f;
  this->lastPrim->slots[slot].riseAngle = 90;
  for (int j = 0; j < 21; ++j) {
    this->lastPrim->slots[slot].height[j] = 1.5f;
    this->lastPrim->slots[slot].flag1[j] = 0;
  }

  this->lastPrim->slots[slot].alphaT = 0;
  PlayEffectWaveAt<61>(*this, "_heal_effect.wav", 0.0f);
}

// OFFSET: 0x00C6BF40
// FUNCTION: fn_20295
void CRagEffect::WhiteLightSparkle(char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_DRIFTING_SQUARES, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= 1u;
  this->lastPrim->renderFlag |= 5u;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\whitelight.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;

  auto slot = [this](int i) -> auto& { return this->lastPrim->slots[i]; };
  for (int i = 0; i < 4; ++i) {
    if (kind == 1 && i >= 1) {
      this->lastPrim->slots[i].life = 0;
    } else {
      this->lastPrim->slots[i].life = 1;
    }

    slot(i).maxHeight = 0.15f;
    slot(i).distance = 2.4f;
    if (kind == 1) {
      this->lastPrim->slots[i].vecBPre.x = 0.0f;
      this->lastPrim->slots[i].vecBPre.z = 0.0f;
    } else {
      this->lastPrim->slots[i].vecBPre.x = static_cast<float>(ClampedRandom(41) - 20);
      this->lastPrim->slots[i].vecBPre.z = static_cast<float>(ClampedRandom(41) - 20);
    }

    this->lastPrim->slots[i].vecBPre.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].flag1[11] = 0;
    this->lastPrim->slots[i].flag1[7] = 0;

    this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandom(41) - 20);
    this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandom(41) - 20);
    this->lastPrim->slots[i].vecBNow.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[4] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[5] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[6] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[7] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].flag1[12] = 0;
    this->lastPrim->slots[i].flag1[8] = 0;

    this->lastPrim->slots[i].vecTPre.x = static_cast<float>(ClampedRandom(41) - 20);
    this->lastPrim->slots[i].vecTPre.z = static_cast<float>(ClampedRandom(41) - 20);
    this->lastPrim->slots[i].vecTPre.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[8] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[9] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[10] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[11] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].flag1[13] = 0;
    this->lastPrim->slots[i].flag1[9] = 0;

    this->lastPrim->slots[i].vecTNow.x = static_cast<float>(ClampedRandom(41) - 20);
    this->lastPrim->slots[i].vecTNow.z = static_cast<float>(ClampedRandom(41) - 20);
    this->lastPrim->slots[i].vecTNow.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[12] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[13] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[14] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[15] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].flag1[14] = 0;
    this->lastPrim->slots[i].flag1[10] = 0;

    this->lastPrim->slots[i].vecBPre.y = 0.0f;
    this->lastPrim->slots[i].vecBNow.y = 0.0f;
    this->lastPrim->slots[i].vecTPre.y = 0.0f;
    this->lastPrim->slots[i].vecTNow.y = 0.0f;
    this->lastPrim->slots[i].flag1[0] = kind;
    this->lastPrim->slots[i].flag1[1] = 0;
    this->lastPrim->slots[i].flag1[2] = 0;
    this->lastPrim->slots[i].flag1[3] = 0;
    this->lastPrim->slots[i].flag1[4] = 0;
    if (kind == 2) {
      this->lastPrim->slots[i].flag1[5] = 10;
    } else {
      this->lastPrim->slots[i].flag1[5] = 8;
    }
  }
}

// OFFSET: 0x00C6B780
// FUNCTION: fn_20294
void CRagEffect::FrostScatter(char swapAxes, char narrow) {
  if (this->stateCnt == 0) {
    this->placement.position = this->parent->placement.position;
    this->lastPrim = this->LaunchEffectPrim(PP_FALLING_PETALS, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 1;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    char choice;
    if (ClampedRandom(10) > 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\freeze_a_small.bmp", 0, false, true, false);
      choice = 0;
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\waterp1.tga", 0, false, true, false);
      choice = 1;
    }

    this->lastPrim->size = 4.0f;

    int index;
    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].maxHeight = 0.05f;
      this->lastPrim->slots[index].flag1[11] = swapAxes;
      this->lastPrim->slots[index].flag1[12] = narrow;
      if (choice == 1) {
        this->lastPrim->slots[index].distance = 7.0f;
      } else {
        this->lastPrim->slots[index].distance = 4.5f;
      }

      if (this->lastPrim->slots[index].flag1[12] == 0) {
        this->lastPrim->slots[index].vecBPre.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
      } else {
        this->lastPrim->slots[index].vecBPre.x = static_cast<float>(ClampedRandomAtZero(23) - 11);
      }
      this->lastPrim->slots[index].vecBPre.y = static_cast<float>(ClampedRandomAtZero(30));
      this->lastPrim->slots[index].vecBPre.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
      this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[3] = static_cast<float>(ClampedRandomAtZero(360));
      if (this->lastPrim->slots[index].flag1[11] == 1) {
        const int savedX = static_cast<int>(this->lastPrim->slots[index].vecBPre.x);
        this->lastPrim->slots[index].vecBPre.x = this->lastPrim->slots[index].vecBPre.z;
        this->lastPrim->slots[index].vecBPre.z = static_cast<float>(savedX);
      }

      if (this->lastPrim->slots[index].flag1[12] == 0) {
        this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
      } else {
        this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(23) - 11);
      }
      this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandomAtZero(30));
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
      this->lastPrim->slots[index].height[4] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[5] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[6] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[7] = static_cast<float>(ClampedRandomAtZero(360));
      if (this->lastPrim->slots[index].flag1[11] == 1) {
        const int savedX = static_cast<int>(this->lastPrim->slots[index].vecBNow.x);
        this->lastPrim->slots[index].vecBNow.x = this->lastPrim->slots[index].vecBNow.z;
        this->lastPrim->slots[index].vecBNow.z = static_cast<float>(savedX);
      }

      if (this->lastPrim->slots[index].flag1[12] == 0) {
        this->lastPrim->slots[index].vecTPre.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
      } else {
        this->lastPrim->slots[index].vecTPre.x = static_cast<float>(ClampedRandomAtZero(23) - 11);
      }
      this->lastPrim->slots[index].vecTPre.y = static_cast<float>(ClampedRandomAtZero(30));
      this->lastPrim->slots[index].vecTPre.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
      this->lastPrim->slots[index].height[8] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[9] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[10] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[11] = static_cast<float>(ClampedRandomAtZero(360));
      if (this->lastPrim->slots[index].flag1[11] == 1) {
        const int savedX = static_cast<int>(this->lastPrim->slots[index].vecTPre.x);
        this->lastPrim->slots[index].vecTPre.x = this->lastPrim->slots[index].vecTPre.z;
        this->lastPrim->slots[index].vecTPre.z = static_cast<float>(savedX);
      }

      if (this->lastPrim->slots[index].flag1[12] == 0) {
        this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandomAtZero(45) - 22);
      } else {
        this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandomAtZero(23) - 11);
      }
      this->lastPrim->slots[index].vecTNow.y = static_cast<float>(ClampedRandomAtZero(30));
      this->lastPrim->slots[index].vecTNow.z = static_cast<float>(ClampedRandomAtZero(11) - 5);
      this->lastPrim->slots[index].height[12] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[13] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[14] = static_cast<float>(ClampedRandomAtZero(360));
      this->lastPrim->slots[index].height[15] = static_cast<float>(ClampedRandomAtZero(360));
      if (this->lastPrim->slots[index].flag1[11] == 1) {
        const int savedX = static_cast<int>(this->lastPrim->slots[index].vecTNow.x);
        this->lastPrim->slots[index].vecTNow.x = this->lastPrim->slots[index].vecTNow.z;
        this->lastPrim->slots[index].vecTNow.z = static_cast<float>(savedX);
      }

      this->lastPrim->slots[index].flag1[0] = 2;
    }
  }
}

// OFFSET: 0x00C6A1E0
// FUNCTION: fn_20292
void CRagEffect::AlphaDownRipples(const char* name, char kind) {
  int slot;
  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
  } else {
    if (this->stateCnt == 1) {
      this->placement.position = this->parent->placement.position;
      this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING_4, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
      if (kind == 0) {
        this->lastPrim->size = 11.0f;
      } else if (kind == 1) {
        this->lastPrim->size = TEI_RECT_RED;
      }

      slot = 0;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 270;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 2.5f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 53;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 1;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 0;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 5.0f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 60;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 2;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 90;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 7.5f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 55;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 3;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 180;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 10.0f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 50;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }
    }

    if (this->stateCnt == 2) {
      this->placement.position = this->parent->placement.position;
      this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING_4, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
      if (kind == 0) {
        this->lastPrim->size = 4.0f;
      } else if (kind == 1) {
        this->lastPrim->size = TEI_RECT_RED;
      }

      slot = 0;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 271;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 2.7f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 52;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 1;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 1;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 5.2f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 59;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 2;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 91;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 7.7f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 54;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 3;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].rotStart = 181;
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 10.2f;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[slot].distance;
      this->lastPrim->slots[slot].riseAngle = 49;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }
    }
  }

  if (this->stateCnt == 0) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 99999999;
    this->lastPrim->pattern |= 1u;
    this->lastPrim->radius = 15.0f;
    this->lastPrim->deltaPos2.y -= 1.5f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 128.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
  }

  if (this->stateCnt % 10 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->radius = static_cast<float>(ClampedRandomAtZero(200) / 100) * 0.75f + 4.5f;
  this->lastPrim->radiusSpeed = 0.0005f;
  this->lastPrim->duration = 70;
  this->lastPrim->longitude = static_cast<float>(ClampedRandomAtZero(360));
  if (ClampedRandomAtZero(2) == 0) {
    this->lastPrim->longSpeed = 2.5f - static_cast<float>(ClampedRandomAtZero(11)) * 0.1f;
  } else {
    this->lastPrim->longSpeed = static_cast<float>(ClampedRandomAtZero(11)) * 0.1f - 2.5f;
  }

  this->lastPrim->gravSpeed = -0.3f;
  this->lastPrim->gravAccel = -(this->lastPrim->gravSpeed / this->lastPrim->duration) / 1.5f;
  this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->deltaPos2.MatrixMult(vector3d(0.0f, 0.0f, this->lastPrim->radius), this->lastPrim->transform);
  this->lastPrim->size = static_cast<float>(ClampedRandomAtZero(10) / 10) + 0.7f;
  const int lifetime = this->lastPrim->duration;
  this->lastPrim->fadeOutCnt = lifetime - lifetime / 3;
  this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
  this->lastPrim->SetActionName("이팩트\\particle1.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C0E820
// FUNCTION: fn_20027
bool CRagEffect::Coin() {
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) == 0 && this->stateCnt == 20) {
    int coinCount = 5;
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0) {
      coinCount = 2;
    }

    for (int coin = 0; coin < coinCount; ++coin) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEGRAVITY, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = ClampedRandom(30) + 40;
      this->lastPrim->longitude = static_cast<float>(ClampedRandom(12) * 30);

      this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));

      const float* m = this->lastPrim->transform.values;
      const float distance = static_cast<float>(ClampedRandom(2) + 2);
      const vector3d offset = RotatedForward(m, distance);
      this->lastPrim->deltaPos2 = {offset.x + 0.0f, offset.y - 10.0f, offset.z + 0.0f};

      this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));

      this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 50) / 100.0f;
      this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) / 3.5f;

      this->lastPrim->gravSpeed = -static_cast<float>(ClampedRandom(100) + 50) / 25.0f;
      this->lastPrim->gravAccel = -(this->lastPrim->gravSpeed / static_cast<float>(this->lastPrim->duration) * 4.0f);

      this->lastPrim->size = 2.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
      this->lastPrim->playWaveType = 1;
      this->lastPrim->animSpeed = 1;
      this->lastPrim->SetSpriteName("이팩트\\동전.spr");
      this->lastPrim->SetActionName("이팩트\\동전.act");
      this->lastPrim->numSegment = 2;
      this->lastPrim->InitSegment();
    }
  }

  this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
  return this->stateCnt < 100;
}

// OFFSET: 0x00C0EBE0
// FUNCTION: fn_20028
__declspec(safebuffers) void CRagEffect::ColdHit() {
  if (this->stateCnt == 0) {
    int index = 0;

    for (float degree = 0.0f; degree < 360.0f; degree += 40.0f, ++index) {
      this->lastPrim = this->LaunchEffectPrim(PP_2DQUAD, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 15;
      const float heading = (degree - 15.0f) + static_cast<float>(ClampedRandom(60));
      this->lastPrim->roll = heading;
      this->lastPrim->longitude = heading;

      if (index % 3 == 0) {
        this->lastPrim->heightSize = static_cast<float>(ClampedRandom(10) + 100);
        this->lastPrim->widthSize = 10.0f;
        this->lastPrim->speed = static_cast<float>(static_cast<float>(ClampedRandom(45) / 10) + 12.8);
      } else {
        this->lastPrim->heightSize = static_cast<float>(ClampedRandom(5) + 45);
        this->lastPrim->widthSize = 4.0f;
        this->lastPrim->speed = static_cast<float>(static_cast<float>(ClampedRandom(45) / 10) + 4.8);
      }

      CEffectPrim& moving = *this->lastPrim;
      moving.accel = static_cast<float>(-(moving.speed / static_cast<float>(moving.duration)) / 1.5);

      const float spread = static_cast<float>(ClampedRandom(5));
      this->lastPrim->deltaPos2.x = ClientSine(static_cast<int>(degree)) * spread;
      this->lastPrim->deltaPos2.y = ClientCosine(static_cast<int>(degree)) * -spread;
      this->lastPrim->deltaPos2.y -= 20.0f;

      this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
      this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
      CEffectPrim& oriented = *this->lastPrim;
      oriented.rotTransform = oriented.transform;

      this->lastPrim->chCnt = 20;
      this->lastPrim->alpha = 200.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ice.tga", 0, false, true, false);
    }
  }

  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex screen{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, screen);
  this->tlvertX = screen.x;
  this->tlvertY = screen.y;

  if (this->stateCnt != 0 && this->stateCnt != 7) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 25;
  this->lastPrim->speed = 0.85f;
  this->lastPrim->longitude = static_cast<float>(ClampedRandom(40) - 20);
  this->lastPrim->widthSize = 1.0f;
  this->lastPrim->heightSize = 1.0f;
  this->lastPrim->changeWidthSpeed = 0.5f;
  this->lastPrim->changeHeightSpeed = 0.5f;
  this->lastPrim->heightSpeed = 6.0f;
  this->lastPrim->widthSpeed = 6.0f;
  this->lastPrim->changePoint = 10;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\smoke.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
}



// OFFSET: 0x00C3D100
// FUNCTION: fn_20114
bool CRagEffect::ProcessEZ2STRAtTarget() {
  this->deltaPos2 = this->parent->placement.position;
  this->parent->placement.position = this->deltaPos;
  if (!this->ProcessEZ2STR(0.0f, -80.0f, 0.0f)) {
    this->parent->placement.position = this->deltaPos2;
    return false;
  }

  this->parent->placement.position = this->deltaPos2;
  return true;
}

// OFFSET: 0x00C3DF90
// FUNCTION: fn_20116
__declspec(safebuffers) void CRagEffect::TurnUndead() {
  if (this->stateCnt == 37) {
    PlayEffectWaveAt<62>(*this, "effect\\EF_Bash.wav", 0.0f);
  }

  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_2DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->radius = 370.0f;
    this->lastPrim->radiusSpeed = -(this->lastPrim->radius / 20.0f);
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 1;
    this->lastPrim->deltaPos2.y = -40.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 130.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);

    int loopCount = 20;

    if (this->stateCnt == 0) {
      loopCount = 5;
    }

    for (int index = 0; index < loopCount; ++index) {
      this->lastPrim = this->LaunchEffectPrim(PP_2DFLASH, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 20;
      this->lastPrim->chCnt = static_cast<std::uint32_t>(-1);
      this->lastPrim->speed3d.x = this->parent->placement.position.x;
      this->lastPrim->speed3d.y = this->parent->placement.position.z;
      this->lastPrim->deltaPos2.y = -40.0f;
      this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
      this->lastPrim->longSpeed = static_cast<float>(ClampedRandom(60) + 10) / 10.0f;
      CEffectPrim& flash = *this->lastPrim;
      flash.longAccel = -(flash.longSpeed / static_cast<float>(flash.duration)) / 1.5f;
      this->lastPrim->arcAngle = static_cast<float>(ClampedRandom(25) + 5) / 10.0f;

      if (this->stateCnt == 0) {
        this->lastPrim->heightSize = static_cast<float>(ClampedRandom(30) + 350);
        this->lastPrim->heightSpeed = -static_cast<float>(ClampedRandom(30) + 150) / 10.0f;
      } else {
        this->lastPrim->heightSize = 0.0f;
        this->lastPrim->heightSpeed = static_cast<float>(ClampedRandom(20) + 50) / 10.0f;
        this->lastPrim->changePoint = 40;
        this->lastPrim->changeSpeed = static_cast<float>(ClampedRandom(10) + 15) / 10.0f;
        this->lastPrim->changeAccel = 0.0f;
        this->lastPrim->changeHeightSpeed = 0.0f;
      }

      this->lastPrim->alpha = 0.0f;
      this->lastPrim->maxAlpha = 150.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("EFFECT\\alpha_center.tga", 0, false, true, false);
    }
  }

  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 50) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 30;
    this->lastPrim->roll = 90.0f;
    this->lastPrim->widthSpeed = 1.5f;
    this->lastPrim->heightSpeed = 1.5f;
    this->lastPrim->deltaPos2.y = -7.0f;
    this->lastPrim->widthAccel = this->lastPrim->widthSpeed / 10.0f;
    this->lastPrim->heightAccel = this->lastPrim->heightSpeed / 10.0f;
    this->lastPrim->alpha = 150.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->changePoint = 15;
    this->lastPrim->changeWidthSpeed = 0.5f;
    this->lastPrim->changeWidthAccel = -0.5f / 15.0f;
    this->lastPrim->changeHeightSpeed = 0.5f;
    this->lastPrim->changeHeightAccel = -0.5f / 15.0f;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_liner.tga", 0, false, true, false);
  }
}



// OFFSET: 0x00C59610
// FUNCTION: fn_20213
void CRagEffect::SakuraFireArrow() {
  auto stored = [&]() -> CEffectPrim* { return this->lastPrim; };
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt >= 12 && this->stateCnt <= 15) {
    char waveName[52];
    std::sprintf(waveName, "effect\\EF_FireArrow%d.wav", ClampedRandom(3) + 1);
    PlayEffectWaveAt<63>(*this, waveName, 0.0f);
  }

  if (this->stateCnt >= 20) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_KOUENKA, vector3d{0.0f, 0.0f, 0.0f});
  stored()->duration = this->duration;
  stored()->slots[0].life = 1;
  stored()->slots[0].maxHeight = static_cast<float>(ClampedRandom(3) + 2) * 0.15f;
  stored()->size = static_cast<float>(ClampedRandom(6) + 22) / 70.0f;
  stored()->slots[0].vecBPre.y = this->placement.position.y;
  const std::int16_t angle = static_cast<std::int16_t>(ClampedRandom(360));
  stored()->slots[0].vecBPre.x = g_cosTable[angle] * 8.0f + this->placement.position.x;
  stored()->slots[0].vecBPre.z = g_sinTable[angle] * 8.0f + this->placement.position.z;
  stored()->slots[0].height[0] = static_cast<float>(ClampedRandom(360));
  stored()->slots[0].height[1] = static_cast<float>(ClampedRandom(360));
  stored()->slots[0].height[2] = static_cast<float>(ClampedRandom(360));
  stored()->slots[0].height[3] = static_cast<float>(ClampedRandom(360));
  stored()->slots[1].life = 0;
  stored()->slots[2].life = 0;
  stored()->slots[3].life = 0;
  stored()->alpha = 250.0f;
  stored()->SetSpriteName("이팩트\\sakura01.spr");
  stored()->SetActionName("이팩트\\sakura01.act");
  stored()->SetAction(ClampedRandom(3), 36, 0);
  stored()->InitSegment();
}

// OFFSET: 0x00C6D890
// FUNCTION: fn_20300
void CRagEffect::BeginSpellSwirl(int, const char*, char alpha) {
  char name[64];

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  g_soundMgr->PlayWave(
    "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f, this->placement.position.z - player->placement.position.z,
    250, 40, 1.0f, 0
  );

  if (this->duration < 120) {
    this->duration = 120;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_WAVE_HEIGHTS, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;

  if (alpha == 10) {
    this->lastPrim->totalTexture = 4;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    for (int index = 0; index < 4; ++index) {
      std::sprintf(name, "effect\\YBfire_%02d.bmp", index + 1);
      this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
    }
  } else {
    this->lastPrim->totalTexture = 27;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    for (int index = 0; index < 27; ++index) {
      std::sprintf(name, "effect\\W_bubble%02d.tga", index + 1);
      this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
    }
  }

  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 23.0f;
  this->lastPrim->slots[0].rotStart = 180;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 4.3f;
  this->lastPrim->slots[0].riseAngle = 75;
  int slot1 = 1;
  this->lastPrim->slots[slot1].life = 1;
  this->lastPrim->slots[slot1].process = 0;
  this->lastPrim->slots[slot1].fullDisplayAngle = 360;
  this->lastPrim->slots[slot1].maxHeight = 23.0f;
  this->lastPrim->slots[slot1].rotStart = 270;
  this->lastPrim->slots[slot1].alphaB = 0;
  this->lastPrim->slots[slot1].distance = 4.3f;
  this->lastPrim->slots[slot1].riseAngle = 63;
  int slot2 = 2;
  this->lastPrim->slots[slot2].life = 1;
  this->lastPrim->slots[slot2].process = 0;
  this->lastPrim->slots[slot2].fullDisplayAngle = 360;
  this->lastPrim->slots[slot2].maxHeight = 23.0f;
  this->lastPrim->slots[slot2].rotStart = 0;
  this->lastPrim->slots[slot2].alphaB = 0;
  this->lastPrim->slots[slot2].distance = 4.3f;
  this->lastPrim->slots[slot2].riseAngle = 52;
  int slot3 = 3;
  this->lastPrim->slots[slot3].life = 1;
  this->lastPrim->slots[slot3].process = 0;
  this->lastPrim->slots[slot3].fullDisplayAngle = 360;
  this->lastPrim->slots[slot3].maxHeight = 23.0f;
  this->lastPrim->slots[slot3].rotStart = 90;
  this->lastPrim->slots[slot3].alphaB = 0;
  this->lastPrim->slots[slot3].distance = 4.3f;
  this->lastPrim->slots[slot3].riseAngle = 40;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].alphaT = alpha;
    this->lastPrim->slots[index].vecBNow.y = 0.0f;

    for (int step = 0; step < 21; ++step) {
      this->lastPrim->slots[index].height[step] = 0.0f;
      this->lastPrim->slots[index].flag1[step] = 0;
    }
  }
}

// OFFSET: 0x00C6DDC0
// FUNCTION: fn_20301
void CRagEffect::SevereRainstormCylinder(int, const char*, char alpha, float distance) {
  char name[128];

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  g_soundMgr->PlayWave(
    "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f, this->placement.position.z - player->placement.position.z,
    250, 40, 1.0f, 0
  );

  if (this->duration < 120) {
    this->duration = 120;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_WAVE_HEIGHTS_SLOW, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 9;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  for (int index = 0; index < 9; ++index) {
    std::sprintf(name, "effect\\new_severerainstorm\\new_severerainstorm_cylinder\\music_%02d.tga", index + 1);
    this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
  }

  this->lastPrim->size = 0.0f;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 120;
  this->lastPrim->slots[0].maxHeight = 20.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = distance;
  this->lastPrim->slots[0].riseAngle = 60;

  int slot1 = 1;
  this->lastPrim->slots[slot1].life = 1;
  this->lastPrim->slots[slot1].process = 0;
  this->lastPrim->slots[slot1].fullDisplayAngle = 120;
  this->lastPrim->slots[slot1].maxHeight = 20.0f;
  this->lastPrim->slots[slot1].rotStart = 90;
  this->lastPrim->slots[slot1].alphaB = 0;
  this->lastPrim->slots[slot1].distance = distance;
  this->lastPrim->slots[slot1].riseAngle = 55;

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 120;
  this->lastPrim->slots[2].maxHeight = 20.0f;
  this->lastPrim->slots[2].rotStart = 180;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].distance = distance;
  this->lastPrim->slots[2].riseAngle = 65;

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 120;
  this->lastPrim->slots[3].maxHeight = 20.0f;
  this->lastPrim->slots[3].rotStart = 270;
  this->lastPrim->slots[3].alphaB = 0;
  this->lastPrim->slots[3].distance = distance;
  this->lastPrim->slots[3].riseAngle = 70;

  for (int slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].alphaT = alpha;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;

    int slotIndex0 = slot;
    for (int index = 0; index < 21; ++index) {
      this->lastPrim->slots[slotIndex0].height[index] = 0.0f;
      this->lastPrim->slots[slotIndex0].flag1[index] = 0;
    }
  }
}


// OFFSET: 0x00C1E4A0
// FUNCTION: fn_20078
bool CRagEffect::ProcessEZ2STRRaised() {
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1E530
// FUNCTION: fn_20079
void CRagEffect::LockOnMarker() {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->pattern |= 0x800u;
    this->lastPrim->longitude = 0.0f;
    this->lastPrim->longSpeed = 4.5f;
    this->lastPrim->roll = 90.0f;
    this->lastPrim->changeWidthAccel = 0.0f;
    this->lastPrim->changeHeightAccel = 0.0f;
    this->lastPrim->widthSize = 30.0f;
    this->lastPrim->heightSize = 30.0f;
    this->lastPrim->widthSpeed = -1.0f;
    this->lastPrim->heightSpeed = -1.0f;
    this->lastPrim->changePoint = 20;
    this->lastPrim->changeWidthSpeed = 0.0f;
    this->lastPrim->changeHeightSpeed = 0.0f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->RGBCycleDelay = 20;
    this->lastPrim->red = 250;
    this->lastPrim->blue = 150;
    this->lastPrim->blueSpeed = -15;
    this->lastPrim->green = 150;
    this->lastPrim->greenSpeed = -15;
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\LockOn128.tga", 0, false, true, false);

    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->pattern |= 0x800u;
    this->lastPrim->longitude = 45.0f;
    this->lastPrim->longSpeed = 4.5f;
    this->lastPrim->roll = 90.0f;
    this->lastPrim->widthSize = 30.0f;
    this->lastPrim->heightSize = 30.0f;
    this->lastPrim->widthSpeed = -1.0f;
    this->lastPrim->heightSpeed = -1.0f;
    this->lastPrim->changePoint = 20;
    this->lastPrim->changeWidthSpeed = 0.0f;
    this->lastPrim->changeHeightSpeed = 0.0f;
    this->lastPrim->changeWidthAccel = 0.0f;
    this->lastPrim->changeHeightAccel = 0.0f;
    this->lastPrim->RGBCycleDelay = 20;
    this->lastPrim->red = 250;
    this->lastPrim->blue = 150;
    this->lastPrim->blueSpeed = -15;
    this->lastPrim->green = 150;
    this->lastPrim->greenSpeed = -15;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\LockOn128.tga", 0, false, true, false);
  }

  this->placement.position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z) - 2.0f;
}

// OFFSET: 0x00C1EC30
// FUNCTION: fn_20080
void CRagEffect::MagnumBreak() {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<64>(*this, "effect\\EF_MagnumBreak.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->renderFlag |= 0x200u;
  this->lastPrim->latitude = 90.0f;
  this->lastPrim->radiusSpeed = 1.75f;
  CEffectPrim& inner = *this->lastPrim;
  inner.radiusAccel = -(inner.radiusSpeed / inner.duration) * 0.5f;
  this->lastPrim->innerSize = 12.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
  this->lastPrim->InitSegment();
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);

  this->lastPrim = this->LaunchEffectPrim(PP_3DSPHERE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->radiusSpeed = 1.15f;
  CEffectPrim& blast = *this->lastPrim;
  blast.radiusAccel = -(blast.radiusSpeed / blast.duration) * 0.5f;
  this->lastPrim->longSpeed = 3.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\대폭발.tga", 0, false, true, false);

  this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 30;
  this->lastPrim->renderFlag |= 0x200u;
  this->lastPrim->latitude = 90.0f;
  this->lastPrim->radiusSpeed = 1.75f;
  CEffectPrim& outer = *this->lastPrim;
  outer.radiusAccel = -(outer.radiusSpeed / outer.duration) * 0.5f;
  this->lastPrim->innerSize = 12.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
  this->lastPrim->InitSegment();
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);
}

// OFFSET: 0x00C1F130
// FUNCTION: fn_20081
void CRagEffect::SpawnBlurAfterimage() {
  if (HasTint(*this->parent)) {
    SetBlendedTint(*this->parent, *this->parent, this->placement.position);
    if (this->stateCnt == 9998) {
      this->stateCnt = 0;
    } else if (this->stateCnt % 5 != 0) {
      return;
    }

    CRenderObject* blur = new CBlurPC(static_cast<CPc*>(this->parent));
    SetBlendedTint(*blur, *this->parent, this->placement.position);
    WorldObjects<2>().push_back(blur);
    return;
  }

  this->parent->SetColor(
    -1, static_cast<int>(this->placement.position.x), static_cast<int>(this->placement.position.y), static_cast<int>(this->placement.position.z)
  );
  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  }

  if (this->placement.position.x == -1.0f) {
    const int value = std::rand() % 14 <= 0 ? 250 : 200;
    this->parent->SetColor(-1, 250, value, value);
  } else if (this->placement.position.x == -2.0f) {
    this->parent->SetColor(-1, 250, 250, 200);
  } else {
    CBlurPC* blur;
    if (this->duration == 30) {
      blur = new CBlurPC(static_cast<CPc*>(this->parent));
    } else {
      if (this->stateCnt % 5 != 0) {
        return;
      }

      const std::uint32_t action = this->parent->render.state;
      if (action == 0 || action == 10 || action == 6 || action == 11 || action == 13) {
        return;
      }

      blur = new CBlurPC(static_cast<CPc*>(this->parent));
    }

    blur->SendMsg(this, 0, static_cast<int>(this->placement.position.x), static_cast<int>(this->placement.position.y), static_cast<int>(this->placement.position.z), 0, 0, 0);
    WorldObjects<3>().push_back(blur);
  }
}

// OFFSET: 0x00C1F430
// FUNCTION: fn_20082
void CRagEffect::SpawnHallucinationOnce() {
  if (HasTint(*this->parent)) {
    SetBlendedTint(*this->parent, *this->parent, this->placement.position);
    if (this->stateCnt == 9998) {
      this->stateCnt = 0;
    } else if (this->stateCnt != 0) {
      return;
    }

    CRenderObject* hallu = new CHalluPC(static_cast<CPc*>(this->parent));
    SetBlendedTint(*hallu, *this->parent, this->placement.position);
    WorldObjects<4>().push_back(hallu);
    return;
  }

  this->parent->SetColor(
    -1, static_cast<int>(this->placement.position.x), static_cast<int>(this->placement.position.y), static_cast<int>(this->placement.position.z)
  );
  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  } else if (this->stateCnt != 0) {
    return;
  }

  CHalluPC* hallu = new CHalluPC(static_cast<CPc*>(this->parent));
  hallu->SendMsg(this, 0, static_cast<int>(this->placement.position.x), static_cast<int>(this->placement.position.y), static_cast<int>(this->placement.position.z), 0, 0, 0);
  CRenderObject* object = hallu;
  WorldObjects<5>().push_back(object);
}

// OFFSET: 0x00C1F660
// FUNCTION: fn_20083
void CRagEffect::SpawnHallucinationTrail() {
  if (HasTint(*this->parent)) {
    SetBlendedTint(*this->parent, *this->parent, this->placement.position);
    if (this->stateCnt == 9998) {
      this->stateCnt = 0;
    } else if (this->stateCnt % 5 != 0) {
      return;
    }

    CRenderObject* hallu = new CHalluPC2(static_cast<CPc*>(this->parent));
    SetBlendedTint(*hallu, *this->parent, this->placement.position);
    WorldObjects<6>().push_back(hallu);
    return;
  }

  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  }

  CHalluPC2* hallu;
  if (this->duration == 30) {
    hallu = new CHalluPC2(static_cast<CPc*>(this->parent));
  } else {
    if (this->stateCnt % 5 != 0) {
      return;
    }

    hallu = new CHalluPC2(static_cast<CPc*>(this->parent));
  }

  WorldObjects<7>().push_back(hallu);
}

// OFFSET: 0x00C1F870
// FUNCTION: fn_20084
void CRagEffect::SpawnActorHallucination() {
  if (HasTint(*this->parent)) {
    this->parent->SetColor(
      -1, static_cast<int>(this->parent->render.targetTintChannels.red + this->placement.position.x) >> 1,
      static_cast<int>(this->parent->render.targetTintChannels.green + this->placement.position.y) >> 1,
      static_cast<int>(this->parent->render.targetTintChannels.blue + this->placement.position.z) >> 1
    );
    if (this->stateCnt == 9998) {
      this->stateCnt = 0;
    } else if (this->stateCnt % 20 != 0) {
      return;
    }

    if (!g_session.IsPlayerJob(static_cast<CGameActor*>(this->parent)->GetEffectiveJob(-1))) {
      CRenderObject* hallu = new CHalluNPC(static_cast<CGameActor*>(this->parent));
      hallu->SetColor(
        -1, static_cast<int>(this->parent->render.targetTintChannels.red + this->placement.position.x) >> 1,
        static_cast<int>(this->parent->render.targetTintChannels.green + this->placement.position.y) >> 1,
        static_cast<int>(this->parent->render.targetTintChannels.blue + this->placement.position.z) >> 1
      );
      WorldObjects<8>().push_back(hallu);
    } else {
      CRenderObject* hallu = new CHalluPC(static_cast<CPc*>(this->parent));
      hallu->SetColor(
        -1, static_cast<int>(this->parent->render.targetTintChannels.red + this->placement.position.x) >> 1,
        static_cast<int>(this->parent->render.targetTintChannels.green + this->placement.position.y) >> 1,
        static_cast<int>(this->parent->render.targetTintChannels.blue + this->placement.position.z) >> 1
      );
      WorldObjects<9>().push_back(hallu);
    }
    return;
  }

  this->parent->SetColor(
    -1, static_cast<int>(this->placement.position.x), static_cast<int>(this->placement.position.y), static_cast<int>(this->placement.position.z)
  );
  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  }

  if (this->duration != 41 && this->stateCnt % 20 != 0) {
    return;
  }

  if (!g_session.IsPlayerJob(static_cast<CGameActor*>(this->parent)->GetEffectiveJob(-1))) {
    CRenderObject* hallu = new CHalluNPC(static_cast<CGameActor*>(this->parent));
    hallu->SendMsg(this, 0, static_cast<int>(this->placement.position.x), static_cast<int>(this->placement.position.y), static_cast<int>(this->placement.position.z), 0, 0, 0);
    WorldObjects<10>().push_back(hallu);
  } else {
    CRenderObject* hallu = new CHalluPC(static_cast<CPc*>(this->parent));
    hallu->SendMsg(this, 0, static_cast<int>(this->placement.position.x), static_cast<int>(this->placement.position.y), static_cast<int>(this->placement.position.z), 0, 0, 0);
    WorldObjects<11>().push_back(hallu);
  }
}

// OFFSET: 0x00C1FE80
// FUNCTION: fn_20085
void CRagEffect::NapalmFragments() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  const RagEffectFaceVertex vertex = ProjectFaceVertex(view, this->parent->placement.position);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt >= 15 || this->stateCnt < this->stateCnt % 5) {
    return;
  }

  if (this->stateCnt == 0) {
    PlayEffectWaveAt<65>(*this, "effect\\EF_NapalmBeat.wav", 0.0f);
  }

  this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 30;
  const int distance = ClampedRandomAtZero(50) + 10;
  const float radius = static_cast<float>(distance);
  const float angle = static_cast<float>(ClampedRandomAtZero(360));
  this->lastPrim->deltaPos2.x = ClientSine(static_cast<int>(angle)) * radius;
  this->lastPrim->deltaPos2.y = ClientCosine(static_cast<int>(angle)) * -static_cast<float>(distance);
  this->lastPrim->deltaPos2.y -= 20.0f;
  const float size = static_cast<float>(ClampedRandomAtZero(40) + 20);
  this->lastPrim->heightSize = size;
  this->lastPrim->widthSize = size;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
  CEffectPrim& fade = *this->lastPrim;
  fade.fadeOutCnt = fade.duration - fade.duration / 3;
  this->lastPrim->repeatAnim = 0;
  this->lastPrim->animSpeed = 2;
  this->lastPrim->totalTexture = 8;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  for (int index = 0; index < this->lastPrim->totalTexture; ++index) {
    char name[128];
    std::sprintf(name, "effect\\폭발%d.TGA", index + 1);
    this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
  }
  this->lastPrim->slots[0].life = 0;
}

// OFFSET: 0x00C20240
// FUNCTION: fn_20086
bool CRagEffect::OnProcess2() {
  switch (this->type) {
  case EF_DEMONSTRATION:
    this->Demonstration();
    break;
  case EF_TELEPORTATION2:
    this->TeleportRings("effect\\Magic_Violet.tga", 0);
    break;
  case EF_PHARMACY_OK:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave("effect\\p_success.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_PHARMACY_FAIL:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave("effect\\p_failed.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_WATERFALL:
    this->Waterfall("", 0, 0, 0);
    for (int index = 0; index < 40; ++index) {
      this->FrostScatter(0, 0);
    }
    break;
  case EF_WATERFALL_90:
    this->Waterfall("", 1, 0, 0);
    for (int index = 0; index < 40; ++index) {
      this->FrostScatter(1, 0);
    }
    break;
  case EF_WATERFALL_SMALL:
    this->Waterfall("", 0, 1, 0);
    for (int index = 0; index < 20; ++index) {
      this->FrostScatter(0, 1);
    }
    break;
  case EF_WATERFALL_SMALL_90:
    this->Waterfall("", 1, 1, 0);
    for (int index = 0; index < 20; ++index) {
      this->FrostScatter(1, 1);
    }
    break;
  case EF_WATERFALL_T2:
    this->Waterfall("", 0, 0, 1);
    for (int index = 0; index < 40; ++index) {
      this->FrostScatter(0, 0);
    }
    break;
  case EF_WATERFALL_T2_90:
    this->Waterfall("", 1, 0, 1);
    for (int index = 0; index < 40; ++index) {
      this->FrostScatter(1, 0);
    }
    break;
  case EF_WATERFALL_SMALL_T2:
    this->Waterfall("", 0, 1, 1);
    for (int index = 0; index < 20; ++index) {
      this->FrostScatter(0, 1);
    }
    break;
  case EF_WATERFALL_SMALL_T2_90:
    this->Waterfall("", 1, 1, 1);
    for (int index = 0; index < 20; ++index) {
      this->FrostScatter(1, 1);
    }
    break;
  case EF_FORESTLIGHT:
    this->ForestLight("effect\\cloud11.tga", 0);
    break;
  case EF_FORESTLIGHT2:
    this->ForestLight("effect\\cloud11.tga", 1);
    break;
  case EF_FORESTLIGHT3:
    this->ForestLight("effect\\cloud11.tga", 2);
    break;
  case EF_FORESTLIGHT4:
    this->ForestLight("effect\\cloud11.tga", 10);
    break;
  case EF_THROWITEM3:
    this->ThrowItem("유저인터페이스\\item\\돌.bmp", 2);
    break;
  case EF_FIRSTAID:
    this->FirstAid();
    break;
  case EF_SPRINKLESAND:
    for (int index = 0; index < 20; ++index) {
      this->ThunderSparks();
    }
    break;
  case EF_LOUD:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave("effect\\고성방가.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_HEAL:
    this->HealBurst("effect\\alpha_down.tga", 0);
    break;
  case EF_HEAL2:
    this->HealRingSparkle("effect\\ring_white.tga", 0);
    break;
  case EF_EXIT2:
    this->TeleportSpiral("effect\\ring_purple.tga");
    break;
  case EF_GLASSWALL2:
    if (!this->GlassWallRising("effect\\alpha_down.tga")) {
      return false;
    }
    break;
  case EF_READYPORTAL2:
    this->BlueRingWave();
    break;
  case EF_PORTAL2:
    this->VioletRingCloud(0);
    break;
  case EF_BOTTOM_MAG:
    this->TexturedPulseKind("effect\\ring_red.tga", 0);
    break;
  case EF_BOTTOM_SANC:
    this->TexturedPulseKind("effect\\alpha_down.tga", 1);
    break;
  case EF_HEAL3:
    this->HealBurst("effect\\alpha_down.tga", 1);
    break;
  case EF_WARPZONE2:
    this->AlphaDownRipples("effect\\ring_blue.tga", 0);
    break;
  case EF_HEAL4:
    this->HealRingSparkle("effect\\ring_white.tga", 1);
    break;
  case EF_FOOT:
    this->TexturedRise("effect\\foot_l_b.tga", 0);
    break;
  case EF_FOOT2:
    this->TexturedRise("effect\\foot_r_b.tga", 0);
    break;
  case EF_BEGINASURA:
    this->BeginAsura(0);
    break;
  case EF_TRIPLEATTACK:
    this->CloudDrift();
    break;
  case EF_HITLINE:
    this->WhiteSparks(0);
    break;
  case EF_HPTIME:
    this->TexturedRisingOrbs("effect\\white02.bmp", 0);
    break;
  case EF_SPTIME:
    this->TexturedRisingOrbs("effect\\white02.bmp", 1);
    break;
  case EF_MAPLE:
    this->Maple();
    break;
  case EF_BLIND:
    this->BLIND(0);
    break;
  case EF_POISON:
    this->POISON(0);
    break;
  case EF_GUARD:
    this->KyrieGuard("effect\\guardK.tga", 0);
    break;
  case EF_JOBLVUP50:
    this->JobLvUp50(0);
    this->JobLvUp50(45);
    break;
  case EF_ANGEL2:
    this->SuperAngel(0);
    this->SuperAngel(1);
    this->SuperAngel(2);
    this->SuperAngel(3);
    break;
  case EF_MAGNUM2:
    this->Magnum2("effect\\ring_yellow.tga");
    break;
  case EF_CALLZONE:
    this->CALLZONE("effect\\white02.bmp");
    break;
  case EF_PORTAL3:
    this->VioletRingCloud(3);
    break;
  case EF_COUPLECASTING:
    this->TexturedSpellRings("effect\\ring_red.tga");
    break;
  case EF_HEARTCASTING:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<66>(*this, "effect\\EF_BeginSpell.wav", 0.0f);

      const float cell = 0.27f;
      this->RingRedPulse("effect\\ring_red.tga", 0 * cell, 37 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -13 * cell, 44 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -29 * cell, 48 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -46 * cell, 42 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -56 * cell, 26 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -57 * cell, 6 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -51 * cell, -12 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -40 * cell, -26 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -25 * cell, -38 * cell);
      this->RingRedPulse("effect\\ring_red.tga", -10 * cell, -47 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 0 * cell, -60 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 11 * cell, -47 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 26 * cell, -38 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 41 * cell, -26 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 52 * cell, -12 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 58 * cell, 6 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 57 * cell, 26 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 47 * cell, 42 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 30 * cell, 48 * cell);
      this->RingRedPulse("effect\\ring_red.tga", 14 * cell, 44 * cell);
    }
    break;
  case EF_ENTRY2:
    this->PortalRings();
    break;
  case EF_SAINTWING:
    this->TexturedPair("effect\\wing003.bmp");
    break;
  case EF_SPHEREWIND:
    for (int angle = 0; angle < 45; angle += 9) {
      this->FeatherRing("effect\\blue_ivy.bmp", static_cast<std::int16_t>(angle), 0);
    }
    break;
  case EF_COLORPAPER:
    for (int index = 0; index < 50; ++index) {
      this->WeddingBurst("effect\\white02.bmp", 0);
    }
    break;
  case EF_LIGHTSPHERE:
    this->TexturedAura("effect\\thunder_center.bmp", 0);
    for (int index = 0; index < 80; ++index) {
      this->TexturedSparkle("effect\\white02.bmp");
    }
    break;
  case EF_GHOST:
    this->Ghost(0);
    break;
  case EF_BAT:
    this->Ghost(1);
    break;
  case EF_BAT2:
    this->Ghost(2);
    break;
  case EF_SOULBREAKER:
    if (this->stateCnt == 20) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<67>(*this, "effect\\기공포.wav", 0.0f);
    }
    if (this->stateCnt >= 0 && this->stateCnt <= 10) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      this->parent->SetColor(-1, 255, 0, 255);
    }
    this->SonicWave(0);
    break;
  case EF_LEVEL99_4:
    this->FreezingCircle(1);
    break;
  case EF_VALLENTINE:
    this->Vallentine(0);
    break;
  case EF_VALLENTINE2:
    this->Vallentine(1);
    break;
  case EF_PRESSURE:
    if (this->stateCnt == 3) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<68>(*this, "effect\\프레셔.wav", 0.0f);
    }
    this->TexturedRain("effect\\cross_old.bmp", 0);
    this->TexturedLevelRing("effect\\explosive_1_128.bmp", -28, 0);
    break;
  case EF_BASH3D:
    if (this->stateCnt == 22) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<69>(*this, "effect\\세크리파이스.wav", 0.0f);
    }
    for (int phase = 0; phase < 5; ++phase) {
      this->TexturedQuadSpin("effect\\alpha_center.tga", static_cast<char>(phase), 0);
    }
    if (this->stateCnt >= 20 && this->stateCnt <= 40) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 200, 200);
    }
    break;
  case EF_POKJUK_SOUND:
    this->Fireworks();
    break;
  case EF_AURABLADE:
    this->WhiteYellowRings();
    break;
  case EF_REDBODY:
    if ((this->parent->render.flags & 1) == 0) {
      this->parent->render.flags += 1;
    }
    this->parent->SetColor(-1, 255, 100, 100);
    break;
  case EF_LKCONCENTRATION:
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<70>(*this, "effect\\knight_twohandquicken.wav", 0.0f);
    }
    this->parent->SetColor(-1, 255, 255, 160);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_BOTTOM_GOSPEL:
    this->Bottom_Music("effect\\cross_old.bmp", 9);
    break;
  case EF_ANGEL:
  case EF_DEVIL:
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_DRAGONSMOKE:
    this->DragonSmoke();
    break;
  case EF_CHEMICALPROTECTION:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<71>(*this, "apocalips_attack.wav", 0.0f);
    }
    this->ShockwaveRing(30);
    this->ShockwaveRing(60);
    break;
  case EF_CHEMICAL2:
    this->SlashFan(0);
    this->SlashFan(1);
    if (this->stateCnt == 44) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<72>(*this, "effect\\연주붕격.wav", 0.0f);
    }
    if (this->stateCnt >= 20 && this->stateCnt <= 120) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 255, 150);
    }
    break;
  }

  return true;
}

// OFFSET: 0x00C35160
// FUNCTION: fn_20089
__declspec(safebuffers) void CRagEffect::StoneCurseRing() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<73>(*this, "effect\\black_overthrust.wav", 0.0f);
  }

  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt != 0) {
    return;
  }

  this->duration = 9999;
  PlayEffectWaveAt<74>(*this, "effect\\EF_StoneCurse.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_2DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;
  this->lastPrim->deltaPos2.y = -20.0f;
  this->lastPrim->arcAngle = 10.0f;
  this->lastPrim->innerSize = 10.0f;
  this->lastPrim->radiusSpeed = 7.0f;
  CEffectPrim& ring = *this->lastPrim;
  const float slowdown = -(ring.radiusSpeed / (ring.duration + 40));
  ring.radiusAccel = slowdown + slowdown;
  this->lastPrim->fadeOutCnt = 0;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_center.tga", 0, false, true, false);
}

// OFFSET: 0x00C49300
// FUNCTION: fn_20166
void CRagEffect::SkyCloud(char kind) {
  this->placement.position = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CLOUD, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= 1u;
  this->lastPrim->renderFlag |= 5u;
  this->lastPrim->duration = this->duration;

  if (kind == 3) {
    this->lastPrim->totalTexture = 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    const char pick = static_cast<char>(ClampedRandomAtZero(3));

    if (pick == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\fog1.tga", 0, false, true, false);
    } else if (pick == 1) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\fog2.tga", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\fog3.tga", 0, false, true, false);
    }
  } else if (kind == 9 || kind == 15) {
    this->lastPrim->totalTexture = 6;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\star01.bmp", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\star02.bmp", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\star03.bmp", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\star04.bmp", 0, false, true, false);
    this->lastPrim->textures[4] = g_texMgr.Load("effect\\star05.bmp", 0, false, true, false);
    this->lastPrim->textures[5] = g_texMgr.Load("effect\\star06.bmp", 0, false, true, false);
  } else {
    this->lastPrim->totalTexture = 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    const char pick = static_cast<char>(ClampedRandomAtZero(3));

    if (pick == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud4.tga", 0, false, true, false);
    } else if (pick == 1) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud1.tga", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud2.tga", 0, false, true, false);
    }
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].height[7] = static_cast<float>(kind);
    this->lastPrim->slots[index].fullDisplayAngle = 45;

    if (kind == 0) {
      this->lastPrim->slots[index].height[6] = -152.0f;

      if (this->placement.position.y > this->lastPrim->slots[index].height[6]) {
        this->lastPrim->slots[index].process = 300;
      }
    }

    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(200) + 300);

    if (kind == 0) {
      this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandomAtZero(10)) - 125.0f;
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(300) - 150);
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(300) - 150);
    } else if (kind == 2) {
      this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandomAtZero(10)) + 0.0f;
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(300) - 150);
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(300) - 150);
    } else if (kind == 3) {
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(300) - 150);
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(300) - 150);
      const C3dAttr* terrain = g_modeMgr.GetGameMode()->scene->terrain;
      this->lastPrim->slots[index].vecBNow.y = terrain->Height(
                                                             this->lastPrim->slots[index].vecBNow.x + this->placement.position.x,
                                                             this->lastPrim->slots[index].vecBNow.z + this->placement.position.z
                                                           ) -
                                                           20.0f - static_cast<float>(ClampedRandomAtZero(5));
    } else if (kind == 5) {
      this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandomAtZero(10)) + 20.0f;
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(300) - 150);
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(300) - 150);
    } else if (kind == 9 || kind == 15) {
      this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandomAtZero(10)) + 80.0f;
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(200) + 25);
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(200) + 25);

      if (GetMapName(g_modeMgr.GetGameMode()) == "ecl_fild01.rsw") {
        this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(400) + 25);
        this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(400) + 25);
      }

      if (ClampedRandomAtZero(2) == 0) {
        this->lastPrim->slots[index].vecBNow.x *= -1.0f;
      }

      if (ClampedRandomAtZero(2) == 0) {
        this->lastPrim->slots[index].vecBNow.z *= -1.0f;
      }
    } else {
      this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandomAtZero(10)) + 40.0f;
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(200) + 25);

      if (ClampedRandomAtZero(2) == 0) {
        this->lastPrim->slots[index].vecBNow.x *= -1.0f;
      }

      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(200) + 25);

      if (ClampedRandomAtZero(2) == 0) {
        this->lastPrim->slots[index].vecBNow.z *= -1.0f;
      }
    }

    this->lastPrim->slots[index].vecBNow.x += this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z += this->placement.position.z;
    this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].height[3] = static_cast<float>(ClampedRandomAtZero(360));

    if (kind == 3) {
      this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(10)) + 35.0f;
    } else {
      this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(20)) + 30.0f;
    }

    this->lastPrim->slots[index].height[8] = static_cast<float>(ClampedRandomAtZero(360));

    if (kind == 3) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PEACH;
    } else if (kind == 5) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_DARK_RED;
    } else if (kind == 7) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_BLACK;
    } else if (kind == 8) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_RED;
    } else if (kind == 9) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_ANIMATED_WHITE;
    } else if (kind == 15) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_LOWERED_WHITE;
    } else if (kind == 11) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_DARK_RED;
    } else if (kind == 12) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_BLACK;
    } else if (kind == 13) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_RED;
    } else if (kind == 14) {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_INDIGO;
    } else {
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_WHITE_ALPHA_BLEND;
    }
  }
}

// OFFSET: 0x00C49E60
// FUNCTION: fn_20167
void CRagEffect::SnowDrift(char flag) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_BLADE_TRAIL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 4;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\E9_snow.tga", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\E9_snow01.tga", 0, false, true, false);
  this->lastPrim->textures[2] = g_texMgr.Load("effect\\E9_snow02.tga", 0, false, true, false);
  this->lastPrim->textures[3] = g_texMgr.Load("effect\\E9_snow03.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].distance = static_cast<float>(rand() % 21) * 0.08f + 2.5f;
    this->lastPrim->slots[index].vecBPre.y = this->placement.position.y - 12.0f;
    this->lastPrim->slots[index].flag1[2] = static_cast<char>(rand() % 4);
    this->lastPrim->slots[index].height[10] = 0.0f;
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(rand() % 360);
    this->lastPrim->slots[index].height[8] = 0.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->deltaPos = this->deltaPos;
    this->lastPrim->Get_Angle(
      this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z, &this->lastPrim->slots[index].riseAngle
    );
    this->lastPrim->slots[index].riseAngle += rand() % 41 + 160;

    if (this->lastPrim->slots[index].riseAngle >= 360) {
      this->lastPrim->slots[index].riseAngle -= 360;
    }

    this->lastPrim->slots[index].vecBNow.x = this->deltaPos.x;
    this->lastPrim->slots[index].vecBNow.z = this->deltaPos.z;
    this->lastPrim->slots[index].vecBNow.y = this->lastPrim->slots[index].vecBPre.y;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].flag1[0] = 3;
    this->lastPrim->slots[index].flag1[4] = flag;
    this->lastPrim->slots[index].flag1[5] = static_cast<char>(60 - rand() % 21);
  }
}

// OFFSET: 0x00C4E730
// FUNCTION: fn_20178
void CRagEffect::ElectricRingEarly(char kind, std::int16_t angle) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt < 0 || this->stateCnt > 3) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ELECTRIC, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\elec1.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = 0.1f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 45 + angle);
    this->lastPrim->slots[index].distance = 0.0f;
    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandom(11)) * 0.01f + 0.0f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;
    this->lastPrim->slots[index].vecBNow.y -= 5.0f;
    this->lastPrim->slots[index].vecTNow.y = 20.0f;

    for (int height = 20; height >= 1; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }

    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].alphaT = kind;
    this->lastPrim->slots[index].fullDisplayAngle = 3;
  }
}

// OFFSET: 0x00C4EAF0
// FUNCTION: fn_20179
void CRagEffect::ElectricRing(char kind, std::int16_t angle) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt < 11 || this->stateCnt > 14) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ELECTRIC, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\elec1.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = 0.1f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 45 + angle);
    this->lastPrim->slots[index].distance = 0.0f;
    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandomAtZero(11)) * 0.01f + 0.0f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;
    this->lastPrim->slots[index].vecTNow.y = 20.0f;

    for (int height = 20; height >= 1; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }

    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].alphaT = kind;
    this->lastPrim->slots[index].fullDisplayAngle = 0;
  }
}

// OFFSET: 0x00C4EEA0
// FUNCTION: fn_20180
void CRagEffect::ElectricRingLate(char kind, std::int16_t angle) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt < 20 || this->stateCnt > 23) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ELECTRIC, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\elec1.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = 0.1f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 45 + angle);
    this->lastPrim->slots[index].distance = 0.0f;
    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandomAtZero(11)) * 0.01f + 0.0f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;
    this->lastPrim->slots[index].vecTNow.y = 20.0f;

    for (int height = 20; height >= 1; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }

    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].alphaT = kind;
    this->lastPrim->slots[index].fullDisplayAngle = 0;
  }
}

// OFFSET: 0x00C58BB0
// FUNCTION: fn_20209
void CRagEffect::WhiteSparks(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt < 0 || this->stateCnt > 3) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HITLINE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = -ClampedRandomAtZero(26);
    this->lastPrim->slots[index].maxHeight = 0.1f;
    this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(ClampedRandomAtZero(51) + 125);
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(8)) + 6.0f;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;

    for (int height = 20; height >= 1; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }

    this->lastPrim->slots[index].alphaT = kind;
  }
}

// OFFSET: 0x00C67E30
// FUNCTION: fn_20282
void CRagEffect::AlphaCenterTrail() {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt > 3) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_center.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  const float deltaX = this->deltaPos.x - this->placement.position.x;
  const float deltaZ = this->deltaPos.z - this->placement.position.z;
  const float distance = SquareRoot(deltaZ * deltaZ + deltaX * deltaX);

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = -45 - ClampedRandomAtZero(20);
    this->lastPrim->Get_Angle(deltaX, deltaZ, &this->lastPrim->slots[index].rotStart);
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].vecBNow.x = (static_cast<float>(ClampedRandomAtZero(100)) * 0.08f - 4.0f) + this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z = (static_cast<float>(ClampedRandomAtZero(100)) * 0.08f - 4.0f) + this->placement.position.z;
    this->lastPrim->slots[index].vecBNow.y = this->placement.position.y;
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandomAtZero(100)) * 0.15f;
    this->lastPrim->slots[index].vecBNow.x -=
      g_cosTable[this->lastPrim->slots[index].rotStart] * this->lastPrim->slots[index].height[1];
    this->lastPrim->slots[index].vecBNow.z -=
      g_sinTable[this->lastPrim->slots[index].rotStart] * this->lastPrim->slots[index].height[1];
    this->lastPrim->slots[index].vecTNow.x = this->lastPrim->slots[index].vecBNow.x;
    this->lastPrim->slots[index].vecTNow.z = this->lastPrim->slots[index].vecBNow.z;
    this->lastPrim->slots[index].vecTNow.y = this->placement.position.y;
    this->lastPrim->slots[index].maxHeight = 0.05f;
    this->lastPrim->slots[index].height[0] = static_cast<float>(ClampedRandomAtZero(100)) * 0.04f + 8.0f;
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(100)) * 0.6f + distance;
    this->lastPrim->slots[index].height[4] = 2.0f;
  }
}

// OFFSET: 0x00C6B3E0
// FUNCTION: fn_20293
void CRagEffect::Waterfall(const char* name, char flag, char tall, char variant) {
  if (this->stateCnt == 0) {
    this->placement.position = this->parent->placement.position;
    this->lastPrim = this->LaunchEffectPrim(PP_WATERFALL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    if (variant == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\waterfall11.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\waterfall12.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\waterfall13.tga", 0, false, true, false);
    } else if (variant == 1) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\waterfall31.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\waterfall32.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\waterfall33.tga", 0, false, true, false);
    }

    int index;
    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = 0;
      this->lastPrim->slots[index].alphaB = 80;
      this->lastPrim->slots[index].flag1[0] = flag;

      if (tall == 0) {
        this->lastPrim->slots[index].distance = static_cast<float>(36 + index);
      } else if (tall == 1) {
        this->lastPrim->slots[index].distance = static_cast<float>(18 + index);
      }

      this->lastPrim->slots[index].flag1[2] = static_cast<char>(this->param[0]);

      int slot = index;
      for (int height = 0; height < 20; ++height) {
        this->lastPrim->slots[slot].height[height] = static_cast<float>(height * 40);
      }

      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(index) * 1.0f - 1.0f;
      this->lastPrim->slots[index].maxHeight = static_cast<float>(80 - index * 13);
      this->lastPrim->slots[index].flag1[1] = 0;
    }
  }
}

// OFFSET: 0x00C16620
// FUNCTION: fn_20057
bool CRagEffect::GlassWall() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<75>(*this, "effect\\EF_GlassWall.wav", 0.0f);
    int angle = static_cast<int>(180.0f - this->parent->render.angle);
    matrix rotation;

    if (angle < 0) {
      angle += 360;
    }

    rotation.MakeYRotation(GetRadian(angle));
    for (int side = 1; side >= -1; side -= 2) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = this->duration;
      this->lastPrim->pattern = 40;
      this->lastPrim->type = 50;
      TransformVector(this->lastPrim->deltaPos2, vector3d{0.0f, 0.0f, 2.6f * static_cast<float>(side)}, rotation.values);
      this->lastPrim->longitude = static_cast<float>(angle + 90);
      this->lastPrim->widthSize = 3.0f;
      this->lastPrim->heightSize = 40.0f;
      this->lastPrim->heightSpeed = 0.25f;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->maxAlpha = 180.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - 6;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
      this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = this->duration;
      this->lastPrim->pattern = 40;
      this->lastPrim->type = 50;
      MatrixMult(this->lastPrim->deltaPos2, vector3d{3.0f * static_cast<float>(side), 0.0f, 0.0f}, rotation.values);
      this->lastPrim->longitude = static_cast<float>(angle);
      this->lastPrim->widthSize = 2.6f;
      this->lastPrim->heightSize = 40.0f;
      this->lastPrim->heightSpeed = 0.25f;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->maxAlpha = 180.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - 6;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
    }
  }

  this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
  if (this->stateCnt == this->duration) {
    return false;
  }
  return true;
}

// OFFSET: 0x00C36110
// FUNCTION: fn_20091
void CRagEffect::Portal() {
  if (this->stateCnt == 0) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->arcAngle = 36.0f;
    this->lastPrim->outerSize = 3.5f;
    this->lastPrim->innerSize = 3.5f;
    this->lastPrim->longSpeed = 4.0f;
    this->lastPrim->heightSize = 40.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 128.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 6;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->arcAngle = 36.0f;
    this->lastPrim->outerSize = 4.0f;
    this->lastPrim->innerSize = 4.0f;
    this->lastPrim->longSpeed = 5.0f;
    this->lastPrim->heightSize = 50.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 128.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 6;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }

  if (this->stateCnt % 14 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 30;
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->innerSize = 8.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->radiusSpeed = 1.0f;
    CEffectPrim& ring = *this->lastPrim;
    ring.radiusAccel = -(ring.radiusSpeed / static_cast<float>(ring.duration)) * 0.5f;
    const int duration = this->lastPrim->duration;
    this->lastPrim->fadeOutCnt = duration - duration / 2;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C40450
// FUNCTION: fn_20125
void CRagEffect::YufitelHit(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt % 20 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 10;
    this->lastPrim->pattern |= 0x40u;
    this->lastPrim->renderFlag |= 2u;
    this->lastPrim->renderFlag |= 0x200u;
    this->lastPrim->deltaPos2.y = -5.0f;
    this->lastPrim->widthSpeed = 2.5f;
    this->lastPrim->heightSpeed = 2.5f;
    this->lastPrim->changePoint = 10;
    this->lastPrim->changeWidthSpeed = 0.0f;
    this->lastPrim->changeHeightSpeed = 0.0f;
    this->lastPrim->changeWidthAccel = -this->lastPrim->changeWidthSpeed / 50.0f;
    this->lastPrim->changeHeightAccel = -this->lastPrim->changeHeightSpeed / 50.0f;
    this->lastPrim->fadeOutCnt = 1;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    if (kind == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_pang.bmp", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\pokjuk_d.bmp", 0, false, true, false);
    }
  }

  if (this->stateCnt != 10) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 300;
  this->lastPrim->pattern |= 0x40u;
  this->lastPrim->renderFlag |= 0x200u;
  this->lastPrim->renderFlag |= 2u;
  this->lastPrim->deltaPos2.y = -5.0f;
  this->lastPrim->repeatAnim = 1;
  this->lastPrim->widthSize = 7.5f;
  this->lastPrim->heightSize = 7.5f;
  this->lastPrim->animSpeed = 1;
  this->lastPrim->totalTexture = 5;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (kind == 0) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_plazma_blast_a.bmp", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\thunder_plazma_blast_b.bmp", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\thunder_ball_d.bmp", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\thunder_ball_e.bmp", 0, false, true, false);
    this->lastPrim->textures[4] = g_texMgr.Load("effect\\thunder_ball_f.bmp", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\twirl_soft.bmp", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\thunder_ball_b.bmp", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\twirl_soft.bmp", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\thunder_ball_c.bmp", 0, false, true, false);
    this->lastPrim->textures[4] = g_texMgr.Load("effect\\twirl_soft.bmp", 0, false, true, false);
  }
}


// OFFSET: 0x00C10860
// FUNCTION: fn_20035
void CRagEffect::EarthSpike(char type) {
  if (this->stateCnt != 0) {
    return;
  }

  const char* textureName = nullptr;
  if (type == 0) {
    PlayEffectWaveAt<76>(*this, "effect\\wizard_earthspike.wav", 0.0f);
    textureName = "effect\\stone.bmp";
  } else if (type == 2) {
    char waveName[52];
    std::sprintf(waveName, "effect\\EF_IceArrow%d.wav", ClampedRandom(3) + 1);
    PlayEffectWaveAt<77>(*this, waveName, 0.0f);
    textureName = "effect\\ice.tga";
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  mode->SendMsg(MM_QUAKE, CAMERA_SHAKE_SHORT, 0, 0, 0);
  float red = 1.0f;
  float green = 0.24f;
  float blue = 0.2f;
  mode->SendMsg(MM_SETQUAKEINFO, reinterpret_cast<int>(&red), reinterpret_cast<int>(&green), reinterpret_cast<int>(&blue), 0);

  this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 240;
  this->lastPrim->pattern = 1;
  this->lastPrim->pattern |= 2u;
  const int heading = ClampedRandom(360);
  rand();
  ClientSine(heading);
  ClientCosine(heading);
  this->lastPrim->deltaPos2 = {0.0f, 10.0f, 0.0f};
  this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 300) / 100.0f;
  this->lastPrim->heightSize = 18.0f;
  this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
  this->lastPrim->latitude = static_cast<float>(ClampedRandom(20) + 80);
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  CEffectPrim& center = *this->lastPrim;
  center.rotTransform = center.transform;
  this->lastPrim->speed = 1.0f;
  this->lastPrim->accel = 0.01f;
  this->lastPrim->alpha = 250.0f;
  this->lastPrim->chCnt = 15;
  this->lastPrim->changePoint = 12;
  this->lastPrim->changeSpeed = -1.2f;
  this->lastPrim->changeAccel = 0.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(textureName, 0, false, true, false);

  const vector3d origin{0.0f, 0.0f, 0.0f};
  for (int step = 60; step < 420; step += 60) {
    const int offset = step == 0 ? 0 : ClampedRandom(step);
    this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, origin);
    this->lastPrim->duration = 240;
    this->lastPrim->pattern |= 1u;
    const int angle = ClampedRandom(360);
    rand();
    const float sine = ClientSine(angle);
    const float cosine = ClientCosine(angle);
    vector3d& velocity = this->lastPrim->deltaPos2;
    velocity.y = 20.0f;
    velocity.x = sine * 3.5f;
    velocity.z = cosine * -3.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 400) / 100.0f;
    this->lastPrim->heightSize = 20.0f;
    this->lastPrim->longitude = std::min(static_cast<float>(offset + step - 60), 360.0f);
    this->lastPrim->latitude = 100.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    CEffectPrim& spike = *this->lastPrim;
    spike.rotTransform = spike.transform;
    this->lastPrim->speed = 1.5f;
    this->lastPrim->accel = 0.0f;
    this->lastPrim->alpha = 250.0f;
    this->lastPrim->chCnt = 2;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(textureName, 0, false, true, false);
  }
}

// INLINED
static void SetVector(vector3d& v, float x, float y, float z) {
  v.x = x;
  v.y = y;
  v.z = z;
}

// OFFSET: 0x00C39730
// FUNCTION: fn_20102
__declspec(safebuffers) void CRagEffect::Sightrasher() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt == 0) {
    this->parent->SendMsg(nullptr, AM_DELETE_EFFECT, EF_SIGHT, 0, 0, 0, 0, 0);
    PlayEffectWaveAt<78>(*this, "effect\\wizard_sightrasher.wav", 0.0f);
  }

  if (this->stateCnt % 5 == 0 && this->stateCnt < 20) {
    for (int i = 0; i < 8; ++i) {
      const int angle = static_cast<int>(i * -45.0f);
      const float sine = ClientSine(angle);
      const float cosine = ClientCosine(angle);
      GetRadian(angle);
      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 85 - this->stateCnt;
      this->lastPrim->pattern |= 0x400u;
      const float reach = static_cast<float>(this->stateCnt / 5) + 5.0f;
      SetVector(this->lastPrim->deltaPos2, reach * sine, static_cast<float>(this->stateCnt / 3 - 20), -reach * cosine);
      SetVector(
        this->lastPrim->speed3d, static_cast<float>(sine * 1.0), 0.0f,
        static_cast<float>(cosine * -1.0)
      );
      this->lastPrim->animSpeed = ClampedRandom(2) + 3;
      this->lastPrim->size = 2.5f - static_cast<float>(this->stateCnt) / 10.0f;
      this->lastPrim->alpha = static_cast<float>((75 - this->stateCnt) * 2);
      this->lastPrim->deltaPosAccel.x = 0.0f;
      this->lastPrim->deltaPosAccel.y = 0.0f;
      this->lastPrim->deltaPosAccel.z = 0.0f;
      this->lastPrim->changeSpeedX = static_cast<float>(sine * 0.5);
      this->lastPrim->changeSpeedY = 0.0f;
      this->lastPrim->changeSpeedZ = static_cast<float>(cosine * -0.5);
      this->lastPrim->changePoint = 35 - this->stateCnt;
      this->lastPrim->changeAccelX = -0.004f;
      this->lastPrim->changeAccelY = 0.0f;
      this->lastPrim->changeAccelZ = 0.004f;
      this->lastPrim->fadeOutCnt = 65 - this->stateCnt;
      this->lastPrim->SetSpriteName("이팩트\\Sight.spr");
      this->lastPrim->SetActionName("이팩트\\Sight.act");
      this->lastPrim->InitSegment();
    }

    for (int i = 0; i < 8; ++i) {
      const int angle = static_cast<int>(i * -45.0f);
      const float sine = ClientSine(angle);
      const float cosine = ClientCosine(angle);
      GetRadian(angle);
      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 85 - this->stateCnt;
      this->lastPrim->pattern |= 0x400u;
      const float reach = static_cast<float>(this->stateCnt / 5) + 5.0f;
      SetVector(this->lastPrim->deltaPos2, reach * sine, 0.0f, -reach * cosine);
      SetVector(
        this->lastPrim->speed3d, static_cast<float>(sine * 1.0), 0.0f,
        static_cast<float>(cosine * -1.0)
      );
      this->lastPrim->animSpeed = 3;
      this->lastPrim->size = 1.0f - static_cast<float>(this->stateCnt) / 30.0f;
      this->lastPrim->alpha = static_cast<float>((75 - this->stateCnt) * 2);
      this->lastPrim->changeSpeedX = static_cast<float>(sine * 0.5);
      this->lastPrim->changeSpeedZ = static_cast<float>(cosine * -0.5);
      this->lastPrim->changePoint = 35 - this->stateCnt;
      this->lastPrim->changeAccelX = -0.004f;
      this->lastPrim->changeAccelZ = 0.004f;
      this->lastPrim->fadeOutCnt = 65 - this->stateCnt;
      this->lastPrim->SetSpriteName("Shadow.spr");
      this->lastPrim->SetActionName("Shadow.act");
      this->lastPrim->InitSegment();
    }
  }

  if (this->stateCnt != 10) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 30;
  this->lastPrim->latitude = 90.0f;
  this->lastPrim->radiusSpeed = 2.5f;
  this->lastPrim->radiusAccel = -(this->lastPrim->radiusSpeed / this->lastPrim->duration) / 1.5f;
  this->lastPrim->innerSize = -10.0f;
  this->lastPrim->alpha = 150.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
  this->lastPrim->InitSegment();
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);
}

// OFFSET: 0x00C35610
// FUNCTION: fn_20090
void CRagEffect::RingBurstSparks() {
  if (this->stateCnt % 20 != 0 || this->stateCnt >= this->level * 20) {
    return;
  }

  const int facing = static_cast<int>(180.0f - this->parent->render.angle);
  const int direction = facing < 0 ? facing + 360 : facing;
  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 15;
  this->lastPrim->longitude = static_cast<float>(direction);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->speed = 0.7f;
  this->lastPrim->accel = -(this->lastPrim->speed / this->lastPrim->duration) * 0.5f;
  this->lastPrim->outerSize = static_cast<float>(this->stateCnt * 0.1 + 11.0);
  this->lastPrim->innerSize = static_cast<float>(this->stateCnt * 0.1 + 6.0);
  this->lastPrim->heightSize = 2.5f;
  const int lifetime = this->lastPrim->duration;
  this->lastPrim->fadeOutCnt = lifetime - lifetime / 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);

  if (this->stateCnt <= 0) {
    return;
  }

  for (int count = 0; count < 4; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(80) + direction - 40);
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    vector3d& forward = this->lastPrim->deltaPos3;
    MatrixMult(forward, {0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, this->lastPrim->transform.values);
    this->lastPrim->deltaPos2 = {this->lastPrim->deltaPos3.x + 0.0f, this->lastPrim->deltaPos3.y - 10.0f, this->lastPrim->deltaPos3.z + 0.0f};
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    this->lastPrim->duration = ClampedRandom(24) + 6;
    this->lastPrim->accel = -(this->lastPrim->speed / this->lastPrim->duration) * 0.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    this->lastPrim->sizeSpeed = -(this->lastPrim->size / this->lastPrim->duration);
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }

  for (int count = 0; count < 4; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEGRAVITY, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(80) + direction + 140);
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    vector3d& forward = this->lastPrim->deltaPos3;
    MatrixMult(forward, {0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, this->lastPrim->transform.values);
    this->lastPrim->deltaPos2 = {this->lastPrim->deltaPos3.x + 0.0f, this->lastPrim->deltaPos3.y - 10.0f, this->lastPrim->deltaPos3.z + 0.0f};
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->duration = ClampedRandom(24) + 6;
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    this->lastPrim->accel = -(this->lastPrim->speed / this->lastPrim->duration) * 0.5f;
    this->lastPrim->gravSpeed = -static_cast<float>(ClampedRandom(90) + 30) / 100.0f;
    const float fall = this->lastPrim->gravSpeed / this->lastPrim->duration;
    this->lastPrim->gravAccel = -(fall + fall);
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    this->lastPrim->sizeSpeed = -(this->lastPrim->size / this->lastPrim->duration);
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C7AB90
// FUNCTION: fn_20357
void CRagEffect::WaterBubble(int) {
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_WATERFALL_PANELS, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 117;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  char name[64];

  for (int index = 0; index < 30; ++index) {
    std::sprintf(name, "effect\\W_C_water_%02d.tga", index);
    this->lastPrim->textures[index] = g_texMgr.Load(name, 0, false, true, false);
  }

  for (int index = 0; index < 30; ++index) {
    std::sprintf(name, "effect\\W_B_water_%02d.tga", index);
    this->lastPrim->textures[index + 30] = g_texMgr.Load(name, 0, false, true, false);
  }

  for (int index = 0; index < 27; ++index) {
    std::sprintf(name, "effect\\W_bubble%02d.tga", index + 1);
    this->lastPrim->textures[index + 60] = g_texMgr.Load(name, 0, false, true, false);
  }

  for (int index = 0; index < 30; ++index) {
    std::sprintf(name, "effect\\W_A_water_%02d.tga", index);
    this->lastPrim->textures[index + 87] = g_texMgr.Load(name, 0, false, true, false);
  }

  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].alphaB = 230;
  this->lastPrim->slots[0].vecBNow.z = 0.0f;

  if (this->param[0] < 20.0f) {
    this->lastPrim->slots[0].distance = 40.0f;
  } else {
    this->lastPrim->slots[0].distance = this->param[0];
  }

  if (this->param[1] >= 360.0f) {
    this->lastPrim->slots[0].rotStart = 0;
  } else {
    this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(this->param[1]);
  }
}

// OFFSET: 0x00C134B0
// FUNCTION: fn_20044
void CRagEffect::FireArrow() {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 12) {
    char waveName[52];
    std::sprintf(waveName, "effect\\EF_FireArrow%d.wav", ClampedRandom(3) + 1);
    PlayEffectWaveAt<79>(*this, waveName, 0.0f);
    this->count *= 10;
  }

  const int frame = this->stateCnt;
  if (frame >= 12 && (frame - 12) % 10 == 0 && frame - 12 < this->count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 70;
    this->lastPrim->pattern = 0x14;
    CEffectPrim& arrow = *this->lastPrim;
    const int spreadZ = ClampedRandom(10);
    const int spreadX = ClampedRandom(10);
    arrow.deltaPos2.y = -60.0f;
    arrow.deltaPos2.x = static_cast<float>(spreadX + 25);
    arrow.deltaPos2.z = static_cast<float>(spreadZ + 15);
    const float heading = this->lastPrim->Heading(
      this->lastPrim->deltaPos2.x, this->lastPrim->deltaPos2.z, static_cast<float>(ClampedRandom(4) - 2),
      static_cast<float>(ClampedRandom(4) - 2)
    );
    this->lastPrim->longitude = -heading;
    this->longitude = -heading;
    const float dz = std::fabs(this->lastPrim->deltaPos2.z);
    const float dx = std::fabs(this->lastPrim->deltaPos2.x);
    const float run = SquareRoot(dx * dx + dz * dz);
    const float pitch = this->lastPrim->Heading(-std::fabs(this->lastPrim->deltaPos2.y), run, 0.0f, 0.0f);
    this->lastPrim->latitude = pitch;
    this->latitude = pitch;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->speed = -2.75f;
    this->lastPrim->widthSize = 14.0f;
    this->lastPrim->heightSize = 3.5f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
    this->lastPrim->totalTexture = 6;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\불화살1.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\불화살2.tga", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\불화살3.tga", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\불화살4.tga", 0, false, true, false);
    this->lastPrim->textures[4] = g_texMgr.Load("effect\\불화살5.tga", 0, false, true, false);
    this->lastPrim->textures[5] = g_texMgr.Load("effect\\불화살6.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }

  if (this->stateCnt > 0 && this->stateCnt % 4 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = ClampedRandom(24) + 6;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(40)) + (this->longitude - 20.0f);
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(20)) + (this->latitude - 10.0f);
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->deltaPos2 = this->deltaPos;
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    CEffectPrim& slowing = *this->lastPrim;
    slowing.accel = -(slowing.speed / slowing.duration) / 1.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(30) + 20) / 100.0f;
    CEffectPrim& shrinking = *this->lastPrim;
    shrinking.sizeSpeed = -(shrinking.size / shrinking.duration);
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle4.spr");
    this->lastPrim->SetActionName("이팩트\\particle4.act");
    this->lastPrim->InitSegment();
  }

  if (this->flag == 0) {
    return;
  }

  this->flag = 0;
  this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 30;
  this->lastPrim->latitude = 90.0f;
  this->lastPrim->radiusSpeed = 1.2f;
  CEffectPrim& ring = *this->lastPrim;
  const float slowdown = -(ring.radiusSpeed / (ring.duration + 40));
  ring.radiusAccel = slowdown + slowdown;
  this->lastPrim->innerSize = 10.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
  this->lastPrim->InitSegment();
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);
}

// GLOBAL: gl_24762
static int g_blitzBeatCount;

// OFFSET: 0x00C0CAC0
// FUNCTION: fn_20020
void CRagEffect::BlitzBeat() {
  if (this->stateCnt == 5) {
    PlayEffectWaveAt<80>(*this, "effect\\hunter_blitzbeat_1st.wav", 0.0f);
  }

  if (this->stateCnt == 30) {
    PlayEffectWaveAt<81>(*this, "effect\\hunter_blitzbeat.wav", 0.0f);
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 0) {
    g_blitzBeatCount = 0;
    for (int i = 0; i < 10; ++i) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 20;
      this->lastPrim->renderFlag |= 0x200u;
      this->lastPrim->longitude = this->parent->render.angle;
      this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
      const float spin = static_cast<float>(ClampedRandom(360));
      const float sine = ClientSine(static_cast<int>(spin));
      const float cosine = ClientCosine(static_cast<int>(spin));
      MatrixMult(this->lastPrim->speed3d, {0.0f, 0.0f, 15.0f}, this->lastPrim->transform.values);
      this->lastPrim->deltaPos += this->lastPrim->speed3d;
      vector3d& spread = this->lastPrim->deltaPos2;
      spread.y = -7.0f;
      spread.x = sine * 3.5f;
      spread.z = cosine * -3.5f;
      this->lastPrim->speed = -1.2f;
      this->lastPrim->accel = -0.1f;
      this->lastPrim->widthSize = static_cast<float>(ClampedRandom(40) + 20) / 10.0f;
      this->lastPrim->heightSize = 0.2f;
      this->lastPrim->widthSpeed = 0.1f;
      this->lastPrim->widthAccel = -0.01f;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->maxAlpha = 250.0f;
      this->lastPrim->changePoint = 10;
      this->lastPrim->changeSpeed = -0.3f;
      this->lastPrim->changeAccel = 0.001f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha * 0.5f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - 2;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
      this->lastPrim->slots[0].life = 0;
    }
  }

  if (this->stateCnt <= 35 || this->stateCnt % 3 != 0 || g_blitzBeatCount >= this->count) {
    return;
  }

  const int facing = static_cast<int>(this->parent->render.angle);
  const int driftX = ClampedRandom(10);
  const int driftY = ClampedRandom(20);
  rand();
  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 12;
  this->lastPrim->longitude = static_cast<float>(facing);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  MatrixMult(this->lastPrim->speed3d, {0.0f, -2.0f, 1.0f}, this->lastPrim->transform.values);
  vector3d& delta = this->lastPrim->deltaPos;
  const vector3d& speed = this->lastPrim->speed3d;
  delta += speed;
  vector3d& drift = this->lastPrim->deltaPos2;
  drift.z = 0.0f;
  drift.x = static_cast<float>((driftX + 1) / 5);
  drift.y = static_cast<float>((driftY + 1) / 2 - 12);
  this->lastPrim->speed = 0.4f;
  this->lastPrim->accel = -(this->lastPrim->speed / this->lastPrim->duration) * 0.5f;
  this->lastPrim->outerSize = 1.5f;
  this->lastPrim->innerSize = 0.5f;
  this->lastPrim->heightSize = 3.5f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_green.tga", 0, false, true, false);
  ++g_blitzBeatCount;
}

// OFFSET: 0x00C5C450
// FUNCTION: fn_20227
void CRagEffect::Map_MagicZone(const char* name, char type) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_MAPMAGICZONE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (type == 4 || type == 14) {
    this->lastPrim->size = 111.0f;
  } else if (type == 5) {
    this->lastPrim->size = 112.0f;
  } else {
    this->lastPrim->size = 110.0f;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;

  if (type >= 2 && type <= 3) {
    this->lastPrim->slots[0].distance = 40.0f;
  } else if (type == 4 || type == 14) {
    if (this->param[0] <= 0.0f) {
      this->lastPrim->slots[0].distance = 40.0f;
    } else {
      this->lastPrim->slots[0].distance = this->param[0];
    }
  } else {
    this->lastPrim->slots[0].distance = 30.0f;
  }

  if (type == 4 || type == 5 || type == 14) {
    this->lastPrim->slots[0].rotStart = 0;
    this->lastPrim->slots[0].alphaB = 250;
    this->lastPrim->slots[0].height[0] = -0.5f;
  } else if (type == 0 || type == 2) {
    this->lastPrim->slots[0].rotStart = 0;
    this->lastPrim->slots[0].alphaB = 200;
    this->lastPrim->slots[0].height[0] = -0.5f;
  } else {
    this->lastPrim->slots[0].rotStart = 358;
    this->lastPrim->slots[0].alphaB = 50;
    this->lastPrim->slots[0].height[0] = -0.4f;
  }

  this->lastPrim->slots[0].height[4] = static_cast<float>(type);
}


// OFFSET: 0x00C5CEA0
// FUNCTION: fn_20231
void CRagEffect::NpcStop(char type) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_BOTTOMSPR, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag |= RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 0.0f;
  this->lastPrim->size = 1.0f;
  this->lastPrim->slots[0].vecBPre = this->placement.position;

  if (type != 2) {
    this->lastPrim->slots[0].vecBPre.y -= 7.0f;
    this->lastPrim->slots[0].flag1[4] = 1;
    this->lastPrim->alpha = 200.0f;
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\uc2a4\ud1b1.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\uc2a4\ud1b1.act");
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetAction(0, 16, 0);
  } else {
    this->lastPrim->slots[0].flag1[4] = 1;
    this->lastPrim->alpha = 100.0f;
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\cconfine.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\cconfine.act");
    this->lastPrim->animSpeed = 12;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->pattern = 0x800;
  }

  this->lastPrim->InitSegment();
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}


// OFFSET: 0x00C52490
// FUNCTION: fn_20194
void CRagEffect::Ghost(char type) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt >= 10) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GHOST, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->size = 1.5f;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.y = this->placement.position.y;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].riseAngle = 0;

  if (type == 2) {
    this->lastPrim->slots[0].flag1[0] = 2;
    if (this->stateCnt == 0) {
      this->lastPrim->slots[0].height[1] = 250.0f;
    } else {
      this->lastPrim->slots[0].height[1] = static_cast<float>((10 - this->stateCnt) * 3);
    }
  } else {
    this->lastPrim->slots[0].flag1[0] = 1;
    this->lastPrim->slots[0].height[1] = static_cast<float>((10 - this->stateCnt) * 3);
  }

  this->lastPrim->slots[0].flag1[2] = type;
  this->lastPrim->slots[0].distance = 16.0f;
  this->lastPrim->slots[0].maxHeight = 4.0f;
  this->lastPrim->alpha = 0.0f;

  if (type == 0) {
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\uc720\ub839.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\uc720\ub839.act");
  } else if (type >= 1) {
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\ubc15\uc950.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\ubc15\uc950.act");
  }

  this->lastPrim->animSpeed = 2;
  this->lastPrim->renderFlag |= RSF_NO_DEPTH;
  this->lastPrim->SetAction(0, 16, 1);
  this->lastPrim->InitSegment();
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C45FE0
// FUNCTION: fn_20152
void CRagEffect::Bottom_Out(const char* name, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_BOTTOMOUT, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  int count = 2;
  if (kind == 1) {
    count = 1;
  }
  for (int i = 0; i < count; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = ClampedRandom(11);

    if (kind == 0) {
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandom(6)) + 5.0f;
    } else if (kind == 1) {
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandom(20)) * 0.1f + 3.0f;
    }

    this->lastPrim->slots[i].height[8] = 0.0f;
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[i].vecBNow.z = this->placement.position.z;

    if (kind == 0) {
      this->lastPrim->slots[i].vecBPre.y = this->placement.position.y;
    } else if (kind == 1) {
      this->lastPrim->slots[i].vecBPre.y = this->placement.position.y - 5.0f;
    }

    this->lastPrim->slots[i].fullDisplayAngle = 45;
    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_REVERSED_BLUE;
    this->lastPrim->slots[i].height[7] = 0.0f;
    this->lastPrim->slots[i].flag1[1] = kind;
  }
}


// OFFSET: 0x00C66C90
// FUNCTION: fn_20276
void CRagEffect::TANJI2() {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TANJI2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\blue_ivy.bmp", 0, false, true, false);

  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;

  const float dx = this->deltaPos.x - this->placement.position.x;
  const float dz = this->deltaPos.z - this->placement.position.z;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = -15;
  this->lastPrim->slots[0].maxHeight = SquareRoot(dx * dx + dz * dz);
  this->lastPrim->slots[0].distance = this->count * 0.4f + 2.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 5;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 8.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].height[1] = 2.0f;
  this->lastPrim->slots[0].height[2] =
    (this->lastPrim->slots[0].height[1] / this->lastPrim->slots[0].maxHeight) *
    (this->deltaPos.y - this->placement.position.y);
  this->lastPrim->slots[0].fullDisplayAngle = 0;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[1] = 0;
  this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_PALE_BLUE;
  this->lastPrim->slots[0].height[7] = 0.0f;

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C674A0
// FUNCTION: fn_20279
void CRagEffect::TEIHIT2() {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TEIHIT2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_center.bmp", 0, false, true, false);

  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  CopyVector(this->lastPrim->placement.position, this->placement.position);

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = ClampedRandom(10) - 40;
    this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandom(16)) * 0.05f + 0.1f;
    this->lastPrim->slots[i].height[8] = 0.0f;
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].vecBNow.x = this->deltaPos.x;
    this->lastPrim->slots[i].vecBNow.z = this->deltaPos.z;
    this->lastPrim->slots[i].vecBNow.y = this->deltaPos.y - 8.0f;
    this->lastPrim->slots[i].rotStart = 0;
    this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandom(50)) * 0.01f + 0.75f;
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandom(200)) * 0.01f - 1.0f;
    this->lastPrim->slots[i].fullDisplayAngle = 0;
    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].flag1[1] = 0;
    this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_REVERSED_BLUE;
    this->lastPrim->slots[i].height[7] = 0.0f;
  }
}

// OFFSET: 0x00C64CB0
// FUNCTION: fn_20265
void CRagEffect::ShieldBoomerang3(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    if (this->stateCnt != 3 && this->stateCnt != 6 && this->stateCnt != 9 && this->stateCnt != 12) {
      return;
    }
  } else {
    PlayEffectWaveAt<82>(*this, "effect\\cru_shield boomerang.wav", 0.0f);
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SHIELDBOOMERANG3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 8.0f;
  this->lastPrim->slots[0].distance = 5.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 25;
  this->lastPrim->slots[0].rotStart = ClampedRandom(360);
  this->lastPrim->slots[0].height[1] = 2.5f;
  this->lastPrim->slots[0].vecBNow.x -= this->lastPrim->slots[0].height[1] * 15.0f * g_cosTable[this->lastPrim->slots[0].rotStart];
  this->lastPrim->slots[0].vecBNow.z -= this->lastPrim->slots[0].height[1] * 15.0f * g_sinTable[this->lastPrim->slots[0].rotStart];
  this->lastPrim->slots[0].fullDisplayAngle = 0;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_WHITE_ALPHA_BLEND;

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C5DEC0
// FUNCTION: fn_20237
void CRagEffect::ParticleTime(const char* name, char kind) {
  this->placement.position = this->parent->placement.position;

  const int minCount = kind != 2 ? 0 : 40;
  if (this->stateCnt < minCount) {
    return;
  }

  const int maxCount = kind != 2 ? 80 : 120;
  if (this->stateCnt > maxCount || this->stateCnt % 4 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);

  this->lastPrim->size = 0.0f;
  this->lastPrim->placement.position = this->placement.position;

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(10)) * 0.1f + 2.0f;
    this->lastPrim->slots[i].height[8] = 0.0f;
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(11)) + this->placement.position.x - 5.0f;
    this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(11)) + this->placement.position.z - 5.0f;
    this->lastPrim->slots[i].vecBNow.y = this->placement.position.y - 6.0f;
    this->lastPrim->slots[i].rotStart = 0;
    this->lastPrim->slots[i].height[1] = 0.0f;
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(20)) * 0.01f + 0.1f;
    this->lastPrim->slots[i].fullDisplayAngle = 0;
    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].flag1[1] = 1;

    if (kind == 0) {
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_MINT;
    } else if (kind == 1) {
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_BLUE;
    } else if (kind == 2) {
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_BLUE;
    } else if (kind == 3) {
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_SOFT_RED;
    }

    this->lastPrim->slots[i].height[7] = 0.0f;
  }
}

// OFFSET: 0x00C68B20
// FUNCTION: fn_20286
void CRagEffect::ThrowItem(const char* name, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  int targetFrame;
  if (kind == 10) {
    targetFrame = 5;
  } else if (kind == 11) {
    targetFrame = 10;
  } else {
    targetFrame = 0;
  }

  if (this->stateCnt != targetFrame) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_THROWITEM, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;

  const float dx = this->deltaPos.x - this->placement.position.x;
  const float dz = this->deltaPos.z - this->placement.position.z;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = SquareRoot(dx * dx + dz * dz);

  if (kind == 2) {
    this->lastPrim->slots[0].distance = 2.0f;
  } else if (kind == 3) {
    this->lastPrim->slots[0].distance = 4.0f;
  } else {
    this->lastPrim->slots[0].distance = 3.0f;
  }

  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 255;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;
  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 8.0f;
  this->lastPrim->slots[0].rotStart = 0;

  if (kind == 2) {
    this->lastPrim->slots[0].height[1] = 2.0f;
  } else if (kind == 3) {
    this->lastPrim->slots[0].height[1] = 3.0f;
  } else {
    this->lastPrim->slots[0].height[1] = this->lastPrim->slots[0].maxHeight / 25.0f;
  }
  this->lastPrim->slots[0].height[2] =
    (this->lastPrim->slots[0].height[1] / this->lastPrim->slots[0].maxHeight) *
    (this->deltaPos.y - this->placement.position.y);

  if (kind == 3) {
    this->lastPrim->slots[0].fullDisplayAngle = 330;
  } else {
    this->lastPrim->slots[0].fullDisplayAngle = 0;
  }
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].height[7] = 0.0f;

  if (kind == 0) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_PALE_GREEN;
  } else if (kind == 1) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_SELECTED_TINT;
    this->lastPrim->slots[0].flag1[3] = static_cast<char>(this->count);
  } else if (kind >= 10) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_SELECTED_TINT;
    this->lastPrim->slots[0].flag1[3] = FIELD_PANEL_TINT_WHITE_ALPHA_BLEND;
  } else if (kind == 2) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_WHITE_ALPHA_BLEND;
  } else if (kind == 3) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_PALE_MAGENTA;
  }

  for (int stepIdx = 0; stepIdx < 100; ++stepIdx) {
    if (this->lastPrim->slots[0].maxHeight < static_cast<float>(stepIdx) * this->lastPrim->slots[0].height[1]) {
      this->lastPrim->slots[0].flag1[1] = static_cast<char>(stepIdx);
      break;
    }
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].alphaB = 0;
}


// OFFSET: 0x00C1A5C0
// FUNCTION: fn_20069
void CRagEffect::HitDark() {
  if (this->stateCnt != 0) {
    return;
  }

  int facing = static_cast<int>(180.0f - this->parent->render.angle);

  if (facing < 0) {
    facing += 360;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 10;
  this->lastPrim->longitude = static_cast<float>(facing);
  this->lastPrim->latitude = -90.0f;
  this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
  this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
  this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
  this->lastPrim->speed = 0.7f;
  this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
  this->lastPrim->outerSize = 10.0f;
  this->lastPrim->innerSize = 5.0f;
  this->lastPrim->heightSize = 3.5f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);

  for (int count = 0; count < 2; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(80) + (facing - 40));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    vector3d& forward = this->lastPrim->deltaPos3;
    MatrixMult(forward, {0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, this->lastPrim->transform.values);
    this->lastPrim->deltaPos2 = {this->lastPrim->deltaPos3.x + 0.0f, this->lastPrim->deltaPos3.y - 10.0f, this->lastPrim->deltaPos3.z + 0.0f};
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    this->lastPrim->duration = ClampedRandom(24) + 6;
    this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    this->lastPrim->red = 20;
    this->lastPrim->green = 20;
    this->lastPrim->blue = 20;
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }

  for (int count = 0; count < 2; ++count) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEGRAVITY, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(80) + (facing + 140));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(100) - 50);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->transform.AppendXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    vector3d& forward = this->lastPrim->deltaPos3;
    MatrixMult(forward, {0.0f, 0.0f, static_cast<float>(ClampedRandom(4) + 4)}, this->lastPrim->transform.values);
    this->lastPrim->deltaPos2 = {this->lastPrim->deltaPos3.x + 0.0f, this->lastPrim->deltaPos3.y - 10.0f, this->lastPrim->deltaPos3.z + 0.0f};
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->duration = ClampedRandom(24) + 6;
    this->lastPrim->speed = static_cast<float>(ClampedRandom(90) + 60) / 100.0f;
    this->lastPrim->accel = -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
    this->lastPrim->gravSpeed = -static_cast<float>(ClampedRandom(90) + 30) / 100.0f;
    this->lastPrim->gravAccel = -(this->lastPrim->gravSpeed / static_cast<float>(this->lastPrim->duration) * 2.0f);
    this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 60) / 100.0f;
    this->lastPrim->red = 20;
    this->lastPrim->green = 20;
    this->lastPrim->blue = 20;
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 3;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C1AF10
// FUNCTION: fn_20070
void CRagEffect::IceArrow() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 12) {
    char soundBuffer[52];
    sprintf(soundBuffer, "effect\\EF_IceArrow%d.wav", ClampedRandom(3) + 1);
    PlayEffectWaveAt<83>(*this, soundBuffer, 0.0f);
    this->count *= 10;
  }

  if (this->stateCnt >= 12) {
    const int frameOffset = this->stateCnt - 12;
    int interval = 10;
    if (frameOffset % interval == 0 && frameOffset < this->count) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 70;
      this->lastPrim->pattern = 20;

      CEffectPrim& arrow = *this->lastPrim;
      const int spreadZ = ClampedRandom(interval);
      const int spreadX = ClampedRandom(interval);
      arrow.deltaPos2.y = -60.0f;
      arrow.deltaPos2.x = static_cast<float>(spreadX + 25);
      arrow.deltaPos2.z = static_cast<float>(spreadZ + 15);

      const float angleY = -this->lastPrim->Heading(
        this->lastPrim->deltaPos2.x,
        this->lastPrim->deltaPos2.z,
        static_cast<float>(ClampedRandom(4) - 2),
        static_cast<float>(ClampedRandom(4) - 2)
      );
      this->lastPrim->longitude = angleY;
      this->longitude = angleY;

      const float dz = std::fabs(this->lastPrim->deltaPos2.z);
      const float dx = std::fabs(this->lastPrim->deltaPos2.x);
      const float distXZ = SquareRoot(dx * dx + dz * dz);
      const float angleX = this->lastPrim->Heading(-std::fabs(this->lastPrim->deltaPos2.y), distXZ, 0.0f, 0.0f);
      this->lastPrim->latitude = angleX;
      this->latitude = angleX;

      CEffectPrim& tilt = *this->lastPrim;
      const float pitch = GetRadian(static_cast<int>(tilt.latitude));
      tilt.transform.MakeXRotation(pitch);
      this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));

      this->lastPrim->speed = -2.75f;
      this->lastPrim->widthSize = 11.5f;
      this->lastPrim->heightSize = 3.8f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\icearrow.tga", 0, false, true, false);
      this->lastPrim->slots[0].life = 0;
    }
  }

  if (this->flag != 0) {
    this->flag = 0;
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 30;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->radiusSpeed = 1.2f;
    const float accel = -(this->lastPrim->radiusSpeed / static_cast<float>(this->lastPrim->duration + 40));
    this->lastPrim->radiusAccel = accel + accel;
    this->lastPrim->innerSize = 10.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C153D0
// FUNCTION: fn_20050
__declspec(safebuffers) void CRagEffect::Flasher() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<84>(*this, "effect\\hunter_flasher.wav", 0.0f);
  }

  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 70;
    this->lastPrim->pattern = 65;
    this->lastPrim->renderFlag |= RSF_ADDITIVE;
    this->lastPrim->deltaPos2.y = -10.0f;
    this->lastPrim->widthSize = 20.0f;
    this->lastPrim->heightSize = 20.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 200.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 6.0f;
    this->lastPrim->alphaCycle = 1;

    this->lastPrim->chPoint.push_back(40.0f);
    this->lastPrim->chVal1.push_back(120.0f);
    this->lastPrim->chVal2.push_back(200.0f);

    this->lastPrim->chPoint.push_back(100.0f);
    this->lastPrim->chVal1.push_back(0.0f);
    this->lastPrim->chVal2.push_back(80.0f);

    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_center.bmp", 0, false, true, false);

    for (int i = 0; i < 20; ++i) {
      this->lastPrim = this->LaunchEffectPrim(PP_2DFLASH, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 70;
      this->lastPrim->deltaPos2.y = -40.0f;
      this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
      this->lastPrim->longSpeed = static_cast<float>(ClampedRandom(60) + 10) / 10.0f;
      const float accel = -(this->lastPrim->longSpeed / static_cast<float>(this->lastPrim->duration));
      this->lastPrim->longAccel = accel / 1.5f;
      this->lastPrim->arcAngle = static_cast<float>(ClampedRandom(25) + 5) / 10.0f;
      this->lastPrim->heightSize = static_cast<float>(ClampedRandom(40) + 20);
      this->lastPrim->heightSpeed = static_cast<float>(ClampedRandom(30) + 50) / 10.0f;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->maxAlpha = 200.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("EFFECT\\alpha_center.tga", 0, false, true, false);
    }
  }
}

// OFFSET: 0x00C666B0
// FUNCTION: fn_20275
void CRagEffect::SuperAngel(char type, int dummy) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt == 0 || (this->stateCnt <= 18 && (type == 1 || type == 11) && this->stateCnt % 3 == 0)) {
    this->lastPrim = this->LaunchEffectPrim(PP_SUPERANGEL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->slots[0].process = 0;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->size = 1.0f;
    this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 40.0f;
    this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[0].flag1[0] = type;
    this->lastPrim->slots[0].flag1[1] = static_cast<char>(this->stateCnt);
    this->lastPrim->alpha = 0.0f;

    if (type == 0) {
      this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\ucc9c\uc0ac.spr");
      this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\ucc9c\uc0ac.act");
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    } else if (type == 1) {
      this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\ucc9c\uc0ac\ub0a0\uac1c.spr");
      this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\ucc9c\uc0ac\ub0a0\uac1c.act");
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    } else if (type == 2) {
      this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\uae43\ud1381.spr");
      this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\uae43\ud1381.act");
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    } else if (type == 3) {
      this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\uae43\ud1382.spr");
      this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\uae43\ud1382.act");
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    } else if (type == 4) {
      this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\uae43\ud1383.spr");
      this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\uae43\ud1383.act");
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    } else if (type == 10) {
      this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\ud55c\ubcf5\ucc9c\uc0ac.spr");
      this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\ud55c\ubcf5\ucc9c\uc0ac.act");
      this->lastPrim->renderFlag = RSF_ALPHA;
      this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 30.0f;
      this->lastPrim->renderFlag |= RSF_NO_DEPTH;
    } else if (type == 11) {
      this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\ud55c\ubcf5\ucc9c\uc0ac(\ub0a0\uac1c).spr");
      this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\ud55c\ubcf5\ucc9c\uc0ac(\ub0a0\uac1c).act");
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 30.0f;
    }

    this->lastPrim->SetAction(0, 16, 1);
    this->lastPrim->InitSegment();
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->render.previousAnimation = 0;
    for (int slot = 1; slot < 4; ++slot) {
      this->lastPrim->slots[slot].life = 0;
    }
  }

  if (type == 0 || type == 10) {
    if (this->stateCnt == 65) {
      this->lastPrim = this->LaunchEffectPrim(PP_SLASH1, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
      this->lastPrim->size = 4.0f;

      for (int i = 0; i < 4; ++i) {
        this->lastPrim->slots[i].life = 1;
        this->lastPrim->slots[i].process = 0;
        this->lastPrim->slots[i].maxHeight = 2.0f;
        this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(i * 90);
        this->lastPrim->slots[i].alphaB = 0;
        this->lastPrim->slots[i].distance = 2.0f;
        this->lastPrim->slots[i].height[0] = 1.0f;
        this->lastPrim->slots[i].flag1[0] = 0;
      }
    }

    if (this->stateCnt == 66) {
      this->lastPrim = this->LaunchEffectPrim(PP_SLASH1, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
      this->lastPrim->size = 4.0f;

      for (int i = 0; i < 4; ++i) {
        this->lastPrim->slots[i].life = 1;
        this->lastPrim->slots[i].process = 0;
        this->lastPrim->slots[i].alphaB = 0;
        this->lastPrim->slots[i].distance = 2.0f;
        this->lastPrim->slots[i].maxHeight = 2.0f;
        this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(45 + i * 90);
        this->lastPrim->slots[i].height[0] = 1.0f;
        this->lastPrim->slots[i].flag1[0] = 0;
      }
    }
  }
}

// OFFSET: 0x00C3EE10
// FUNCTION: fn_20119
void CRagEffect::WarpZone() {
  if (this->stateCnt == 145) {
    this->stateCnt = 0;
  }

  if (this->stateCnt == 0) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 158;
    this->lastPrim->pattern |= 1;
    this->lastPrim->radius = 15.0f;
    this->lastPrim->deltaPos2.y -= 1.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 128.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
  }

  if (this->stateCnt % 28 == 0 && this->stateCnt < 117) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 80;
    this->lastPrim->innerSize = 4.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->deltaPos2.y -= 1.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->radius = 14.0f;
    this->lastPrim->radiusSpeed = -0.15f;
    this->lastPrim->alpha = 5.0f;
    this->lastPrim->maxAlpha = 200.0f;
    this->lastPrim->alphaSpeed = 10.0f;
    this->lastPrim->chPoint.push_back(20.0f);
    this->lastPrim->chVal1.push_back(0.0f);
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 5;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }

  if (this->stateCnt % 10 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->radius = static_cast<float>(ClampedRandom(200) / 100) * 0.75f + 5.0f;
    this->lastPrim->radiusSpeed = 0.0005f;
    this->lastPrim->duration = 130;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    rand();
    this->lastPrim->longSpeed = 2.0f;
    this->lastPrim->gravSpeed = -0.2f;
    this->lastPrim->gravAccel = -(this->lastPrim->gravSpeed / static_cast<float>(this->lastPrim->duration)) / 1.5f;
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    const vector3d forward{0.0f, 0.0f, this->lastPrim->radius};
    MatrixMult(this->lastPrim->deltaPos2, forward, this->lastPrim->transform.values);
    this->lastPrim->size = static_cast<float>(ClampedRandom(10) / 10) + 0.7f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\particle1.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\particle1.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C12500
// FUNCTION: fn_20041
void CRagEffect::Enhance() {
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->arcAngle = 22.5f;
    this->lastPrim->size = 7.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->alpha = 128.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);

    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->outerSize = 6.0f;
    this->lastPrim->innerSize = 6.0f;
    this->lastPrim->heightSpeed = 2.0f;
    this->lastPrim->heightAccel = -(this->lastPrim->heightSpeed / static_cast<float>(this->lastPrim->duration)) / 1.5f;
    this->lastPrim->maxHeightSize = 50.0f;
    this->lastPrim->alpha = 128.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
  }

  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) == 0) {
    if (this->stateCnt % 5 != 0) {
      return;
    }

    this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 50;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    CEffectPrim& launched = *this->lastPrim;
    MatrixMult(launched.deltaPos2, {0.0f, 0.0f, static_cast<float>(ClampedRandom(5) + 2)}, launched.transform.values);
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = 2.0f;
    this->lastPrim->widthSize = 7.0f;
    this->lastPrim->heightSize = 0.25f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  } else {
    if (this->stateCnt % 15 != 0) {
      return;
    }

    this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 50;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    CEffectPrim& launched = *this->lastPrim;
    MatrixMult(launched.deltaPos2, {0.0f, 0.0f, static_cast<float>(ClampedRandom(5) + 2)}, launched.transform.values);
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = 2.0f;
    this->lastPrim->widthSize = 7.0f;
    this->lastPrim->heightSize = 0.25f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }
}

// OFFSET: 0x00C17500
// FUNCTION: fn_20060
__declspec(safebuffers) void CRagEffect::HasteUp() {
  if (this->stateCnt == 0) {
    this->duration = 300;
    PlayEffectWaveAt<85>(*this, "effect\\black_adrenalinerush_a.wav", 0.0f);
  }

  if (this->stateCnt == 30) {
    PlayEffectWaveAt<86>(*this, "effect\\black_adrenalinerush_b.wav", 0.0f);
  }

  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt == 0) {
    for (int index = 0; index < 20; ++index) {
      this->lastPrim = this->LaunchEffectPrim(PP_2DFLASH, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 80;
      this->lastPrim->deltaPos2.y = -40.0f;
      this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
      this->lastPrim->longSpeed = static_cast<float>(ClampedRandom(60) + 10) / 10.0f;
      this->lastPrim->longAccel = -(this->lastPrim->longSpeed / static_cast<float>(this->lastPrim->duration)) / 1.5f;
      this->lastPrim->arcAngle = static_cast<float>(ClampedRandom(25) + 5) / 10.0f;
      this->lastPrim->heightSize = 0.0f;
      this->lastPrim->heightSpeed = static_cast<float>(ClampedRandom(20) + 50) / 13.0f;
      this->lastPrim->changePoint = 40;
      this->lastPrim->changeSpeed = static_cast<float>(ClampedRandom(10) + 15) / 10.0f;
      this->lastPrim->changeAccel = 0.0f;
      this->lastPrim->changeHeightSpeed = 0.0f;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("EFFECT\\alpha_center.tga", 0, false, true, false);
    }
  }

  if (this->stateCnt == 0) {
    for (int index = 0; index < 4; ++index) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 100;
      this->lastPrim->radius = 7.0f;
      this->lastPrim->gravSpeed = -0.1f;
      this->lastPrim->gravAccel = -0.002f;
      this->lastPrim->longitude = static_cast<float>(index * 90);
      this->lastPrim->longAccel = 0.2f;
      this->lastPrim->longSpeed = static_cast<float>(this->stateCnt) * this->lastPrim->longAccel + 0.3f;
      this->lastPrim->size = 1.2f;
      this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 10;
      this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
      this->lastPrim->SetActionName("이팩트\\particle1.act");
      this->lastPrim->InitSegment();
    }
  }
}

// OFFSET: 0x00C179F0
// FUNCTION: fn_20061
void CRagEffect::HealSP() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->duration = 100;
    this->lastPrim->duration = this->duration;
    this->lastPrim->longSpeed = 5.0f;
    this->lastPrim->outerSize = 2.5f;
    this->lastPrim->innerSize = 2.5f;
    this->lastPrim->heightSize = 15.0f;
    this->lastPrim->red = 0x20;
    this->lastPrim->green = 0xb0;
    this->lastPrim->blue = 0xe8;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 16.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 30.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);

    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->longSpeed = 5.0f;
    this->lastPrim->outerSize = 3.5f;
    this->lastPrim->innerSize = 3.5f;
    this->lastPrim->heightSize = 25.0f;
    this->lastPrim->red = 0x20;
    this->lastPrim->green = 0xb0;
    this->lastPrim->blue = 0xe8;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 32.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 30.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);

    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->longSpeed = 5.0f;
    this->lastPrim->outerSize = 4.5f;
    this->lastPrim->innerSize = 4.5f;
    this->lastPrim->heightSize = 35.0f;
    this->lastPrim->red = 0x20;
    this->lastPrim->green = 0xb0;
    this->lastPrim->blue = 0xe8;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 64.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 30.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);

    PlayEffectWaveAt<87>(*this, "_heal_effect.wav", 0.0f);
  }

  if ((this->stateCnt & 1) == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
    rand();
    this->lastPrim->radius = 3.0f;
    this->lastPrim->duration = 30;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->gravSpeed = -1.2f;
    this->lastPrim->gravAccel = -(this->lastPrim->gravSpeed / static_cast<float>(this->lastPrim->duration)) / 1.5f;
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    const vector3d forward{0.0f, 0.0f, this->lastPrim->radius};
    MatrixMult(this->lastPrim->deltaPos2, forward, this->lastPrim->transform.values);
    this->lastPrim->size = 0.55f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\particle2.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\particle2.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C0D2C0
// FUNCTION: fn_20021
void CRagEffect::RedParticleSpray(int count) {
  if (this->stateCnt != 0) {
    return;
  }

  for (int index = 0; index < count; ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLESPLINE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 60;
    this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
    this->lastPrim->radius = this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z);
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    this->lastPrim->longitude = -this->lastPrim->render.angle;
    const float speed = this->lastPrim->radius / this->lastPrim->duration;
    this->lastPrim->speed = speed + speed;
    this->lastPrim->gravSpeed = 2.0f;
    const float rise = -(this->lastPrim->gravSpeed / this->lastPrim->duration);
    this->lastPrim->gravAccel = rise + rise;
    this->lastPrim->latiSpeed = -2.0f;
    const float spread = -(this->lastPrim->latiSpeed / this->lastPrim->duration);
    this->lastPrim->latiAccel = spread + spread;
    this->lastPrim->roll = static_cast<float>(index * 90 - 90);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    MatrixMult(this->lastPrim->deltaPos3, vector3d{0.0f, 0.0f, 1.0f}, this->lastPrim->transform.values);
    this->lastPrim->rotAxis[0] = this->lastPrim->deltaPos3.x;
    this->lastPrim->rotAxis[1] = this->lastPrim->deltaPos3.y;
    this->lastPrim->rotAxis[2] = this->lastPrim->deltaPos3.z;
    this->lastPrim->red = 250;
    this->lastPrim->green = 100;
    this->lastPrim->blue = 100;
    this->lastPrim->size = 1.7f;
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\particle1.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\particle1.act");
    this->lastPrim->numSegment = 7;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C19FC0
// FUNCTION: fn_20067
__declspec(safebuffers) void CRagEffect::Hit5() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<88>(*this, "effect\\EF_hit5.wav", 0.0f);
  const int angle = ClampedRandom(360);
  const int angles[2] = {angle, angle + 90};

  for (int index = 0; index < 2; ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 17;
    this->lastPrim->deltaPos2.y = -20.0f;
    this->lastPrim->roll = static_cast<float>(angles[index]);
    this->lastPrim->rollSpeed = -5.0f;
    this->lastPrim->rollAccel =
      -(this->lastPrim->rollSpeed / static_cast<float>(this->lastPrim->duration)) / 1.5f;
    this->lastPrim->widthSize = static_cast<float>(ClampedRandom(5) + 20);
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(10) + 30);
    this->lastPrim->widthSpeed =
      -(this->lastPrim->widthSize / static_cast<float>(this->lastPrim->duration));
    this->lastPrim->heightSpeed = 2.5f;
    this->lastPrim->heightAccel = 0.5f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\lens2.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }
}

// OFFSET: 0x00C1A2C0
// FUNCTION: fn_20068
__declspec(safebuffers) void CRagEffect::Hit6() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<89>(*this, "effect\\EF_hit6.wav", 0.0f);
  const int angle = ClampedRandom(360);
  const int angles[2] = {angle, angle + 90};

  for (int index = 0; index < 2; ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 17;
    this->lastPrim->deltaPos2.y = -20.0f;
    this->lastPrim->roll = static_cast<float>(angles[index]);
    this->lastPrim->rollSpeed = -5.0f;
    this->lastPrim->rollAccel =
      -(this->lastPrim->rollSpeed / static_cast<float>(this->lastPrim->duration)) / 1.5f;
    this->lastPrim->widthSize = static_cast<float>(ClampedRandom(5) + 10);
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(5) + 15);
    this->lastPrim->widthSpeed =
      -(this->lastPrim->widthSize / static_cast<float>(this->lastPrim->duration));
    this->lastPrim->heightSpeed = 1.7f;
    this->lastPrim->heightAccel = 0.5f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\lens2.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }
}

// OFFSET: 0x00C10F50
// FUNCTION: fn_20036
void CRagEffect::StoneWall() {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<90>(*this, "effect\\wizard_icewall.wav", 0.0f);
  this->duration = 9999;

  vector3d origin{0.0f, 0.0f, 0.0f};
  for (int offset = -2; offset < 4; offset += 2) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, origin);
    this->lastPrim->duration = this->duration;
    this->lastPrim->pattern |= 1u;
    const int angle = ClampedRandom(360);
    const float sine = ClientSine(angle);
    const float cosine = ClientCosine(angle);
    vector3d& drift = this->lastPrim->deltaPos2;
    drift.y = 30.0f;
    drift.x = sine * 0.0f;
    drift.z = -static_cast<float>(offset) * cosine;
    this->lastPrim->size = static_cast<float>(ClampedRandom(40) / 100) + 2.5f;
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(100) + 300) / 10.0f;
    this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
    this->lastPrim->latitude = static_cast<float>(ClampedRandom(6) + 87);
    this->lastPrim->chCnt = 20;
    this->lastPrim->alpha = 200.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->rotTransform = this->lastPrim->transform;
    this->lastPrim->speed = 3.0f;
    const float decay = -(this->lastPrim->speed / 40.0f);
    this->lastPrim->accel = decay + decay;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\stone.bmp", 0, false, true, false);
  }
}


// OFFSET: 0x00C13D80
// FUNCTION: fn_20045
void CRagEffect::ShadedFireballVolley() {
  if (this->stateCnt == 5) {
    g_soundMgr->PlayWave("effect\\EF_FireBall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  if (this->stateCnt == 0 || this->stateCnt == 1 || this->stateCnt == 2 || this->stateCnt == 3) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (0 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(0);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 155;
    this->lastPrim->green = 155;
    this->lastPrim->blue = 255;
    this->lastPrim->alpha = static_cast<float>((5 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt == 6 || this->stateCnt == 7 || this->stateCnt == 8 || this->stateCnt == 9) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (-5 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(-5);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 155;
    this->lastPrim->green = 255;
    this->lastPrim->blue = 155;
    this->lastPrim->alpha = static_cast<float>((11 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }

  if (this->stateCnt == 12 || this->stateCnt == 13 || this->stateCnt == 14 || this->stateCnt == 15) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    this->lastPrim->pattern |= 0x120u;
    this->lastPrim->deltaPos2 = {0.0f, -15.0f, 0.0f};
    this->lastPrim->Face(this->deltaPos.x, this->deltaPos.z);
    if (5 != 0) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + static_cast<float>(5);
      if (this->lastPrim->render.angle < 0.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
      }

      if (this->lastPrim->render.angle >= 360.0f) {
        this->lastPrim->render.angle = this->lastPrim->render.angle - 360.0f;
      }
    }

    this->lastPrim->longitude = -this->lastPrim->render.angle;
    this->lastPrim->render.angle = 180.0f - this->lastPrim->render.angle;
    if (this->lastPrim->render.angle < 0.0f) {
      this->lastPrim->render.angle = this->lastPrim->render.angle + 360.0f;
    }

    this->lastPrim->speed = -(this->lastPrim->CalcDist(this->deltaPos.x, this->deltaPos.z) / this->lastPrim->duration);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    this->lastPrim->size = 1.0f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->red = 255;
    this->lastPrim->green = 155;
    this->lastPrim->blue = 155;
    this->lastPrim->alpha = static_cast<float>((17 - this->stateCnt) * 40);
    this->lastPrim->SetSpriteName("이팩트\\fireball.spr");
    this->lastPrim->SetActionName("이팩트\\fireball.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C10180
// FUNCTION: fn_20033
void CRagEffect::Detoxication() {
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) == 0) {
    if (this->stateCnt % 5 == 0) {
      if (this->stateCnt == 0) {
        PlayEffectWaveAt<91>(*this, "effect\\EF_Detoxication.wav", 0.0f);
      }

      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->duration = 40;
      this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
      CEffectPrim& launched = *this->lastPrim;
      MatrixMult(launched.deltaPos2, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(6) + 2)}, launched.transform.values);
      this->lastPrim->transform.MakeXRotation(GetRadian(90));
      this->lastPrim->speed = static_cast<float>(ClampedRandom(30) + 30) / 100.0f;
      this->lastPrim->accel =
        -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
      this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 40) / 100.0f;
      this->lastPrim->rollSpeed = 3.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 5;
      this->lastPrim->SetSpriteName("이팩트\\particle2.spr");
      this->lastPrim->SetActionName("이팩트\\particle2.act");
      this->lastPrim->InitSegment();
    }
  } else {
    if (this->stateCnt % 15 == 0) {
      if (this->stateCnt == 0) {
        PlayEffectWaveAt<92>(*this, "effect\\EF_Detoxication.wav", 0.0f);
      }

      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 40;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
      CEffectPrim& launched = *this->lastPrim;
      MatrixMult(launched.deltaPos2, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(6) + 2)}, launched.transform.values);
      this->lastPrim->transform.MakeXRotation(GetRadian(90));
      this->lastPrim->speed = static_cast<float>(ClampedRandom(30) + 30) / 100.0f;
      this->lastPrim->accel =
        -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
      this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 40) / 100.0f;
      this->lastPrim->rollSpeed = 3.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 5;
      this->lastPrim->SetSpriteName("이팩트\\particle2.spr");
      this->lastPrim->SetActionName("이팩트\\particle2.act");
      this->lastPrim->InitSegment();
    }
  }
}

// OFFSET: 0x00C112D0
// FUNCTION: fn_20037
void CRagEffect::EnchantPoison2() {
  const int frame = this->stateCnt;

  if (frame == 0 || frame == 5 || frame == 11 || frame == 18 || frame == 26 || frame == 40) {
    PlayEffectWaveAt<93>(*this, "effect\\assasin_enchantpoison.wav", 0.0f);
  }

  if (this->stateCnt % 3 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;

  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& launched = *this->lastPrim;
  MatrixMult(launched.deltaPos2, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(6) + 2)}, launched.transform.values);

  this->lastPrim->transform.MakeXRotation(GetRadian(90));

  this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 30) / 100.0f;
  this->lastPrim->accel =
    -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
  this->lastPrim->size = static_cast<float>(ClampedRandom(20) + 20) / 100.0f;
  this->lastPrim->rollSpeed = 3.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 5;
  this->lastPrim->SetSpriteName("이팩트\\particle3.spr");
  this->lastPrim->SetActionName("이팩트\\particle3.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C11610
// FUNCTION: fn_20038
void CRagEffect::PoisonAttack(char flag) {
  if (this->stateCnt == 0 && flag == 0) {
    const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
    g_soundMgr->PlayWave(
      "effect\\assasin_enchantpoison.wav", this->placement.position.x - player->placement.position.x, 0.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
    g_soundMgr->PlayWave(
      "effect\\EF_PoisonAttack.wav", this->placement.position.x - player->placement.position.x, 0.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
  } else if (flag == 1) {
    if (this->stateCnt % 9 != 0) {
      return;
    }

    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 40;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    CEffectPrim& launched = *this->lastPrim;
    MatrixMult(launched.deltaPos2, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(6) + 2)}, launched.transform.values);
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = static_cast<float>(ClampedRandom(30) + 30) / 100.0f;
    this->lastPrim->accel =
      -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
    this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 40) / 170.0f;
    this->lastPrim->rollSpeed = 3.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    this->lastPrim->fadeOutCnt =
      this->lastPrim->duration - this->lastPrim->duration / 5;
    this->lastPrim->SetSpriteName("이팩트\\particle3.spr");
    this->lastPrim->SetActionName("이팩트\\particle3.act");
    if (this->type == 0x304) {
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
    }
    this->lastPrim->InitSegment();
    return;
  }

  if (this->stateCnt % 5 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 40;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& launched = *this->lastPrim;
  MatrixMult(launched.deltaPos2, vector3d{0.0f, 0.0f, static_cast<float>(ClampedRandom(6) + 2)}, launched.transform.values);
  this->lastPrim->transform.MakeXRotation(GetRadian(90));
  this->lastPrim->speed = static_cast<float>(ClampedRandom(30) + 30) / 100.0f;
  this->lastPrim->accel =
    -(this->lastPrim->speed / static_cast<float>(this->lastPrim->duration)) * 0.5f;
  this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 40) / 100.0f;
  this->lastPrim->rollSpeed = 3.0f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
  this->lastPrim->fadeOutCnt =
    this->lastPrim->duration - this->lastPrim->duration / 5;
  this->lastPrim->SetSpriteName("이팩트\\particle3.spr");
  this->lastPrim->SetActionName("이팩트\\particle3.act");
  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C586B0
// FUNCTION: fn_20208
void CRagEffect::WhiteSparkRing(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt < 0 || this->stateCnt > 2) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HITLINE3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  CopyVector(this->lastPrim->placement.position, this->placement.position);
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;

    if (kind == 3) {
      this->lastPrim->slots[index].process = -(25 + ClampedRandomAtZero(21));
      this->lastPrim->slots[index].maxHeight = 0.06f;
    } else {
      this->lastPrim->slots[index].process = -(15 + ClampedRandomAtZero(26));
      this->lastPrim->slots[index].maxHeight = 0.07f;
    }

    this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(ClampedRandomAtZero(121) + 125);
    this->lastPrim->Get_Angle(
      this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z,
      &this->lastPrim->slots[index].riseAngle
    );
    this->lastPrim->slots[index].riseAngle += static_cast<std::int16_t>(ClampedRandomAtZero(121) - 60);

    if (this->lastPrim->slots[index].riseAngle >= 360) {
      this->lastPrim->slots[index].riseAngle -= 360;
    }

    if (this->lastPrim->slots[index].riseAngle < 0) {
      this->lastPrim->slots[index].riseAngle += 360;
    }

    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(7)) + 6.0f;
    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandomAtZero(7)) * 0.1f + 0.8f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;
    this->lastPrim->slots[index].vecTNow.y = 3.0f;

    for (int height = 20; height >= 1; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }

    this->lastPrim->slots[index].alphaT = kind;
  }
}
// OFFSET: 0x00C5E740
// FUNCTION: fn_20239
void CRagEffect::WhiteLightTrail(const char* name, char kind) {
  std::int16_t limit;
  if (kind == 0) {
    limit = 35;
  } else if (kind == 1) {
    limit = 0;
  }

  if (this->stateCnt != limit) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PEONGUP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;

  if (kind == 0) {
    int slot0 = 0;
    this->lastPrim->slots[slot0].life = 1;
    this->lastPrim->slots[slot0].maxHeight = static_cast<float>(ClampedRandom(16)) * 0.01f + 0.1f;
    this->lastPrim->slots[slot0].distance = static_cast<float>(ClampedRandom(11)) * 0.1f + 3.0f;
    this->lastPrim->slots[slot0].process = -ClampedRandom(26);
    this->lastPrim->slots[slot0].alphaB = 0;
    this->lastPrim->slots[slot0].vecBPre.y = static_cast<float>(-ClampedRandom(8));
    const int heading = ClampedRandom(360);
    const float offsetX = g_cosTable[heading] * 2.5f;
    const float offsetZ = g_sinTable[heading] * 2.5f;
    int slot0b = 0;
    this->lastPrim->slots[slot0b].vecBPre.x = offsetX;
    this->lastPrim->slots[slot0b].vecBPre.z = offsetZ;
    this->lastPrim->slots[slot0b].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot0b].height[1] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot0b].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot0b].height[3] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[slot0b].flag1[0] = 1;
    return;
  }

  if (kind == 1) {
    for (int index = 0; index < 4; ++index) {
      int slot = index;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].maxHeight = static_cast<float>(ClampedRandom(11)) * 0.005f + 0.08f;
      this->lastPrim->slots[slot].distance = static_cast<float>(ClampedRandom(11)) * 0.05f + 2.0f;
      this->lastPrim->slots[slot].process = -ClampedRandom(26);
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].vecBPre.y = static_cast<float>(-ClampedRandom(8));
      const int heading = ClampedRandom(360);
      const float offsetX = g_cosTable[heading] * 3.5f;
      const float offsetZ = g_sinTable[heading] * 3.5f;
      this->lastPrim->slots[slot].vecBPre.x = offsetX;
      this->lastPrim->slots[slot].vecBPre.z = offsetZ;
      this->lastPrim->slots[slot].height[0] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[slot].height[1] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[slot].height[2] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[slot].height[3] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[slot].flag1[0] = 2;
    }
  }
}
// OFFSET: 0x00C482B0
// FUNCTION: fn_20162
void CRagEffect::ElementalOrbit(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  int count = static_cast<int>(this->deltaPos.x);

  if (count > 5) {
    count = 5;
  } else if (count <= 0) {
    return;
  }

  for (int index = 0; index < count; ++index) {
    this->lastPrim = this->LaunchEffectPrim(PP_CHOOKGI, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[1] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[3] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[4] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].height[5] = static_cast<float>(ClampedRandom(360));

    if (kind == ELEMENTAL_ORBIT_SPIRIT_SPHERE2) {
      this->lastPrim->slots[0].height[6] = static_cast<float>(index * 72);
      this->lastPrim->slots[0].height[7] = -14.0f;
      this->lastPrim->slots[0].distance = 1.3f;
      this->lastPrim->slots[0].height[10] = 1.0f;
      this->lastPrim->slots[0].flag1[0] = DRIFTING_ORB_STYLE_DEFAULT;
    } else if (kind == ELEMENTAL_ORBIT_SPIRIT_SPHERE3 || kind == ELEMENTAL_ORBIT_RICH_COIN) {
      if (this->deltaPos.x <= 5.0f) {
        this->lastPrim->slots[0].height[6] = static_cast<float>(index * 360) / this->deltaPos.x;
      } else {
        this->lastPrim->slots[0].height[6] = static_cast<float>(index * 72);
      }
      this->lastPrim->slots[0].height[7] = -15.0f;
      this->lastPrim->slots[0].distance = 1.0f;

      if (this->deltaPos.x > 5.0f && this->deltaPos.x - static_cast<float>(index) >= 6.0f) {
        this->lastPrim->slots[0].distance = 2.0f;
      }

      this->lastPrim->slots[0].height[10] = 0.0f;
      this->lastPrim->slots[0].flag1[0] = DRIFTING_ORB_STYLE_BROWN_GLOW;
    } else {
      this->lastPrim->slots[0].height[6] = static_cast<float>(index * 72);
      this->lastPrim->slots[0].height[7] = -15.0f;
      this->lastPrim->slots[0].distance = 2.0f;
      this->lastPrim->slots[0].height[10] = 0.0f;
      this->lastPrim->slots[0].flag1[0] = DRIFTING_ORB_STYLE_DEFAULT;

      const float total = this->deltaPos.x;
      if (total > 10.0f) {
        if (total - static_cast<float>(index) >= 11.0f) {
          this->lastPrim->slots[0].distance = 2.0f;
          this->lastPrim->slots[0].flag1[0] = DRIFTING_ORB_STYLE_TWO_EXTRA_GLOWS;
        } else {
          this->lastPrim->slots[0].distance = 2.0f;
          this->lastPrim->slots[0].flag1[0] = DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW;
        }
      } else if (total > 5.0f) {
        if (total - static_cast<float>(index) >= 6.0f) {
          this->lastPrim->slots[0].distance = 2.0f;
          this->lastPrim->slots[0].flag1[0] = DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW;
        }
      }

      if (kind >= ELEMENTAL_ORBIT_FIRE) {
        this->lastPrim->slots[0].height[6] += static_cast<float>(rand() % 360);
        if (this->lastPrim->slots[0].height[6] >= 360.0f) {
          this->lastPrim->slots[0].height[6] -= 360.0f;
        }
        this->lastPrim->slots[0].flag1[0] = kind;
        this->lastPrim->slots[0].distance = 6.0f;
        this->lastPrim->totalTexture = 1;
      }
    }

    this->lastPrim->slots[0].height[8] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[0].alphaB = 0;
    this->lastPrim->slots[0].process = 0;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    switch (kind) {
    case ELEMENTAL_ORBIT_FIRE:
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\fire-1.bmp", 0, false, true, false);
      break;
    case ELEMENTAL_ORBIT_LIGHTNING:
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\lightning-1.bmp", 0, false, true, false);
      break;
    case ELEMENTAL_ORBIT_WATER:
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\water-1.bmp", 0, false, true, false);
      break;
    case ELEMENTAL_ORBIT_STONE:
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\stone-1.bmp", 0, false, true, false);
      break;
    case ELEMENTAL_ORBIT_RICH_COIN:
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\RL_richs_coin_B\\rcoin1.bmp", 0, false, true, false);
      break;
    default:
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_center.bmp", 0, false, true, false);
      break;
    }
  }
}
// OFFSET: 0x00C62260
// FUNCTION: fn_20250
void CRagEffect::WhiteRingWave() {
  if (this->stateCnt % 100 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PORTAL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_white.tga", 0, false, true, false);
  this->lastPrim->size = TEI_RECT_LIME_GREEN;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 6.001f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 0.0f;
  this->lastPrim->slots[0].riseAngle = 2;
  this->lastPrim->slots[0].alphaT = 100;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[0].height[height] = 0.0f;
    this->lastPrim->slots[0].flag1[height] = 1;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = -10;
  this->lastPrim->slots[1].fullDisplayAngle = 360;
  this->lastPrim->slots[1].maxHeight = 6.001f;
  this->lastPrim->slots[1].rotStart = 25;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[1].distance = 0.0f;
  this->lastPrim->slots[1].riseAngle = 3;
  this->lastPrim->slots[1].alphaT = 100;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[1].height[height] = 0.0f;
    this->lastPrim->slots[1].flag1[height] = 1;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = -20;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 6.001f;
  this->lastPrim->slots[2].rotStart = 50;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].distance = 0.0f;
  this->lastPrim->slots[2].riseAngle = 4;
  this->lastPrim->slots[2].alphaT = 100;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  int slot2 = 2;
  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot2].height[height] = 0.0f;
    this->lastPrim->slots[slot2].flag1[height] = 1;
  }

  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].alphaT = 1;
}
// OFFSET: 0x00C59FD0
// FUNCTION: fn_20217
void CRagEffect::TripleRingStack(const char* name, char large) {
  const CRenderObject& parent = *this->parent;
  this->placement.position.x = parent.placement.position.x;
  this->placement.position.y = parent.placement.position.y;
  this->placement.position.z = parent.placement.position.z;

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (large == 1) {
    this->lastPrim->size = TEI_RECT_SOFT_GREEN;
    this->lastPrim->slots[0].life = 1;
  } else {
    this->lastPrim->size = TEI_RECT_SOFT_BLUE;
    this->lastPrim->slots[0].life = 1;
  }

  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 315;
  this->lastPrim->slots[0].maxHeight = 15.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 120;
  this->lastPrim->slots[0].distance = 3.9f;
  this->lastPrim->slots[0].riseAngle = 55;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  int slot0 = 0;
  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot0].height[height] = 0.0f;
    this->lastPrim->slots[slot0].flag1[height] = 0;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 315;
  this->lastPrim->slots[1].maxHeight = 13.0f;
  this->lastPrim->slots[1].rotStart = 90;
  this->lastPrim->slots[1].alphaB = 120;
  this->lastPrim->slots[1].distance = 4.1f;
  this->lastPrim->slots[1].riseAngle = 50;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[1].height[height] = 0.0f;
    this->lastPrim->slots[1].flag1[height] = 0;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 315;
  this->lastPrim->slots[2].maxHeight = 11.0f;
  this->lastPrim->slots[2].rotStart = 180;
  this->lastPrim->slots[2].alphaB = 120;
  this->lastPrim->slots[2].distance = 4.3f;
  this->lastPrim->slots[2].riseAngle = 45;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[2].height[height] = 0.0f;
    this->lastPrim->slots[2].flag1[height] = 0;
  }

  this->lastPrim->slots[3].life = 0;
}


// OFFSET: 0x00C5BED0
// FUNCTION: fn_20226
void CRagEffect::WideTripleRingStack(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ALPHA_BLEND;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 315;
  this->lastPrim->slots[0].maxHeight = 15.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 50;
  this->lastPrim->slots[0].alphaT = 1;
  this->lastPrim->slots[0].distance = 12.9f;
  this->lastPrim->slots[0].riseAngle = 55;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  int slot0 = 0;
  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot0].height[height] = 0.0f;
    this->lastPrim->slots[slot0].flag1[height] = 0;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 315;
  this->lastPrim->slots[1].maxHeight = 13.0f;
  this->lastPrim->slots[1].rotStart = 90;
  this->lastPrim->slots[1].alphaB = 50;
  this->lastPrim->slots[1].alphaT = 1;
  this->lastPrim->slots[1].distance = 13.1f;
  this->lastPrim->slots[1].riseAngle = 50;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[1].height[height] = 0.0f;
    this->lastPrim->slots[1].flag1[height] = 0;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 315;
  this->lastPrim->slots[2].maxHeight = 11.0f;
  this->lastPrim->slots[2].rotStart = 180;
  this->lastPrim->slots[2].alphaB = 50;
  this->lastPrim->slots[2].alphaT = 1;
  this->lastPrim->slots[2].distance = 13.3f;
  this->lastPrim->slots[2].riseAngle = 45;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[2].height[height] = 0.0f;
    this->lastPrim->slots[2].flag1[height] = 0;
  }

  this->lastPrim->slots[3].life = 0;
}
// OFFSET: 0x00C42E80
// FUNCTION: fn_20140
void CRagEffect::BeginAsura2(int) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  int index;

  if (this->stateCnt == 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_ASURACASTING, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 4;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\soul_l.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\soul_u.tga", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\soul_o.tga", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\soul_s.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;

    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 0;
    }

    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = index * 20 - 60;
      this->lastPrim->slots[index].distance = 5.0f;
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].height[0] = static_cast<float>(-4 - index * 6);
      this->lastPrim->slots[index].flag1[0] = static_cast<char>(index);
      this->lastPrim->slots[index].flag1[4] = 2;

      for (int height = 1; height < 11; ++height) {
        this->lastPrim->slots[index].height[height] = 0.0f;
      }
    }
  }

  if (this->stateCnt == 21) {
    this->lastPrim = this->LaunchEffectPrim(PP_ASURACASTING, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 4;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\soul_k.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\soul_n.tga", 0, false, true, false);
    this->lastPrim->textures[2] = g_texMgr.Load("effect\\soul_i.tga", 0, false, true, false);
    this->lastPrim->textures[3] = g_texMgr.Load("effect\\soul_l.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;

    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 0;
    }

    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = index * 20 - 120;
      this->lastPrim->slots[index].distance = 5.0f;
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].height[0] = static_cast<float>(22 - index * 6);
      this->lastPrim->slots[index].flag1[0] = static_cast<char>(index);
      this->lastPrim->slots[index].flag1[4] = 2;

      for (int height = 1; height < 11; ++height) {
        this->lastPrim->slots[index].height[height] = 0.0f;
      }
    }
  }
}
// OFFSET: 0x00C57CA0
// FUNCTION: fn_20206
void CRagEffect::WhiteSparkStreak(char kind) {
  int limit = 0;
  CopyVector(this->placement.position, this->parent->placement.position);

  if (kind == 1) {
    limit = 2;
  } else if (kind == 3) {
    limit = 5;
  }

  if (this->stateCnt < 0 || this->stateCnt >= limit) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HITLINE3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;

    if (kind == 1) {
      this->lastPrim->slots[index].process = -ClampedRandom(11);
      this->lastPrim->slots[index].maxHeight = 0.1f;
      this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(ClampedRandom(51) + 125);
    } else if (kind == 3) {
      this->lastPrim->slots[index].process = -30 - ClampedRandom(41);
      this->lastPrim->slots[index].maxHeight = 0.07f;
      this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(ClampedRandom(121) + 125);
    } else {
      this->lastPrim->slots[index].process = -ClampedRandom(26);
      this->lastPrim->slots[index].maxHeight = 0.1f;

      if (kind >= 3) {
        this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(ClampedRandom(121) + 125);
      } else {
        this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(ClampedRandom(51) + 125);
      }
    }

    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    if (kind == 1) {
      this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(5)) + 5.0f;
      this->lastPrim->slots[index].vecTNow.y = 3.0f;
    } else {
      this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(6)) + 6.0f;
      if (kind == 3) {
        this->lastPrim->slots[index].vecTNow.y = 4.0f;
      } else {
        this->lastPrim->slots[index].vecTNow.y = 5.0f;
      }
    }

    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandom(7)) * 0.1f + 0.6f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;

    for (int height = 20; height >= 1; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }

    this->lastPrim->slots[index].alphaT = kind;

    if (kind == 1) {
      for (int step = 0; step < 10; ++step) {
        this->lastPrim->slots[index].height[0] += 6.0f;

        if (this->lastPrim->slots[index].height[0] > 180.0f) {
          this->lastPrim->slots[index].height[0] = 180.0f;
        }

        for (int layer = static_cast<int>(this->lastPrim->slots[index].vecTNow.y); layer >= 1; --layer) {
          this->lastPrim->slots[index].height[layer] = this->lastPrim->slots[index].height[layer - 1];
        }
      }
    }
  }
}
// OFFSET: 0x00C61C50
// FUNCTION: fn_20249
void CRagEffect::BlueRingWave() {
  if (this->stateCnt % 14 == 0) {
    CopyVector(this->placement.position, this->parent->placement.position);
    PlayEffectWaveAt<94>(*this, "effect\\EF_ReadyPortal.wav", 0.0f);
  }

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PORTAL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ADDITIVE;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 6.001f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 0.0f;
  this->lastPrim->slots[0].riseAngle = 2;
  this->lastPrim->slots[0].alphaT = 100;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[0].height[height] = 0.0f;
    this->lastPrim->slots[0].flag1[height] = 1;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = -10;
  this->lastPrim->slots[1].fullDisplayAngle = 360;
  this->lastPrim->slots[1].maxHeight = 6.001f;
  this->lastPrim->slots[1].rotStart = 25;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[1].distance = 0.0f;
  this->lastPrim->slots[1].riseAngle = 3;
  this->lastPrim->slots[1].alphaT = 100;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[1].height[height] = 0.0f;
    this->lastPrim->slots[1].flag1[height] = 1;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = -20;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 6.001f;
  this->lastPrim->slots[2].rotStart = 50;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].distance = 0.0f;
  this->lastPrim->slots[2].riseAngle = 4;
  this->lastPrim->slots[2].alphaT = 100;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[2].height[height] = 0.0f;
    this->lastPrim->slots[2].flag1[height] = 1;
  }

  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].alphaT = 1;
}
// OFFSET: 0x00C4A650
// FUNCTION: fn_20170
void CRagEffect::QuadRingStack(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING_2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ALPHA_BLEND;

  int slot = 0;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 40.0f;
  this->lastPrim->slots[slot].rotStart = 180;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 8.0f;
  this->lastPrim->slots[slot].riseAngle = 90;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }

  slot = 1;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 39.0f;
  this->lastPrim->slots[slot].rotStart = 270;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 7.9f;
  this->lastPrim->slots[slot].riseAngle = 90;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }

  slot = 2;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 38.0f;
  this->lastPrim->slots[slot].rotStart = 0;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 7.8f;
  this->lastPrim->slots[slot].riseAngle = 90;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }

  slot = 3;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 37.0f;
  this->lastPrim->slots[slot].rotStart = 90;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 7.7f;
  this->lastPrim->slots[slot].riseAngle = 90;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }
}

// OFFSET: 0x00C43430
// FUNCTION: fn_20141
void CRagEffect::BeginAsura(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    if (this->duration < 350) {
      this->duration = 350;
    }

    PlayEffectWaveAt<95>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 2);
    this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 2);
  }

  if (this->stateCnt == 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_ASURACASTING, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = 0;
    this->lastPrim->renderFlag |= 1u;
    this->lastPrim->renderFlag |= 5u;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    if (kind == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\asura3.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\asura2.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\asura1.tga", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\asura13.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\asura12.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\asura11.tga", 0, false, true, false);
    }

    this->lastPrim->size = 0.0f;

    int index;
    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 0;
    }

    for (index = 0; index < 3; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = index * 20 - 40;
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].flag1[0] = static_cast<char>(index);

      if (kind == 0) {
        this->lastPrim->slots[index].distance = 18.0f;
        this->lastPrim->slots[index].height[0] = static_cast<float>(-6 - index * 12);
        this->lastPrim->slots[index].flag1[4] = 0;
      } else {
        this->lastPrim->slots[index].distance = 24.0f;
        this->lastPrim->slots[index].height[0] = static_cast<float>(-8 - index * 16);
        this->lastPrim->slots[index].flag1[4] = 3;
      }

      for (int height = 1; height < 11; ++height) {
        this->lastPrim->slots[index].height[height] = 0.0f;
      }
    }
  }

  if (this->stateCnt == 21) {
    this->lastPrim = this->LaunchEffectPrim(PP_ASURACASTING, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = 0;
    this->lastPrim->renderFlag |= 1u;
    this->lastPrim->renderFlag |= 5u;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    if (kind == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\asura4.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\asura5.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\asura6.tga", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\asura14.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\asura15.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\asura16.tga", 0, false, true, false);
    }

    this->lastPrim->size = 0.0f;

    int index;
    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 0;
    }

    for (index = 0; index < 3; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = -40 - index * 20;
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].flag1[0] = static_cast<char>(index);

      if (kind == 0) {
        this->lastPrim->slots[index].distance = 18.0f;
        this->lastPrim->slots[index].height[0] = static_cast<float>(6 + index * 12);
        this->lastPrim->slots[index].flag1[4] = 0;
      } else {
        this->lastPrim->slots[index].distance = 24.0f;
        this->lastPrim->slots[index].height[0] = static_cast<float>(8 + index * 16);
        this->lastPrim->slots[index].flag1[4] = 3;
      }

      for (int height = 1; height < 11; ++height) {
        this->lastPrim->slots[index].height[height] = 0.0f;
      }
    }
  }
}
// OFFSET: 0x00C44290
// FUNCTION: fn_20143
void CRagEffect::QuadRingStackSized(const char* name, char kind) {
  if (this->duration < 70) {
    this->duration = 70;
  }

  CopyVector(this->placement.position, this->parent->placement.position);

  if (kind == 33) {
    kind = 0;
    this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING_3, vector3d{0.0f, 0.0f, 0.0f});
  } else {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING, vector3d{0.0f, 0.0f, 0.0f});
  }

  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = static_cast<float>(kind);

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 315;
  this->lastPrim->slots[0].maxHeight = 25.0f;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 180;
  this->lastPrim->slots[0].distance = 4.5f;
  this->lastPrim->slots[0].riseAngle = 70;

  int slot0 = 0;
  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot0].height[height] = 0.0f;
    this->lastPrim->slots[slot0].flag1[height] = 0;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 315;
  this->lastPrim->slots[1].alphaB = 180;
  this->lastPrim->slots[1].distance = 5.0f;
  this->lastPrim->slots[1].maxHeight = 22.0f;
  this->lastPrim->slots[1].rotStart = 90;
  this->lastPrim->slots[1].riseAngle = 57;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[1].height[height] = 0.0f;
    this->lastPrim->slots[1].flag1[height] = 0;
  }

  int slot2 = 2;
  this->lastPrim->slots[slot2].life = 1;
  this->lastPrim->slots[slot2].process = 0;
  this->lastPrim->slots[slot2].riseAngle = 45;
  this->lastPrim->slots[slot2].distance = 5.5f;
  this->lastPrim->slots[slot2].fullDisplayAngle = 315;
  this->lastPrim->slots[slot2].maxHeight = 19.0f;
  this->lastPrim->slots[slot2].rotStart = 180;
  this->lastPrim->slots[slot2].alphaB = 180;
  this->lastPrim->slots[slot2].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot2].height[height] = 0.0f;
    this->lastPrim->slots[slot2].flag1[height] = 0;
  }

  int slot3 = 3;
  this->lastPrim->slots[slot3].life = 1;
  this->lastPrim->slots[slot3].process = 0;
  this->lastPrim->slots[slot3].distance = 4.0f;
  this->lastPrim->slots[slot3].riseAngle = 89;
  this->lastPrim->slots[slot3].vecBNow.y = 0.0f;
  this->lastPrim->slots[slot3].fullDisplayAngle = 360;
  this->lastPrim->slots[slot3].maxHeight = 250.0f;
  this->lastPrim->slots[slot3].rotStart = 0;
  this->lastPrim->slots[slot3].alphaB = 70;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot3].height[height] = 0.0f;
    this->lastPrim->slots[slot3].flag1[height] = 0;
  }
}

// OFFSET: 0x00C649E0
// FUNCTION: fn_20263
void CRagEffect::Sakura() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if ((this->stateCnt & 1) != 0 || this->stateCnt >= 300) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SAKURA, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].maxHeight = static_cast<float>(ClampedRandom(2) + 2) * 0.1f;
  this->lastPrim->size = static_cast<float>(ClampedRandom(6) + 22) / 100.0f;
  this->lastPrim->slots[0].height[0] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[1] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[3] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].vecBPre.x = static_cast<float>(ClampedRandom(300)) + this->placement.position.x - 150.0f;
  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 200.0f;
  this->lastPrim->slots[0].vecBPre.z = static_cast<float>(ClampedRandom(300)) + this->placement.position.z - 150.0f;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->alpha = 200.0f;
  this->lastPrim->SetSpriteName("이팩트\\sakura01.spr");
  this->lastPrim->SetActionName("이팩트\\sakura01.act");
  this->lastPrim->SetAction(ClampedRandom(3), 36, 0);
  this->lastPrim->InitSegment();
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C47F70
// FUNCTION: fn_20161
void CRagEffect::CHIMTO(char flag) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  if (flag == 0) {
    PlayEffectWaveAt<96>(*this, "effect\\mon_\uce68\ud22c\uacbd.wav", 0.0f);
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHIMTO, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].maxHeight = 0.0f;
  this->lastPrim->slots[0].vecBPre.x = this->deltaPos.x;
  this->lastPrim->slots[0].vecBPre.y = this->deltaPos.y - 0.0f;
  this->lastPrim->slots[0].vecBPre.z = this->deltaPos.z;

  if (flag == 0) {
    this->lastPrim->alpha = 200.0f;
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\uce68\ud22c\uacbd_.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\uce68\ud22c\uacbd_.act");
    this->lastPrim->animSpeed = 2;
    this->lastPrim->size = 2.5f;
  } else if (flag == 1) {
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\wink.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\wink.act");
    this->lastPrim->animSpeed = 6;
    this->lastPrim->size = 1.0f;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->pattern |= 0x200u;
  } else if (flag == 2) {
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\fvoice.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\fvoice.act");
    this->lastPrim->animSpeed = 6;
    this->lastPrim->size = 1.0f;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->pattern |= 0x200u;
  } else if (flag == 12) {
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\ud5cc\ub4dc\ub808\ub4dc\uc2a4\ud53c\uc5b4.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\ud5cc\ub4dc\ub808\ub4dc\uc2a4\ud53c\uc5b4.act");
    this->lastPrim->animSpeed = 6;
    this->lastPrim->size = 1.0f;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->pattern |= 0x200u;
  } else if (flag == 13) {
    this->lastPrim->SetSpriteName("\uc774\ud329\ud2b8\\\uc708\ub4dc\ucee4\ud130.spr");
    this->lastPrim->SetActionName("\uc774\ud329\ud2b8\\\uc708\ub4dc\ucee4\ud130.act");
    this->lastPrim->animSpeed = 6;
    this->lastPrim->size = 1.0f;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->pattern |= 0x200u;
  }

  std::int16_t angle;
  this->lastPrim->Get_Angle(this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z, &angle);
  const CView* camera = g_modeMgr.GetGameMode()->camera;
  angle = static_cast<std::int16_t>(static_cast<int>(camera->camera.yaw) + angle) % 360;
  if (angle < 0) {
    angle += 360;
  }

  this->lastPrim->renderFlag |= 0x200u;

  if (angle >= 180 && angle < 270) {
    this->lastPrim->SetAction(0, 16, 1);
  } else if (angle >= 90 && angle < 180) {
    this->lastPrim->SetAction(1, 16, 1);
  } else if (angle >= 0 && angle < 90) {
    this->lastPrim->SetAction(2, 16, 1);
  } else {
    this->lastPrim->SetAction(3, 16, 1);
  }
  this->lastPrim->InitSegment();
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C66F60
// FUNCTION: fn_20277
void CRagEffect::TANJI() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<97>(*this, "effect\\mon_\ud0c4\uc9c0\uc2e0\ud1b5.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_SHIELDBOOMERANG, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\blue_ivy.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  const float dx = this->deltaPos.x - this->placement.position.x;
  const float dz = this->deltaPos.z - this->placement.position.z;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = -15;
  this->lastPrim->slots[0].maxHeight = SquareRoot(dx * dx + dz * dz);
  this->lastPrim->slots[0].distance = this->count * 0.4f + 2.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 5;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 8.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].height[1] = 2.0f;
  this->lastPrim->slots[0].height[2] =
    (this->lastPrim->slots[0].height[1] / this->lastPrim->slots[0].maxHeight) * (this->deltaPos.y - this->placement.position.y);
  this->lastPrim->slots[0].fullDisplayAngle = 0;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[1] = 0;
  this->lastPrim->slots[0].flag1[2] = 1;
  this->lastPrim->slots[0].height[7] = 0.0f;
  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C54420
// FUNCTION: fn_20197
void CRagEffect::Gravitation() {
  if (this->stateCnt != 0) {
    return;
  }

  g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);

  const vector3d origin{0.0f, 0.0f, 0.0f};
  for (int z = -10; z < 15; z += 5) {
    for (int x = -10; x < 15; x += 5) {
      for (int i = 0; i < 4; ++i) {
        this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN2, origin);
        this->lastPrim->pattern = 1;
        const int angle = ClampedRandom(360);
        rand();
        ClientSine(angle);
        ClientCosine(angle);
        vector3d& drift = this->lastPrim->deltaPos2;
        drift.x = static_cast<float>(x);
        drift.y = 10.0f;
        drift.z = static_cast<float>(z);
        this->lastPrim->duration = 250;
        this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 300) / 100.0f;
        this->lastPrim->heightSize = 18.0f;
        this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
        this->lastPrim->latitude = static_cast<float>(ClampedRandom(40) + 60);
        this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
        this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
        CEffectPrim& center = *this->lastPrim;
        center.rotTransform = center.transform;
        this->lastPrim->speed = 1.0f;
        this->lastPrim->accel = 0.01f;
        this->lastPrim->alpha = 20.0f;
        this->lastPrim->chCnt = 15;
        this->lastPrim->changePoint = 12;
        this->lastPrim->changeSpeed = -1.2f;
        this->lastPrim->changeAccel = 0.0f;
        this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
        this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
        if (i < 2) {
          this->lastPrim->textures[0] = g_texMgr.Load("effect\\stone.bmp", 0, false, true, false);
        } else {
          this->lastPrim->textures[0] = g_texMgr.Load("effect\\ice.tga", 0, false, true, false);
        }
      }
    }
  }
}


// INLINED
static void SetAniClipCorners(RenderVertex* vertices, const EZeffectTransform& transform) {
  if (transform.ax[0] < transform.ax[1]) {
    vertices[1].x = transform.ax[0];
    vertices[1].u = transform.u;
    vertices[3].x = transform.ax[1];
    vertices[3].u = transform.u + transform.us;
    vertices[0].x = transform.ax[3];
    vertices[0].u = transform.u;
    vertices[2].x = transform.ax[2];
    vertices[2].u = transform.u + transform.us;
  } else {
    vertices[1].x = transform.ax[1];
    vertices[1].u = transform.u + transform.us;
    vertices[3].x = transform.ax[0];
    vertices[3].u = transform.u;
    vertices[0].x = transform.ax[2];
    vertices[0].u = transform.u + transform.us;
    vertices[2].x = transform.ax[3];
    vertices[2].u = transform.u;
  }

  if (transform.ay[1] < transform.ay[2]) {
    vertices[3].y = transform.ay[1];
    vertices[3].v = transform.v;
    vertices[2].y = transform.ay[2];
    vertices[2].v = transform.v + transform.vs;
    vertices[1].y = transform.ay[0];
    vertices[1].v = transform.v;
    vertices[0].y = transform.ay[3];
    vertices[0].v = transform.v + transform.vs;
  } else {
    vertices[3].y = transform.ay[2];
    vertices[3].v = transform.v + transform.vs;
    vertices[2].y = transform.ay[1];
    vertices[2].v = transform.v;
    vertices[1].y = transform.ay[3];
    vertices[1].v = transform.v + transform.vs;
    vertices[0].y = transform.ay[0];
    vertices[0].v = transform.v;
  }
}

// OFFSET: 0x00C37D10
// FUNCTION: fn_20097
void CRagEffect::Render(int argument) {
  const matrix& view = *reinterpret_cast<const matrix*>(argument);
  if (!g_session.IsEffectRenderEnabled() || !this->PartyEffectVisible() ||
      !this->resourceData || !this->parent) {
    return;
  }

  int index = 0;
  for (int layer = 1; layer < this->resourceData->clipCount; ++layer) {
    if (this->layerDrawn[layer]) {
      this->RenderAniClip(&this->resourceData->clips[layer], &this->transforms[layer], index, view);
      index += 2;
    }
  }
}

// OFFSET: 0x00C37DC0
// FUNCTION: fn_20098
void CRagEffect::RenderAniClip(EZeffectClip* clip, const EZeffectTransform* transform, int, const matrix& view) {
  float screenX;
  float screenY;
  float rhw;
  g_renderer->ProjectViewport(&this->parent->placement.position.x, view.values, &screenX, &screenY, &rhw);
  const float scale = g_renderer->ScaleDistance(rhw);

  RenderPrimitive* primitive = static_cast<PrimitivePoolAccess&>(g_renderer->primitives).AcquireLocal();
  RenderVertex* vertices = primitive->vertices;
  SetAniClipCorners(vertices, *transform);

  const int frame = static_cast<int>(transform->aniframe);
  CTexture* texture = clip->Texture(frame < 0 ? 0 : frame);
  const float scaleU = static_cast<float>(texture->ImageWidth()) / static_cast<float>(texture->TextureWidth());
  const float scaleV = static_cast<float>(texture->ImageHeight()) / static_cast<float>(texture->TextureHeight());

  vertices[0].u *= scaleU;
  vertices[0].v *= scaleV;
  vertices[1].u *= scaleU;
  vertices[1].v *= scaleV;
  vertices[2].u *= scaleU;
  vertices[2].v *= scaleV;
  vertices[3].u *= scaleU;
  vertices[3].v *= scaleV;

  const float sine = ClientSin(static_cast<float>(transform->rz / 2.8444444444444) / 180.0f * 3.141592f);
  const float cosine = ClientCos(static_cast<float>(transform->rz / 2.8444444444444) / 180.0f * 3.141592f);

  for (int i = 0; i < 4; ++i) {
    const float tx = vertices[i].x;
    const float ty = vertices[i].y;
    const float rx = tx * cosine - ty * sine;
    const float rotated = tx * sine + ty * cosine;
    vertices[i].x = ((transform->x - 320.0f) + rx) * scale + this->tlvertX;

    if (g_session.IsScreenShakeActive()) {
      const float shake = screenY - this->tlvertY;
      vertices[i].y = (this->tlvertY - ((transform->y - 240.0f) + rotated) * scale) + (shake + shake);
    } else {
      vertices[i].y = ((transform->y - 240.0f) + rotated) * scale + this->tlvertY;
    }
  }

  const int red = static_cast<unsigned char>(static_cast<int>(transform->crR));
  const int green = static_cast<unsigned char>(static_cast<int>(transform->crG));
  const int blue = static_cast<unsigned char>(static_cast<int>(transform->crB));
  const std::uint32_t color = ((((((static_cast<int>(transform->crA) << 8) + red) << 8) + green) << 8) + blue);

  vertices[0].diffuse = color;
  vertices[1].diffuse = color;
  vertices[2].diffuse = color;
  vertices[3].diffuse = color;

  vertices[0].specular = 0xFFFFFFFF;
  vertices[1].specular = 0xFFFFFFFF;
  vertices[2].specular = 0xFFFFFFFF;
  vertices[3].specular = 0xFFFFFFFF;

  vertices[0].z = 3.102122e-05f;
  vertices[1].z = 3.102122e-05f;
  vertices[2].z = 3.102122e-05f;
  vertices[3].z = 3.102122e-05f;

  vertices[0].rhw = rhw;
  vertices[1].rhw = rhw;
  vertices[2].rhw = rhw;
  vertices[3].rhw = rhw;

  primitive->texture = texture;
  primitive->sourceBlend = transform->srcalpha;
  primitive->destinationBlend = transform->destalpha;
  primitive->textureMode = transform->mtpreset;
  g_renderer->Submit(primitive, RSF_ALPHA | RSF_CUSTOM_BLEND);
}

// OFFSET: 0x00C38AD0
// FUNCTION: fn_20099
__declspec(safebuffers) void CRagEffect::SandScatter() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt >= 60 || (this->stateCnt & 1) != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->pattern = 8;
  this->lastPrim->duration = this->duration - ClampedRandom(100);
  this->lastPrim->speed = static_cast<float>(ClampedRandom(300) + 260) / 100.0f;
  this->lastPrim->longitude = static_cast<float>(ClampedRandom(15) + 130);
  this->lastPrim->widthSize = 30.0f;
  this->lastPrim->heightSize = 30.0f;
  this->lastPrim->deltaPos2.x = static_cast<float>(ClampedRandom(640) - 500);
  this->lastPrim->deltaPos2.y = static_cast<float>(ClampedRandom(50) - 240);
  this->lastPrim->chCnt = ClampedRandom(10) + 10;
  this->lastPrim->alpha = 128.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\sand1.bmp", 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
}

// OFFSET: 0x00C38D80
// FUNCTION: fn_20100
void CRagEffect::SendMsg(CGameObject* sender, std::int64_t message, std::int64_t first, std::int64_t second, std::int64_t third) {
  switch (message) {
  case AM_CHILD_DEAD:
    if (first == 0) {
      if (sender == nullptr) {
        break;
      }
      for (auto it = this->primList.begin(), end = this->primList.end(); it != end; ++it) {
        if (static_cast<CGameObject*>(*it) == sender) {
          this->primList.erase(it);
          return;
        }
      }
    } else {
      for (auto it = this->primList.begin(); it != this->primList.end(); ++it) {
        (*it)->HandleMasterMessage(nullptr, 24, 0, 0, 0, 0, 0, 0, 0);
      }
      this->primList.erase(this->primList.begin(), this->primList.end());
    }
    break;
  case AM_SETPARAM: {
    const float* param = reinterpret_cast<const float*>(static_cast<std::intptr_t>(first));
    for (int i = 0; i < 4; ++i) {
      this->param[i] = param[i];
    }
    break;
  }
  case AM_MASTER_DEAD:
    this->parent = nullptr;
    break;
  case AM_EFFECT_LOOP_COUNT:
    if (first == EF_CHOOKGI_FIRE) {
      this->lastPrim->isChangeProcessed = static_cast<std::uint32_t>(second);
    }
    if (first == EF_CHOOKGI_WIND) {
      this->lastPrim->isChangeProcessed = static_cast<std::uint32_t>(second);
    }
    if (first == EF_CHOOKGI_WATER) {
      this->lastPrim->isChangeProcessed = static_cast<std::uint32_t>(second);
    }
    if (first == EF_CHOOKGI_GROUND) {
      this->lastPrim->isChangeProcessed = static_cast<std::uint32_t>(second);
    }
    break;
  case AM_SETCOUNT:
    if (first == SETCOUNT_EFFECT_COLOR) {
      if (second == EF_TWOHANDQUICKEN) {
        this->placement.position.x = 200.0f;
        this->placement.position.y = 200.0f;
        this->placement.position.z = 0.0f;
      } else if (second == EF_OVERTHRUST) {
        this->placement.position.x = 250.0f;
        this->placement.position.y = 150.0f;
        this->placement.position.z = 150.0f;
      } else if (second == EF_SPEARQUICKEN) {
        this->placement.position.x = 200.0f;
        this->placement.position.y = 200.0f;
        this->placement.position.z = 0.0f;
      } else if (second == EF_ENERGYCOAT) {
        this->placement.position.x = 180.0f;
        this->placement.position.y = 180.0f;
        this->placement.position.z = 250.0f;
      } else if (second == EF_FASTMOVE) {
        this->placement.position.x = 250.0f;
        this->placement.position.y = 250.0f;
        this->placement.position.z = 250.0f;
        this->duration = static_cast<int>(third);
      } else if (second == EF_MAKEHALLU || second == EF_MAKEHALLU2 || second == EF_MAKEFEINT) {
        this->placement.position.x = 250.0f;
        this->placement.position.y = 250.0f;
        this->placement.position.z = 250.0f;
      } else if (second == EF_SC_ESCAPE) {
        const float* position = reinterpret_cast<const float*>(static_cast<std::intptr_t>(third));
        this->deltaPos.x = position[0];
        this->deltaPos.y = position[1];
        this->deltaPos.z = position[2];
        this->duration = 20;
      }
    } else if (first == SETCOUNT_EFFECT_COLOR_RESET) {
      if (second == EF_OVERTHRUST) {
        this->placement.position.x = -1.0f;
        this->placement.position.y = -1.0f;
        this->placement.position.z = -1.0f;
      } else if (second == EF_TWOHANDQUICKEN) {
        this->placement.position.x = -2.0f;
        this->placement.position.y = -2.0f;
        this->placement.position.z = -2.0f;
      }
    } else {
      this->count = static_cast<int>(first);
      if (this->count > 50) {
        this->count = 50;
      }
    }
    break;
  case AM_SETPOS:
    if (first != 0) {
      const float* position = reinterpret_cast<const float*>(static_cast<std::intptr_t>(first));
      this->deltaPos.x = position[0];
      this->deltaPos.y = position[1];
      this->deltaPos.z = position[2];
    }
    if (second != 0) {
      const float* position = reinterpret_cast<const float*>(static_cast<std::intptr_t>(second));
      this->deltaPos2.x = position[0];
      this->deltaPos2.y = position[1];
      this->deltaPos2.z = position[2];
    }
    break;
  case AM_SET_DURATION:
    this->SetStateDuration(static_cast<int>(first));
    break;
  case AM_CHANGE_COLOR:
    this->colorChannels[0] = static_cast<std::int32_t>(first);
    this->colorChannels[1] = static_cast<std::int32_t>(second);
    this->colorChannels[2] = static_cast<int>(third);
    break;
  }
}

// OFFSET: 0x00C39460
// FUNCTION: fn_20101
__declspec(safebuffers) void CRagEffect::Sight() {
  CopyVector(this->placement.position, this->parent->placement.position);
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if ((this->stateCnt & 1) != 0) {
    return;
  }

  const int angle = static_cast<int>(this->stateCnt * -5.0f);
  const float sine = ClientSine(angle);
  const float cosine = ClientCosine(angle);
  GetRadian(angle);
  const float radius = 15.0f;

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 20;
  vector3d& upper = this->lastPrim->deltaPos2;
  upper.x = radius * sine;
  upper.y = -20.0f;
  upper.z = -radius * cosine;
  this->lastPrim->deltaPosAccel.y = 0.1f;
  this->lastPrim->animSpeed = 3;
  this->lastPrim->size = 2.5f;
  this->lastPrim->sizeSpeed = -0.1f;
  this->lastPrim->alpha = 150.0f;
  this->lastPrim->alphaSpeed = -3.0f;
  this->lastPrim->SetSpriteName("이팩트\\Sight.spr");
  this->lastPrim->SetActionName("이팩트\\Sight.act");
  this->lastPrim->InitSegment();

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 20;
  vector3d& shadow = this->lastPrim->deltaPos2;
  shadow.x = radius * sine;
  shadow.y = 0.0f;
  shadow.z = -radius * cosine;
  this->lastPrim->animSpeed = 2;
  this->lastPrim->size = 1.5f;
  this->lastPrim->sizeSpeed = -0.06f;
  this->lastPrim->alpha = 120.0f;
  this->lastPrim->alphaSpeed = -1.0f;
  this->lastPrim->SetSpriteName("Shadow.spr");
  this->lastPrim->SetActionName("Shadow.act");
  this->lastPrim->InitSegment();
}
// OFFSET: 0x00C3D190
// FUNCTION: fn_20115
__declspec(safebuffers) void CRagEffect::AlphaCenterRise() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;

  if (this->stateCnt == 0) {
    const vector3d origin{0.0f, 0.0f, 0.0f};
    for (int i = 20; i != 0; --i) {
      this->lastPrim = this->LaunchEffectPrim(PP_2DFLASH, origin);
      this->lastPrim->duration = 40;
      this->lastPrim->deltaPos2.y = -40.0f;
      this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
      this->lastPrim->longSpeed = static_cast<float>(ClampedRandom(60) + 10) / 10.0f;
      const float accel = -(this->lastPrim->longSpeed / static_cast<float>(this->lastPrim->duration));
      this->lastPrim->longAccel = accel / 1.5f;
      this->lastPrim->arcAngle = static_cast<float>(ClampedRandom(25) + 5) / 10.0f;
      this->lastPrim->heightSize = static_cast<float>(ClampedRandom(40) + 20);
      this->lastPrim->heightSpeed = static_cast<float>(ClampedRandom(30) + 20) / 10.0f;
      this->lastPrim->alpha = 0.0f;
      this->lastPrim->maxAlpha = 200.0f;
      this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - this->lastPrim->duration / 3;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("EFFECT\\alpha_center.tga", 0, false, true, false);
    }

    return;
  }

  if (this->stateCnt == 35 && this->parent != nullptr) {
    this->parent->SendMsg(nullptr, AM_MAKE_SMOKE_FFECT, 0, 0, 0, 0, 0, 0);
  }
}
// OFFSET: 0x00C36710
// FUNCTION: fn_20093
bool CRagEffect::Potion_Awakening() {
  if (this->stateCnt == 0) {
    this->parent->SendMsg(nullptr, AM_CHANGE_COLOR, 250, 250, 200, 0, 0, 0);
    this->PotionPillar(1.0f, 50);
  }

  if (this->stateCnt == 18) {
    g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_SHORT, 0, 0, 0);
  }

  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt >= 13 && this->stateCnt <= 109 && this->stateCnt % 4 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 40;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    CEffectPrim& spot = *this->lastPrim;
    const vector3d forward{0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 2)};
    MatrixMult(spot.deltaPos2, forward, spot.transform.values);
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 20) / 60.0f;
    this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
    this->lastPrim->heightSize = 0.2f;
    this->lastPrim->red = 240;
    this->lastPrim->green = 240;
    this->lastPrim->blue = 120;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 180.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }

  this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
  if (this->stateCnt > 150) {
    this->parent->SendMsg(nullptr, AM_RETURN_COLOR, 0, 0, 0, 0, 0, 0);
    return false;
  }

  return true;
}
// OFFSET: 0x00C3C4E0
// FUNCTION: fn_20110
void CRagEffect::StatusIconColumn() {
  if (g_renderer == nullptr) {
    return;
  }

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
  }

  if (this->count != 0) {
    this->count = 0;
    this->stateCnt = 0;
    this->SendMsg(nullptr, AM_CHILD_DEAD, 100, 0, 0);
  }

  if (this->stateCnt != 0) {
    return;
  }

  int foundCount = 0;
  int offsetX = 0;
  int offsetY = 0;
  const int limit = g_renderer->viewport.height - 50;
  int row = 0;

  for (int index = 0; index < 100; ++index) {
    g_session.m_statusIconIds[index] = -1;
  }

  int type = STATUS_ICON_PRIORITY_GOLD - 1;
  while (type < STATUS_ICON_PRIORITY_UNKNOWN_5) {
    ++type;
    for (auto it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end(); ++it) {
      int id = it->id;
      const char* texture = g_session.GetEFSTImgFileName(id, type);
      if (id == EFST_MOVHASTE_INFINITY) {
        id = EFST_INC_AGI;
      }

      if (texture == nullptr) {
        continue;
      }

      bool known = false;
      if (foundCount > 0) {
        int index = 0;
        int* ids = g_session.m_statusIconIds - 1;
        do {
          ++ids;
          ++index;
          if (id == *ids) {
            known = true;
            break;
          }
        } while (index < foundCount);
      }

      if (known) {
        continue;
      }

      this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
      this->lastPrim->useRenderFlag[0] = 1;
      this->lastPrim->pattern = 4;
      this->lastPrim->render.curMotion = 0;
      this->lastPrim->duration = 99999999;
      this->lastPrim->widthSize = 16.0f;
      this->lastPrim->heightSize = 16.0f;

      if (row * 35 + 150 >= limit) {
        row = 0;
        offsetY = 35;
        offsetX -= 45;
      } else {
        offsetY += 35;
      }

      this->lastPrim->deltaPos2.x = static_cast<float>(g_renderer->viewport.width - 32 + offsetX);
      this->lastPrim->deltaPos2.y = static_cast<float>(offsetY + 150);
      this->lastPrim->slots[0].life = 98;
      this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(id);
      this->lastPrim->totalTexture = 2;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load(texture, 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);

      if (foundCount < 99) {
        g_session.m_statusIconIds[foundCount] = id;
        ++foundCount;
        ++row;
      }
    }
  }
}
// OFFSET: 0x00C3CC70
// FUNCTION: fn_20113
bool CRagEffect::StormGust() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<98>(*this, "effect\\wizard_stormgust.wav", 0.0f);
  }

  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) == 0 && this->stateCnt % 29 == 0 && this->stateCnt > 30 &&
      this->stateCnt <= 150) {
    for (int count = 0; count < 2; ++count) {
      const float degree = static_cast<float>(ClampedRandom(360));
      const float radius = static_cast<float>(ClampedRandom(25) + 3);
      this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = 215 - this->stateCnt;
      this->lastPrim->pattern |= 1u;

      const float angle = static_cast<float>(ClampedRandom(360));
      const float sine = ClientSine(static_cast<int>(angle));
      const float cosine = ClientCosine(static_cast<int>(angle));
      vector3d& drift = this->lastPrim->deltaPos2;
      drift.x = radius * sine;
      drift.y = 20.0f;
      drift.z = -radius * cosine;
      this->lastPrim->size = static_cast<float>(ClampedRandom(100) + 400) / 100.0f;
      this->lastPrim->heightSize = 20.0f;
      this->lastPrim->longitude = degree;
      this->lastPrim->latitude = 100.0f;

      this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
      this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
      CEffectPrim& copy = *this->lastPrim;
      copy.rotTransform = copy.transform;

      this->lastPrim->speed = 1.5f;
      this->lastPrim->accel = 0.0f;
      this->lastPrim->alpha = 250.0f;
      this->lastPrim->chCnt = 3;
      this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ice.tga", 0, false, true, false);
    }
  }

  return this->EZ2STROnlyEffect();
}

// OFFSET: 0x00C0F7E0
// FUNCTION: fn_20031
__declspec(safebuffers) void CRagEffect::DecAgility() {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex screen{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, screen);
  this->tlvertX = screen.x;
  this->tlvertY = screen.y;
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    PlayEffectWaveAt<99>(*this, "effect\\EF_DecAgility.wav", 0.0f);

    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->deltaPos2.y -= 80.0f;
    this->lastPrim->longitude = 180.0f;
    this->lastPrim->speed = 1.0f;
    CEffectPrim& banner = *this->lastPrim;
    banner.accel = -(banner.speed / static_cast<float>(banner.duration));
    this->lastPrim->widthSize = 40.0f;
    this->lastPrim->heightSize = 10.0f;
    this->lastPrim->alpha = 0.0f;
    this->lastPrim->maxAlpha = 200.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 15.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 15;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\slow.bmp", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }

  if ((this->stateCnt & 1) != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 50;

  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));

  CEffectPrim& placed = *this->lastPrim;
  const vector3d forward{0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 2)};
  MatrixMult(placed.deltaPos2, forward, placed.transform.values);
  this->lastPrim->deltaPos2.y -= 20.0f;

  this->lastPrim->transform.MakeXRotation(GetRadian(-90));

  this->lastPrim->accel = 0.015f;
  this->lastPrim->widthSize = static_cast<float>(ClampedRandom(60) + 30) / 10.0f;
  this->lastPrim->heightSize = 0.18f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 200.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
  this->lastPrim->slots[0].life = 0;
}

// OFFSET: 0x00C0FD10
// FUNCTION: fn_20032
void CRagEffect::TexturedSkillAura(char type) {
  if (this->stateCnt == 0) {
    const vector3d& playerPosition = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
    if (type == 0) {
      g_soundMgr->PlayWave(
        "effect\\hunter_detecting.wav", this->placement.position.x - playerPosition.x, 0.0f, this->placement.position.z - playerPosition.z,
        250, 40, 1.0f, 0
      );
    } else if (type == 2) {
      g_soundMgr->PlayWave(
        "effect\\priest_benedictio.wav", this->placement.position.x - playerPosition.x, 0.0f, this->placement.position.z - playerPosition.z,
        250, 40, 1.0f, 0
      );
    } else if (type == 4) {
      g_soundMgr->PlayWave(
        "effect\\cru_grand cross.wav", this->placement.position.x - playerPosition.x, 0.0f, this->placement.position.z - playerPosition.z,
        250, 40, 1.0f, 0
      );
    } else if (type == 5) {
      g_soundMgr->PlayWave(
        "effect\\ANALYZE.wav", this->placement.position.x - playerPosition.x, 0.0f, this->placement.position.z - playerPosition.z, 250, 40,
        1.0f, 0
      );
    }
  }

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 57;
  this->lastPrim->widthSpeed = 1.5f;
  this->lastPrim->heightSpeed = 1.5f;
  this->lastPrim->widthAccel = this->lastPrim->widthSpeed / 14.0f;
  this->lastPrim->heightAccel = this->lastPrim->heightSpeed / 14.0f;
  this->lastPrim->deltaPos2.y = -7.0f;
  this->lastPrim->speed3d.y = -0.5f;
  this->lastPrim->roll = 90.0f;

  if (type == 3 || type == 6) {
    this->lastPrim->changePoint = 10;
    this->lastPrim->fadeOutCnt = 30;
  } else {
    this->lastPrim->changePoint = 17;
    this->lastPrim->fadeOutCnt = 40;
  }

  if (type == 4) {
    this->lastPrim->red = 0xff;
    this->lastPrim->blue = 0x8c;
    this->lastPrim->green = 0x8c;
  } else if (type == 5) {
    this->lastPrim->red = 0xd2;
    this->lastPrim->blue = 0xd2;
    this->lastPrim->green = 0xfa;
  } else if (type == 6) {
    this->lastPrim->red = 10;
    this->lastPrim->blue = 10;
    this->lastPrim->green = 10;
  } else if (type == 7) {
    this->lastPrim->red = 0xfa;
    this->lastPrim->blue = 0x8c;
    this->lastPrim->green = 0xd2;
  } else if (type == 8) {
    this->lastPrim->red = 0x8c;
    this->lastPrim->blue = 0x8c;
    this->lastPrim->green = 0xff;
  }

  this->lastPrim->changeWidthSpeed = 0.1f;
  this->lastPrim->changeHeightSpeed = 0.1f;
  this->lastPrim->changeWidthAccel = this->lastPrim->changeWidthSpeed / 30.0f;
  this->lastPrim->changeHeightAccel = this->lastPrim->changeHeightSpeed / 30.0f;
  this->lastPrim->deltaPos2.y = -5.0f;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\fashasha.tga", 0, false, true, false);
}

// OFFSET: 0x00C5F010
// FUNCTION: fn_20242
void CRagEffect::VioletRingCloud(char type) {
  int i;
  if (this->stateCnt == 0) {
    g_modeMgr.GetGameMode();
    CEffectPrim* prim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim = prim;
    prim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    if (type == 3) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_red.tga", 0, false, true, false);
      this->lastPrim->size = 10.0f;
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_violet.tga", 0, false, true, false);
      this->lastPrim->size = 4.0f;
    }

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 50.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 4.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 1400;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 1;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 50.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 3.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 1400;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 1;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 50.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 2.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 1400;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 1;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 0;
  }

  if (this->stateCnt == 1) {
    this->placement.position = this->parent->placement.position;
    g_modeMgr.GetGameMode();
    CEffectPrim* prim = this->LaunchEffectPrim(PP_PORTAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim = prim;
    prim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    if (type == 3) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_red.tga", 0, false, true, false);
      this->lastPrim->size = TEI_RECT_ROSE_PINK;
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
      this->lastPrim->size = TEI_RECT_SOFT_BLUE;
    }

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 6.001f;
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 0.0f;
    this->lastPrim->slots[slot].riseAngle = 2;
    this->lastPrim->slots[slot].alphaT = 3111;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 1;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    if (type == 3) {
      this->lastPrim->slots[slot].process = -20;
    } else {
      this->lastPrim->slots[slot].process = -10;
    }
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 6.001f;
    this->lastPrim->slots[slot].rotStart = 25;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 0.0f;
    this->lastPrim->slots[slot].riseAngle = 3;
    this->lastPrim->slots[slot].alphaT = 3111;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 1;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    if (type == 3) {
      this->lastPrim->slots[slot].process = -40;
    } else {
      this->lastPrim->slots[slot].process = -20;
    }
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 6.001f;
    this->lastPrim->slots[slot].rotStart = 50;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 0.0f;
    this->lastPrim->slots[slot].riseAngle = 4;
    this->lastPrim->slots[slot].alphaT = 3111;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 1;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 0;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].alphaT = type;
  }

  if (this->stateCnt == 2) {
    CEffectPrim* prim = this->LaunchEffectPrim(PP_WIND, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim = prim;
    prim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
    if (type == 3) {
      this->lastPrim->size = TEI_RECT_ROSE_PINK;
    } else {
      this->lastPrim->size = TEI_RECT_SOFT_BLUE;
    }

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].maxHeight = 1.5f;
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 9.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 0;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].maxHeight = 3.5f;
    this->lastPrim->slots[slot].rotStart = 90;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 7.5f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 0;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].maxHeight = 5.5f;
    this->lastPrim->slots[slot].rotStart = 180;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 6.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 0;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].maxHeight = 7.5f;
    this->lastPrim->slots[slot].rotStart = 270;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 4.5f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 0;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }
  }
}


// OFFSET: 0x00C41690
// FUNCTION: fn_20137
void CRagEffect::TexturedRisingRing(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position.x = parent.placement.position.x;
  this->placement.position.y = parent.placement.position.y;
  this->placement.position.z = parent.placement.position.z;

  if (this->stateCnt == 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING_5, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = TEI_RECT_DARK_GRAY_ALPHA_BLEND;

    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].process = 0;
    this->lastPrim->slots[0].fullDisplayAngle = 360;
    this->lastPrim->slots[0].rotStart = 270;
    this->lastPrim->slots[0].alphaB = 0;
    this->lastPrim->slots[0].distance = 2.5f;
    this->lastPrim->slots[0].maxHeight = this->lastPrim->slots[0].distance;
    this->lastPrim->slots[0].riseAngle = 53;
    this->lastPrim->slots[0].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[0].height[i] = 0.0f;
      this->lastPrim->slots[0].flag1[i] = 0;
    }

    int slot1 = 1;
    this->lastPrim->slots[slot1].life = 1;
    this->lastPrim->slots[slot1].process = 0;
    this->lastPrim->slots[slot1].fullDisplayAngle = 360;
    this->lastPrim->slots[slot1].rotStart = 0;
    this->lastPrim->slots[slot1].alphaB = 0;
    this->lastPrim->slots[slot1].distance = 5.0f;
    this->lastPrim->slots[slot1].maxHeight = this->lastPrim->slots[slot1].distance;
    this->lastPrim->slots[slot1].riseAngle = 60;
    this->lastPrim->slots[slot1].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot1].height[i] = 0.0f;
      this->lastPrim->slots[slot1].flag1[i] = 0;
    }

    this->lastPrim->slots[2].life = 1;
    this->lastPrim->slots[2].process = 0;
    this->lastPrim->slots[2].fullDisplayAngle = 360;
    this->lastPrim->slots[2].rotStart = 90;
    this->lastPrim->slots[2].alphaB = 0;
    this->lastPrim->slots[2].distance = 7.5f;
    this->lastPrim->slots[2].maxHeight = this->lastPrim->slots[2].distance;
    this->lastPrim->slots[2].riseAngle = 55;
    this->lastPrim->slots[2].vecBNow.y = 0.0f;
    int slot2 = 2;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot2].height[i] = 0.0f;
      this->lastPrim->slots[slot2].flag1[i] = 0;
    }

    this->lastPrim->slots[3].life = 1;
    this->lastPrim->slots[3].process = 0;
    this->lastPrim->slots[3].fullDisplayAngle = 360;
    this->lastPrim->slots[3].rotStart = 180;
    this->lastPrim->slots[3].alphaB = 0;
    this->lastPrim->slots[3].distance = 10.0f;
    this->lastPrim->slots[3].maxHeight = this->lastPrim->slots[3].distance;
    this->lastPrim->slots[3].riseAngle = 50;
    this->lastPrim->slots[3].vecBNow.y = 0.0f;
    int slot3 = 3;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot3].height[i] = 0.0f;
      this->lastPrim->slots[slot3].flag1[i] = 0;
    }
  }

  if (this->stateCnt == 2) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCASTING_5, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = TEI_RECT_DARK_GRAY_ALPHA_BLEND;

    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].process = 0;
    this->lastPrim->slots[0].fullDisplayAngle = 360;
    this->lastPrim->slots[0].rotStart = 271;
    this->lastPrim->slots[0].alphaB = 0;
    this->lastPrim->slots[0].distance = 2.7f;
    this->lastPrim->slots[0].maxHeight = this->lastPrim->slots[0].distance;
    this->lastPrim->slots[0].riseAngle = 52;
    this->lastPrim->slots[0].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[0].height[i] = 0.0f;
      this->lastPrim->slots[0].flag1[i] = 0;
    }

    this->lastPrim->slots[1].life = 1;
    this->lastPrim->slots[1].process = 0;
    this->lastPrim->slots[1].fullDisplayAngle = 360;
    this->lastPrim->slots[1].rotStart = 1;
    this->lastPrim->slots[1].alphaB = 0;
    this->lastPrim->slots[1].distance = 5.2f;
    this->lastPrim->slots[1].maxHeight = this->lastPrim->slots[1].distance;
    this->lastPrim->slots[1].riseAngle = 59;
    this->lastPrim->slots[1].vecBNow.y = 0.0f;
    int slot5 = 1;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot5].height[i] = 0.0f;
      this->lastPrim->slots[slot5].flag1[i] = 0;
    }

    this->lastPrim->slots[2].life = 1;
    this->lastPrim->slots[2].process = 0;
    this->lastPrim->slots[2].fullDisplayAngle = 360;
    this->lastPrim->slots[2].rotStart = 91;
    this->lastPrim->slots[2].alphaB = 0;
    this->lastPrim->slots[2].distance = 7.7f;
    this->lastPrim->slots[2].maxHeight = this->lastPrim->slots[2].distance;
    this->lastPrim->slots[2].riseAngle = 54;
    this->lastPrim->slots[2].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[2].height[i] = 0.0f;
      this->lastPrim->slots[2].flag1[i] = 0;
    }

    this->lastPrim->slots[3].life = 1;
    this->lastPrim->slots[3].process = 0;
    this->lastPrim->slots[3].fullDisplayAngle = 360;
    this->lastPrim->slots[3].rotStart = 181;
    this->lastPrim->slots[3].alphaB = 0;
    this->lastPrim->slots[3].distance = 10.2f;
    this->lastPrim->slots[3].maxHeight = this->lastPrim->slots[3].distance;
    this->lastPrim->slots[3].riseAngle = 49;
    this->lastPrim->slots[3].vecBNow.y = 0.0f;
    int slot7 = 3;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot7].height[i] = 0.0f;
      this->lastPrim->slots[slot7].flag1[i] = 0;
    }
  }
}

// OFFSET: 0x00C52D20
// FUNCTION: fn_20196
bool CRagEffect::TexturedRisingRingStages(const char* name, char level) {
  int slot;
  this->placement.position = this->parent->placement.position;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = TEI_RECT_LIME_GREEN;

    slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 13.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 3.6f;
    this->lastPrim->slots[slot].riseAngle = 25;
    this->lastPrim->slots[slot].alphaT = 3080;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 14.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 3.3f;
    this->lastPrim->slots[slot].riseAngle = 25;
    this->lastPrim->slots[slot].alphaT = 3080;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 15.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 3.0f;
    this->lastPrim->slots[slot].riseAngle = 25;
    this->lastPrim->slots[slot].alphaT = 3080;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 0;
  }

  if (level == 1) {
    if (this->stateCnt == 30) {
      PlayEffectWaveAt<100>(*this, "effect\\EF_GlassWall.wav", 0.0f);
      this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
      this->lastPrim->size = TEI_RECT_LIME_GREEN;

      slot = 0;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 24.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 3.6f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 1;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 27.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 3.3f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 2;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 30.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 3.0f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 3;
      this->lastPrim->slots[slot].life = 0;
    }
  } else {
    if (this->stateCnt == 30) {
      PlayEffectWaveAt<101>(*this, "effect\\EF_GlassWall.wav", 0.0f);
      this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
      this->lastPrim->size = TEI_RECT_LIME_GREEN;

      slot = 0;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 34.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 3.6f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 1;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 37.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 3.3f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 2;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 40.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 3.0f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 3;
      this->lastPrim->slots[slot].life = 0;
    }

    if (this->stateCnt == 60) {
      this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
      this->lastPrim->size = TEI_RECT_LIME_GREEN;

      slot = 0;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 74.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 1.3f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 1;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 77.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 1.0f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 2;
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = 360;
      this->lastPrim->slots[slot].maxHeight = 80.0f;
      this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
      this->lastPrim->slots[slot].alphaB = 0;
      this->lastPrim->slots[slot].distance = 0.7f;
      this->lastPrim->slots[slot].riseAngle = 90;
      this->lastPrim->slots[slot].alphaT = 3080;
      this->lastPrim->slots[slot].vecBNow.y = 0.0f;
      for (int i = 0; i < 21; ++i) {
        this->lastPrim->slots[slot].height[i] = 0.0f;
        this->lastPrim->slots[slot].flag1[i] = 0;
      }

      slot = 3;
      this->lastPrim->slots[slot].life = 0;
    }
  }

  if (this->stateCnt == this->duration) {
    return false;
  }

  return true;
}

// OFFSET: 0x00C60EE0
// FUNCTION: fn_20244
void CRagEffect::Cloud11Burst(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_WIND, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
  if (kind == 1) {
    this->lastPrim->size = TEI_RECT_PALE_YELLOW;
  } else {
    this->lastPrim->size = TEI_RECT_WHITE_ADDITIVE;
  }

  int slot = 0;
  for (int i = 0; i < 4; ++i, ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;

    if (kind == 1) {
      this->lastPrim->slots[slot].maxHeight = static_cast<float>(i) * 2.0f + 3.0f;
    } else if (kind == 2) {
      this->lastPrim->slots[slot].maxHeight = 48.0f - static_cast<float>(i) * 5.0f;
    } else if (kind == 3) {
      this->lastPrim->slots[slot].maxHeight = 28.0f - static_cast<float>(i) * 5.0f;
    } else {
      this->lastPrim->slots[slot].maxHeight = static_cast<float>(i) * 2.0f + 5.0f;
    }

    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(i * 90);
    this->lastPrim->slots[slot].alphaB = 0;

    if (kind >= 2) {
      this->lastPrim->slots[slot].alphaT = 2;
      if (kind == 2) {
        this->lastPrim->slots[slot].distance = 14.0f - static_cast<float>(i) * 2.0f;
      } else if (kind == 3) {
        this->lastPrim->slots[slot].distance = 6.0f - static_cast<float>(i);
      } else {
        this->lastPrim->slots[slot].distance = static_cast<float>(ClampedRandomAtZero(101)) * 0.03f + 4.5f;
      }
    } else {
      this->lastPrim->slots[slot].alphaT = 1;
      this->lastPrim->slots[slot].distance =
        kind == 1 ? static_cast<float>(ClampedRandomAtZero(101)) * 0.01f + 2.5f : static_cast<float>(ClampedRandomAtZero(101)) * 0.03f + 4.5f;
    }

    this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>(ClampedRandomAtZero(21) + 80);

    for (int j = 0; j < 21; ++j) {
      this->lastPrim->slots[slot].height[j] = 1.0f;
      this->lastPrim->slots[slot].flag1[j] = 0;
    }
  }
}

// OFFSET: 0x00C582B0
// FUNCTION: fn_20207
void CRagEffect::White02Burst(char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt < 6 || this->stateCnt > 9) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HITLINE3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = -ClampedRandom(31);
    float& maxHeight = this->lastPrim->slots[index].maxHeight;
    maxHeight = kind == 3 ? 0.05f : 0.1f;
    this->lastPrim->slots[index].alphaB = static_cast<std::int16_t>(ClampedRandom(121) + 125);
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(6)) + 6.0f;
    this->lastPrim->slots[index].height[0] = 0.0f;
    this->lastPrim->slots[index].vecTNow.x = static_cast<float>(ClampedRandom(7)) * 0.1f + 0.8f;
    this->lastPrim->slots[index].vecBNow = this->placement.position;
    this->lastPrim->slots[index].vecTNow.y = 4.0f;

    for (int height = 20; height >= 1; --height) {
      this->lastPrim->slots[index].height[height] = 0.0f;
      this->lastPrim->slots[index].flag1[height] = 0;
    }

    this->lastPrim->slots[index].alphaT = kind;
  }
}

// OFFSET: 0x00C51F50
// FUNCTION: fn_20192
void CRagEffect::GrandCrossRings(short angle, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt<102>(*this, "effect\\cru_grand cross.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_GI_3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  if (kind == 0) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_white.tga", 0, false, true, false);
    this->lastPrim->size = 1.0f;
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_black.tga", 0, false, true, false);
    this->lastPrim->size = 12.0f;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 90;
  this->lastPrim->slots[0].maxHeight = 120.0f;
  this->lastPrim->slots[0].alphaB = angle;
  this->lastPrim->slots[0].distance = 19.9f;
  this->lastPrim->slots[0].riseAngle = 90;
  this->lastPrim->slots[0].flag1[4] = kind;

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 90;
  this->lastPrim->slots[1].maxHeight = 120.0f;
  this->lastPrim->slots[1].alphaB = angle;
  this->lastPrim->slots[1].distance = 19.9f;
  this->lastPrim->slots[1].riseAngle = 90;
  this->lastPrim->slots[1].flag1[4] = kind;

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 90;
  this->lastPrim->slots[2].maxHeight = 120.0f;
  this->lastPrim->slots[2].alphaB = angle;
  this->lastPrim->slots[2].distance = 19.9f;
  this->lastPrim->slots[2].riseAngle = 90;
  this->lastPrim->slots[2].flag1[4] = kind;

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 90;
  this->lastPrim->slots[3].maxHeight = 120.0f;
  this->lastPrim->slots[3].alphaB = angle;
  this->lastPrim->slots[3].distance = 19.9f;
  this->lastPrim->slots[3].riseAngle = 90;
  this->lastPrim->slots[3].flag1[4] = kind;

  this->lastPrim->slots[0].rotStart = 180;
  this->lastPrim->slots[0].flag1[0] = 23;
  this->lastPrim->slots[0].flag1[1] = 23;
  this->lastPrim->slots[1].rotStart = 90;
  this->lastPrim->slots[1].flag1[0] = 23;
  this->lastPrim->slots[1].flag1[1] = -23;
  this->lastPrim->slots[2].rotStart = 0;
  this->lastPrim->slots[2].flag1[0] = -23;
  this->lastPrim->slots[2].flag1[1] = -23;
  this->lastPrim->slots[3].rotStart = 270;
  this->lastPrim->slots[3].flag1[0] = -23;
  this->lastPrim->slots[3].flag1[1] = 23;
}

// OFFSET: 0x00C44C20
// FUNCTION: fn_20146
void CRagEffect::WaterfallSheets(char first, char second, char third) {
  if (this->stateCnt == 0) {
    CopyVector(this->placement.position, this->parent->placement.position);
    this->lastPrim = this->LaunchEffectPrim(PP_WATERFALL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 3;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    if (third == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\waterfall11.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\waterfall12.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\waterfall13.tga", 0, false, true, false);
    } else if (third == 1) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\waterfall31.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\waterfall32.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\waterfall33.tga", 0, false, true, false);
    } else if (third == 10) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
      this->lastPrim->textures[1] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
      this->lastPrim->textures[2] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
    }

    int index;
    for (index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = 0;
      this->lastPrim->slots[index].alphaB = 120;
      this->lastPrim->slots[index].flag1[0] = first;
      this->lastPrim->slots[index].distance = static_cast<float>(36 + index);
      this->lastPrim->slots[index].flag1[2] = 10;

      for (int height = 0; height < 20; ++height) {
        this->lastPrim->slots[index].height[height] = static_cast<float>(height * 40);
      }

      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(index) * 0.25f - 1.0f;

      if (second == 0) {
        this->lastPrim->slots[index].maxHeight = static_cast<float>(80 - index * 13);
      } else if (second == 1) {
        this->lastPrim->slots[index].maxHeight = static_cast<float>(30 - index * 6);
      } else if (second == 10) {
        this->lastPrim->slots[index].maxHeight = 0.0f;
        this->lastPrim->slots[index].alphaB = 70;
      }

      if (second == 10) {
        this->lastPrim->slots[index].flag1[1] = 10;
      } else {
        this->lastPrim->slots[index].flag1[1] = 1;
      }
    }
  }
}

// OFFSET: 0x00C63400
// FUNCTION: fn_20255
void CRagEffect::TexturedBlueRing(const char* name) {
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SMA2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 4.0f;
  this->lastPrim->deltaPos = this->deltaPos;
  this->lastPrim->deltaPos2 = this->deltaPos2;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 315;
  this->lastPrim->slots[0].maxHeight = 13.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 0;
  if (this->deltaPos2.y == 0.0f) {
    this->lastPrim->slots[0].distance = 3.4f;
  } else {
    this->lastPrim->slots[0].distance = 2.4f;
  }
  this->lastPrim->slots[0].riseAngle = 55;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 315;
  this->lastPrim->slots[1].maxHeight = 11.0f;
  this->lastPrim->slots[1].rotStart = 90;
  this->lastPrim->slots[1].alphaB = 0;
  if (this->deltaPos2.y == 0.0f) {
    this->lastPrim->slots[1].distance = 3.6f;
  } else {
    this->lastPrim->slots[1].distance = 2.6f;
  }
  this->lastPrim->slots[1].riseAngle = 50;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 315;
  this->lastPrim->slots[2].maxHeight = 9.0f;
  this->lastPrim->slots[2].rotStart = 180;
  this->lastPrim->slots[2].alphaB = 0;
  if (this->deltaPos2.y == 0.0f) {
    this->lastPrim->slots[2].distance = 3.8f;
  } else {
    this->lastPrim->slots[2].distance = 2.8f;
  }
  this->lastPrim->slots[2].riseAngle = 45;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  this->lastPrim->slots[3].life = 0;

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 21; ++j) {
      this->lastPrim->slots[i].height[j] = 0.0f;
      this->lastPrim->slots[i].flag1[j] = 0;
    }
  }
}

// OFFSET: 0x00C48ED0
// FUNCTION: fn_20165
void CRagEffect::EmpShockBurst(const char* name, char flag) {
  vector3d& position = this->placement.position;
  position.x = this->parent->placement.position.x;
  position.y = this->parent->placement.position.y;
  position.z = this->parent->placement.position.z;

  if (this->stateCnt >= 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  }

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_COLOR_PANEL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = 0;
    this->lastPrim->renderFlag |= RSF_ALPHA;
    this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = 1.0f;

    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = i * -20;
      this->lastPrim->slots[i].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].maxHeight = 10.0f;
      this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].alphaB = 200;
      this->lastPrim->slots[i].height[4] = 10.0f;
      this->lastPrim->slots[i].height[3] = static_cast<float>(i);
      this->lastPrim->slots[i].height[5] = static_cast<float>(flag);
    }
  }

  if (this->stateCnt == 10) {
    this->lastPrim = this->LaunchEffectPrim(PP_COLOR_PANEL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = 0;
    this->lastPrim->renderFlag |= RSF_ALPHA;
    this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = 1.0f;

    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = i * -20;
      this->lastPrim->slots[i].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].maxHeight = 10.0f;
      this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[i].alphaB = 200;
      this->lastPrim->slots[i].height[4] = 10.0f;
      this->lastPrim->slots[i].height[3] = static_cast<float>(i);
      this->lastPrim->slots[i].height[5] = static_cast<float>(flag);
    }
  }
}

// OFFSET: 0x00C64CA0
// FUNCTION: fn_20264
void CPc::SetSprShoe(int value) {
  this->shoe[0] = value;
}


// OFFSET: 0x00C48820
// FUNCTION: fn_20163
__declspec(safebuffers) void CRagEffect::IncAgilityCenter(char kind) {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt == 0) {
    const vector3d& playerPosition = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
    if (kind == 3) {
      g_soundMgr->PlayWave(
        "effect\\소울 체인지.wav", this->placement.position.x - playerPosition.x, 0.0f, this->placement.position.z - playerPosition.z, 250, 40, 1.0f, 0
      );
    } else {
      g_soundMgr->PlayWave(
        "effect\\EF_IncAgility.wav", this->placement.position.x - playerPosition.x, 0.0f, this->placement.position.z - playerPosition.z, 250, 40, 1.0f, 0
      );
    }
  }

  if ((this->stateCnt & 1) != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DCROSSTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = 50;
  this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
  CEffectPrim& launched = *this->lastPrim;
  MatrixMult(launched.deltaPos2, {0.0f, 0.0f, static_cast<float>(ClampedRandom(7) + 2)}, launched.transform.values);
  this->lastPrim->transform.MakeXRotation(GetRadian(90));

  if (kind >= 2) {
    this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 40) / 100.0f;
    this->lastPrim->widthSize = static_cast<float>(ClampedRandom(100) + 40) / 10.0f;
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(6)) * 0.05f + 0.1f;
  } else {
    this->lastPrim->speed = static_cast<float>(ClampedRandom(50) + 20) / 100.0f;
    this->lastPrim->widthSize = static_cast<float>(ClampedRandom(100) + 20) / 10.0f;
    this->lastPrim->heightSize = static_cast<float>(ClampedRandom(4)) * 0.1f + 0.1f;
  }

  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 60.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 20;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ac_center2.tga", 0, false, true, false);
}

// OFFSET: 0x00C4F650
// FUNCTION: fn_20182
void CRagEffect::SonicSlashFan(char kind) {
  if (this->stateCnt > 4) {
    return;
  }

  vector3d origin{0.0f, 0.0f, 0.0f};
  for (int angle = -90; angle < 180; angle += 90) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLESPLINE, origin);
    this->lastPrim->duration = 60;
    this->lastPrim->deltaPos2 = {0.0f, -10.0f, 0.0f};
    this->lastPrim->radius = this->lastPrim->CalcDist(this->placement.position.x, this->placement.position.z);
    this->lastPrim->Face(
      static_cast<float>(ClampedRandom(7)) + this->placement.position.x - 3.0f,
      static_cast<float>(ClampedRandom(7)) + this->placement.position.z - 3.0f
    );
    this->lastPrim->longitude = -this->lastPrim->render.angle;
    const float speed = this->lastPrim->radius / this->lastPrim->duration;
    this->lastPrim->speed = speed + speed;
    this->lastPrim->gravSpeed = 2.0f;
    const float rise = -(this->lastPrim->gravSpeed / this->lastPrim->duration);
    this->lastPrim->gravAccel = rise + rise;
    this->lastPrim->latiSpeed = -2.0f;
    const float spread = -(this->lastPrim->latiSpeed / this->lastPrim->duration);
    this->lastPrim->latiAccel = spread + spread;
    this->lastPrim->roll = static_cast<float>(angle);
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    const vector3d forward{0.0f, 0.0f, 1.0f};
    MatrixMult(this->lastPrim->deltaPos3, forward, this->lastPrim->transform.values);
    this->lastPrim->rotAxis[0] = this->lastPrim->deltaPos3.x;
    this->lastPrim->rotAxis[1] = this->lastPrim->deltaPos3.y;
    this->lastPrim->rotAxis[2] = this->lastPrim->deltaPos3.z;

    if (kind == 0) {
      this->lastPrim->red = ClampedRandom(81) + 160;
      this->lastPrim->green = 255;
      this->lastPrim->blue = ClampedRandom(81) + 160;
    } else if (kind == 1) {
      const int color = ClampedRandom(55) + 200;
      this->lastPrim->red = color;
      this->lastPrim->green = color;
      this->lastPrim->blue = color;
    } else if (kind == 2) {
      const int color = ClampedRandom(100) + 20;
      this->lastPrim->red = color;
      this->lastPrim->green = color;
      this->lastPrim->blue = color;
    }

    this->lastPrim->size = static_cast<float>(ClampedRandom(6)) * 0.1f + 1.0f;
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->numSegment = 7;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C65AD0
// FUNCTION: fn_20271
void CRagEffect::TexturedStorm2(const char* name, char kind) {
  this->placement.position.x = this->parent->placement.position.x;
  this->placement.position.y = this->parent->placement.position.y;
  this->placement.position.z = this->parent->placement.position.z;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_SOULPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->slots[0].life = 0;
    this->lastPrim->slots[1].life = 0;
    this->lastPrim->slots[2].life = 0;
    this->lastPrim->slots[3].life = 0;

    for (int i = 0; i < 2; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].maxHeight = 0.07f;
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandom(11)) * 0.1f + 1.0f;
      this->lastPrim->slots[i].process = 0;
      this->lastPrim->slots[i].vecBPre.x = this->deltaPos.x;
      this->lastPrim->slots[i].vecBPre.y = this->deltaPos.y;
      this->lastPrim->slots[i].vecBPre.z = this->deltaPos.z;
      this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[12] = 0.0f;
      this->lastPrim->slots[i].vecBNow.x = this->deltaPos.x;
      this->lastPrim->slots[i].vecBNow.y = this->deltaPos.y;
      this->lastPrim->slots[i].vecBNow.z = this->deltaPos.z;
      this->lastPrim->slots[i].height[4] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[5] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[6] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[7] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[13] = 0.0f;
      this->lastPrim->slots[i].vecTPre.x = this->deltaPos.x;
      this->lastPrim->slots[i].vecTPre.y = this->deltaPos.y;
      this->lastPrim->slots[i].vecTPre.z = this->deltaPos.z;
      this->lastPrim->slots[i].height[8] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[9] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[10] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[11] = static_cast<float>(ClampedRandom(360));
      this->lastPrim->slots[i].height[14] = 0.0f;

      if (kind == 2) {
        this->lastPrim->slots[i].height[15] = 4.0f;
      } else if (kind == 3) {
        this->lastPrim->slots[i].height[15] = static_cast<float>(rand() % 3 + 1);
      } else {
        this->lastPrim->slots[i].height[15] = 0.0f;
      }
    }
  }
}

// OFFSET: 0x00C57830
// FUNCTION: fn_20205
void CRagEffect::RingRedPulse(const char* name, float x, float z) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HEAL_LOW, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 10.0f;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 12.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 2.3f;
  this->lastPrim->slots[0].riseAngle = 86;
  this->lastPrim->slots[0].alphaT = static_cast<std::int16_t>(this->duration) - 25;
  this->lastPrim->slots[0].vecBNow.x = x;
  this->lastPrim->slots[0].vecBNow.z = z;
  this->lastPrim->slots[0].vecBNow.y = 1234.5f;

  for (int j = 0; j < 21; ++j) {
    this->lastPrim->slots[0].height[j] = 0.0f;
    this->lastPrim->slots[0].flag1[j] = 33;
  }

  int slot1 = 1;
  this->lastPrim->slots[slot1].life = 1;
  this->lastPrim->slots[slot1].process = 0;
  this->lastPrim->slots[slot1].fullDisplayAngle = 360;
  this->lastPrim->slots[slot1].maxHeight = 25.0f;
  this->lastPrim->slots[slot1].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[slot1].alphaB = 0;
  this->lastPrim->slots[slot1].distance = 2.0f;
  this->lastPrim->slots[slot1].riseAngle = 90;
  this->lastPrim->slots[slot1].alphaT = static_cast<std::int16_t>(this->duration) - 25;
  this->lastPrim->slots[slot1].vecBNow.x = x;
  this->lastPrim->slots[slot1].vecBNow.z = z;
  this->lastPrim->slots[slot1].vecBNow.y = 1234.5f;

  for (int j = 0; j < 21; ++j) {
    this->lastPrim->slots[slot1].height[j] = 0.0f;
    this->lastPrim->slots[slot1].flag1[j] = 33;
  }

  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C47990
// FUNCTION: fn_20159
void CRagEffect::LineStreakLayered(short kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (kind < 10) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\line3.tga", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\line3y.tga", 0, false, true, false);
  }
  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    this->lastPrim->slots[i].distance = 100.0f;

    if (kind % 10 == 0) {
      this->lastPrim->slots[i].height[0] = -15.0f - static_cast<float>(ClampedRandom(11));
    } else if (kind % 10 == 1) {
      this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandom(11)) + 15.0f;
    }

    this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandom(200));

    if (kind < 10) {
      this->lastPrim->slots[i].maxHeight = static_cast<float>(ClampedRandom(4)) * 0.1f + 0.3f;
      this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandom(31)) + 20.0f;
      this->lastPrim->slots[i].flag1[0] = static_cast<char>(ClampedRandom(3));
      this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandom(21)) * 0.1f + 1.5f;
    } else if (kind < 20) {
      this->lastPrim->slots[i].maxHeight = static_cast<float>(ClampedRandom(6)) * 0.1f + 0.5f;
      this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandom(31)) + 40.0f;
      this->lastPrim->slots[i].flag1[0] = static_cast<char>(ClampedRandom(3) + 10);
      this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandom(11)) * 0.1f + 1.0f;
    } else {
      this->lastPrim->slots[i].maxHeight = static_cast<float>(ClampedRandom(4)) * 0.1f + 0.4f;
      this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandom(31)) + 30.0f;
      this->lastPrim->slots[i].flag1[0] = static_cast<char>(ClampedRandom(3) + 20);
      this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandom(21)) * 0.1f + 1.5f;
    }

    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z,
      &this->lastPrim->slots[i].riseAngle
    );
    this->lastPrim->slots[i].alphaB = 0;
  }
}

// OFFSET: 0x00C50980
// FUNCTION: fn_20185
void CRagEffect::TorchRedRing(char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);

  this->lastPrim = this->LaunchEffectPrim(PP_ANIMATED_FLASH, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 13;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\torch_red01.bmp", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\torch_red02.bmp", 0, false, true, false);
  this->lastPrim->textures[2] = g_texMgr.Load("effect\\torch_red03.bmp", 0, false, true, false);
  this->lastPrim->textures[3] = g_texMgr.Load("effect\\torch_red04.bmp", 0, false, true, false);
  this->lastPrim->textures[4] = g_texMgr.Load("effect\\torch_red05.bmp", 0, false, true, false);
  this->lastPrim->textures[5] = g_texMgr.Load("effect\\torch_red06.bmp", 0, false, true, false);
  this->lastPrim->textures[6] = g_texMgr.Load("effect\\torch_red07.bmp", 0, false, true, false);
  this->lastPrim->textures[7] = g_texMgr.Load("effect\\torch_red08.bmp", 0, false, true, false);
  this->lastPrim->textures[8] = g_texMgr.Load("effect\\torch_red09.bmp", 0, false, true, false);
  this->lastPrim->textures[9] = g_texMgr.Load("effect\\torch_red10.bmp", 0, false, true, false);
  this->lastPrim->textures[10] = g_texMgr.Load("effect\\torch_red11.bmp", 0, false, true, false);
  this->lastPrim->textures[11] = g_texMgr.Load("effect\\torch_red12.bmp", 0, false, true, false);
  this->lastPrim->textures[12] = g_texMgr.Load("effect\\torch_red13.bmp", 0, false, true, false);

  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].distance = 12.0f;
  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 12.0f;
  this->lastPrim->slots[0].flag1[2] = SPIRAL_BLADE_TORCH_RED;
  this->lastPrim->slots[0].height[10] = 0.0f;
  this->lastPrim->slots[0].fullDisplayAngle = 135;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->deltaPos = this->deltaPos;

  this->lastPrim->Get_Angle(
    this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z,
    &this->lastPrim->slots[0].riseAngle
  );
  this->lastPrim->slots[0].riseAngle += 180;

  if (this->lastPrim->slots[0].riseAngle >= 360) {
    this->lastPrim->slots[0].riseAngle -= 360;
  }

  this->lastPrim->slots[0].vecBNow.x = this->deltaPos.x;
  this->lastPrim->slots[0].vecBNow.z = this->deltaPos.z;
  this->lastPrim->slots[0].vecBNow.y = this->lastPrim->slots[0].vecBPre.y;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[4] = kind;
}

// OFFSET: 0x00C510C0
// FUNCTION: fn_20187
void CRagEffect::TexturedSlashAir(const char* name, char size, char phase) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FLOWERCAST, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = static_cast<float>(size);

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    this->lastPrim->slots[i].fullDisplayAngle = 315;
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].vecBNow.y = 0.0f;

    if (phase == 0) {
      if (i == 0) {
        this->lastPrim->slots[i].distance = 4.5f;
        this->lastPrim->slots[i].riseAngle = 85;
        this->lastPrim->slots[i].maxHeight = 27.0f;
        this->lastPrim->slots[i].rotStart = 0;
      } else if (i == 1) {
        this->lastPrim->slots[i].distance = 5.0f;
        this->lastPrim->slots[i].riseAngle = 80;
        this->lastPrim->slots[i].maxHeight = 28.0f;
        this->lastPrim->slots[i].rotStart = 90;
      } else if (i == 2) {
        this->lastPrim->slots[i].distance = 5.5f;
        this->lastPrim->slots[i].riseAngle = 70;
        this->lastPrim->slots[i].maxHeight = 29.0f;
        this->lastPrim->slots[i].rotStart = 180;
      } else if (i == 3) {
        this->lastPrim->slots[i].distance = 5.0f;
        this->lastPrim->slots[i].riseAngle = 75;
        this->lastPrim->slots[i].maxHeight = 30.0f;
        this->lastPrim->slots[i].rotStart = 270;
      }
    } else if (phase == 1) {
      if (i == 0) {
        this->lastPrim->slots[i].distance = 5.5f;
        this->lastPrim->slots[i].riseAngle = 50;
        this->lastPrim->slots[i].maxHeight = 30.0f;
        this->lastPrim->slots[i].rotStart = 90;
      } else if (i == 1) {
        this->lastPrim->slots[i].distance = 6.0f;
        this->lastPrim->slots[i].riseAngle = 55;
        this->lastPrim->slots[i].maxHeight = 29.0f;
        this->lastPrim->slots[i].rotStart = 180;
      } else if (i == 2) {
        this->lastPrim->slots[i].distance = 6.5f;
        this->lastPrim->slots[i].riseAngle = 65;
        this->lastPrim->slots[i].maxHeight = 28.0f;
        this->lastPrim->slots[i].rotStart = 270;
      } else if (i == 3) {
        this->lastPrim->slots[i].distance = 6.0f;
        this->lastPrim->slots[i].riseAngle = 60;
        this->lastPrim->slots[i].maxHeight = 27.0f;
        this->lastPrim->slots[i].rotStart = 0;
      }
    }

    this->lastPrim->slots[i].vecTNow.x = static_cast<float>(this->lastPrim->slots[i].riseAngle);
    this->lastPrim->slots[i].vecTNow.y = this->lastPrim->slots[i].maxHeight;

    for (int j = 0; j < 21; ++j) {
      this->lastPrim->slots[i].height[j] = 0.0f;
      this->lastPrim->slots[i].flag1[j] = 0;
    }
  }
}

// OFFSET: 0x00C54E60
// FUNCTION: fn_20201
void CRagEffect::SuperSlashFan(char count, char value) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GUMGANG, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= 1u;
  this->lastPrim->renderFlag |= 5u;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 5;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\super1.bmp", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\super2.bmp", 0, false, true, false);
  this->lastPrim->textures[2] = g_texMgr.Load("effect\\super3.bmp", 0, false, true, false);
  this->lastPrim->textures[3] = g_texMgr.Load("effect\\super4.bmp", 0, false, true, false);
  this->lastPrim->textures[4] = g_texMgr.Load("effect\\super5.bmp", 0, false, true, false);
  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (int i = 0; i < count; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].distance = 3.5f;
    this->lastPrim->slots[i].vecBPre.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[0] = 10.0f;
    this->lastPrim->slots[i].height[1] = 70.0f;
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].vecBNow.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[4] = 10.0f;
    this->lastPrim->slots[i].height[5] = 130.0f;
    this->lastPrim->slots[i].height[6] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[7] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].vecTPre.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[8] = 10.0f;
    this->lastPrim->slots[i].height[9] = 190.0f;
    this->lastPrim->slots[i].height[10] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[11] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].vecTNow.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[12] = 10.0f;
    this->lastPrim->slots[i].height[13] = 250.0f;
    this->lastPrim->slots[i].height[14] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[15] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].flag1[4] = value;
  }
}

// OFFSET: 0x00C4AF00
// FUNCTION: fn_20173
void CRagEffect::SuperSlashSpread(char count, char value) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_DOUBLEGUMGANG, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 5;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\super1.bmp", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\super2.bmp", 0, false, true, false);
  this->lastPrim->textures[2] = g_texMgr.Load("effect\\super3.bmp", 0, false, true, false);
  this->lastPrim->textures[3] = g_texMgr.Load("effect\\super4.bmp", 0, false, true, false);
  this->lastPrim->textures[4] = g_texMgr.Load("effect\\super5.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (int i = 0; i < count; ++i) {
    this->lastPrim->slots[i].process = 0;
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].distance = 2.0f;
    this->lastPrim->slots[i].vecBPre.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[0] = 10.0f;
    this->lastPrim->slots[i].height[1] = 40.0f;
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].vecBNow.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[4] = 10.0f;
    this->lastPrim->slots[i].height[5] = 80.0f;
    this->lastPrim->slots[i].height[6] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[7] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].vecTPre.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[8] = 10.0f;
    this->lastPrim->slots[i].height[9] = 120.0f;
    this->lastPrim->slots[i].height[10] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[11] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].vecTNow.y = static_cast<float>(-ClampedRandomAtZero(10));
    this->lastPrim->slots[i].height[12] = 10.0f;
    this->lastPrim->slots[i].height[13] = 160.0f;
    this->lastPrim->slots[i].height[14] = static_cast<float>(ClampedRandomAtZero(5));
    this->lastPrim->slots[i].height[15] = static_cast<float>(ClampedRandomAtZero(360));
    this->lastPrim->slots[i].flag1[4] = value;
  }
}

// OFFSET: 0x00C627C0
// FUNCTION: fn_20251
void CPc::UpdateFootprints(int kind) {
  const int interval = kind != 1 ? 7 : 12;

  if (g_updateTick <= 0) {
    return;
  }

  ++this->footprintCounter;

  if (this->footprintCounter > interval * 2) {
    this->footprintCounter = 1;
  } else {
    if (this->footprintCounter < 0) {
      this->footprintCounter = 0;
    }

    if (this->footprintCounter == 0) {
      CopyVector(this->footprintPosition, this->placement.position);
    }
  }

  if (this->footprintCounter != interval && this->footprintCounter != interval * 2) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  const float dx = this->placement.position.x - this->footprintPosition.x;
  const float dz = this->placement.position.z - this->footprintPosition.z;
  CopyVector(this->footprintPosition, this->placement.position);

  if (dx == 0.0f && dz == 0.0f) {
    return;
  }

  const float length = SquareRoot(dz * dz + dx * dx);
  const float cosine = dx / length;
  const float sine = dz / length;
  std::int16_t direction = 180;

  for (std::int16_t index = 0; index <= 180; ++index) {
    if (cosine >= g_cosTable[index]) {
      if (sine >= 0.0f) {
        direction = index;
      } else {
        direction = static_cast<std::int16_t>(360 - index);
      }
      break;
    }
  }

  std::int16_t angle = static_cast<std::int16_t>(direction + 135);
  if (angle >= 360) {
    angle -= 360;
  }

  if (kind == 1) {
    mode->LaunchDummyEffect(&this->footprintPosition, (this->footprintCounter != interval) + EF_FOOT, 333, angle);
  } else if (kind == 2 && this->render.runStartTick > static_cast<unsigned>(interval)) {
    if (this->footprintCounter == interval) {
      mode->LaunchDummyEffect(&this->footprintPosition, EF_FOOT3, 333, angle);
    } else {
      mode->LaunchDummyEffect(&this->footprintPosition, EF_FOOT4, 333, angle);
    }
  }
}

// OFFSET: 0x00C74B60
// FUNCTION: fn_20334
void CPlayer::RelaunchStatusStateEffect() {
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_STATUS_STATE, 0, 0, 0, 0, 0);
  this->skillEffect = this->LaunchEffect(EF_STATUS_STATE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
}

// OFFSET: 0x00C4FAB0
// FUNCTION: fn_20183
void CRagEffect::PortalRings() {
  this->placement.position.x = this->parent->placement.position.x;
  this->placement.position.y = this->parent->placement.position.y;
  this->placement.position.z = this->parent->placement.position.z;

  if (this->stateCnt != 0) {
    return;
  }

  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  g_soundMgr->PlayWave(
    "effect\\EF_Portal.wav",
    this->placement.position.x - player->placement.position.x,
    -150.0f,
    this->placement.position.z - player->placement.position.z,
    250,
    40,
    1.0f,
    0
  );

  this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  this->lastPrim->size = TEI_RECT_SOFT_BLUE;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 30.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 3.7f;
  this->lastPrim->slots[0].riseAngle = 90;
  this->lastPrim->slots[0].alphaT = 1400;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  int slot0 = 0;
  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[slot0].height[i] = 0.0f;
    this->lastPrim->slots[slot0].flag1[i] = 2;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 360;
  this->lastPrim->slots[1].maxHeight = 30.0f;
  this->lastPrim->slots[1].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[1].distance = 3.4f;
  this->lastPrim->slots[1].riseAngle = 90;
  this->lastPrim->slots[1].alphaT = 1400;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  int slot1 = 1;
  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[slot1].height[i] = 0.0f;
    this->lastPrim->slots[slot1].flag1[i] = 2;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 4.0f;
  this->lastPrim->slots[2].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].distance = 3.6f;
  this->lastPrim->slots[2].riseAngle = 10;
  this->lastPrim->slots[2].alphaT = 1400;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  int slot2 = 2;
  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[slot2].height[i] = 0.0f;
    this->lastPrim->slots[slot2].flag1[i] = 2;
  }

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 360;
  this->lastPrim->slots[3].maxHeight = 4.0f;
  this->lastPrim->slots[3].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[3].alphaB = 0;
  this->lastPrim->slots[3].distance = 3.7f;
  this->lastPrim->slots[3].riseAngle = 5;
  this->lastPrim->slots[3].alphaT = 1400;
  this->lastPrim->slots[3].vecBNow.y = 0.0f;

  int slot3 = 3;
  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[slot3].height[i] = 0.0f;
    this->lastPrim->slots[slot3].flag1[i] = 2;
  }
}

// OFFSET: 0x00C46860
// FUNCTION: fn_20154
void CRagEffect::TexturedGroundRing(const char* name, char flag, float unused1, float unused2) {
  this->placement.position = this->parent->placement.position;

  if (this->stateCnt > 3) {
    return;
  }

  CEffectPrim* particle = this->LaunchEffectPrim(PP_GROUND_RING, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim = particle;
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = static_cast<float>(flag);

  int slot1 = 1;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[slot1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  this->lastPrim->slots[0].maxHeight = 15.0f;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[0].alphaB = static_cast<std::int16_t>(ClampedRandomAtZero(100));
  this->lastPrim->slots[0].distance = static_cast<float>(this->stateCnt * 2) + 0.5f;
  this->lastPrim->slots[0].vecTNow.x = this->lastPrim->slots[0].distance;
  this->lastPrim->slots[0].distance -= static_cast<float>(rand() % 21) * 0.1f;
  this->lastPrim->slots[0].riseAngle = 80;

  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[0].height[i] = 0.0f;
    this->lastPrim->slots[0].flag1[i] = 0;
  }

  this->lastPrim->slots[slot1].life = 1;
  this->lastPrim->slots[slot1].process = 0;
  this->lastPrim->slots[slot1].fullDisplayAngle = 360;
  this->lastPrim->slots[slot1].maxHeight = 16.0f;
  this->lastPrim->slots[slot1].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[slot1].alphaB = static_cast<std::int16_t>(ClampedRandomAtZero(100));
  this->lastPrim->slots[slot1].distance = static_cast<float>(this->stateCnt * 2) + 1.0f;
  this->lastPrim->slots[slot1].vecTNow.x = this->lastPrim->slots[slot1].distance;
  this->lastPrim->slots[slot1].distance += static_cast<float>(rand() % 21) * 0.1f;
  this->lastPrim->slots[slot1].riseAngle = 80;

  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[slot1].height[i] = 0.0f;
    this->lastPrim->slots[slot1].flag1[i] = 0;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 360;
  this->lastPrim->slots[2].maxHeight = 17.0f;
  this->lastPrim->slots[2].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[2].alphaB = static_cast<std::int16_t>(ClampedRandomAtZero(100));
  this->lastPrim->slots[2].distance = static_cast<float>(this->stateCnt * 2) + 1.5f;
  this->lastPrim->slots[2].vecTNow.x = this->lastPrim->slots[2].distance;
  this->lastPrim->slots[2].distance -= static_cast<float>(rand() % 21) * 0.1f;
  this->lastPrim->slots[2].riseAngle = 80;

  for (int i = 0; i < 21; ++i) {
    float& height = this->lastPrim->slots[2].height[i];
    height = 0.0f;
    this->lastPrim->slots[2].flag1[i] = 0;
  }

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 360;
  this->lastPrim->slots[3].maxHeight = 18.0f;
  this->lastPrim->slots[3].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
  this->lastPrim->slots[3].alphaB = static_cast<std::int16_t>(ClampedRandomAtZero(100));
  this->lastPrim->slots[3].distance = static_cast<float>(this->stateCnt * 2) + 2.0f;
  this->lastPrim->slots[3].vecTNow.x = this->lastPrim->slots[3].distance;
  this->lastPrim->slots[3].distance += static_cast<float>(rand() % 21) * 0.1f;
  this->lastPrim->slots[3].riseAngle = 80;

  for (int i = 0; i < 21; ++i) {
    this->lastPrim->slots[3].height[i] = 0.0f;
    this->lastPrim->slots[3].flag1[i] = 0;
  }
}

// OFFSET: 0x00C5CC00
// FUNCTION: fn_20230
void CRagEffect::Maple() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 99999998) {
    this->duration = 99999999;
    this->stateCnt = 0;
  } else if ((this->stateCnt & 1) != 0 || this->stateCnt >= 200) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SAKURA, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].maxHeight = static_cast<float>(ClampedRandom(4) + 2) * 0.03f;
  this->lastPrim->size = static_cast<float>(ClampedRandom(6) + 35) / 100.0f;
  this->lastPrim->slots[0].vecBPre.x = static_cast<float>(ClampedRandom(300)) + this->placement.position.x - 150.0f;
  this->lastPrim->slots[0].height[0] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[1] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[2] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].height[3] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 200.0f;
  this->lastPrim->slots[0].vecBPre.z = static_cast<float>(ClampedRandom(300)) + this->placement.position.z - 150.0f;
  this->lastPrim->slots[0].flag1[0] = 1;
  this->lastPrim->alpha = 200.0f;
  this->lastPrim->SetActionName("이팩트\\단풍.act");
  this->lastPrim->SetSpriteName("이팩트\\단풍.spr");
  this->lastPrim->SetAction(0, 36, 0);
  this->lastPrim->InitSegment();
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C526D0
// FUNCTION: fn_20195
bool CRagEffect::GlassWallRising(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    PlayEffectWave(*this, "effect\\EF_GlassWall.wav");
    this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = TEI_RECT_ROSE_PINK;

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 34.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 3.6f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 5500;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[slot].height[height] = 0.0f;
      this->lastPrim->slots[slot].flag1[height] = 0;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 37.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 3.3f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 3080;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[slot].height[height] = 0.0f;
      this->lastPrim->slots[slot].flag1[height] = 0;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 40.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 3.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 3080;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;

    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[slot].height[height] = 0.0f;
      this->lastPrim->slots[slot].flag1[height] = 0;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 0;
  }

  this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
  return this->stateCnt != this->duration;
}

// OFFSET: 0x00C62B60
// FUNCTION: fn_20253
void CRagEffect::TexturedQuadRingSized(std::int16_t baseAlpha, const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position.x = parent.placement.position.x;
  this->placement.position.y = parent.placement.position.y;
  this->placement.position.z = parent.placement.position.z;

  if (this->stateCnt != 0) {
    return;
  }

  if (this->duration < 56) {
    this->duration = 56;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GI_1, vector3d{0.0f, 0.0f, 0.0f});

  if (this->lastPrim == nullptr) {
    return;
  }

  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (kind == 1) {
    this->lastPrim->size = TEI_RECT_PALE_YELLOW;
  } else if (kind == 2) {
    this->lastPrim->size = TEI_RECT_WHITE_ADDITIVE;
  } else if (kind == 3) {
    this->lastPrim->size = TEI_RECT_ROSE_PINK;
  } else if (kind == 4) {
    this->lastPrim->size = TEI_RECT_LAVENDER_BLUE;
  } else if (kind == 5) {
    this->lastPrim->size = TEI_RECT_SOFT_BLUE;
  } else if (kind == 6) {
    this->lastPrim->size = TEI_RECT_DARK_GRAY_ALPHA_BLEND;
  } else if (kind == 15) {
    this->lastPrim->size = TEI_RECT_SOFT_GREEN;
  } else if (kind == 20) {
    this->lastPrim->size = TEI_RECT_DARK_BLUE;
  } else if (kind == 21) {
    this->lastPrim->size = TEI_RECT_CERULEAN;
  } else if (kind == 22) {
    this->lastPrim->size = TEI_RECT_LIGHT_BLUE;
  } else if (kind == 23) {
    this->lastPrim->size = TEI_RECT_SKY_BLUE;
  } else if (kind == 31) {
    this->lastPrim->size = TEI_RECT_PEACH;
  } else if (kind == 42) {
    this->lastPrim->size = TEI_RECT_CHARCOAL_ALPHA_BLEND;
  } else if (kind == 43) {
    this->lastPrim->size = TEI_RECT_SEA_GREEN_ALPHA_BLEND;
  } else if (kind == 44) {
    this->lastPrim->size = TEI_RECT_BRICK_RED_ALPHA_BLEND;
  } else if (kind == 45) {
    this->lastPrim->size = TEI_RECT_AZURE;
  } else if (kind == 46) {
    this->lastPrim->size = TEI_RECT_RUST_RED;
  } else if (kind == 47) {
    this->lastPrim->size = TEI_RECT_DARK_GOLD;
  } else if (kind == 49) {
    this->lastPrim->size = TEI_RECT_COPPER;
  } else if (kind == 50) {
    this->lastPrim->size = TEI_RECT_AMBER;
  } else {
    this->lastPrim->size = TEI_RECT_WHITE_ADDITIVE;
  }

  if (kind == 48) {
    this->lastPrim->size = TEI_RECT_MAROON;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[0].maxHeight = 25.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[0].maxHeight = 15.0f;
  } else {
    this->lastPrim->slots[0].maxHeight = 20.0f;
  }

  this->lastPrim->slots[0].rotStart = 180;
  this->lastPrim->slots[0].alphaB = baseAlpha + 135;
  this->lastPrim->slots[0].distance = 4.1f;
  this->lastPrim->slots[0].riseAngle = 80;
  this->lastPrim->slots[0].alphaT = kind;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  int slot1 = 1;
  this->lastPrim->slots[slot1].life = 1;
  this->lastPrim->slots[slot1].process = 0;
  this->lastPrim->slots[slot1].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[slot1].maxHeight = 24.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[slot1].maxHeight = 14.0f;
  } else {
    this->lastPrim->slots[slot1].maxHeight = 19.0f;
  }

  this->lastPrim->slots[slot1].rotStart = 270;
  this->lastPrim->slots[slot1].alphaB = baseAlpha + 90;
  this->lastPrim->slots[slot1].distance = 4.1f;
  this->lastPrim->slots[slot1].riseAngle = 80;
  this->lastPrim->slots[slot1].alphaT = kind;
  this->lastPrim->slots[slot1].vecBNow.y = 0.0f;

  int slot2 = 2;
  this->lastPrim->slots[slot2].life = 1;
  this->lastPrim->slots[slot2].process = 0;
  this->lastPrim->slots[slot2].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[slot2].maxHeight = 23.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[slot2].maxHeight = 13.0f;
  } else {
    this->lastPrim->slots[slot2].maxHeight = 18.0f;
  }

  this->lastPrim->slots[slot2].rotStart = 0;
  this->lastPrim->slots[slot2].alphaB = baseAlpha + 45;
  this->lastPrim->slots[slot2].distance = 4.1f;
  this->lastPrim->slots[slot2].riseAngle = 80;
  this->lastPrim->slots[slot2].alphaT = kind;
  this->lastPrim->slots[slot2].vecBNow.y = 0.0f;

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 360;
  if (kind == 2) {
    this->lastPrim->slots[3].maxHeight = 22.0f;
  } else if (kind == 22) {
    this->lastPrim->slots[3].maxHeight = 12.0f;
  } else {
    this->lastPrim->slots[3].maxHeight = 17.0f;
  }

  this->lastPrim->slots[3].rotStart = 90;
  this->lastPrim->slots[3].alphaB = baseAlpha;
  this->lastPrim->slots[3].distance = 4.1f;
  this->lastPrim->slots[3].riseAngle = 80;
  this->lastPrim->slots[3].alphaT = kind;
  this->lastPrim->slots[3].vecBNow.y = 0.0f;

  for (int index = 0; index < 4; ++index) {
    int slot = index;
    for (int height = 0; height < 21; ++height) {
      this->lastPrim->slots[slot].height[height] = 0.0f;
      this->lastPrim->slots[slot].flag1[height] = 0;
    }

    if (this->duration <= 60) {
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].process = index * -5;
    }
  }
}

// OFFSET: 0x00C43B90
// FUNCTION: fn_20142
void CRagEffect::TexturedFireWall(const char* name, int unused) {
  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWave(*this, "effect\\EF_FireWall.wav");

  const CRenderObject& parent = *this->parent;
  this->placement.position.x = parent.placement.position.x;
  this->placement.position.y = parent.placement.position.y;
  this->placement.position.z = parent.placement.position.z;

  this->lastPrim = this->LaunchEffectPrim(PP_ACIDDEMON, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_MAGENTA_ALPHA_BLEND;

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 315;
  this->lastPrim->slots[0].maxHeight = 25.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].distance = 2.4f;
  this->lastPrim->slots[0].riseAngle = 70;
  this->lastPrim->slots[0].vecBNow.y = 0.0f;

  int slot0 = 0;
  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot0].height[height] = 0.0f;
    this->lastPrim->slots[slot0].flag1[height] = 0;
  }

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 315;
  this->lastPrim->slots[1].maxHeight = 22.0f;
  this->lastPrim->slots[1].rotStart = 90;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[1].distance = 2.7f;
  this->lastPrim->slots[1].riseAngle = 57;
  this->lastPrim->slots[1].vecBNow.y = 0.0f;

  int slot1 = 1;
  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot1].height[height] = 0.0f;
    this->lastPrim->slots[slot1].flag1[height] = 0;
  }

  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].process = 0;
  this->lastPrim->slots[2].fullDisplayAngle = 315;
  this->lastPrim->slots[2].maxHeight = 19.0f;
  this->lastPrim->slots[2].rotStart = 180;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[2].riseAngle = 45;
  this->lastPrim->slots[2].distance = 3.0f;
  this->lastPrim->slots[2].vecBNow.y = 0.0f;

  int slot2 = 2;
  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot2].height[height] = 0.0f;
    this->lastPrim->slots[slot2].flag1[height] = 0;
  }

  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].process = 0;
  this->lastPrim->slots[3].fullDisplayAngle = 360;
  this->lastPrim->slots[3].maxHeight = 30.0f;
  this->lastPrim->slots[3].rotStart = 0;
  this->lastPrim->slots[3].alphaB = 0;
  this->lastPrim->slots[3].distance = 2.2f;
  this->lastPrim->slots[3].riseAngle = 90;
  this->lastPrim->slots[3].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[3].height[height] = 0.0f;
    this->lastPrim->slots[3].flag1[height] = 0;
  }
}


// OFFSET: 0x00C4B390
// FUNCTION: fn_20174
void CRagEffect::TexturedAura(const char* name, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_EFFECTTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;

  if (kind == 1) {
    this->lastPrim->slots[0].distance = 8.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 30.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_WHITE_ALPHA_BLEND;
    this->lastPrim->slots[0].height[10] = 1.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 120;
  } else if (kind == 2) {
    this->lastPrim->slots[0].distance = 10.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 10.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_PALE_BLUE;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
  } else if (kind == 3) {
    this->lastPrim->slots[0].distance = 8.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 30.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_OFFSET_WHITE_ALPHA_BLEND;
    this->lastPrim->slots[0].height[10] = 2.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 155;
  } else if (kind == 4) {
    this->lastPrim->slots[0].distance = 6.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 30.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_WHITE_ALPHA_BLEND;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
  } else if (kind >= 10 && kind <= 11) {
    float distance = this->param[0];
    EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
    if (distance <= 0.0f) {
      distance = 70.0f;
    } else {
      distance *= 0.7f;
    }
    slot.distance = distance;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_GRAY;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind == 12) {
    float distance = this->param[0];
    EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
    if (distance <= 0.0f) {
      distance = 120.0f;
    } else {
      distance *= 1.2f;
    }
    slot.distance = distance;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_DARK_GRAY;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind == 13) {
    float distance = this->param[0];
    EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
    if (distance <= 0.0f) {
      distance = 300.0f;
    } else {
      distance *= 3.0f;
    }
    slot.distance = distance;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_DARK_GRAY;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind == 14) {
    float distance = this->param[0];
    EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
    if (distance <= 0.0f) {
      distance = 30.0f;
    }
    slot.distance = distance;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_WHITE_ADDITIVE;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind == 15) {
    float distance = this->param[0];
    EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
    if (distance <= 0.0f) {
      distance = 30.0f;
    }
    slot.distance = distance;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_TEAL;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind >= 16 && kind <= 17) {
    float distance = this->param[0];
    EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
    if (distance <= 0.0f) {
      distance = 9.5f;
    } else {
      distance *= 0.9f;
    }
    slot.distance = distance;
    if (kind == 17) {
      this->lastPrim->slots[0].distance *= 0.85f;
    }

    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_SOFT_GREEN;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind == 18) {
    float distance = this->param[0];
    EffectPrimitiveSlot& slot = this->lastPrim->slots[0];
    if (distance <= 0.0f) {
      distance = 9.0f;
    } else {
      distance *= 0.9f;
    }
    slot.distance = distance;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_SOFT_GREEN;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind == 19) {
    this->lastPrim->slots[0].distance = 8.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 30.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_TEAL;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else if (kind == 20) {
    this->lastPrim->slots[0].distance = 2.4f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 27.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_WHITE_ALPHA_BLEND;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
  } else if (kind == 21) {
    this->lastPrim->slots[0].distance = 24.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 10.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_WHITE_ADDITIVE;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 90;
  } else if (kind == 22) {
    this->lastPrim->slots[0].distance = 4.0f;
    float lift = 0.0f;

    if (this->parent != nullptr) {
      CActRes* action = this->parent->GetActRes();

      if (action != nullptr) {
        const ActionFrame* frame = &action->Frame(0, 0);

        if (frame != nullptr) {
          const SpriteFrameCell* cell = &frame->Cell(0);

          if (cell != nullptr) {
            lift = static_cast<float>(cell->y) * 0.29f;
          }
        }
      }
    }

    if (0.0f == lift) {
      lift = -30.0f;
    } else {
      lift -= 4.0f;
    }

    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y + lift;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_OVERHEAD_WHITE;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
  } else if (kind == 30) {
    this->lastPrim->slots[0].distance = 24.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 30.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_RAISED_GREEN_GLOW;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
  } else if (kind == 31) {
    this->lastPrim->slots[0].distance = 2.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 30.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_WHITE_ALPHA_BLEND;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
  } else if (kind == 32) {
    this->lastPrim->slots[0].distance = 8.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 30.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_RED_ADDITIVE;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  } else {
    this->lastPrim->slots[0].distance = 5.0f;
    this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 10.0f;
    this->lastPrim->slots[0].flag1[2] = TEI_FACING_PALE_BLUE;
    this->lastPrim->slots[0].height[10] = 0.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 135;
  }

  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].flag1[0] = 0;
  if (kind == 4) {
    this->lastPrim->slots[0].flag1[4] = 1;
  } else {
    this->lastPrim->slots[0].flag1[4] = kind;
  }
  this->lastPrim->slots[0].height[15] = this->placement.position.y - this->lastPrim->slots[0].vecBPre.y;
}

// OFFSET: 0x00C55470
// FUNCTION: fn_20203
void CRagEffect::HealRingSparkle(const char* name, char type) {
  this->placement.position = this->parent->placement.position;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    if (type == 2) {
      this->lastPrim->size = TEI_RECT_SOFT_BLUE;
    } else {
      this->lastPrim->size = TEI_RECT_MUTED_GREEN;
    }

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 60.0f;
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 4.6f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    if (type == 0) {
      this->lastPrim->slots[slot].alphaT = 60;
    } else {
      this->lastPrim->slots[slot].alphaT = 40;
    }
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 60.0f;
    this->lastPrim->slots[slot].rotStart = 180;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 5.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    if (type == 0) {
      this->lastPrim->slots[slot].alphaT = 60;
    } else {
      this->lastPrim->slots[slot].alphaT = 40;
    }
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    if (type == 0) {
      this->lastPrim->slots[slot].maxHeight = 12.0f;
    } else {
      this->lastPrim->slots[slot].maxHeight = 18.0f;
    }
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 5.0f;
    this->lastPrim->slots[slot].riseAngle = 50;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    if (type == 0) {
      this->lastPrim->slots[slot].alphaT = 60;
    } else {
      this->lastPrim->slots[slot].alphaT = 40;
    }
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    if (type == 0) {
      this->lastPrim->slots[slot].maxHeight = 12.0f;
    } else {
      this->lastPrim->slots[slot].maxHeight = 18.0f;
    }
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 5.2f;
    this->lastPrim->slots[slot].riseAngle = 48;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    if (type == 0) {
      this->lastPrim->slots[slot].alphaT = 60;
    } else {
      this->lastPrim->slots[slot].alphaT = 40;
    }
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    if (type < 2) {
      PlayEffectWave(*this, "_heal_effect.wav");
    }
  } else if (this->stateCnt <= 50 && this->stateCnt % 6 == 0 && type < 2) {
    this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->placement.position = this->placement.position;

    for (int index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = 0;
      this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(10)) * 0.1f + 2.0f;
      this->lastPrim->slots[index].height[8] = 0.0f;
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.x - 6.0f;
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.z - 6.0f;
      this->lastPrim->slots[index].vecBNow.y = this->placement.position.y;
      this->lastPrim->slots[index].rotStart = 0;
      this->lastPrim->slots[index].height[1] = 0.0f;
      if (type == 0) {
        this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandomAtZero(40)) * 0.01f + 0.4f;
      } else {
        this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandomAtZero(40)) * 0.01f + 0.6f;
      }
      this->lastPrim->slots[index].fullDisplayAngle = 0;
      this->lastPrim->slots[index].flag1[0] = 0;
      this->lastPrim->slots[index].flag1[1] = 1;
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_MINT;
      this->lastPrim->slots[index].height[7] = 0.0f;
    }
  }

  if (type == 1 && this->stateCnt == 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
    this->lastPrim->size = TEI_RECT_MUTED_GREEN;

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 90.0f;
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 4.2f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 40;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 90.0f;
    this->lastPrim->slots[slot].rotStart = 90;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 4.3f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 40;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 10.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 5.3f;
    this->lastPrim->slots[slot].riseAngle = 46;
    this->lastPrim->slots[slot].alphaT = 30;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 10.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 5.4f;
    this->lastPrim->slots[slot].riseAngle = 44;
    this->lastPrim->slots[slot].alphaT = 30;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }
  }

  if (type == 1 && this->stateCnt <= 50 && this->stateCnt % 9 == 2) {
    this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->placement.position = this->placement.position;

    for (int index = 0; index < 4; ++index) {
      this->lastPrim->slots[index].life = 1;
      this->lastPrim->slots[index].process = 0;
      this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandomAtZero(10)) * 0.1f + 2.4f;
      this->lastPrim->slots[index].height[8] = 0.0f;
      this->lastPrim->slots[index].alphaB = 0;
      this->lastPrim->slots[index].vecBNow.x = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.x - 6.0f;
      this->lastPrim->slots[index].vecBNow.z = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.z - 6.0f;
      this->lastPrim->slots[index].vecBNow.y = this->placement.position.y;
      this->lastPrim->slots[index].rotStart = 0;
      this->lastPrim->slots[index].height[1] = 0.0f;
      this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandomAtZero(40)) * 0.01f + 0.4f;
      this->lastPrim->slots[index].fullDisplayAngle = 0;
      this->lastPrim->slots[index].flag1[0] = 0;
      this->lastPrim->slots[index].flag1[1] = 1;
      this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_MINT;
      this->lastPrim->slots[index].height[7] = 0.0f;
    }
  }
}

// OFFSET: 0x00C56940
// FUNCTION: fn_20204
void CRagEffect::HealBurst(const char* name, char flag) {
  this->placement.position = this->parent->placement.position;

  const int limit = flag != 0 ? 25 : 50;

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

    if (flag == 0) {
      this->lastPrim->size = TEI_RECT_MUTED_GREEN;
    } else if (flag == 1) {
      this->lastPrim->size = TEI_RECT_WHITE_ADDITIVE;
    }

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;

    if (flag == 0) {
      this->lastPrim->slots[slot].alphaT = 60;
      this->lastPrim->slots[slot].maxHeight = 40.0f;
      this->lastPrim->slots[slot].distance = 4.6f;
    } else if (flag == 1) {
      this->lastPrim->slots[slot].alphaT = 30;
      this->lastPrim->slots[slot].maxHeight = static_cast<float>(ClampedRandomAtZero(20)) + 40.0f;
      this->lastPrim->slots[slot].distance = 4.5f;
      this->lastPrim->slots[slot].distance += static_cast<float>(ClampedRandomAtZero(100)) * 0.005f;
    }

    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;

    if (flag == 0) {
      this->lastPrim->slots[slot].alphaT = 60;
      this->lastPrim->slots[slot].maxHeight = 40.0f;
      this->lastPrim->slots[slot].distance = 4.8f;
    } else if (flag == 1) {
      this->lastPrim->slots[slot].alphaT = 30;
      this->lastPrim->slots[slot].maxHeight = this->lastPrim->slots[0].maxHeight;
      this->lastPrim->slots[slot].distance = this->lastPrim->slots[0].distance + 0.2f;
    }

    for (int i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    this->lastPrim->slots[2].life = 0;
    this->lastPrim->slots[3].life = 0;

    PlayEffectWaveAt<103>(*this, "_heal_effect.wav", 0.0f);
    return;
  }

  if (this->stateCnt > limit || this->stateCnt % 6 != 0) {
    return;
  }

  if (flag == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->placement.position = this->placement.position;

    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = 0;
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(10)) * 0.1f + 2.0f;
      this->lastPrim->slots[i].height[8] = 0.0f;
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.x - 6.0f;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.z - 6.0f;
      this->lastPrim->slots[i].vecBNow.y = this->placement.position.y;
      this->lastPrim->slots[i].rotStart = 0;
      this->lastPrim->slots[i].height[1] = 0.0f;
      this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(40)) * 0.01f + 0.3f;
      this->lastPrim->slots[i].fullDisplayAngle = 0;
      this->lastPrim->slots[i].flag1[0] = 0;
      this->lastPrim->slots[i].flag1[1] = 0;
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_MINT;
      this->lastPrim->slots[i].height[7] = 0.0f;
    }

    return;
  }

  if (flag == 1) {
    this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;
    this->lastPrim->placement.position = this->placement.position;

    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = 0;
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(10)) * 0.1f + 2.0f;
      this->lastPrim->slots[i].height[8] = 0.0f;
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.x - 6.0f;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(13)) + this->placement.position.z - 6.0f;
      this->lastPrim->slots[i].vecBNow.y = this->placement.position.y;
      this->lastPrim->slots[i].rotStart = 0;
      this->lastPrim->slots[i].height[1] = 0.0f;
      this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(40)) * 0.01f + 0.4f;
      this->lastPrim->slots[i].fullDisplayAngle = 0;
      this->lastPrim->slots[i].flag1[0] = 0;
      this->lastPrim->slots[i].flag1[1] = 1;
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_MINT;
      this->lastPrim->slots[i].height[7] = 0.0f;
    }
  }
}

// OFFSET: 0x00C57420
// FUNCTION: fn_48419
void CRagEffect::RisingPokOrbs(const char* name, char kind) {
  this->placement.position = this->parent->placement.position;

  if (this->stateCnt % 4 != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\pok1.tga", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\pok3.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->placement.position = this->placement.position;

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    if (kind == 2) {
      if (i >= 2) {
        this->lastPrim->slots[i].life = 0;
      } else {
        this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(11)) * 0.1f + 2.0f;
      }

      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(19)) + this->placement.position.x - 9.0f;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(19)) + this->placement.position.z - 9.0f;
    } else {
      this->lastPrim->slots[i].distance = static_cast<float>(ClampedRandomAtZero(10)) * 0.1f + 1.5f;
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandomAtZero(7)) + this->placement.position.x - 3.0f;
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandomAtZero(7)) + this->placement.position.z - 3.0f;
    }

    this->lastPrim->slots[i].height[8] = 0.0f;
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].vecBNow.y = this->placement.position.y - 6.0f;
    this->lastPrim->slots[i].rotStart = 0;
    this->lastPrim->slots[i].height[1] = 0.0f;
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandomAtZero(20)) * 0.01f + 0.2f;
    this->lastPrim->slots[i].fullDisplayAngle = 0;
    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].flag1[1] = 1;
    if (kind == 0 || kind == 2) {
      this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_MINT;
    } else {
      if (kind == 3) {
        this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_HALF_ALPHA_WHITE;
      } else {
        this->lastPrim->slots[i].flag1[2] = FIELD_PANEL_PALE_BLUE;
      }
    }

    this->lastPrim->slots[i].height[7] = 0.0f;
  }
}

// OFFSET: 0x00C5A760
// FUNCTION: fn_20219
void CRagEffect::FreezingCircle(char kind) {
  const char& kindRef = kind;
  this->placement.position = this->parent->placement.position;

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DAURA_2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  if (kindRef == 3) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ghost.bmp", 0, false, true, false);
    this->lastPrim->size = 0.0f;
  } else if (kindRef >= 1) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\whitelight.tga", 0, false, true, false);
    this->lastPrim->size = 0.0f;

    if (kindRef == 2) {
      this->lastPrim->size = 7.0f;
    }
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\freezing_circle.bmp", 0, false, true, false);
    this->lastPrim->size = 0.0f;
  }

  for (int i = 0; i < 4; ++i) {
    if (kindRef == 3 && i >= 1) {
      this->lastPrim->slots[i].life = 0;
    } else if (kindRef == 7 && i >= 2) {
      this->lastPrim->slots[i].life = 0;
    } else if (kindRef == 8 && i >= 2) {
      this->lastPrim->slots[i].life = 0;
    } else {
      this->lastPrim->slots[i].life = 1;
    }

    this->lastPrim->slots[i].maxHeight = 0.15f;

    if (kindRef == 1) {
      this->lastPrim->slots[i].distance = 2.4f;
    } else if (kindRef == 3) {
      this->lastPrim->slots[i].distance = 3.2f;
      this->lastPrim->slots[i].maxHeight = 0.6f;
    } else if (kindRef == 4) {
      this->lastPrim->slots[i].distance = 2.4f;
    } else if (kindRef == 5 || kindRef >= 8) {
      this->lastPrim->slots[i].distance = 2.4f;
    } else if (kindRef == 6) {
      this->lastPrim->slots[i].distance = 2.4f;
    } else {
      this->lastPrim->slots[i].distance = 0.8f;
    }

    if (kindRef == 3) {
      this->lastPrim->slots[i].vecBPre.x = static_cast<float>(ClampedRandom(15) - 8);
      this->lastPrim->slots[i].vecBPre.z = static_cast<float>(ClampedRandom(15) - 8);
    } else if (kindRef == 6) {
      const int offsetX = ClampedRandom(35) - 17;
      this->lastPrim->slots[i].vecBPre.x = static_cast<float>(offsetX);
      this->lastPrim->slots[i].vecBPre.z = 0.0f;
    } else {
      this->lastPrim->slots[i].vecBPre.x = 0.0f;
      this->lastPrim->slots[i].vecBPre.z = 0.0f;
    }

    this->lastPrim->slots[i].vecBPre.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[0] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[1] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[2] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[3] = static_cast<float>(ClampedRandom(360));

    if (kindRef == 3) {
      this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandom(15) - 8);
      this->lastPrim->slots[i].vecBNow.z = static_cast<float>(ClampedRandom(15) - 8);
    } else {
      if (kindRef == 6) {
        this->lastPrim->slots[i].vecBNow.x = static_cast<float>(ClampedRandom(35) - 17);
      } else {
        this->lastPrim->slots[i].vecBNow.x = 0.0f;
      }
      this->lastPrim->slots[i].vecBNow.z = 0.0f;
    }

    this->lastPrim->slots[i].vecBNow.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[4] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[5] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[6] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[7] = static_cast<float>(ClampedRandom(360));

    if (kindRef == 3) {
      this->lastPrim->slots[i].vecTPre.x = static_cast<float>(ClampedRandom(15) - 8);
      this->lastPrim->slots[i].vecTPre.z = static_cast<float>(ClampedRandom(15) - 8);
    } else {
      if (kindRef == 6) {
        this->lastPrim->slots[i].vecTPre.x = static_cast<float>(ClampedRandom(35) - 17);
      } else {
        this->lastPrim->slots[i].vecTPre.x = 0.0f;
      }
      this->lastPrim->slots[i].vecTPre.z = 0.0f;
    }

    this->lastPrim->slots[i].vecTPre.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[8] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[9] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[10] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[11] = static_cast<float>(ClampedRandom(360));

    if (kindRef == 3) {
      this->lastPrim->slots[i].vecTNow.x = static_cast<float>(ClampedRandom(15) - 8);
      this->lastPrim->slots[i].vecTNow.z = static_cast<float>(ClampedRandom(15) - 8);
    } else {
      if (kindRef == 6) {
        this->lastPrim->slots[i].vecTNow.x = static_cast<float>(ClampedRandom(35) - 17);
      } else {
        this->lastPrim->slots[i].vecTNow.x = 0.0f;
      }
      this->lastPrim->slots[i].vecTNow.z = 0.0f;
    }

    this->lastPrim->slots[i].vecTNow.y = static_cast<float>(ClampedRandom(100));
    this->lastPrim->slots[i].height[12] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[13] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[14] = static_cast<float>(ClampedRandom(360));
    this->lastPrim->slots[i].height[15] = static_cast<float>(ClampedRandom(360));

    if (kindRef == 4) {
      this->lastPrim->slots[i].vecBPre.y = -40.0f;
      this->lastPrim->slots[i].vecBNow.y = -50.0f;
      this->lastPrim->slots[i].vecTPre.y = -60.0f;
      this->lastPrim->slots[i].vecTNow.y = -70.0f;
    } else if (kindRef == 5 || kindRef == 7) {
      this->lastPrim->slots[i].vecBPre.y = 0.0f;
      this->lastPrim->slots[i].vecBNow.y = 0.0f;
      this->lastPrim->slots[i].vecTPre.y = 0.0f;
      this->lastPrim->slots[i].vecTNow.y = 0.0f;
    } else if (kindRef == 6) {
      this->lastPrim->slots[i].vecBPre.y = static_cast<float>(-40 - ClampedRandom(40));
      this->lastPrim->slots[i].vecBNow.y = static_cast<float>(-40 - ClampedRandom(40));
      this->lastPrim->slots[i].vecTPre.y = static_cast<float>(-40 - ClampedRandom(40));
      this->lastPrim->slots[i].vecTNow.y = static_cast<float>(-40 - ClampedRandom(40));
    }

    if (kindRef == 1) {
      this->lastPrim->slots[i].flag1[0] = kind;
    } else if (kindRef == 3) {
      this->lastPrim->slots[i].flag1[0] = 11;
    } else if (kindRef == 4) {
      this->lastPrim->slots[i].flag1[0] = 14;
    } else if (kindRef == 5 || kindRef == 7 || kindRef == 8) {
      this->lastPrim->slots[i].flag1[0] = 15;
      this->lastPrim->slots[i].flag1[1] = 0;
      this->lastPrim->slots[i].flag1[2] = 0;
      this->lastPrim->slots[i].flag1[3] = 0;
      this->lastPrim->slots[i].flag1[4] = 0;
      this->lastPrim->slots[i].flag1[5] = kind;
    } else if (kindRef == 6) {
      this->lastPrim->slots[i].flag1[0] = 16;
    } else {
      this->lastPrim->slots[i].flag1[0] = 0;
    }
  }
}

// OFFSET: 0x00C4BB00
// FUNCTION: fn_20175
void CRagEffect::TorchDust(char kind) {
  auto stored = [&]() -> CEffectPrim* { return this->lastPrim; };
  this->placement.position = this->parent->placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->placement.position = this->parent->placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_EFFECTTEXTURE_ANI, vector3d{0.0f, 0.0f, 0.0f});
  stored()->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  stored()->duration = this->duration;

  if (kind == 0) {
    stored()->totalTexture = 9;
    stored()->textures = new CTexture*[stored()->totalTexture];
    stored()->textures[0] = g_texMgr.Load("effect\\dust01.bmp", 0, false, true, false);
    stored()->textures[1] = g_texMgr.Load("effect\\dust02.bmp", 0, false, true, false);
    stored()->textures[2] = g_texMgr.Load("effect\\dust03.bmp", 0, false, true, false);
    stored()->textures[3] = g_texMgr.Load("effect\\dust04.bmp", 0, false, true, false);
    stored()->textures[4] = g_texMgr.Load("effect\\dust05.bmp", 0, false, true, false);
    stored()->textures[5] = g_texMgr.Load("effect\\dust06.bmp", 0, false, true, false);
    stored()->textures[6] = g_texMgr.Load("effect\\dust07.bmp", 0, false, true, false);
    stored()->textures[7] = g_texMgr.Load("effect\\dust08.bmp", 0, false, true, false);
    stored()->textures[8] = g_texMgr.Load("effect\\dust09.bmp", 0, false, true, false);
  } else if (kind == 2) {
    stored()->totalTexture = 13;
    stored()->textures = new CTexture*[stored()->totalTexture];
    stored()->textures[0] = g_texMgr.Load("effect\\torch_green01.bmp", 0, false, true, false);
    stored()->textures[1] = g_texMgr.Load("effect\\torch_green02.bmp", 0, false, true, false);
    stored()->textures[2] = g_texMgr.Load("effect\\torch_green03.bmp", 0, false, true, false);
    stored()->textures[3] = g_texMgr.Load("effect\\torch_green04.bmp", 0, false, true, false);
    stored()->textures[4] = g_texMgr.Load("effect\\torch_green05.bmp", 0, false, true, false);
    stored()->textures[5] = g_texMgr.Load("effect\\torch_green06.bmp", 0, false, true, false);
    stored()->textures[6] = g_texMgr.Load("effect\\torch_green07.bmp", 0, false, true, false);
    stored()->textures[7] = g_texMgr.Load("effect\\torch_green08.bmp", 0, false, true, false);
    stored()->textures[8] = g_texMgr.Load("effect\\torch_green09.bmp", 0, false, true, false);
    stored()->textures[9] = g_texMgr.Load("effect\\torch_green10.bmp", 0, false, true, false);
    stored()->textures[10] = g_texMgr.Load("effect\\torch_green11.bmp", 0, false, true, false);
    stored()->textures[11] = g_texMgr.Load("effect\\torch_green12.bmp", 0, false, true, false);
    stored()->textures[12] = g_texMgr.Load("effect\\torch_green13.bmp", 0, false, true, false);
  } else if (kind == 1) {
    stored()->totalTexture = 13;
    stored()->textures = new CTexture*[stored()->totalTexture];
    stored()->textures[0] = g_texMgr.Load("effect\\torch_red01.bmp", 0, false, true, false);
    stored()->textures[1] = g_texMgr.Load("effect\\torch_red02.bmp", 0, false, true, false);
    stored()->textures[2] = g_texMgr.Load("effect\\torch_red03.bmp", 0, false, true, false);
    stored()->textures[3] = g_texMgr.Load("effect\\torch_red04.bmp", 0, false, true, false);
    stored()->textures[4] = g_texMgr.Load("effect\\torch_red05.bmp", 0, false, true, false);
    stored()->textures[5] = g_texMgr.Load("effect\\torch_red06.bmp", 0, false, true, false);
    stored()->textures[6] = g_texMgr.Load("effect\\torch_red07.bmp", 0, false, true, false);
    stored()->textures[7] = g_texMgr.Load("effect\\torch_red08.bmp", 0, false, true, false);
    stored()->textures[8] = g_texMgr.Load("effect\\torch_red09.bmp", 0, false, true, false);
    stored()->textures[9] = g_texMgr.Load("effect\\torch_red10.bmp", 0, false, true, false);
    stored()->textures[10] = g_texMgr.Load("effect\\torch_red11.bmp", 0, false, true, false);
    stored()->textures[11] = g_texMgr.Load("effect\\torch_red12.bmp", 0, false, true, false);
    stored()->textures[12] = g_texMgr.Load("effect\\torch_red13.bmp", 0, false, true, false);
  } else if (kind == 3) {
    stored()->totalTexture = 13;
    stored()->textures = new CTexture*[stored()->totalTexture];
    stored()->textures[0] = g_texMgr.Load("effect\\torch_violet01.bmp", 0, false, true, false);
    stored()->textures[1] = g_texMgr.Load("effect\\torch_violet02.bmp", 0, false, true, false);
    stored()->textures[2] = g_texMgr.Load("effect\\torch_violet03.bmp", 0, false, true, false);
    stored()->textures[3] = g_texMgr.Load("effect\\torch_violet04.bmp", 0, false, true, false);
    stored()->textures[4] = g_texMgr.Load("effect\\torch_violet05.bmp", 0, false, true, false);
    stored()->textures[5] = g_texMgr.Load("effect\\torch_violet06.bmp", 0, false, true, false);
    stored()->textures[6] = g_texMgr.Load("effect\\torch_violet07.bmp", 0, false, true, false);
    stored()->textures[7] = g_texMgr.Load("effect\\torch_violet08.bmp", 0, false, true, false);
    stored()->textures[8] = g_texMgr.Load("effect\\torch_violet09.bmp", 0, false, true, false);
    stored()->textures[9] = g_texMgr.Load("effect\\torch_violet10.bmp", 0, false, true, false);
    stored()->textures[10] = g_texMgr.Load("effect\\torch_violet11.bmp", 0, false, true, false);
    stored()->textures[11] = g_texMgr.Load("effect\\torch_violet12.bmp", 0, false, true, false);
    stored()->textures[12] = g_texMgr.Load("effect\\torch_violet13.bmp", 0, false, true, false);
  } else if (kind == 4) {
    stored()->totalTexture = 11;
    stored()->textures = new CTexture*[stored()->totalTexture];
    stored()->textures[0] = g_texMgr.Load("effect\\lord_stick_a.bmp", 0, false, true, false);
    stored()->textures[1] = g_texMgr.Load("effect\\lord_stick_b.bmp", 0, false, true, false);
    stored()->textures[2] = g_texMgr.Load("effect\\lord_stick_c.bmp", 0, false, true, false);
    stored()->textures[3] = g_texMgr.Load("effect\\lord_stick_e.bmp", 0, false, true, false);
    stored()->textures[4] = g_texMgr.Load("effect\\lord_stick_f.bmp", 0, false, true, false);
    stored()->textures[5] = g_texMgr.Load("effect\\lord_stick_g.bmp", 0, false, true, false);
    stored()->textures[6] = g_texMgr.Load("effect\\lord_stick_h.bmp", 0, false, true, false);
    stored()->textures[7] = g_texMgr.Load("effect\\lord_stick_plazma_a.bmp", 0, false, true, false);
    stored()->textures[8] = g_texMgr.Load("effect\\lord_stick_plazma_b.bmp", 0, false, true, false);
    stored()->textures[9] = g_texMgr.Load("effect\\lord_stick_plazma_c.bmp", 0, false, true, false);
    stored()->textures[10] = g_texMgr.Load("effect\\lord_blast_stick_a.bmp", 0, false, true, false);
  }

  stored()->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    stored()->slots[i].life = 0;
  }
  stored()->slots[0].process = 0;
  stored()->slots[0].life = 1;
  float distance = this->param[0];
  EffectPrimitiveSlot& slot = stored()->slots[0];
  if (distance <= 0.0f) {
    distance = 20.0f;
  }
  slot.distance = distance;
  stored()->slots[0].vecBPre.y = this->placement.position.y - 10.0f;
  stored()->slots[0].flag1[2] = TEI_FACING_WHITE_ADDITIVE;

  if (kind == 4) {
    stored()->slots[0].fullDisplayAngle = 120;
    stored()->slots[0].height[10] = 1.0f;
    stored()->slots[0].height[8] = 0.0f;
  } else {
    stored()->slots[0].fullDisplayAngle = 135;
    stored()->slots[0].height[10] = 0.0f;
    stored()->slots[0].height[8] = 0.0f;
  }
  if (kind == 0) {
    stored()->slots[0].alphaB = 100;
  } else {
    stored()->slots[0].alphaB = 130;
  }

  stored()->slots[0].vecBNow.x = this->placement.position.x;
  stored()->slots[0].vecBNow.z = this->placement.position.z;
  stored()->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  stored()->slots[0].flag1[0] = 0;
  stored()->slots[0].flag1[4] = kind;
}






// OFFSET: 0x00C4C730
// FUNCTION: fn_20176
void CRagEffect::TexturedClassChange(char kind) {
  this->placement.position = this->parent->placement.position;

  const int stage = kind != TCC_TRIPLEACTION ? 0 : 30;
  if (this->stateCnt == 0x5F5E0FE) {
    this->stateCnt = 0;
  }
  if (this->stateCnt != stage) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->deltaPos2.y = 0.0f;
  this->lastPrim->renderFlag |= 0x200u;
  this->lastPrim->pattern |= 0x200u;
  this->lastPrim->animSpeed = 2;
  this->lastPrim->repeatAnim = 0;
  this->lastPrim->alphaSpeed = 0.0f;

  switch (kind) {
  case TCC_HAMICASTLE:
    this->lastPrim->SetSpriteName("이팩트\\캐슬링.spr");
    this->lastPrim->SetActionName("이팩트\\캐슬링.act");
    break;
  case TCC_HAMIBLOOD:
    PlayEffectWaveAt<104>(*this, "effect\\h_blood_lust.wav", 0.0f);
    this->lastPrim->SetSpriteName("이팩트\\블러드러스트.spr");
    this->lastPrim->SetActionName("이팩트\\블러드러스트.act");
    break;
  case TCC_ITEM_THUNDER:
    this->lastPrim->SetSpriteName("이팩트\\item_thunder.spr");
    this->lastPrim->SetActionName("이팩트\\item_thunder.act");
    break;
  case TCC_ITEM_CLOUD:
    this->lastPrim->SetSpriteName("이팩트\\item_cloud.spr");
    this->lastPrim->SetActionName("이팩트\\item_cloud.act");
    break;
  case TCC_ITEM_CURSE:
    this->lastPrim->SetSpriteName("이팩트\\item_curse.spr");
    this->lastPrim->SetActionName("이팩트\\item_curse.act");
    break;
  case TCC_ITEM_ZZZ:
    this->lastPrim->SetSpriteName("이팩트\\item_zzz.spr");
    this->lastPrim->SetActionName("이팩트\\item_zzz.act");
    break;
  case TCC_ITEM_RAIN:
    this->lastPrim->SetSpriteName("이팩트\\item_rain.spr");
    this->lastPrim->SetActionName("이팩트\\item_rain.act");
    break;
  case TCC_M01:
    PlayEffectWaveAt<105>(*this, "effect\\ef_firehit.wav", 0.0f);
    this->lastPrim->animSpeed = 3;
    this->lastPrim->pattern = 0;
    this->lastPrim->alpha = 220.0f;
    this->lastPrim->SetSpriteName("이팩트\\m_ef01.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef01.act");
    break;
  case TCC_M02: {
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef02.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef02.act");
    std::int16_t angle;
    this->lastPrim->Get_Angle(this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z, &angle);
    const CView* camera = g_modeMgr.GetGameMode()->camera;
    angle = static_cast<std::int16_t>(static_cast<int>(camera->camera.yaw) + angle) % 360;
    if (angle < 0) {
      angle += 360;
    }

    if (angle >= 180 && angle < 270) {
      this->lastPrim->SetAction(2, 16, 1);
    } else if (angle >= 90 && angle < 180) {
      this->lastPrim->SetAction(3, 16, 1);
    } else if (angle >= 0 && angle < 90) {
      this->lastPrim->SetAction(0, 16, 1);
    } else {
      this->lastPrim->SetAction(1, 16, 1);
    }
    break;
  }
  case TCC_M04:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef04.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef04.act");
    this->lastPrim->repeatAnim = 1;
    break;
  case TCC_M03:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef03.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef03.act");
    break;
  case TCC_M05:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef05.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef05.act");
    break;
  case TCC_M06:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef06.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef06.act");
    break;
  case TCC_M07:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\m_ef07.spr");
    this->lastPrim->SetActionName("이팩트\\m_ef07.act");
    break;
  case TCC_HAPGYEOK:
    this->lastPrim->SetSpriteName("이팩트\\합격_.spr");
    this->lastPrim->SetActionName("이팩트\\합격_.act");
    break;
  case TCC_KIRIKAGE:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\그림자베기.spr");
    this->lastPrim->SetActionName("이팩트\\그림자베기.act");
    if (ClampedRandom(2) == 0) {
      this->lastPrim->SetAction(4, 16, 1);
    } else {
      this->lastPrim->SetAction(0, 16, 1);
    }
    break;
  case TCC_TATAMI:
    this->lastPrim->deltaPos2.y = -6.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->animSpeed = 6;
    this->lastPrim->SetSpriteName("이팩트\\다다미.spr");
    this->lastPrim->SetActionName("이팩트\\다다미.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_KASUMIKIRI:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\안개베기.spr");
    this->lastPrim->SetActionName("이팩트\\안개베기.act");
    if (ClampedRandom(2) == 0) {
      this->lastPrim->SetAction(2, 16, 1);
    } else {
      this->lastPrim->SetAction(0, 16, 1);
    }
    break;
  case TCC_ISSEN:
    this->lastPrim->deltaPos2.y = -6.0f;
    this->lastPrim->animSpeed = 2;
    this->lastPrim->SetSpriteName("이팩트\\일섬.spr");
    this->lastPrim->SetActionName("이팩트\\일섬.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_KAEN:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->animSpeed = ClampedRandom(5) + 3;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\화염진.spr");
    this->lastPrim->SetActionName("이팩트\\화염진.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_DESPERADO:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\데스페라도.spr");
    this->lastPrim->SetActionName("이팩트\\데스페라도.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_LIGHTNING_S:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\라이트닝스피어.spr");
    this->lastPrim->SetActionName("이팩트\\라이트닝스피어.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_BLIND_S:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\블라인드스피어.spr");
    this->lastPrim->SetActionName("이팩트\\블라인드스피어.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_POISON_S:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\포이즌스피어.spr");
    this->lastPrim->SetActionName("이팩트\\포이즌스피어.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_FREEZING_S:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\프리징스피어.spr");
    this->lastPrim->SetActionName("이팩트\\프리징스피어.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_FLARE_S:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\플레어스피어.spr");
    this->lastPrim->SetActionName("이팩트\\플레어스피어.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_RAPIDSHOWER:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\래피드샤워.spr");
    this->lastPrim->SetActionName("이팩트\\래피드샤워.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_MAGICALBULLET:
    this->lastPrim->animSpeed = 2;
    this->lastPrim->SetSpriteName("이팩트\\매지컬불릿.spr");
    this->lastPrim->SetActionName("이팩트\\매지컬불릿.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_SPREADATTACK: {
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\스프레드.spr");
    this->lastPrim->SetActionName("이팩트\\스프레드.act");
    std::int16_t angle;
    this->lastPrim->Get_Angle(this->placement.position.x - this->deltaPos.x, this->placement.position.z - this->deltaPos.z, &angle);
    const CView* camera = g_modeMgr.GetGameMode()->camera;
    angle = static_cast<std::int16_t>(static_cast<int>(camera->camera.yaw) + angle) % 360;
    if (angle < 0) {
      angle += 360;
    }

    if (angle >= 180 && angle < 270) {
      this->lastPrim->SetAction(4, 16, 1);
    } else if (angle >= 90 && angle < 180) {
      this->lastPrim->SetAction(6, 16, 1);
    } else if (angle >= 0 && angle < 90) {
      this->lastPrim->SetAction(0, 16, 1);
    } else {
      this->lastPrim->SetAction(2, 16, 1);
    }
    break;
  }
  case TCC_TRACKING:
    this->lastPrim->animSpeed = 2;
    this->lastPrim->SetSpriteName("이팩트\\트래킹.spr");
    this->lastPrim->SetActionName("이팩트\\트래킹.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_TRIPLEACTION:
    this->lastPrim->animSpeed = 2;
    this->lastPrim->SetSpriteName("이팩트\\트리플액션.spr");
    this->lastPrim->SetActionName("이팩트\\트리플액션.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_NPC_EARTHQUAKE:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\어스퀘이크.spr");
    this->lastPrim->SetActionName("이팩트\\어스퀘이크.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_POK_LOVE:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\폭죽_러브.spr");
    this->lastPrim->SetActionName("이팩트\\폭죽_러브.act");
    this->lastPrim->SetAction(0, 16, 1);
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TCC_POK_WHITE:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\폭죽_화이트데이.spr");
    this->lastPrim->SetActionName("이팩트\\폭죽_화이트데이.act");
    this->lastPrim->SetAction(0, 16, 1);
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TCC_POK_VALEN:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\폭죽_발렌타인.spr");
    this->lastPrim->SetActionName("이팩트\\폭죽_발렌타인.act");
    this->lastPrim->SetAction(0, 16, 1);
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TCC_POK_BIRTH:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\폭죽_생일.spr");
    this->lastPrim->SetActionName("이팩트\\폭죽_생일.act");
    this->lastPrim->SetAction(0, 16, 1);
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TCC_POK_CHRISTMAS:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\폭죽_크리스마스.spr");
    this->lastPrim->SetActionName("이팩트\\폭죽_크리스마스.act");
    this->lastPrim->SetAction(0, 16, 1);
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TCC_ITEM318:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\mobile_ef04.spr");
    this->lastPrim->SetActionName("이팩트\\mobile_ef04.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_SPR_MASH:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\mashofa.spr");
    this->lastPrim->SetActionName("이팩트\\mashofa.act");
    this->lastPrim->SetAction(0, 16, 1);
    g_soundMgr->PlayWave("effect\\t_에너지방출.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TCC_SPR_SOULE:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\soule.spr");
    this->lastPrim->SetActionName("이팩트\\soule.act");
    this->lastPrim->SetAction(0, 16, 1);
    g_soundMgr->PlayWave("effect\\매직 크래쉬.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TCC_NORMAL_TRAP:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\기본트랩.spr");
    this->lastPrim->SetActionName("이팩트\\기본트랩.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_MAIZE_TRAP:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\담황색트랩.spr");
    this->lastPrim->SetActionName("이팩트\\담황색트랩.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_COBALT_TRAP:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\암청색트랩.spr");
    this->lastPrim->SetActionName("이팩트\\암청색트랩.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_MAGENTA_TRAP:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\자홍색트랩.spr");
    this->lastPrim->SetActionName("이팩트\\자홍색트랩.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_VERDURE_TRAP:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\청록색트랩.spr");
    this->lastPrim->SetActionName("이팩트\\청록색트랩.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_STONERING:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("몬스터\\stapo.spr");
    this->lastPrim->SetActionName("몬스터\\stapo.act");
    this->lastPrim->deltaPos2.y = -8.0f;
    if (rand() % 2 == 0) {
      this->lastPrim->SetAction(0, 16, 1);
    } else {
      this->lastPrim->SetAction(7, 16, 1);
    }
    break;
  case TCC_WALLOFTHORN:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = ClampedRandom(3) + 8;
    this->lastPrim->pattern = 0;
    this->lastPrim->alpha = static_cast<float>(rand() % 71 + 70);
    this->lastPrim->size = static_cast<float>(rand() % 11) * 0.04f + 0.4f;
    this->lastPrim->red = 85;
    this->lastPrim->green = 255;
    this->lastPrim->blue = 85;
    this->lastPrim->SetSpriteName("몬스터\\Ancient_tree.spr");
    this->lastPrim->SetActionName("몬스터\\Ancient_tree.act");
    this->lastPrim->SetAction(rand() % 8, 16, 1);
    break;
  case TCC_IFRIT:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = ClampedRandom(3) + 8;
    this->lastPrim->pattern = 0;
    this->lastPrim->alpha = static_cast<float>(rand() % 71 + 70);
    this->lastPrim->size = static_cast<float>(rand() % 11) * 0.04f + 0.4f;
    this->lastPrim->red = 85;
    this->lastPrim->green = 255;
    this->lastPrim->blue = 85;
    this->lastPrim->SetSpriteName("몬스터\\ifrit.spr");
    this->lastPrim->SetActionName("몬스터\\ifrit.act");
    this->lastPrim->SetAction(rand() % 8 + 0x20, 16, 1);
    break;
  case TCC_MAVKA_BULLET:
    this->lastPrim->deltaPos2.y = -12.0f;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = 6;
    this->lastPrim->pattern = 0;
    this->lastPrim->alpha = 255.0f;
    this->lastPrim->size = 0.7f;
    this->lastPrim->red = 155;
    this->lastPrim->green = 255;
    this->lastPrim->blue = 155;
    this->lastPrim->SetSpriteName("몬스터\\mavka_bullet.spr");
    this->lastPrim->SetActionName("몬스터\\mavka_bullet.act");
    this->lastPrim->SetAction(rand() % 8, 16, 1);
    break;
  case TCC_VACUUM_ACTION0:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = 3;
    this->lastPrim->pattern = 0;
    this->lastPrim->alpha = 205.0f;
    this->lastPrim->size = 2.5f;
    this->lastPrim->red = 155;
    this->lastPrim->green = 155;
    this->lastPrim->blue = 155;
    this->lastPrim->SetSpriteName("몬스터\\breeze.spr");
    this->lastPrim->SetActionName("몬스터\\breeze.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_VACUUM_ACTION4:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = 2;
    this->lastPrim->pattern = 0;
    this->lastPrim->alpha = 205.0f;
    this->lastPrim->size = 2.5f;
    this->lastPrim->red = 155;
    this->lastPrim->green = 155;
    this->lastPrim->blue = 155;
    this->lastPrim->SetSpriteName("몬스터\\breeze.spr");
    this->lastPrim->SetActionName("몬스터\\breeze.act");
    this->lastPrim->SetAction(4, 16, 1);
    break;
  case TCC_EL_GUST:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\거스트.spr");
    this->lastPrim->SetActionName("이팩트\\거스트.act");
    break;
  case TCC_EL_BLAST:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\블래스트.spr");
    this->lastPrim->SetActionName("이팩트\\블래스트.act");
    break;
  case TCC_EL_AQUAPLAY:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\아쿠아플레이.spr");
    this->lastPrim->SetActionName("이팩트\\아쿠아플레이.act");
    break;
  case TCC_EL_UPHEAVAL:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\업히벌.spr");
    this->lastPrim->SetActionName("이팩트\\업히벌.act");
    break;
  case TCC_EL_WILD_STORM:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\와일드스톰.spr");
    this->lastPrim->SetActionName("이팩트\\와일드스톰.act");
    break;
  case TCC_EL_CHILLY_AIR:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\칠리에어.spr");
    this->lastPrim->SetActionName("이팩트\\칠리에어.act");
    break;
  case TCC_EL_CURSED_SOIL:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\커즈드소일.spr");
    this->lastPrim->SetActionName("이팩트\\커즈드소일.act");
    break;
  case TCC_EL_COOLER:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\쿨러.spr");
    this->lastPrim->SetActionName("이팩트\\쿨러.act");
    break;
  case TCC_EL_TROPIC:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\트로픽.spr");
    this->lastPrim->SetActionName("이팩트\\트로픽.act");
    break;
  case TCC_EL_PYROTECHNIC:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\파이로테크닉.spr");
    this->lastPrim->SetActionName("이팩트\\파이로테크닉.act");
    break;
  case TCC_EL_PETROLOGY:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\페트롤로지.spr");
    this->lastPrim->SetActionName("이팩트\\페트롤로지.act");
    break;
  case TCC_EL_HEATER:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\히터.spr");
    this->lastPrim->SetActionName("이팩트\\히터.act");
    break;
  case TCC_SILENT_BREEZE:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\silent_brz.spr");
    this->lastPrim->SetActionName("이팩트\\silent_brz.act");
    break;
  case TCC_MAGMA_FLOW:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->SetSpriteName("이팩트\\magma_flow.spr");
    this->lastPrim->SetActionName("이팩트\\magma_flow.act");
    break;
  case TCC_ICEMINE:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->animSpeed = 10;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\icemine.spr");
    this->lastPrim->SetActionName("이팩트\\icemine.act");
    break;
  case TCC_ICEMINE_1:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->animSpeed = 10;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->SetSpriteName("이팩트\\icemine_.spr");
    this->lastPrim->SetActionName("이팩트\\icemine_.act");
    this->lastPrim->SetAction(0, 10, 1);
    break;
  case TCC_RK_DRAGONBREATH_WATER:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\RK_DRAGONBREATH_WATER.spr");
    this->lastPrim->SetActionName("이팩트\\RK_DRAGONBREATH_WATER.act");
    break;
  case TCC_NPC_WIDEWEB:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\wideweb.spr");
    this->lastPrim->SetActionName("이팩트\\wideweb.act");
    break;
  case TCC_NPC_BURNT:
    this->lastPrim->animSpeed = 4;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\burnt.spr");
    this->lastPrim->SetActionName("이팩트\\burnt.act");
    break;
  case TCC_SU_LUNATIC_CARROT_BEAT:
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->renderFlag = RSF_ALPHA;
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->SetSpriteName("이팩트\\그라운드드리프트.spr");
    this->lastPrim->SetActionName("이팩트\\그라운드드리프트.act");
    this->lastPrim->SetAction(0, 16, 1);
    break;
  case TCC_POK_THUNDER:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->deltaPos2.y = -4.0f;
    this->lastPrim->SetSpriteName("이팩트\\나뭇잎_완성.spr");
    this->lastPrim->SetActionName("이팩트\\나뭇잎_완성.act");
    break;
  case TCC_BLACK_THUNDER:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->deltaPos2.y = -4.0f;
    this->lastPrim->SetSpriteName("이팩트\\Black_Thunder\\Black_Thunder.spr");
    this->lastPrim->SetActionName("이팩트\\Black_Thunder\\Black_Thunder.act");
    break;
  case TCC_BLACK_THUNDER_DARK:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->deltaPos2.y = -4.0f;
    this->lastPrim->SetSpriteName("이팩트\\Black_Thunder\\Black_Thunder_Dark.spr");
    this->lastPrim->SetActionName("이팩트\\Black_Thunder\\Black_Thunder_Dark.act");
    break;
  case TCC_ANGEL_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Angel_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Angel_Magic_Circle.act");
    break;
  case TCC_ANIMAL_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Animal_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Animal_Magic_Circle.act");
    break;
  case TCC_DEVIL_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Devil_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Devil_Magic_Circle.act");
    break;
  case TCC_DRAGON_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Dragon_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Dragon_Magic_Circle.act");
    break;
  case TCC_FISH_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Fish_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Fish_Magic_Circle.act");
    break;
  case TCC_HUMAN_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Human_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Human_Magic_Circle.act");
    break;
  case TCC_INSECT_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Insect_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Insect_Magic_Circle.act");
    break;
  case TCC_NOTHING_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Nothing_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Nothing_Magic_Circle.act");
    break;
  case TCC_PLANT_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Plant_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Plant_Magic_Circle.act");
    break;
  case TCC_UNDEAD_MAGIC_CIRCLE:
    this->lastPrim->repeatAnim = 1;
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    this->lastPrim->animSpeed = 4;
    this->lastPrim->SetSpriteName("이팩트\\Barmund_Magic_Circle\\Undead_Magic_Circle.spr");
    this->lastPrim->SetActionName("이팩트\\Barmund_Magic_Circle\\Undead_Magic_Circle.act");
    break;
  }

  this->lastPrim->InitSegment();
}

// OFFSET: 0x00C39270
// FUNCTION: fn_50850
__declspec(safebuffers) void CRagEffect::Sight2() {
  this->placement.position = this->parent->placement.position;
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex vertex{0.0f, 0.0f, 0.0f, 0.0f, 0u, 0xFF000000u, 0.0f, 0.0f};
  g_renderer->Project(&this->parent->placement.position.x, view, vertex);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  if (this->stateCnt % 2 == 0) {
    const int angle = static_cast<int>(this->stateCnt * -5.0f);
    const float sine = ClientSine(angle);
    const float cosine = ClientCosine(angle);
    GetRadian(angle);
    const float radius = 15.0f;
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 20;
    vector3d& upper = this->lastPrim->deltaPos2;
    upper.x = radius * sine;
    upper.y = -20.0f;
    upper.z = -radius * cosine;
    this->lastPrim->deltaPosAccel.y = 0.1f;
    this->lastPrim->animSpeed = 3;
    this->lastPrim->size = 2.5f;
    this->lastPrim->sizeSpeed = -0.1f;
    this->lastPrim->alpha = 50.0f;
    this->lastPrim->alphaSpeed = -3.0f;
    this->lastPrim->SetSpriteName("이팩트\\Sight.spr");
    this->lastPrim->SetActionName("이팩트\\Sight.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C1E290
// FUNCTION: fn_50851
bool CRagEffect::KingsGrace() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    const vector3d offset = {0.0f, 0.0f, 0.0f};
    for (int angle = 0; angle < 360; angle += 90) {
      this->lastPrim = this->LaunchEffectPrim(PP_GLOW_DISC, offset);
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
      this->lastPrim->duration = this->duration;
      this->lastPrim->slots[0].life = 1;
      for (int i = 0; i < 6; ++i) {
        this->lastPrim->slots[0].height[i] = 0.0f;
      }
      this->lastPrim->slots[0].height[6] = static_cast<float>(angle);
      this->lastPrim->slots[0].height[7] = -8.0f;
      this->lastPrim->slots[0].height[8] = 0.0f;
      this->lastPrim->slots[0].height[9] = 0.0f;
      this->lastPrim->slots[0].height[10] = 0.0f;
      this->lastPrim->slots[0].distance = 8.0f;
      this->lastPrim->slots[0].flag1[0] = 1;
      this->lastPrim->slots[0].alphaB = 0;
      this->lastPrim->slots[0].process = 0;
      this->lastPrim->totalTexture = 1;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\lg_kings_grace.tga", 0, false, true, false);
    }
  }
  return true;
}

// OFFSET: 0x00C6E280
// FUNCTION: fn_50852
void CRagEffect::BubbleSpiralPair() {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt == 0) {
    this->BubbleSpiralKind(45, "", 0);
    this->BubbleSpiralKind(25, "", 0);
  }
}

// OFFSET: 0x00C6E2D0
// FUNCTION: fn_50853
void CRagEffect::BeginSpellFireRing() {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<106>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->QuadRingStackSized("effect\\YBfire_01.bmp", 6);
  }
}

// OFFSET: 0x00C213C0
// FUNCTION: fn_20087
bool CRagEffect::OnProcess3() {
  switch (this->type) {
  case EF_BLUELIGHTBODY:
    if ((this->parent->render.flags & 0x4000) == 0) {
      this->parent->render.flags += 0x4000;
      this->parent->render.tintPhase = 20;
    }
    break;
  case EF_EL_GUST:
    this->TexturedClassChange(70);
    break;
  case EF_GRAYBODY:
    this->parent->SetColor(-1, 105, 105, 105);
    break;
  case EF_SILENT_BREEZE:
    this->TexturedClassChange(82);
    break;
  case EF_MAGMA_FLOW:
    this->TexturedClassChange(83);
    break;
  case EF_EL_BLAST:
    this->TexturedClassChange(71);
    break;
  case EF_EL_AQUAPLAY:
    this->TexturedClassChange(72);
    break;
  case EF_EL_UPHEAVAL:
    this->TexturedClassChange(73);
    break;
  case EF_EL_WILD_STORM:
    this->TexturedClassChange(74);
    break;
  case EF_EL_CHILLY_AIR:
    this->TexturedClassChange(75);
    break;
  case EF_EL_CURSED_SOIL:
    this->TexturedClassChange(76);
    break;
  case EF_EL_COOLER:
    this->TexturedClassChange(77);
    break;
  case EF_EL_TROPIC:
    this->TexturedClassChange(78);
    break;
  case EF_EL_PYROTECHNIC:
    this->TexturedClassChange(79);
    break;
  case EF_EL_PETROLOGY:
    this->TexturedClassChange(80);
    break;
  case EF_EL_HEATER:
    this->TexturedClassChange(81);
    break;
  case EF_CLOUD9:
    for (int index = 0; index < 65; ++index) {
      this->SkyCloud(9);
    }
    break;
  case EF_WATERBALL3:
    this->WaterBallBurst();
    break;
  case EF_SPR_LIGHTPRINT3:
    this->SpriteRing(20);
    break;
  case EF_BOTTOM_DE2:
    this->TexturedGroundRing("effect\\ring_blue.tga", 0, 0.0f, 0.0f);
    break;
  case EF_PNG_TEST:
    this->TexturedAura("pe_fur1_01.bmp", 1);
    break;
  case EF_SHOCKWAVE2:
    if (!this->ShockWave2()) {
      return false;
    }
    break;
  case EF_FIREWALL2:
    if (!this->ShieldCharge()) {
      return false;
    }
    break;
  case EF_THROWITEM11:
    this->ThrowItem("유저인터페이스\\item\\폭탄버섯포자.bmp", 1);
    break;
  case EF_GREENCASTING:
    this->WhiteSpellRings();
    break;
  case EF_RG_COIN7:
    if (this->stateCnt == 26) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<107>(*this, "effect\\LG_PINPOINTATTACK.wav", 0.0f);
    }
    if (this->stateCnt % 4 <= 1) {
      if ((this->parent->render.flags & 2) == 0) {
        this->parent->render.flags += 2;
      }
    }
    for (int index = 0; index < 4; ++index) {
      this->TexturedSprayKind("effect\\shield.bmp", 5.0f, 7);
      this->TexturedSprayKind("effect\\sword.bmp", 9.0f, 7);
    }
    break;
  case EF_PRESSURE2:
    if (this->stateCnt == 3) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<108>(*this, "effect\\프레셔.wav", 0.0f);
    }
    if (this->stateCnt == 25) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<109>(*this, "effect\\LG_SHIELDPRESS.wav", 0.0f);
    }
    this->TexturedRain("effect\\shield.bmp", 0);
    this->TexturedLevelRing("effect\\explosive_1_128.bmp", -28, 0);
    break;
  case EF_PRESSURE3:
    if (this->stateCnt == 3) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<110>(*this, "effect\\프레셔.wav", 0.0f);
    }
    if (this->stateCnt == 22) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<111>(*this, "effect\\S바레티르스피어.wav", 0.0f);
    }
    this->TexturedRain("유저인터페이스\\item\\스피어.bmp", 4);
    this->TexturedRain("유저인터페이스\\item\\파이크.bmp", 4);
    this->TexturedRain("유저인터페이스\\item\\궁그닐.bmp", 4);
    this->TexturedLevelRing("effect\\explosive_1_128.bmp", -28, 0);
    break;
  case EF_CHEMICAL2DASH4:
    for (int index = 0; index < 4; ++index) {
      this->LineStreakTextured(10, "effect\\throw.bmp");
      this->LineStreakTextured(11, "effect\\throw.bmp");
    }
    break;
  case EF_BEGINSPELL_YB:
    this->BeginSpellSwirl(45, "", 10);
    break;
  case EF_SPR_MASH:
    this->TexturedClassChange(38);
    break;
  case EF_SPR_LIGHTPRINT:
    this->SpriteRing(9);
    break;
  case EF_SPR_LIGHTPRINT2:
    this->SpriteRing(10);
    break;
  case EF_GROUNDSHAKE:
    if (this->stateCnt == 3) {
      this->placement.position = this->parent->placement.position;
    }
    this->TexturedLevelRing("effect\\explosive_1_128.bmp", 0, 4);
    break;
  case EF_GROUNDSHAKE2:
    if (this->stateCnt == 3) {
      this->placement.position = this->parent->placement.position;
    }
    this->TexturedLevelRing("effect\\explosive_1_128.bmp", 0, 10);
    break;
  case EF_CHEMICAL3S:
    for (int index = 0; index < 4; ++index) {
      this->LineStreakKind(0);
      this->LineStreakKind(1);
    }
    break;
  case EF_TRIPLEATTACK4:
    this->CloudBurst();
    break;
  case EF_DARKPIERCING:
    this->CloudSpread();
    break;
  case EF_FIREBALL4:
    this->BlueFireballVolley();
    break;
  case EF_FIREBALL5:
    this->PaleFireballVolley();
    break;
  case EF_SPINMOVE:
    if (this->stateCnt <= 7) {
      this->parent->render.angle += 12.0f;
    } else if (this->stateCnt <= 15) {
      this->parent->render.angle += 18.0f;
    } else if (this->stateCnt <= 20) {
      this->parent->render.angle += 24.0f;
    } else if (this->stateCnt <= 25) {
      this->parent->render.angle += 48.0f;
    } else if (this->stateCnt <= 32) {
      this->parent->render.angle += 24.0f;
    } else if (this->stateCnt <= 37) {
      this->parent->render.angle += 18.0f;
    } else if (this->stateCnt <= 45) {
      this->parent->render.angle += 12.0f;
    }
    if (this->parent->render.angle > 360.0f) {
      this->parent->render.angle -= 360.0f;
    }
    break;
  case EF_TEIHIT1T:
    if (this->stateCnt == 5) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<112>(*this, "effect\\mon_맹룡과강.wav", 0.0f);
    }
    {
      int count = 20;
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        count = 6;
      }
      for (int index = 0; index < count; ++index) {
        this->TexturedScatter("effect\\alpha_center.tga", 2);
      }
    }
    break;
  case EF_ELECTRIC4:
    this->ElectricRing(0, 0);
    this->ElectricRing(0, 180);
    break;
  case EF_HITLINE8:
    this->WhiteSparks(8);
    break;
  case EF_GUMGANG5:
    if (this->stateCnt >= 0) {
      this->parent->render.flags |= 0x1000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
    }
    this->TexturedCrossKind("effect\\ring_blue.tga", 3);
    if (this->stateCnt <= 30) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 0, 0, 255);
    }
    break;
  case EF_GUMGANG9:
    if (this->stateCnt >= 0) {
      this->parent->render.flags |= 0x1000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
    }
    this->TexturedCrossKind("effect\\ring_brown.tga", 4);
    if (this->stateCnt <= 30) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 80, 40, 0);
    }
    break;
  case EF_GUMGANG8:
    if (this->stateCnt >= 0) {
      this->parent->render.flags |= 0x1000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
    }
    this->TexturedCrossKind("effect\\ring_yellow.tga", 4);
    if (this->stateCnt <= 30) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 255, 0);
    }
    break;
  case EF_GUMGANG7:
    if (this->stateCnt >= 0) {
      this->parent->render.flags |= 0x1000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
    }
    this->TexturedCrossKind("effect\\ring_red.tga", 4);
    if (this->stateCnt <= 30) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 0, 0);
    }
    break;
  case EF_GUMGANG6:
    this->TexturedCrossKind("effect\\ring_white.tga", 4);
    if (this->stateCnt >= 10 && this->stateCnt <= 34 && this->stateCnt % 4 < 2) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
    }
    break;
  case EF_BASH3D6:
    if (this->stateCnt == 5) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<113>(*this, "effect\\mon_맹룡과강.wav", 0.0f);
    }
    for (int index = 0; index < 8; ++index) {
      this->TexturedQuadSpin("effect\\alpha_center.tga", index, 6);
    }
    break;
  case EF_PRIMECHARGE:
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<114>(*this, "effect\\LG_EXEEDBREAK.wav", 0.0f);
    }
    for (int index = 0; index < 40; ++index) {
      this->TexturedScatterSphere("effect\\alpha_center.tga", BLADE_QUAD_CYAN_AND_RED, 0);
    }
    break;
  case EF_PRIMECHARGE2:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
    }
    for (int index = 0; index < 40; ++index) {
      this->TexturedScatterSphere("effect\\alpha_center.tga", BLADE_QUAD_WHITE_AND_YELLOW, 0);
    }
    break;
  case EF_PRIMECHARGE3:
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<115>(*this, "effect\\LG_BANDING.wav", 0.0f);
    }
    for (int index = 0; index < 40; ++index) {
      this->TexturedScatterSphere("effect\\alpha_center.tga", BLADE_QUAD_RED_AND_PINK, 0);
    }
    break;
  case EF_PRIMECHARGE4:
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<116>(*this, "effect\\LG_INSPIRATION.wav", 0.0f);
    }
    for (int index = 0; index < 40; ++index) {
      this->TexturedScatterSphere("effect\\alpha_center.tga", BLADE_QUAD_PALE_BLUE_AND_BLUE, 0);
    }
    break;
  case EF_DQ9_CHARGE:
    this->TexturedSpiral("effect\\alpha_center.tga", 0, 0);
    break;
  case EF_DQ9_CHARGE2:
    this->TexturedSpiralSmall("effect\\shockwave_c.bmp", 0, 0);
    break;
  case EF_DQ9_CHARGE3:
    this->TexturedSpiralTall("effect\\shockwave_c.bmp", 0, 0);
    break;
  case EF_DQ9_CHARGE4:
    this->TexturedSpiralFade("effect\\shockwave_c.bmp", 0, 0);
    break;
  case EF_SELFSCROLL:
    this->TexturedDoubleSpiral("effect\\shockwave_c.bmp", 0, 0);
    break;
  case EF_LEVEL99_150:
    this->TexturedDoubleRing("effect\\emp shock.tga", 2);
    this->TexturedDoubleRing("effect\\cir0002.bmp", 3);
    break;
  case EF_CIRCLEPOWER2:
    this->TexturedTwinkleRing("effect\\freeze_a.bmp", 2);
    break;
  case EF_CIRCLEPOWER3:
    this->TexturedTwinkleRing("effect\\freeze_a.bmp", 3);
    break;
  case EF_CIRCLEPOWER4:
    this->TexturedTwinkleRing("effect\\freeze_a.bmp", 4);
    break;
  case EF_CIRCLEPOWER5:
    this->TexturedTwinkleRing("effect\\freeze_a.bmp", 5);
    break;
  case EF_CIRCLEPOWER6:
    this->TexturedTwinkleRing("effect\\freeze_a.bmp", 6);
    break;
  case EF_CIRCLEPOWER7:
    this->TexturedTwinkleRing("effect\\freeze_a.bmp", 7);
    break;
  case EF_CIRCLEPOWER8:
    this->TexturedTwinkleRing("effect\\freeze_a.bmp", 8);
    break;
  case EF_BOT_REVERB:
    this->TexturedDrop("effect\\melody_a.bmp", JITTER_QUAD_WHITE_WITH_ADDITIVE_GLOW);
    break;
  case EF_BOT_REVERB2:
    this->TexturedDrop("effect\\melody_a.bmp", JITTER_QUAD_BLUE_GLOW);
    break;
  case EF_RAIN_PARTICLE:
    this->TexturedFloatingDust("effect\\번개1.bmp", 0);
    break;
  case EF_RAIN_PARTICLE2:
    if (this->stateCnt == 1) {
      g_soundMgr->PlayWave("effect\\매직 크래쉬.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->TexturedFloatingDust("effect\\stone_part.bmp", 0);
    break;
  case EF_CHEMICAL_V:
    this->TexturedBeam(0, "effect\\line3.tga");
    this->TexturedForkBolt("effect\\melody_a.bmp", 0);
    this->TexturedForkBolt("effect\\melody_b.bmp", 0);
    break;
  case EF_CHEMICAL_V2:
    this->TexturedBeam(1, "effect\\line3.tga");
    this->TexturedForkBolt("effect\\melody_a.bmp", 1);
    this->TexturedForkBolt("effect\\melody_b.bmp", 1);
    break;
  case EF_CHEMICAL_ALLRANGE:
    this->TexturedSpinShards("effect\\melody_a.bmp", 1);
    this->TexturedSpinShards("effect\\melody_b.bmp", 1);
    this->TexturedSpinShards("effect\\melody_a.bmp", 1);
    this->TexturedSpinShards("effect\\melody_b.bmp", 1);
    break;
  case EF_CHEMICAL_V3:
    this->TexturedBeam(2, "effect\\line3.tga");
    break;
  case EF_SECRA:
    this->TexturedSlam("effect\\priest_spell.bmp", 1, 0);
    break;
  case EF_SECRA2:
    this->TexturedSlam("effect\\priest_spell.bmp", 2, 0);
    break;
  case EF_SPR_PARTICLE:
    this->Mavka(0);
    break;
  case EF_SPR_PARTICLE2:
    this->Mavka(2);
    break;
  case EF_SPR_PLANT:
    this->MonsterSpriteBurst(0);
    break;
  case EF_SPR_PLANT2:
    this->MonsterSpriteBurst(2);
    break;
  case EF_SPR_PLANT3:
    this->MonsterSpriteBurst(3);
    break;
  case EF_SPR_PLANT4:
    this->MonsterSpriteBurst(4);
    break;
  case EF_SPR_PLANT5:
    this->MonsterSpriteBurst(5);
    break;
  case EF_SPR_PLANT6:
    this->MonsterSpriteBurst(6);
    break;
  case EF_SPR_PLANT7:
    this->MonsterSpriteBurst(7);
    break;
  case EF_SPR_PLANT8:
    this->MonsterSpriteBurst(8);
    break;
  case EF_SPR_PLANT9:
    this->MonsterSpriteBurst(9);
    break;
  case EF_SPR_PLANT10:
    this->MonsterSpriteBurst(13);
    break;
  case EF_SPR_PLANT11:
    this->MonsterSpriteBurst(14);
    break;
  case EF_LINKPARTICLE:
    this->TexturedTumbleOrb("effect\\whitelight.tga", 0);
    break;
  case EF_LINKPARTICLE2:
    this->TexturedTumbleOrb("effect\\whitelight.tga", 2);
    this->TexturedTumbleOrb("effect\\whitelight.tga", 1);
    break;
  case EF_SOULLIGHT2:
    this->TexturedStorm2("effect\\whitelight.tga", 2);
    break;
  case EF_SOULLIGHT3:
    this->TexturedStorm2("effect\\whitelight.tga", 3);
    break;
  case EF_CHEMICAL2DASH3:
    for (int index = 0; index < 4; ++index) {
      this->LineStreakTextured(10, "effect\\throw.bmp");
      this->LineStreakTextured(11, "effect\\throw.bmp");
    }
    break;
  case EF_CHEMICAL2DASH2:
    for (int index = 0; index < 4; ++index) {
      this->LineStreakLayered(10);
      this->LineStreakLayered(11);
    }
    if (this->stateCnt == 44) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    if (this->stateCnt >= 20 && this->stateCnt <= 100) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 255, 150);
    }
    break;
  case EF_JOBLVUP50_2:
    this->JobLvUp50(0);
    this->JobLvUp50(45);
    break;
  case EF_CHOOKGI_N:
    this->ThunderFreeze(3);
    break;
  case EF_HEAL_N:
    if (this->stateCnt >= 4 && this->stateCnt <= 52) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 8) == 0) {
          this->parent->render.flags += 8;
        }
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 5, 5, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->BubbleFanSweep("effect\\ring_white.tga", 0);
    break;
  case EF_HEAL_N2:
    if (this->stateCnt >= 4 && this->stateCnt <= 52) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 8) == 0) {
          this->parent->render.flags += 8;
        }
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 55, 255, 55);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->BubbleFanSweep("effect\\ring_white.tga", 1);
    break;
  case EF_BEGINSPELL_N1:
    if (this->stateCnt == 1) {
      g_soundMgr->PlayWave("effect\\EF_BeginSpell.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->BubbleSpiralKind(45, "", 1);
    this->BubbleSpiralKind(25, "", 0);
    break;
  case EF_BEGINSPELL_150:
    this->BubbleSpiral(45, "", 1);
    this->BubbleSpiral(25, "", 1);
    break;
  case EF_BEGINSPELL_N2:
    this->BeginSpellSwirl(45, "", 0);
    this->TexturedTwinSpin("effect\\cir0002.bmp", 3);
    break;
  case EF_BEGINSPELL_N3:
    this->BeginSpellSwirl(45, "", 3);
    break;
  case EF_BEGINSPELL_N4:
    this->BeginSpellSwirl(45, "", 4);
    break;
  case EF_BEGINSPELL_N5:
    this->BeginSpellSwirl(45, "", 5);
    break;
  case EF_BEGINSPELL_N6:
    this->BeginSpellSwirl(45, "", 6);
    break;
  case EF_BEGINSPELL_N7:
    this->BeginSpellSwirl(45, "", 7);
    break;
  case EF_BEGINSPELL_N8:
    this->BeginSpellSwirl(45, "", 8);
    break;
  case EF_NEW_EPICLESIS_CAST:
    this->BeginSpellSwirl(45, "", 9);
    break;
  case EF_DARKCASTING2:
    this->BlackSpellRings(2);
    break;
  case EF_FORESTLIGHT6:
    if (this->stateCnt == 1) {
      g_soundMgr->PlayWave("effect\\dimension.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->ForestLight("effect\\cloud11.tga", 13);
    this->TexturedHalo("effect\\구체15.bmp", 4);
    this->WhiteRingRipple(0);
    break;
  case EF_MANHOLE:
    if ((this->parent->render.flags & 0x100000) == 0) {
      this->parent->render.flags += 0x100000;
    }
    break;
  case EF_BOTTOM_MANHOLE:
    this->TexturedHalo("effect\\twirl.bmp", 4);
    this->WhiteRingRipple(0);
    break;
  case EF_BOTTOM_MAELSTROM:
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      this->TexturedHalo("effect\\mineffect\\new_maelstrom\\new_maelstrom\\mae_flare_00.bmp", 10);
      this->TexturedHalo("effect\\mineffect\\new_maelstrom\\new_maelstrom\\mae_ring_00.tga", 11);
      this->TexturedHalo("effect\\mineffect\\new_maelstrom\\new_maelstrom\\mae_ring_01.tga", 12);
    } else {
      this->TexturedHalo("effect\\new_maelstrom\\new_maelstrom\\mae_flare_00.bmp", 10);
      this->TexturedHalo("effect\\new_maelstrom\\new_maelstrom\\mae_ring_00.tga", 11);
      this->TexturedHalo("effect\\new_maelstrom\\new_maelstrom\\mae_ring_01.tga", 12);
    }
    break;
  case EF_BOTTOM_BLOODYLUST:
    this->TorchDustRing("", 1, 0);
    this->TorchDustRing("", 1, 120);
    this->TorchDustRing("", 1, 240);
    this->WhiteRingRipple(2);
    break;
  case EF_BOTTOM_ANI:
    this->TorchDustRing("", 0, 0);
    this->WhiteRingRipple(1);
    break;
  case EF_WATERFALL_ANI:
    this->WaterBubble(0);
    break;
  case EF_WATER_BELOW:
    this->TorchDustRing("", 2, 0);
    break;
  case EF_WATER_FADE:
    this->TexturedDualSpin("effect\\W_Comp_00.tga", "effect\\W_Comp_24.tga", 0);
    break;
  case EF_WATER_SMOKE:
    for (int index = 0; index < 40; ++index) {
      this->FrostSplash(0, 0);
    }
    break;
  case EF_RG_COIN5:
    if (this->stateCnt == 1 || this->stateCnt == 11 || this->stateCnt == 21 || this->stateCnt == 31) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<117>(*this, "effect\\복호격.wav", 0.0f);
    }
    this->TexturedSprayKind("유저인터페이스\\item\\갈색반지.bmp", 5.0f, 1);
    this->TexturedSprayKind("유저인터페이스\\item\\금반지.bmp", 5.0f, 1);
    this->TexturedSprayKind("유저인터페이스\\item\\금방울.bmp", 5.0f, 1);
    this->TexturedSprayKind("유저인터페이스\\item\\꽃반지.bmp", 5.0f, 1);
    this->TexturedSprayKind("유저인터페이스\\item\\낡은펜던트.bmp", 5.0f, 1);
    this->TexturedSprayKind("유저인터페이스\\item\\눈구슬반지.bmp", 5.0f, 1);
    this->TexturedSprayKind("유저인터페이스\\item\\상자.bmp", 4.0f, 1);
    this->TexturedSprayKind("유저인터페이스\\item\\수제초콜렛.bmp", 5.0f, 1);
    break;
  case EF_RG_COIN6:
    if (this->stateCnt == 1 || this->stateCnt == 11 || this->stateCnt == 21 || this->stateCnt == 31) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<118>(*this, "effect\\복호격.wav", 0.0f);
    }
    for (int index = 0; index < 2; ++index) {
      if (index % 2 == 0) {
        this->TexturedSprayKind("effect\\melody_a.bmp", 6.0f, 1);
        this->TexturedSprayKind("effect\\melody_b.bmp", 6.0f, 1);
      } else {
        this->TexturedSprayKind("effect\\melody_a.bmp", 6.0f, 1);
        this->TexturedSprayKind("effect\\melody_b.bmp", 6.0f, 1);
      }
    }
    break;
  case EF_LINELINK4:
    this->TrackCloud(2);
    break;
  case EF_ENERVATION:
    this->TintedRisingSparkles(0);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_ENERVATION2:
    this->TintedRisingSparkles(1);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_ENERVATION3:
    this->TintedRisingSparkles(2);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_ENERVATION4:
    this->TintedRisingSparkles(3);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_ENERVATION5:
    this->TintedRisingSparkles(4);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_ENERVATION6:
    this->TintedRisingSparkles(5);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_ENERVATION7:
    if (this->stateCnt >= 4 && this->stateCnt <= 90) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 182, 89, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->RisingSparkles(2);
    this->TintedRisingSparkles(6);
    break;
  case EF_DANCE1:
    if (this->stateCnt >= 4 && this->stateCnt <= 90) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 255, 89, 182);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->RisingSparkles(1);
    break;
  case EF_DANCE2:
    if (this->stateCnt >= 4 && this->stateCnt <= 90) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 182, 89, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->RisingSparkles(2);
    break;
  case EF_BLACKBODY:
    if (this->stateCnt >= 6 && this->stateCnt <= 60) {
      if ((this->stateCnt & 1) != 0) {
        this->parent->SetColor(-1, 255, 255, 255);
      } else {
        this->parent->SetColor(-1, 0, 0, 0);
      }
    } else if (this->stateCnt >= 61) {
      CGameActor* actor = static_cast<CGameActor*>(this->parent);
      if (actor->render.isCharacter != 0 && (actor->healthState & 1) != 0) {
        actor->render.colorLocked = 1;
        this->parent->SetColor(-1, 255, 128, 255);
      }
    }
    this->TexturedSkillAura(6);
    break;
  case EF_STRETCH:
    this->TexturedDescendingRings("effect\\freezing_stick.bmp", 0);
    break;
  case EF_CLOAKING3:
    this->AssassinCloakingClear();
    break;
  case EF_RECOGNIZED2:
    for (int index = 0; index < 5; ++index) {
      this->TexturedSkillIcon("", index * 30 + 1, 2);
    }
    break;
  case EF_INTIMIDATE4:
    if (this->stateCnt == 25) {
      PlayEffectWaveAt<119>(*this, "effect\\triangle.wav", 0.0f);
    }
    for (int index = 0; index < 10; ++index) {
      this->WhiteSpray(4);
    }
    break;
  case EF_INTIMIDATE3:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<120>(*this, "effect\\EF_Bash.wav", 0.0f);
    }
    if (this->stateCnt == 35) {
      PlayEffectWaveAt<121>(*this, "effect\\rog_intimidate.wav", 0.0f);
    }
    for (int index = 0; index < 20; ++index) {
      this->WhiteSpray(3);
    }
    break;
  case EF_FIREBALL3:
    this->RocketPunch();
    break;
  case EF_FIREBALL6:
    this->GreenRocketPunch();
    break;
  case EF_TETRACASTING:
    if (this->stateCnt == 0) {
      g_soundMgr->PlayWave("effect\\EF_BeginSpell.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    if (this->stateCnt % 5 <= 1) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      this->parent->SetColor(-1, rand() % 256, rand() % 256, rand() % 256);
    } else {
      this->parent->SetColor(-1, rand() % 256, rand() % 256, rand() % 256);
    }
    this->TexturedQuadRing(25, "effect\\ring_white.tga", 0);
    this->TexturedQuadRing(45, "effect\\ring_white.tga", 0);
    break;
  case EF_TETRA:
  case EF_TETRA_FIRE:
  case EF_TETRA_WATER:
  case EF_TETRA_WIND:
  case EF_TETRA_GROUND:
    if (this->stateCnt == 0) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    } else if (this->stateCnt == 40) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    } else if (this->stateCnt == 80) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    this->TetraVortexPillar(4);
    for (int index = 0; index < 7; ++index) {
      this->TexturedSpread("effect\\ring_red.tga", 10);
    }
    break;
  case EF_RECOGNIZED:
    for (int index = 0; index < 10; ++index) {
      this->TexturedSkillIcon("", index * 30 + 1, 0);
    }
    break;
  case EF_BOTTOM_BASILICA2:
    if (this->stateCnt == 6) {
      g_soundMgr->PlayWave("effect\\wl_whiteimprison.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->TexturedFourRing("effect\\alpha_down.tga", 20);
    this->TexturedFourRing("effect\\alpha_down.tga", 21);
    break;
  case EF_FROSTDIVER3:
    this->FrostDiver(3);
    break;
  case EF_REDLINE:
    for (int index = 0; index < 3; ++index) {
      this->TexturedSpreadFlat("effect\\ring_red.tga", 3);
    }
    break;
  case EF_BLUELINE:
    for (int index = 0; index < 6; ++index) {
      this->TexturedSpreadFlat("effect\\ring_blue.tga", 12);
    }
    break;
  case EF_STASIS:
    if (this->stateCnt == 6) {
      g_soundMgr->PlayWave("effect\\wl_stasis.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    if (this->stateCnt >= 6 && this->stateCnt <= 40) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 0, 0, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->TexturedLevelRing("effect\\thunder_ball_0001.bmp", -10, 3);
    this->TexturedLevelRing("effect\\thunder_ball_0002.bmp", -14, 3);
    this->TexturedLevelRing("effect\\thunder_ball_0003.bmp", -18, 3);
    this->TexturedLevelRing("effect\\thunder_ball_0004.bmp", -22, 3);
    this->TexturedLevelRing("effect\\thunder_ball_0005.bmp", -26, 3);
    this->TexturedLevelRing("effect\\thunder_ball_0006.bmp", -30, 3);
    break;
  case EF_INTIMIDATE2:
    for (int index = 0; index < 16; ++index) {
      this->WhiteSpray(2);
    }
    break;
  case EF_STONERING:
    if (this->stateCnt == 0) {
      g_soundMgr->PlayWave("effect\\wl_siennaexecrate.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->TexturedClassChange(60);
    break;
  case EF_GTHUNDER:
    this->TexturedMark("effect\\storm2.tga", STACKED_RING_PALE_BLUE_ADDITIVE);
    this->TexturedRisingPillar("effect\\white01.bmp", 0);
    break;
  case EF_CRASHAXE:
    if (!this->FirePillarBomb()) {
      return false;
    }
    break;
  case EF_INFRAREDSCAN:
    if (this->stateCnt == 0) {
      g_soundMgr->PlayWave("effect\\INFRAREDSCAN.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->ElectricFan(nullptr, 0);
    this->ElectricFan(nullptr, 1);
    break;
  case EF_HALLUTIME:
    this->TexturedRisingOrbs("effect\\white02.bmp", 3);
    break;
  case EF_MAKEHALLU:
    this->SpawnActorHallucination();
    break;
  case EF_MAKEHALLU2:
    this->SpawnHallucinationTrail();
    break;
  case EF_MAKEFEINT:
    this->SpawnHallucinationOnce();
    break;
  case EF_KAGEMUSYA:
    {
      CHalluPC2* hallu = new CHalluPC2(static_cast<CPc*>(this->parent));
      CRenderObject* parent = this->parent;
      hallu->placement.position = parent->placement.position;
      hallu->placement.position.x -= ClientSine(static_cast<int>(parent->render.angle)) * 5.0f;
      hallu->placement.position.z += ClientCosine(static_cast<int>(this->parent->render.angle)) * 5.0f;
      hallu->SetColor(100, 192, 192, 192);
      WorldObjects<12>().push_back(hallu);
    }
    break;
  case EF_COLDTHROW:
    if (this->stateCnt == 0) {
      g_soundMgr->PlayWave("ice_titan_attack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    if (this->stateCnt >= 6 && this->stateCnt <= 40) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 0, 0, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->SnowDrift(0);
    this->SnowDrift(0);
    this->SnowDrift(0);
    break;
  case EF_COLDTHROW2:
    if (this->stateCnt >= 6 && this->stateCnt <= 40) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 0, 0, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->SnowDrift(0);
    this->SnowDrift(0);
    this->SnowDrift(0);
    break;
  case EF_FIRETHROW:
    this->TorchRedRing(0);
    break;
  case EF_NC_ANAL:
    if (this->stateCnt >= 10 && this->stateCnt <= 90) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 250, 250, 250);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->TexturedSkillAura(5);
    this->TexturedAura("effect\\target3.bmp", 21);
    break;
  case EF_REPAIRTIME:
    this->TexturedRisingOrbs("유저인터페이스\\item\\스패너.bmp", 2);
    break;
  case EF_BOTTOM_STEALTH:
    this->TexturedGlow("effect\\썬더스톰파티클.tga", 8);
    break;
  case EF_BOTTOM_BARRIER:
    this->TexturedGlow("effect\\slash01.tga", 8);
    break;
  case EF_GUARD4:
    this->BlackMaximize("effect\\성체강복.tga");
    if (this->stateCnt >= 10 && this->stateCnt <= 30) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 250, 250, 0);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_ELECTRIC3:
    if (this->stateCnt == 5) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<122>(*this, "effect\\MAGNETICFIELD.wav", 0.0f);
    }
    this->ElectricRingEarly(0, 0);
    this->ElectricRingEarly(0, 180);
    break;
  case EF_DETECT4:
    this->TexturedSkillAura(4);
    break;
  case EF_DETECT3:
    this->TexturedSkillAura(3);
    break;
  case EF_AGIUP3:
    if (this->stateCnt < 61) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 155, 155, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->IncAgilityCenter(3);
    break;
  case EF_AGIUP2:
    if (this->stateCnt < 61) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 155, 155, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    this->IncAgilityCenter(2);
    break;
  case EF_CASTSPIN2:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<123>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    }
    if (this->parent->render.state == ST_STAND || this->parent->render.state == ST_ATTACK) {
      if (this->stateCnt <= 15) {
        this->parent->render.angle += 12.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      } else if (this->stateCnt <= 30) {
        this->parent->render.angle += 18.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      } else if (this->stateCnt <= 40) {
        this->parent->render.angle += 24.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      } else {
        this->parent->render.angle += 48.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      }
    }
    break;
  case EF_SHIELDBOOMERANG4:
    this->TexturedShieldThrow("유저인터페이스\\item\\배틀액스.bmp");
    break;
  case EF_GUMGANG4:
    this->TexturedCrossKind("effect\\ring_purple.tga", 1);
    break;
  case EF_POISONWAV:
    if (this->stateCnt == 1) {
      g_soundMgr->PlayWave("effect\\assasin_enchantpoison.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      g_soundMgr->PlayWave("effect\\EF_PoisonAttack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;
  case EF_VULCANWAV:
    if (this->stateCnt == 45) {
      g_soundMgr->PlayWave("effect\\데스페라도.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;
  case EF_POISONSMOKE:
  case EF_POISONSMOKE2:
    this->PoisonAttack(1);
    break;
  case EF_RG_COIN4:
    if (this->stateCnt == 1 || this->stateCnt == 11 || this->stateCnt == 21 || this->stateCnt == 31) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<124>(*this, "effect\\복호격.wav", 0.0f);
    }
    this->TexturedSprayKind("유저인터페이스\\item\\루드라의활.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\아트로스의흉기.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\모닝스타.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\바스타드소드.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\글레이브.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\블레이드휩.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\드래곤슬레이어.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\배틀액스.bmp", 5.0f, 0);
    break;
  case EF_ROLLING1:
    this->TexturedSlam("effect\\회전카운터1.tga", 0, 0);
    break;
  case EF_ROLLING2:
    this->TexturedSlam("effect\\회전카운터2.tga", 0, 0);
    break;
  case EF_ROLLING3:
    this->TexturedSlam("effect\\회전카운터3.tga", 0, 0);
    break;
  case EF_ROLLING4:
    this->TexturedSlam("effect\\회전카운터4.tga", 0, 0);
    break;
  case EF_ROLLING5:
    this->TexturedSlam("effect\\회전카운터5.tga", 0, 0);
    break;
  case EF_ROLLING6:
    this->TexturedSlam("effect\\회전카운터6.tga", 0, 0);
    break;
  case EF_ROLLING7:
    this->TexturedSlam("effect\\회전카운터7.tga", 0, 0);
    break;
  case EF_ROLLING8:
    this->TexturedSlam("effect\\회전카운터8.tga", 0, 0);
    break;
  case EF_ROLLING9:
    this->TexturedSlam("effect\\회전카운터9.tga", 0, 0);
    break;
  case EF_ROLLING10:
    this->TexturedSlam("effect\\회전카운터10.tga", 0, 0);
    break;
  case EF_HEARTASURA:
    this->TexturedSlam("effect\\kiss2.bmp", 2, 0);
    break;
  case EF_STIN6:
    if (this->stateCnt == 5 || this->stateCnt == 20 || this->stateCnt == 35 || this->stateCnt == 50 || this->stateCnt == 65) {
      this->placement.position = this->parent->placement.position;
      g_modeMgr.GetGameMode();
      if (this->stateCnt <= 50) {
        g_soundMgr->PlayWave("effect\\T_날라차기.wav", 0.0f, static_cast<float>(5 - this->stateCnt), 0.0f, 250, 40, 1.0f, 0);
      } else {
        g_soundMgr->PlayWave("effect\\T_날라차기.wav", 0.0f, -50.0f, 0.0f, 250, 40, 1.0f, 0);
      }
    }
    break;
  case EF_POTION_BERSERK2:
    if (!this->Potion_Awakening()) {
      return false;
    }
    break;
  case EF_ORATIO:
    this->TexturedAura("effect\\마법진1-3.bmp", 19);
    break;
  case EF_VENOMIMPRESS:
    this->TexturedAura("effect\\베놈_상태.bmp", 22);
    break;
  case EF_FROSTMISTY:
    this->TexturedAura("effect\\빙결_상태.bmp", 22);
    break;
  case EF_COLDSTATUS:
    this->TexturedAura("effect\\얼음결정체1.tga", 22);
    break;
  case EF_BURNING:
    this->TexturedAura("effect\\발화_상태.bmp", 22);
    break;
  case EF_GLASSWALL3:
    this->WhiteRingWave();
    if (!this->TexturedRisingRingStages("effect\\alpha_down.tga", 0)) {
      return false;
    }
    break;
  case EF_GLASSWALL4:
    this->TexturedColumn("effect\\ef_epitree.tga", 30);
    this->WhiteRingWave();
    this->TexturedRisingRingStages("effect\\alpha_down.tga", 1);
    break;
  case EF_GRADIUS_LASER:
    this->TexturedTripleOrbit("effect\\white02.bmp");
    break;
  case EF_CLEARTIME:
    if (this->stateCnt == 1) {
      PlayEffectWaveAt<125>(*this, "effect\\샤프슈팅.wav", 0.0f);
    }
    this->TexturedRisingOrbs("effect\\white02.bmp", 1);
    this->TexturedMark("effect\\storm2.tga", STACKED_RING_FAINT_PALE_BLUE);
    break;
  case EF_FIREBALL2:
    this->ShadedFireballVolley();
    break;
  case EF_CONCENTRATION2:
    if (this->stateCnt >= 10 && this->stateCnt <= 40) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
      }
      this->parent->SetColor(-1, 155, 155, 255);
    }
    if (!this->Concentration()) {
      return false;
    }
    break;
  case EF_AIMED_STR:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 1) {
      PlayEffectWaveAt<126>(*this, "aimed.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_ARROWSTORM_STR:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 1) {
      PlayEffectWaveAt<127>(*this, "arrowstorm.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_LAULAMUS_STR:
  case EF_LAUAGNUS_STR:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 1) {
      PlayEffectWaveAt<128>(*this, "lauagnus.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_MILSHIELD_STR:
    this->placement.position = this->parent->placement.position;
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_CLOAKING2:
    this->AssassinCloaking();
    break;
  case EF_MAGENTA_TRAP:
    this->TexturedClassChange(53);
    break;
  case EF_COBALT_TRAP:
    this->TexturedClassChange(52);
    break;
  case EF_MAIZE_TRAP:
    this->TexturedClassChange(51);
    break;
  case EF_VERDURE_TRAP:
    this->TexturedClassChange(54);
    break;
  case EF_NORMAL_TRAP:
    this->TexturedClassChange(50);
    break;
  case EF_EARTHWALL:
    this->StoneWall();
    break;
  case EF_SPR_SOULE:
    this->TexturedClassChange(39);
    break;
  case EF_CHOOKGI_FIRE:
    this->ElementalOrbit(ELEMENTAL_ORBIT_FIRE);
    break;
  case EF_CHOOKGI_WIND:
    this->ElementalOrbit(ELEMENTAL_ORBIT_LIGHTNING);
    break;
  case EF_CHOOKGI_WATER:
    this->ElementalOrbit(ELEMENTAL_ORBIT_WATER);
    break;
  case EF_CHOOKGI_GROUND:
    this->ElementalOrbit(ELEMENTAL_ORBIT_STONE);
    break;
  case EF_SOULBREAKER4:
    if (this->stateCnt == 20) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<129>(*this, "effect\\기공포.wav", 0.0f);
    }
    if (this->stateCnt >= 0 && this->stateCnt <= 10) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      this->parent->SetColor(-1, 155, 155, 255);
    }
    this->SonicWave(1);
    break;
  case EF_CHIMTO2:
    {
      this->placement.position = this->parent->placement.position;
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      if (this->stateCnt == 0) {
        g_soundMgr->PlayWave(
          "hundred.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z, 250, 40,
          1.0f, 0
        );
      }
    }
    this->CHIMTO(12);
    break;
  case EF_FROSTMYSTY:
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<130>(*this, "effect\\t_에너지방출.wav", 0.0f);
    }
    this->SaintWing("effect\\freeze_a.bmp");
    this->SnowFall("", 1);
    break;
  case EF_DETECT2:
    this->TexturedSkillAura(2);
    break;
  case EF_WINDCUTTER:
    if (this->stateCnt == 1) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<131>(*this, "effect\\wl_siennaexecrate.wav", 0.0f);
    }
    this->TexturedSkillAura(8);
    break;
  case EF_IGN_STR:
    this->TexturedSkillAura(7);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_CRIMSON_STR:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 1) {
      PlayEffectWaveAt<132>(*this, "crimson_r.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_HELL_STR:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 1) {
      PlayEffectWaveAt<133>(*this, "hell_in.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_CHAINL_STR:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 1) {
      PlayEffectWaveAt<134>(*this, "chainlight.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_SOULBREAKER3:
    if (this->stateCnt == 20) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<135>(*this, "effect\\기공포.wav", 0.0f);
    }
    if (this->stateCnt >= 0 && this->stateCnt <= 10) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      this->parent->SetColor(-1, 205, 205, 0);
    }
    this->SonicWave(1);
    break;
  case EF_FORESTLIGHT5:
    this->ForestLight("effect\\cloud11.tga", 12);
    break;
  case EF_FIREPILLARON2:
    this->RingStack(1);
    for (int index = 0; index < 3; ++index) {
      this->TexturedSpreadFlat("effect\\ring_white.tga", 11);
    }
    break;
  case EF_BOTTOM_BLUE:
  case EF_BOTTOM_BLUE2:
    this->TexturedFourRing("effect\\ring_blue.tga", 10);
    this->TexturedFourRing("effect\\ring_blue.tga", 11);
    break;
  case EF_YELLOWFLY1:
    this->WhiteLightSparkle(0);
    break;
  case EF_YELLOWFLY2:
    this->WhiteLightSparkle(1);
    break;
  case EF_YELLOWFLY3:
    this->WhiteLightSparkle(2);
    break;
  case EF_MAP_MAGICWALL:
    this->WaterfallSheets(0, 10, 10);
    for (int index = 0; index < 2; ++index) {
      if (index % 2 == 0) {
        this->FreezingCircle(6);
      } else {
        this->FreezingCircle(6);
      }
    }
    break;
  case EF_MAP_GREENLIGHT:
    this->TexturedAura("effect\\b.bmp", 18);
    this->TexturedAura("effect\\glow02.bmp", 16);
    this->TexturedAura("effect\\glow02.bmp", 17);
    this->FreezingCircle(5);
    break;
  case EF_MAP_GREENLIGHT2:
    this->TexturedAura("effect\\b.bmp", 18);
    this->TexturedAura("effect\\glow03.bmp", 16);
    this->TexturedAura("effect\\glow03.bmp", 17);
    this->FreezingCircle(7);
    break;
  case EF_STORM_MIN:
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<136>(*this, "effect\\wizard_stormgust.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_CIRCLELIGHT:
    this->TexturedBeams("effect\\alpha_upper.tga", 0);
    this->FreezingCircle(4);
    break;
  case EF_ITEM318:
    this->TexturedClassChange(37);
    break;
  case EF_CLOUD7:
    for (int index = 0; index < 80; ++index) {
      this->SkyCloud(7);
    }
    break;
  case EF_CLOUD8:
    for (int index = 0; index < 80; ++index) {
      this->SkyCloud(8);
    }
    break;
  case EF_GLOW1:
    this->TexturedAura("effect\\glow01.bmp", 14);
    break;
  case EF_GLOW2:
    this->TexturedAura("effect\\glow02.bmp", 14);
    break;
  case EF_GLOW11:
    this->TexturedAura("effect\\glow11.bmp", 15);
    break;
  case EF_GLOW12:
    this->TexturedAura("effect\\glow12b .bmp", 14);
    break;
  case EF_GLOW4:
    this->Map_MagicZone("effect\\glow04.bmp", 5);
    for (int index = 2; index < 21; index += 2) {
      this->TexturedOrbitDust("effect\\mpa3.tga", index, 2);
    }
    break;
  case EF_MAP_GHOST:
    this->FreezingCircle(3);
    break;
  case EF_DUST:
    this->TorchDust(0);
    break;
  case EF_TORCH_RED:
    this->TorchDust(1);
    break;
  case EF_TORCH_GREEN:
    this->TorchDust(2);
    break;
  case EF_TORCH_PURPLE:
    this->TorchDust(3);
    break;
  case EF_MAP_MAGICZONE:
    this->Map_MagicZone("effect\\mjin2.tga", 0);
    this->Map_MagicZone("effect\\mjin.tga", 1);
    this->Map_Pika("effect\\pikapika2.bmp");
    this->WideTripleRingStack("effect\\ring_blue.tga");
    break;
  case EF_MAP_MAGICZONE2:
    this->Map_MagicZone("effect\\mjin2.tga", 2);
    this->Map_MagicZone("effect\\mjin.tga", 3);
    for (int index = 2; index < 21; index += 2) {
      this->TexturedOrbitDust("effect\\mpa3.tga", index, 0);
    }
    break;
  case EF_MAP_MAGICZONE3:
    this->Map_MagicZone("effect\\마법진1-1.bmp", 4);
    this->Map_MagicZone("effect\\마법진1-2.bmp", 14);
    this->Map_MagicZone("effect\\마법진1-3.bmp", 4);
    break;
  case EF_MAP_MAGICZONE4:
    this->Map_MagicZone("effect\\마법진2-1.bmp", 4);
    this->Map_MagicZone("effect\\마법진2-2.bmp", 14);
    this->Map_MagicZone("effect\\마법진2-3.bmp", 4);
    break;
  case EF_POK_LOVE:
    this->TexturedClassChange(32);
    break;
  case EF_POK_WHITE:
    this->TexturedClassChange(33);
    break;
  case EF_POK_VALEN:
    this->TexturedClassChange(34);
    break;
  case EF_POK_BIRTH:
    this->TexturedClassChange(35);
    break;
  case EF_POK_CHRISTMAS:
    this->TexturedClassChange(36);
    break;
  case EF_MAPSPHERE:
    this->TexturedAura("effect\\구체2.bmp", 12);
    this->TexturedAura("effect\\구체3.bmp", 13);
    this->TexturedAura("effect\\구체4.bmp", 11);
    this->TexturedAura("effect\\구체5.bmp", 10);
    break;
  case EF_MAPSPHERE2:
    this->TexturedAura("effect\\구체12.bmp", 12);
    this->TexturedAura("effect\\구체3.bmp", 13);
    this->TexturedAura("effect\\구체14.bmp", 11);
    this->TexturedAura("effect\\구체15.bmp", 10);
    break;
  case EF_GREEN99_3:
    this->FreezingCircle(2);
    break;
  case EF_GREEN99_5:
    this->TripleRingStack("effect\\ring_white.tga", 1);
    break;
  case EF_GREEN99_6:
    this->TexturedDoubleRing("effect\\pikapika2.bmp", 1);
    break;
  case EF_CRITICALWOUND:
    if (this->stateCnt == 1) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<137>(*this, "effect\\wideb.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_NPC_SLOWCAST:
    this->TexturedAura("effect\\blast_mine##clock.bmp", 4);
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<138>(*this, "effect\\EF_DecAgility.wav", 0.0f);
    }
    break;
  case EF_GUARD3:
    this->KyrieGuard("effect\\guardK.tga", 2);
    break;
  case EF_BOTTOM_EVILLAND:
    this->Bottom_Music("effect\\curse.bmp", 6);
    break;
  case EF_BOTTOM_RUNNER:
    this->TexturedHalo("effect\\hanmoon1.tga", 3);
    break;
  case EF_BOTTOM_TRANSFER:
    this->TexturedHalo("effect\\hanmoon2.tga", 3);
    break;
  case EF_DA_SPACE:
    if ((this->parent->render.flags & 2) == 0) {
      this->parent->render.flags += 2;
      if (this->stateCnt < 25) {
        this->parent->render.outlineAlpha = static_cast<unsigned char>(this->stateCnt * 8);
      } else {
        this->parent->render.outlineAlpha = 200;
      }
    }
    break;
  case EF_NPC_EARTHQUAKE:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<139>(*this, "effect\\earth_quake.wav", 0.0f);
    }
    this->TexturedClassChange(31);
    if (this->stateCnt == 0 || this->stateCnt == 35 || this->stateCnt == 70) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    break;
  case EF_BUBBLE_DROP:
    this->Bubble_Drop();
    break;
  case EF_UNDEADBODY:
    if ((this->parent->render.flags & 0x80000) == 0) {
      this->parent->render.flags += 0x80000;
      if (this->stateCnt < 200) {
        this->parent->render.outlineAlpha = this->stateCnt;
      } else {
        this->parent->render.outlineAlpha = 200;
      }
    }
    break;
  case EF_UNDEADBODY_DEL:
    if (this->stateCnt < 40) {
      if ((this->parent->render.flags & 0x80000) == 0) {
        this->parent->render.flags += 0x80000;
        this->parent->render.outlineAlpha = static_cast<unsigned char>(200 - this->stateCnt * 5);
      }
    }
    break;
  case EF_ISSEN:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<140>(*this, "effect\\일섬.wav", 0.0f);
    }
    this->TexturedClassChange(18);
    break;
  case EF_KASUMIKIRI:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<141>(*this, "effect\\안개베기.wav", 0.0f);
    }
    this->TexturedClassChange(17);
    break;
  case EF_KIRIKAGE:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<142>(*this, "effect\\그림자베기.wav", 0.0f);
    }
    this->TexturedClassChange(15);
    break;
  case EF_DAMAGE1:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<143>(*this, "effect\\EF_hit2.wav", 0.0f);
      this->parent->SendMsg(nullptr, AM_MAKE_NUMBER, 1, 0xFFFF0000, MET_NUMBER_HEAL, 0, 0, 0);
    }
    break;
  case EF_DAMAGE1_2:
    if (this->stateCnt == 0) {
      this->parent->SendMsg(nullptr, AM_MAKE_NUMBER, 1, 0xFFFF0000, MET_NUMBER_HEAL, 0, 0, 0);
    }
    break;
  case EF_DAMAGE1_3:
    if (this->stateCnt == 0) {
      this->parent->SendMsg(nullptr, AM_MAKE_NUMBER, 1, 0xFFFF00FF, MET_NUMBER_HEAL, 0, 0, 0);
    }
    break;
  case EF_SPREADATTACK:
    this->TexturedClassChange(28);
    break;
  case EF_RAPIDSHOWER:
    if (this->stateCnt == 20) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<144>(*this, "effect\\래피드샤워.wav", 0.0f);
    }
    this->TexturedClassChange(26);
    break;
  case EF_MAGICALBULLET:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<145>(*this, "effect\\매지컬블릿.wav", 0.0f);
    }
    this->TexturedClassChange(27);
    break;
  case EF_TRIPLEACTION:
    if (this->stateCnt == 25) {
      this->placement.position = this->parent->placement.position;
      g_modeMgr.GetGameMode();
      g_soundMgr->PlayWave("effect\\트리플액션.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->TexturedClassChange(30);
    break;
  case EF_TRACKING:
    this->TexturedClassChange(29);
    break;
  case EF_LIGHTNING_S:
    this->TexturedClassChange(21);
    break;
  case EF_WALLOFTHORN:
    this->TexturedClassChange(61);
    break;
  case EF_VACUUM:
    this->TexturedClassChange(64);
    this->TexturedClassChange(65);
    break;
  case EF_DEMONICFIRE:
    this->MonsterSpriteBurst(10);
    break;
  case EF_DEMONICFIRE2:
    this->MonsterSpriteBurst(11);
    break;
  case EF_DEMONICFIRE3:
    this->MonsterSpriteBurst(12);
    break;
  case EF_DEMONICFIRE4:
    this->MonsterSpriteBurst(15);
    break;
  case EF_BLIND_S:
    this->TexturedClassChange(22);
    break;
  case EF_POISON_S:
    this->TexturedClassChange(23);
    break;
  case EF_FREEZING_S:
    this->TexturedClassChange(24);
    break;
  case EF_FLARE_S:
    this->TexturedClassChange(25);
    break;
  case EF_SU_LUNATIC_CARROT_BEAT:
    this->TexturedClassChange(90);
    break;
  case EF_TATAMI:
    this->TexturedClassChange(16);
    break;
  case EF_BAKU:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<146>(*this, "effect\\폭염룡.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_HYOUSYOURAKU:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<147>(*this, "effect\\빙정락.wav", 0.0f);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_KAEN:
    this->TexturedClassChange(19);
    break;
  case EF_DESPERADO:
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<148>(*this, "effect\\데스페라도.wav", 0.0f);
    }
    this->TexturedClassChange(20);
    break;
  case EF_CHOOKGI3:
    this->ElementalOrbit(ELEMENTAL_ORBIT_SPIRIT_SPHERE3);
    break;
  case EF_BASH3D5:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<149>(*this, "effect\\더스트샷.wav", 0.0f);
    }
    for (int index = 0; index < 6; ++index) {
      this->TexturedQuadSpin("effect\\alpha_center.tga", index, 5);
    }
    break;
  case EF_RG_COIN3:
    if (this->stateCnt == 21) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<150>(*this, "effect\\디스암.wav", 0.0f);
    }
    this->TexturedSprayKind("유저인터페이스\\item\\골드룩스.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\더개리슨.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\더블샷건.bmp", 5.0f, 0);
    this->TexturedSprayKind("유저인터페이스\\item\\더스크.bmp", 5.0f, 0);
    break;
  case EF_STIN5:
    if (this->stateCnt == 1) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<151>(*this, "effect\\t_바람방출.wav", 0.0f);
    }
    this->TexturedSlashCross("effect\\270바람.tga");
    break;
  case EF_CHEMICAL4:
    if (this->stateCnt == 28) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<152>(*this, "effect\\피어싱샷.wav", 0.0f);
    }
    for (int index = 0; index < 4; ++index) {
      this->LineStreakLayered(20);
      this->LineStreakLayered(21);
    }
    break;
  case EF_THUNDERSTORM2:
    this->Thunderstorm2();
    break;
  case EF_STIN4:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<153>(*this, "effect\\풍인.wav", 0.0f);
    }
    for (int index = 0; index < this->count; ++index) {
      this->TexturedSlashWave("effect\\270바람.tga", index % 2);
    }
    break;
  case EF_THROWITEM6:
    this->ThrowItem("유저인터페이스\\item\\베넘나이프.bmp", 3);
    break;
  case EF_THROWITEM7:
    this->ThrowItem("유저인터페이스\\item\\수리검.bmp", 3);
    break;
  case EF_THROWITEM8:
    this->ThrowItem("유저인터페이스\\item\\쿠나이_독.bmp", 3);
    break;
  case EF_THROWITEM9:
    this->ThrowItem("유저인터페이스\\item\\풍마_열화.bmp", 3);
    break;
  case EF_THROWITEM10:
    this->ThrowItem("effect\\coin_a.bmp", 3);
    break;
  case EF_BOTTOM_SUITON:
    this->TexturedFlare("effect\\ring_blue.tga", 14, 0.0f, 0.0f);
    break;
  case EF_HYOUSENSOU:
    this->EarthSpike(2);
    break;
  case EF_KOUENKA:
    this->SakuraFireArrow();
    for (int index = 0; index < 2; ++index) {
      this->TexturedQuadSpin("effect\\alpha_center.tga", index, 2);
    }
    break;
  case EF_BUNSINJYUTSU:
    this->SpawnPaleBlur();
    break;
  case EF_BUNSINJYUTSU2:
    this->SpawnLightBlur();
    break;
  case EF_COOKING_OK:
    if (this->stateCnt == 45) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<154>(*this, "_heal_effect.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_COOKING_FAIL:
    if (this->stateCnt == 50) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<155>(*this, "caramel_die.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_TEMP_OK:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<156>(*this, "_heal_effect.wav", 0.0f);
    }
    this->TexturedAura("effect\\success.bmp", 3);
    break;
  case EF_TEMP_FAIL:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<157>(*this, "caramel_die.wav", 0.0f);
    }
    this->TexturedAura("effect\\failed.bmp", 3);
    break;
  case EF_FVOICE:
    this->CHIMTO(2);
    break;
  case EF_WINK:
    this->CHIMTO(1);
    break;
  case EF_NPC_STOP2:
    this->NpcStop(2);
    break;
  case EF_NPC_STOP2_DEL:
    if (this->stateCnt == 0) {
      this->parent->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NPC_STOP2, 0, 0, 0, 0, 0);
    }
    break;
  case EF_SIGHT2:
    {
      this->placement.position = this->parent->placement.position;
      CGameMode* gameMode = g_modeMgr.GetGameMode();
      RagEffectFaceVertex vertex = TransformVert(gameMode->camera->frame.view, this->parent->placement.position);
      this->tlvertX = vertex.x;
      this->tlvertY = vertex.y;
      if (this->stateCnt % 2 == 0) {
        const int angle = static_cast<int>(this->stateCnt * -5.0f);
        const float sine = ClientSine(angle);
        const float cosine = ClientCosine(angle);
        GetRadian(angle);
        const float radius = 15.0f;
        this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
        this->lastPrim->duration = 20;
        CEffectPrim* prim = this->lastPrim;
        SetVector(prim->deltaPos2, radius * sine, -20.0f, -radius * cosine);
        prim->deltaPosAccel.y = 0.1f;
        this->lastPrim->animSpeed = 3;
        this->lastPrim->size = 2.5f;
        this->lastPrim->sizeSpeed = -0.1f;
        this->lastPrim->alpha = 50.0f;
        this->lastPrim->alphaSpeed = -3.0f;
        this->lastPrim->SetSpriteName("이팩트\\Sight.spr");
        this->lastPrim->SetActionName("이팩트\\Sight.act");
        this->lastPrim->InitSegment();
      }
    }
    break;
  case EF_KAIZEL:
    if (this->stateCnt == 15) {
      this->JobLvUp50_2(0);
      this->JobLvUp50_2(45);
    }
    break;
  case EF_ANGEL3:
    this->SuperAngel(11, 0);
    this->SuperAngel(10, 0);
    break;
  case EF_TWILIGHT1:
    for (int index = 0; index < 80; ++index) {
      this->ScatterItemIcons(0);
    }
    break;
  case EF_TWILIGHT2:
    for (int index = 0; index < 80; ++index) {
      this->ScatterItemIcons(1);
    }
    break;
  case EF_TWILIGHT3:
    for (int index = 0; index < 80; ++index) {
      this->ScatterItemIcons(2);
    }
    break;
  case EF_BLUEBODY:
    if ((this->parent->render.flags & 0x4000) == 0 && this->stateCnt <= 150) {
      this->parent->render.flags += 0x4000;
      this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt / 3);
    }
    break;
  case EF_MADNESS_BLUE:
    if (this->stateCnt % 4 == 0) {
      if ((this->parent->render.flags & 0x4000) == 0) {
        this->parent->render.flags += 0x4000;
        this->parent->render.tintPhase = 20;
      }
    }
    break;
  case EF_MADNESS_RED:
    if (this->stateCnt % 4 == 0) {
      if ((this->parent->render.flags & 0x40000) == 0) {
        this->parent->render.flags += 0x40000;
        this->parent->render.tintPhase = 20;
      }
    }
    break;
  case EF_HATED:
    if (this->stateCnt < 200 && (this->parent->render.flags & 0x4000) == 0) {
      this->parent->render.flags += 0x4000;
      if (this->stateCnt <= 25) {
        this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt);
      }
      if (this->stateCnt >= 151 && this->stateCnt <= 175) {
        this->parent->render.tintPhase = static_cast<unsigned char>(175 - this->stateCnt);
      }
    }
    this->ParticleTime("effect\\white02.bmp", 1);
    break;
  case EF_HATED2:
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<158>(*this, "effect\\T_따듯한마법.wav", 0.0f);
    }
    this->ParticleTime("effect\\white02.bmp", 3);
    break;
  case EF_BABYBODY_BACK:
    if (this->stateCnt <= 15 && (this->parent->render.flags & 16) == 0) {
      this->parent->render.flags += 16;
      this->parent->render.shrinkPhase = static_cast<unsigned char>(45 - this->stateCnt * 3);
    }
    break;
  case EF_THROWITEM4:
    this->ThrowItem("유저인터페이스\\item\\화염병.bmp", 10);
    this->ThrowItem("유저인터페이스\\item\\염산병.bmp", 11);
    break;
  case EF_THROWITEM5:
    this->ThrowItem("유저인터페이스\\item\\버서크포션.bmp", 1);
    break;
  case EF_GREENBODY:
    if (this->stateCnt < 31) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 0, 255, 0);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_PURPLEBODY:
    if (this->stateCnt < 31) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 255, 0, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_ACIDDEMON:
    if (this->stateCnt == 5) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    this->TexturedFireWall("effect\\ring_black.tga", 33);
    break;
  case EF_CLOUD4:
    for (int index = 0; index < 80; ++index) {
      this->SkyCloud(3);
    }
    break;
  case EF_CLOUD5:
    for (int index = 0; index < 80; ++index) {
      this->SkyCloud(4);
    }
    break;
  case EF_CLOUD6:
    for (int index = 0; index < 80; ++index) {
      this->SkyCloud(5);
    }
    break;
  case EF_TAROTCARD1:
    this->TexturedAura("effect\\Tarot01.tga", 1);
    break;
  case EF_TAROTCARD2:
    this->TexturedAura("effect\\Tarot02.tga", 1);
    break;
  case EF_TAROTCARD3:
    this->TexturedAura("effect\\Tarot03.tga", 1);
    break;
  case EF_TAROTCARD4:
    this->TexturedAura("effect\\Tarot04.tga", 1);
    break;
  case EF_TAROTCARD5:
    this->TexturedAura("effect\\Tarot05.tga", 1);
    break;
  case EF_TAROTCARD6:
    this->TexturedAura("effect\\Tarot06.tga", 1);
    break;
  case EF_TAROTCARD7:
    this->TexturedAura("effect\\Tarot07.tga", 1);
    break;
  case EF_TAROTCARD8:
    this->TexturedAura("effect\\Tarot08.tga", 1);
    break;
  case EF_TAROTCARD9:
    this->TexturedAura("effect\\Tarot09.tga", 1);
    break;
  case EF_TAROTCARD10:
    this->TexturedAura("effect\\Tarot10.tga", 1);
    break;
  case EF_TAROTCARD11:
    this->TexturedAura("effect\\Tarot11.tga", 1);
    break;
  case EF_TAROTCARD12:
    this->TexturedAura("effect\\Tarot12.tga", 1);
    break;
  case EF_TAROTCARD13:
    this->TexturedAura("effect\\Tarot13.tga", 1);
    break;
  case EF_TAROTCARD14:
    this->TexturedAura("effect\\Tarot14.tga", 1);
    break;
  case EF_GRAVITATION:
    this->Gravitation();
    break;
  case EF_DOUBLECASTBODY:
    if (this->stateCnt >= 10 && this->stateCnt <= 50) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 255, 0, 0);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_CARTTER:
    if (this->stateCnt == 30) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<159>(*this, "effect\\wizard_fire_pillar_b.wav", 0.0f);
    }
    for (int index = 0; index < 4; ++index) {
      this->TexturedTumble("effect\\whitelight.tga", 0);
    }
    break;
  case EF_BOTTOM_HERMODE:
    this->TexturedSpin("effect\\white02.bmp");
    break;
  case EF_CHEMICAL2DASH:
    for (int index = 0; index < 4; ++index) {
      this->LineStreakLayered(10);
      this->LineStreakLayered(11);
    }
    if (this->stateCnt == 44) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<160>(*this, "effect\\연주붕격.wav", 0.0f);
    }
    if (this->stateCnt >= 20 && this->stateCnt <= 100) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 255, 150);
    }
    break;
  case EF_GROUNDSAMPLE:
    this->GROUNDSAMPLE();
    break;
  case EF_GI_EXPLOSION:
    this->TexturedCrossFade("effect\\ring_blue.tga");
    break;
  case EF_BEGINASURA11:
    this->BeginAsura(1);
    break;
  case EF_05VAL:
    this->Vallentine(2);
    break;
  case EF_ITEMFAST:
    this->Vallentine(3);
    break;
  case EF_MEMORIZE:
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<161>(*this, "effect\\priest_suffragium.wav", 0.0f);
    }
    if (this->stateCnt >= 10 && this->stateCnt <= 35) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 250, 250, 100);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_SHRINK:
    if (this->stateCnt == 5) {
      PlayEffectWaveAt<162>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    }
    if (this->stateCnt >= 5 && this->stateCnt <= 25) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 250, 250, 100);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_CHOOKGI2:
    this->ElementalOrbit(ELEMENTAL_ORBIT_SPIRIT_SPHERE2);
    break;
  case EF_SLIM:
    this->TexturedRain("유저인터페이스\\item\\레드슬림포션.bmp", 1);
    this->TexturedLevelRing("effect\\bbbb.bmp", -16, 1);
    break;
  case EF_SLIM2:
    this->TexturedRain("유저인터페이스\\item\\옐로우슬림포션.bmp", 2);
    this->TexturedLevelRing("effect\\bbbb.bmp", -16, 2);
    break;
  case EF_SLIM3:
    this->TexturedRain("유저인터페이스\\item\\화이트슬림포션.bmp", 3);
    this->TexturedLevelRing("effect\\bbbb.bmp", -16, 0);
    break;
  case EF_SOULLINK:
    {
      this->placement.position = this->parent->placement.position;
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      if (this->stateCnt == 0) {
        g_soundMgr->PlayWave(
          "effect\\T_캐스팅.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z,
          250, 40, 1.0f, 0
        );
      }
      if (this->stateCnt == 145) {
        g_soundMgr->PlayWave(
          "effect\\T_영혼.wav", this->placement.position.x - player->placement.position.x, -50.0f, this->placement.position.z - player->placement.position.z,
          250, 40, 1.0f, 0
        );
      }
    }
    this->TexturedOrbit("effect\\whitelight.tga");
    this->BeginAsura2(0);
    break;
  case EF_SOULLIGHT:
    this->TexturedStorm2("effect\\whitelight.tga", 0);
    break;
  case EF_AUTOSHADOWSPELL_ACTIVE:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<163>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    }
    if (this->parent->render.enabled != 0 && this->parent->render.state == ST_STAND) {
      if (this->stateCnt <= 15) {
        this->parent->render.angle += 12.0f;
      } else if (this->stateCnt <= 30) {
        this->parent->render.angle += 18.0f;
      } else if (this->stateCnt <= 40) {
        this->parent->render.angle += 24.0f;
      } else {
        this->parent->render.angle += 48.0f;
      }
      if (this->parent->render.angle > 360.0f) {
        this->parent->render.angle -= 360.0f;
      }
    }
    break;
  case EF_CASTSPIN:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<164>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    }
    if (this->parent->render.state == ST_STAND) {
      if (this->stateCnt <= 15) {
        this->parent->render.angle += 12.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      } else if (this->stateCnt <= 30) {
        this->parent->render.angle += 18.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      } else if (this->stateCnt <= 40) {
        this->parent->render.angle += 24.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      } else {
        this->parent->render.angle += 48.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      }
    }
    break;
  case EF_PIERCEBODY:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<165>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    }
    if (this->stateCnt >= 0 && this->stateCnt <= 140) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 250, 250, 100);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_GUARD2:
    this->BlackMaximize("effect\\a01.bmp");
    if (this->stateCnt >= 10 && this->stateCnt <= 30) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 250, 250, 250);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_RG_COIN2:
    if (this->stateCnt == 1 || this->stateCnt == 11 || this->stateCnt == 21 || this->stateCnt == 31) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<166>(*this, "effect\\복호격.wav", 0.0f);
    }
    for (int index = 0; index < 4; ++index) {
      this->TexturedSprayKind("effect\\shield.bmp", 5.0f, 0);
      this->TexturedSprayKind("effect\\sword.bmp", 9.0f, 0);
    }
    break;
  case EF_SHIELDBOOMERANG2:
    this->TexturedShieldThrow("effect\\토마.bmp");
    break;
  case EF_SHIELDBOOMERANG3:
    this->ShieldBoomerang3("effect\\shield_boomerang.bmp");
    break;
  case EF_EDP:
    this->EnchantPoison2();
    if (this->stateCnt < 81) {
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 255, 0, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_CHEMICALBODY:
    if (this->stateCnt < 31) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 0, 0, 255);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_BLUEFALL:
    this->WaterfallSheets(0, 0, 0);
    break;
  case EF_BLUEFALL_90:
    this->WaterfallSheets(1, 0, 0);
    break;
  case EF_FASTBLUEFALL:
    this->WaterfallSheets(0, 1, 0);
    break;
  case EF_FASTBLUEFALL_90:
    this->WaterfallSheets(1, 1, 0);
    break;
  case EF_BIG_PORTAL:
    this->TexturedMagicRing(0);
    break;
  case EF_BIG_PORTAL2:
    this->TexturedMagicRing(1);
    break;
  case EF_SCREEN_QUAKE:
    if (this->stateCnt < 100 && this->stateCnt % 5 == 0) {
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    break;
  case EF_HITTEXTURE:
    this->TexturedAura("effect\\freeze_a.bmp", 2);
    break;
  case EF_STIN3:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<167>(*this, "effect\\T_에너지방출.wav", 0.0f);
    }
    this->SMA(1);
    break;
  case EF_SMA:
    this->SMA(0);
    break;
  case EF_SMA2:
    this->TexturedBlueRing("effect\\ring_blue.tga");
    break;
  case EF_SMA3:
    this->TexturedComet("effect\\thunder_ball_0001.bmp", 1);
    break;
  case EF_QUAKEBODY3:
    if (this->stateCnt >= 31 && this->stateCnt <= 50) {
      this->parent->render.flags |= 0x2000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
    }
    break;
  case EF_QUAKEBODY4:
    if (this->stateCnt == 20) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<168>(*this, "effect\\ef_hit6.wav", 0.0f);
    }
    if (this->stateCnt > 20) {
      this->parent->render.flags |= 0x2000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
      if (this->stateCnt % 2 == 0) {
        this->parent->SetColor(-1, 250, 50, 50);
      } else {
        this->parent->SetColor(-1, 255, 255, 255);
      }
    }
    break;
  case EF_RED_HIT:
    if (this->stateCnt <= 16) {
      this->parent->render.flags |= 0x40000;
      this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt * 3);
    }
    break;
  case EF_BLUE_HIT:
    if (this->stateCnt <= 16) {
      this->parent->render.flags |= 0x4000;
      this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt * 3);
    }
    break;
  case EF_REDLIGHTBODY:
  case EF_EARTHSHAKER_BODY:
    if ((this->parent->render.flags & 0x40000) == 0) {
      this->parent->render.flags += 0x40000;
      if (this->stateCnt <= 200) {
        this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt * 0.125f);
      } else {
        this->parent->render.tintPhase = 25;
      }
    }
    break;
  case EF_RO2YEAR:
    this->Vallentine(4);
    break;
  case EF_SMA_READY:
    this->ParticleTime("effect\\white02.bmp", 2);
    break;
  case EF_STIN:
    if (this->stateCnt == 10) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<169>(*this, "effect\\T_바람마법.wav", 0.0f);
    }
    this->TexturedSlashFan("effect\\270바람.tga");
    break;
  case EF_STIN2:
    if (this->stateCnt == 5 || this->stateCnt == 20 || this->stateCnt == 35 || this->stateCnt == 50 || this->stateCnt == 65) {
      this->placement.position = this->parent->placement.position;
      g_modeMgr.GetGameMode();
      if (this->stateCnt <= 50) {
        g_soundMgr->PlayWave("effect\\T_날라차기.wav", 0.0f, static_cast<float>(5 - this->stateCnt), 0.0f, 250, 40, 1.0f, 0);
      } else {
        g_soundMgr->PlayWave("effect\\T_날라차기.wav", 0.0f, -50.0f, 0.0f, 250, 40, 1.0f, 0);
      }
    }
    this->TexturedSlashLevel("effect\\270바람.tga", 0);
    this->TexturedSlashLevel("effect\\270바람.tga", 1);
    break;
  case EF_HOMUNCASTING:
    this->TexturedSpellRings("effect\\ring_red.tga");
    break;
  case EF_HFLIMOON1:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<170>(*this, "effect\\h_moonlight_1.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_HFLIMOON2:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<171>(*this, "effect\\h_moonlight_2.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_HFLIMOON3:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<172>(*this, "effect\\h_moonlight_3.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_HO_UP:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<173>(*this, "levelup.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_CRYSTAL_BLUE:
    this->ColoredFlash(2, 0, 0, 255);
    break;
  case EF_FOOD01:
  case EF_FOOD02:
  case EF_FOOD03:
  case EF_FOOD04:
  case EF_FOOD05:
  case EF_FOOD06:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<174>(*this, "_heal_effect.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_HAMICASTLE:
    this->TexturedClassChange(0);
    break;
  case EF_HAMIBLOOD:
    this->TexturedClassChange(1);
    break;
  case EF_ITEM_THUNDER:
    this->TexturedClassChange(2);
    break;
  case EF_ITEM_CLOUD:
    this->TexturedClassChange(3);
    break;
  case EF_ITEM_CURSE:
    this->TexturedClassChange(4);
    break;
  case EF_ITEM_ZZZ:
    this->TexturedClassChange(5);
    break;
  case EF_ITEM_RAIN:
    this->TexturedClassChange(6);
    break;
  case EF_ITEM_LIGHT:
    this->ForestLight("effect\\cloud11.tga", 11);
    break;
  case EF_M01:
    this->TexturedClassChange(7);
    break;
  case EF_M02:
    if (this->stateCnt == 5) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<175>(*this, "effect\\풀버스터.wav", 0.0f);
    }
    this->TexturedClassChange(8);
    break;
  case EF_M03:
    this->TexturedClassChange(9);
    break;
  case EF_M04:
    this->TexturedClassChange(10);
    break;
  case EF_M05:
    this->TexturedClassChange(11);
    break;
  case EF_M06:
    this->TexturedClassChange(12);
    break;
  case EF_M07:
    this->TexturedClassChange(13);
    break;
  case EF_HAPGYEOK:
    this->TexturedClassChange(14);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_DRAGONFEAR:
    if (this->stateCnt == 1) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<176>(*this, "effect\\dragonfear.wav", 0.0f);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_MOCHI:
  case EF_LAMADAN:
  case EF_MAPAE:
  case EF_ITEMPOKJUK:
  case EF_TRACKCASTING:
  case EF_BULLSEYE:
  case EF_WIDECONFUSE:
  case EF_FLOWERLEAF:
  case EF_ITEM315:
  case EF_ITEM316:
  case EF_ITEM317:
  case EF_POK_JAP:
  case EF_ADO_STR:
  case EF_DHOWL_STR:
  case EF_2011RWC:
  case EF_2011RWC2:
  case EF_NO100_FIRECRACKER:
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_BLEEDING:
    if (this->stateCnt == 1) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<177>(*this, "effect\\wideb.wav", 0.0f);
    }
    this->ColoredFlash(1, 255, 0, 0);
    this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
    break;
  case EF_RUN_MAKE_OK:
  case EF_MIRESULT_MAKE_OK:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<178>(*this, "effect\\p_success.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_RUN_MAKE_FAILURE:
  case EF_MIRESULT_MAKE_FAIL:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<179>(*this, "effect\\p_failed.wav", 0.0f);
    }
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_ICEMINE:
    this->TexturedClassChange(84);
    break;
  case EF_ICEMINE_1:
    this->TexturedClassChange(85);
    break;
  case EF_MAXPAIN:
    this->KyrieGuard("effect\\guardK.tga", 3);
    break;
  case EF_YELLOBODY:
    this->parent->SetColor(-1, 251, 200, 4);
    break;
  case EF_COLORPAPER2:
    for (int index = 0; index < 50; ++index) {
      this->WeddingBurst("effect\\white02.bmp", 1);
    }
    break;
  case EF_GC_DARKCROW:
    if (!this->ProcessEZ2STR(0.0f, 40.0f, 0.0f)) {
      return false;
    }
    break;
  case EF_RK_DRAGONBREATH_WATER:
    this->TexturedClassChange(86);
    break;
  case EF_ALL_FULL_THROTTLE:
    if (!this->FullThrottle()) {
      return false;
    }
    break;
  case EF_SR_FLASHCOMBO:
    if (!this->FlashCombo()) {
      return false;
    }
    break;
  case EF_RK_LUXANIMA:
    if (!this->LuxAnima()) {
      return false;
    }
    break;
  case EF_SO_ELEMENTAL_SHIELD:
    if (!this->ElementalShield()) {
      return false;
    }
    break;
  case EF_AB_OFFERTORIUM:
    if (!this->Offertorium()) {
      return false;
    }
    break;
  case EF_AB_OFFERTORIUM_RING:
    if (!this->ProcessEZ2STR(0.0f, -5.0f - static_cast<CGameActor*>(this->parent)->MountHeightOffset(), 0.0f)) {
      return false;
    }
    break;
  case EF_WL_TELEKINESIS_INTENSE:
    if (!this->ProcessEZ2STR(0.0f, 0.0f, 0.0f)) {
      return false;
    }
    break;
  case EF_GN_ILLUSIONDOPING:
    if (!this->IllusionDoping()) {
      return false;
    }
    break;
  case EF_NC_MAGMA_ERUPTION:
    if (!this->ProcessEZ2STR(0.0f, -25.0f, 0.0f)) {
      return false;
    }
    break;
  case EF_LG_KINGS_GRACE:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      const vector3d offset = {0.0f, 0.0f, 0.0f};
      for (int angle = 0; angle < 1440; angle += 360) {
        this->lastPrim = this->LaunchEffectPrim(PP_GLOW_DISC, offset);
        this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
        this->lastPrim->duration = this->duration;
        this->lastPrim->slots[0].life = 1;
        CEffectPrim* prim = this->lastPrim;
        prim->slots[0].height[0] = 0.0f;
        prim->slots[0].height[1] = 0.0f;
        prim->slots[0].height[2] = 0.0f;
        prim->slots[0].height[3] = 0.0f;
        prim->slots[0].height[4] = 0.0f;
        prim->slots[0].height[5] = 0.0f;
        prim->slots[0].height[6] = static_cast<float>(angle / 4);
        prim->slots[0].height[7] = -8.0f;
        prim->slots[0].height[8] = 0.0f;
        prim->slots[0].height[9] = 0.0f;
        prim->slots[0].height[10] = 0.0f;
        prim->slots[0].distance = 8.0f;
        this->lastPrim->slots[0].flag1[0] = 1;
        this->lastPrim->slots[0].alphaB = 0;
        this->lastPrim->slots[0].process = 0;
        this->lastPrim->totalTexture = 1;
        this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
        this->lastPrim->textures[0] = g_texMgr.Load("effect\\lg_kings_grace.tga", 0, false, true, false);
      }
    }
    break;
  case EF_CLOUD10:
    for (int index = 0; index < 30; ++index) {
      this->SkyCloud(5);
    }
    break;
  case EF_BLOODDRAIN2:
    this->RedParticleSpray(1);
    break;
  case EF_NPC_WIDEWEB:
    this->TexturedClassChange(87);
    break;
  case EF_NPC_BURNT:
    this->TexturedClassChange(88);
    break;
  case EF_WHITEBODY:
    if ((this->parent->render.flags & 1) == 0) {
      this->parent->render.flags += 1;
    }
    this->parent->SetColor(-1, 255, 255, 255);
    break;
  case EF_JUMPBODY1:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<180>(*this, "effect\\T_회피2.wav", 0.0f);
    }
    if ((this->parent->render.flags & 0x10000) == 0 && this->stateCnt > 10) {
      this->parent->render.flags += 0x10000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt - 10);
    }
    break;
  case EF_ESCAPE:
    {
      float x = this->parent->placement.position.x - this->deltaPos.x;
      float y = this->parent->placement.position.y - this->deltaPos.y;
      float z = this->parent->placement.position.z - this->deltaPos.z;
      const float step = SquareRoot(x * x + y * y + z * z) * 0.5f;
      const float inverse = 1.0f / SquareRoot(x * x + y * y + z * z);
      x *= inverse;
      y *= inverse;
      z *= inverse;
      this->parent->SetColor(-1, 200, 200, 0);
      if (this->stateCnt % 5 == 0) {
        CHalluPC* hallu = new CHalluPC(static_cast<CPc*>(this->parent));
        hallu->placement.position = this->deltaPos;
        hallu->SendMsg(this, 0, 200, 200, 0, 0, 0, 0);
        WorldObjects<13>().push_back(hallu);
        this->deltaPos.x += x * step;
        this->deltaPos.y += y * step;
        this->deltaPos.z += z * step;
      }
    }
    break;
  case EF_XENO_SLASHER:
    if (this->stateCnt == 20) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<181>(*this, "effect\\기공포.wav", 0.0f);
    }
    if (this->stateCnt >= 0 && this->stateCnt <= 10) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      this->parent->SetColor(-1, 0, 255, 0);
    }
    this->SonicWave(2);
    break;
  case EF_POWER_OF_GAIA:
    this->TexturedPulseKind("effect\\ring_yellow.tga", 4);
    break;
  case EF_SU_CN_METEOR:
    for (int index = 0; index < 40; ++index) {
      this->SkyCloud(11);
      this->SkyCloud(12);
      this->SkyCloud(13);
      this->SkyCloud(14);
    }
    break;
  case EF_SU_SOUL_ATTACK:
    if (this->stateCnt >= EffectLifetime(EF_SU_SOUL_ATTACK) - 1) {
      this->stateCnt = 0;
    }
  case EF_CIRCLEPOWER:
    this->EmpShockBurst("effect\\emp shock.tga", 0);
    break;
  case EF_SU_SPIRIT_OF_LIFE:
    if (EffectLifetime(EF_SU_SPIRIT_OF_LIFE) - 1 <= this->stateCnt) {
      this->stateCnt = 0;
    }
    if ((this->parent->render.flags & 1) == 0) {
      this->parent->render.flags += 1;
    }
    this->parent->SetColor(-1, 255, 255, 255);
    break;
  case EF_SU_STOOP:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<182>(*this, "effect\\mon_금강불괴.wav", 0.0f);
    }
    break;
  case EF_RL_B_TRAP:
    this->ElementalOrbit(ELEMENTAL_ORBIT_RICH_COIN);
    break;
  case EF_RL_HAMMER_OF_GOD:
    for (int index = 0; index < 65; ++index) {
      this->SkyCloud(15);
    }
    break;
  case EF_RL_R_TRIP:
    this->parent->SetColor(-1, 220, 150, 0);
    break;
  case EF_IMMUNE_PROPERTY:
    this->KyrieGuard("effect\\guardK.tga", 4);
    break;
  case EF_MOVE_COORDINATE:
    for (int index = 0; index < 30; ++index) {
      this->WhiteLightTrail("effect\\whitelight.tga", 1);
    }
    for (int index = 0; index < 4; ++index) {
      this->TexturedScatterArc("effect\\peong1.tga", index * 90, 1);
      this->TexturedScatterArc("effect\\peong2.tga", index * 90, 1);
      this->TexturedScatterArc("effect\\peong3.tga", index * 90, 1);
      this->TexturedScatterArc("effect\\peong2.tga", index * 90, 1);
    }
    break;
  case EF_WARPZONE3:
    this->AlphaDownRipples("effect\\ring_red.tga", 1);
    break;
  case EF_SMA_BLACK:
    this->SMA(99);
    break;
  case EF_SMA_BLACK2:
    this->BlueRingStack();
    break;
  case EF_STIN_BLACK:
    if (this->stateCnt == 5 || this->stateCnt == 20 || this->stateCnt == 35 || this->stateCnt == 50 || this->stateCnt == 65) {
      this->placement.position = this->parent->placement.position;
      g_modeMgr.GetGameMode();
      if (this->stateCnt <= 50) {
        g_soundMgr->PlayWave("effect\\T_날라차기.wav", 0.0f, static_cast<float>(5 - this->stateCnt), 0.0f, 250, 40, 1.0f, 0);
      } else {
        g_soundMgr->PlayWave("effect\\T_날라차기.wav", 0.0f, -50.0f, 0.0f, 250, 40, 1.0f, 0);
      }
    }
    this->TexturedSlashLevel("effect\\270바람.tga", 4);
    this->TexturedSlashLevel("effect\\270바람.tga", 5);
    break;
  case EF_PEONG_BLACK:
    this->SonicSlashFan(1);
    if (this->stateCnt >= 50 && this->stateCnt <= 80) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, (125 - this->stateCnt) * 2, (125 - this->stateCnt) * 2, 250);
    }
    break;
  case EF_ENERGYDRAIN_BLACK:
    this->SonicSlashFan(2);
    if (this->stateCnt >= 50 && this->stateCnt <= 80) {
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, (125 - this->stateCnt) * 2, (125 - this->stateCnt) * 2, 250);
    }
    break;
  case EF_BLINK_BODY:
    if (this->stateCnt < 61) {
      if ((this->parent->render.flags & 8) != 0) {
        this->parent->render.flags += 8;
      }
      if (this->stateCnt % 2 == 0) {
        if ((this->parent->render.flags & 1) != 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 155, 155, 255);
      } else {
        this->parent->SetColor(-1, 50, 50, 50);
      }
    }
    break;
  case EF_LINELINK5:
    this->TrackCloud(0);
    break;
  case EF_SOLAR_EXPLOSION:
    if (this->stateCnt == 5) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<183>(*this, "effect\\mon_침투경.wav", 0.0f);
    }
    if (0 == (this->parent->render.flags & 0x40) && this->stateCnt >= 14 && this->GetDuration() > this->stateCnt) {
      this->parent->render.flags += 0x40;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt - 14);
    }
    break;
  case EF_SOUL_REAPER_COLLECT:
    this->DigitalSpace(EF_SOUL_REAPER_COLLECT);
    break;
  case EF_NEW_SEVERERAINSTORM_HIT:
    if (this->stateCnt % 30 == 0) {
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        g_effectMgr->Spawn(0, EF_MINEFFECT_SEVERERAINSTORM_CAST, this->parent->placement.position, 0, -1, 0, 0);
      } else {
        g_effectMgr->Spawn(0, EF_NEW_SEVERERAINSTORM_CAST, this->parent->placement.position, 0, -1, 0, 0);
      }
    }
    this->SevereRainstormCylinder(45, "", 3, 3.0f);
    this->SevereRainstormCylinder(45, "", 3, 3.0f);
    this->SevereRainstormCylinder(45, "", 3, 8.0f);
    this->SevereRainstormCylinder(45, "", 3, 8.0f);
    break;
  case EF_NEW_CART_TORNADO:
    if (this->stateCnt == 5) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<184>(*this, "effect\\T_회오리차기.wav", 0.0f);
    }
    if (this->stateCnt <= 47) {
      this->parent->render.angle += 30.0f;
      if (this->parent->render.angle > 360.0f) {
        this->parent->render.angle -= 360.0f;
      }
    }
    break;
  case EF_NEW_HEAVENS_DRIVE:
    this->StoneSpike();
    break;
  case EF_NEW_TRIPLEATTACK:
    for (int index = 0; index < 4; ++index) {
      this->LineStreak(0);
      this->LineStreak(1);
    }
    break;
  case EF_NEW_MOON_SLASH:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<185>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\new_comet\\new_comet_cast_ring\\ring_rainbow.tga", 20);
    }
    break;
  case EF_NEW_GRANDCROSS:
    if ((this->parent->render.flags & 0x4000) == 0) {
      this->parent->render.flags += 0x4000;
      if (this->stateCnt <= 150) {
        this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt / 8);
      } else {
        this->parent->render.tintPhase = 15;
      }
    }
    break;
  case EF_NEW_FROSTMISTY:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<186>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->QuadRingStackSized("effect\\new_jackfrost\\ring_ice.tga", 2);
    }
    break;
  case EF_NEW_JACKFROST_ART:
    {
      const vector3d offset = {0.0f, 0.0f, 0.0f};
      this->placement.position = this->parent->placement.position;
      if (this->stateCnt % 40 == 0) {
        for (int index = 1; index < 4; ++index) {
          int distance = rand() % 17;
          if (distance < 5) {
            distance = 5;
          }
          matrix rotation;
          rotation.MakeYRotation(static_cast<float>(index) * 5.0f * 20.0f / 180.0f * 3.141592f);
          const vector3d position{
            rotation.values[0] * static_cast<float>(distance) + rotation.values[3] * offset.y + rotation.values[6] * offset.z + rotation.values[9] +
              this->placement.position.x,
            rotation.values[1] * static_cast<float>(distance) + rotation.values[4] * offset.y + rotation.values[7] * offset.z + rotation.values[10] +
              this->placement.position.y,
            rotation.values[2] * static_cast<float>(distance) + rotation.values[5] * offset.y + rotation.values[8] * offset.z + rotation.values[11] +
              this->placement.position.z,
          };
          if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
            g_effectMgr->Spawn(0, EF_MINEFFECT_JACKFROST_RUNE, position, 0, -1, 0, 0);
          } else {
            g_effectMgr->Spawn(0, EF_NEW_JACKFROST_RUNE, position, 0, -1, 0, 0);
          }
        }
      }
      if (this->stateCnt == 0) {
        this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
        this->lastPrim->duration = this->duration;
        this->lastPrim->pattern |= 0x800;
        this->lastPrim->longitude = 0.0f;
        this->lastPrim->longSpeed = 2.5f;
        this->lastPrim->roll = 90.0f;
        this->lastPrim->changeWidthAccel = 0.0f;
        this->lastPrim->changeHeightAccel = 0.0f;
        this->lastPrim->widthSize = 40.0f;
        this->lastPrim->heightSize = 40.0f;
        this->lastPrim->widthSpeed = -1.0f;
        this->lastPrim->heightSpeed = -1.0f;
        this->lastPrim->changePoint = 20;
        this->lastPrim->changeWidthSpeed = 0.0f;
        this->lastPrim->changeHeightSpeed = 0.0f;
        this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
        this->lastPrim->red = 254;
        this->lastPrim->blue = 254;
        this->lastPrim->green = 254;
        this->lastPrim->textures[0] = g_texMgr.Load("effect\\new_jackfrost\\new_jackfrost_magicrune\\jack_magic_rune.tga", 0, false, true, false);
      }
    }
    break;
  case EF_WHITEIMPRISON_STATE:
    this->TexturedAura("effect\\Buff_Prison.bmp", 31);
    break;
  case EF_POK_THUNDER:
    this->TexturedClassChange(91);
    break;
  case EF_NEW_MAGNUM_BREAK:
    if (this->stateCnt >= 0) {
      this->parent->render.flags |= 0x1000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
    }
    if (this->stateCnt <= 30) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 0, 0, 255);
    }
    break;
  case EF_NEW_HEAL_BLUE:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      {
        const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
        g_soundMgr->PlayWave(
          "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f,
          this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
        );
      }
      this->TexturedQuadRingSized(45, "effect\\ring_blue.tga", 20);
      this->TexturedQuadRingSized(25, "effect\\ring_blue.tga", 21);
    }
    break;
  case EF_FLAME_TRAP_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      {
        const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
        g_soundMgr->PlayWave(
          "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f,
          this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
        );
      }
      this->TexturedQuadRingSized(45, "effect\\ring_red.tga", 44);
      this->TexturedQuadRingSized(25, "effect\\ring_red.tga", 44);
    }
    break;
  case EF_NEW_PRAMEN_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      {
        const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
        g_soundMgr->PlayWave(
          "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f,
          this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
        );
      }
      this->TexturedQuadRingSized(90, "effect\\new_pramen\\ring_blue.tga", 5);
    }
    break;
  case EF_NEW_HEAL_WHITE:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<187>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 22);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 22);
    }
    break;
  case EF_NEW_HEAL_YELLOW:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<188>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_yellow.tga", 23);
      this->TexturedQuadRingSized(25, "effect\\ring_yellow.tga", 23);
    }
    break;
  case EF_HAMIDEFENCE:
  case EF_FIREHIT2:
  case EF_WEWISH:
  case EF_POISON_MIST:
  case EF_ERASER_CUTTER:
  case EF_LAVA_SLIDE:
  case EF_SONIC_CLAW:
  case EF_TINDER_BREAKER:
  case EF_MIDNIGHT_FRENZY:
  case EF_VOLCANIC_ASH:
  case EF_ALL_RAY_OF_PROTECTION:
  case EF_VENOMFOG:
  case EF_DUSTSTORM:
  case EF_DANCE_BLADE_ATK:
  case EF_INVINCIBLEOFF2:
  case EF_DEATHSUMMON:
  case EF_NPC_CHILL:
    if (!this->EZ2STROnlyEffect()) {
      return false;
    }
    break;
  case EF_NEW_CROSSIMPACT_HIT:
    for (int index = 0; index < 2; ++index) {
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        this->LineStreakTextured(10, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(11, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(10, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
        this->LineStreakTextured(11, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
      } else {
        this->LineStreakTextured(10, "effect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(11, "effect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(10, "effect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
        this->LineStreakTextured(11, "effect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
      }
    }
    break;
  case EF_ABC_CHASING_LINE:
    {
      std::string path("effect\\ABYSS_CHASER\\ABC_CHASING_BREAK\\chasing_line\\");
      for (int index = 0; index < 2; ++index) {
        if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
          this->LineStreakTextured(20, (path + "min_line_pitch2.tga").c_str());
          this->LineStreakTextured(21, (path + "min_line_pitch2.tga").c_str());
          this->LineStreakTextured(20, (path + "min_line_pur.tga").c_str());
          this->LineStreakTextured(21, (path + "min_line_pur.tga").c_str());
        } else {
          this->LineStreakTextured(20, (path + "line_pitch2.tga").c_str());
          this->LineStreakTextured(21, (path + "line_pitch2.tga").c_str());
          this->LineStreakTextured(20, (path + "line_pur.tga").c_str());
          this->LineStreakTextured(21, (path + "line_pur.tga").c_str());
        }
      }
    }
    break;
  case EF_ABC_CROSSIMPACT_LINE:
    for (int index = 0; index < 2; ++index) {
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        this->LineStreakTextured(30, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(31, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(30, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
        this->LineStreakTextured(31, "effect\\mineffect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
      } else {
        this->LineStreakTextured(30, "effect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(31, "effect\\new_crossimpact\\new_crossimpact_line\\line_pitch.tga");
        this->LineStreakTextured(30, "effect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
        this->LineStreakTextured(31, "effect\\new_crossimpact\\new_crossimpact_line\\line_red.tga");
      }
    }
    break;
  case EF_NEW_GATEOFHELL:
    for (int index = 0; index < 4; ++index) {
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        this->LineStreakTextured(10, "effect\\mineffect\\new_gateofhell\\line_hell.tga");
        this->LineStreakTextured(11, "effect\\mineffect\\new_gateofhell\\line_hell.tga");
      } else {
        this->LineStreakTextured(10, "effect\\new_gateofhell\\line_hell.tga");
        this->LineStreakTextured(11, "effect\\new_gateofhell\\line_hell.tga");
      }
    }
    break;
  case EF_NEW_METALLICSOUND_LINE:
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      this->TexturedBeam(2, "effect\\mineffect\\new_metalicsound\\new_metalicsound_line\\met_damege_line_1.tga");
      this->TexturedForkBolt("effect\\mineffect\\new_metalicsound\\new_metalicsound_icon\\met_particle_1.tga", 2);
      this->TexturedForkBolt("effect\\mineffect\\new_metalicsound\\new_metalicsound_icon\\met_particle_2.tga", 2);
      this->TexturedForkBolt("effect\\mineffect\\new_metalicsound\\new_metalicsound_icon\\met_particle_3.tga", 2);
    } else {
      this->TexturedBeam(2, "effect\\new_metalicsound\\new_metalicsound_line\\met_damege_line_1.tga");
      this->TexturedForkBolt("effect\\new_metalicsound\\new_metalicsound_icon\\met_particle_1.tga", 2);
      this->TexturedForkBolt("effect\\new_metalicsound\\new_metalicsound_icon\\met_particle_2.tga", 2);
      this->TexturedForkBolt("effect\\new_metalicsound\\new_metalicsound_icon\\met_particle_3.tga", 2);
    }
    break;
  case EF_NEW_REVERBERATION:
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      this->TexturedDrop("effect\\mineffect\\new_reverberation\\melody_a.bmp", JITTER_QUAD_WHITE_ADDITIVE);
    } else {
      this->TexturedDrop("effect\\new_reverberation\\melody_a.bmp", JITTER_QUAD_WHITE_ADDITIVE);
    }
    this->WhiteRingRippleSized(28);
    break;
  case EF_NEW_REVERBERATION_NOTE:
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      this->TexturedSpinShards("effect\\mineffect\\new_reverberation\\rev_note_01.tga", 3);
      this->TexturedSpinShards("effect\\mineffect\\new_reverberation\\rev_note_02.tga", 3);
    } else {
      this->TexturedSpinShards("effect\\new_reverberation\\rev_note_01.tga", 3);
      this->TexturedSpinShards("effect\\new_reverberation\\rev_note_02.tga", 3);
    }
    break;
  case EF_GUARD5:
    this->KyrieGuard("effect\\guardK.tga", 5);
    break;
  case EF_MAGIC_CIRCLE_1:
    this->TexturedAura("effect\\마법진1-3.bmp", 32);
    break;
  case EF_BIO5_PLANT_GREEN:
  case EF_BIO5_PLANT_BLUE:
  case EF_BIO5_PLANT_YELLOW:
  case EF_BIO5_PLANT_WHITE:
  case EF_BIO5_PLANT_RED:
    if (this->stateCnt == 0) {
      CHalluPlant* plant = new CHalluPlant();
      plant->placement.position = this->placement.position;
      if (this->type == EF_BIO5_PLANT_GREEN) {
        plant->SetActionName("sprite\\몬스터\\green_plant.act");
        plant->SetActorJob(JT_GREEN_PLANT);
      } else if (this->type == EF_BIO5_PLANT_BLUE) {
        plant->SetActionName("sprite\\몬스터\\blue_plant.act");
        plant->SetActorJob(JT_BLUE_PLANT);
      } else if (this->type == EF_BIO5_PLANT_YELLOW) {
        plant->SetActionName("sprite\\몬스터\\yellow_plant.act");
        plant->SetActorJob(JT_YELLOW_PLANT);
      } else if (this->type == EF_BIO5_PLANT_WHITE) {
        plant->SetActionName("sprite\\몬스터\\white_plant.act");
        plant->SetActorJob(JT_WHITE_PLANT);
      } else if (this->type == EF_BIO5_PLANT_RED) {
        plant->SetActionName("sprite\\몬스터\\red_plant.act");
        plant->SetActorJob(JT_RED_PLANT);
      }
      plant->SetSprAct(plant->GetEffectiveJob(-1), plant->sex, 0);
      WorldObjects<14>().push_back(plant);
    }
    break;
  case EF_HELLSPLANT:
  case EF_POK_MAGIC:
    this->TexturedClassChange(63);
    break;
  case EF_NEW_EPICLESIS_AURA:
    this->WhiteRingRippleSized(29);
    break;
  case EF_NEW_SANCTUARY:
    this->BeginSpell8();
    break;
  case EF_NEW_SAFETYWALL:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      {
        const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
        g_soundMgr->PlayWave(
          "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f,
          this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
        );
      }
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 31);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 31);
    }
    break;
  case EF_NEW_SONICWAVE:
    this->TexturedFanSweep("effect\\new_sonicwave\\new_sonicwave\\son_wave_01.tga", 1);
    this->TexturedFanSweep("effect\\new_sonicwave\\new_sonicwave\\son_wave_00.tga", 0);
    break;
  case EF_NEW_EARTHDRIVE_CAST:
    this->BeginSpellEarthDrive();
    break;
  case EF_NEW_PNEUMA:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<189>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 42);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 42);
    }
    break;
  case EF_NEW_SW_CAST:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<190>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 43);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 43);
    }
    break;
  case EF_ABR_INFINITY_RING:
    if (this->parent != nullptr) {
      this->placement.position = this->parent->placement.position;
      if (this->stateCnt == 0) {
        PlayEffectWaveAt<191>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
        this->TexturedQuadRingSized(45, "effect\\new_abr_infinity\\ring_infinty.tga", 0);
        this->TexturedQuadRingSized(25, "effect\\new_abr_infinity\\ring_infinty.tga", 0);
      }
    }
    break;
  case EF_NEW_BATTLE_W_ENTITY:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<192>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\new_battle_w\\ABR_BATTLE_WARIOR.tga", 0);
      this->TexturedQuadRingSized(25, "effect\\new_battle_w\\ABR_BATTLE_WARIOR.tga", 0);
    }
    break;
  case EF_NEW_D_CANNON_ENTITY:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<193>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\new_d_cannon\\ABR_DUAL_CANNON.tga", 0);
      this->TexturedQuadRingSized(25, "effect\\new_d_cannon\\ABR_DUAL_CANNON.tga", 0);
    }
    break;
  case EF_PNEUMATICUS_PROCELLA_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<194>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\pneumaticusprocella\\pneumaticusprocella_cast\\ring_yellow.tga", 0);
      this->TexturedQuadRingSized(25, "effect\\pneumaticusprocella\\pneumaticusprocella_cast\\ring_yellow.tga", 0);
    }
    break;
  case EF_ABR_MOTHER:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<195>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\new_abr_mother\\abr_mother.tga", 0);
      this->TexturedQuadRingSized(25, "effect\\new_abr_mother\\abr_mother.tga", 0);
    }
    break;
  case EF_SINCERE_FAITH_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<196>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 45);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 45);
    }
    break;
  case EF_POWERFUL_FAITH_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<197>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 46);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 46);
    }
    break;
  case EF_FIRM_FAITH_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<198>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 47);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 47);
    }
    break;
  case EF_RESEARCH_REPORT_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<199>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 48);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 48);
    }
    break;
  case EF_WOODEN_WARRIOR_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<200>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 49);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 49);
    }
    break;
  case EF_WOODEN_FAIRY_RING:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      PlayEffectWaveAt<201>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
      this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 50);
      this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 50);
    }
    break;
  case EF_CLOUD_POISON_BODY:
    this->parent->SetColor(-1, 105, 105, 105);
    break;
  case EF_SPORE_EXPLOSION_DEBUFF_BODY:
    this->parent->SetColor(-1, 251, 200, 4);
    break;
  case EF_STATUS_CRATE_UP:
    return this->AgilityChange(1, "effect\\status_effect\\C_rate_Up.bmp");
  case EF_STATUS_CRATE_DOWN:
    return this->AgilityChange(0, "effect\\status_effect\\C_rate_Down.bmp");
  case EF_STATUS_HPLUS_UP:
    return this->AgilityChange(1, "effect\\status_effect\\H_plus_Up.bmp");
  case EF_STATUS_HPLUS_DOWN:
    return this->AgilityChange(0, "effect\\status_effect\\H_plus_Down.bmp");
  case EF_STATUS_MRES_UP:
    return this->AgilityChange(1, "effect\\status_effect\\Mres_Up.bmp");
  case EF_STATUS_MRES_DOWN:
    return this->AgilityChange(0, "effect\\status_effect\\Mres_Down.bmp");
  case EF_STATUS_PATK_UP:
    return this->AgilityChange(1, "effect\\status_effect\\P_atk_Up.bmp");
  case EF_STATUS_PATK_DOWN:
    return this->AgilityChange(0, "effect\\status_effect\\P_atk_Down.bmp");
  case EF_STATUS_RES_UP:
    return this->AgilityChange(1, "effect\\status_effect\\Res_Up.bmp");
  case EF_STATUS_RES_DOWN:
    return this->AgilityChange(0, "effect\\status_effect\\Res_Down.bmp");
  case EF_STATUS_SMATK_UP:
    return this->AgilityChange(1, "effect\\status_effect\\S_matk_Up.bmp");
  case EF_STATUS_SMATK_DOWN:
    return this->AgilityChange(0, "effect\\status_effect\\S_matk_Down.bmp");
  case EF_STATUS_PATK_SMATK_UP:
    return this->AgilityChange(1, "effect\\status_effect\\P_atk_S_matk_Up.bmp");
  case EF_THE_ONE_FIGHTER_RISES:
    this->placement.position = this->parent->placement.position;
    if (this->stateCnt == 0) {
      this->TexturedQuadSpiral("effect\\the_one_fighter_rises\\the_one_fighter_rises\\the_ring_00.tga");
    }
    break;
  case EF_POK_94:
    this->TexturedClassChange(94);
    break;
  case EF_POK_95:
    this->TexturedClassChange(95);
    break;
  case EF_POK_96:
    this->TexturedClassChange(96);
    break;
  case EF_POK_97:
    this->TexturedClassChange(97);
    break;
  case EF_POK_98:
    this->TexturedClassChange(98);
    break;
  case EF_POK_99:
    this->TexturedClassChange(99);
    break;
  case EF_POK_100:
    this->TexturedClassChange(100);
    break;
  case EF_POK_101:
    this->TexturedClassChange(101);
    break;
  case EF_POK_102:
    this->TexturedClassChange(102);
    break;
  case EF_POK_103:
    this->TexturedClassChange(103);
    break;
  case EF_POK_104:
    this->TexturedClassChange(104);
    break;
  case EF_POK_105:
    this->TexturedClassChange(105);
    break;
  case EF_BEGINSPELL_RING_YELLOW:
    this->BeginSpell9();
    break;
  case EF_BEGINSPELL_SWIRL:
    this->BeginSpellSwirl(45, "", 11);
    break;
  case EF_BEGINSPELL_RING_WHITE:
    if (this->stateCnt == 0) {
      g_soundMgr->PlayWave("effect\\EF_BeginSpell.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    this->TexturedQuadRing(25, "effect\\ring_white.tga", 0);
    this->TexturedQuadRing(45, "effect\\ring_white.tga", 0);
    break;
  case EF_VOLCANO_BLACK:
    if (this->stateCnt >= 0) {
      this->parent->render.flags |= 0x1000;
      this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
    }
    this->TexturedCrossKind("effect\\ring_black.tga", 4);
    if (this->stateCnt <= 30) {
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 0, 0);
    }
    break;
  case EF_ALPHA_DOWN_ANIM:
    if (this->stateCnt >= this->duration - 1) {
      this->stateCnt = 0;
    }
    this->TexturedFourRing("effect\\alpha_down.tga", 0);
    this->TexturedFourRing("effect\\alpha_down.tga", 1);
    this->SendMsg(this, AM_CHANGE_COLOR, 255, 115, 0);
    break;
  case EF_GLOW_BLACK:
    this->Map_MagicZone("effect\\glow04_bk.bmp", 5);
    for (int index = 2; index < 21; index += 2) {
      this->TexturedOrbitDust("effect\\mpa3.tga", index, 2);
    }
    this->SendMsg(this, AM_CHANGE_COLOR, 255, 115, 0);
    break;
  case EF_WH_WILD_WALK:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
    }
    for (int index = 0; index < 12; ++index) {
      this->TexturedQuadSpin("effect\\WINDHAWK\\WH_WILD_WALK\\alpha_center_green.tga", index, 3);
    }
    break;
  case EF_FORCE_ANIM_27:
    switch (this->stateCnt) {
    case 5: {
      CRenderObject* parent = this->parent;
      this->placement.position = parent->placement.position;
      parent->render.state = ST_A_JUMPKICK;
      this->parent->SetFrameSequence(96, 5, 5, 96, 5, 1, 25, 0);
      break;
    }
    case 35:
      if (this->parent->render.state == ST_A_JUMPKICK) {
        this->parent->render.state = ST_ATTACK;
      }
      break;
    }
    break;
  case EF_HEAL_BLUE_2:
    if (this->stateCnt == 0) {
      this->placement.position = this->parent->placement.position;
    }
    this->HealRingSparkle("effect\\ring_blue.tga", 2);
    break;
  case EF_CRUEL_BITE_LINE:
    {
    const char* line = g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) ? "effect\\DRUID\\DR_CRUEL_BITE\\min_cruel_bite_line\\line_red.tga"
                                                                  : "effect\\DRUID\\DR_CRUEL_BITE\\cruel_bite_line\\line_red.tga";
    const char* black = g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) ? "effect\\DRUID\\DR_CRUEL_BITE\\min_cruel_bite_line\\line_black.tga"
                                                                   : "effect\\DRUID\\DR_CRUEL_BITE\\cruel_bite_line\\line_black.tga";
    for (int index = 0; index < 2; ++index) {
      this->TexturedSwirl(1, black);
      this->TexturedSwirl(0, black);
      this->TexturedSwirl(1, line);
      this->TexturedSwirl(0, line);
    }
    }
    break;
  case EF_QUILL_SPEAR_LINE:
    {
    const char* line = g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) ? "effect\\DRUID\\AT_QUILL_SPEAR\\min_quill_spear_line\\line_color.tga"
                                                                  : "effect\\DRUID\\AT_QUILL_SPEAR\\quill_spear_line\\line_color.tga";
    const char* black = g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) ? "effect\\DRUID\\AT_QUILL_SPEAR\\min_quill_spear_line\\line_black.tga"
                                                                   : "effect\\DRUID\\AT_QUILL_SPEAR\\quill_spear_line\\line_black.tga";
    for (int index = 0; index < 2; ++index) {
      this->TexturedSwirl(1, black);
      this->TexturedSwirl(0, black);
      this->TexturedSwirl(1, line);
      this->TexturedSwirl(0, line);
    }
    }
    break;
  case EF_RG_COIN_BLUE:
    if (this->stateCnt == 1 || this->stateCnt == 11 || this->stateCnt == 21 || this->stateCnt == 31) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<202>(*this, "effect\\복호격.wav", 0.0f);
    }
    for (int index = 0; index < 4; ++index) {
      this->TexturedSprayKind("effect\\shield.bmp", 5.0f, 8);
      this->TexturedSprayKind("effect\\sword.bmp", 9.0f, 8);
    }
    break;
  case EF_RG_COIN_BLUE_2:
    if (this->stateCnt == 1) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<203>(*this, "effect\\복호격.wav", 0.0f);
    } else if (this->stateCnt == 11) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<204>(*this, "effect\\복호격.wav", 0.0f);
    } else if (this->stateCnt == 21) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<205>(*this, "effect\\복호격.wav", 0.0f);
    } else if (this->stateCnt == 31) {
      this->placement.position = this->parent->placement.position;
      PlayEffectWaveAt<206>(*this, "effect\\복호격.wav", 0.0f);
    }
    for (int index = 0; index < 4; ++index) {
      this->TexturedSprayKind("effect\\shield.bmp", 5.0f, 9);
      this->TexturedSprayKind("effect\\sword.bmp", 9.0f, 9);
    }
    break;
  }

  return true;
}

// OFFSET: 0x00C0C400
// FUNCTION: fn_46666
inline bool CRagEffect::Benedictio() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<207>(*this, "effect\\priest_benedictio.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0C4B0
// FUNCTION: fn_46667
inline bool CRagEffect::BlastMineExplosion() {
  if (this->stateCnt == 20) {
    PlayEffectWaveAt<208>(*this, "effect\\hunter_blastmine.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C14EA0
// FUNCTION: fn_46668
inline bool CRagEffect::FirePillar() {
  if (this->stateCnt == 75) {
    PlayEffectWaveAt<209>(*this, "effect\\wizard_fire_pillar_a.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C14F40
// FUNCTION: fn_46669
inline bool CRagEffect::FirePillarImpact() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<210>(*this, "effect\\wizard_fire_pillar_b.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C16B30
// FUNCTION: fn_46670
inline bool CRagEffect::Gloria() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<211>(*this, "effect\\priest_gloria.wav", 1.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1B810
// FUNCTION: fn_46671
inline bool CRagEffect::Impositio() {
  if (this->stateCnt == 60) {
    PlayEffectWaveAt<212>(*this, "effect\\priest_impositio.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1DCD0
// FUNCTION: fn_46673
inline bool CRagEffect::Envenom() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<213>(*this, "effect\\thief_invenom.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1DD70
// FUNCTION: fn_46676
inline bool CRagEffect::KyrieEleison() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<214>(*this, "effect\\priest_kyrie_eleison_b.wav", 0.0f);
  }
  if (this->stateCnt == 15) {
    PlayEffectWaveAt<215>(*this, "effect\\priest_kyrie_eleison_a.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1DFB0
// FUNCTION: fn_46677
inline bool CRagEffect::LexAeterna() {
  if (this->stateCnt == 15) {
    PlayEffectWaveAt<216>(*this, "effect\\priest_lexaeterna.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1F090
// FUNCTION: fn_46679
inline bool CRagEffect::Magnus() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<217>(*this, "effect\\priest_magnus.wav", 1.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1FB50
// FUNCTION: fn_46680
inline bool CRagEffect::MaximizePower() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<218>(*this, "effect\\black_maximize_power_circle.wav", 0.0f);
  }
  if (this->stateCnt == 40) {
    PlayEffectWaveAt<219>(*this, "effect\\black_maximize_power_sword.wav", 0.0f);
  }
  if (this->stateCnt == 47) {
    PlayEffectWaveAt<220>(*this, "effect\\black_maximize_power_sword.wav", 0.0f);
  }
  if (this->stateCnt == 65) {
    PlayEffectWaveAt<221>(*this, "effect\\black_maximize_power_sword_bic.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C1FD20
// FUNCTION: fn_46681
inline bool CRagEffect::MeteorStorm() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<222>(*this, "effect\\wizard_meteor.wav", 0.0f);
  }
  if (this->stateCnt == 40) {
    g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C374D0
// FUNCTION: fn_46682
inline bool CRagEffect::Provoke() {
  if (this->stateCnt == 5) {
    PlayEffectWaveAt<223>(*this, "effect\\swordman_provoke.wav", 0.0f);
  }
  if (this->stateCnt == 30) {
    PlayEffectWaveAt<224>(*this, "effect\\swordman_provoke.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C37920
// FUNCTION: fn_46683
inline bool CRagEffect::RefineFailed() {
  if (this->stateCnt == 5) {
    PlayEffectWaveAt<225>(*this, "effect\\bs_refinefailed.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C379C0
// FUNCTION: fn_46684
inline bool CRagEffect::RefineSuccess() {
  if (this->stateCnt == 15) {
    PlayEffectWaveAt<226>(*this, "effect\\bs_refinesuccess.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3A360
// FUNCTION: fn_46685
inline bool CRagEffect::SkidTrap() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<227>(*this, "effect\\hunter_skidtrap.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3CFF0
// FUNCTION: fn_46686
inline bool CRagEffect::Suffragium() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<228>(*this, "effect\\priest_suffragium.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0B220
// FUNCTION: fn_48818
void CRagEffect::Aqua() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<229>(*this, "effect\\EF_Aqua.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->deltaPos2.y = -20.0f;
    this->lastPrim->animSpeed = 2;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->SetSpriteName("이팩트\\성수뜨기.spr");
    this->lastPrim->SetActionName("이팩트\\성수뜨기.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C0B6C0
// FUNCTION: fn_48819
void CRagEffect::Banjjakii() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->pattern |= 0x200;
    this->lastPrim->duration = 125;
    this->lastPrim->deltaPos2.y = -10.0f;
    if (this->param[0] <= 0.0f) {
      this->param[0] = 1.0f;
    }
    if (this->param[1] < 1.0f) {
      this->param[1] = 1.0f;
    }
    this->lastPrim->animSpeed = static_cast<int>(this->param[1]);
    this->lastPrim->SetSpriteName("이팩트\\크리스마스.spr");
    this->lastPrim->SetActionName("이팩트\\크리스마스.act");
    const int kind = rand() % 10;
    if (kind % 3 == 1) {
      this->lastPrim->size = 0.01f;
    } else {
      this->lastPrim->size = 1.0f;
    }
    this->lastPrim->SetAction(kind / 2, 1, 1);
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C0B820
// FUNCTION: fn_48820
void CRagEffect::Barrier() {
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DSPHERE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 250;
    this->lastPrim->radius = 13.5f;
    this->lastPrim->deltaPos2.y = -10.0f;
    this->lastPrim->longitude = 2.0f;
    this->lastPrim->alpha = 100.0f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\대폭발.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C0BD70
// FUNCTION: fn_48821
void CRagEffect::BeginSpell2() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<230>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->QuadRingStackSized("effect\\ring_blue.tga", 2);
  }
}

// OFFSET: 0x00C0BE10
// FUNCTION: fn_48822
void CRagEffect::BeginSpell3() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<231>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->QuadRingStackSized("effect\\ring_yellow.tga", 1);
  }
}

// OFFSET: 0x00C0BEB0
// FUNCTION: fn_48823
void CRagEffect::BeginSpell4() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<232>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->QuadRingStackSized("effect\\Magic_Green.tga", 33);
  }
}

// OFFSET: 0x00C0BF50
// FUNCTION: fn_48824
void CRagEffect::BeginSpell5() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<233>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->QuadRingStackSized("effect\\ring_yellow.tga", 0);
  }
}

// OFFSET: 0x00C0BFF0
// FUNCTION: fn_48825
void CRagEffect::BeginSpell6() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<234>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 0);
    this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 0);
  }
}

// OFFSET: 0x00C0C0A0
// FUNCTION: fn_48826
void CRagEffect::BeginSpell7() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<235>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->QuadRingStackSized("effect\\Magic_Violet.tga", 33);
  }
}

// OFFSET: 0x00C0C290
// FUNCTION: fn_48827
void CRagEffect::BeginSpell() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<236>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->TexturedQuadRingSized(45, "effect\\ring_yellow.tga", 1);
    this->TexturedQuadRingSized(25, "effect\\ring_yellow.tga", 1);
  }
}

// OFFSET: 0x00C0E5F0
// FUNCTION: fn_48828
void CRagEffect::ChangeCold() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_blue.tga", 3);
  }
}

// OFFSET: 0x00C0E610
// FUNCTION: fn_48829
void CRagEffect::ChangeDark() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_black.tga", 3);
  }
}

// OFFSET: 0x00C0E630
// FUNCTION: fn_48830
void CRagEffect::ChangeEarth() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_brown.tga", 3);
  }
}

// OFFSET: 0x00C0E650
// FUNCTION: fn_48831
void CRagEffect::ChangeFire() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_red.tga", 3);
  }
}

// OFFSET: 0x00C0E670
// FUNCTION: fn_48832
void CRagEffect::ChangeFlame() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_jadu.tga", 3);
  }
}

// OFFSET: 0x00C0E690
// FUNCTION: fn_48833
void CRagEffect::ChangeHoly() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_white.tga", 3);
  }
}

// OFFSET: 0x00C0E6B0
// FUNCTION: fn_48834
void CRagEffect::ChangePoison() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_purple.tga", 3);
  }
}

// OFFSET: 0x00C0E6D0
// FUNCTION: fn_48835
void CRagEffect::ChangeWind() {
  if (this->stateCnt == 0) {
    this->QuadRingStackSized("effect\\ring_yellow.tga", 3);
  }
}

// OFFSET: 0x00C0F260
// FUNCTION: fn_48836
void CRagEffect::Cone() {
  if (this->stateCnt % 130 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLEORBIT, vector3d{0.0f, 0.0f, 0.0f});
    this->duration = 200;
    this->lastPrim->duration = 300;
    this->lastPrim->radius = 0.1f;
    this->lastPrim->radiusSpeed = 0.2f;
    this->lastPrim->gravSpeed = 0.1f;
    this->lastPrim->gravAccel = 0.005f;
    this->lastPrim->longitude = 2.0f;
    this->lastPrim->longSpeed = 15.0f;
    this->lastPrim->longAccel = -0.01f;
    this->lastPrim->size = 1.2f;
    this->lastPrim->transform.MakeYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
    CEffectPrim& orbit = *this->lastPrim;
    const float* transform = orbit.transform.values;
    const float radius = orbit.radius;
    orbit.deltaPos2.x = (transform[0] * 0.0f - transform[3] * 30.0f) + radius * transform[6] + transform[9];
    orbit.deltaPos2.y = (transform[1] * 0.0f - transform[4] * 30.0f) + radius * transform[7] + transform[10];
    orbit.deltaPos2.z = (transform[2] * 0.0f - transform[5] * 30.0f) + radius * transform[8] + transform[11];
    this->lastPrim->SetSpriteName("이팩트\\particle1.spr");
    this->lastPrim->SetActionName("이팩트\\particle1.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C0F5D0
// FUNCTION: fn_48837
void CRagEffect::CurseAttack() {
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 9999;
    this->lastPrim->longitude = 0.0f;
    this->lastPrim->longSpeed = 4.5f;
    this->lastPrim->deltaPos2.y -= 30.0f;
    this->lastPrim->widthSize = 4.0f;
    this->lastPrim->heightSize = 4.0f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\curse.bmp", 0, false, true, false);
  }
}

// OFFSET: 0x00C0F6E0
// FUNCTION: fn_48838
void CRagEffect::DarkBreath() {
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 65;
    this->lastPrim->renderFlag |= RSF_NO_DEPTH;
    this->lastPrim->deltaPos2.y -= 20.0f;
    this->lastPrim->size = 0.8f;
    this->lastPrim->animSpeed = 1;
    this->lastPrim->green = 0;
    this->lastPrim->blue = 0;
    this->lastPrim->fadeOutCnt = 60;
    this->lastPrim->SetSpriteName("이팩트\\DarkBreath.spr");
    this->lastPrim->SetActionName("이팩트\\DarkBreath.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C14C20
// FUNCTION: fn_48839
bool CRagEffect::FireHit() {
  if (this->stateCnt == 0) {
    const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
    CSoundMgr* soundMgr = g_soundMgr;
    soundMgr->PlayWave(
      g_session.GetAttrWaveName(3), this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
    );
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C14CE0
// FUNCTION: fn_48840
void CRagEffect::FireIvy() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<237>(*this, "effect\\wizard_fire_ivy.wav", 0.0f);
  }
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->pattern = 0x40;
    this->lastPrim->pattern |= 0x100;
    this->lastPrim->renderFlag |= RSF_ADDITIVE;
    this->lastPrim->widthSize = 3.5f;
    this->lastPrim->heightSize = 3.5f;
    CEffectPrim& rise = *this->lastPrim;
    rise.speed3d.y = -(25.0f / static_cast<float>(rise.duration));
    this->lastPrim->deltaPos2.y = -5.0f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\fire_ivy.bmp", 0, false, true, false);
  }
}

// OFFSET: 0x00C15180
// FUNCTION: fn_48841
void CRagEffect::FireSplashHit() {
  const CGameMode* gameMode = g_modeMgr.GetGameMode();
  const RagEffectFaceVertex vertex = ProjectToScreen(gameMode->camera->frame.view, this->parent->placement.position);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  const int roll = ClampedRandom(360);
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_2DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 30;
    this->lastPrim->deltaPos2.y = -20.0f;
    this->lastPrim->widthSize = 10.0f;
    this->lastPrim->heightSize = 10.0f;
    this->lastPrim->widthSpeed = 5.7f;
    this->lastPrim->heightSpeed = 5.7f;
    this->lastPrim->roll = static_cast<float>(roll);
    this->lastPrim->rollSpeed = -18.0f;
    CEffectPrim& spin = *this->lastPrim;
    spin.rollAccel = -(spin.rollSpeed / static_cast<float>(spin.duration)) / 2.5f;
    CEffectPrim& fade = *this->lastPrim;
    fade.fadeOutCnt = fade.duration - fade.duration / 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\FireRing.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
  }
}

// OFFSET: 0x00C1E940
// FUNCTION: fn_48842
bool CRagEffect::Lord() {
  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  switch (this->stateCnt) {
  case 0:
    g_soundMgr->PlayWave(
      "effect\\wizard_meteo.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z,
      250, 40, 1.0f, 0
    );
  case 10:
    g_soundMgr->PlayWave(
      "effect\\hunter_blastmine.wav", this->placement.position.x - player->placement.position.x, 0.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
    break;
  case 20:
  case 50:
  case 80:
  case 100:
  case 130:
  case 140:
  case 180:
  case 200:
    g_soundMgr->PlayWave(
      "effect\\wizard_meteo.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z,
      250, 40, 1.0f, 0
    );
    break;
  }
  if (this->stateCnt >= 50 && this->stateCnt % 50 == 0 && this->stateCnt < 300) {
    g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C353F0
// FUNCTION: fn_48843
void CRagEffect::Party() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  }
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 9999;
    this->lastPrim->longitude = 0.0f;
    this->lastPrim->roll = 90.0f;
    this->lastPrim->widthSize = 4.0f;
    this->lastPrim->heightSize = 4.0f;
    this->lastPrim->red = 50;
    this->lastPrim->blue = 253;
    this->lastPrim->green = 50;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\party.tga", 0, false, true, false);
  }
  this->placement.position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z) - 2.0f;
}

// OFFSET: 0x00C35FB0
// FUNCTION: fn_48844
void CRagEffect::PoisonHit() {
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->size = 1.5f;
    this->lastPrim->animSpeed = 2;
    this->lastPrim->pattern |= 0x200;
    this->lastPrim->repeatAnim = 0;
    this->lastPrim->SetSpriteName("이팩트\\PoisonHit.spr");
    this->lastPrim->SetActionName("이팩트\\PoisonHit.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C36670
// FUNCTION: fn_48845
bool CRagEffect::Potion_() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 30) {
    g_soundMgr->PlayWave("effect\\ac_concentration.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    this->PotionPillar(1.9f, 30);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C36F20
// FUNCTION: fn_48846
bool CRagEffect::Potion_Con() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    g_soundMgr->PlayWave("effect\\ac_concentration.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    this->PotionPillar(2.0f, 50);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C375D0
// FUNCTION: fn_48847
bool CRagEffect::Quagmire() {
  if (this->stateCnt == 0 && ClampedRandomAtZero(12) == 0) {
    PlayEffectWaveAt<238>(*this, "effect\\wizard_quagmire.wav", -100.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C37680
// FUNCTION: fn_48848
void CRagEffect::ReadyPortal() {
  if (this->stateCnt % 14 == 0) {
    PlayEffectWaveAt<239>(*this, "effect\\EF_ReadyPortal.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_3DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 30;
    this->lastPrim->deltaPos2.y = -1.0f;
    this->lastPrim->innerSize = 8.0f;
    this->lastPrim->latitude = 90.0f;
    this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
    this->lastPrim->radiusSpeed = 1.0f;
    CEffectPrim& ring = *this->lastPrim;
    ring.radiusAccel = -(ring.radiusSpeed / static_cast<float>(ring.duration)) * 0.5f;
    CEffectPrim& fade = *this->lastPrim;
    fade.fadeOutCnt = fade.duration - fade.duration / 2;
    this->lastPrim->InitSegment();
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C38350
// FUNCTION: fn_48849
bool CRagEffect::RepairWeapon() {
  if (this->stateCnt == 20) {
    PlayEffectWaveAt<240>(*this, "effect\\black_weapon_repair_a.wav", 0.0f);
  }
  if (this->stateCnt == 55) {
    PlayEffectWaveAt<241>(*this, "effect\\black_weapon_repair_a.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C384F0
// FUNCTION: fn_48850
void CRagEffect::Revive() {
  if (this->stateCnt % 25 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 60;
    this->lastPrim->longSpeed = 1.5f;
    this->lastPrim->longAccel = 0.03f;
    this->lastPrim->outerSize = 10.5f;
    this->lastPrim->innerSpeed = -0.12f;
    this->lastPrim->innerAccel = 0.003f;
    this->lastPrim->outerSpeed = -0.12f;
    this->lastPrim->outerAccel = 0.003f;
    this->lastPrim->innerSize = 7.5f;
    this->lastPrim->heightSize = 7.5f;
    this->lastPrim->alpha = 240.0f;
    CEffectPrim& fade = *this->lastPrim;
    fade.fadeOutCnt = fade.duration - fade.duration / 2;
    if (this->stateCnt == 0) {
      this->lastPrim->duration = this->duration;
      this->lastPrim->innerSpeed = 0.0f;
      this->lastPrim->innerAccel = 0.0f;
      this->lastPrim->longSpeed = 1.5f;
      this->lastPrim->outerSize = 11.0f;
      this->lastPrim->innerSize = 7.5f;
      this->lastPrim->outerSpeed = 0.0f;
      this->lastPrim->outerAccel = 0.0f;
      CEffectPrim& late = *this->lastPrim;
      late.fadeOutCnt = late.duration - late.duration / 10;
    }
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_yellow.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C387B0
// FUNCTION: fn_48851
void CRagEffect::Ruwach() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt % 3 == 0) {
    const float turn = this->stateCnt / 1.3 * -5.0;
    const float radius = 15.0f;
    const float sine = ClientSine(static_cast<int>(turn));
    const float cosine = ClientCosine(static_cast<int>(turn));
    GetRadian(static_cast<int>(turn));

    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 25;
    vector3d& bodyOffset = this->lastPrim->deltaPos2;
    bodyOffset.x = radius * sine;
    bodyOffset.y = -10.0f;
    bodyOffset.z = -radius * cosine;
    this->lastPrim->SetSpriteName("이팩트\\particle2.spr");
    this->lastPrim->SetActionName("이팩트\\particle2.act");
    this->lastPrim->size = 3.0f;
    this->lastPrim->sizeSpeed = -0.1f;
    this->lastPrim->alpha = 250.0f;
    this->lastPrim->alphaSpeed = -3.0f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 6;
    this->lastPrim->InitSegment();

    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 25;
    vector3d& shadowOffset = this->lastPrim->deltaPos2;
    shadowOffset.x = radius * sine;
    shadowOffset.y = 0.0f;
    shadowOffset.z = -radius * cosine;
    this->lastPrim->SetSpriteName("Shadow.spr");
    this->lastPrim->SetActionName("Shadow.act");
    this->lastPrim->animSpeed = 2;
    this->lastPrim->size = 1.5f;
    this->lastPrim->sizeSpeed = -0.06f;
    this->lastPrim->alpha = 150.0f;
    this->lastPrim->alphaSpeed = -2.5f;
    this->lastPrim->fadeOutCnt = this->lastPrim->duration - 6;
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C391F0
// FUNCTION: fn_48852
bool CRagEffect::ShockWave() {
  if (!this->ProcessEZ2STR(0.0f, -80.0f, 0.0f)) {
    this->InitEZ2STRFrame();
  }
  return true;
}

// OFFSET: 0x00C39230
// FUNCTION: fn_51799
bool CRagEffect::ShockWave2() {
  if (!this->ProcessEZ2STR(0.0f, -80.0f, 0.0f)) {
    this->InitEZ2STRFrame();
  }
  return true;
}

// OFFSET: 0x00C3A740
// FUNCTION: fn_48853
void CRagEffect::Smoke() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    const int count = ClampedRandom(4) + 1;
    for (int index = 0; index < count; ++index) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = this->duration;
      this->lastPrim->transform.MakeXRotation(GetRadian(ClampedRandom(30) + 75));
      this->lastPrim->transform.AppendYRotation(GetRadian(ClampedRandom(360)));
      this->lastPrim->deltaPos2.y = -9.0f;
      this->lastPrim->rollSpeed = 0.75f;
      this->lastPrim->speed = static_cast<float>(ClampedRandom(3) + 3) / 10.0f;
      this->lastPrim->size = 1.5f;
      CEffectPrim& fade = *this->lastPrim;
      fade.fadeOutCnt = fade.duration - fade.duration / 3;
      this->lastPrim->SetSpriteName("이팩트\\굴뚝연기.spr");
      this->lastPrim->SetActionName("이팩트\\굴뚝연기.act");
      this->lastPrim->InitSegment();
    }
  }
}

// OFFSET: 0x00C3ACE0
// FUNCTION: fn_48854
void CRagEffect::SonicBlow() {
  const CGameMode* gameMode = g_modeMgr.GetGameMode();
  const RagEffectFaceVertex vertex = ProjectToScreen(gameMode->camera->frame.view, this->parent->placement.position);
  this->tlvertX = vertex.x;
  this->tlvertY = vertex.y;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<242>(*this, "effect\\EF_StoneCurse.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_2DCIRCLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->deltaPos2.y = -20.0f;
    this->lastPrim->arcAngle = 10.0f;
    this->lastPrim->innerSize = 10.0f;
    this->lastPrim->radiusSpeed = 7.0f;
    CEffectPrim& ring = *this->lastPrim;
    ring.radiusAccel = -(ring.radiusSpeed / static_cast<float>(ring.duration + 40)) * 2.0f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_center.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C3BCA0
// FUNCTION: fn_48855
bool CRagEffect::Splasher() {
  if (this->stateCnt == 10) {
    PlayEffectWaveAt<243>(*this, "effect\\assasin_venomsplasher.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3D090
// FUNCTION: fn_48856
bool CRagEffect::SuiExplosion() {
  if (this->stateCnt == 0) {
    this->Hit2(1);
  } else if (this->stateCnt == 3 || this->stateCnt == 7 || this->stateCnt == 9) {
    g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_SHORT, 0, 0, 0);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3D490
// FUNCTION: fn_48857
void CRagEffect::Teleportation() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<244>(*this, "effect\\EF_Teleportation.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 60;
    this->lastPrim->pattern |= 1;
    this->lastPrim->outerSize = 4.0f;
    this->lastPrim->innerSize = 4.0f;
    this->lastPrim->heightSpeed = 5.0f;
    this->lastPrim->heightAccel = 0.25f;
    this->lastPrim->longSpeed = 2.0f;
    this->lastPrim->fadeOutCnt = 0;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_blue.tga", 0, false, true, false);
  }
}

// OFFSET: 0x00C3D620
// FUNCTION: fn_51801
void CRagEffect::TerrainVenomDust() {
  if (this->stateCnt % 5 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 10;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = static_cast<float>(ClampedRandom(20) + 20) / 80.0f;
    CEffectPrim& moving = *this->lastPrim;
    moving.accel = -(moving.speed / static_cast<float>(moving.duration)) * 0.5f;
    this->lastPrim->size = 0.8f;
    this->lastPrim->rollSpeed = 3.0f;
    this->lastPrim->alpha = 70.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    CEffectPrim& fade = *this->lastPrim;
    fade.fadeOutCnt = fade.duration - fade.duration / 5;
    this->lastPrim->SetSpriteName("이팩트\\particle3.spr");
    this->lastPrim->SetActionName("이팩트\\particle3.act");
    this->lastPrim->InitSegment();
  }
  this->placement.position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z) - 4.5f;
}

// OFFSET: 0x00C3D820
// FUNCTION: fn_51803
void CRagEffect::TerrainMagicCircle() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->longitude = 0.0f;
    this->lastPrim->longSpeed = 0.0f;
    this->lastPrim->roll = 90.0f;
    this->lastPrim->widthSize = 30.0f;
    this->lastPrim->heightSize = 30.0f;
    this->lastPrim->widthSpeed = -1.0f;
    this->lastPrim->heightSpeed = -1.0f;
    this->lastPrim->changePoint = 22;
    this->lastPrim->changeWidthSpeed = 0.0f;
    this->lastPrim->changeHeightSpeed = 0.0f;
    this->lastPrim->changeWidthAccel = 0.0f;
    this->lastPrim->changeHeightAccel = 0.0f;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\MagicCircle.bmp", 0, false, true, false);
  } else {
    CEffectPrim* circle = this->primList.front();
    if (circle->changePointReached != 0) {
      if (this->stateCnt >= 2000) {
        circle->changePoint = 1;
        circle->longSpeed = 4.5f;
        circle->changePointReached = 0;
      } else if (this->stateCnt >= 1500) {
        circle->changePoint = 1998;
        circle->longSpeed = -4.5f;
        circle->changePointReached = 0;
      } else if (this->stateCnt >= 1000) {
        circle->changePoint = 1498;
        circle->longSpeed = 4.5f;
        circle->changePointReached = 0;
      } else if (this->stateCnt >= 500) {
        circle->changePoint = 998;
        circle->longSpeed = -4.5f;
        circle->changePointReached = 0;
      } else if (this->stateCnt >= 300) {
        circle->changePoint = 498;
        circle->longSpeed = 4.5f;
        circle->changePointReached = 0;
      }
    }
  }
  this->placement.position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z) - 2.0f;
}

// OFFSET: 0x00C3DC90
// FUNCTION: fn_48859
void CRagEffect::TopRank() {
  this->placement.position.x = this->parent->placement.position.x;
  this->placement.position.y = this->parent->placement.position.y;
  this->placement.position.z = this->parent->placement.position.z;
  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  }
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 9999;
    this->lastPrim->longitude = 0.0f;
    this->lastPrim->longSpeed = 4.5f;
    this->lastPrim->roll = 90.0f;
    this->lastPrim->widthSize = 4.0f;
    this->lastPrim->heightSize = 4.0f;
    if (this->count != 11) {
      this->lastPrim->red = 250;
      this->lastPrim->blue = (10 - this->count) * 25;
      this->lastPrim->green = (10 - this->count) * 25;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    } else {
      this->lastPrim->red = 0;
      this->lastPrim->blue = 0;
      this->lastPrim->green = 250;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    }
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\LockOn128.tga", 0, false, true, false);
  }
  this->placement.position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z) - 2.0f;
}

// OFFSET: 0x00C3DE70
// FUNCTION: fn_48860
void CRagEffect::Torch() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->pattern |= 0x200;
    this->lastPrim->duration = this->duration;
    this->lastPrim->deltaPos2.y = -10.0f;
    if (this->param[0] <= 0.0f) {
      this->param[0] = 1.0f;
    }
    if (this->param[1] < 1.0f) {
      this->param[1] = 1.0f;
    }
    this->lastPrim->size = this->param[0];
    this->lastPrim->animSpeed = static_cast<int>(this->param[1]);
    this->lastPrim->SetSpriteName("이팩트\\torch_01.spr");
    this->lastPrim->SetActionName("이팩트\\torch_01.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C3E760
// FUNCTION: fn_48861
void CRagEffect::VenomDust2() {
  if (this->stateCnt % 5 == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = 10;
    this->lastPrim->transform.MakeYRotation(GetRadian(ClampedRandom(360)));
    this->lastPrim->transform.MakeXRotation(GetRadian(90));
    this->lastPrim->speed = static_cast<float>(ClampedRandom(20) + 20) / 80.0f;
    CEffectPrim& moving = *this->lastPrim;
    moving.accel = -(moving.speed / static_cast<float>(moving.duration)) * 0.5f;
    this->lastPrim->size = 0.8f;
    this->lastPrim->rollSpeed = 3.0f;
    this->lastPrim->alpha = 70.0f;
    this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 10.0f;
    CEffectPrim& fade = *this->lastPrim;
    fade.fadeOutCnt = fade.duration - fade.duration / 5;
    this->lastPrim->SetSpriteName("이팩트\\particle3.spr");
    this->lastPrim->SetActionName("이팩트\\particle3.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C3E920
// FUNCTION: fn_48862
bool CRagEffect::VenomDust() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<245>(*this, "effect\\assasin_poisonreact.wav", 0.0f);
  }
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0C140
// FUNCTION: fn_48878
void CRagEffect::BeginSpell8() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<246>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->QuadRingStackSized("effect\\ring_yellow.tga", 33);
  }
}

// OFFSET: 0x00C0C1E0
// FUNCTION: fn_48879
void CRagEffect::BeginSpell9() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<247>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->TexturedQuadRingSized(45, "effect\\ring_yellow.tga", 0);
    this->TexturedQuadRingSized(25, "effect\\ring_yellow.tga", 0);
  }
}

// OFFSET: 0x00C0C340
// FUNCTION: fn_48880
void CRagEffect::BeginSpellEarthDrive() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<248>(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      this->QuadRingStackSized("effect\\mineffect\\new_earthdrive\\ring_brown.tga", 33);
    } else {
      this->QuadRingStackSized("effect\\new_earthdrive\\ring_brown.tga", 33);
    }
  }
}

// OFFSET: 0x00C106A0
// FUNCTION: fn_48881
void CRagEffect::DragonSmoke() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, this->deltaPos);
    this->lastPrim->duration = this->duration;
    this->lastPrim->rollSpeed = 0.75f;
    this->lastPrim->transform.MakeXRotation(GetRadian(ClampedRandom(30) + 75));
    this->lastPrim->transform.AppendYRotation(GetRadian(ClampedRandom(360)));
    this->lastPrim->deltaPos2.y = -9.0f;
    this->lastPrim->speed = static_cast<float>(ClampedRandom(3) + 3) / 10.0f;
    this->lastPrim->size = 1.5f;
    CEffectPrim& fade = *this->lastPrim;
    fade.fadeOutCnt = fade.duration - fade.duration / 3;
    this->lastPrim->SetSpriteName("이팩트\\굴뚝연기.spr");
    this->lastPrim->SetActionName("이팩트\\굴뚝연기.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C3DA80
// FUNCTION: fn_48882
void CRagEffect::Thunderstorm2() {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt == 0) {
    PlayEffectWaveAt<249>(*this, "effect\\EF_ThunderStorm.wav", 0.0f);
    this->lastPrim = this->LaunchEffectPrim(PP_3DPARTICLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->renderFlag |= RSF_NO_DEPTH;
    this->lastPrim->pattern |= 0x200;
    this->lastPrim->deltaPos2.y = -4.5f;
    this->lastPrim->animSpeed = 2;
    this->lastPrim->size = 2.5f;
    this->lastPrim->SetSpriteName("이팩트\\썬더스톰.spr");
    this->lastPrim->SetActionName("이팩트\\썬더스톰.act");
    this->lastPrim->InitSegment();
  }
}

// OFFSET: 0x00C2CF20
// FUNCTION: fn_20088
bool CRagEffect::OnProcess() {
  if (!this->parent) {
    return false;
  }

  switch (this->type) {
  case EF_FIREWALL:
  case EF_INCAGILITY:
  case EF_FIREHIT:
  case EF_COLDHIT:
  case EF_WINDHIT:
  case EF_POISONHIT:
  case EF_EARTHHIT:
  case EF_HOLYHIT:
  case EF_LEVEL99:
  case EF_LEVEL99_2:
  case EF_LEVEL99_3:
  case EF_GUMGANG:
  case EF_CHOOKGI:
  case EF_STEELBODY:
  case EF_HEAL:
  case EF_HEAL2:
  case EF_HEAL3:
  case EF_HEAL4:
  case EF_BEGINASURA:
  case EF_LEVEL99_4:
  case EF_LEVEL99_5:
  case EF_LEVEL99_6:
  case EF_DOUBLEGUMGANG:
  case EF_HALFSPHERE:
  case EF_ATTACKENERGY:
  case EF_ATTACKENERGY2:
  case EF_BLUECASTING:
  case EF_DARKCASTING:
  case EF_BEGINASURA1:
  case EF_BEGINASURA2:
  case EF_BEGINASURA3:
  case EF_BEGINASURA4:
  case EF_BEGINASURA5:
  case EF_BEGINASURA6:
  case EF_BEGINASURA7:
  case EF_FLOWERCAST:
  case EF_FLOWERCAST2:
  case EF_FLOWERCAST3:
  case EF_SOULLINK:
  case EF_CHOOKGI2:
  case EF_SOULLIGHT:
  case EF_TAROTCARD1:
  case EF_TAROTCARD2:
  case EF_TAROTCARD3:
  case EF_TAROTCARD4:
  case EF_TAROTCARD5:
  case EF_TAROTCARD6:
  case EF_TAROTCARD7:
  case EF_TAROTCARD8:
  case EF_TAROTCARD9:
  case EF_TAROTCARD10:
  case EF_TAROTCARD11:
  case EF_TAROTCARD12:
  case EF_TAROTCARD13:
  case EF_TAROTCARD14:
  case EF_KAIZEL:
  case EF_FIREHIT2:
  case EF_CHOOKGI3:
  case EF_GREEN99_3:
  case EF_GREEN99_5:
  case EF_GREEN99_6:
  case EF_ORATIO:
  case EF_CIRCLEPOWER:
  case EF_VENOMIMPRESS:
  case EF_FROSTMISTY:
  case EF_BURNING:
  case EF_DARKCASTING2:
  case EF_CHOOKGI_N:
  case EF_ROLLINGCAST:
  case EF_SOULLIGHT2:
  case EF_CIRCLEPOWER2:
  case EF_CIRCLEPOWER3:
  case EF_CIRCLEPOWER4:
  case EF_CIRCLEPOWER5:
  case EF_CIRCLEPOWER6:
  case EF_CIRCLEPOWER7:
  case EF_CIRCLEPOWER8:
  case EF_LEVEL99_150:
  case EF_GREENCASTING:
  case EF_FIREWALL2:
  case EF_SOULLIGHT3:
  case EF_COLDSTATUS:
  case EF_SU_SOUL_ATTACK:
    break;
  case EF_STATUS_STATE:
    if (g_updateTick == 0) {
      return true;
    }
    break;
  default:
    if (g_updateTick == 0) {
      return true;
    }
    break;
  }

  if (g_updateTick > 0 && this->parent->render.flagsResetPending == 1) {
    this->parent->render.flags = 0;
    this->parent->render.flagsResetPending = 0;
  }

  if (this->type >= 300 && this->type <= 373) {
    if (!this->OnProcess2()) {
      return false;
    }
  } else if (this->type >= 491) {
    if (!this->OnProcess3()) {
      return false;
    }
  } else {
    switch (this->type) {
    case EF_HIT1:
      this->Hit1();
      break;
    case EF_HIT2:
      this->Hit2(0);
      break;
    case EF_HIT3:
      this->Hit3();
      break;
    case EF_HIT4:
      this->Hit4();
      break;
    case EF_HIT5:
      this->Hit5();
      break;
    case EF_HIT6:
      this->Hit6();
      break;
    case EF_ENTRY:
      this->Entry();
      break;
    case EF_EXIT:
      this->Exit();
      break;
    case EF_ABSORBSPIRITS:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<250>(*this, "effect\\흡기.wav", -80.0f);
      }
      this->HealRingSparkle("effect\\ring_blue.tga", 2);
      break;
    case EF_HALFSPHERE:
      this->TexturedPulse("effect\\white02.bmp");
      break;
    case EF_ATTACKENERGY:
      this->TexturedPulse("effect\\white02.bmp");
      this->TexturedBurst("effect\\ring_blue.tga");
      break;
    case EF_ATTACKENERGY2:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<251>(*this, "effect\\T_마법반사.wav", 0.0f);
      }
      this->AttackEnergy2("effect\\cloud11.tga");
      break;
    case EF_SPHEREWIND2:
      for (int angle = 0; angle < 45; angle += 9) {
        this->FeatherRing("effect\\fire_ivy.bmp", static_cast<std::int16_t>(angle), 1);
      }
      break;
    case EF_WARP:
      this->Warp();
      break;
    case EF_ENHANCE:
      this->Enhance();
      break;
    case EF_ENDURE:
      this->Endure();
      break;
    case EF_BEGINSPELL:
      this->BeginSpell();
      break;
    case EF_HEALSP:
      this->HealSP();
      break;
    case EF_SOULSTRIKE:
      this->SoulStrike(0);
      break;
    case EF_BLASTMINE:
    case EF_RAIN:
    case EF_TELEKHIT:
    case EF_STOPRUN:
    case EF_FLOWERCAST2:
    case EF_FLOWERCAST3:
      break;
    case EF_SOULSTRIKE2:
      this->SoulStrike(1);
      break;
    case EF_BASH:
      this->Bash();
      break;
    case EF_MAGNUMBREAK:
      this->MagnumBreak();
      break;
    case EF_STEAL:
      this->Steal();
      break;
    case EF_DETOXICATION:
      this->Detoxication();
      break;
    case EF_RUWACH:
      this->Ruwach();
      break;
    case EF_TELEPORTATION:
      this->Teleportation();
      break;
    case EF_READYPORTAL:
      this->ReadyPortal();
      break;
    case EF_PORTAL:
      this->Portal();
      break;
    case EF_SIGHT:
      this->Sight();
      break;
    case EF_FIREBALL:
      this->FireBall();
      break;
    case EF_ICEARROW:
      this->IceArrow();
      break;
    case EF_FROSTDIVER:
      this->FrostDiver(0);
      break;
    case EF_FROSTDIVER2:
      this->FrostDiver2();
      break;
    case EF_FIREARROW:
      this->FireArrow();
      break;
    case EF_NAPALMBEAT:
      this->NapalmFragments();
      break;
    case EF_NAPALMVALCAN:
      if (this->stateCnt == 20 || this->stateCnt == 30 || this->stateCnt == 40 || this->stateCnt == 50 || this->stateCnt == 60) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<252>(*this, "effect\\EF_NapalmBeat.wav", 0.0f);
        this->Hit2(0);
      }
      break;
    case EF_PORTAL4:
      this->Cloud11Burst(0);
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<253>(*this, "effect\\윈드워크.wav", 0.0f);
      }
      if (this->stateCnt >= 5 && this->stateCnt <= 25) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 220, 250, 220);
      }
      break;
    case EF_PORTAL5:
      this->Cloud11Burst(1);
      if (this->stateCnt >= 5 && this->stateCnt <= 65) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 250, 250, 200);
      }
      break;
    case EF_INCAGILITY:
      this->IncAgility();
      break;
    case EF_BABY:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<254>(*this, "effect\\EF_Blessing.wav", 0.0f);
      }
      for (int angle = 0; angle < 45; angle += 9) {
        this->FeatherBurst("effect\\fire_ivy.bmp", static_cast<std::int16_t>(angle), 0);
      }
      break;
    case EF_AGIUP:
      this->IncAgilityCenter(0);
      break;
    case EF_REJECTSWORD:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<255>(*this, "effect\\kyrie_guard.wav", 0.0f);
      }
      if (this->stateCnt >= 0 && this->stateCnt < 30) {
        if ((this->parent->render.flags & 8) == 0) {
          this->parent->render.flags += 8;
        }
        if (this->stateCnt % 6 < 3) {
          this->parent->SetColor(-1, 100, 100, 100);
        } else {
          this->parent->SetColor(-1, 250, 250, 250);
        }
      }
    case EF_SLOWPOISON:
    case EF_CARTBOOST:
    case EF_SOULBURN:
    case EF_SOULCHANGE:
      this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
      break;
    case EF_DECAGILITY:
      this->DecAgility();
      break;
    case EF_AQUA:
      this->Aqua();
      break;
    case EF_BLESSING:
      this->Blessing();
      break;
    case EF_INCAGIDEX:
      this->IncAgiDex();
      break;
    case EF_SMOKE:
      this->Smoke();
      break;
    case EF_FIREFLY:
      this->FireSparks();
      break;
    case EF_SANDWIND:
      this->SandScatter();
      break;
    case EF_TORCH:
      this->Torch();
      break;
    case EF_SPRAYPOND:
      this->SprayPond();
      break;
    case EF_BANJJAKII:
      this->Banjjakii();
      break;
    case EF_SNOW:
      this->Snow();
      break;
    case EF_SAKURA:
      this->Sakura();
      break;
    case EF_CLOUD:
      for (int index = 0; index < 40; ++index) {
        this->SkyCloud(0);
      }
      break;
    case EF_CLOUD2:
      for (int index = 0; index < 60; ++index) {
        this->SkyCloud(1);
      }
      break;
    case EF_CLOUD3:
      for (int index = 0; index < 40; ++index) {
        this->SkyCloud(2);
      }
      break;
    case EF_POKJUK:
      this->PokBurst();
      break;
    case EF_MAPPILLAR:
      this->TexturedCrossStaged("effect\\ring_blue.tga", 0);
      break;
    case EF_MAPPILLAR3:
      this->TexturedCrossStaged("effect\\magic_green.tga", 2);
      break;
    case EF_MAPPILLAR4:
      this->TexturedCrossStaged("effect\\ring_red.tga", 3);
      break;
    case EF_MAPPILLAR2:
      this->TexturedCrossStaged("effect\\ring_blue.tga", 1);
      break;
    case EF_VOLCANO:
      this->TexturedCrossKind("effect\\ring_red.tga", 0);
      break;
    case EF_DELUGE:
      this->TexturedCrossKind("effect\\ring_blue.tga", 0);
      break;
    case EF_VIOLENTGALE:
      this->TexturedCrossKind("effect\\magic_green.tga", 0);
      break;
    case EF_LANDPROTECTOR:
      this->TexturedCrossKind("effect\\ring_white.tga", 0);
      break;
    case EF_GANBANTEIN:
      this->TexturedCrossKind("effect\\ring_white.tga", 2);
      break;
    case EF_GUMGANG2:
      this->TexturedCrossLevel("effect\\ring_yellow.tga", 0);
      break;
    case EF_GUMGANG3:
      this->TexturedCrossKind("effect\\ring_yellow.tga", 1);
      break;
    case EF_FIRESPLASHHIT:
      this->FireSplashHit();
      break;
    case EF_COLDHIT:
      this->ColdHit();
      break;
    case EF_POISONHIT:
      this->PoisonHit();
      break;
    case EF_BEGINSPELL2:
      this->BeginSpell2();
      break;
    case EF_BEGINSPELL3:
      this->BeginSpell3();
      break;
    case EF_BEGINSPELL4:
      this->BeginSpell4();
      break;
    case EF_BEGINSPELL5:
      this->BeginSpell5();
      break;
    case EF_BEGINSPELL6:
      this->BeginSpell6();
      break;
    case EF_BEGINSPELL7:
      this->BeginSpell7();
      break;
    case EF_BLUECASTING:
      this->BlueSpellRings();
      break;
    case EF_DARKCASTING:
      this->BlackSpellRings(0);
      break;
    case EF_FLOWERCAST:
      if (this->stateCnt == 5) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<256>(*this, "effect\\T_안락한마법.wav", 0.0f);
      }
      if ((this->parent->render.flags & 0x800) == 0) {
        this->parent->render.flags += 0x800;
        if (this->stateCnt < 200) {
          this->parent->render.outlineAlpha = static_cast<unsigned char>(this->stateCnt);
        } else if (this->stateCnt < 400) {
          this->parent->render.outlineAlpha = static_cast<unsigned char>(400 - this->stateCnt);
        }
      }
      this->TexturedSlashAir("effect\\ring_blue.tga", 4, 0);
      this->TexturedSlashAir("effect\\ring_blue.tga", 4, 1);
      break;
    case EF_RUN:
      if ((this->parent->render.flags & 0x8000) == 0) {
        this->parent->render.flags += 0x8000;
        this->parent->render.runStartTick = static_cast<unsigned char>(this->stateCnt);
      }
      break;
    case EF_BEGINASURA1:
      this->TexturedSkillIcon("effect\\hanmoon1.tga", 0, 0);
      break;
    case EF_BEGINASURA2:
      this->TexturedSkillIcon("effect\\hanmoon2.tga", 0, 0);
      break;
    case EF_BEGINASURA3:
      this->TexturedSkillIcon("effect\\hanmoon3.tga", 0, 0);
      break;
    case EF_BEGINASURA4:
      this->TexturedSkillIcon("effect\\hanmoon4.tga", 0, 0);
      break;
    case EF_BEGINASURA5:
      this->TexturedSkillIcon("effect\\hanmoon7.tga", 0, 0);
      break;
    case EF_BEGINASURA6:
      this->TexturedSkillIcon("effect\\hanmoon5.tga", 0, 0);
      break;
    case EF_BEGINASURA7:
      this->TexturedSkillIcon("effect\\hanmoon6.tga", 0, 0);
      break;
    case EF_HITLINE3:
      this->WhiteSparkStreak(0);
      break;
    case EF_HITLINE4:
      this->White02Burst(3);
      break;
    case EF_HITLINE5:
      this->WhiteSparkRing(3);
      break;
    case EF_HITLINE6:
      this->WhiteSparkStreak(3);
      break;
    case EF_HITLINE7:
      this->WhiteSparkStreak(1);
      break;
    case EF_STORMKICK:
      if (this->stateCnt == 5) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<257>(*this, "effect\\T_회오리차기.wav", 0.0f);
      }
      this->TexturedMark("effect\\storm2.tga", STACKED_RING_BLUE_ADDITIVE);
      this->Cloud11Burst(2);
      this->Cloud11Burst(3);
      if (this->stateCnt <= 47) {
        this->parent->render.angle += 30.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      }
      break;
    case EF_STORMKICK1:
      this->TexturedMark("effect\\storm2.tga", STACKED_RING_GOLD);
      this->Cloud11Burst(2);
      this->Cloud11Burst(3);
      if (this->stateCnt <= 50) {
        this->parent->render.angle += 14.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      }
      break;
    case EF_STORMKICK2:
      if (this->stateCnt == 5) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<258>(*this, "ice_titan_attack.wav", 0.0f);
      }
      this->TexturedMark("effect\\storm2.tga", STACKED_RING_WHITE);
      this->Cloud11Burst(2);
      this->Cloud11Burst(3);
      break;
    case EF_STORMKICK3:
      this->TexturedMark("effect\\storm2.tga", STACKED_RING_BLUE_ALPHA_BLEND);
      this->Cloud11Burst(2);
      this->Cloud11Burst(3);
      break;
    case EF_STORMKICK4:
      if (this->stateCnt == 15) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<259>(*this, "effect\\T_회피.wav", 0.0f);
      }
      for (int index = 0; index < 30; ++index) {
        this->WhiteLightTrail("effect\\whitelight.tga", 1);
      }
      break;
    case EF_STORMKICK5:
      if (this->stateCnt == 15) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<260>(*this, "effect\\T_회피.wav", 0.0f);
        this->parent->render.state = ST_NINJAREADY;
        this->parent->SetFrameSequence(0x60, 2, 2, 0x60, 2, 1, 25, 0);
      }
      for (int index = 0; index < 30; ++index) {
        this->WhiteLightTrail("effect\\whitelight.tga", 1);
      }
      break;
    case EF_STORMKICK6:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<261>(*this, "effect\\REVERBERATION.wav", 0.0f);
      }
      this->TexturedMark("effect\\storm2.tga", STACKED_RING_RED_WITH_WHITE_GLOW);
      this->Cloud11Burst(2);
      this->Cloud11Burst(3);
      break;
    case EF_STORMKICK7:
      this->TexturedMark("effect\\storm2.tga", STACKED_RING_GREEN);
      this->Cloud11Burst(2);
      this->Cloud11Burst(3);
      break;
    case EF_ELECTRIC:
      if (this->stateCnt == 25) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<262>(*this, "effect\\T_전기.wav", 0.0f);
      }
      this->ElectricRingLate(0, 0);
      this->ElectricRingLate(0, 180);
      break;
    case EF_ELECTRIC2:
      this->ElectricArc(0, 0);
      this->ElectricArc(0, 0);
      break;
    case EF_HITLINE2:
      this->WhiteSparks(2);
      if (this->stateCnt >= 10 && this->stateCnt <= 20) {
        if ((this->parent->render.flags & 8) == 0) {
          this->parent->render.flags += 8;
        }
        this->parent->SetColor(-1, 255, 120, 50);
      }
      break;
    case EF_MAGICCRASHER:
      if (this->stateCnt == 25) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<263>(*this, "effect\\매직 크래쉬.wav", 0.0f);
      }
      if (this->stateCnt == 30) {
        g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      }
      if (this->stateCnt >= 30 && this->stateCnt <= 60) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, ClampedRandom(255), ClampedRandom(255), ClampedRandom(255));
      }
      break;
    case EF_MAGICCRASHER2:
      if (this->stateCnt == 25) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<264>(*this, "effect\\swordman_provoke.wav", 0.0f);
      }
      if (this->stateCnt >= 0 && this->stateCnt <= 60) {
        this->parent->SetColor(-1, ClampedRandom(255), ClampedRandom(255), ClampedRandom(255));
      }
      break;
    case EF_FALCONASSAULT:
      if (this->stateCnt == 30) {
        g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      }
      if (this->stateCnt >= 30 && this->stateCnt <= 54) {
        this->parent->render.angle += 30.0f;
        if (this->parent->render.angle > 360.0f) {
          this->parent->render.angle -= 360.0f;
        }
      }
      if (this->stateCnt >= 30 && this->stateCnt <= 50 && this->stateCnt % 10 < 5 &&
          (this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      break;
    case EF_CLOAKING:
      this->AssassinCloaking();
      break;
    case EF_SONICBLOW:
      this->SonicBlow();
      break;
    case EF_SONICBLOWHIT:
      this->SonicBlowHit();
      break;
    case EF_GRIMTOOTH:
      this->GrimTooth();
      break;
    case EF_PATTACK:
      this->PoisonAttack(0);
      break;
    case EF_ENCHANTPOISON:
      this->PoisonAttack(0);
      break;
    case EF_OVERTHRUST:
      this->StoneCurseRing();
      break;
    case EF_LOCKON:
      this->LockOnMarker();
      break;
    case EF_WARPZONE:
      this->WarpZone();
      break;
    case EF_BARRIER:
      this->Barrier();
      break;
    case EF_SIGHTRASHER:
      this->Sightrasher();
      break;
    case EF_CONE:
      this->Cone();
      break;
    case EF_SPHERE:
      this->Sphere();
      break;
    case EF_BOWLINGBASH:
      this->BowlingBash();
      break;
    case EF_ICEWALL:
      this->IceWall();
      break;
    case EF_EARTHSPIKE:
      this->EarthSpike(0);
      break;
    case EF_SPEARBMR:
      this->SpearBmr();
      break;
    case EF_PIERCE:
      this->RingBurstSparks();
      break;
    case EF_TURNUNDEAD:
      this->TurnUndead();
      break;
    case EF_YUFITEL:
      this->Yufitel(0);
      break;
    case EF_YUFITELHIT:
      this->YufitelHit(0);
      break;
    case EF_YUFITEL2:
      this->YufitelHit(1);
      break;
    case EF_HASTEUP:
      this->HasteUp();
      break;
    case EF_FLASHER:
      this->Flasher();
      break;
    case EF_REMOVETRAP:
      this->RemoveTrap();
      break;
    case EF_BOTTOM:
      this->Bottom();
      break;
    case EF_BLITZBEAT:
      this->BlitzBeat();
      break;
    case EF_WATERBALL:
      this->WaterBall();
      break;
    case EF_WATERBALL2:
      this->WaterBall2();
      break;
    case EF_FIREIVY:
      this->FireIvy();
      break;
    case EF_DETECTING:
      this->TexturedSkillAura(0);
      break;
    case EF_MELTDOWN:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<265>(*this, "effect\\black_overthrust.wav", 0.0f);
      }
      this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
      break;
    case EF_TWOHANDQUICKEN:
      this->TwoHandQuicken();
      break;
    case EF_SPEARQUICKEN:
      this->TwoHandQuicken();
      break;
    case EF_GRIMTOOTHATK:
      this->GrimToothAtk();
      break;
    case EF_BOTTOM2:
      this->Bottom2();
      break;
    case EF_BOTTOM_FOGWALL:
      this->TexturedPulseKind("effect\\ring_white.tga", 2);
      break;
    case EF_BOTTOM_VO:
      this->TexturedFlare("effect\\ring_red.tga", 0, 0.0f, 0.0f);
      break;
    case EF_BOTTOM_DE:
      this->TexturedFlare("effect\\ring_blue.tga", 0, 0.0f, 0.0f);
      break;
    case EF_BOTTOM_VI:
      this->TexturedFlare("effect\\magic_green.tga", 0, 0.0f, 0.0f);
      break;
    case EF_BOTTOM_LA:
      this->TexturedHalo("effect\\aaa copy.bmp", 1);
      break;
    case EF_BOTTOM_DONTFORGETME:
      this->TexturedMagicRing("effect\\magic_green.tga", 2);
      break;
    case EF_BOTTOM_FORTUNEKISS:
      this->Bottom_Music("effect\\kiss.bmp", 4);
      break;
    case EF_BOTTOM_SERVICEFORYOU:
      this->TexturedMagicRing("effect\\safeline.bmp", 4);
      break;
    case EF_BOTTOM_DISSONANCE:
      this->TexturedMagicRing("effect\\ring_blue.tga", 0);
      break;
    case EF_BOTTOM_LULLABY:
      this->Bottom_Music("effect\\zz.bmp", 1);
      break;
    case EF_BOTTOM_RICHMANKIM:
      this->Bottom_Music("effect\\pocket.bmp", 3);
      break;
    case EF_BOTTOM_ETERNALCHAOS:
      this->TexturedGlow("effect\\twirl.bmp", 8);
      break;
    case EF_BOTTOM_DRUMBATTLEFIELD:
      this->Bottom_Music("", 2);
      break;
    case EF_BOTTOM_RINGNIBELUNGEN:
      this->Bottom_Music("effect\\twirl.bmp", 7);
      break;
    case EF_BOTTOM_ROKISWEIL:
      this->Bottom_Out("effect\\safeline.bmp", 0);
      break;
    case EF_BOTTOM_INTOABYSS:
      this->Bottom_Music("", 5);
      break;
    case EF_BOTTOM_SIEGFRIED:
      this->TexturedGlow("effect\\twirl.bmp", 4);
      break;
    case EF_BOTTOM_WHISTLE:
      this->Bottom_Music("effect\\melody_b.bmp", 0);
      break;
    case EF_BOTTOM_ASSASSINCROSS:
      this->TexturedMagicRing("effect\\ring_red.tga", 1);
      break;
    case EF_BOTTOM_POEMBRAGI:
      this->Bottom_Music("", 8);
      break;
    case EF_BOTTOM_APPLEIDUN:
      this->Bottom_Music("effect\\idun_apple.bmp", 6);
      break;
    case EF_BOTTOM_UGLYDANCE:
      this->TexturedMagicRing("effect\\ring_red.tga", 0);
      break;
    case EF_BOTTOM_HUMMING:
      this->Bottom_Music("effect\\melody_a.bmp", 0);
      break;
    case EF_BOTTOM_SPIDER:
      this->TexturedHalo("effect\\spiderweb.tga", 2);
      break;
    case EF_BOTTOM_BASILICA:
      this->TexturedFourRing("effect\\alpha_down.tga", 0);
      this->TexturedFourRing("effect\\alpha_down.tga", 1);
      break;
    case EF_NPC_STOP:
      this->NpcStop(0);
      break;
    case EF_TALK_FROSTJOKE:
      this->NotifyGameMode(1);
      break;
    case EF_TALK_SCREAM:
      this->NotifyGameMode(0);
      break;
    case EF_FIREPILLARON:
      this->RingStack(0);
      break;
    case EF_REVIVE:
      this->Revive();
      break;
    case EF_HEAVENSDRIVE:
      this->StoneSpike();
      break;
    case EF_TOPRANK:
      this->TopRank();
      break;
    case EF_PARTY:
      this->Party();
      break;
    case EF_STATUS_STATE:
      this->StatusIconColumn();
      break;
    case EF_MAKEBLUR:
      this->SpawnBlurAfterimage();
      break;
    case EF_LEVEL99_3:
      this->FreezingCircle(0);
      break;
    case EF_LEVEL99:
      this->TripleRingStack("effect\\ring_blue.tga", 0);
      break;
    case EF_LEVEL99_5:
      this->TripleRingStack("effect\\ring_blue.tga", 0);
      break;
    case EF_LEVEL99_2:
      this->TexturedDoubleRing("effect\\pikapika2.bmp", 0);
      break;
    case EF_LEVEL99_6:
      this->TexturedDoubleRing("effect\\pikapika2.bmp", 0);
      break;
    case EF_GUMGANG:
      this->SuperSlashFan(1, 0);
      break;
    case EF_GUMGANGNPC:
      this->SuperSlashFan(2, 1);
      break;
    case EF_DOUBLEGUMGANG:
      this->SuperSlashSpread(2, 2);
      break;
    case EF_DOUBLEGUMGANG2:
      this->SuperSlashSpread(2, 1);
      break;
    case EF_DOUBLEGUMGANG3:
      this->SuperSlashSpread(2, 0);
      break;
    case EF_STEELBODY:
      this->SuperSlashFan(4, 0);
      break;
    case EF_AURABLADE2:
      if ((this->parent->render.flags & 2) == 0) {
        this->parent->render.flags += 2;
      }
      break;
    case EF_LIGHTBLADE:
      if ((this->parent->render.flags & 4) == 0) {
        this->parent->render.flags += 4;
      }
      break;
    case EF_DEFENDER:
      this->QuadRingStack("effect\\ring_black.tga");
      break;
    case EF_REFLECTSHIELD:
      this->QuadRingStack("effect\\ring_yellow.tga");
      break;
    case EF_WIND:
      this->HealCloudRings();
      break;
    case EF_GRANDCROSS:
      this->GrandCrossRings(0, 0);
      this->GRANDCROSS2(0);
      break;
    case EF_GRANDCROSS2:
      this->GrandCrossRings(0, 1);
      this->GRANDCROSS2(1);
      break;
    case EF_INTIMIDATE:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<266>(*this, "effect\\EF_Bash.wav", 0.0f);
      }
      if (this->stateCnt == 35) {
        PlayEffectWaveAt<267>(*this, "effect\\rog_intimidate.wav", 0.0f);
      }
      for (int index = 0; index < 20; ++index) {
        this->WhiteSpray(0);
      }
      break;
    case EF_TEIHIT1:
      for (int index = 0; index < 20; ++index) {
        this->TexturedScatter("effect\\alpha_center.tga", 0);
      }
      break;
    case EF_TEIHIT1X:
      for (int index = 0; index < 24; ++index) {
        this->TexturedScatter("effect\\lens1.tga", 1);
      }
      break;
    case EF_TEIHIT2:
      for (int index = 0; index < 5; ++index) {
        this->TEIHIT2();
      }
      break;
    case EF_CHIMTO:
      this->CHIMTO(0);
      break;
    case EF_TANJI:
      this->TANJI();
      break;
    case EF_TANJI2:
      this->TANJI2();
      break;
    case EF_BACKSTAP:
      if (this->stateCnt == 20) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<268>(*this, "effect\\rog_back stap.wav", 0.0f);
      }
      for (int index = 0; index < 20; ++index) {
        this->TEIHIT2();
      }
      break;
    case EF_BASH3D3:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<269>(*this, "effect\\헤드 크러쉬.wav", 0.0f);
      }
      for (int phase = 0; phase < 6; ++phase) {
        this->TexturedQuadSpin("effect\\alpha_center.tga", static_cast<char>(phase), 4);
      }
      if (this->stateCnt >= 20 && this->stateCnt <= 50) {
        if ((this->parent->render.flags & 8) == 0) {
          this->parent->render.flags += 8;
        }
        this->parent->SetColor(-1, 255, 255, 200);
      }
      break;
    case EF_BASH3D4:
      if (this->stateCnt == 22) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<270>(*this, "effect\\비트 조인트.wav", 0.0f);
      }
      for (int phase = 0; phase < 6; ++phase) {
        this->TexturedQuadSpin("effect\\alpha_center.tga", static_cast<char>(phase), 5);
      }
      if (this->stateCnt >= 20 && this->stateCnt <= 50) {
        if ((this->parent->render.flags & 8) == 0) {
          this->parent->render.flags += 8;
        }
        this->parent->SetColor(-1, 255, 255, 255);
      }
      break;
    case EF_TRUESIGHT:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<271>(*this, "effect\\hunter_detecting.wav", 0.0f);
      }
      for (int phase = 0; phase < 12; ++phase) {
        this->TexturedQuadSpin("effect\\alpha_center.tga", static_cast<char>(phase), 3);
      }
      break;
    case EF_PEONG:
      for (int index = 0; index < 30; ++index) {
        this->WhiteLightTrail("effect\\whitelight.tga", 0);
      }
      for (int quarter = 0; quarter < 4; ++quarter) {
        const int angle = quarter * 90;
        this->TexturedScatterArc("effect\\peong1.tga", static_cast<std::int16_t>(angle), 0);
        this->TexturedScatterArc("effect\\peong2.tga", static_cast<std::int16_t>(angle), 0);
        this->TexturedScatterArc("effect\\peong3.tga", static_cast<std::int16_t>(angle), 0);
        this->TexturedScatterArc("effect\\peong2.tga", static_cast<std::int16_t>(angle), 0);
      }
      break;
    case EF_BASH3D2:
      if (this->stateCnt == 5) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<272>(*this, "effect\\mon_맹룡과강.wav", 0.0f);
      }
      for (int phase = 0; phase < 8; ++phase) {
        this->TexturedQuadSpin("effect\\alpha_center.tga", static_cast<char>(phase), 2);
      }
      if (this->stateCnt >= 5 && this->stateCnt <= 35 && (this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      break;
    case EF_ASSUMPTIO:
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      break;
    case EF_ASSUMPTIO2:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<273>(*this, "effect\\아숨프티오.wav", 0.0f);
      }
      this->ProcessEZ2STR(0.0f, -80.0f, 0.0f);
      break;
    case EF_SOULBREAKER2:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<274>(*this, "effect\\메테오 어썰트.wav", 0.0f);
      }
      if (this->stateCnt >= 0 && this->stateCnt <= 10) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 255, 0, 255);
      }
      for (int angle = 0; angle < 360; angle += 45) {
        this->PurpleSlash(angle);
      }
      break;
    case EF_TEIHIT3:
      for (int index = 0; index < 20; ++index) {
        this->TexturedScatterLow("effect\\lens2.tga", 2);
      }
      break;
    case EF_TRIPLEATTACK2:
      if (this->stateCnt == 30) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<275>(*this, "effect\\샤프슈팅.wav", 0.0f);
      }
      this->AlphaCenterTrail();
      break;
    case EF_TRIPLEATTACK3:
      if (this->stateCnt == 30) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<276>(*this, "effect\\애로우 발칸.wav", 0.0f);
      }
      this->AlphaCenterStream();
      break;
    case EF_CHEMICAL3:
      for (int index = 0; index < 4; ++index) {
        this->LineStreakLayered(0);
        this->LineStreakLayered(1);
      }
      break;
    case EF_DEVIL1:
      this->BLIND(1);
      break;
    case EF_DEVIL2:
      this->BLIND(2);
      break;
    case EF_DEVIL3:
      this->BLIND(3);
      break;
    case EF_DEVIL4:
      this->BLIND(4);
      break;
    case EF_DEVIL5:
      this->BLIND(5);
      break;
    case EF_DEVIL6:
      this->BLIND(6);
      break;
    case EF_DEVIL7:
      this->BLIND(7);
      break;
    case EF_DEVIL8:
      this->BLIND(8);
      break;
    case EF_DEVIL9:
      this->BLIND(9);
      break;
    case EF_DEVIL10:
      this->BLIND(10);
      break;
    case EF_BLACKDEVIL:
      this->TexturedRisingRing("effect\\ring_black.tga");
      break;
    case EF_CHAINCOMBO:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<277>(*this, "effect\\mon_연환.wav", 0.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_CHOOKGI:
      this->ElementalOrbit(ELEMENTAL_ORBIT_SPIRIT_SPHERE);
      break;
    case EF_LINELINK:
      this->TrackCloud(0);
      break;
    case EF_LINELINK2:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<278>(*this, "effect\\소울 체인지.wav", 0.0f);
      }
      this->TrackTarget();
      break;
    case EF_LINELINK3:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<279>(*this, "effect\\소울 체인지.wav", 0.0f);
      }
      this->TrackTargetWide();
      break;
    case EF_LINKLIGHT:
      if (this->stateCnt >= 40 && this->stateCnt <= 70) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 200, 150, 50);
      }
      break;
    case EF_PINKBODY:
      if ((this->parent->render.flags & 1) == 0) {
        this->parent->render.flags += 1;
      }
      if ((this->parent->render.flags & 8) == 0) {
        this->parent->render.flags += 8;
      }
      this->parent->SetColor(-1, 255, 89, 182);
      break;
    case EF_PRESSEDBODY:
      if (this->stateCnt == 5) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<280>(*this, "effect\\T_내려찍기.wav", 0.0f);
      }
      if ((this->parent->render.flags & 0x20) == 0 && this->stateCnt >= 17 && this->stateCnt <= 50) {
        this->parent->render.flags += 0x20;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt - 17);
      }
      break;
    case EF_HITBODY:
      if ((this->parent->render.flags & 0x100) == 0) {
        this->parent->render.flags += 0x100;
        if (this->stateCnt < 15) {
          this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
        }
      }
      break;
    case EF_TAE_READY:
      if ((this->parent->render.flags & 0x4000) == 0) {
        this->parent->render.flags += 0x4000;
        if (this->stateCnt <= 50) {
          this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt);
        }
      }
      break;
    case EF_BABYBODY:
      if ((this->parent->render.flags & 0x10) == 0) {
        this->parent->render.flags += 0x10;
        if (this->stateCnt <= 45) {
          this->parent->render.shrinkPhase = static_cast<unsigned char>(this->stateCnt);
        }
      }
      break;
    case EF_BABYBODY2:
      if (this->stateCnt >= EffectLifetime(EF_BABYBODY2) - 1) {
        this->stateCnt = 0;
      }
      if ((this->parent->render.flags & 0x10) == 0) {
        this->parent->render.flags += 0x10;
        this->parent->render.shrinkPhase = 45;
      }
      break;
    case EF_GIANTBODY:
      if ((this->parent->render.flags & 0x400) == 0) {
        this->parent->render.flags += 0x400;
        if (this->stateCnt <= 45) {
          this->parent->render.growPhase = static_cast<unsigned char>(this->stateCnt);
        }
      }
      break;
    case EF_GIANTBODY2:
      if ((this->parent->render.flags & 0x400) == 0) {
        this->parent->render.flags += 0x400;
        this->parent->render.growPhase = 45;
      }
      break;
    case EF_REFLECTBODY:
      if ((this->parent->render.flags & 0x200) == 0) {
        this->parent->render.flags += 0x200;
      }
      break;
    case EF_ASURABODY:
      if ((this->parent->render.flags & 0x800) == 0) {
        this->parent->render.flags += 0x800;
        if (this->stateCnt < 200) {
          this->parent->render.outlineAlpha = static_cast<unsigned char>(this->stateCnt);
        } else {
          this->parent->render.outlineAlpha = 200;
        }
      }
      break;
    case EF_ASURABODY_MONSTER:
      if ((this->parent->render.flags & 0x800) == 0) {
        this->parent->render.flags += 0x800;
        if (this->stateCnt < 150) {
          this->parent->render.effectPhase = static_cast<short>(this->stateCnt + 50);
        }
      }
      break;
    case EF_4WAYBODY:
      if (this->stateCnt >= 30) {
        this->parent->render.flags |= 0x1000;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt - 30);
      }
      break;
    case EF_QUAKEBODY:
    case EF_QUAKEBODY2:
      if ((this->parent->render.flags & 0x2000) == 0) {
        this->parent->render.flags += 0x2000;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt);
      }
      break;
    case EF_JUMPBODY:
      if (this->stateCnt == 30) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<281>(*this, "effect\\T_회피2.wav", 0.0f);
      }
      if ((this->parent->render.flags & 0x10000) == 0 && this->stateCnt > 35) {
        this->parent->render.flags += 0x10000;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt - 35);
      }
      break;
    case EF_LANDBODY:
      if ((this->parent->render.flags & 0x20000) == 0) {
        this->parent->render.flags += 0x20000;
        this->parent->render.tintPhase = static_cast<unsigned char>(this->stateCnt);
      }
      if ((this->parent->render.flags & 0x40) == 0 && this->stateCnt < 25) {
        this->parent->render.flags += 0x40;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt + 11);
      }
      break;
    case EF_SPINEDBODY2:
      if (this->stateCnt == 5) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<282>(*this, "effect\\T_돌려차기.wav", 0.0f);
      }
      if ((this->parent->render.flags & 0x40) == 0 && this->stateCnt >= 14 && this->stateCnt <= 49) {
        this->parent->render.flags += 0x40;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt - 14);
      }
      break;
    case EF_SPINEDBODY:
      if ((this->parent->render.flags & 0x40) == 0 && this->stateCnt < 18) {
        this->parent->render.flags += 0x40;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt * 2);
      }
      break;
    case EF_KICKEDBODY:
      if (this->stateCnt == 17) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<283>(*this, "effect\\EF_hit2.wav", 0.0f);
      }
      if (this->stateCnt == 25) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<284>(*this, "effect\\EF_hit4.wav", 0.0f);
      }
      if ((this->parent->render.flags & 0x80) == 0 && this->stateCnt >= 30) {
        this->parent->render.flags += 0x80;
        this->parent->render.effectPhase = static_cast<short>(this->stateCnt - 30);
      }
      break;
    case EF_JUMPKICK:
      if (this->stateCnt == 5) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<285>(*this, "effect\\T_날라차기.wav", 0.0f);
      }
      if (this->stateCnt == 5) {
        this->parent->render.state = ST_A_JUMPKICK;
        this->parent->SetFrameSequence(0x60, 5, 5, 0x60, 5, 1, 25, 0);
      }
      if (this->stateCnt == 35 && this->parent->render.state == ST_A_JUMPKICK) {
        this->parent->render.state = ST_ATTACK;
      }
      break;
    case EF_DEVOTION:
      if (!this->ProcessEZ2STR(0.0f, -20.0f, 0.0f)) {
        return false;
      }
      break;
    case EF_PROVIDENCE:
      this->TexturedCross("effect\\ring_yellow.tga", 0);
      if (!this->ProcessEZ2STR(0.0f, -80.0f, 0.0f)) {
        return false;
      }
      break;
    case EF_FIREWALL:
      if (!this->ProcessEZ2STRC153A0()) {
        return false;
      }
      break;
    case EF_LIGHTBOLT:
      if (!this->ProcessEZ2STRRaised()) {
        return false;
      }
      break;
    case EF_LIGHTSPHERE2:
      this->TexturedAura("effect\\thunder_center.bmp", 0);
      for (int index = 0; index < 80; ++index) {
        this->TexturedSparkle("effect\\white02.bmp");
      }
      break;
    case EF_RAINBOW:
      this->Rainbow("effect\\alpha_center.tga", 0);
      break;
    case EF_SHIELDBOOMERANG:
      this->TexturedShieldThrow("effect\\shield_boomerang.bmp");
      break;
    case EF_AIRTEXTURE:
      this->AirTexture("effect\\emp shock.tga");
      break;
    case EF_THROWITEM:
      this->ThrowItem("유저인터페이스\\item\\빈병.bmp", 0);
      break;
    case EF_THROWITEM2:
      this->ThrowItem("유저인터페이스\\item\\빈포션병.bmp", 1);
      break;
    case EF_VENOMDUST2:
      this->VenomDust2();
      break;
    case EF_CHANGEDARK:
      this->ChangeDark();
      break;
    case EF_CHANGEFIRE:
      this->ChangeFire();
      break;
    case EF_CHANGECOLD:
      this->ChangeCold();
      break;
    case EF_CHANGEWIND:
      this->ChangeWind();
      break;
    case EF_CHANGEFLAME:
      this->ChangeFlame();
      break;
    case EF_CHANGEEARTH:
      this->ChangeEarth();
      break;
    case EF_CHAINGEHOLY:
      this->ChangeHoly();
      break;
    case EF_CHANGEPOISON:
      this->ChangePoison();
      break;
    case EF_HITDARK:
      this->HitDark();
      break;
    case EF_DARKATTACK:
      this->HitDark();
      break;
    case EF_CURSEATTACK:
      this->CurseAttack();
      break;
    case EF_DARKBREATH:
      this->DarkBreath();
      break;
    case EF_SUMMONSLAVE:
      this->AlphaCenterRise();
      break;
    case EF_BLOODDRAIN:
      this->RedParticleSpray(3);
      break;
    case EF_ENERGYDRAIN:
      this->BloodDrain();
      break;
    case EF_ENERGYDRAIN2:
      this->EnergyDrain2();
      if (this->stateCnt >= 55 && this->stateCnt <= 65) {
        if ((this->parent->render.flags & 1) == 0) {
          this->parent->render.flags += 1;
        }
        this->parent->SetColor(-1, 100, 100, 255);
      }
      break;
    case EF_ENERGYDRAIN3:
      this->SonicSlashFan(0);
      if (this->stateCnt >= 50 && this->stateCnt <= 80) {
        if ((this->parent->render.flags & 8) == 0) {
          this->parent->render.flags += 8;
        }
        this->parent->SetColor(-1, (125 - this->stateCnt) * 2, (125 - this->stateCnt) * 2, 250);
      }
      break;
    case EF_TRANSBLUEBODY:
      if (this->stateCnt >= 0 && this->stateCnt <= 200) {
        this->parent->SetColor(-1, 205 - this->stateCnt, 205 - this->stateCnt, 255);
      }
      break;
    case EF_POTIONPILLAR:
      this->PotionPillar(1.0f, 50);
      break;
    case EF_ANGELUS:
      if (!this->Angelus()) {
        return false;
      }
      break;
    case EF_SIGNUM:
      if (!this->Signum()) {
        return false;
      }
      break;
    case EF_INVENOM:
      if (!this->Envenom()) {
        return false;
      }
      break;
    case EF_CURE:
      if (!this->Cure()) {
        return false;
      }
      break;
    case EF_PROVOKE:
      if (!this->Provoke()) {
        return false;
      }
      break;
    case EF_MVP:
      if (!this->Mvp()) {
        return false;
      }
      break;
    case EF_SKIDTRAP:
      if (!this->SkidTrap()) {
        return false;
      }
      break;
    case EF_GLORIA:
      if (!this->Gloria()) {
        return false;
      }
      break;
    case EF_MAGNIFICAT:
      if (!this->Magnificat()) {
        return false;
      }
      break;
    case EF_RESURRECTION:
      if (!this->Resurrection()) {
        return false;
      }
      break;
    case EF_RECOVERY:
      if (!this->Recovery()) {
        return false;
      }
      break;
    case EF_SANCTUARY:
      if (!this->Sanctuary()) {
        return false;
      }
      break;
    case EF_IMPOSITIO:
      if (!this->Impositio()) {
        return false;
      }
      break;
    case EF_LEXAETERNA:
      if (!this->LexAeterna()) {
        return false;
      }
      break;
    case EF_ASPERSIO:
      if (!this->Aspersio()) {
        return false;
      }
      break;
    case EF_LEXDIVINA:
      if (!this->LexDivina()) {
        return false;
      }
      break;
    case EF_SUFFRAGIUM:
      if (!this->Suffragium()) {
        return false;
      }
      break;
    case EF_STORMGUST:
      if (!this->StormGust()) {
        return false;
      }
      break;
    case EF_LORD:
      if (!this->Lord()) {
        return false;
      }
      break;
    case EF_BENEDICTIO:
      if (!this->Benedictio()) {
        return false;
      }
      break;
    case EF_METEORSTORM:
      if (!this->MeteorStorm()) {
        return false;
      }
      break;
    case EF_QUAGMIRE:
      if (!this->Quagmire()) {
        return false;
      }
      break;
    case EF_FIREPILLAR:
      if (!this->FirePillar()) {
        return false;
      }
      break;
    case EF_FIREPILLARBOMB:
      if (!this->FirePillarImpact()) {
        return false;
      }
      break;
    case EF_REPAIRWEAPON:
      if (!this->RepairWeapon()) {
        return false;
      }
      break;
    case EF_CRASHEARTH:
      if (!this->FirePillarBomb()) {
        return false;
      }
      break;
    case EF_PERFECTION:
      if (!this->WeaponPerfection()) {
        return false;
      }
      break;
    case EF_MAXPOWER:
      if (!this->MaximizePower()) {
        return false;
      }
      break;
    case EF_BLASTMINEBOMB:
      if (!this->BlastMineExplosion()) {
        return false;
      }
      break;
    case EF_CLAYMORE:
      if (!this->ClaymoreTrap()) {
        return false;
      }
      break;
    case EF_FREEZING:
      if (!this->FreezingTrap()) {
        return false;
      }
      break;
    case EF_SPRINGTRAP:
      if (!this->SpringTrap()) {
        return false;
      }
      break;
    case EF_KYRIE:
      if (!this->KyrieEleison()) {
        return false;
      }
      break;
    case EF_MAGNUS:
      if (!this->Magnus()) {
        return false;
      }
      break;
    case EF_AUTOCOUNTER:
      if (!this->AutoCounter()) {
        return false;
      }
      break;
    case EF_VENOMDUST:
      if (!this->VenomDust()) {
        return false;
      }
      break;
    case EF_POISONREACT2:
      if (!this->PoisonReact2()) {
        return false;
      }
      break;
    case EF_SPLASHER:
      if (!this->Splasher()) {
        return false;
      }
      break;
    case EF_FREEZE:
      if (!this->ProcessEZ2STRC15990()) {
        return false;
      }
      break;
    case EF_FREEZED:
      if (!this->ProcessEZ2STRC159D0()) {
        return false;
      }
      break;
    case EF_FIREHIT:
      if (!this->FireHit()) {
        return false;
      }
      break;
    case EF_SHOCKWAVE:
      if (!this->ShockWave()) {
        return false;
      }
      break;
    case EF_CONCENTRATION:
      if (!this->Concentration()) {
        return false;
      }
      break;
    case EF_REFINEOK:
      if (!this->RefineSuccess()) {
        return false;
      }
      break;
    case EF_REFINEFAIL:
      if (!this->RefineFailed()) {
        return false;
      }
      break;
    case EF_STOPEFFECT:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<286>(*this, "effect\\T_효과음1.wav", 0.0f);
      }
      this->RunStop(0);
      this->RunStop(45);
      break;
    case EF_COIN:
      if (!this->Coin()) {
        return false;
      }
      break;
    case EF_GLASSWALL:
      if (!this->GlassWall()) {
        return false;
      }
      break;
    case EF_THUNDERSTORM:
      if (!this->Thunderstorm()) {
        return false;
      }
      break;
    case EF_CARTREVOLUTION:
      if (!this->CartRevolution()) {
        return false;
      }
      break;
    case EF_SUI_EXPLOSION:
      if (!this->SuiExplosion()) {
        return false;
      }
      break;
    case EF_SUICIDE:
      if (!this->ProcessEZ2STRAtTarget()) {
        return false;
      }
      break;
    case EF_STONECURSE:
      if (!this->ProcessEZ2STRC3CC40()) {
        return false;
      }
      break;
    case EF_PETRIFYATTACK:
      if (!this->ProcessEZ2STRC3CC40()) {
        return false;
      }
      break;
    case EF_POTION1:
    case EF_POTION2:
    case EF_POTION3:
    case EF_POTION4:
    case EF_POTION7:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<287>(*this, "_heal_effect.wav", -80.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_POTION5:
    case EF_POTION6:
    case EF_POTION8:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<288>(*this, "effect\\흡기.wav", -80.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_POTION_CON:
      if (!this->Potion_Con()) {
        return false;
      }
      break;
    case EF_POTION_:
      if (!this->Potion_()) {
        return false;
      }
      break;
    case EF_POTION_BERSERK:
      if (!this->Potion_Berserk()) {
        return false;
      }
      break;
    case EF_SPELLBREAKER:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<289>(*this, "effect\\sage_spell breake.wav", 0.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_HOLYCROSS:
      if (this->stateCnt == 0) {
        g_soundMgr->PlayWave("effect\\cru_holy cross.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_FOOT3:
      this->TexturedRise("effect\\foot_l2.tga", 1);
      break;
    case EF_FOOT4:
      this->TexturedRise("effect\\foot_r2.tga", 1);
      break;
    case EF_WINDHIT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_ARROWSHOT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_BRANDISHSPEAR:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_BUBBLE:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_GASPUSH:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_POISONREACT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_ICECRASH:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SANDMAN:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_PNEUMA:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SONICBLOW2:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_BRANDISH2:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SHOCKWAVEHIT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_EARTHHIT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_PIERCESELF:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_BOWLINGSELF:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SPEARSTABSELF:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SPEARBMRSELF:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_HOLYHIT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_JOBCHANGE:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_LVUP:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_JOBLVUP:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_TAMINGSUCCESS:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_TAMINGFAILED:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_ENERGYCOAT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_MENTALBREAK:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_MAGICALATTHIT:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_COMBOATTACK1:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_COMBOATTACK2:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_COMBOATTACK3:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_COMBOATTACK4:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_COMBOATTACK5:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_GUIDEDATTACK:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_POISONATTACK:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SILENCEATTACK:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_STUNATTACK:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SLEEPATTACK:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_PONG:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_DEFFENDER:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_KEEPING:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_DISPELL:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_STEALCOIN:
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_STRIPWEAPON:
    case EF_STRIPSHIELD:
    case EF_STRIPARMOR:
    case EF_STRIPHELM:
      if (this->stateCnt == 6) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<290>(*this, "effect\\복호격.wav", 0.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_RG_COIN:
      if (this->stateCnt == 0) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<291>(*this, "effect\\rog_steal coin.wav", 0.0f);
      }
      for (int index = 0; index < 30; ++index) {
        this->TexturedSpray("effect\\coin_a.bmp");
      }
      break;
    case EF_SHIELDCHARGE:
      if (!this->ProcessEZ2STRC65300()) {
        return false;
      }
      break;
    case EF_FLAMELAUNCHER:
      if (this->stateCnt == 10) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<292>(*this, "_enemy_hit_wind1.wav", -150.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_FROSTWEAPON:
      if (this->stateCnt == 10) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<293>(*this, "_enemy_hit_wind1.wav", -150.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_LIGHTNINGLOADER:
      if (this->stateCnt == 10) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<294>(*this, "_enemy_hit_wind1.wav", -150.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_SEISMICWEAPON:
      if (this->stateCnt == 10) {
        this->placement.position = this->parent->placement.position;
        PlayEffectWaveAt<295>(*this, "_enemy_hit_wind1.wav", -150.0f);
      }
      if (!this->EZ2STROnlyEffect()) {
        return false;
      }
      break;
    case EF_MAGICROD:
      this->EZ2STROnlyEffect();
      this->SageMagicRod();
      break;
    default:
    {
      char text[128];
      std::sprintf(text, "Invalid Effect Id %d", this->type);
      ShowErrorDialog(text, 0);
      return false;
    }
    }
  }

  ++this->stateCnt;
  if (this->stateCnt < this->duration) {
    return true;
  }
  return false;
}

// OFFSET: 0x00C46410
// FUNCTION: fn_20153
void CRagEffect::TexturedMagicRing(const char* name, char kind) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_BOTTOM2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;

  for (int i = 0; i < 4; ++i) {
    int slot = i;
    if (kind == 0) {
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      this->lastPrim->slots[slot].vecBPre.x = static_cast<float>(ClampedRandom(40) - 20);
      this->lastPrim->slots[slot].vecBPre.z = static_cast<float>(ClampedRandom(40) - 20);
      this->lastPrim->slots[slot].vecBNow.x = 0.0f;
      this->lastPrim->slots[slot].vecBNow.z = 0.0f;
      this->lastPrim->slots[slot].alphaB = 15;
    } else if (kind == 1 || kind == 2) {
      this->lastPrim->slots[slot].life = 1;
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      if (i < 2) {
        this->lastPrim->slots[slot].vecBPre.x = static_cast<float>(ClampedRandom(7)) - 3.0f;
        this->lastPrim->slots[slot].vecBPre.z = -3.0f;
        this->lastPrim->slots[slot].vecBNow.x = -this->lastPrim->slots[slot].vecBPre.x;
        this->lastPrim->slots[slot].vecBNow.z = 3.0f;
      } else {
        this->lastPrim->slots[slot].vecBPre.x = -3.0f;
        this->lastPrim->slots[slot].vecBPre.z = static_cast<float>(ClampedRandom(7)) - 3.0f;
        this->lastPrim->slots[slot].vecBNow.x = 3.0f;
        this->lastPrim->slots[slot].vecBNow.z = -this->lastPrim->slots[slot].vecBPre.z;
      }
      this->lastPrim->slots[slot].alphaB = 50;
      this->lastPrim->slots[slot].height[0] = static_cast<float>(kind);
    } else if (kind == 3 || kind == 4) {
      if (i < 2) {
        this->lastPrim->slots[slot].life = 1;
      } else {
        this->lastPrim->slots[slot].life = 0;
      }
      this->lastPrim->slots[slot].process = 0;
      this->lastPrim->slots[slot].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
      if (i < 1) {
        this->lastPrim->slots[slot].vecBPre.x = 6.0f;
        this->lastPrim->slots[slot].vecBPre.z = 0.0f;
        this->lastPrim->slots[slot].vecBNow.x = -6.0f;
        this->lastPrim->slots[slot].vecBNow.z = 0.0f;
      } else {
        this->lastPrim->slots[slot].vecBPre.x = 0.0f;
        this->lastPrim->slots[slot].vecBPre.z = -6.0f;
        this->lastPrim->slots[slot].vecBNow.x = 0.0f;
        this->lastPrim->slots[slot].vecBNow.z = 6.0f;
      }
      this->lastPrim->slots[slot].alphaB = 100;
      this->lastPrim->slots[slot].height[0] = static_cast<float>(kind);
    }
  }
}
