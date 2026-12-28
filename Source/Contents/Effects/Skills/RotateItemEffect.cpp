#include "Contents/Effects/Skills/RotateItemEffect.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/World/World.h"
#include "Utility/Math/AffineMatrix.h"

#include <cstring>

// OFFSET: 0x00B73840
// FUNCTION: fn_19146
CRotateItemEffect::CRotateItemEffect() : CEffect(EF_NONE), alpha(0), angle(0) {
}

// OFFSET: 0x00B738D0
// FUNCTION: fn_46069
CRotateItemEffect::~CRotateItemEffect() {
}

// OFFSET: 0x00B739B0
// FUNCTION: fn_19148
void CRotateItemEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B739F0
// FUNCTION: fn_19149
void CRotateItemEffect::Open() {
  for (int index = 0; index < 4; ++index) {
    CParticle* particle = CreateParticle(&this->positionVector, 5);
    if (!particle) {
      continue;
    }

    particle->effectId = this->id;
    int* indices = &particle->groupIndex;
    indices[1] = index;
    indices[2] = 0;
    indices[0] = 1;
    particle->SetTexture("유저인터페이스\\item\\쿠나이_독.bmp");
    particle->scale = 2.5f;
    particle->SetColor(255, 200, 255);
    particle->angle = 360.0f;
    particle->speedParameter = 0.4f;
    particle->alpha = 255;
    particle->animationParameter = 13.0f;
    particle->destinationBlend = 6;
    this->particles.push_back(particle);
  }
}

// OFFSET: 0x00B73AC0
// FUNCTION: fn_19150
bool CRotateItemEffect::IsAlive() {
  return !this->IsFinished();
}

// INLINED
template <int Site>
static inline void AdvanceParticleAngle(CRotateItemEffect* self, CParticle* particle) {
  float& particleAngle = particle->angle;
  if (particle->columnIndex == 0) {
    particleAngle = static_cast<float>(static_cast<int>(particle->speedParameter * 45.0f + particleAngle) % 360);
    if (self->id != EF_ROTATE_HUUMARANKA) {
      if (CRenderObject* object = FindRenderObject(self->actor)) {
        object->render.angle = static_cast<float>(static_cast<int>(particle->speedParameter * 45.0f + object->render.angle) % 360);
      }
    }
  } else {
    self->alpha -= particle->columnIndex != 1 ? 25 : 150;
    particle->alpha = self->alpha;
    particleAngle = self->angle;
  }
}

// INLINED
template <int Site>
static inline void PositionParticle(CRotateItemEffect* self, CParticle* particle) {
  const int index = static_cast<int>(particle->angle);
  const float radius = particle->animationParameter;
  particle->offset = vector3d{radius * g_cosTable[index], -8.0f, radius * g_sinTable[index]};
  self->angle = static_cast<float>(static_cast<int>(particle->angle - 5.0f) % 360);
  self->alpha = particle->alpha;
}

// INLINED
template <int Site>
static inline void BuildParticleTransform(CParticle* particle) {
  if (particle->alpha > 0) {
    matrix rotation;
    rotation.Identity();
    CGameMode* mode = g_modeMgr.GetGameMode();
    rotation.MakeXRotation(mode->camera->camera.pitch / 180.0f * 3.141592f);
    rotation.AppendYRotation(static_cast<int>(particle->angle + 45.0f) % 360 / 180.0f * 3.141592f);
    matrix scale;
    scale.Identity();
    scale.SetScale(particle->scale, particle->scale, 1.0f);
    matrix translate;
    translate.Identity();
    translate.MakeTranslate(particle->offsetX, particle->offsetY, particle->offsetZ);
    matrix first;
    first.Compose(scale, rotation);
    matrix result;
    result.Compose(first, translate);
    particle->transform = result;
  }
}

// OFFSET: 0x00B73E20
// FUNCTION: fn_46070
void CRotateItemEffect::UpdateParticle(CParticle* particle) {
  if (particle && this->frame >= 5) {
    AdvanceParticleAngle<1>(this, particle);
    PositionParticle<1>(this, particle);
    BuildParticleTransform<1>(particle);
  }
}

// OFFSET: 0x00B73AD0
// FUNCTION: fn_19151
void CRotateItemEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    particle->position = this->positionVector;
    if (particle && this->frame >= 5) {
      AdvanceParticleAngle<0>(this, particle);
      PositionParticle<0>(this, particle);
      BuildParticleTransform<0>(particle);
    }
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B74170
// FUNCTION: fn_46071
void CRotateItemEffect::RenderParticle(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x00B74110
// FUNCTION: fn_19152
void CRotateItemEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}
