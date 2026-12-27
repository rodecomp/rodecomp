#include "Contents/Effects/Skills/AcidifiedThrow.h"
#include "Contents/Effects/Skills/ThrowEffects.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>

namespace {
// INLINED
bool IsParticleActive(const CEZ2STRParticle* particle) {
  if (0.0f == particle->life) {
    return true;
  }
  return particle->life * 60.0f > static_cast<float>(particle->elapsedFrames);
}
}

// INLINED
static vector3d TransformPoint(const matrix& m, const vector3d& p) {
  vector3d result;
  result.x = p.x * m.values[0] + p.y * m.values[3] + p.z * m.values[6] + m.values[9];
  result.y = p.x * m.values[1] + p.y * m.values[4] + p.z * m.values[7] + m.values[10];
  result.z = p.x * m.values[2] + p.y * m.values[5] + p.z * m.values[8] + m.values[11];
  return result;
}

// OFFSET: 0x006F3540
// FUNCTION: fn_06821
CAcidifiedThrow::CAcidifiedThrow() : CEffect(EF_NONE) {
}

// OFFSET: 0x006F35C0
// FUNCTION: fn_46014
CAcidifiedThrow::~CAcidifiedThrow() {
}

// OFFSET: 0x006F3680
// FUNCTION: fn_46015
vector3d CAcidifiedThrow::PointOnCurve(vector3d start, vector3d control, vector3d end, float t) {
  const float oneMinusT = 1.0f - t;
  const vector3d first = start * static_cast<float>(std::pow(static_cast<double>(1.0f - t), 2.0));
  const vector3d third = end * static_cast<float>(std::pow(static_cast<double>(t), 2.0));
  const vector3d second = control * ((t + t) * oneMinusT);
  return vector3d{second.x + third.x + first.x, second.y + third.y + first.y, second.z + third.z + first.z};
}

// OFFSET: 0x006F3750
// FUNCTION: fn_06823
void CAcidifiedThrow::Close() {
  if (this->projectileEmitter) {
    FreeParticle(this->projectileEmitter);
    this->projectileEmitter = nullptr;
  }

  for (__int64 i = 0; i < 3; ++i) {
    if (this->impactEmitters[i]) {
      FreeParticle(this->impactEmitters[i]);
      this->impactEmitters[i] = nullptr;
    }
  }
}

// OFFSET: 0x006F37D0
// FUNCTION: fn_06824
void CAcidifiedThrow::Open() {
  this->projectileEmitter = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  this->impactEmitters[0] = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  this->impactEmitters[1] = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  this->impactEmitters[2] = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));

  if (!this->projectileEmitter || !this->impactEmitters[0] || !this->impactEmitters[1] || !this->impactEmitters[2]) {
    return;
  }

  switch (this->id) {
  case EF_ACIDIFIED_ZONE_FIRE:
    this->projectileEmitter->Load("acidified_zone_fire\\acidified_zone_fire_c\\acidified_zone_fire_c.str");
    this->impactEmitters[0]->Load("acidified_zone_fire\\acidified_zone_fire_b\\acidified_zone_fire_b.str");
    this->impactEmitters[1]->Load("acidified_zone_fire\\acidified_zone_fire_b_bottom\\acidified_zone_fire_b_bottom.str");
    this->impactEmitters[2]->Load("acidified_zone_fire\\acidified_zone_fire_water\\acidified_zone_fire_water.str");
    break;

  case EF_ACIDIFIED_ZONE_WATER:
    this->projectileEmitter->Load("acidified_zone_water\\acidified_zone_water_c\\acidified_zone_water_c.str");
    this->impactEmitters[0]->Load("acidified_zone_water\\acidified_zone_water_b\\acidified_zone_water_b.str");
    this->impactEmitters[1]->Load("acidified_zone_water\\acidified_zone_water_b_bottom\\acidified_zone_water_b_bottom.str");
    this->impactEmitters[2]->Load("acidified_zone_water\\acidified_zone_water_water\\acidified_zone_water_water.str");
    break;

  case EF_ACIDIFIED_ZONE_WIND:
    this->projectileEmitter->Load("acidified_zone_wind\\acidified_zone_wind_c\\acidified_zone_wind_c.str");
    this->impactEmitters[0]->Load("acidified_zone_wind\\acidified_zone_wind_b\\acidified_zone_wind_b.str");
    this->impactEmitters[1]->Load("acidified_zone_wind\\acidified_zone_wind_b_bottom\\acidified_zone_wind_b_bottom.str");
    this->impactEmitters[2]->Load("acidified_zone_wind\\acidified_zone_wind_water\\acidified_zone_wind_water.str");
    break;

  case EF_ACIDIFIED_ZONE_GROUND:
    this->projectileEmitter->Load("acidified_zone_ground\\acidified_zone_ground_c\\acidified_zone_ground_c.str");
    this->impactEmitters[0]->Load("acidified_zone_ground\\acidified_zone_ground_b\\acidified_zone_ground_b.str");
    this->impactEmitters[1]->Load("acidified_zone_ground\\acidified_zone_ground_b_bottom\\acidified_zone_ground_b_bottom.str");
    this->impactEmitters[2]->Load("acidified_zone_ground\\acidified_zone_ground_water\\acidified_zone_ground_water.str");
    break;

  default:
    break;
  }

  this->projectileEmitter->m_loop = 1;
  this->impactPosition.x = 0.0f;
  this->impactPosition.y = 0.0f;
  this->impactPosition.z = 0.0f;
  this->trajectoryTime = 1.0f;
  this->active = true;
}

// OFFSET: 0x006F3F90
// FUNCTION: fn_06825
bool CAcidifiedThrow::IsAlive() {
  return this->active;
}

// OFFSET: 0x006F3FA0
// FUNCTION: fn_06826
void CAcidifiedThrow::OnProcess() {
  CRenderObject* actor = FindRenderObject(this->actor);
  if (!actor) {
    this->active = false;
    return;
  }

  CRenderObject* sourceActor = FindRenderObject(this->sourceActor);
  if (sourceActor) {
    this->impactPosition = sourceActor->placement.position;
  }

  if (this->projectileEmitter) {
    const vector3d actorPos = actor->placement.position;
    const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;

    vector3d actorView = TransformPoint(view, actorPos);
    float targetViewX = this->impactPosition.y * view.values[3];
    targetViewX += this->impactPosition.x * view.values[0];
    targetViewX += this->impactPosition.z * view.values[6];
    targetViewX += view.values[9];

    matrix rotation;
    if (targetViewX >= actorView.x) {
      rotation.MakeYRotation(4.1887894f);
    } else {
      rotation.MakeYRotation(2.0943947f);
    }

    actorView.y -= g_projectionDepthOffset;

    const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
    const vector3d world = TransformPoint(inverse, actorView);

    float& time = this->trajectoryTime;
    time -= 0.07f;

    const vector3d delta{this->impactPosition.x - world.x, this->impactPosition.y - world.y, this->impactPosition.z - world.z};
    float distSq = delta.y * delta.y;
    distSq += delta.x * delta.x;
    distSq += delta.z * delta.z;
    const float length = SquareRoot(distSq);
    const float inverseDist = 1.0f / SquareRoot(distSq);
    const vector3d offset{delta.x * inverseDist * length, delta.y * inverseDist * length, delta.z * inverseDist * length};
    const vector3d rotated = TransformPoint(rotation, offset);
    const vector3d control{this->impactPosition.x + rotated.x, this->impactPosition.y + rotated.y, this->impactPosition.z + rotated.z};

    this->projectileEmitter->position = this->PointOnCurve(this->impactPosition, control, world, this->trajectoryTime);

    this->projectileEmitter->Process(0.0f, 0.0f, 0.0f);

    if (!(this->trajectoryTime <= 0.0f)) {
      return;
    }

    FreeParticle(this->projectileEmitter);
    this->projectileEmitter = nullptr;

    CRenderObject* player = g_modeMgr.GetGameMode()->scene->player;
    float soundX = player->placement.position.x - this->impactPosition.x;
    float soundZ = player->placement.position.z - this->impactPosition.z;

    g_soundMgr->PlayWave("effect\\BO_ACIDIFIED_ZONE.wav", soundX, 0.0f, soundZ, 250, 40, 1.0f, 0);

    switch (this->id) {
    case EF_ACIDIFIED_ZONE_FIRE:
      g_soundMgr->PlayWave("effect\\BO_ACIDIFIED_ZONE_FIRE.wav", soundX, 0.0f, soundZ, 250, 40, 1.0f, 0);
      return;
    case EF_ACIDIFIED_ZONE_WATER:
      g_soundMgr->PlayWave("effect\\BO_ACIDIFIED_ZONE_WATER.wav", soundX, 0.0f, soundZ, 250, 40, 1.0f, 0);
      return;
    case EF_ACIDIFIED_ZONE_WIND:
      g_soundMgr->PlayWave("effect\\BO_ACIDIFIED_ZONE_WIND.wav", soundX, 0.0f, soundZ, 250, 40, 1.0f, 0);
      return;
    case EF_ACIDIFIED_ZONE_GROUND:
      g_soundMgr->PlayWave("effect\\BO_ACIDIFIED_ZONE_GROUND.wav", soundX, 0.0f, soundZ, 250, 40, 1.0f, 0);
      return;
    default:
      return;
    }
  }

  __int64 activeCount = 0;
  for (__int64 i = 0; i < 3; ++i) {
    if (this->impactEmitters[i]) {
      if (IsParticleActive(this->impactEmitters[i]) != true) {
        FreeParticle(this->impactEmitters[i]);
        this->impactEmitters[i] = nullptr;
      } else {
        vector3d position = this->impactPosition;
        position.x -= g_projectionDepthNumerator;
        position.y -= 14.0f;
        this->impactEmitters[i]->position = position;
        this->impactEmitters[i]->Process(0.0f, 0.0f, 0.0f);
        ++activeCount;
      }
    }
  }

  if (0 == activeCount) {
    this->active = false;
  }
}

// OFFSET: 0x006F4790
// FUNCTION: fn_06827
void CAcidifiedThrow::Render() {
  if (this->projectileEmitter) {
    this->projectileEmitter->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
    return;
  }

  for (__int64 i = 0; i < 3; ++i) {
    if (this->impactEmitters[i]) {
      this->impactEmitters[i]->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
    }
  }
}

// OFFSET: 0x00B7D810
// FUNCTION: fn_19233
void CThrowItemEffect::InitSpinParticle(CParticle* particle) {
  this->effectLifetime = 200;
  this->arcHeight = 1.0f;
  particle->scale = 2.0f;
  particle->SetColor(255, 200, 255);
  particle->angle = 330.0f;
  particle->speedParameter = 3.0f;
  particle->alpha = 255;
  const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
  particle->offsetX = offset.x;
  particle->offsetY = offset.y;
  particle->offsetZ = offset.z;
  particle->destinationBlend = 6;
}
