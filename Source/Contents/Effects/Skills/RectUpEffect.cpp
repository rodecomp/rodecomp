#include "Contents/Effects/Skills/RectUpEffect.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace {
// INLINED
__forceinline int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}
}

// OFFSET: 0x00709F50
// FUNCTION: fn_07096
CRectUpEffect::CRectUpEffect() : CEffect(EF_POWER_OF_GAIA) {
}

// OFFSET: 0x00709FF0
// FUNCTION: fn_46073
__declspec(noinline) CRectUpEffect::~CRectUpEffect() {
}

// OFFSET: 0x0070A410
// FUNCTION: fn_07100
void CRectUpEffect::InitEvents() {
  if (this->id == EF_POWER_OF_GAIA) {
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\EF_FireWall.wav", 0, 0);
  }
}

// OFFSET: 0x0070A430
// FUNCTION: fn_07101
bool CRectUpEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x0070A440
// FUNCTION: fn_07102
void CRectUpEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* const particle = *it;
    const float* origin = this->position;
    vector3d position = {origin[0], origin[1], origin[2]};
    position += particle->offset;
    particle->position = position;

    particle->angleParameter += particle->angleParameter + 1 < 360 ? 1 : -359;
    if (particle->elapsedFrames > this->particleLifetime) {
      int alpha = particle->alpha - 2;
      if (alpha < 0) {
        alpha = 0;
      }
      particle->alpha = alpha;
    }

    float height = particle->speedParameter * g_sinTable[particle->angleParameter] * 0.35f + particle->speedParameter * 0.65f;
    if (particle->elapsedFrames < 90) {
      height *= g_sinTable[particle->elapsedFrames];
    }
    particle->animationParameter = height;
    this->ProcessParticle(particle);

    {
      matrix rotation;
      rotation.Identity();
      rotation.AppendYRotation(g_modeMgr.GetGameMode()->camera->camera.yaw / -180.0f * 3.141592f);
      ++particle->elapsedFrames;
      particle->transform = rotation;
    }
  }
}

// OFFSET: 0x0070A700
// FUNCTION: fn_07103
void CRectUpEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    if (particle) {
      const int previous = particle->columnIndex;
      const int angle = static_cast<int>(particle->angle) % 360;
      const float x = particle->scale * g_cosTable[angle];
      const float z = particle->scale * g_sinTable[angle];
      const float height = particle->animationParameter;

      EffectPoint edge[2];
      edge[0].x = x;
      edge[0].y = 0.0f;
      edge[0].z = z;
      edge[1].x = x;
      edge[1].y = -height;
      edge[1].z = z;

      particle->vertices[1].x = edge[1].x;
      particle->vertices[1].y = edge[1].y;
      particle->vertices[1].z = edge[1].z;
      particle->vertices[3].x = edge[0].x;
      particle->vertices[3].y = edge[0].y;
      particle->vertices[3].z = edge[0].z;
      if (previous) {
        particle->vertices[0].x = this->previousEdge[1].x;
        particle->vertices[0].y = this->previousEdge[1].y;
        particle->vertices[0].z = this->previousEdge[1].z;
        particle->vertices[2].x = this->previousEdge[0].x;
        particle->vertices[2].y = this->previousEdge[0].y;
        particle->vertices[2].z = this->previousEdge[0].z;
      }
      this->previousEdge[0].x = edge[0].x;
      this->previousEdge[0].y = edge[0].y;
      this->previousEdge[0].z = edge[0].z;
      this->previousEdge[1].x = edge[1].x;
      this->previousEdge[1].y = edge[1].y;
      this->previousEdge[1].z = edge[1].z;

      if (previous) {
        particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
      }
    }
  }
}

// OFFSET: 0x0070AA30
// FUNCTION: fn_07104
void CRectUpEffect::ProcessParticle(CParticle* particle) {
  if (particle && this->id == EF_POWER_OF_GAIA) {
    particle->phaseParameter += particle->phaseParameter + 1 < 360 ? 1 : -359;
    const int base = particle->effectParameter;
    particle->SetColor(255, 255, static_cast<short>(g_sinTable[particle->phaseParameter] * 100.0f + static_cast<float>(base)));
  }
}

// OFFSET: 0x0070AAA0
// FUNCTION: fn_07105
void CRectUpEffect::InitParticle(CParticle* particle) {
  if (particle && this->id == EF_POWER_OF_GAIA) {
    particle->SetTexture("effect\\ring_yellow.tga");
  }
}

// OFFSET: 0x0070A220
// FUNCTION: fn_07098
void CRectUpEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }
  this->particles.clear();
}

// OFFSET: 0x0070A260
// FUNCTION: fn_07099
void CRectUpEffect::Open() {
  if (this->id != EF_POWER_OF_GAIA) {
    return;
  }

  this->particleLifetime = 1880;
  for (int z = -5; z < 10; z += 5) {
    for (int x = -5; x < 10; x += 5) {
      int index = 0;
      int angle = 45;
      [&]() {
        while (angle <= 405) {
          CParticle* particle = CreateParticle(&this->positionVector, 5);
          if (!particle) {
            angle += 90;
            ++index;
            continue;
          }

          particle->offsetY = 0.0f;
          particle->offsetX = static_cast<float>(x);
          particle->offsetZ = static_cast<float>(z);
          particle->effectId = this->id;
          particle->columnIndex = index;
          particle->rowIndex = 0;
          particle->groupIndex = 1;
          particle->angleParameter = ClampedRandom(360);
          particle->angle = static_cast<float>(angle);
          particle->animationParameter = 0.0f;
          if (this->id == EF_POWER_OF_GAIA) {
            particle->speedParameter = 16.0f;
            particle->alpha = 120;
            particle->scale = 3.5f;
            const int shade = ClampedRandom(50) + 100;
            particle->effectParameter = shade;
            particle->phaseParameter = 0;
          }
          this->InitParticle(particle);
          particle->InitParticleQuad(particle->vertices);
          this->particles.push_back(particle);
          angle += 90;
          ++index;
        }
      }();
    }
  }
}

// OFFSET: 0x0070A8B0
// FUNCTION: fn_46181
void CRectUpEffect::RenderParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int previous = particle->columnIndex;
  const int angle = static_cast<int>(particle->angle) % 360;
  const float x = particle->scale * g_cosTable[angle];
  const float z = particle->scale * g_sinTable[angle];
  const float height = particle->animationParameter;

  EffectPoint edge[2];
  edge[0].x = x;
  edge[0].y = 0.0f;
  edge[0].z = z;
  edge[1].x = x;
  edge[1].y = -height;
  edge[1].z = z;

  particle->vertices[1].x = edge[1].x;
  particle->vertices[1].y = edge[1].y;
  particle->vertices[1].z = edge[1].z;
  particle->vertices[3].x = edge[0].x;
  particle->vertices[3].y = edge[0].y;
  particle->vertices[3].z = edge[0].z;
  if (previous) {
    particle->vertices[0].x = this->previousEdge[1].x;
    particle->vertices[0].y = this->previousEdge[1].y;
    particle->vertices[0].z = this->previousEdge[1].z;
    particle->vertices[2].x = this->previousEdge[0].x;
    particle->vertices[2].y = this->previousEdge[0].y;
    particle->vertices[2].z = this->previousEdge[0].z;
  }
  this->previousEdge[0].x = edge[0].x;
  this->previousEdge[0].y = edge[0].y;
  this->previousEdge[0].z = edge[0].z;
  this->previousEdge[1].x = edge[1].x;
  this->previousEdge[1].y = edge[1].y;
  this->previousEdge[1].z = edge[1].z;

  if (previous) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x0070A5D0
// FUNCTION: fn_46182
void CRectUpEffect::UpdateParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int elapsed = particle->elapsedFrames;
  int& phase = particle->angleParameter;
  phase += phase + 1 < 360 ? 1 : -359;
  if (elapsed > this->particleLifetime) {
    int alpha = particle->alpha - 2;
    if (alpha < 0) {
      alpha = 0;
    }
    particle->alpha = alpha;
  }

  float height = particle->speedParameter * g_sinTable[phase] * 0.35f + particle->speedParameter * 0.65f;
  if (elapsed < 90) {
    height *= g_sinTable[elapsed];
  }
  particle->animationParameter = height;
  this->ProcessParticle(particle);

  matrix rotation;
  std::memcpy(rotation.values, g_identityMatrix, sizeof(rotation.values));
  rotation.AppendYRotation(g_modeMgr.GetGameMode()->camera->camera.yaw / -180.0f * 3.141592f);
  particle->transform = rotation;
}

// OFFSET: 0x0070A0D0
// FUNCTION: fn_46183
void CRectUpEffect::UpdateParticlePositions(float x, float y, float z) {
  int index = 0;
  for (int angle = 45; angle <= 405; angle += 90, ++index) {
    CParticle* particle = CreateParticle(&this->positionVector, 5);
    if (!particle) {
      continue;
    }

    particle->offsetX = x;
    particle->offsetY = y;
    particle->offsetZ = z;
    particle->effectId = this->id;
    particle->columnIndex = index;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->angleParameter = ClampedRandom(360);
    particle->angle = static_cast<float>(angle);
    particle->animationParameter = 0.0f;
    if (this->id == EF_POWER_OF_GAIA) {
      particle->speedParameter = 16.0f;
      particle->alpha = 120;
      particle->scale = 3.5f;
      particle->effectParameter = ClampedRandom(50) + 100;
      particle->phaseParameter = 0;
    }
    this->InitParticle(particle);
    particle->InitParticleQuad(particle->vertices);
    this->particles.push_back(particle);
  }
}

