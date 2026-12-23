#include "Contents/Jobs/JobId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Skills/GravityControlEffect.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Skills/SkillEffects.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Render/Renderer.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ActionResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Models/ModelAnimation.h"
#include "Utility/Math/ClientAngles.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Resource/World/TerrainResource.h"
#include "Script/LuaScript.h"
#include "Utility/Text/StringUtil.h"
#include <windows.h>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>
#include <format>
#include <string_view>
#include <utility>

namespace {
// INLINED
__forceinline int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}
}

// INLINED
static void SetScreenVertex(RenderVertex& vertex, float x, float y, std::uint32_t color, float u, float v) {
  vertex.x = x;
  vertex.y = y;
  vertex.z = 0.000001f;
  vertex.rhw = 0.999999f;
  vertex.diffuse = color;
  vertex.specular = 0xFF000000;
  vertex.u = u;
  vertex.v = v;
}

// INLINED
static bool IsEmitterAlive(const CParticle* emitter) {
  if (0.0f == emitter->life) {
    return true;
  }

  return emitter->life * 60.0f > static_cast<float>(emitter->elapsedFrames);
}

// INLINED
static vector3d Subtract(const vector3d& left, const vector3d& right) {
  return vector3d{left.x - right.x, left.y - right.y, left.z - right.z};
}

// INLINED
static vector3d Add(const vector3d& left, const vector3d& right) {
  return vector3d{left.x + right.x, left.y + right.y, left.z + right.z};
}

// INLINED
static __forceinline void TransformPoint(vector3d& result, const matrix& transform, const vector3d point) {
  result = {point.y * transform.values[3] + point.x * transform.values[0] + point.z * transform.values[6] + transform.values[9],
            point.y * transform.values[4] + point.x * transform.values[1] + point.z * transform.values[7] + transform.values[10],
            point.y * transform.values[5] + point.x * transform.values[2] + point.z * transform.values[8] + transform.values[11]};
}

// INLINED
static __forceinline void TransformPointView(vector3d& result, const matrix& transform, const vector3d point) {
  result = {point.y * transform.values[3] + point.x * transform.values[0] + point.z * transform.values[6] + transform.values[9],
            point.x * transform.values[4] + point.y * transform.values[1] + point.z * transform.values[7] + transform.values[10],
            point.y * transform.values[5] + point.x * transform.values[2] + point.z * transform.values[8] + transform.values[11]};
}

// INLINED
static __forceinline vector3d Transformed(const matrix& transform, const vector3d point) {
  return {point.x * transform.values[0] + point.y * transform.values[3] + point.z * transform.values[6] + transform.values[9],
          point.x * transform.values[1] + point.y * transform.values[4] + point.z * transform.values[7] + transform.values[10],
          point.x * transform.values[2] + point.y * transform.values[5] + point.z * transform.values[8] + transform.values[11]};
}

// INLINED
static void SetIndices(CParticle* particle, int effectId, int group, int column, int row) {
  particle->effectId = effectId;
  particle->columnIndex = column;
  particle->rowIndex = row;
  particle->groupIndex = group;
}

// OFFSET: 0x0070C070
// FUNCTION: fn_07123
bool CCrimsonArrowEffect::IsAlive() {
  CEZ2STRParticle* emitter = this->emitter;
  if (emitter) {
    if (0.0f == emitter->life) {
      return true;
    }

    return emitter->life * 60.0f > static_cast<float>(emitter->elapsedFrames);
  }

  return false;
}

// OFFSET: 0x0070C150
// FUNCTION: fn_07126
CRootTwistEffect::CRootTwistEffect() : CEffect(EF_SU_SV_ROOTTWIST) {
}

// OFFSET: 0x0070C1D0
// FUNCTION: fn_46289
CRootTwistEffect::~CRootTwistEffect() {
}

// INLINED
static __forceinline vector3d MakeVector(float x, float y, float z) {
  vector3d result;
  result.x = x;
  result.y = y;
  result.z = z;
  return result;
}

// INLINED
static __forceinline vector3d Scaled(const vector3d& value, float factor) {
  return MakeVector(value.x * factor, value.y * factor, value.z * factor);
}

// INLINED
static __forceinline vector3d MakePoint(float x, float y, float z) {
  vector3d position;
  position.y = y;
  position.z = z;
  position.x = x;
  return position;
}

// INLINED
static __forceinline vector3d Translated(const vector3d& offset, const vector3d& base) {
  return MakePoint(offset.x + base.x, offset.y + base.y, offset.z + base.z);
}

// INLINED
static __forceinline vector3d EmitterPosition(const vector3d& offset, const vector3d& base) {
  vector3d position;
  position.y = base.y + offset.y;
  position.z = base.z + offset.z;
  position.x = offset.x + base.x;
  return position;
}

// OFFSET: 0x0070C0B0
// FUNCTION: fn_07124
void CCrimsonArrowEffect::OnProcess() {
  if (!this->emitter) {
    return;
  }

  CEZ2STRParticle* emitter = this->emitter;
  const vector3d& position = EmitterPosition(emitter->offset, this->positionVector);
  emitter->position = position;
  this->emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x0070C120
// FUNCTION: fn_07125
void CCrimsonArrowEffect::Render() {
  if (this->emitter) {
    this->emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x0070C3B0
// FUNCTION: fn_07130
void CRootTwistEffect::InitEvents() {
  if (this->id == EF_SU_SV_ROOTTWIST) {
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\su_roottwist.wav", 0, 0);
  }
}

// OFFSET: 0x0070C3D0
// FUNCTION: fn_07131
bool CRootTwistEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x0070C3E0
// FUNCTION: fn_07132
void CRootTwistEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    const float x = this->position[0] + 0.0f;
    const float y = this->position[1] + 3.0f;
    const float z = this->position[2] + 0.0f;
    CSpriteParticle* particle = *it;
    ++particle->elapsedFrames;
    particle->position.x = x;
    particle->position.y = y;
    particle->position.z = z;
  }
}

// OFFSET: 0x0070C440
// FUNCTION: fn_07133
void CRootTwistEffect::Render() {
  for (auto emitter = this->emitters.begin(); emitter != this->emitters.end(); ++emitter) {
    (*emitter)->Draw(1);
  }
}

// OFFSET: 0x0070C7F0
// FUNCTION: fn_07137
bool CSprArrowEffect::IsAlive() {
  return this->alive;
}

// OFFSET: 0x0070C800
// FUNCTION: fn_07138
void CSprArrowEffect::OnProcess() {
  const float ticks = static_cast<float>((timeGetTime() - static_cast<unsigned int>(this->startTick)) / 24.0);
  float delay = this->delayFrames;
  if (ticks < delay) {
    return;
  }

  if (!this->spriteParticle || !this->spriteParticle->action) {
    return;
  }

  if (!this->launched) {
    this->launched = 1;
    this->SetSourceActor(this->sourceActor);

    const float dx = this->sourcePosition[0] - this->spriteParticle->position.x;
    const float dy = this->sourcePosition[1] - this->spriteParticle->position.y;
    const float dz = this->sourcePosition[2] - this->spriteParticle->position.z;
    this->velocity = vector3d{dx, dy, dz} * 0.125f;

    const float lengthSquared = dy * dy + dx * dx + dz * dz;
    const float length = SquareRoot(lengthSquared);
    if (length < 40.0f) {
      this->travelSpeedScale = 40.0f / length;
      this->velocity *= this->travelSpeedScale;
    }

    if (0.0f != dx || 0.0f != dz) {
      const float angle = static_cast<float>(std::atan2(static_cast<double>(-dx), static_cast<double>(-dz))) / 3.141592f * 180.0f;
      this->heading = angle < 0.0f ? angle + 360.0f : angle;
    } else {
      this->heading = 0.0f;
    }

    const float inverse = 1.0f / SquareRoot(lengthSquared);
    const vector3d offset{inverse * dx * 2.5f, inverse * dy * 2.5f, inverse * dz * 2.5f};
    this->spriteParticle->position = Add(this->spriteParticle->position, offset);
    delay = this->delayFrames;
  }

  ++this->spriteParticle->elapsedFrames;
  const float time = ticks - delay;
  if (this->frame > 8) {
    const int last = static_cast<int>(this->spriteParticle->action->FrameCount(0)) - 1;
    this->spriteFrame = std::min(this->spriteFrame + 1, last);
  }

  CSpriteParticle* particle = this->spriteParticle;
  particle->angle = this->heading - g_modeMgr.GetGameMode()->camera->camera.yaw;
  const vector3d travelled = Add(vector3d{this->velocity.x * time, this->velocity.y * time, this->velocity.z * time}, this->start);
  this->spriteParticle->position = Add(travelled, this->spriteParticle->velocity);
  if (time > 8.0f / this->travelSpeedScale) {
    this->alive = false;
  }
}

// OFFSET: 0x0070CB80
// FUNCTION: fn_07139
void CSprArrowEffect::Render() {
  if (this->spriteParticle != nullptr && this->launched) {
    this->spriteParticle->Draw(1);
  }
}

// INLINED
static const char* BulletNameForSprite(int job) {
  switch (job) {
  case JT_DISGUISER:
  case JT_G_DISGUISER:
  case JT_SPIRIT_H_WATER_S:
  case JT_SPIRIT_H_WATER_L:
  case JT_SPIRIT_H_WATER_SL:
  case JT_SPIRIT_C_WATER_S:
  case JT_SPIRIT_C_WATER_L:
  case JT_SPIRIT_C_WATER_SL:
    return "canon_bullet";
  case JT_MD_PRI_RIGEL_AC:
  case JT_MD_PRI_RIGEL_ACS:
    return "RIGEL_BULLET";
  case JT_SPIRIT_I_WATER_S:
    return "phylla_bullet";
  case JT_SPIRIT_B_FLAME_M:
  case JT_SPIRIT_B_FLAME_L:
  case JT_SPIRIT_B_FLAME_SL:
    return "mg_corruption_root_h_bullet";
  case JT_SPIRIT_C_FLAME_L:
  case JT_SPIRIT_C_FLAME_SL:
  case JT_SPIRIT_R_FLAME_L:
  case JT_SPIRIT_R_FLAME_SL:
    return "mg_corruption_root_bullet";
  case JT_VR_MD_DREGG1:
    return "VR_MD_DREGG1_bullet";
  case JT_VR_MD_DREGG2:
    return "VR_MD_DREGG2_bullet";
  case JT_EP21_YORKER_B:
    return "EP21_YORKER_Bullet";
  case JT_EP21_YOSTER_D:
    return "EP21_YOSTER_D_bullet";
  case JT_EP21_YOSTER_E:
    return "EP21_YOSTER_E_bullet";
  case JT_EP21_YORMI_B:
  case JT_EP21_YORMI_B_H:
    return "EP21_YORMI_bullet";
  case JT_EP21_YORDOS_A:
  case JT_G_EP21_YORDOS_A:
  case JT_EP21_YORDOS_A_H:
    return "EP21_YORDOS_Bullet";
  case JT_EP21_YOSCOPUS_B:
  case JT_EP21_YOSCOPUS_B_H:
    return "EP21_YOSCOPUS_Bullet";
  case JT_VIOLEN:
  case JT_CP_VIOLEN:
    return "violen_bullet";
  case JT_CH1_SHADOW_JAILER:
    return "CH1_SHADOW_JAILER_bullet";
  case JT_CH1_SCABIOSA:
    return "CH1_SCABIOSA_bullet";
  case JT_CH1_LOBELIA:
    return "CH1_LOBELIA_bullet";
  default:
    return "skel_archer_arrow";
  }
}

// OFFSET: 0x0070CBA0
// FUNCTION: fn_07140
void CSprArrowEffect::SetBulletSprite(int job) {
  CSpriteParticle* particle = this->spriteParticle;
  if (!particle) {
    return;
  }

  const std::string_view name = BulletNameForSprite(job);
  if (name.empty()) {
    this->alive = false;
    return;
  }

  particle->SetSprite(std::format("몬스터\\{}.spr", name.data()).c_str());
  this->spriteParticle->SetAction(std::format("몬스터\\{}.act", name.data()).c_str());
}

// OFFSET: 0x0070CEA0
// FUNCTION: fn_07141
CSpriteMableEffect::CSpriteMableEffect() : CEffect(EF_SPRITEMABLE) {
}

// OFFSET: 0x0070CF20
// FUNCTION: fn_46291
CSpriteMableEffect::~CSpriteMableEffect() {
}

// OFFSET: 0x0070D040
// FUNCTION: fn_07144
void CSpriteMableEffect::Open() {
  for (int i = 0; i < 3; ++i) {
    CSpriteParticle* particle =
        static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 1));
    if (!particle) {
      continue;
    }

    particle->effectId = this->id;
    particle->columnIndex = i;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->scale = 0.3f;
    particle->alpha = 200;
    particle->animationParameter = static_cast<float>(i) * 2.0943947f;
    particle->animationParameters[0] = 0.0f;
    particle->loopMode = MT_MANUAL_FRAME;
    switch (i) {
    case 0:
      particle->SetSprite("이팩트\\su_spritemable\\su_spritemable_green.spr");
      particle->SetAction("이팩트\\su_spritemable\\su_spritemable_green.act");
      break;
    case 1:
      particle->SetSprite("이팩트\\su_spritemable\\su_spritemable_red.spr");
      particle->SetAction("이팩트\\su_spritemable\\su_spritemable_red.act");
      break;
    case 2:
      particle->SetSprite("이팩트\\su_spritemable\\su_spritemable_blue.spr");
      particle->SetAction("이팩트\\su_spritemable\\su_spritemable_blue.act");
      break;
    }

    this->effectLifetime = 9999;
    this->emitters.push_back(particle);
  }
}

// OFFSET: 0x0070D150
// FUNCTION: fn_07145
bool CSpriteMableEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x0070D2C0
// FUNCTION: fn_07147
void CSpriteMableEffect::Render() {
  if (!g_serviceOptions.Get(TT_SPRITEMABLE_ON_OFF)) {
    return;
  }

  for (auto emitter = this->emitters.begin(); emitter != this->emitters.end(); ++emitter) {
    (*emitter)->Draw(1);
  }
}

// OFFSET: 0x0070D300
// FUNCTION: fn_07148
CStemSpearEffect::CStemSpearEffect() : CEffect(EF_SU_SV_STEMSPEAR_EFFECT) {
}

// OFFSET: 0x0070D380
// FUNCTION: fn_46293
CStemSpearEffect::~CStemSpearEffect() {
}

// OFFSET: 0x0070D4A0
// FUNCTION: fn_07151
void CStemSpearEffect::Open() {
  for (int i = 0; i < 4; ++i) {
    CSpriteParticle* particle =
        static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 0x101));
    if (!particle) {
      continue;
    }

    CSpriteParticle* emitter = particle;

    particle->effectId = this->id;
    particle->columnIndex = i;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->SetSprite("이팩트\\sv_stemspear\\sv_stemspear.spr");
    particle->SetAction("이팩트\\sv_stemspear\\sv_stemspear.act");

    emitter->velocity.x = 0.0f;
    emitter->velocity.y = 0.0f;
    emitter->velocity.z = 0.0f;
    this->effectLifetime = 16;

    const float dz = this->sourcePosition[2] - this->position[2];
    const float dx = this->sourcePosition[0] - this->position[0];
    float angle =
        static_cast<float>(std::atan2(static_cast<double>(dx), static_cast<double>(-dz))) / 3.141592f * 180.0f;
    if (angle < 0.0f) {
      angle += 360.0f;
    }
    float direction = 180.0f - angle;
    if (direction < 0.0f) {
      direction += 360.0f;
    }
    emitter->angleParameter = static_cast<int>(direction);
    const float distance = SquareRoot(dx * dx + dz * dz);
    emitter->frameDelay = distance / static_cast<float>(this->effectLifetime);
    emitter->elapsedFrames = -(this->effectLifetime / 4) * i;
    this->emitters.push_back(particle);
  }
}

// OFFSET: 0x0070D650
// FUNCTION: fn_07152
void __stdcall Nullsub226(int) {
}

// OFFSET: 0x0070D660
// FUNCTION: fn_07153
bool CStemSpearEffect::IsAlive() {
  for (auto emitter = this->emitters.begin(); emitter != this->emitters.end(); ++emitter) {
    if ((*emitter)->elapsedFrames < this->effectLifetime) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x0070D850
// FUNCTION: fn_07156
CSvgSpiritEffect::CSvgSpiritEffect() : CEffect(EF_SU_SVG_SPIRIT_EFFECT), emitter(nullptr) {
}

// OFFSET: 0x0070D8C0
// FUNCTION: fn_46294
CSvgSpiritEffect::~CSvgSpiritEffect() {
}

// OFFSET: 0x0070D690
// FUNCTION: fn_07154
void CStemSpearEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CSpriteParticle* emitter = *it;
    if (emitter->elapsedFrames >= 0) {
      this->SetSourceActor(this->sourceActor);
      emitter->angle = static_cast<float>(emitter->angleParameter) - g_modeMgr.GetGameMode()->camera->camera.yaw;

      vector3d direction{this->sourcePosition[0], this->sourcePosition[1], this->sourcePosition[2]};
      direction -= this->positionVector;
      const float inverse = 1.0f / SquareRoot(direction.y * direction.y + direction.x * direction.x + direction.z * direction.z);

      const vector3d velocity{direction.x * inverse * emitter->frameDelay + emitter->velocity.x, direction.y * inverse * emitter->frameDelay + emitter->velocity.y,
                              direction.z * inverse * emitter->frameDelay + emitter->velocity.z};
      emitter->velocity = velocity;

      vector3d position;
      position.x = this->position[0] + velocity.x;
      position.z = this->position[2] + velocity.z;
      position.y = this->position[1] - g_projectionDepthOffset;
      emitter->position = position;

      if (this->frame >= 10) {
        emitter->alpha -= 40;
      }
    }

    ++emitter->elapsedFrames;
  }
}

// OFFSET: 0x0070D810
// FUNCTION: fn_07155
void CStemSpearEffect::Render() {
  for (auto emitter = this->emitters.begin(); emitter != this->emitters.end(); ++emitter) {
    if ((*emitter)->elapsedFrames > 0 && (*emitter)->elapsedFrames < this->effectLifetime) {
      (*emitter)->Draw(1);
    }
  }
}

// OFFSET: 0x0070DB30
// FUNCTION: fn_07160
bool CSvgSpiritEffect::IsAlive() {
  return this->emitter->elapsedFrames < this->effectLifetime;
}

// OFFSET: 0x0070DB50
// FUNCTION: fn_07161
void CSvgSpiritEffect::OnProcess() {
  if (this->emitter->elapsedFrames >= 0) {
    this->SetSourceActor(this->sourceActor);
    CSpriteParticle* spirit = this->emitter;
    spirit->angle = static_cast<float>(spirit->angleParameter) - g_modeMgr.GetGameMode()->camera->camera.yaw;

    vector3d direction{this->sourcePosition[0], this->sourcePosition[1], this->sourcePosition[2]};
    direction -= this->positionVector;
    const float inverse = 1.0f / SquareRoot(direction.y * direction.y + direction.x * direction.x + direction.z * direction.z);

    CSpriteParticle* emitter = this->emitter;
    const float speed = emitter->frameDelay;
    const vector3d unit = direction * inverse;
    vector3d velocity;
    velocity.x = unit.x * speed + emitter->velocity.x;
    velocity.y = unit.y * speed + emitter->velocity.y;
    velocity.z = unit.z * speed + emitter->velocity.z;
    vector3d& emitterVelocity = emitter->velocity;
    emitterVelocity = velocity;

    const vector3d offset{emitterVelocity.x, -10.0f, emitterVelocity.z};
    this->emitter->position = Add(offset, this->positionVector);

    if (this->frame >= 10) {
      this->emitter->alpha -= 40;
    }
  }

  ++this->emitter->elapsedFrames;
}

// OFFSET: 0x0070DCD0
// FUNCTION: fn_07162
void CSvgSpiritEffect::Render() {
  CSpriteParticle* emitter = this->emitter;
  if (emitter->elapsedFrames > 0 && emitter->elapsedFrames < this->effectLifetime) {
    emitter->Draw(1);
  }
}

// OFFSET: 0x0070DCF0
// FUNCTION: fn_07163
CTunaPartyEffect::CTunaPartyEffect() : CEffect(EF_TUNAPARTY) {
}

// OFFSET: 0x0070DD70
// FUNCTION: fn_46295
CTunaPartyEffect::~CTunaPartyEffect() {
}

// OFFSET: 0x0070DF30
// FUNCTION: fn_07167
bool CTunaPartyEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x0070E090
// FUNCTION: fn_07169
void CTunaPartyEffect::Render() {
  for (auto emitter = this->emitters.begin(); emitter != this->emitters.end(); ++emitter) {
    (*emitter)->Draw(1);
  }
}

// OFFSET: 0x0070E0C0
// FUNCTION: fn_07170
CCurseOfCubeEffect::CCurseOfCubeEffect()
    : CEffect(EF_NONE), spawnPhase(0), viewOffsetX(0), viewOffsetY(-10.0f), viewOffsetZ(0) {
}

// OFFSET: 0x0070E160
// FUNCTION: fn_46296
CCurseOfCubeEffect::~CCurseOfCubeEffect() {
}

// OFFSET: 0x0070EE70
// FUNCTION: fn_46297
void CCurseOfCubeEffect::UpdateParticle(CEZ2STRParticle* emitter) {
  if (!emitter) {
    return;
  }

  const vector3d position = *&this->positionVector;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  const vector3d viewPosition = {
      position.x * view.values[0] + position.y * view.values[3] + position.z * view.values[6] + view.values[9],
      position.x * view.values[1] + position.y * view.values[4] + position.z * view.values[7] + view.values[10],
      position.x * view.values[2] + position.y * view.values[5] + position.z * view.values[8] + view.values[11]};
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;

  const float vx = viewPosition.x + this->viewOffsetX;
  const float vy = viewPosition.y + this->viewOffsetY;
  const float vz = viewPosition.z + this->viewOffsetZ;

  const vector3d world = {vy * inverse.values[3] + vx * inverse.values[0] + vz * inverse.values[6] + inverse.values[9],
                          vy * inverse.values[4] + vx * inverse.values[1] + vz * inverse.values[7] + inverse.values[10],
                          vy * inverse.values[5] + vx * inverse.values[2] + vz * inverse.values[8] + inverse.values[11]};
  emitter->position = world;
  emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x0070EB10
// FUNCTION: fn_07176
void CCurseOfCubeEffect::Restart() {
  this->Close();
  this->SpawnShock();
  this->spawnPhase = 3;
}

// OFFSET: 0x0070EB30
// FUNCTION: fn_07177
void CCurseOfCubeEffect::Open() {
  this->retained = 1;
  this->SpawnStart();
  if (!this->emitters.empty()) {
    this->spawnPhase = 1;
  }
}

// OFFSET: 0x0070EB60
// FUNCTION: fn_07178
bool CCurseOfCubeEffect::IsAlive() {
  if (!this->ActorExists() || this->emitters.empty()) {
    return false;
  }

  return true;
}

// OFFSET: 0x0070F080
// FUNCTION: fn_07180
void CCurseOfCubeEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    (*it)->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x0070F0D0
// FUNCTION: fn_07181
CWarningPlaneEffect::CWarningPlaneEffect() : CEffect(EF_WARNING_PLANE), fadingIn(0), expireTime(0) {
}

// OFFSET: 0x0070F160
// FUNCTION: fn_46301
CWarningPlaneEffect::~CWarningPlaneEffect() {
}

// OFFSET: 0x0070F240
// FUNCTION: fn_07183
void CWarningPlaneEffect::AddPlane(vector3d position) {
  CParticle* particle = CreateParticle(&this->positionVector, 5);
  if (particle) {
    particle->SetTexture("warning_plane.tga");
    SetIndices(particle, this->id, 1, 0, 0);
    particle->scale = 2.5f;
    particle->alpha = 150;
    particle->SetColor(255, 0, 0);
    particle->position = position;
    particle->InitParticleQuad(particle->vertices);
    this->emitters.push_back(particle);
  }
}

// OFFSET: 0x0070F350
// FUNCTION: fn_07185
void CWarningPlaneEffect::Open() {
}

// OFFSET: 0x0070F360
// FUNCTION: fn_07186
bool CWarningPlaneEffect::IsAlive() {
  if (this->expireTime != 0 && this->expireTime < timeGetTime()) {
    return false;
  }

  return this->ActorExists();
}

// OFFSET: 0x0070FC60
// FUNCTION: fn_07194
bool CCylinderEffect::IsAlive() {
  return this->startTime + this->effectLifetime >= timeGetTime();
}

// OFFSET: 0x0070F720
// FUNCTION: fn_07189
CCylinderEffect::CCylinderEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x0070F7A0
// FUNCTION: fn_51209
CCylinderEffect::~CCylinderEffect() {
}

// OFFSET: 0x0070FB50
// FUNCTION: fn_07193
void CCylinderEffect::Open() {
  this->startTime = timeGetTime();
  this->SpawnParticles();
}

// OFFSET: 0x0070FA10
// FUNCTION: fn_49211
void CCylinderEffect::SpawnParticles() {
  for (long long i = 0; i < 21; ++i) {
    CParticle* particle = CreateParticle(&this->positionVector, 5);
    CParticle* created = particle;
    if (!particle) {
      continue;
    }

    particle->effectId = this->id;
    particle->columnIndex = static_cast<int>(i);
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->InitParticleQuad(particle->vertices);
    particle->angle = 0;
    if (this->id == EF_NIFLHEIM_CAST_CYLINDER) {
      particle->SetTexture("effect\\nipelheim\\nipelheim_cast\\nip_cast.tga");
      particle->scale = 4.5f;
      particle->phaseParameter = 70;
      particle->animationParameter = 25.0f;
      particle->speedParameter = 0.052359872f;
      particle->sourceBlend = 5;
      particle->destinationBlend = 6;
    }
    this->emitters.push_back(created);
  }
}

// OFFSET: 0x0070F390
// FUNCTION: fn_07187
void CWarningPlaneEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CParticle* particle = *it;
    this->ProcessEmitter(particle);
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x0070F510
// FUNCTION: fn_48673
__forceinline void CWarningPlaneEffect::ProcessEmitter(CParticle* particle) {
  {
    if (this->expireTime != 0 && particle) {
      matrix rotation;
      std::memcpy(rotation.values, g_identityMatrix, sizeof(rotation.values));
      rotation.MakeXRotation(1.570796f);
      rotation.AppendYRotation(g_modeMgr.GetGameMode()->camera->camera.yaw / -180.0f * 3.141592f);

      matrix scale;
      std::memcpy(scale.values, g_identityMatrix, sizeof(scale.values));
      scale.SetScale(particle->scale, particle->scale, 1.0f);

      matrix transform;
      transform.Compose(scale, rotation);
      particle->transform = transform;

      int alpha = particle->alpha;
      if (this->fadingIn == 1) {
        alpha += 2;
        if (alpha >= 250) {
          this->fadingIn = 0;
        }
      } else {
        alpha -= 2;
        if (alpha <= 50) {
          this->fadingIn = 1;
        }
      }
      particle->alpha = alpha;
    }
  }
}

// OFFSET: 0x0070F670
// FUNCTION: fn_07188
void CWarningPlaneEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x0070F6D0
// FUNCTION: fn_49203
void CWarningPlaneEffect::RenderEmitter(CParticle* particle) {
  if (this->expireTime != 0 && particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x0070FFA0
// FUNCTION: fn_07196
void CCylinderEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderParticle(*it);
  }
}

// OFFSET: 0x00710050
// FUNCTION: fn_46303
__forceinline void CCylinderEffect::RenderParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int texPart = particle->columnIndex;
  ParticleQuad quad;
  quad.billboard = false;
  quad.unused = false;
  quad.depth = true;
  quad.top = 0.0f;
  quad.bottom = 1.0f;
  quad.left = static_cast<float>(texPart / 21.0);
  quad.right = static_cast<float>((texPart + 1) / 21.0);
  particle->Render(quad);
}

// OFFSET: 0x007100D0
// FUNCTION: fn_07197
CDancingKnifeEffect::CDancingKnifeEffect() : CEffect(EF_DANCING_KNIFE) {
}

// OFFSET: 0x00710170
// FUNCTION: fn_46311
CDancingKnifeEffect::~CDancingKnifeEffect() {
}

// OFFSET: 0x00710830
// FUNCTION: fn_07203
bool CDancingKnifeEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00710A20
// FUNCTION: fn_07205
void CDancingKnifeEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }

  for (auto it = this->secondStrikeEmitters.begin(); it != this->secondStrikeEmitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x00710AB0
// FUNCTION: fn_48441
__forceinline void CDancingKnifeEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00710AE0
// FUNCTION: fn_07206
CEternalSlashAttackEffect::CEternalSlashAttackEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00710B60
// FUNCTION: fn_46312
CEternalSlashAttackEffect::~CEternalSlashAttackEffect() {
}

// OFFSET: 0x00710C80
// FUNCTION: fn_07209
void CEternalSlashAttackEffect::Open() {
  CEZ2STRParticle* bottom =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  if (bottom) {
    bottom->Load(std::string("eternal_slash\\eternal_slash_bottom\\eternal_slash_bottom.str"));
    bottom->offset.x = 0.0f;
    bottom->offset.y = -13.0f;
    bottom->offset.z = 0.0f;
    this->emitters.push_back(bottom);
  }

  CEZ2STRParticle* slash =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (slash) {
    slash->Load(std::string("eternal_slash\\eternal_slash\\eternal_slash.str"));
    slash->offset.x = 0.0f;
    slash->offset.y = -13.0f;
    slash->offset.z = 0.0f;
    this->emitters.push_back(slash);
  }
}

// OFFSET: 0x00710F50
// FUNCTION: fn_07210
bool CEternalSlashAttackEffect::IsAlive() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CEZ2STRParticle* emitter = *it;
    if (emitter && IsEmitterAlive(emitter) == true) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00710FB0
// FUNCTION: fn_07211
void CEternalSlashAttackEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CEZ2STRParticle* emitter = *it;
    if (!emitter) {
      continue;
    }

    this->ProcessEmitter(emitter);
  }
}

// OFFSET: 0x00711030
// FUNCTION: fn_48442
__forceinline void CEternalSlashAttackEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    const vector3d& offset = emitter->offset;
    emitter->position = Add(offset, this->positionVector);
    emitter->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x007110A0
// FUNCTION: fn_07212
void CEternalSlashAttackEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x007110F0
// FUNCTION: fn_48443
__forceinline void CEternalSlashAttackEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00711120
// FUNCTION: fn_07213
CEternalSlashCountEffect::CEternalSlashCountEffect() : CEffect(EF_ETERNAL_SLASH_COUNT), emitter(nullptr) {
}

// OFFSET: 0x00711190
// FUNCTION: fn_46313
CEternalSlashCountEffect::~CEternalSlashCountEffect() {
}

// OFFSET: 0x00711280
// FUNCTION: fn_07216
void CEternalSlashCountEffect::Open() {
  if (static_cast<unsigned int>(this->effectLevel) - 1 > 4) {
    return;
  }

  CEZ2STRParticle* particle =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (!particle) {
    return;
  }

  particle->Load(FormatOwnedString("eternal_slash\\eternal_slash_count\\eternal_slash_count_%02d.str", this->effectLevel));
  particle->offsetX = 0.0f;
  particle->offsetY = -25.0f;
  particle->offsetZ = 0.0f;
  this->emitter = particle;
}

// OFFSET: 0x00711340
// FUNCTION: fn_07217
bool CEternalSlashCountEffect::IsAlive() {
  CEZ2STRParticle* emitter = this->emitter;
  if (emitter) {
    if (0.0f == emitter->life) {
      return true;
    }

    return static_cast<float>(emitter->elapsedFrames) < emitter->life * 60.0f;
  }

  return false;
}

// OFFSET: 0x00711380
// FUNCTION: fn_07218
void CEternalSlashCountEffect::OnProcess() {
  if (!this->emitter) {
    return;
  }

  CEZ2STRParticle* emitter = this->emitter;
  const vector3d& position = EmitterPosition(emitter->offset, this->positionVector);
  emitter->position = position;
  this->emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x007113F0
// FUNCTION: fn_07219
void CEternalSlashCountEffect::Render() {
  if (this->emitter) {
    this->emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00711420
// FUNCTION: fn_07220
CFallenAngelEffect::CFallenAngelEffect() : CEffect(EF_FALLEN_ANGEL), emitter(nullptr), startX(0), startY(0), startZ(0) {
}

// OFFSET: 0x007114B0
// FUNCTION: fn_51210
CFallenAngelEffect::~CFallenAngelEffect() {
}

// OFFSET: 0x00711580
// FUNCTION: fn_07223
void CFallenAngelEffect::Open() {
  if (!this->emitter) {
    this->emitter = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    this->emitter->Open("RL_fallen_angel\\Penne.str");
  } else {
    this->emitter->Restart();
  }

  this->emitter->InitParticleQuad(this->emitter->vertices);
  this->startX = this->position[0];
  this->startY = this->position[1];
  this->startZ = this->position[2];
}

// OFFSET: 0x00711690
// FUNCTION: fn_07224
bool CFallenAngelEffect::IsAlive() {
  if (0.0f == this->emitter->life) {
    return true;
  }

  return static_cast<float>(this->emitter->elapsedFrames) < this->emitter->life * 60.0f;
}

// OFFSET: 0x007116D0
// FUNCTION: fn_07225
void CFallenAngelEffect::OnProcess() {
  const vector3d start = this->emitter->position;
  const float dx = this->startX - this->position[0];
  const float dz = this->startZ - this->position[2];
  const float speed = 1.0f / SquareRoot(dx * dx + 0.0f + dz * dz);

  CEZ2STRParticle* emitter = this->emitter;
  emitter->position = vector3d{start.x + dx * speed * 0.09f, start.y + speed * 0.0f, start.z + dz * speed * 0.09f};

  this->ProcessEmitter(emitter);
  this->emitter->elapsedFrames++;
}

// OFFSET: 0x007117C0
// FUNCTION: fn_48444
__forceinline void CFallenAngelEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  emitter->Process(0.0f, -80.0f, 0.0f);
}

// OFFSET: 0x007117F0
// FUNCTION: fn_07226
void CFallenAngelEffect::Render() {
  this->RenderEmitter(this->emitter);
}

// OFFSET: 0x00711820
// FUNCTION: fn_48445
__forceinline void CFallenAngelEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00711850
// FUNCTION: fn_07227
void CFallenAngelEffect::SetPosition(vector3d position) {
  vector3d target = position;
  target.y += (g_cameraDistance - 230.0f) * 0.0625f + 10.0f;

  CEZ2STRParticle* emitter = this->emitter;
  this->position[0] = target.x;
  this->position[1] = target.y;
  this->position[2] = target.z;
  emitter->position = target;
}

// OFFSET: 0x007118C0
// FUNCTION: fn_07228
CFloralFlareRoad::CFloralFlareRoad() : CEffect(EF_FLORAL_FLARE_ROAD) {
}

// OFFSET: 0x00711940
// FUNCTION: fn_51211
CFloralFlareRoad::~CFloralFlareRoad() {
}

// OFFSET: 0x00711A70
// FUNCTION: fn_07231
void CFloralFlareRoad::Open() {
  this->emitter = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  this->emitter->Load(std::string("froral_flareroad\\froral_flareroad_bottom\\froral_flareroad_bottom.str"));

  for (int delay = 0; delay < 4500; delay += 300) {
    vector3d position = *&this->positionVector;
    const int distanceX = ClampedRandom(20);
    const int angleX = ClampedRandom(360);
    position.x = ClientSine(angleX) * static_cast<float>(distanceX) + position.x;
    const int distanceZ = ClampedRandom(20);
    const int angleZ = ClampedRandom(360);
    position.z = ClientCosine(angleZ) * static_cast<float>(distanceZ) + position.z;

    CEZ2STRParticle* flare = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
    CEZ2STRParticle* flareEmitter = flare;
    flare->Load(std::string("froral_flareroad\\froral_flareroad\\froral_flareroad.str"));
    flare->m_delay = delay;
    this->emitters.push_back(flareEmitter);
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\AG_ALL_BLOOM.wav", delay / 16, 0);
  }
}

// OFFSET: 0x00711DA0
// FUNCTION: fn_07232
bool CFloralFlareRoad::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00711DB0
// FUNCTION: fn_07233
void CFloralFlareRoad::OnProcess() {
  this->ProcessEmitter(this->emitter);

  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    CEZ2STRParticle* emitter = *it;
    if (IsEmitterAlive(emitter) == true) {
      this->ProcessEmitter(*it);
      ++it;
    } else {
      FreeParticle(emitter);
      it = this->emitters.erase(it);
    }
  }
}

// OFFSET: 0x00711EA0
// FUNCTION: fn_48446
__forceinline void CFloralFlareRoad::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->Process(0.0f, -80.0f, 0.0f);
  }
}

// OFFSET: 0x00711ED0
// FUNCTION: fn_07234
void CFloralFlareRoad::Render() {
  this->RenderEmitter(this->emitter);

  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x00711F50
// FUNCTION: fn_48447
__forceinline void CFloralFlareRoad::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00711F80
// FUNCTION: fn_07235
CFootprintEffect::CFootprintEffect() : CEffect(EF_FOOTPRINT), stepDistance(50.0), leftFoot(1), lastPosition({0.0f, 0.0f, 0.0f}), lastGroundHeight(-1000.0f) {
  this->lastPosition.x = this->position[0];
  this->lastPosition.y = this->position[1];
  this->lastPosition.z = this->position[2];
}

// OFFSET: 0x007121C0
// FUNCTION: fn_46319
CFootprintEffect::~CFootprintEffect() {
}

// OFFSET: 0x007123C0
// FUNCTION: fn_07238
bool CFootprintEffect::IsVisible() {
  EffectActor* actor = static_cast<EffectActor*>(FindRenderObject(this->actor));
  if (!actor || actor->render.isCharacter == 0) {
    return true;
  }

  if (g_serviceOptions.Get(TT_HIDE_FOOTPRINT_ON_OFF) && this->actor != g_session.m_aid) {
    return false;
  }

  return actor->EffectVisible();
}

// OFFSET: 0x00712410
// FUNCTION: fn_07239
void CFootprintEffect::Open() {
  char* leftFile = nullptr;
  char* rightFile = nullptr;
  g_session.m_hotkeyScript->Call("GetFootprintPngFile", "d>ss", this->instanceId, &leftFile, &rightFile);
  if (!leftFile || std::strlen(leftFile) == 0 || !rightFile || std::strlen(rightFile) == 0) {
    return;
  }

  this->textures = std::make_pair(leftFile, rightFile);

  double scale = 5.0;
  g_session.m_hotkeyScript->Call("GetFootprintPngScale", "d>l", this->instanceId, &scale);
  this->scaleParameter = static_cast<float>(scale);

  int alpha = 250;
  g_session.m_hotkeyScript->Call("GetFootprintPngAplha", "d>d", this->instanceId, &alpha);
  this->baseAlpha = alpha;

  int duration = 10;
  g_session.m_hotkeyScript->Call("GetFootprintPngDuration", "d>d", this->instanceId, &duration);
  this->effectLifetime = duration;

  g_session.m_hotkeyScript->Call("GetFootprintStride", "d>l", this->instanceId, &this->stepDistance);
  this->lastGroundHeight = 0.0f;
}

// OFFSET: 0x007127A0
// FUNCTION: fn_07240
bool CFootprintEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x007127B0
// FUNCTION: fn_07241
CParticle* CFootprintEffect::SpawnFootprint() {
  const std::string& texture = this->leftFoot ? this->textures.first : this->textures.second;
  if (texture.size() == 0) {
    return nullptr;
  }

  CParticle* particle = CreateParticle(&this->positionVector, 1);
  if (particle) {
    particle->alpha = this->baseAlpha;
    particle->life = static_cast<float>(this->effectLifetime);
    particle->speedParameter = static_cast<float>(this->baseAlpha) / static_cast<float>(this->effectLifetime * 60);
    particle->sourceBlend = 5;
    particle->destinationBlend = 6;
    particle->SetTexture(texture);
    RenderVertex* vertices = particle->vertices;
    particle->InitParticleQuad(vertices);

    const float angle =
      ScreenAngle(&this->lastPosition.x, &this->positionVector.x, g_modeMgr.GetGameMode()->camera->frame.view.values) + 90.0f;
    const float scale = this->scaleParameter;
    matrix world;
    world.SetScale(scale, scale, 0.0f);
    world.AppendXRotation(1.570796f);
    world.AppendYRotation((angle + g_modeMgr.GetGameMode()->camera->camera.yaw) / 180.0f * 3.141592f);
    world.AppendTranslate(&this->positionVector.x);

    for (int i = 0; i < 4; ++i) {
      vector3d point;
      point.x = vertices[i].x * world.values[0] + vertices[i].y * world.values[3] + 0.0f * world.values[6] + world.values[9];
      point.z = vertices[i].x * world.values[2] + vertices[i].y * world.values[5] + 0.0f * world.values[8] + world.values[11];
      CGameMode* mode = g_modeMgr.GetGameMode();
      point.y = mode->scene->terrain->PlaneHeight(point.x, point.z) - 2.0f;
      if (-1000.0f != this->lastGroundHeight && point.y - this->lastGroundHeight > 5.0f) {
        point.y = this->lastGroundHeight;
      }
      this->lastGroundHeight = point.y;
      vertices[i].x = point.x;
      vertices[i].y = point.y;
      vertices[i].z = point.z;
    }

    this->leftFoot = this->leftFoot == 0;
    this->lastPosition = this->positionVector;
  }
  return particle;
}

// OFFSET: 0x00712A90
// FUNCTION: fn_07242
void CFootprintEffect::OnProcess() {
  const vector3d delta = Subtract(this->positionVector, this->lastPosition);
  if (static_cast<double>(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) > this->stepDistance) {
    CParticle* emitter = this->SpawnFootprint();
    if (emitter) {
      this->emitters.emplace_back(emitter);
    }
  }

  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    CParticle* emitter = *it;
    CParticle* particle = emitter;
    if (IsEmitterAlive(emitter)) {
      particle->alpha = static_cast<int>(std::max(static_cast<float>(particle->alpha) - particle->speedParameter, 0.0f));
      ++particle->elapsedFrames;
      ++it;
    } else {
      FreeParticle(particle);
      it = this->emitters.erase(it);
    }
  }
}

// OFFSET: 0x00712C50
// FUNCTION: fn_07244
void CFootprintEffect::Render() {
  for (CParticle* emitter : this->emitters) {
    emitter->Render(true, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x00712CA0
// FUNCTION: fn_07245
CFootprintStrEffect::CFootprintStrEffect()
    : CEffect(EF_FOOTPRINT_STR), bottomScale(1.0), topScale(1.0), topHeight(0.0), stepDistance(50.0), footGap(2.0),
      adjustAngle(0), leftFoot(1), lastPosition({0.0f, 0.0f, 0.0f}) {
}

// OFFSET: 0x00712E30
// FUNCTION: fn_51212
CFootprintStrEffect::~CFootprintStrEffect() {
  this->retained = 1;
  this->lastPosition = this->positionVector;
}

// OFFSET: 0x007130E0
// FUNCTION: fn_07247
void CFootprintStrEffect::Close() {
  for (CEZ2STRParticle* emitter : this->emitters) {
    FreeParticle(emitter);
  }
  this->emitters.clear();

  for (CEZ2STRParticle* emitter : this->topEmitters) {
    FreeParticle(emitter);
  }
  this->topEmitters.clear();
}

// OFFSET: 0x007131B0
// FUNCTION: fn_48802
vector3d CFootprintStrEffect::GetFootPosition() {
  vector3d direction = Subtract(this->positionVector, this->lastPosition);
  direction.y = 0.0f;
  direction *= 1.0f / SquareRoot(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);

  matrix rotation;
  rotation.MakeYRotation(1.570796f);
  TransformPoint(direction, rotation, direction);

  vector3d point;
  point = Translated(Scaled(direction, static_cast<float>(this->footGap)) * static_cast<float>(this->leftFoot ? 1 : -1), this->positionVector);
  point.y = g_modeMgr.GetGameMode()->scene->terrain->Height(point.x, point.z);
  return point;
}

// OFFSET: 0x00713370
// FUNCTION: fn_07248
bool CFootprintStrEffect::IsVisible() {
  EffectActor* actor = static_cast<EffectActor*>(FindRenderObject(this->actor));
  if (!actor || actor->render.isCharacter == 0) {
    return true;
  }

  if (g_serviceOptions.Get(TT_HIDE_FOOTPRINT_ON_OFF) && this->actor != g_session.m_aid) {
    return false;
  }

  return actor->EffectVisible();
}

// OFFSET: 0x007133C0
// FUNCTION: fn_07249
void CFootprintStrEffect::Open() {
  char* leftFile = nullptr;
  char* rightFile = nullptr;
  g_session.m_hotkeyScript->Call("GetFootprintStrFileBottom", "d>ss", this->instanceId, &leftFile, &rightFile);
  if (!IsNullOrEmpty(leftFile) && !IsNullOrEmpty(rightFile)) {
    this->bottomFiles = std::make_pair(leftFile, rightFile);
  }

  g_session.m_hotkeyScript->Call("GetFootprintStrFileTop", "d>ss", this->instanceId, &leftFile, &rightFile);
  if (!IsNullOrEmpty(leftFile) && !IsNullOrEmpty(rightFile)) {
    this->topFiles = std::make_pair(leftFile, rightFile);
  }

  if (this->bottomFiles.first.size() == 0 && this->bottomFiles.second.size() == 0 && this->topFiles.first.size() == 0 &&
      this->topFiles.second.size() == 0) {
    return;
  }

  g_session.m_hotkeyScript->Call("GetFootprintStrScale", "d>ll", this->instanceId, &this->bottomScale, &this->topScale);
  g_session.m_hotkeyScript->Call("GetFootprintStrTopHeight", "d>l", this->instanceId, &this->topHeight);
  g_session.m_hotkeyScript->Call("GetFootprintStride", "d>l", this->instanceId, &this->stepDistance);
  g_session.m_hotkeyScript->Call("GetFootprintStrGap", "d>l", this->instanceId, &this->footGap);
  g_session.m_hotkeyScript->Call("IsFootprintStrAdjustAngle", "d>b", this->instanceId, &this->adjustAngle);
}

// OFFSET: 0x00713830
// FUNCTION: fn_07250
bool CFootprintStrEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00713840
// FUNCTION: fn_48804
CEZ2STRParticle* CFootprintStrEffect::CreateBottomEmitter(vector3d position) {
  const std::string& file = this->leftFoot ? this->bottomFiles.first : this->bottomFiles.second;
  if (file.size() != 0) {
    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
    if (particle) {
      const float angle =
        this->adjustAngle ? ScreenAngle(&this->lastPosition.x, &position.x, g_modeMgr.GetGameMode()->camera->frame.view.values) + g_cameraYawOffset : 0.0f;
      particle->Open(file);
      particle->m_scale = static_cast<float>(this->bottomScale);
      particle->m_angle = angle;
      return particle;
    }
  }
  return nullptr;
}

// OFFSET: 0x00713960
// FUNCTION: fn_07251
void CFootprintStrEffect::SpawnFootprint() {
  const vector3d point = this->GetFootPosition();
  CEZ2STRParticle* bottom = this->CreateBottomEmitter(point);
  if (bottom) {
    this->emitters.push_back(std::move(bottom));
  }

  CEZ2STRParticle* top = this->CreateTopEmitter(point);
  if (top) {
    this->topEmitters.push_back(std::move(top));
  }

  this->leftFoot = this->leftFoot == 0;
  this->lastPosition = this->positionVector;
}

// OFFSET: 0x00713CF0
// FUNCTION: fn_48806
CEZ2STRParticle* CFootprintStrEffect::CreateTopEmitter(vector3d position) {
  const std::string& file = this->leftFoot ? this->topFiles.first : this->topFiles.second;
  if (file.size() != 0) {
    const float height = static_cast<float>(-this->topHeight);
    vector3d spawn;
    spawn = Add(position, vector3d{0.0f, height, 0.0f});
    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&spawn, 5));
    if (particle) {
      particle->Open(file);
      particle->m_scale = static_cast<float>(this->topScale);
      particle->depthOffset = 0.000035f;
      return particle;
    }
  }
  return nullptr;
}

// OFFSET: 0x00713E00
// FUNCTION: fn_07252
void CFootprintStrEffect::OnProcess() {
  const float dx = this->position[0] - this->lastPosition.x;
  const float dy = this->position[1] - this->lastPosition.y;
  const float dz = this->position[2] - this->lastPosition.z;
  float distance = dx * dx;
  distance += dy * dy;
  distance += dz * dz;
  if (static_cast<double>(distance) > this->stepDistance) {
    this->SpawnFootprint();
  }

  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    if (this->ProcessEmitter(*it)) {
      ++it;
    } else {
      it = this->emitters.erase(it);
    }
  }

  for (auto it = this->topEmitters.begin(); it != this->topEmitters.end();) {
    if (this->ProcessEmitter(*it)) {
      ++it;
    } else {
      it = this->topEmitters.erase(it);
    }
  }
}

// OFFSET: 0x00713F30
// FUNCTION: fn_48461
__forceinline bool CFootprintStrEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter->Process(0.0f, 0.0f, 0.0f)) {
    return true;
  }
  FreeParticle(emitter);
  return false;
}

// OFFSET: 0x00713F70
// FUNCTION: fn_07253
void CFootprintStrEffect::Render() {
  for (CEZ2STRParticle* emitter : this->emitters) {
    emitter->DrawGround(g_modeMgr.GetGameMode()->camera->frame.view);
  }

  for (CEZ2STRParticle* emitter : this->topEmitters) {
    emitter->DrawBillboards(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00714250
// FUNCTION: fn_07259
CFromTheAbyssEffect::CFromTheAbyssEffect() : CEffect(EF_NONE), maxLevel(5), level(0) {
  this->waves[0] = AbyssWave(0.8f, vector3d{-4.8f, -9.1f, 0.0f});
  this->waves[1] = AbyssWave(0.6f, vector3d{-3.4f, -12.8f, 0.0f});
  this->waves[2] = AbyssWave(0.5f, vector3d{-0.7f, -14.0f, 0.0f});
  this->waves[3] = AbyssWave(0.7f, vector3d{2.7f, -14.0f, 0.0f});
  this->waves[4] = AbyssWave(0.4f, vector3d{4.3f, -10.0f, 0.0f});
}

// OFFSET: 0x00714C40
// FUNCTION: fn_51213
CFromTheAbyssEffect::~CFromTheAbyssEffect() {
}

// OFFSET: 0x00715160
// FUNCTION: fn_07265
void CFromTheAbyssEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    if (it->second.emitter) {
      FreeParticle(it->second.emitter);
    }
  }
  this->particles.clear();
}

// OFFSET: 0x00715400
// FUNCTION: fn_07266
void CFromTheAbyssEffect::Open() {
  this->retained = 1;
}

// OFFSET: 0x00715410
// FUNCTION: fn_07267
bool CFromTheAbyssEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00715420
// FUNCTION: fn_07268
void CFromTheAbyssEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->UpdateParticle(*it);
  }
}

// OFFSET: 0x007154A0
// FUNCTION: fn_07269
void CFromTheAbyssEffect::UpdateParticle(std::pair<long long, AbyssParticle> particle) {
  const long long id = particle.first;
  CEZ2STRParticle* emitter = particle.second.emitter;
  if (!emitter) {
    return;
  }

  switch (particle.second.kind) {
  case ABYSS_PARTICLE_CREATE:
    if (IsEmitterAlive(emitter) != true) {
      const double scale = emitter->m_scale;
      const vector3d offset = emitter->offset;
      FreeParticle(emitter);
      CEZ2STRParticle* dying =
          static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
      if (dying) {
        dying->Load("from_the_abyss\\from_the_abyss_shadowball\\from_the_abyss_shadowball.str");
        dying->m_loop = 1;
        dying->m_scale = static_cast<float>(scale);
        dying->offset = offset;
      }

      AbyssParticle entry;
      entry.kind = ABYSS_PARTICLE_LOOP;
      entry.emitter = dying;
      this->particles[id] = entry;
      return;
    }
    this->ProcessEmitter(emitter);
    break;
  case ABYSS_PARTICLE_LOOP:
    this->ProcessEmitter(emitter);
    break;
  case ABYSS_PARTICLE_DIE:
    if (IsEmitterAlive(emitter) != true) {
      FreeParticle(emitter);
      AbyssParticle& entry = this->particles[id];
      entry.kind = ABYSS_PARTICLE_INACTIVE;
      entry.emitter = nullptr;
      return;
    }
    this->ProcessEmitter(emitter);
    break;
  }
}

// OFFSET: 0x00715D30
// FUNCTION: fn_48869
__forceinline void CFromTheAbyssEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (!emitter) {
    return;
  }

  const vector3d origin = this->positionVector;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  vector3d viewPosition = Transformed(view, origin);
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  viewPosition += emitter->offset;
  vector3d& position = emitter->position;
  position = Transformed(inverse, viewPosition);
  emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x00715C80
// FUNCTION: fn_07270
void CFromTheAbyssEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderEmitter(it->second.emitter);
  }
}

// OFFSET: 0x00715D00
// FUNCTION: fn_48462
__forceinline void CFromTheAbyssEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00714F70
// FUNCTION: fn_48676
void CFromTheAbyssEffect::CreateBall(long long index) {
  auto it = this->particles.find(index);
  if (it != this->particles.end() && it->second.emitter) {
    FreeParticle(it->second.emitter);
  }

  CEZ2STRParticle* emitter =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (emitter) {
    emitter->Load("from_the_abyss\\from_the_abyss_shadowball_create\\from_the_abyss_shadowball_create.str");
    [&]() {
      emitter->m_scale = this->waves[index].scale;
      emitter->offset = this->waves[index].offset;
    }();
    AbyssParticle& entry = particles[index];
    entry.kind = ABYSS_PARTICLE_CREATE;
    entry.emitter = emitter;
  }
}

// OFFSET: 0x00715210
// FUNCTION: fn_48677
__forceinline void CFromTheAbyssEffect::KillBall(long long index) {
  auto& particles = this->particles;
  auto it = particles.find(index);
  if (it != this->particles.end() && it->second.emitter) {
    CEZ2STRParticle* previous = it->second.emitter;
    const double scale = previous->m_scale;
    const vector3d offset = previous->offset;
    FreeParticle(previous);
    CEZ2STRParticle* emitter =
        static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (emitter) {
      emitter->Load("from_the_abyss\\from_the_abyss_shadowball_die\\from_the_abyss_shadowball_die.str");
      emitter->m_scale = static_cast<float>(scale);
      emitter->offset.x = offset.x;
      emitter->offset.y = offset.y;
      emitter->offset.z = offset.z;
    }

    AbyssParticle& entry = particles[index];
    entry.kind = ABYSS_PARTICLE_DIE;
    entry.emitter = emitter;
  }
}

// OFFSET: 0x00715F30
// FUNCTION: fn_07271
void CFromTheAbyssEffect::SetLevel(long long level) {
  if (level < 0 || this->maxLevel < level) {
    return;
  }

  if (level > this->level) {
    for (long long i = this->level; i < level; ++i) {
      this->CreateBall(i);
    }
  } else if (level < this->level) {
    for (long long i = this->level - 1; i > level - 1; --i) {
      this->KillBall(i);
    }
  }

  this->level = level;
}

// OFFSET: 0x00716800
// FUNCTION: fn_07274
CFullScreenEffect::CFullScreenEffect() : CEffect(EF_NONE), loaded(1) {
}

// OFFSET: 0x00716880
// FUNCTION: fn_51214
CFullScreenEffect::~CFullScreenEffect() {
}

// OFFSET: 0x007169A0
// FUNCTION: fn_07277
void CFullScreenEffect::Open() {
  std::string texture;
  if (this->id == EF_FROSTBITE_SCREEN) {
    texture.assign("effect\\state_effect\\frostbite\\frostbite_screen\\frostbite_screen.tga", 67);
    this->retained = 1;
    for (long long i = 0; i < 4; ++i) {
      CParticle* particle = CreateParticle(&this->positionVector, 0x201);
      if (!particle) {
        this->loaded = 0;
        return;
      }

      particle->effectId = this->id;
      particle->columnIndex = static_cast<int>(i);
      particle->rowIndex = 0;
      particle->groupIndex = 1;
      particle->SetTexture(texture.c_str());
      particle->sourceBlend = 5;
      particle->destinationBlend = 6;
      particle->alpha = 0xFF;
      this->particles.push_back(particle);
    }
  } else {
    this->loaded = 0;
  }
}

// OFFSET: 0x00716BD0
// FUNCTION: fn_07278
bool CFullScreenEffect::IsAlive() {
  if (this->loaded == 1 && this->ActorExists()) {
    return true;
  }

  return false;
}

// OFFSET: 0x00716BF0
// FUNCTION: fn_07279
void CFullScreenEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    if (!particle) {
      continue;
    }

    RenderPrimitive& primitive = particle->primitive;
    primitive.texture = particle->texture;
    const float left = g_textureOffsetX / primitive.texture->TextureWidth();
    const float right = (primitive.texture->Width() + g_textureOffsetX) / primitive.texture->TextureWidth();
    const float top = g_textureOffsetY / primitive.texture->TextureHeight();
    const float bottom = (primitive.texture->Height() + g_textureOffsetY) / primitive.texture->TextureHeight();
    const std::uint32_t color = ((particle->alpha << 8 | particle->red) << 8 | particle->green) << 8 | particle->blue;

    RenderVertex* vertices = primitive.quad;
    switch (particle->columnIndex) {
    case FULL_SCREEN_EFFECT_TOP_LEFT:
      SetScreenVertex(vertices[0], 0.0f, 0.0f, color, right, top);
      SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.centerX), 0.0f, color, left, top);
      SetScreenVertex(vertices[2], 0.0f, static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
      SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
      break;
    case FULL_SCREEN_EFFECT_TOP_RIGHT:
      SetScreenVertex(vertices[0], static_cast<float>(g_renderer->viewport.centerX), 0.0f, color, left, top);
      SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.width), 0.0f, color, right, top);
      SetScreenVertex(vertices[2], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
      SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.width), static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
      break;
    case FULL_SCREEN_EFFECT_BOTTOM_LEFT:
      SetScreenVertex(vertices[0], 0.0f, static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
      SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
      SetScreenVertex(vertices[2], 0.0f, static_cast<float>(g_renderer->viewport.height), color, right, top);
      SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.height), color, left, top);
      break;
    case FULL_SCREEN_EFFECT_BOTTOM_RIGHT:
      SetScreenVertex(vertices[0], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
      SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.width), static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
      SetScreenVertex(vertices[2], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.height), color, left, top);
      SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.width), static_cast<float>(g_renderer->viewport.height), color, right, top);
      break;
    }

    primitive.sourceBlend = particle->sourceBlend;
    primitive.destinationBlend = particle->destinationBlend;
    g_renderer->Submit(&primitive, particle->flags);
  }
}

// OFFSET: 0x00717180
// FUNCTION: fn_48460
void CFullScreenEffect::RenderParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  RenderPrimitive& primitive = particle->primitive;
  primitive.texture = particle->texture;
  const float left = g_textureOffsetX / primitive.texture->TextureWidth();
  const float right = (primitive.texture->Width() + g_textureOffsetX) / primitive.texture->TextureWidth();
  const float top = g_textureOffsetY / primitive.texture->TextureHeight();
  const float bottom = (primitive.texture->Height() + g_textureOffsetY) / primitive.texture->TextureHeight();
  const std::uint32_t color = ((particle->alpha << 8 | particle->red) << 8 | particle->green) << 8 | particle->blue;

  RenderVertex* vertices = primitive.quad;
  switch (particle->columnIndex) {
  case FULL_SCREEN_EFFECT_TOP_LEFT:
    SetScreenVertex(vertices[0], 0.0f, 0.0f, color, right, top);
    SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.centerX), 0.0f, color, left, top);
    SetScreenVertex(vertices[2], 0.0f, static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
    SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
    break;
  case FULL_SCREEN_EFFECT_TOP_RIGHT:
    SetScreenVertex(vertices[0], static_cast<float>(g_renderer->viewport.centerX), 0.0f, color, left, top);
    SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.width), 0.0f, color, right, top);
    SetScreenVertex(vertices[2], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
    SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.width), static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
    break;
  case FULL_SCREEN_EFFECT_BOTTOM_LEFT:
    SetScreenVertex(vertices[0], 0.0f, static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
    SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
    SetScreenVertex(vertices[2], 0.0f, static_cast<float>(g_renderer->viewport.height), color, right, top);
    SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.height), color, left, top);
    break;
  case FULL_SCREEN_EFFECT_BOTTOM_RIGHT:
    SetScreenVertex(vertices[0], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.centerY), color, left, bottom);
    SetScreenVertex(vertices[1], static_cast<float>(g_renderer->viewport.width), static_cast<float>(g_renderer->viewport.centerY), color, right, bottom);
    SetScreenVertex(vertices[2], static_cast<float>(g_renderer->viewport.centerX), static_cast<float>(g_renderer->viewport.height), color, left, top);
    SetScreenVertex(vertices[3], static_cast<float>(g_renderer->viewport.width), static_cast<float>(g_renderer->viewport.height), color, right, top);
    break;
  }

  primitive.sourceBlend = particle->sourceBlend;
  primitive.destinationBlend = particle->destinationBlend;
  g_renderer->Submit(&primitive, particle->flags);
}

// OFFSET: 0x007176E0
// FUNCTION: fn_07280
CGaleStorm::CGaleStorm() : CEffect(EF_GALE_STORM), countLow(5), countHigh(0) {
}

// OFFSET: 0x00717770
// FUNCTION: fn_51222
CGaleStorm::~CGaleStorm() {
}

// OFFSET: 0x00717DE0
// FUNCTION: fn_07285
void CGaleStorm::Open() {
  long long table[10] = {5, 5, 5, 5, 7, 7, 7, 9, 9, 11};

  unsigned int index = this->effectLevel;
  if (index > 10) {
    index = 10;
  }

  this->count = table[index - 1];
}

// OFFSET: 0x00717EB0
// FUNCTION: fn_07286
bool CGaleStorm::IsAlive() {
  if (this->frame > this->effectLifetime && this->emitters.empty()) {
    return false;
  }

  return this->ActorExists();
}

// OFFSET: 0x00718040
// FUNCTION: fn_07288
void CGaleStorm::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x00718090
// FUNCTION: fn_48449
__forceinline void CGaleStorm::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x007183F0
// FUNCTION: fn_07292
void CGravityControlEffect::Render() {
  if (!this->target) {
    return;
  }

  this->target
      ->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
}

// OFFSET: 0x007184D0
// FUNCTION: fn_07294
CHawkVumerangEffect::CHawkVumerangEffect()
    : CEffect(EF_HAWK_BOOMERANG),
      countLow(10),
      countHigh(0),
      angularRange(6.283184051513672),
      orbitOffset({0.0f, -17.0f, 0.0f}),
      targetPosition({0.0f, 0.0f, 0.0f}),
      originPosition({0.0f, 0.0f, 0.0f}),
      orbitCenter({0.0f, 0.0f, 0.0f}) {
}

// OFFSET: 0x00718620
// FUNCTION: fn_07295
CHawkVumerangEffect::~CHawkVumerangEffect() {
}

// OFFSET: 0x007187F0
// FUNCTION: fn_07297
void CHawkVumerangEffect::Close() {
  for (auto it = this->finishedEmitters.begin(); it != this->finishedEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->finishedEmitters.clear();
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x00718B90
// FUNCTION: fn_07299
bool CHawkVumerangEffect::IsAlive() {
  return this->emitters.size() != 0;
}

// OFFSET: 0x00718BA0
// FUNCTION: fn_07300
void CHawkVumerangEffect::OnProcess() {
  if (this->emitters.size() == 0) {
    return;
  }

  CEZ2STRParticle* particle = this->emitters.back();
  this->emitters.pop_back();

  const DWORD elapsed = timeGetTime() - this->startTime;
  double angle = static_cast<double>(elapsed) / static_cast<double>(this->effectLifetime * 2) * this->angularRange;
  if (angle < this->angularRange) {
    angle += this->startAngle;
    if (angle > 6.283184f) {
      angle -= 6.283184f;
    }

    particle->m_angle = 360.0f - static_cast<float>(angle) / 3.141592f * 180.0f;
    const float sine = static_cast<float>(ClientSin(static_cast<float>(angle)) * this->orbitRadius);
    const float cosine = static_cast<float>(ClientCos(static_cast<float>(angle)) * this->orbitRadius);
    const vector3d orbit = Add(this->orbitCenter, vector3d{cosine, 0.0f, sine});
    particle->position = Add(orbit, this->orbitOffset);
    this->emitters.push_front(particle);
  } else {
    this->finishedEmitters.push_back(particle);
  }

  long long index = this->count - this->emitters.size();
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it, ++index) {
    CEZ2STRParticle* current = *it;
    if (current) {
      const double alpha = g_projectionDepthNumerator - g_projectionDepthNumerator / static_cast<float>(this->count) * static_cast<float>(index);
      current->m_scale = static_cast<float>(alpha);
      current->m_alpha = static_cast<float>(alpha);
      this->ProcessEmitter(current);
    }
  }
}

// OFFSET: 0x00718E40
// FUNCTION: fn_49210
void CHawkVumerangEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x00718E70
// FUNCTION: fn_07301
void CHawkVumerangEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x00718EC0
// FUNCTION: fn_48463
__forceinline void CHawkVumerangEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00719030
// FUNCTION: fn_07303
CItemDropEffect::CItemDropEffect()
    : CEffect(EF_NONE), emitterCount(2), soundPath("wav\\effect\\") {
  this->position = vector3d{};
  this->emitters.reserve(this->emitterCount);
}

// OFFSET: 0x00719200
// FUNCTION: fn_51224
CItemDropEffect::~CItemDropEffect() {
}

// OFFSET: 0x00719320
// FUNCTION: fn_50872
void CItemDropEffect::UpdatePosition() {
  g_modeMgr.GetGameMode()->scene->GetItemByAID(this->actor);
  this->position.x = this->CEffect::position[0];
  this->position.y = this->CEffect::position[1];
  this->position.z = this->CEffect::position[2];
  for (std::size_t i = 0; i < this->emitters.size(); ++i) {
    CEZ2STRParticle* emitter = this->emitters[i];
    if (emitter) {
      emitter->position = this->position;
    }
  }
}

// OFFSET: 0x00719400
// FUNCTION: fn_07307
void CItemDropEffect::Open() {
  if (!g_modeMgr.GetGameMode()->scene) {
    return;
  }

  for (int i = 0; i < this->emitterCount; ++i) {
    CEZ2STRParticle* emitter = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->CEffect::positionVector, 5));
    if (!emitter) {
      return;
    }

    emitter->InitParticleQuad(emitter->vertices);
    this->emitters.push_back(emitter);
  }

  this->OpenEmitters();
  this->InitEvents();
  this->UpdatePosition();
}

// OFFSET: 0x00719520
// FUNCTION: fn_07308
void CItemDropEffect::InitEvents() {
  for (std::size_t i = 0; i < this->emitters.size(); ++i) {
    if (this->emitters[i]) {
      this->emitters[i]->m_loop = 1;
      this->emitters[i]->flags = 13;
    }
  }

  this->AddEvent(EFFECT_EVENT_SOUND, (this->soundPath + this->soundName).c_str(), 0, 0);
}

// OFFSET: 0x00719660
// FUNCTION: fn_07309
bool CItemDropEffect::IsAlive() {
  if (this->actor == 0) {
    return false;
  }

  if (!g_modeMgr.GetGameMode()->scene->GetItemByAID(this->actor)) {
    return false;
  }

  return true;
}

// OFFSET: 0x00719690
// FUNCTION: fn_07310
void CItemDropEffect::OpenEmitters() {
  switch (this->id) {
  case EF_DROPITEM_BLUE:
    this->emitters[0]->Open("new_dropitem\\dropitem_blue\\dropitem_blue\\dropitem_blue.str");
    this->emitters[1]->Open("new_dropitem\\dropitem_blue\\dropitem_blue_bottom\\dropitem_blue_bottom.str");
    this->soundName = "drop_blue.wav";
    break;
  case EF_DROPITEM_GREEN:
    this->emitters[0]->Open("new_dropitem\\dropitem_green\\dropitem_green\\dropitem_green.str");
    this->emitters[1]->Open("new_dropitem\\dropitem_green\\dropitem_green_bottom\\dropitem_green_bottom.str");
    this->soundName = "drop_green.wav";
    break;
  case EF_DROPITEM_RED:
    this->emitters[0]->Open("new_dropitem\\dropitem_red\\dropitem_red\\dropitem_red.str");
    this->emitters[1]->Open("new_dropitem\\dropitem_red\\dropitem_red_bottom\\dropitem_red_bottom.str");
    this->soundName = "drop_red.wav";
    break;
  case EF_DROPITEM_PURPLE:
    this->emitters[0]->Open("new_dropitem\\dropitem_purple\\dropitem_purple\\dropitem_purple.str");
    this->emitters[1]->Open("new_dropitem\\dropitem_purple\\dropitem_purple_bottom\\dropitem_purple_bottom.str");
    this->soundName = "drop_purple.wav";
    break;
  case EF_DROPITEM_YELLOW:
    this->emitters[0]->Open("new_dropitem\\dropitem_yellow\\dropitem_yellow\\dropitem_yellow.str");
    this->emitters[1]->Open("new_dropitem\\dropitem_yellow\\dropitem_yellow_bottom\\dropitem_yellow_bottom.str");
    this->soundName = "drop_yellow.wav";
    break;
  default:
    this->emitters[0]->Open("new_dropitem\\dropitem_pink\\dropitem_pink\\dropitem_pink.str");
    this->emitters[1]->Open("new_dropitem\\dropitem_pink\\dropitem_pink_bottom\\dropitem_pink_bottom.str");
    this->soundName = "drop_pink.wav";
    break;
  }
}

// OFFSET: 0x00719C30
// FUNCTION: fn_07311
void CItemDropEffect::OnProcess() {
  for (std::size_t i = 0; i < this->emitters.size(); ++i) {
    if (this->emitters[i]) {
      this->emitters[i]->Process(0.0f, 0.0f, 0.0f);
      this->emitters[i]->elapsedFrames++;
    }
  }
}

// OFFSET: 0x00719CA0
// FUNCTION: fn_07312
void CItemDropEffect::Render() {
  for (std::size_t i = 0; i < this->emitters.size(); ++i) {
    if (this->emitters[i]) {
      this->emitters[i]->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
    }
  }
}

// OFFSET: 0x00719D00
// FUNCTION: fn_49009
void CItemDropEffect::DebugDumpRenderInfo(CRenderObject* object) {
  CActRes* actionResource = object->GetActRes();
  CSprRes* spriteResource = object->GetSprite();

  for (int action = 0; action < static_cast<int>(actionResource->AnimationCount()); ++action) {
    int frameCount = static_cast<int>(actionResource->FrameCount(action));
    for (int frameIndex = 0; frameIndex < frameCount; ++frameIndex) {
      const ActionFrame& frame = actionResource->Frame(action, frameIndex);
      const int cellCount = static_cast<int>(frame.CellCount());
      for (int cellIndex = 0; cellIndex < cellCount; ++cellIndex) {
        std::string info;
        info += std::string(actionResource->GetName()) + " a:" + std::to_string(action) + ", mo:" + std::to_string(frameIndex) +
                ", clip:" + std::to_string(cellIndex) + "\n";
        OutputDebugStringA(info.c_str());

        const SpriteFrameCell& cell = frame.cells[cellIndex];
        std::string cellInfo;
        cellInfo += " x:" + std::to_string(cell.x) + ", y:" + std::to_string(cell.y) + ", zoomx:" + std::to_string(cell.scaleX) +
                    ", zoomy:" + std::to_string(cell.scaleY) + "\n";
        OutputDebugStringA(cellInfo.c_str());
      }
    }
  }

  int indexedCount = spriteResource->indexedCount;
  for (int index = 0; index < indexedCount; ++index) {
    std::vector<SpriteRleImage*> images = spriteResource->images[index];
    for (auto it = images.begin(); it != images.end(); ++it) {
      SpriteRleImage* image = *it;
      if (image != nullptr) {
        std::string imageInfo;
        imageInfo += " w:" + std::to_string(image->width) + ", h:" + std::to_string(image->height) +
                     ", halfw:" + std::to_string(image->doubleWidth) + ", halfh:" + std::to_string(image->doubleHeight) + "\n";
        OutputDebugStringA(imageInfo.c_str());
      }
    }
  }
}

// OFFSET: 0x0071B8C0
// FUNCTION: fn_07318
CJupitelThunderHit::CJupitelThunderHit() : CEffect(EF_NONE) {
  this->effectLifetime = 250;
}

// OFFSET: 0x0071B990
// FUNCTION: fn_51223
CJupitelThunderHit::~CJupitelThunderHit() {
}

// OFFSET: 0x0071BAB0
// FUNCTION: fn_07320
void CJupitelThunderHit::SpawnHit() {
  switch (this->id) {
  case EF_YUFITELHIT:
  case EF_THUNDER_PLAZMA_BLAST:
    this->textures.push_back("effect\\thunder_plazma_blast_a.bmp");
    this->textures.push_back("effect\\thunder_plazma_blast_b.bmp");
    this->textures.push_back("effect\\thunder_ball_d.bmp");
    this->textures.push_back("effect\\thunder_ball_e.bmp");
    this->textures.push_back("effect\\thunder_ball_f.bmp");
    break;
  case EF_YUFITEL2:
    this->textures.push_back("effect\\twirl_soft.bmp");
    this->textures.push_back("effect\\thunder_ball_b.bmp");
    this->textures.push_back("effect\\twirl_soft.bmp");
    this->textures.push_back("effect\\thunder_ball_c.bmp");
    this->textures.push_back("effect\\twirl_soft.bmp");
    break;
  }

  CParticle* particle = CreateParticle(&this->positionVector, 0x203);
  particle->elapsedFrames = -10;
  particle->scale = 7.5f;
  particle->animationState = 0;
  particle->SetTexture("effect\\thunder_plazma_blast_a.bmp");
  this->hitEmitters.push_back(particle);
}

// OFFSET: 0x0071C270
// FUNCTION: fn_07321
void CJupitelThunderHit::SpawnSpark() {
  std::string texture = "effect\\thunder_pang.bmp";
  switch (this->id) {
  case EF_YUFITELHIT:
    texture = "effect\\thunder_pang.bmp";
    break;
  case EF_YUFITEL2:
    texture = "effect\\pokjuk_d.bmp";
    break;
  }

  CParticle* particle = CreateParticle(&this->positionVector, 0x203);
  particle->SetTexture(texture);
  particle->speedParameter = 2.5f;
  this->emitters.push_back(particle);
}

// OFFSET: 0x0071C520
// FUNCTION: fn_07323
void CJupitelThunderHit::Open() {
  if (this->id != EF_THUNDER_PLAZMA_BLAST) {
    this->SpawnSpark();
  }

  this->SpawnHit();
}

// OFFSET: 0x0071C540
// FUNCTION: fn_07324
bool CJupitelThunderHit::IsAlive() {
  if (this->id != EF_THUNDER_PLAZMA_BLAST) {
    if (this->actor == 0) {
      return true;
    }

    return !this->IsFinished();
  }

  return this->ActorExists();
}

// INLINED
static void ApplyTexture(CParticle* particle, const std::vector<std::string>& textures, std::size_t index) {
  particle->SetTexture(textures[index]);
}

// OFFSET: 0x0071C570
// FUNCTION: fn_07325
void CJupitelThunderHit::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    ++(*it)->elapsedFrames;
    if ((*it)->elapsedFrames >= 0) {
      this->ProcessEmitter(*it);
    }
  }

  for (auto it = this->hitEmitters.begin(); it != this->hitEmitters.end(); ++it) {
    ++(*it)->elapsedFrames;
    if ((*it)->elapsedFrames >= 0) {
      this->ProcessHitEmitter(*it);
    }
  }
}

// OFFSET: 0x0071C890
// FUNCTION: fn_48674
__forceinline void CJupitelThunderHit::ProcessHitEmitter(CParticle* particle) {
  if (particle) {
      const signed char state = particle->animationState;
      const std::size_t nextIndex = state + 1;
      const std::size_t index = nextIndex < this->textures.size() ? nextIndex : 0;

      ApplyTexture(particle, this->textures, index);
      particle->animationState = static_cast<signed char>(index);
      matrix rotation;
      rotation.MakeXRotation(g_modeMgr.GetGameMode()->camera->camera.pitch / 180.0f * 3.141592f);
      matrix scaling;
      scaling.SetScale(particle->scale, particle->scale, 1.0f);
      matrix transform;
      transform.Compose(scaling, rotation);
      particle->transform = transform;
      const vector3d position = {this->position[0] + 0.0f, this->position[1] - 5.0f, this->position[2] + 0.0f};
      particle->position = position;
  }
}

// OFFSET: 0x0071CA30
// FUNCTION: fn_48675
__forceinline void CJupitelThunderHit::ProcessEmitter(CParticle* particle) {
  if (particle) {
      if (particle->elapsedFrames == 10) {
        particle->elapsedFrames = -10;
      } else {
        const float scale = static_cast<float>(particle->elapsedFrames) * particle->speedParameter;
        matrix rotation;
        rotation.MakeXRotation(g_modeMgr.GetGameMode()->camera->camera.pitch / 180.0f * 3.141592f);
        matrix scaling;
        scaling.SetScale(scale, scale, 1.0f);
        matrix transform;
        transform.Compose(scaling, rotation);
        particle->transform = transform;
        particle->scale = scale;
        const vector3d position = {this->position[0] + 0.0f, this->position[1] - 5.0f, this->position[2] + 0.0f};
        particle->position = position;
      }
  }
}

// OFFSET: 0x0071CB70
// FUNCTION: fn_07326
void CJupitelThunderHit::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    if ((*it)->elapsedFrames >= 0) {
      this->RenderEmitter(*it);
    }
  }

  for (auto it = this->hitEmitters.begin(); it != this->hitEmitters.end(); ++it) {
    if ((*it)->elapsedFrames >= 0) {
      this->RenderHitEmitter(*it);
    }
  }
}

// OFFSET: 0x0071CC30
// FUNCTION: fn_49204
void CJupitelThunderHit::RenderEmitter(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x0071CC70
// FUNCTION: fn_49205
void CJupitelThunderHit::RenderHitEmitter(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x0071CCB0
// FUNCTION: fn_07327
CNewCloudKillEffect::CNewCloudKillEffect() : CEffect(EF_NEW_CLOUD_KILL), circleResetTime(0), cloudResetTime(0) {
}

// OFFSET: 0x0071CE00
// FUNCTION: fn_07328
CNewCloudKillEffect::~CNewCloudKillEffect() {
}

// OFFSET: 0x0071D460
// FUNCTION: fn_07333
void CNewCloudKillEffect::Close() {
  for (auto it = this->circleEmitters.begin(); it != this->circleEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->circleEmitters.clear();
  for (auto it = this->cloudEmitters.begin(); it != this->cloudEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->cloudEmitters.clear();
  for (auto it = this->smokeEmitters.begin(); it != this->smokeEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->smokeEmitters.clear();
  for (auto it = this->lightningEmitters.begin(); it != this->lightningEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->lightningEmitters.clear();
  for (auto it = this->mistEmitters.begin(); it != this->mistEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->mistEmitters.clear();
}

// OFFSET: 0x0071DEC0
// FUNCTION: fn_07340
bool CNewCloudKillEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x0071DED0
// FUNCTION: fn_48663
void CNewCloudKillEffect::UpdateMistParticle(CParticle* particle) {
  if (particle == nullptr) {
    return;
  }

  const int maximum = particle->effectParameter;
  int alpha = particle->alpha;
  if (particle->animationState == 0) {
    alpha = std::min(alpha + 5, maximum);
    particle->alpha = alpha;
    if (maximum == alpha) {
      particle->animationState = 1;
    }
  } else if (particle->animationState == 1) {
    alpha = std::max(alpha - 2, 0);
    particle->alpha = alpha;
    if (alpha == 0) {
      ResetMistParticle(particle);
      return;
    }
    particle->scale = (particle->scale / static_cast<float>(maximum)) * static_cast<float>(alpha);
  }

  const float fall = particle->speedParameter * g_projectionDepthNumerator;
  particle->offsetX += 0.0f;
  particle->offsetY -= fall;
  particle->offsetZ += 0.0f;

  particle->position = vector3d{particle->offsetX + this->position[0], particle->offsetY + this->position[1], particle->offsetZ + this->position[2]};

  matrix scale;
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix rotation;
  rotation.MakeXRotation(
      g_modeMgr.GetGameMode()->camera->camera.pitch / g_angleDivisor * 3.141592f
  );

  matrix transform;
  transform.Compose(scale, rotation);
  particle->transform = transform;
}

// OFFSET: 0x0071E9A0
// FUNCTION: fn_48664
void CNewCloudKillEffect::UpdateCircleParticle(CParticle* particle) {
  if (particle == nullptr) {
    return;
  }

  if (particle->elapsedFrames == 0) {
    particle->animationState = 1;
    return;
  }

  int angle = static_cast<int>(particle->angle + g_projectionDepthNumerator);
  angle %= 360;
  particle->angle = static_cast<float>(angle);
  particle->alpha = static_cast<int>(particle->elapsedFrames * 4.25f);

  matrix rotation;
  rotation.MakeZRotation(static_cast<float>(angle) / 180.0f * 3.141592f);
  rotation.AppendXRotation(1.570796f);

  matrix scale;
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix transform;
  transform.Compose(scale, rotation);
  particle->transform = transform;

  particle->position.x = this->position[0];
  particle->position.y = this->position[1];
  particle->position.z = this->position[2];
}

// OFFSET: 0x0071EAF0
// FUNCTION: fn_48667
void CNewCloudKillEffect::UpdateCloudParticle(CParticle* particle) {
  if (particle == nullptr) {
    return;
  }

  int alpha = std::max(particle->alpha - 3, 0);
  particle->alpha = alpha;
  if (alpha == 0) {
    particle->animationState = 1;
    return;
  }

  particle->scale -= particle->scale / static_cast<float>(alpha);
  particle->offset = Add(particle->offset, vector3d{0.0f, particle->speedParameter * -1.0f, 0.0f});

  particle->position = Add(particle->offset, this->positionVector);

  int angle = static_cast<int>(particle->angle + 1.0f);
  angle %= 360;
  particle->angle = static_cast<float>(angle);

  matrix rotation;
  rotation.MakeZRotation(static_cast<float>(angle) / g_angleDivisor * 3.141592f);
  rotation.AppendXRotation(
      g_modeMgr.GetGameMode()->camera->camera.pitch / g_angleDivisor * 3.141592f
  );

  matrix scale;
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix transform;
  transform.Compose(scale, rotation);
  particle->transform = transform;
}

// OFFSET: 0x0071ECC0
// FUNCTION: fn_48668
void CNewCloudKillEffect::UpdateLightningParticle(CParticle* particle) {
  if (particle->elapsedFrames >= particle->phaseParameter) {
    ResetLightning(particle);
    return;
  }

  int state = std::max(particle->animationState - 1, 0);
  particle->alpha = state * 25;
  particle->animationState = static_cast<signed char>(state);

  matrix scale;
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix rotation;
  rotation.MakeZRotation(particle->angle / g_angleDivisor * 3.141592f);
  rotation.AppendXRotation(
      g_modeMgr.GetGameMode()->camera->camera.pitch / g_angleDivisor * 3.141592f
  );

  matrix transform;
  transform.Compose(scale, rotation);
  particle->transform = transform;

  matrix yaw;
  yaw.MakeYRotation(g_modeMgr.GetGameMode()->camera->camera.yaw / g_angleDivisor * 3.141592f);

  vector3d position;
  const vector3d& offset = particle->offset;
  position.x = offset.x * yaw.values[0] + offset.y * yaw.values[3] + offset.z * yaw.values[6] + yaw.values[9] + this->position[0];
  position.y = offset.x * yaw.values[1] + offset.y * yaw.values[4] + offset.z * yaw.values[7] + yaw.values[10] + this->position[1];
  position.z = offset.x * yaw.values[2] + offset.y * yaw.values[5] + offset.z * yaw.values[8] + yaw.values[11] + this->position[2];
  particle->position = position;
}

// OFFSET: 0x0071EEC0
// FUNCTION: fn_48670
void CNewCloudKillEffect::UpdateSmokeParticle(CParticle* particle) {
  if (particle == nullptr) {
    return;
  }

  const int maximum = particle->effectParameter;
  int alpha = particle->alpha;
  if (particle->animationState == 0) {
    alpha = std::min(alpha + 2, maximum);
    particle->alpha = alpha;
    if (maximum == alpha) {
      particle->animationState = 1;
    }
  } else if (particle->animationState == 1) {
    alpha = std::max(alpha - 1, 0);
    particle->alpha = alpha;
    if (alpha == 0) {
      ResetSmokeParticle(particle);
      return;
    }
    particle->scale -= particle->scale / static_cast<float>(alpha);
  }

  const float fall = particle->speedParameter * g_projectionDepthNumerator;
  particle->offsetX += 0.0f;
  particle->offsetY -= fall;
  particle->offsetZ += 0.0f;

  particle->position = vector3d{particle->offsetX + this->position[0], particle->offsetY + this->position[1], particle->offsetZ + this->position[2]};

  matrix scale;
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix rotation;
  rotation.MakeXRotation(
      g_modeMgr.GetGameMode()->camera->camera.pitch / g_angleDivisor * 3.141592f
  );

  matrix transform;
  transform.Compose(scale, rotation);
  particle->transform = transform;
}

// INLINED
__forceinline void CNewCloudKillEffect::UpdateCloudParticleForProcess(CParticle* particle) {
  if (particle == nullptr) {
    return;
  }

  int alpha = std::max(particle->alpha - 3, 0);
  particle->alpha = alpha;
  if (alpha == 0) {
    particle->animationState = 1;
    return;
  }

  particle->scale -= particle->scale / static_cast<float>(alpha);
  particle->offset = Add(particle->offset, vector3d{0.0f, particle->speedParameter * -1.0f, 0.0f});

  particle->position = Add(particle->offset, this->positionVector);

  int angle = static_cast<int>(particle->angle + 1.0f);
  angle %= 360;
  particle->angle = static_cast<float>(angle);

  matrix rotation;
  rotation.MakeZRotation(static_cast<float>(angle) / g_angleDivisor * 3.141592f);
  rotation.AppendXRotation(
      g_modeMgr.GetGameMode()->camera->camera.pitch / g_angleDivisor * 3.141592f
  );

  matrix scale;
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix transform;
  transform.Compose(scale, rotation);
  particle->transform = transform;
}

// INLINED
__forceinline void CNewCloudKillEffect::UpdateLightningParticleForProcess(CParticle* particle) {
  if (particle->elapsedFrames >= particle->phaseParameter) {
    ResetLightning(particle);
    return;
  }

  int state = std::max(particle->animationState - 1, 0);
  particle->alpha = state * 25;
  particle->animationState = static_cast<signed char>(state);

  matrix scale;
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix rotation;
  rotation.MakeZRotation(particle->angle / g_angleDivisor * 3.141592f);
  rotation.AppendXRotation(
      g_modeMgr.GetGameMode()->camera->camera.pitch / g_angleDivisor * 3.141592f
  );

  matrix transform;
  transform.Compose(scale, rotation);
  particle->transform = transform;

  matrix yaw;
  yaw.MakeYRotation(g_modeMgr.GetGameMode()->camera->camera.yaw / g_angleDivisor * 3.141592f);

  vector3d position;
  const float offsetY = particle->offset.y;
  const float offsetX = particle->offset.x;
  const float offsetZ = particle->offset.z;
  position = {yaw.values[3] * offsetY + yaw.values[0] * offsetX + yaw.values[6] * offsetZ + yaw.values[9],
              yaw.values[4] * offsetY + yaw.values[1] * offsetX + yaw.values[7] * offsetZ + yaw.values[10],
              yaw.values[5] * offsetY + yaw.values[2] * offsetX + yaw.values[8] * offsetZ + yaw.values[11]};
  particle->position = Add(position, this->positionVector);
}

// OFFSET: 0x0071E080
// FUNCTION: fn_07341
void CNewCloudKillEffect::OnProcess() {
  const unsigned int now = timeGetTime();

  for (auto it = this->circleEmitters.begin(); it != this->circleEmitters.end(); ++it) {
    if (now - static_cast<unsigned int>(this->circleResetTime) > 5000) {
      CParticle* particle = *it;
      particle->alpha = 0xFF;
      particle->angle = 0.0f;
      particle->elapsedFrames = 60;
      particle->animationState = 0;
      particle->InitParticleQuad(particle->vertices);
    }

    UpdateCircleParticle(*it);
    --(*it)->elapsedFrames;
  }

  if (now - static_cast<unsigned int>(this->circleResetTime) > 5000) {
    this->circleResetTime = static_cast<int>(timeGetTime());
  }

  for (auto it = this->cloudEmitters.begin(); it != this->cloudEmitters.end(); ++it) {
    if (now - static_cast<unsigned int>(this->cloudResetTime) > 5000) {
      ResetCloudParticle(*it);
    }

    UpdateCloudParticleForProcess(*it);
  }

  if (now - static_cast<unsigned int>(this->cloudResetTime) > 5000) {
    this->cloudResetTime = static_cast<int>(timeGetTime());
  }

  for (auto it = this->smokeEmitters.begin(); it != this->smokeEmitters.end(); ++it) {
    ++(*it)->elapsedFrames;
    if ((*it)->elapsedFrames > 0) {
      UpdateSmokeParticle(*it);
    }
  }

  for (auto it = this->lightningEmitters.begin(); it != this->lightningEmitters.end(); ++it) {
    UpdateLightningParticleForProcess(*it);
    ++(*it)->elapsedFrames;
  }

  for (auto it = this->mistEmitters.begin(); it != this->mistEmitters.end(); ++it) {
    ++(*it)->elapsedFrames;
    if ((*it)->elapsedFrames > 0) {
      UpdateMistParticle(*it);
    }
  }
}

// OFFSET: 0x0071F5F0
// FUNCTION: fn_07344
CPetitioEffect::CPetitioEffect() : CEffect(EF_PETITIO) {
}

// OFFSET: 0x0071F670
// FUNCTION: fn_51215
CPetitioEffect::~CPetitioEffect() {
}

// OFFSET: 0x0071F750
// FUNCTION: fn_07346
void CPetitioEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    FreeParticle(*it);
    it = this->emitters.erase(it);
  }
}

// OFFSET: 0x0071F7A0
// FUNCTION: fn_07347
void CPetitioEffect::Open() {
  CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  CEZ2STRParticle* bottomEmitter = bottom;
  bottom->Load(std::string("petitio\\petitio_bottom\\petitio_bottom.str"));
  this->emitters.push_back(bottomEmitter);

  CEZ2STRParticle* petitio = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  CEZ2STRParticle* petitioEmitter = petitio;
  petitio->Load(std::string("petitio\\petitio\\petitio.str"));
  this->emitters.push_back(petitioEmitter);

  this->AddEvent(EFFECT_EVENT_QUAKE, nullptr, 6, 0);
  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\CD_PETITIO.wav", 0, 0);
}

// OFFSET: 0x0071FA30
// FUNCTION: fn_07348
bool CPetitioEffect::IsAlive() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CEZ2STRParticle* emitter = *it;
    if (IsEmitterAlive(emitter) == true) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x0071FA90
// FUNCTION: fn_07349
void CPetitioEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->ProcessEmitter(*it);
  }
}

// OFFSET: 0x0071FB10
// FUNCTION: fn_48467
__forceinline void CPetitioEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    const vector3d position = {this->position[0] + 0.0f, this->position[1] - 12.0f, this->position[2] + 0.0f};
    emitter->position = position;
    emitter->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x0071FB70
// FUNCTION: fn_07350
void CPetitioEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x0071FBC0
// FUNCTION: fn_48464
__forceinline void CPetitioEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x0071FBF0
// FUNCTION: fn_07351
CPneumaticusProcellaEffect::CPneumaticusProcellaEffect() : CEffect(EF_PNEUMATICUS_PROCELLA) {
}

// OFFSET: 0x0071FC70
// FUNCTION: fn_51216
CPneumaticusProcellaEffect::~CPneumaticusProcellaEffect() {
}

// OFFSET: 0x0071FDB0
// FUNCTION: fn_52047
double CPneumaticusProcellaEffect::Scale() const {
  double scale;
  switch (this->effectLevel) {
  case 1:
  case 2:
  case 3:
    scale = 0.6f;
    break;
  case 4:
  case 5:
  case 6:
    scale = 0.8f;
    break;
  case 7:
  case 8:
  case 9:
    scale = 1.0;
    break;
  case 10:
    scale = 1.2f;
    break;
  default:
    scale = 1.0;
    break;
  }

  return scale;
}

// OFFSET: 0x0071FE40
// FUNCTION: fn_07354
void CPneumaticusProcellaEffect::Open() {
  double scale = this->Scale();
  this->emitter =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  if (this->emitter) {
    this->emitter
        ->Load(std::string("pneumaticusprocella\\pneumaticusprocella_target\\pneumaticusprocella_target.str"));
    this->emitter->m_loop = true;
    this->emitter->m_scale = static_cast<float>(scale);
  }

  scale += 0.6f;
  const double offsetsX[6] = {-12.0, -6.0, 0.0, 0.0, 6.0, 12.0};
  const double offsetsZ[9] = {-12.0, -10.0, -6.0, -4.0, 0.0, 4.0, 6.0, 10.0, 12.0};
  for (int i = 0; i < 40; ++i) {
    const double x = scale * offsetsX[ClampedRandom(6)];
    const double z = scale * offsetsZ[ClampedRandom(9)];
    const long long delay = ClampedRandom(200) + (i + i / 10 * 20) * 100;

    CEZ2STRParticle* emitter =
        static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (emitter) {
      char name[260] = {};
      StringFormat(name, sizeof(name), static_cast<std::size_t>(-1),
                   "pneumaticusprocella\\pneumaticusprocella\\pneumaticusprocella_%d.str", std::max(rand() % 4, 1));
      emitter->Load(std::string(name));
      emitter->m_delay = delay;
      emitter->offset = vector3d{static_cast<float>(x), -25.0f, static_cast<float>(z)};
      this->emitters.push_back(emitter);
    }
  }

  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\CD_PNEUMATICUS_PROCELLA.wav", 0, 0);
}

// OFFSET: 0x00720410
// FUNCTION: fn_07356
void CPneumaticusProcellaEffect::Render() {
  if (this->emitter) {
    this->emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }

  for (auto it = this->emitters.begin(); it < this->emitters.end(); ++it) {
    if (*it) {
      (*it)->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
    }
  }
}

// OFFSET: 0x00720310
// FUNCTION: fn_07355
void CPneumaticusProcellaEffect::OnProcess() {
  if (this->emitter) {
    this->emitter->Process(0.0f, -80.0f, 0.0f);
  }

  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CEZ2STRParticle* emitter = *it;
    if (!emitter) {
      continue;
    }

    if (IsEmitterAlive(emitter) != true) {
      FreeParticle(emitter);
      *it = nullptr;
      continue;
    }

    CEZ2STRParticle* particle = emitter;
    vector3d position = {this->position[0], this->position[1], this->position[2]};
    position += emitter->offset;
    particle->position.x = position.x;
    particle->position.y = position.y;
    particle->position.z = position.z;
    (*it)->Process(0.0f, -80.0f, 0.0f);
  }
}

// OFFSET: 0x00720480
// FUNCTION: fn_07357
CRandomHitEffect::CRandomHitEffect() : CEffect(EF_NONE), active(true) {
}

// OFFSET: 0x007204E0
// FUNCTION: fn_51217
CRandomHitEffect::~CRandomHitEffect() {
}

// GLOBAL: gl_24963
static long long s_randomHitIndex;

// OFFSET: 0x007205D0
// FUNCTION: fn_07360
void CRandomHitEffect::Open() {
  const double offsetsX[3] = {0.0, 4.0, -4.0};
  const double offsetsY[3] = {-7.0, -6.0, -5.0};
  const double angles[3] = {0.0, 320.0, 40.0};

  this->emitter =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (this->emitter) {
    switch (this->id) {
    case EF_SECOND_FAITH_HIT: {
      this->emitter->Load(std::string("4ig_secondfalth\\secondfalth_hit\\secondfalth_hit.str"));
      const int index = static_cast<int>(s_randomHitIndex);
      this->emitter->m_angle = static_cast<float>(angles[index]);
      vector3d& offset = this->emitter->offset;
      offset.x = static_cast<float>(offsetsX[index]);
      offset.y = static_cast<float>(offsetsY[index]);
      offset.z = 0.0f;
      this->emitter->m_delay = index * 200;
      break;
    }
    case EF_SECOND_JUDGEMENT: {
      this->emitter->Load(std::string("4iq_secondjudgement\\secondjudgement\\secondjudgement.str"));
      const int index = static_cast<int>(s_randomHitIndex);
      this->emitter->m_angle = static_cast<float>(angles[index]);
      vector3d& offset = this->emitter->offset;
      offset.x = static_cast<float>(offsetsX[index]);
      offset.y = static_cast<float>(offsetsY[index]);
      offset.z = 0.0f;
      this->emitter->m_delay = index * 200;
      break;
    }
    }
  }

  if (s_randomHitIndex >= 2) {
    s_randomHitIndex = 0;
  } else {
    ++s_randomHitIndex;
  }
}

// OFFSET: 0x007208A0
// FUNCTION: fn_07362
void CRandomHitEffect::OnProcess() {
  if (!this->emitter) {
    return;
  }

  CEZ2STRParticle* particle = this->emitter;
  vector3d position;
  position = EmitterPosition(particle->offset, this->positionVector);
  particle->position = position;
  this->emitter->Process(0.0f, 0.0f, 0.0f);
  this->active = this->emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x00720940
// FUNCTION: fn_07363
void CRandomHitEffect::Render() {
  if (this->emitter) {
    this->emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00720970
// FUNCTION: fn_07364
CRandomOptEffect::CRandomOptEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00720A10
// FUNCTION: fn_51218
CRandomOptEffect::~CRandomOptEffect() {
}

// OFFSET: 0x00720AF0
// FUNCTION: fn_07366
void CRandomOptEffect::SetColor(short red, short green, short blue) {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    (*it)->SetColor(red, green, blue);
  }
}

// OFFSET: 0x00720B30
// FUNCTION: fn_07367
void CRandomOptEffect::SetParticleTexture(std::string name) {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    (*it)->SetTexture(name);
  }
}

// OFFSET: 0x00720C80
// FUNCTION: fn_07368
void CRandomOptEffect::Init() {
  int ring = 0;
  for (int baseAngle = 0, alpha = 50; alpha > 20; alpha -= 10, baseAngle += 120) {
    for (int i = 0; i <= 21; ++i) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      particle->SetTexture("effect\\alpha_down.tga");
      SetIndices(particle, this->id, 3, i, ring);
      particle->sourceBlend = 5;
      particle->destinationBlend = 6;
      particle->alpha = alpha;
      particle->SetColor(100, 100, 255);
      particle->angle = static_cast<float>(baseAngle);
      const float level = static_cast<float>(ring);
      particle->angleParameter = 360;
      particle->speedParameter = 100.0f - level * 10.0f;
      particle->scale = level * 0.2f + 0.5f;
      particle->phaseParameter = static_cast<int>(level * 0.5f + 90.0f);
      particle->animationParameter = 0.0f;

      switch (this->id) {
      case EF_DROPITEM_PINK:
        particle->SetColor(255, 200, 255);
        particle->speedParameter = 120.0f - level * 12.0f;
        particle->scale = level * 0.24f + 0.6f;
        break;
      case EF_RANDOMOPT_SILVER:
        particle->SetColor(192, 192, 192);
        break;
      case EF_RANDOMOPT_BLUE:
        particle->SetColor(0, 100, 150);
        break;
      case EF_DROPITEM_YELLOW:
        particle->SetColor(255, 255, 128);
        break;
      case EF_DROPITEM_PURPLE:
        particle->SetColor(128, 0, 255);
        break;
      case EF_RANDOMOPT_ORANGE:
        particle->SetColor(255, 128, 0);
        break;
      }

      particle->InitParticleQuad(particle->vertices);
      this->particles.push_back(particle);

      if (particle) {
        const int segment = particle->columnIndex;
        const float height = g_sinTable[segment * 9] * particle->speedParameter;
        const int step = static_cast<int>(particle->angleParameter / 20.0f);
        const int angle =
            static_cast<int>(step * segment + particle->angle) %
            360;
        const float cosine = g_cosTable[angle];
        const float sine = g_sinTable[angle];
        const float spreadX = height * g_cosTable[particle->phaseParameter] * cosine;
        const float spreadZ = height * g_cosTable[particle->phaseParameter] * sine;
        const float lift = height * g_sinTable[particle->phaseParameter];
        EffectPoint points[2];
        const float innerX = particle->scale * cosine;
        const float innerZ = particle->scale * sine;

        particle->vertices[3].y = 0.0f;
        particle->vertices[3].z = innerZ;
        particle->vertices[3].x = innerX;

        const float outerX = innerX + spreadX;
        const float outerY = 0.0f - lift;
        const float outerZ = innerZ + spreadZ;
        particle->vertices[1].x = outerX;
        particle->vertices[1].y = outerY;
        particle->vertices[1].z = outerZ;

        if (segment != 0) {
          particle->vertices[0].x = this->offsets[1].x;
          particle->vertices[0].y = this->offsets[1].y;
          particle->vertices[0].z = this->offsets[1].z;
          particle->vertices[2].x = this->offsets[0].x;
          particle->vertices[2].y = this->offsets[0].y;
          particle->vertices[2].z = this->offsets[0].z;
        }

        this->offsets[0].x = innerX;
        this->offsets[0].y = 0.0f;
        this->offsets[0].z = innerZ;
        this->offsets[1].x = outerX;
        this->offsets[1].y = outerY;
        this->offsets[1].z = outerZ;
      }
    }

    ++ring;
  }
}

// OFFSET: 0x00721040
// FUNCTION: fn_52404
void CRandomOptEffect::UpdateRingVertices(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int segment = particle->columnIndex;
  const float height = g_sinTable[segment * 9] * particle->speedParameter;
  const float baseAngle = particle->angle;
  const int angle =
      static_cast<int>(static_cast<int>(particle->angleParameter / g_fireflyGroundOffset) * segment + baseAngle) % 360;
  const int ringTilt = particle->phaseParameter;
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float spreadX = height * g_cosTable[ringTilt] * cosine;
  const float lift = height * g_sinTable[ringTilt];
  const float spreadZ = height * g_cosTable[ringTilt] * sine;

  EffectPoint points[2];
  const float scale = particle->scale;
  points[0].x = scale * cosine;
  points[0].y = 0.0f;
  points[0].z = scale * sine;
  points[1].x = points[0].x;
  points[1].x += spreadX;
  points[1].y = 0.0f - lift;
  points[1].z = spreadZ + points[0].z;
  auto& vertices = particle->vertices;
  vertices[1].x = points[1].x;
  vertices[1].y = points[1].y;
  vertices[1].z = points[1].z;
  vertices[3].x = points[0].x;
  vertices[3].y = points[0].y;
  vertices[3].z = points[0].z;
  EffectOffset& lastInner = this->offsets[0];
  EffectOffset& lastOuter = this->offsets[1];
  if (segment != 0) {
    vertices[0].x = lastOuter.x;
    vertices[0].y = lastOuter.y;
    vertices[0].z = lastOuter.z;
    vertices[2].x = lastInner.x;
    vertices[2].y = lastInner.y;
    vertices[2].z = lastInner.z;
  }

  lastInner.x = points[0].x;
  lastInner.y = points[0].y;
  lastInner.z = points[0].z;
  lastOuter.x = points[1].x;
  lastOuter.y = points[1].y;
  lastOuter.z = points[1].z;
}

// OFFSET: 0x00721220
// FUNCTION: fn_07370
void CRandomOptEffect::Open() {
  this->Init();
}

// OFFSET: 0x00721230
// FUNCTION: fn_07371
bool CRandomOptEffect::IsAlive() {
  if (this->actor == 0) {
    return false;
  }

  if (!g_modeMgr.GetGameMode()) {
    return false;
  }

  CWorld* world = g_modeMgr.GetGameMode()->scene;
  if (!world) {
    return false;
  }

  if (!world->GetItemByAID(this->actor)) {
    return false;
  }

  return true;
}

// OFFSET: 0x00721370
// FUNCTION: fn_49230
__forceinline void CRandomOptEffect::UpdateParticle(CParticle* particle) {
  if (particle) {
    const int angle = static_cast<int>(particle->rowIndex + particle->angle + 3.0f);
    particle->angle = static_cast<float>(angle);

    matrix rotation;
    std::memcpy(rotation.values, g_identityMatrix, sizeof(rotation.values));
    rotation.MakeYRotation(static_cast<float>(angle) / 180.0f * 3.141592f);
    particle->transform = rotation;
  }
}

// OFFSET: 0x00721270
// FUNCTION: fn_07372
void CRandomOptEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];

    this->UpdateParticle(particle);

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00721430
// FUNCTION: fn_07373
void CRandomOptEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}

// OFFSET: 0x007214E0
// FUNCTION: fn_49231
void CRandomOptEffect::RenderParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int texPart = particle->columnIndex;
  if (texPart <= 0) {
    return;
  }

  ParticleQuad quad;
  quad.billboard = false;
  quad.unused = false;
  quad.depth = true;
  quad.top = 0.0f;
  quad.bottom = 1.0f;
  quad.left = static_cast<float>(texPart - 1) / 21.0f;
  quad.right = static_cast<float>(texPart) / 21.0f;
  particle->Render(quad);
}

// OFFSET: 0x00721560
// FUNCTION: fn_07374
CRichsCoinEffect::CRichsCoinEffect() : CEffect(EF_RL_B_TRAP), coinCount(0) {
}

// OFFSET: 0x00721610
// FUNCTION: fn_51219
CRichsCoinEffect::~CRichsCoinEffect() {
}

// INLINED
static void SetTransform(CParticle* particle, const matrix transform) {
  particle->transform = transform;
}

// OFFSET: 0x00721710
// FUNCTION: fn_50874
void CRichsCoinEffect::OpenLights(int) {
  int count = this->coinCount;
  if (count > 5) {
    count -= 5;
    for (int i = 0; i < count; ++i) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (particle) {
        particle->SetTexture("effect\\rl_richs_coin_b\\light.bmp");
        particle->animationParameter = static_cast<float>(i * 72) / 180.0f * 3.141592f - 10.0f;
        particle->animationParameters[0] = 0.0f;
        particle->scale = 1.5f;
        matrix scale;
        std::memcpy(scale.values, g_identityMatrix, sizeof(scale.values));
        scale.SetScale(1.5f, 1.5f, 1.0f);
        SetTransform(particle, scale);
        particle->alpha = 70;
        particle->InitParticleQuad(particle->vertices);
        this->coins.push_back(particle);
      }
    }
  }
}

// OFFSET: 0x007218D0
// FUNCTION: fn_07377
void CRichsCoinEffect::Open() {
  int count = this->coinCount;
  if (count > 5) {
    count = 5;
  }

  for (int i = 0; i < count; ++i) {
    CParticle* particle = CreateParticle(&this->positionVector, 5);
    if (particle) {
      particle->SetTexture("effect\\rl_richs_coin_b\\rcoin1.bmp");
      particle->animationParameter = static_cast<float>(360 / count * i) / 180.0f * 3.141592f - 10.0f;
      particle->animationParameters[0] = 0.0f;
      particle->InitParticleQuad(particle->vertices);
      this->particles.push_back(particle);
    }
  }

  this->OpenLights(this->coinCount);
}

// OFFSET: 0x00721AE0
// FUNCTION: fn_07378
bool CRichsCoinEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00721F80
// FUNCTION: fn_07380
void CRichsCoinEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }

  for (auto it = this->coins.begin(); it != this->coins.end(); ++it) {
    this->RenderParticle(*it);
  }
}

// OFFSET: 0x00722030
// FUNCTION: fn_49206
void CRichsCoinEffect::RenderParticle(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x00722070
// FUNCTION: fn_07381
CSavageImpactEffect::CSavageImpactEffect() : CEffect(EF_SAVAGE_IMPACT) {
  this->offset.x = 0.0f;
  this->offset.y = 0.0f;
  this->offset.z = 0.0f;
}

// OFFSET: 0x007220F0
// FUNCTION: fn_51220
CSavageImpactEffect::~CSavageImpactEffect() {
}

// OFFSET: 0x00722460
// FUNCTION: fn_07385
bool CSavageImpactEffect::IsAlive() {
  if (0.0f == this->emitter->life) {
    return true;
  }

  return static_cast<float>(this->emitter->elapsedFrames) < this->emitter->life * 60.0f;
}

// OFFSET: 0x007224A0
// FUNCTION: fn_07386
void CSavageImpactEffect::OnProcess() {
  this->ProcessEmitter(this->emitter);
}

// OFFSET: 0x00722500
// FUNCTION: fn_48465
__forceinline void CSavageImpactEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  const vector3d position = {this->position[0] + 0.0f, this->position[1] - 12.0f, this->position[2] + 0.0f};
  emitter->position = position;
  emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x00722560
// FUNCTION: fn_07387
void CSavageImpactEffect::Render() {
  this->RenderEmitter(this->emitter);
}

// OFFSET: 0x00722590
// FUNCTION: fn_49207
void CSavageImpactEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
}

// OFFSET: 0x007226A0
// FUNCTION: fn_07389
CServantWeaponEffect::CServantWeaponEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x007227E0
// FUNCTION: fn_51221
CServantWeaponEffect::~CServantWeaponEffect() {
}

// OFFSET: 0x00722730
// FUNCTION: fn_07390
CServantWeaponNewEffect::CServantWeaponNewEffect() : CEffect(EF_DK_SERVANTWEAPON) {
}

// OFFSET: 0x00722830
// FUNCTION: fn_07391
CServantWeaponNewEffect::~CServantWeaponNewEffect() {
}

// OFFSET: 0x00722A70
// FUNCTION: fn_07394
void CServantWeaponNewEffect::AddWeapon() {
  if (this->emitters.size() < 5) {
    float angle = static_cast<float>(this->emitters.size()) * 72.0f + 90.0f;
    if (angle > 360.0f) {
      angle -= 360.0f;
    }

    CEZ2STRParticle* particle =
        static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (particle) {
      particle->Load(std::string("DRAGON_KNIGHT\\DK_SERVANTWEAPON\\servantweapon_cast\\servantweapon_cast.str"));
      particle->m_scale = 0.12f;
      particle->angle = angle;
      CEZ2STRParticle* emitter = particle;
      this->emitters.push_back(std::move(emitter));
      this->AddEvent(EFFECT_EVENT_SOUND, "effect\\DK_SERVANTWEAPON.wav", this->frame, 0);
    }
  }
}

// OFFSET: 0x00722C50
// FUNCTION: fn_48682
void CServantWeaponEffect::SetLoop(int column) {
  if (this->emitters[0][column] == nullptr) {
    CEZ2STRParticle* emitter =
        static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
    emitter->Load(std::string("servantweapon\\servantweapon\\servantweapon.str"));
    emitter->m_loop = true;
    this->emitters[0][column] = emitter;
  }
}

// OFFSET: 0x00722DB0
// FUNCTION: fn_48683
void CServantWeaponEffect::AddWeapon() {
  for (int column = 0; column < 5; ++column) {
    if (this->emitters[0][column] == nullptr && this->emitters[1][column] == nullptr) {
      CEZ2STRParticle* emitter =
          static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
      emitter->Load(std::string("servantweapon\\servantweapon_cast\\servantweapon_cast.str"));
      this->emitters[1][column] = emitter;
      return;
    }
  }
}

// OFFSET: 0x00722F20
// FUNCTION: fn_07395
void CServantWeaponEffect::SetShoot(int column) {
  CEZ2STRParticle* emitter =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  emitter->Load(std::string("servantweapon\\servantweapon_shoot\\servantweapon_shoot.str"));
  if (this->emitters[2][column] != nullptr) {
    FreeParticle(this->emitters[2][column]);
  }
  this->emitters[2][column] = emitter;
}

// OFFSET: 0x00723080
// FUNCTION: fn_07396
void CServantWeaponEffect::SetPhantomShot(long long column) {
  if (column < 5) {
    CEZ2STRParticle* emitter =
        static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
    if (emitter) {
      emitter->Load(std::string("servant_phantom\\servant_phantom_shot\\servant_phantom_shot.str"));
      if (this->emitters[2][column] != nullptr) {
        FreeParticle(this->emitters[2][column]);
      }
      this->emitters[2][column] = emitter;
    }
  }
}

// OFFSET: 0x00723210
// FUNCTION: fn_07397
void CServantWeaponEffect::SetSignShot(int column) {
  CEZ2STRParticle* emitter =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  emitter->Load(std::string("servant_sign\\servant_sign_shot\\servant_sign_shot.str"));
  if (this->emitters[2][column] != nullptr) {
    FreeParticle(this->emitters[2][column]);
  }
  this->emitters[2][column] = emitter;
}

// OFFSET: 0x007234A0
// FUNCTION: fn_52049
void CServantWeaponEffect::Shoot(int skill) {
  std::list<int> frames;
  for (int column = 0; column < 5; ++column) {
    CEZ2STRParticle* emitter = this->emitters[0][column];
    if (emitter != nullptr) {
      const int frame = emitter->elapsedFrames;
      frames.push_back(frame);
    }
  }
  frames.sort();

  for (int column = 0; column < 5; ++column) {
    CEZ2STRParticle* emitter = this->emitters[0][column];
    if (emitter != nullptr && frames.back() == emitter->elapsedFrames) {
      FreeParticle(emitter);
      this->emitters[0][column] = nullptr;
      switch (skill) {
      case DK_SERVANTWEAPON_ATK:
      case DK_SERVANT_W_DEMOL:
        this->SetShoot(column);
        break;
      case DK_SERVANT_W_SIGN:
        this->SetSignShot(column);
        break;
      case DK_SERVANT_W_PHANTOM:
        this->SetPhantomShot(column);
        break;
      }
      return;
    }
  }

  for (int column = 0; column < 5; ++column) {
    if (this->emitters[1][column] != nullptr) {
      FreeParticle(this->emitters[1][column]);
      this->emitters[1][column] = nullptr;
      switch (skill) {
      case DK_SERVANTWEAPON_ATK:
      case DK_SERVANT_W_DEMOL:
        this->SetShoot(column);
        break;
      case DK_SERVANT_W_SIGN:
        this->SetSignShot(column);
        break;
      case DK_SERVANT_W_PHANTOM:
        this->SetPhantomShot(column);
        break;
      }
      return;
    }
  }
}

// OFFSET: 0x007233D0
// FUNCTION: fn_07399
void CServantWeaponNewEffect::Close() {
  for (CEZ2STRParticle* emitter : this->emitters) {
    FreeParticle(emitter);
  }
  this->emitters.clear();
  for (CEZ2STRParticle* trail : this->trails) {
    FreeParticle(trail);
  }
  this->trails.clear();
}

// OFFSET: 0x007237E0
// FUNCTION: fn_07400
void CServantWeaponEffect::Open() {
  this->retained = 1;

  for (int column = 0; column < 5; ++column) {
    this->emitters[0][column] = nullptr;
    this->emitters[1][column] = nullptr;
    this->emitters[2][column] = nullptr;
  }

  this->offsets[0] = {-7.0f, -2.0f, 0.0f};
  this->offsets[1] = {-10.0f, -12.0f, 0.0f};
  this->offsets[2] = {0.0f, -19.0f, 0.0f};
  this->offsets[3] = {10.0f, -12.0f, 0.0f};
  this->offsets[4] = {7.0f, -2.0f, 0.0f};

  for (int attempt = 0; attempt < 5; ++attempt) {
    for (int column = 0; column < 5; ++column) {
      if (this->emitters[0][column] == nullptr && this->emitters[1][column] == nullptr) {
        CEZ2STRParticle* emitter =
            static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
        emitter->Load(std::string("servantweapon\\servantweapon_cast\\servantweapon_cast.str"));
        this->emitters[1][column] = emitter;
        break;
      }
    }
  }
}

// OFFSET: 0x00723A90
// FUNCTION: fn_07401
void CServantWeaponNewEffect::Open() {
  this->retained = 1;
}

// OFFSET: 0x00723AA0
// FUNCTION: fn_07402
bool CServantWeaponEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00723AB0
// FUNCTION: fn_07403
bool CServantWeaponNewEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00723AC0
// FUNCTION: fn_48684
CEZ2STRParticle* CServantWeaponNewEffect::CreateCast(float angle) {
  CEZ2STRParticle* particle =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (particle) {
    particle->Load(std::string("DRAGON_KNIGHT\\DK_SERVANTWEAPON\\servantweapon_cast\\servantweapon_cast.str"));
    particle->m_scale = 0.12f;
    particle->angle = angle;
    return particle;
  }

  return nullptr;
}

// OFFSET: 0x00723C20
// FUNCTION: fn_48685
CEZ2STRParticle* CServantWeaponNewEffect::CreateLoop(float angle) {
  CEZ2STRParticle* particle =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (particle) {
    particle->Load(std::string("DRAGON_KNIGHT\\DK_SERVANTWEAPON\\servantweapon\\servantweapon.str"));
    particle->m_loop = true;
    particle->m_scale = 0.12f;
    particle->angle = angle;
    return particle;
  }

  return nullptr;
}

// OFFSET: 0x00723D90
// FUNCTION: fn_07404
CEZ2STRParticle* CServantWeaponNewEffect::CreateShot(float angle, int skill) {
  CEZ2STRParticle* particle =
      static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (particle) {
    switch (skill) {
    case DK_SERVANTWEAPON_ATK:
      particle->Load(std::string("DRAGON_KNIGHT\\DK_SERVANTWEAPON\\servantweapon_shoot\\servantweapon_shoot.str"));
      break;
    case DK_SERVANT_W_SIGN:
      particle->Load(std::string("DRAGON_KNIGHT\\DK_SERVANT_W_SIGN\\servant_sign_shot\\servant_sign_shot.str"));
      break;
    case DK_SERVANT_W_PHANTOM:
      particle->Load(std::string("DRAGON_KNIGHT\\DK_SERVANT_W_PHANTOM\\servant_phantom_shot\\servant_phantom_shot.str"));
      break;
    case DK_SERVANT_W_DEMOL:
      particle->Load(
          std::string("DRAGON_KNIGHT\\DK_SERVANT_W_DEMOL\\servant_demolition_shot\\servant_demolition_shot.str"));
      break;
    }

    particle->m_scale = 0.12f;
    CEZ2STRParticle* emitter = particle;
    emitter->angle = angle;
    return emitter;
  }

  return nullptr;
}

// INLINED
static __forceinline bool IsServantEmitterAlive(CEZ2STRParticle* emitter) {
  if (0.0f == emitter->life) {
    return true;
  }

  return emitter->life * 60.0f > static_cast<float>(emitter->elapsedFrames);
}

// INLINED
static __forceinline vector3d TransformServantPoint(const matrix& transform, const vector3d point) {
  return vector3d{point.y * transform.values[3] + point.x * transform.values[0] + point.z * transform.values[6] + transform.values[9],
                  point.y * transform.values[4] + point.x * transform.values[1] + point.z * transform.values[7] + transform.values[10],
                  point.y * transform.values[5] + point.x * transform.values[2] + point.z * transform.values[8] + transform.values[11]};
}

// INLINED
static __forceinline void PlaceServantEmitter(CServantWeaponEffect* effect, CEZ2STRParticle* emitter, unsigned int column) {
  if (column >= 5) {
    return;
  }

  const vector3d position = *&effect->positionVector;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  vector3d viewPos = Transformed(view, position);
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  const vector3d& offset = effect->offsets[column];
  viewPos += offset;
  TransformPoint(emitter->position, inverse, viewPos);
  emitter->Process(0.0f, 0.0f, 0.0f);
  ++emitter->elapsedFrames;
}

// OFFSET: 0x00724C90
// FUNCTION: fn_48858
void CServantWeaponEffect::ProcessEmitter(CEZ2STRParticle* emitter, unsigned int column) {
  if (!emitter || column >= 5) {
    return;
  }

  const vector3d position = *&this->positionVector;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  vector3d viewPosition = Transformed(view, position);
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  viewPosition += this->offsets[column];
  emitter->position = Transformed(inverse, viewPosition);
  emitter->Process(0.0f, 0.0f, 0.0f);
  ++emitter->elapsedFrames;
}

// OFFSET: 0x00723770
// FUNCTION: fn_50875
int CServantWeaponEffect::WeaponCount() {
  int count = 0;
  for (int column = 0; column < 5; ++column) {
    if (this->emitters[0][column] != nullptr || this->emitters[1][column] != nullptr) {
      ++count;
    }
  }
  return count;
}

// OFFSET: 0x00724100
// FUNCTION: fn_07405
void CServantWeaponEffect::OnProcess() {
  for (int column = 0; column < 5; ++column) {
    CEZ2STRParticle* emitter = this->emitters[0][column];
    if (emitter != nullptr) {
      PlaceServantEmitter(this, emitter, column);
    }

    emitter = this->emitters[1][column];
    if (emitter != nullptr) {
      if (IsServantEmitterAlive(emitter) == true) {
        PlaceServantEmitter(this, emitter, column);
      } else {
        FreeParticle(emitter);
        this->emitters[1][column] = nullptr;
        if (this->emitters[0][column] == nullptr) {
          CEZ2STRParticle* particle =
              static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
          particle->Load(std::string("servantweapon\\servantweapon\\servantweapon.str"));
          particle->m_loop = true;
          this->emitters[0][column] = particle;
        }
      }
    }

    emitter = this->emitters[2][column];
    if (emitter != nullptr) {
      if (IsServantEmitterAlive(emitter) == true) {
        PlaceServantEmitter(this, emitter, column);
      } else {
        FreeParticle(emitter);
        this->emitters[2][column] = nullptr;
      }
    }
  }
}

// OFFSET: 0x00724900
// FUNCTION: fn_07406
void CServantWeaponNewEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    if (!(*it)->Process(0.0f, 0.0f, 0.0f)) {
      const float angle = (*it)->angle;
      CEZ2STRParticle* particle =
          static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
      if (particle) {
        particle->Load(std::string("DRAGON_KNIGHT\\DK_SERVANTWEAPON\\servantweapon\\servantweapon.str"));
        particle->m_loop = true;
        particle->m_scale = 0.12f;
        particle->angle = angle;
        FreeParticle(*it);
        *it = particle;
      } else {
        FreeParticle(*it);
        it = this->emitters.erase(it);
        continue;
      }
    }

    this->OrbitEmitter(*it);
    ++it;
  }

  for (auto it = this->trails.begin(); it != this->trails.end();) {
    if (!(*it)->Process(0.0f, 0.0f, 0.0f)) {
      FreeParticle(*it);
      it = this->trails.erase(it);
      continue;
    }

    this->OrbitEmitter(*it);
    ++it;
  }
}

// OFFSET: 0x00724EB0
// FUNCTION: fn_07407
void CServantWeaponEffect::Render() {
  for (int column = 0; column < 5; ++column) {
    this->RenderEmitter(this->emitters[0][column]);
    this->RenderEmitter(this->emitters[1][column]);
    this->RenderEmitter(this->emitters[2][column]);
  }
}

// OFFSET: 0x00724F40
// FUNCTION: fn_07408
void CServantWeaponNewEffect::Render() {
  for (CEZ2STRParticle* emitter : this->emitters) {
    emitter->DrawBillboards(g_modeMgr.GetGameMode()->camera->frame.view);
  }

  for (CEZ2STRParticle* trail : this->trails) {
    trail->DrawBillboards(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00724FD0
// FUNCTION: fn_49208
void CServantWeaponEffect::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x00725000
// FUNCTION: fn_49215
void CServantWeaponNewEffect::OrbitEmitter(CEZ2STRParticle* emitter) {
  const float radians = emitter->angle / 180.0f * 3.141592f;
  const float sine = ClientSin(radians) * 13.0f;
  const float cosine = ClientCos(radians) * 13.0f;
  emitter->position = vector3d{cosine + this->position[0], this->position[1] - 10.0f, sine + this->position[2]};
}

// OFFSET: 0x00725090
// FUNCTION: fn_07409
void CServantWeaponNewEffect::Shoot(int skill) {
  if (!this->emitters.empty()) {
    CEZ2STRParticle* weapon = this->emitters.back();
    CEZ2STRParticle* shot = this->CreateShot(weapon->angle, skill);
    if (shot) {
      FreeParticle(weapon);
      this->emitters.pop_back();
      this->trails.push_back(std::move(shot));
      this->AddEvent(EFFECT_EVENT_SOUND, "effect\\DK_SERVANTWEAPON.wav", this->frame, 0);
    }
  }
}

// OFFSET: 0x00725130
// FUNCTION: fn_07410
CSevereRainStorm::CSevereRainStorm() : CEffect(EF_NONE) {
  this->rotationParameter = 0;
}

// OFFSET: 0x007251C0
// FUNCTION: fn_07411
CSevereRainStorm::~CSevereRainStorm() {
}

// OFFSET: 0x0071D650
// FUNCTION: fn_07334
void CNewCloudKillEffect::ResetMistParticle(CParticle* particle) {
  particle->alpha = 0;
  particle->effectParameter = ClampedRandom(50) + 150;
  particle->animationState = 0;
  particle->elapsedFrames = 0;
  particle->InitParticleQuad(particle->vertices);

  const int spread = ClampedRandom(15) + 2;
  const int angle = ClampedRandom(360);
  const float z = static_cast<float>(spread) * g_sinTable[angle];
  const float x = static_cast<float>(spread) * g_cosTable[angle];
  particle->offsetZ = z;
  particle->offsetX = x;
  particle->offsetY = 0.0f;
  particle->scale = static_cast<float>(ClampedRandom(10)) * 0.1f + 0.5f;
  particle->speedParameter = static_cast<float>(ClampedRandom(30)) * 0.01f + 0.05f;
}

// OFFSET: 0x0071DB30
// FUNCTION: fn_52051
void CNewCloudKillEffect::ResetCircleParticle(CParticle* particle) {
  particle->alpha = 0xFF;
  particle->angle = 0.0f;
  particle->elapsedFrames = 60;
  particle->animationState = 0;
  particle->InitParticleQuad(particle->vertices);
}

// OFFSET: 0x0071CFD0
// FUNCTION: fn_49198
void CNewCloudKillEffect::CreateMistParticles() {
  for (int i = 0; i < 30; ++i) {
    if (CParticle* particle = CreateParticle(&this->positionVector, 5)) {
      SetIndices(particle, this->id, 1, i, 0);
      particle->SetTexture("effect\\new_cloud_kill\\ef_cloud_kill.tga");
      ResetMistParticle(particle);
      particle->elapsedFrames = -ClampedRandom(80);
      this->mistEmitters.push_back(particle);
    }
  }
}

// OFFSET: 0x0071D100
// FUNCTION: fn_49199
void CNewCloudKillEffect::CreateCircleParticle() {
  if (CParticle* circle = CreateParticle(&this->positionVector, 5)) {
    circle->SetTexture("effect\\new_cloud_kill\\ef_cloud_circle.tga");
    SetIndices(circle, this->id, 1, 1, 0);
    circle->scale = 20.0f;
    ResetCircleParticle(circle);
    this->circleEmitters.push_back(circle);
  }
}

// OFFSET: 0x0071D1A0
// FUNCTION: fn_49200
void CNewCloudKillEffect::CreateCloudParticles() {
  for (int i = 0; i < 100; ++i) {
    if (CParticle* particle = CreateParticle(&this->positionVector, 5)) {
      SetIndices(particle, this->id, 1, i, 0);
      particle->SetTexture("effect\\new_cloud_kill\\ef_cloud_kill.tga");
      ResetCloudParticle(particle);
      this->cloudEmitters.push_back(particle);
    }
  }
}

// OFFSET: 0x0071D2B0
// FUNCTION: fn_49201
void CNewCloudKillEffect::CreateLightningParticle() {
  if (CParticle* lightning = CreateParticle(&this->positionVector, 5)) {
    SetIndices(lightning, this->id, 1, 1, 0);
    lightning->SetTexture("effect\\new_cloud_kill\\ef_comm_lightning_cloud.tga");
    lightning->alpha = 0xFF;
    lightning->depthOffset = 0.035f;
    ResetLightning(lightning);
    lightning->phaseParameter = 50;
    this->lightningEmitters.push_back(lightning);
  }
}

// OFFSET: 0x0071D330
// FUNCTION: fn_49202
void CNewCloudKillEffect::CreateSmokeParticles() {
  for (int i = 0; i < 30; ++i) {
    if (CParticle* particle = CreateParticle(&this->positionVector, 5)) {
      SetIndices(particle, this->id, 1, i, 0);
      particle->SetTexture("effect\\new_cloud_kill\\ef_cloud_kill.tga");
      ResetSmokeParticle(particle);
      particle->elapsedFrames = -ClampedRandom(71);
      this->smokeEmitters.push_back(particle);
    }
  }
}

// OFFSET: 0x0071D760
// FUNCTION: fn_07335
void CNewCloudKillEffect::Open() {
  this->circleResetTime = static_cast<int>(timeGetTime());
  this->cloudResetTime = static_cast<int>(timeGetTime());
  this->CreateCircleParticle();
  this->CreateCloudParticles();
  this->CreateSmokeParticles();
  this->CreateLightningParticle();
  this->CreateMistParticles();
}

// OFFSET: 0x0071DB70
// FUNCTION: fn_07337
void CNewCloudKillEffect::ResetCloudParticle(CParticle* particle) {
  particle->frameIndex = ClampedRandom(2);

  const int angle = ClampedRandom(360);
  const float x = g_cosTable[angle] * 18.0f;
  const float z = g_sinTable[angle] * 18.0f;
  particle->offsetY = 0.0f;
  particle->alpha = 0xFF;
  particle->offsetX = x;
  particle->offsetZ = z;
  particle->scale = static_cast<float>(ClampedRandom(31)) * 0.1f + 2.0f;
  particle->speedParameter = static_cast<float>(ClampedRandom(31)) * 0.01f + 0.05f;
  particle->animationState = 0;
  particle->InitParticleQuad(particle->vertices);
}

// OFFSET: 0x0071DC70
// FUNCTION: fn_07338
void CNewCloudKillEffect::ResetLightning(CParticle* particle) {
  particle->scale = static_cast<float>(ClampedRandom(5)) + 10.0f;
  particle->animationState = 10;
  particle->frameIndex = ClampedRandom(4);
  particle->phaseParameter = ClampedRandom(50) + 10;
  particle->angle = static_cast<float>(ClampedRandom(360));
  const int z = ClampedRandom(10);
  const int x = ClampedRandom(10);
  particle->offset = vector3d{static_cast<float>(x) - 5.0f, -10.0f, static_cast<float>(z) - 5.0f};
  particle->elapsedFrames = 0;
  particle->InitParticleQuad(particle->vertices);
}

// OFFSET: 0x0071DD80
// FUNCTION: fn_07339
void CNewCloudKillEffect::ResetSmokeParticle(CParticle* particle) {
  particle->alpha = 0;
  particle->animationState = 0;
  particle->elapsedFrames = 0;
  particle->InitParticleQuad(particle->vertices);

  particle->scale = static_cast<float>(ClampedRandom(51)) * 0.1f + 7.0f;

  const int spread = ClampedRandom(13) + 2;
  const int angle = ClampedRandom(360);
  const vector3d offset = {static_cast<float>(spread) * g_cosTable[angle], particle->scale * -0.5f, static_cast<float>(spread) * g_sinTable[angle]};
  particle->offsetY = offset.y;
  particle->offsetZ = offset.z;
  particle->offsetX = offset.x;

  particle->frameIndex = ClampedRandom(4);
  particle->effectParameter = ClampedRandom(151) + 50;
  particle->speedParameter = static_cast<float>(ClampedRandom(10)) * 0.01f + 0.05f;
}

// OFFSET: 0x0070C2B0
// FUNCTION: fn_07128
void CRootTwistEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x0070D000
// FUNCTION: fn_07143
void CSpriteMableEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x0070DE50
// FUNCTION: fn_07165
void CTunaPartyEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x0070EAD0
// FUNCTION: fn_07175
void CCurseOfCubeEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x0070F310
// FUNCTION: fn_07184
void CWarningPlaneEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x00710C40
// FUNCTION: fn_07208
void CEternalSlashAttackEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x00716960
// FUNCTION: fn_07276
void CFullScreenEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }
  this->particles.clear();
}

// OFFSET: 0x00717DA0
// FUNCTION: fn_07284
void CGaleStorm::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x007211E0
// FUNCTION: fn_07369
void CRandomOptEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }
  this->particles.clear();
}

// OFFSET: 0x0070FB10
// FUNCTION: fn_07192
void CCylinderEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x0070C520
// FUNCTION: fn_07135
void CSprArrowEffect::Close() {
  if (this->spriteParticle != nullptr) {
    FreeParticle(this->spriteParticle);
    this->spriteParticle = nullptr;
  }
}

// OFFSET: 0x0070D460
// FUNCTION: fn_07150
void CStemSpearEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x0070D980
// FUNCTION: fn_07158
void CSvgSpiritEffect::Close() {
  if (this->emitter != nullptr) {
    FreeParticle(this->emitter);
    this->emitter = nullptr;
  }
}

// OFFSET: 0x00711250
// FUNCTION: fn_07215
void CEternalSlashCountEffect::Close() {
  if (this->emitter != nullptr) {
    FreeParticle(this->emitter);
    this->emitter = nullptr;
  }
}

// OFFSET: 0x007205A0
// FUNCTION: fn_07359
void CRandomHitEffect::Close() {
  if (this->emitter != nullptr) {
    FreeParticle(this->emitter);
    this->emitter = nullptr;
  }
}

// OFFSET: 0x00711570
// FUNCTION: fn_07222
void CFallenAngelEffect::Close() {
  FreeParticle(this->emitter);
}

// OFFSET: 0x007221B0
// FUNCTION: fn_07383
void CSavageImpactEffect::Close() {
  FreeParticle(this->emitter);
}

// OFFSET: 0x007193B0
// FUNCTION: fn_07306
void CItemDropEffect::Close() {
  for (std::size_t i = 0; i < this->emitters.size(); ++i) {
    if (this->emitters[i] != nullptr) {
      FreeParticle(this->emitters[i]);
    }
  }
}

// OFFSET: 0x00711A20
// FUNCTION: fn_07230
void CFloralFlareRoad::Close() {
  FreeParticle(this->emitter);
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x0071FD50
// FUNCTION: fn_07353
void CPneumaticusProcellaEffect::Close() {
  if (this->emitter != nullptr) {
    FreeParticle(this->emitter);
    this->emitter = nullptr;
  }
  for (std::vector<CEZ2STRParticle*>::iterator it = this->emitters.begin(); it < this->emitters.end(); ++it) {
    if (*it != nullptr) {
      FreeParticle(*it);
      *it = nullptr;
    }
  }
  this->emitters.clear();
}

// OFFSET: 0x00723370
// FUNCTION: fn_07398
void CServantWeaponEffect::Close() {
  for (int column = 0; column < 5; ++column) {
    if (this->emitters[0][column] != nullptr) {
      FreeParticle(this->emitters[0][column]);
      this->emitters[0][column] = nullptr;
    }
    if (this->emitters[1][column] != nullptr) {
      FreeParticle(this->emitters[1][column]);
      this->emitters[1][column] = nullptr;
    }
    if (this->emitters[2][column] != nullptr) {
      FreeParticle(this->emitters[2][column]);
      this->emitters[2][column] = nullptr;
    }
  }
}

// OFFSET: 0x00712350
// FUNCTION: fn_07237
void CFootprintEffect::Close() {
  for (CParticle* emitter : this->emitters) {
    FreeParticle(emitter);
  }
  this->emitters.clear();
}

// OFFSET: 0x00710790
// FUNCTION: fn_07201
void CDancingKnifeEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
  for (auto it = this->secondStrikeEmitters.begin(); it != this->secondStrikeEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->secondStrikeEmitters.clear();
}

// OFFSET: 0x0071C4B0
// FUNCTION: fn_07322
void CJupitelThunderHit::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
  for (auto it = this->hitEmitters.begin(); it != this->hitEmitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->hitEmitters.clear();
}

// OFFSET: 0x00721860
// FUNCTION: fn_07376
void CRichsCoinEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }
  this->particles.clear();
  for (auto it = this->coins.begin(); it != this->coins.end(); ++it) {
    FreeParticle(*it);
  }
  this->coins.clear();
}

// OFFSET: 0x00725490
// FUNCTION: fn_07413
void CSevereRainStorm::SpawnParticles() {
  switch (this->id) {
  case EF_RAIN_OF_CRYSTAL_PARTICLES:
    if (this->elapsedFrames % (4 - (this->effectLevel + 1) / 2) == 0) {
      this->SpawnCrystalRain();
    }
    break;
  case EF_NEW_SEVERERAINSTORM:
    if (this->elapsedFrames % 3 == 0) {
      this->SpawnSevereRain();
    }
    break;
  case EF_DIAMOND_STORM:
    if (this->elapsedFrames % 5 == 0) {
      this->SpawnDiamondStorm();
    }
    break;
  case EF_CROSS_RAIN:
    if (this->elapsedFrames % (9 - this->effectLevel / 3) == 0) {
      this->SpawnCrossRainDrop();
    }
    break;
  case EF_SKE_TWINKLING_GALAXY:
    if (this->ActorExists() && this->elapsedFrames % 15 == 0) {
      this->SpawnTwinklingGalaxy(this->elapsedFrames / 15 % 4);
    }
    break;
  case EF_IG_CROSS_RAIN:
    if (this->elapsedFrames % (9 - this->effectLevel / 3) == 0) {
      this->SpawnCrossRain();
    }
    break;
  case EF_SKE_TWINKLING_GALAXY_STAR:
    if (this->ActorExists() && this->elapsedFrames % 18 == 0) {
      this->SpawnGalaxyStar();
    }
    break;
  case EF_SKE_STAR_CANNON:
    if (this->ActorExists() && this->elapsedFrames % 18 == 0) {
      this->SpawnStarCannon();
    }
    break;
  case EF_NW_GRENADES_DROPPING:
    if (this->ActorExists() && this->elapsedFrames % 15 == 0) {
      this->SpawnGrenades();
    }
    break;
  case EF_NW_MISSION_BOMBARD:
    if (this->ActorExists() && this->elapsedFrames % 15 == 0) {
      this->SpawnBombardHits();
    }
    break;
  }
}

// OFFSET: 0x00725AC0
// FUNCTION: fn_49216
void CSevereRainStorm::SpawnCrossRainDrop() {
  const long long ranges[10] = {3, 3, 3, 5, 5, 5, 7, 7, 7, 9};
  const long long spread = ranges[std::min(static_cast<unsigned int>(this->effectLevel), 10u) - 1] * 50;
  vector3d position = this->positionVector;
  const int range = static_cast<int>(spread) + 1;
  const int offsetX = ClampedRandom(range);
  const float half = static_cast<float>(spread) * g_depthAverageHalf;
  position.x = (static_cast<float>(offsetX) - half) * 0.1f + position.x;
  position.z = (static_cast<float>(ClampedRandom(range)) - half) * 0.1f + position.z;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
  CEZ2STRParticle* emitter = particle;
  particle->Load(std::string("crossrain\\cross_rain\\cross_rain.str"));
  this->emitters.push_back(std::move(emitter));
}

// OFFSET: 0x00725D60
// FUNCTION: fn_07414
void CSevereRainStorm::SpawnCrossRain() {
  const std::array<int, 10> ranges = {3, 3, 3, 5, 5, 5, 7, 7, 7, 9};
  const int index = std::max(0, std::min(this->effectLevel - 1, 9));
  const int radiusSpread[2] = {ranges[index], ranges[index] * 50};
  vector3d position = *&this->positionVector;
  const int& spread = radiusSpread[1];

  const int range = spread + 1;
  const int offsetX = ClampedRandom(range);
  const float half = static_cast<float>(spread) * g_depthAverageHalf;
  position.x = (static_cast<float>(offsetX) - half) * 0.1f + position.x;
  position.z = (static_cast<float>(ClampedRandom(range)) - half) * 0.1f + position.z;
  position.y -= g_projectionDepthOffset;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
  CEZ2STRParticle* emitter = particle;
  particle->Load(std::string("IMPERIAL_GUARD\\IG_CROSS_RAIN\\new_crossrain\\new_cross_rain\\new_cross_rain.str"));
  this->emitters.push_back(std::move(emitter));
}

// OFFSET: 0x00725FB0
// FUNCTION: fn_49229
void CSevereRainStorm::SpawnDiamondStorm() {
  vector3d position = this->positionVector;
  position.x = (static_cast<float>(ClampedRandom(451)) - 225.0f) * 0.1f + position.x;
  position.z = (static_cast<float>(ClampedRandom(451)) - 225.0f) * 0.1f + position.z;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
  CEZ2STRParticle* emitter = particle;
  particle->Open(std::string("diamond_storm\\diamond_storm\\diamond_storm.str"));
  this->emitters.push_back(std::move(emitter));
}

// OFFSET: 0x00726110
// FUNCTION: fn_07415
void CSevereRainStorm::SpawnGrenades() {
  const long long ranges[5] = {11, 11, 11, 9, 9};
  const long long spread = ranges[std::min(static_cast<unsigned int>(this->effectLevel), 5u) - 1] * 50;
  for (int count = 0; count < (this->effectLevel + 1) / 2; ++count) {
    vector3d position = Add(this->positionVector, vector3d{0.0f, -15.0f, 0.0f});
    const float baseZ = position.z;
    const int randomRange = static_cast<int>(spread) + 1;
    const float half = static_cast<float>(spread) * 0.5f;
    position.x = (static_cast<float>(ClampedRandom(randomRange)) - half) * 0.1f + position.x;
    position.z = (static_cast<float>(ClampedRandom(randomRange)) - half) * 0.1f + baseZ;

    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
    if (particle) {
      particle->Load(std::string("NIGHT_WATCH\\NW_GRENADES_DROPPING\\grenades_dropping_bottom\\grenades_dropping_bottom.str"));
      particle->position = position;
      this->emitters.push_back(std::move(particle));
    }

    particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (particle) {
      particle->Load(std::string("NIGHT_WATCH\\NW_GRENADES_DROPPING\\grenades_dropping\\grenades_dropping.str"));
      particle->position = position;
      this->emitters.push_back(std::move(particle));
    }
  }
}

// OFFSET: 0x007265B0
// FUNCTION: fn_07416
void CSevereRainStorm::SpawnBombardHits() {
  for (int count = 0; count < 3; ++count) {
    vector3d position = Add(this->positionVector, vector3d{0.0f, -15.0f, 0.0f});
    position.x = (static_cast<float>(ClampedRandom(451)) - 225.0f) * 0.1f + position.x;
    position.z = (static_cast<float>(ClampedRandom(451)) - 225.0f) * 0.1f + position.z;

    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (particle) {
      particle->Load(std::string("NIGHT_WATCH\\NW_MISSION_BOMBARD\\mission_bombard\\mission_bombard_hit.str"));
      particle->position = position;
      particle->m_scale = static_cast<float>(ClampedRandom(51) + 50) * 0.01f;
      this->emitters.push_back(std::move(particle));
    }
  }
}

// OFFSET: 0x00726890
// FUNCTION: fn_07417
void CSevereRainStorm::SpawnCrystalRain() {
  const long long ranges[5] = {11, 13, 15, 17, 19};
  const long long spread = ranges[std::min(static_cast<unsigned int>(this->effectLevel), 5u) - 1] * 50;
  vector3d position = this->positionVector;
  const int range = static_cast<int>(spread) + 1;
  const int offsetX = ClampedRandom(range);
  const float half = static_cast<float>(spread) * 0.5f;
  position.x = (static_cast<float>(offsetX) - half) * 0.1f + position.x;
  position.z = (static_cast<float>(ClampedRandom(range)) - half) * 0.1f + position.z;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 13));
  particle->Load(std::string("rain_of_crystal\\rain_of_crystal_attack_bottom\\rain_of_crystal_attack_bottom.str"));
  this->emitters.push_back(std::move(particle));

  CEZ2STRParticle* crystal = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
  crystal->Load(std::string("rain_of_crystal\\rain_of_crystal_attack\\rain_of_crystal_attack.str"));
  this->emitters.push_back(std::move(crystal));

  if (rand() % 7 == 0) {
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\AG_RAIN_OF_CRYSTAL.wav", this->frame + 1, 0);
  }
}

// OFFSET: 0x00726BE0
// FUNCTION: fn_07418
void CSevereRainStorm::SpawnSevereRain() {
  vector3d position = *&this->positionVector;
  position.z += 10.0f;
  if (ClampedRandom(10) >= 5) {
    position.x = static_cast<float>(ClampedRandom(251)) * 0.1f + position.x;
  } else {
    position.x = position.x - static_cast<float>(ClampedRandom(251)) * 0.1f;
  }
  if (ClampedRandom(10) >= 5) {
    position.z = static_cast<float>(ClampedRandom(251)) * 0.1f + position.z;
  } else {
    position.z = position.z - static_cast<float>(ClampedRandom(251)) * 0.1f;
  }

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 1));
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
    particle->Open(std::string("mineffect\\new_severerainstorm\\new_severerainstorm\\new_severerainstorm.str"));
  } else {
    particle->Open(std::string("new_severerainstorm\\new_severerainstorm\\new_severerainstorm.str"));
  }
  particle->flags = 5;
  this->emitters.push_back(std::move(particle));
}

// OFFSET: 0x00726E30
// FUNCTION: fn_07419
__declspec(noinline) void CSevereRainStorm::SpawnTwinklingGalaxy(int index) {
  CEZ2STRParticle* emitter = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  if (emitter) {
    emitter->Load(std::string("SKY_EMPEROR\\SKE_TWINKLING_GALAXY\\twinkling_galaxy_bottom\\ske_twinkling_galaxy_bottom.str"));
    emitter->offset = vector3d{0.2f, -13.5f, 0.0f};
    this->emitters.push_back(std::move(emitter));
  }

  emitter = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (emitter) {
    emitter->Load(FormatOwnedString("SKY_EMPEROR\\SKE_TWINKLING_GALAXY\\twinkling_galaxy\\ske_twinkling_galaxy%02d.str", index));
    emitter->offset = vector3d{0.2f, -13.5f, 0.0f};
    this->emitters.push_back(std::move(emitter));
  }

  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\SKY_EMPEROR\\ske_star_cannon.wav", this->frame + 1, 0);
}

// OFFSET: 0x00727050
// FUNCTION: fn_07420
void CSevereRainStorm::SpawnStarCannon() {
  const long long ranges[5] = {13, 13, 11, 11, 9};
  const long long spread = ranges[std::min(static_cast<unsigned int>(this->effectLevel), 5u) - 1] * 50;
  vector3d position = Add(this->positionVector, vector3d{0.0f, -15.0f, 0.0f});
  const float baseZ = position.z;
  const int range = static_cast<int>(spread) + 1;
  const int offsetX = ClampedRandom(range);
  const float half = static_cast<float>(spread) * g_depthAverageHalf;
  position.x = (static_cast<float>(offsetX) - half) * 0.1f + position.x;
  position.z = (static_cast<float>(ClampedRandom(range)) - half) * 0.1f + baseZ;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  if (particle) {
    particle->Load(std::string("SKY_EMPEROR\\SKE_STAR_CANNON\\star_cannon_bottom\\ske_star_cannon_bottom.str"));
    particle->position = position;
    this->emitters.push_back(std::move(particle));
  }

  CEZ2STRParticle* cannon = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (cannon) {
    cannon->Load(std::string("SKY_EMPEROR\\SKE_STAR_CANNON\\star_cannon\\ske_star_cannon.str"));
    cannon->position = position;
    this->emitters.push_back(std::move(cannon));
  }

  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\SKY_EMPEROR\\ske_star_cannon.wav", this->frame + 1, 0);
}

// OFFSET: 0x00727450
// FUNCTION: fn_07421
void CSevereRainStorm::SpawnGalaxyStar() {
  const long long ranges[5] = {13, 13, 11, 11, 9};
  const long long spread = ranges[std::min(static_cast<unsigned int>(this->effectLevel), 5u) - 1] * 50;
  vector3d position = Add(this->positionVector, vector3d{0.0f, -15.0f, 0.0f});
  const float baseZ = position.z;
  const int range = static_cast<int>(spread) + 1;
  const int offsetX = ClampedRandom(range);
  const float half = static_cast<float>(spread) * g_depthAverageHalf;
  position.x = (static_cast<float>(offsetX) - half) * 0.1f + position.x;
  position.z = (static_cast<float>(ClampedRandom(range)) - half) * 0.1f + baseZ;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  if (particle) {
    particle->Load(std::string("SKY_EMPEROR\\SKE_TWINKLING_GALAXY\\twinkling_galaxy_bottom\\ske_twinkling_galaxy_bottom.str"));
    particle->position = position;
    this->emitters.push_back(std::move(particle));
  }

  CEZ2STRParticle* star = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (star) {
    star->Load(std::string("SKY_EMPEROR\\SKE_TWINKLING_GALAXY\\twinkling_galaxy\\ske_twinkling_galaxy03.str"));
    star->position = position;
    this->emitters.push_back(std::move(star));
  }

  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\SKY_EMPEROR\\ske_star_cannon.wav", this->frame + 1, 0);
}

// OFFSET: 0x00727850
// FUNCTION: fn_07422
void CSevereRainStorm::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();
}

// OFFSET: 0x007278C0
// FUNCTION: fn_07423
void CSevereRainStorm::Open() {
  this->elapsedFrames = 0;
  if (this->id == EF_SKE_TWINKLING_GALAXY) {
    this->retained = 1;
  }
}

// OFFSET: 0x007278E0
// FUNCTION: fn_07424
bool CSevereRainStorm::IsAlive() {
  switch (this->id) {
  case EF_RAIN_OF_CRYSTAL_PARTICLES:
    return this->ActorExists();
  case EF_CROSS_RAIN:
  case EF_IG_CROSS_RAIN:
    return this->ActorExists();
  case EF_NEW_SEVERERAINSTORM:
    if (this->elapsedFrames > 240) {
      return false;
    }
    break;
  case EF_DIAMOND_STORM:
    if (EffectLifetime(EF_DIAMOND_STORM) < this->elapsedFrames) {
      return false;
    }
    break;
  case EF_SKE_TWINKLING_GALAXY:
  case EF_SKE_TWINKLING_GALAXY_STAR:
  case EF_SKE_STAR_CANNON:
    return !(this->ActorExists() != true && this->emitters.size() == 0);
  case EF_NW_GRENADES_DROPPING:
  case EF_NW_MISSION_BOMBARD:
    return !(this->ActorExists() != true && this->emitters.size() == 0);
  }
  return true;
}

// INLINED
static void FollowGalaxyOwner(const CSevereRainStorm* effect, CEZ2STRParticle* emitter) {
  if (!emitter) {
    return;
  }

  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  const vector3d position = effect->positionVector;

  vector3d viewPosition{
      position.y * view.values[3] + position.x * view.values[0] + position.z * view.values[6] + view.values[9],
      position.x * view.values[1] + position.y * view.values[4] + position.z * view.values[7] + view.values[10],
      position.x * view.values[2] + position.y * view.values[5] + position.z * view.values[8] + view.values[11]};
  viewPosition = Add(viewPosition, emitter->offset);
  emitter->position = TransformServantPoint(inverse, viewPosition);
  emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x00725310
// FUNCTION: fn_52054
void CSevereRainStorm::FollowOwner(CEZ2STRParticle* emitter) {
  if (!emitter) {
    return;
  }

  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  const vector3d position = this->positionVector;

  vector3d viewPosition{
      position.x * view.values[0] + position.y * view.values[3] + position.z * view.values[6] + view.values[9],
      position.x * view.values[1] + position.y * view.values[4] + position.z * view.values[7] + view.values[10],
      position.x * view.values[2] + position.y * view.values[5] + position.z * view.values[8] + view.values[11]};
  viewPosition = Add(viewPosition, emitter->offset);
  emitter->position = TransformServantPoint(inverse, viewPosition);
  emitter->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x00727A10
// FUNCTION: fn_07425
void CSevereRainStorm::OnProcess() {
  this->SpawnParticles();
  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    if ((*it)->life >= 0.0f) {
      if (this->id == EF_SKE_TWINKLING_GALAXY) {
        FollowGalaxyOwner(this, *it);
      }

      this->ProcessEmitter(*it);
      ++it;
    } else {
      FreeParticle(*it);
      it = this->emitters.erase(it);
    }
  }
  ++this->elapsedFrames;
}

// OFFSET: 0x00727C40
// FUNCTION: fn_48466
__forceinline void CSevereRainStorm::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x00727C70
// FUNCTION: fn_07426
void CSevereRainStorm::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderEmitter(*it);
  }
}

// OFFSET: 0x00727CC0
// FUNCTION: fn_49209
void CSevereRainStorm::RenderEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x0070B820
// FUNCTION: fn_07119
CCrimsonArrowEffect::CCrimsonArrowEffect() : CEffect(EF_NONE), emitter(nullptr) {
}

// OFFSET: 0x0070B880
// FUNCTION: fn_46287
CCrimsonArrowEffect::~CCrimsonArrowEffect() {
}

// OFFSET: 0x0070B940
// FUNCTION: fn_07121
void CCrimsonArrowEffect::Close() {
  if (this->emitter) {
    FreeParticle(this->emitter);
    this->emitter = nullptr;
  }
}

// OFFSET: 0x0070B970
// FUNCTION: fn_07122
void CCrimsonArrowEffect::Open() {
  CEZ2STRParticle* arrow = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (!arrow) {
    return;
  }

  double angle;
  {
    vector3d to = this->sourcePositionVector;
    vector3d from = this->positionVector;
    float fromReciprocalDepth = 0.0f;
    float toReciprocalDepth = 0.0f;
    float fromScreen[2];
    float toScreen[2];
    g_renderer->ProjectViewport(&from.x, g_modeMgr.GetGameMode()->camera->frame.view.values, &fromScreen[0], &fromScreen[1], &fromReciprocalDepth);
    g_renderer->ProjectViewport(&to.x, g_modeMgr.GetGameMode()->camera->frame.view.values, &toScreen[0], &toScreen[1], &toReciprocalDepth);

    const float dx = toScreen[0] - fromScreen[0];
    const float dy = toScreen[1] - fromScreen[1];
    const float length = SquareRoot(dy * dy + dx * dx);
    const float degrees = static_cast<float>(std::acos(static_cast<double>(dx / length))) / 3.141592f * 180.0f;
    angle = fromScreen[1] > toScreen[1] ? 360.0 - degrees : degrees;
  }

  CEZ2STRParticle* emitter = arrow;
  switch (this->id) {
  case EF_CRIMSONARROW:
    arrow->Load("crimsonarrow\\crimsonarrow\\crimsonarrow.str");
    emitter->offset = vector3d{0.0f, -13.0f, 0.0f};
    arrow->m_angle = static_cast<float>(angle);
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\AG_CRIMSON_ARROW1.wav", 0, 0);
    break;
  case EF_RHYTHMSHOOTING_SHOT:
    arrow->Load("rhythmshooting\\rhythmshooting_shot\\rhythmshooting_shot.str");
    emitter->offset = vector3d{0.0f, -8.0f, 0.0f};
    arrow->m_angle = static_cast<float>(angle + 180.0);
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\TR_RHYTHMSHOOTING.wav", 0, 0);
    break;
  case EF_UNLUCKY_RUSH:
    arrow->Load("unlucky_rush\\unlucky_rush\\unlucky_rush.str");
    arrow->m_angle = static_cast<float>(angle);
    break;
  case EF_JUDGEMENT_CROSS_SHOT:
    arrow->Load("judgement_cross\\judgement_cross_shot\\judgement_cross_shot.str");
    arrow->m_angle = static_cast<float>(angle + 180.0);
    break;
  case EF_FRENZY_SHOT:
    arrow->Load("frenzy_shot\\frenzy_shot\\frenzy_shot.str");
    emitter->offset.x = 0.0f;
    emitter->offset.y = -4.0f;
    emitter->offset.z = 0.0f;
    arrow->m_angle = static_cast<float>(angle);
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\ABC_FRENZY_SHOT.wav", 0, 0);
    break;
  }

  this->emitter = emitter;
}

// OFFSET: 0x0070DE90
// FUNCTION: fn_07166
void CTunaPartyEffect::Open() {
  CSpriteParticle* created =
      static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 0x101));
  if (!created) {
    return;
  }

  CSpriteParticle* particle = created;

  particle->effectId = this->id;
  particle->columnIndex = 1;
  particle->rowIndex = 0;
  particle->groupIndex = 1;
  particle->SetSprite("이팩트\\su_tunaparty\\su_tunaparty.spr");
  particle->SetAction("이팩트\\su_tunaparty\\su_tunaparty.act");
  particle->animationParameter = 0.0f;
  particle->loopMode = MT_MANUAL_FRAME;
  this->effectLifetime = 9999;
  this->emitters.push_back(created);
}

// OFFSET: 0x0070DF40
// FUNCTION: fn_07168
void CTunaPartyEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CSpriteParticle* particle = *it;
    const float phase = particle->animationParameter + 0.05f;
    particle->animationParameter = phase;
    const float cosine = ClientCos(phase) * 10.0f;
    const float sine = ClientSin(phase) * 10.0f;
    const vector3d position = {this->position[0] + sine, this->position[1] - 10.0f, this->position[2] + cosine};
    particle->position = position;
    float angle = phase / 3.141592f * 180.0f;
    if (angle > 360.0f) {
      angle -= static_cast<float>(static_cast<int>(angle / 360.0f) * 360);
    }
    angle -= g_modeMgr.GetGameMode()->camera->camera.yaw;
    if (angle < 0.0f) {
      angle += 360.0f;
    }
    int direction = static_cast<int>((angle - 157.5) / 45.0);
    if (direction < 0) {
      direction += 8;
    }
    particle->frame = direction;
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x0070C2F0
// FUNCTION: fn_07129
void CRootTwistEffect::Open() {
  CSpriteParticle* created =
      static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 0x101));
  if (created) {
    CSpriteParticle* particle = created;
    particle->effectId = this->id;
    particle->columnIndex = 0;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->SetSprite("이팩트\\su_sv_roottwist\\su_sv_roottwist.spr");
    particle->SetAction("이팩트\\su_sv_roottwist\\su_sv_roottwist.act");
    particle->renderOptions |= 0x200;
    particle->frameDelay = 8.0f;
    particle->depthOffset = 0.00015f;
    this->emitters.push_back(created);
  }
  this->effectLifetime = 9999;
}

// OFFSET: 0x0070D9B0
// FUNCTION: fn_07159
void CSvgSpiritEffect::Open() {
  this->emitter = static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 0x101));
  if (!this->emitter) {
    return;
  }

  CSpriteParticle* sprite = this->emitter;
  sprite->effectId = this->id;
  sprite->columnIndex = 0;
  sprite->rowIndex = 0;
  sprite->groupIndex = 1;
  this->emitter->SetSprite("몬스터\\svg_spirit.spr");
  this->emitter->SetAction("몬스터\\svg_spirit.act");
  this->emitter->velocity = {0.0f, 0.0f, 0.0f};
  this->effectLifetime = 16;
  const vector3d& position = this->positionVector;
  const float deltaZ = this->sourcePosition[2] - position.z;
  const float deltaX = this->sourcePosition[0] - position.x;
  float angle = (static_cast<float>(std::atan2(static_cast<double>(deltaX), static_cast<double>(-deltaZ))) / 3.141592f) * 180.0f;
  if (angle < 0.0f) {
    angle += 360.0f;
  }
  angle = 180.0f - angle;
  if (angle < 0.0f) {
    angle += 360.0f;
  }
  this->emitter->angleParameter = static_cast<int>(angle);
  CSpriteParticle* emitter = this->emitter;
  const float distance = SquareRoot(deltaX * deltaX + deltaZ * deltaZ);
  emitter->frameDelay = distance / static_cast<float>(this->effectLifetime);
  this->emitter->elapsedFrames = 0;
}

// OFFSET: 0x0070E240
// FUNCTION: fn_07172
void CCurseOfCubeEffect::SpawnShock() {
  switch (this->id) {
  case EF_NPC_CURSE_OF_RED_CUBE: {
    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (particle) {
      particle->Open("NPC_CURSE_OF_RED_CUBE\\npc_cur_r_shock\\npc_cur_r_shock.str");
      this->emitters.push_back(particle);
    }
    break;
  }
  case EF_NPC_CURSE_OF_BLUE_CUBE: {
    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (particle) {
      particle->Open("NPC_CURSE_OF_BLUE_CUBE\\npc_cur_b_shock\\npc_cur_b_shock.str");
      this->emitters.push_back(particle);
    }
    break;
  }
  }
}

// OFFSET: 0x0071F060
// FUNCTION: fn_49197
void CNewCloudKillEffect::RenderMistParticle(CParticle* particle) {
  if (particle) {
    ParticleQuad quad;
    quad.billboard = false;
    quad.unused = false;
    quad.depth = true;
    quad.left = 0.0f;
    quad.top = 0.5f;
    quad.right = 0.25f;
    quad.bottom = 0.75f;
    particle->Render(quad);
  }
}

// OFFSET: 0x0071F0C0
// FUNCTION: fn_07342
void CNewCloudKillEffect::Render() {
  for (auto it = this->circleEmitters.begin(); it != this->circleEmitters.end(); ++it) {
    if ((*it)->animationState == 0) {
      this->RenderCircleParticle(*it);
    }
  }

  for (auto it = this->cloudEmitters.begin(); it != this->cloudEmitters.end(); ++it) {
    if ((*it)->animationState == 0) {
      this->RenderCloudParticle(*it);
    }
  }

  for (auto it = this->smokeEmitters.begin(); it != this->smokeEmitters.end(); ++it) {
    if ((*it)->elapsedFrames > 0) {
      this->RenderSmokeParticle(*it);
    }
  }

  for (auto it = this->lightningEmitters.begin(); it != this->lightningEmitters.end(); ++it) {
    if ((*it)->animationState > 0) {
      this->RenderLightningParticle(*it);
    }
  }

  for (auto it = this->mistEmitters.begin(); it != this->mistEmitters.end(); ++it) {
    if ((*it)->elapsedFrames > 0) {
      this->RenderMistParticle(*it);
    }
  }
}

// OFFSET: 0x0071F350
// FUNCTION: fn_49193
void CNewCloudKillEffect::RenderCircleParticle(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x0071F390
// FUNCTION: fn_49194
void CNewCloudKillEffect::RenderCloudParticle(CParticle* particle) {
  if (particle) {
    const int frame = particle->frameIndex;
    ParticleQuad quad;
    quad.billboard = false;
    quad.unused = false;
    quad.depth = true;
    quad.top = 0.5f;
    quad.bottom = 0.75f;
    quad.left = static_cast<float>(frame + 1) * 0.25f;
    quad.right = static_cast<float>(frame + 2) * 0.25f;
    particle->Render(quad);
  }
}

// OFFSET: 0x0071F410
// FUNCTION: fn_49195
void CNewCloudKillEffect::RenderLightningParticle(CParticle* particle) {
  if (particle) {
    const int frame = particle->frameIndex;
    ParticleQuad quad;
    quad.billboard = false;
    quad.unused = false;
    quad.depth = true;
    quad.left = static_cast<float>(frame % 2) * 0.5f;
    quad.top = static_cast<float>(frame / 2) * 0.5f;
    quad.right = static_cast<float>(frame % 2 + 1) * 0.5f;
    quad.bottom = static_cast<float>(frame / 2 + 1) * 0.5f;
    particle->Render(quad);
  }
}

// OFFSET: 0x0071F4C0
// FUNCTION: fn_49196
void CNewCloudKillEffect::RenderSmokeParticle(CParticle* particle) {
  if (particle) {
    const int frame = particle->frameIndex;
    ParticleQuad quad;
    quad.billboard = false;
    quad.unused = false;
    quad.depth = true;
    quad.top = 0.0f;
    quad.bottom = 0.25f;
    quad.left = static_cast<float>(frame) * 0.25f;
    quad.right = static_cast<float>(frame + 1) * 0.25f;
    particle->Render(quad);
  }
}

// OFFSET: 0x00710270
// FUNCTION: fn_07199
void CDancingKnifeEffect::SpawnFirstStrike() {
  CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  bottom->Load(std::string("dancing_knife\\dancing_knife_bottom\\dancing_knife_skill_bottom_01.str"));
  this->emitters.push_back(bottom);

  CEZ2STRParticle* knife = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  knife->Load(std::string("dancing_knife\\dancing_knife\\dancing_knife_skill_01.str"));
  this->emitters.push_back(knife);
}

// OFFSET: 0x007104F0
// FUNCTION: fn_07200
void CDancingKnifeEffect::SpawnSecondStrike() {
  this->secondStrike = 1;

  CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  bottom->Load(std::string("dancing_knife\\dancing_knife_bottom\\dancing_knife_skill_bottom_02.str"));
  bottom->m_loop = true;
  bottom->m_actorId = this->actor;
  this->secondStrikeEmitters.push_back(bottom);

  CEZ2STRParticle* knife = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  knife->Load(std::string("dancing_knife\\dancing_knife\\dancing_knife_skill_02.str"));
  knife->m_loop = true;
  knife->m_actorId = this->actor;
  this->secondStrikeEmitters.push_back(knife);
}

// OFFSET: 0x00710800
// FUNCTION: fn_07202
void CDancingKnifeEffect::Open() {
  this->secondStrike = 0;
  this->SpawnFirstStrike();
  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\SHC_DANCING_KNIFE.wav", 0, 0);
}

// OFFSET: 0x00710840
// FUNCTION: fn_07204
void CDancingKnifeEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    if (IsEmitterAlive(*it) == true) {
      this->ProcessEmitter(*it);
      ++it;
    } else {
      FreeParticle(*it);
      it = this->emitters.erase(it);
    }
  }

  if (this->emitters.empty() && !this->secondStrike) {
    this->SpawnSecondStrike();
  }

  for (auto it = this->secondStrikeEmitters.begin(); it != this->secondStrikeEmitters.end(); ++it) {
    this->ProcessEmitter(*it);
  }
}

// OFFSET: 0x007109C0
// FUNCTION: fn_48440
__forceinline void CDancingKnifeEffect::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    const vector3d position = {this->position[0] + 0.0f, this->position[1] - 12.0f, this->position[2] + 0.0f};
    emitter->position = position;
    emitter->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x0070E400
// FUNCTION: fn_07173
void CCurseOfCubeEffect::SpawnLoop() {
  switch (this->id) {
  case EF_NPC_CURSE_OF_RED_CUBE: {
    CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
    if (bottom) {
      bottom->Open("NPC_CURSE_OF_RED_CUBE\\npc_cur_r_cube\\npc_cur_r_cube_bottom_loop.str");
      bottom->m_loop = true;
      this->emitters.push_back(bottom);
    }
    CEZ2STRParticle* cube = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (cube) {
      cube->Open("NPC_CURSE_OF_RED_CUBE\\npc_cur_r_cube\\npc_cur_r_cube_loop.str");
      cube->m_loop = true;
      this->emitters.push_back(cube);
    }
    break;
  }
  case EF_NPC_CURSE_OF_BLUE_CUBE: {
    CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
    if (bottom) {
      bottom->Open("NPC_CURSE_OF_BLUE_CUBE\\npc_cur_b_cube\\npc_cur_b_cube_bottom_loop.str");
      bottom->m_loop = true;
      this->emitters.push_back(bottom);
    }
    CEZ2STRParticle* cube = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (cube) {
      cube->Open("NPC_CURSE_OF_BLUE_CUBE\\npc_cur_b_cube\\npc_cur_b_cube_loop.str");
      cube->m_loop = true;
      this->emitters.push_back(cube);
    }
    break;
  }
  }
}

// OFFSET: 0x0070E770
// FUNCTION: fn_07174
void CCurseOfCubeEffect::SpawnStart() {
  switch (this->id) {
  case EF_NPC_CURSE_OF_RED_CUBE: {
    CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
    CEZ2STRParticle* bottomEmitter = bottom;
    if (bottom) {
      bottom->Open("NPC_CURSE_OF_RED_CUBE\\npc_cur_r_cube\\npc_cur_r_cube_bottom_start.str");
      this->emitters.push_back(bottomEmitter);
    }
    CEZ2STRParticle* cube = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    CEZ2STRParticle* cubeEmitter = cube;
    if (cube) {
      cube->Open("NPC_CURSE_OF_RED_CUBE\\npc_cur_r_cube\\npc_cur_r_cube_start.str");
      this->emitters.push_back(cubeEmitter);
    }
    break;
  }
  case EF_NPC_CURSE_OF_BLUE_CUBE: {
    CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
    CEZ2STRParticle* bottomEmitter = bottom;
    if (bottom) {
      bottom->Open("NPC_CURSE_OF_BLUE_CUBE\\npc_cur_b_cube\\npc_cur_b_cube_bottom_start.str");
      this->emitters.push_back(bottomEmitter);
    }
    CEZ2STRParticle* cube = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    CEZ2STRParticle* cubeEmitter = cube;
    if (cube) {
      cube->Open("NPC_CURSE_OF_BLUE_CUBE\\npc_cur_b_cube\\npc_cur_b_cube_start.str");
      this->emitters.push_back(cubeEmitter);
    }
    break;
  }
  }
}

// OFFSET: 0x0070EB90
// FUNCTION: fn_07179
void CCurseOfCubeEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    CEZ2STRParticle* emitter = *it;
    if (IsEmitterAlive(*it)) {
      if (emitter) {
        const vector3d position = *&this->positionVector;
        const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
        vector3d viewPosition;
        TransformPoint(viewPosition, view, position);
        const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;

        viewPosition.x += this->viewOffsetX;
        viewPosition.y += this->viewOffsetY;
        viewPosition.z += this->viewOffsetZ;

        emitter->position = Transformed(inverse, viewPosition);
        emitter->Process(0.0f, 0.0f, 0.0f);
      }
      ++it;
    } else {
      FreeParticle(emitter);
      it = this->emitters.erase(it);
    }
  }

  if (this->spawnPhase == 1 && this->emitters.empty()) {
    this->SpawnLoop();
    if (!this->emitters.empty()) {
      this->spawnPhase = 2;
    }
  }
}

// OFFSET: 0x0070C750
// FUNCTION: fn_07136
void CSprArrowEffect::Open() {
  const vector3d* position = &this->positionVector;
  this->spriteParticle = static_cast<CSpriteParticle*>(CreateSpriteParticle(position, 0x101));
  if (!this->spriteParticle) {
    return;
  }

  CSpriteParticle* particle = this->spriteParticle;
  particle->effectId = this->id;
  particle->columnIndex = 0;
  particle->rowIndex = 0;
  particle->groupIndex = 1;
  this->spriteParticle->velocity = {0.0f, -10.0f, 0.0f};
  particle = this->spriteParticle;
  particle->position.x = position->x;
  particle->position.y = position->y;
  particle->position.z = position->z;
  this->startTick = static_cast<int>(timeGetTime());
  this->start.x = position->x;
  this->start.y = position->y;
  this->start.z = position->z;
}

struct CylinderEdge {
  /* 0000 */ vector3d bottom;
  /* 000C */ vector3d top;
};

struct CylinderSlice {
  /* 0000 */ double radius;
  /* 0008 */ double pitch;
  /* 0010 */ double height;

  CylinderEdge ComputePoints(double angle);
};

// OFFSET: 0x0070F800
// FUNCTION: fn_07190
__declspec(noinline) CylinderEdge CylinderSlice::ComputePoints(double angle) {
  const float baseZ = static_cast<float>(ClientSin(static_cast<float>(angle)) * this->radius);
  const float baseX = static_cast<float>(ClientCos(static_cast<float>(angle)) * this->radius);
  vector3d bottom;
  vector3d top;
  bottom = vector3d{baseX, 0.0f, baseZ};
  const double azimuthSine = ClientSin(static_cast<float>(angle));
  const double heightForZ = this->height;
  const double& projectedHeight = heightForZ * ClientCos(static_cast<float>(this->pitch));
  const double heightForY = this->height;
  const float offsetY = static_cast<float>(heightForY * -ClientSin(static_cast<float>(this->pitch)));
  const float offsetX =
      static_cast<float>(ClientCos(static_cast<float>(this->pitch)) * this->height * ClientCos(static_cast<float>(angle)));
  const float offsetZ = static_cast<float>(azimuthSine * projectedHeight);
  top = vector3d{offsetX + bottom.x, offsetY + bottom.y, offsetZ + bottom.z};
  return CylinderEdge{bottom, top};
}

// OFFSET: 0x0070FE30
// FUNCTION: fn_48563
void CCylinderEffect::UpdateParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  float& angle = particle->angle;
  const double baseAngle = angle;

  CylinderSlice slice;
  slice.radius = particle->scale;
  slice.pitch = static_cast<float>(particle->phaseParameter) / 180.0f * 3.141592f;
  slice.height = particle->animationParameter;

  const double offset = static_cast<double>(particle->columnIndex) * 0.29919925332069397 + baseAngle;
  const CylinderEdge front = slice.ComputePoints(offset);
  const CylinderEdge back = slice.ComputePoints(offset + 0.29919925332069397);

  particle->vertices[0].x = front.top.x;
  particle->vertices[0].y = front.top.y;
  particle->vertices[0].z = front.top.z;
  particle->vertices[2].x = front.bottom.x;
  particle->vertices[2].y = front.bottom.y;
  particle->vertices[2].z = front.bottom.z;
  particle->vertices[1].x = back.top.x;
  particle->vertices[1].y = back.top.y;
  particle->vertices[1].z = back.top.z;
  particle->vertices[3].x = back.bottom.x;
  particle->vertices[3].y = back.bottom.y;
  particle->vertices[3].z = back.bottom.z;

  angle = static_cast<float>(particle->speedParameter + baseAngle);
}

// OFFSET: 0x0070FC80
// FUNCTION: fn_07195
void CCylinderEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CParticle* emitter = *it;
    vector3d& position = emitter->position;
    position.x = this->position[0];
    position.y = this->position[1];
    position.z = this->position[2];
    if (!emitter) {
      continue;
    }

    CParticle* particle = emitter;
    float& angle = particle->angle;
    const double baseAngle = angle;

    CylinderSlice slice;
    slice.radius = particle->scale;
    slice.pitch = static_cast<float>(particle->phaseParameter) / 180.0f * 3.141592f;
    slice.height = particle->animationParameter;

    const double offset = static_cast<double>(particle->columnIndex) * 0.29919925332069397 + baseAngle;
    const CylinderEdge front = slice.ComputePoints(offset);
    const CylinderEdge back = slice.ComputePoints(offset + 0.29919925332069397);

    particle->vertices[0].x = front.top.x;
    particle->vertices[0].y = front.top.y;
    particle->vertices[0].z = front.top.z;
    particle->vertices[2].x = front.bottom.x;
    particle->vertices[2].y = front.bottom.y;
    particle->vertices[2].z = front.bottom.z;
    particle->vertices[1].x = back.top.x;
    particle->vertices[1].y = back.top.y;
    particle->vertices[1].z = back.top.z;
    particle->vertices[3].x = back.bottom.x;
    particle->vertices[3].y = back.bottom.y;
    particle->vertices[3].z = back.bottom.z;

    angle = static_cast<float>(particle->speedParameter + baseAngle);
  }
}

// OFFSET: 0x0070D160
// FUNCTION: fn_07146
void CSpriteMableEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    CSpriteParticle* particle = *it;
    const float yaw = particle->animationParameter += 0.02f;
    const float bob = particle->animationParameters[0] += 0.05f;

    const float offsetX = ClientSin(yaw) * 6.0f;
    const float offsetY = ClientSin(bob) * 3.0f - 6.0f;
    const float offsetZ = ClientCos(yaw) * 6.0f;
    const vector3d vectorValue = {offsetX + this->position[0], offsetY + this->position[1], offsetZ + this->position[2]};
    particle->position = vectorValue;

    int angle = static_cast<int>(static_cast<float>(static_cast<int>(yaw / 3.141592f * 180.0f) % 360) -
                                 g_modeMgr.GetGameMode()->camera->camera.yaw);
    if (angle < 0) {
      angle += 360;
    }

    const int frame = (angle - 75) / 30;
    particle->frame = frame < 0 ? frame + 12 : frame;
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x007180C0
// FUNCTION: fn_07289
void CGravityControlEffect::Close() {
  if (this->target) {
    FreeParticle(this->target);
    this->target = nullptr;
  }

  CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
  if (!actor) {
    return;
  }

  actor->placement.position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(actor->placement.position.x, actor->placement.position.z);
  actor->positionDelta.x = 0.0f;
  actor->positionDelta.y = 0.0f;
  actor->positionDelta.z = 0.0f;

  if (this->id == EF_GRAVITY_CONTROL) {
    CRenderObject* player = g_modeMgr.GetGameMode()->scene->player;
    const vector3d playerPosition = player->placement.position;
    g_soundMgr->PlayWave("effect\\t_공격력.wav", this->position[0] - playerPosition.x, 0.0f, this->position[2] - playerPosition.z, 250, 40, 1.0f, 0);
  }
}

// OFFSET: 0x007182E0
// FUNCTION: fn_07291
void CGravityControlEffect::OnProcess() {
  CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
  if (!actor) {
    return;
  }

  this->heightOffset = std::max(this->heightOffset - g_depthAverageHalf, this->minimumHeightOffset);

  CGameMode* mode = g_modeMgr.GetGameMode();
  const float z = actor->placement.position.z;
  const float x = actor->placement.position.x;
  const float height = mode->scene->terrain->Height(x, z);
  const int offset = static_cast<int>(this->heightOffset);
  const vector3d vectorValue = {0.0f, static_cast<float>(offset), 0.0f};
  actor->positionDelta.x = vectorValue.x;
  actor->positionDelta.z = vectorValue.z;
  actor->positionDelta.y = vectorValue.y;
  actor->placement.position.y = height + this->heightOffset;

  if (this->target) {
    this->target->Process(0.0f, 0.0f, 0.0f);
    CEZ2STRParticle* target = this->target;
    target->position.x = this->position[0];
    target->position.y = this->position[1];
    target->position.z = this->position[2];
    ++this->target->elapsedFrames;
  }
}

// OFFSET: 0x00717850
// FUNCTION: fn_07282
void CGaleStorm::SpawnArrow() {
  vector3d position = *&this->positionVector;
  const int spanX = this->count * 5 + 1;
  const int offsetX = spanX == 0 ? 0 : ClampedRandom(spanX);
  position.x = static_cast<float>(offsetX) - static_cast<float>(this->count * 5) * 0.5f + position.x;
  const int spanZ = this->count * 5 + 1;
  const int offsetZ = spanZ == 0 ? 0 : ClampedRandom(spanZ);
  position.z = static_cast<float>(offsetZ) - static_cast<float>(this->count * 5) * 0.5f + position.z;

  CEZ2STRParticle* arrow = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
  CEZ2STRParticle* arrowEmitter = arrow;
  if (arrow) {
    arrow->Load(std::string("galestorm\\galestorm_arrow\\galestorm_arrow.str"));
    this->emitters.push_back(arrowEmitter);
  }

  if (rand() % 7 == 0) {
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\WH_GALESTORM.wav", this->frame + 1, 0);
  }
}

// OFFSET: 0x00717B60
// FUNCTION: fn_07283
void CGaleStorm::SpawnStorm() {
  vector3d position = this->positionVector;
  const int spanX = this->count * 5 + 1;
  const int offsetX = spanX == 0 ? 0 : ClampedRandom(spanX);
  position.x = static_cast<float>(offsetX) - static_cast<float>(this->count * 5) * 0.5f + position.x;
  const int spanZ = this->count * 5 + 1;
  const int offsetZ = spanZ == 0 ? 0 : ClampedRandom(spanZ);
  position.z = static_cast<float>(offsetZ) - static_cast<float>(this->count * 5) * 0.5f + position.z;

  CEZ2STRParticle* storm = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
  if (storm) {
    storm->Load(std::string("galestorm\\galestorm\\galestorm.str"));
    this->emitters.push_back(storm);
  }
}

// OFFSET: 0x00717AD0
// FUNCTION: fn_49212
void CGaleStorm::SpawnEmitters() {
  const int frame = this->frame;
  if (frame <= this->effectLifetime) {
    if (0 == frame % (100 / this->count)) {
      this->SpawnStorm();
    }
    if (0 == frame % (30 / this->count)) {
      this->SpawnArrow();
    }
  }
}

// OFFSET: 0x00717ED0
// FUNCTION: fn_07287
void CGaleStorm::OnProcess() {
  this->SpawnEmitters();

  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    CEZ2STRParticle* emitter = *it;
    if (IsEmitterAlive(emitter) == true) {
      this->ProcessEmitter(*it);
      ++it;
    } else {
      FreeParticle(emitter);
      it = this->emitters.erase(it);
    }
  }
}

// OFFSET: 0x00718010
// FUNCTION: fn_48448
__forceinline void CGaleStorm::ProcessEmitter(CEZ2STRParticle* emitter) {
  if (emitter) {
    emitter->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x007181D0
// FUNCTION: fn_07290
void CGravityControlEffect::Open() {
  switch (this->id) {
  case EF_GRAVITY_CONTROL: {
    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (particle) {
      particle->m_loop = true;
      particle->Open("WL_TELEKINESIS_INTENSE.str");
      particle->InitParticleQuad(particle->vertices);
      this->target = particle;
    }
    break;
  }
  case EF_BLOCK_SEAL_GRAVITY_CONTROL:
    this->retained = 1;
    break;
  }
}

// OFFSET: 0x007188C0
// FUNCTION: fn_07298
void CHawkVumerangEffect::Open() {
  this->startTime = timeGetTime();
  this->targetPosition = this->positionVector;
  this->originPosition = this->sourcePositionVector;
  this->orbitCenter = Add(this->originPosition, this->targetPosition);
  this->orbitCenter = this->orbitCenter * 0.5f;

  const vector3d delta = Subtract(this->originPosition, this->targetPosition);
  this->orbitRadius = SquareRoot(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) * 0.5f;
  const vector3d arm = Subtract(this->targetPosition, this->orbitCenter);
  this->startAngle = std::acos(arm.x / this->orbitRadius);
  if (this->orbitCenter.z > this->targetPosition.z) {
    this->startAngle = 6.283184f - this->startAngle;
  }

  for (long long i = 0; i < this->count; ++i) {
    CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    particle->Open("hawkvumerang\\hawkvumerang\\hawkvumerang.str");
    particle->m_angle = 360.0f - static_cast<float>(this->startAngle) / 3.141592f * 180.0f;
    particle->m_loop = true;
    this->emitters.push_back(particle);
  }

  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\WH_HAWKBOOMERANG.wav", 0, 0);
}

// OFFSET: 0x00721AF0
// FUNCTION: fn_07379
void CRichsCoinEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];
    this->ProcessParticle(particle);
    ++particle->elapsedFrames;
  }

  for (auto it = this->coins.begin(); it != this->coins.end(); ++it) {
    CParticle* coin = *it;
    vector3d& coinPosition = (*it)->position;
    coinPosition.x = this->position[0];
    coinPosition.y = this->position[1];
    coinPosition.z = this->position[2];
    this->ProcessCoin(coin);
    ++coin->elapsedFrames;
  }
}

// OFFSET: 0x00721D80
// FUNCTION: fn_49213
void CRichsCoinEffect::ProcessCoin(CParticle* coin) {
  if (coin) {
    const float angle = coin->animationParameter + 0.015f;
    coin->animationParameter = angle;
    const float cosine = ClientCos(angle) * 7.0f;
    const float sine = ClientSin(angle) * 7.0f;
    const float z = cosine + this->position[2];
    const float x = sine + this->position[0];
    const float y = this->position[1] - 10.0f;
    coin->position.z = z;
    coin->position.y = y;
    coin->position.x = x;
  }
}

// OFFSET: 0x00721E10
// FUNCTION: fn_49214
void CRichsCoinEffect::ProcessParticle(CParticle* particle) {
  if (particle) {
    const float angle = particle->animationParameter + 0.015f;
    particle->animationParameter = angle;
    const float cosine = ClientCos(angle) * 7.0f;
    const float sine = ClientSin(angle) * 7.0f;
    const float z = cosine + this->position[2];
    const float x = sine + this->position[0];
    const float y = this->position[1] - 10.0f;
    particle->position.z = z;
    particle->position.x = x;
    particle->position.y = y;

    float degrees = angle / 3.141592f * 180.0f - g_modeMgr.GetGameMode()->camera->camera.yaw;
    if (degrees > 360.0f) {
      degrees = static_cast<float>(static_cast<int>(degrees) % 360);
    }
    while (degrees < 0.0f) {
      degrees += 360.0f;
    }

    const int frame = static_cast<int>(degrees / 36.0f);
    char name[256];
    std::sprintf(name, "effect\\rl_richs_coin_b\\rcoin%d.bmp", frame % 5 + 1);
    particle->SetTexture(name);
  }
}

// OFFSET: 0x007221C0
// FUNCTION: fn_07384
void CSavageImpactEffect::Open() {
  this->emitter = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  float fromReciprocalDepth = 0.0f;
  float toReciprocalDepth = 0.0f;
  this->offset = Subtract(this->sourcePositionVector, this->positionVector);

  float from[2];
  float to[2];
  g_renderer->ProjectViewport(this->position, g_modeMgr.GetGameMode()->camera->frame.view.values, &from[0], &from[1], &fromReciprocalDepth);
  g_renderer->ProjectViewport(this->sourcePosition, g_modeMgr.GetGameMode()->camera->frame.view.values, &to[0], &to[1], &toReciprocalDepth);

  const float dx = to[0] - from[0];
  const float dy = to[1] - from[1];
  const float length = SquareRoot(dy * dy + dx * dx);
  double angle = static_cast<float>(std::acos(static_cast<double>(dx / length))) / 3.141592f * 180.0f;
  if (from[1] > to[1]) {
    angle = 360.0 - angle;
  }

  this->emitter->Load(std::string("savage_impact\\savage_impact\\savage_impact.str"));
  this->emitter->m_angle = static_cast<float>(angle);
  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\SHC_SAVAGE_IMPACT.wav", 0, 0);
}

// OFFSET: 0x0070C550
// FUNCTION: fn_46569
const char* BulletName(int job) {
  switch (job) {
  case JT_DISGUISER:
  case JT_G_DISGUISER:
  case JT_SPIRIT_H_WATER_S:
  case JT_SPIRIT_H_WATER_L:
  case JT_SPIRIT_H_WATER_SL:
  case JT_SPIRIT_C_WATER_S:
  case JT_SPIRIT_C_WATER_L:
  case JT_SPIRIT_C_WATER_SL:
    return "canon_bullet";
  case JT_MD_PRI_RIGEL_AC:
  case JT_MD_PRI_RIGEL_ACS:
    return "RIGEL_BULLET";
  case JT_SPIRIT_I_WATER_S:
    return "phylla_bullet";
  case JT_SPIRIT_B_FLAME_M:
  case JT_SPIRIT_B_FLAME_L:
  case JT_SPIRIT_B_FLAME_SL:
    return "mg_corruption_root_h_bullet";
  case JT_SPIRIT_C_FLAME_L:
  case JT_SPIRIT_C_FLAME_SL:
  case JT_SPIRIT_R_FLAME_L:
  case JT_SPIRIT_R_FLAME_SL:
    return "mg_corruption_root_bullet";
  case JT_VR_MD_DREGG1:
    return "VR_MD_DREGG1_bullet";
  case JT_VR_MD_DREGG2:
    return "VR_MD_DREGG2_bullet";
  case JT_EP21_YORKER_B:
    return "EP21_YORKER_Bullet";
  case JT_EP21_YOSTER_D:
    return "EP21_YOSTER_D_bullet";
  case JT_EP21_YOSTER_E:
    return "EP21_YOSTER_E_bullet";
  case JT_VIOLEN:
  case JT_CP_VIOLEN:
    return "violen_bullet";
  case JT_EP21_YORMI_B:
  case JT_EP21_YORMI_B_H:
    return "EP21_YORMI_bullet";
  case JT_EP21_YORDOS_A:
  case JT_G_EP21_YORDOS_A:
  case JT_EP21_YORDOS_A_H:
    return "EP21_YORDOS_Bullet";
  case JT_EP21_YOSCOPUS_B:
  case JT_EP21_YOSCOPUS_B_H:
    return "EP21_YOSCOPUS_Bullet";
  case JT_CH1_SHADOW_JAILER:
    return "CH1_SHADOW_JAILER_bullet";
  case JT_CH1_SCABIOSA:
    return "CH1_SCABIOSA_bullet";
  case JT_CH1_LOBELIA:
    return "CH1_LOBELIA_bullet";
  default:
    return "skel_archer_arrow";
  }
}
