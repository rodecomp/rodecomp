#include "Contents/Effects/Skills/MappillarEffect.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstring>

// OFFSET: 0x00B4B890
// FUNCTION: fn_45988
CMappillarEffect::CMappillarEffect()
    : CEffect(EF_MAPPILLAR2) {
}

// OFFSET: 0x00B4B930
// FUNCTION: fn_45989
__declspec(noinline) CMappillarEffect::~CMappillarEffect() {
}

// INLINED
static void SetIndices(CParticle* particle, int effectId, int column, int row, int group) {
  particle->effectId = effectId;
  particle->columnIndex = column;
  particle->rowIndex = row;
  particle->groupIndex = group;
}

// INLINED
template <bool copyOuter>
static __forceinline void UpdateParticleInlined(CMappillarEffect* effect, CParticle* particle) {
  if (!particle) {
    return;
  }

  const float speed = particle->speedParameter;
  int angle = static_cast<int>(static_cast<float>(static_cast<int>(static_cast<float>(particle->angleParameter) / 20.0f) * particle->columnIndex) + particle->angle) % 360;
  if (particle->columnIndex == 20) {
    angle = static_cast<int>(particle->angle);
  }

  const int tilt = particle->phaseParameter;
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float spread = speed * g_cosTable[tilt];
  const float height = speed * g_sinTable[tilt];
  const float spreadX = spread * cosine;
  const float spreadZ = spread * sine;

  EffectPoint points[2];
  points[0].x = particle->scale * cosine;
  points[0].y = 0.0f;
  points[0].z = particle->scale * sine;
  if (copyOuter) {
    points[1] = points[0];
    points[1].x += spreadX;
    points[1].y -= height;
    points[1].z += spreadZ;
  } else {
    points[1].x = points[0].x + spreadX;
    points[1].y = points[0].y - height;
    points[1].z = points[0].z + spreadZ;
  }

  if (particle->columnIndex >= 1 && particle->columnIndex <= 20) {
    particle->vertices[1].x = points[1].x;
    particle->vertices[1].y = points[1].y;
    particle->vertices[1].z = points[1].z;
    particle->vertices[3].x = points[0].x;
    particle->vertices[3].y = points[0].y;
    particle->vertices[3].z = points[0].z;
    particle->vertices[0].x = effect->lastPoints[1].x;
    particle->vertices[0].y = effect->lastPoints[1].y;
    particle->vertices[0].z = effect->lastPoints[1].z;
    particle->vertices[2].x = effect->lastPoints[0].x;
    particle->vertices[2].y = effect->lastPoints[0].y;
    particle->vertices[2].z = effect->lastPoints[0].z;
  }

  for (int i = 0; i < 2; ++i) {
    effect->lastPoints[i].x = points[i].x;
    effect->lastPoints[i].y = points[i].y;
    effect->lastPoints[i].z = points[i].z;
  }
}

// OFFSET: 0x00B4BA10
// FUNCTION: fn_45990
void CMappillarEffect::UpdateParticle(CParticle* particle) {
  UpdateParticleInlined<true>(this, particle);
}

// OFFSET: 0x00B4BBB0
// FUNCTION: fn_18955
void CMappillarEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B4BBF0
// FUNCTION: fn_18956
void CMappillarEffect::Open() {
  for (int ring = 0; ring < 4; ++ring) {
    for (int segment = 0; segment <= 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      particle->SetTexture("effect\\ring_blue.tga");
      SetIndices(particle, this->id, segment, ring, 1);
      this->InitializeParticle(particle);
      this->particles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B4BE90
// FUNCTION: fn_46193
__forceinline void CMappillarEffect::InitializeParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  particle->alpha = 70;
  particle->SetColor(100, 100, 255);
  particle->angleParameter = 360;
  particle->speedParameter = 120.0f;
  particle->phaseParameter = 89;
  const int row = particle->rowIndex;
  particle->angle = static_cast<float>(row * 90);
  particle->scale = static_cast<float>(row) * 0.5f + 11.0f;
  particle->animationValues[row] = 0.0f;
  particle->elapsedFrames = particle->rowIndex * 30;

  UpdateParticleInlined<false>(this, particle);
}

// OFFSET: 0x00B4C0B0
// FUNCTION: fn_18957
bool CMappillarEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00B4C0C0
// FUNCTION: fn_18958
void CMappillarEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = particle->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];
    this->UpdateParticleTransform(particle);
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B4C2F0
// FUNCTION: fn_46194
__forceinline void CMappillarEffect::UpdateParticleTransform(CParticle* particle) {
  if (!particle) {
    return;
  }
  if (particle->rowIndex != 3 || particle->columnIndex != 21 || particle->elapsedFrames <= 999) {
    const int frame = particle->elapsedFrames;
    const int angle = static_cast<int>(particle->angle - static_cast<float>(frame));
    if (frame >= 800) {
      const float speed = particle->speedParameter - 1.0f;
      particle->speedParameter = speed < 0.0f ? 0.0f : speed;
    }

    if (frame < 200) {
      particle->animationParameter = 0.0f;
    } else if (frame <= 290) {
      particle->animationParameter = g_sinTable[frame - 200] * particle->speedParameter;
    } else {
      particle->animationParameter = particle->speedParameter;
    }

    if (particle->animationParameter < 0.0f) {
      particle->animationParameter = 0.0f;
    }

    matrix rotation;
    std::memcpy(rotation.values, g_identityMatrix, sizeof(rotation.values));
    rotation.MakeYRotation(static_cast<float>(angle) / 180.0f * 3.141592f);
    matrix scale;
    std::memcpy(scale.values, g_identityMatrix, sizeof(scale.values));
    scale.SetScale(1.0f, particle->animationParameter / 100.0f * 1.1f, 1.0f);
    const matrix first = rotation;
    rotation.Compose(first, scale);
    particle->transform = rotation;
  }
}

// OFFSET: 0x00B4C4C0
// FUNCTION: fn_18959
void CMappillarEffect::Render() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    this->RenderParticle(particle);
  }
}

// OFFSET: 0x00B4C560
// FUNCTION: fn_46195
__forceinline void CMappillarEffect::RenderParticle(CParticle* particle) {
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
  quad.left = static_cast<float>(texPart - 1) / 21.0f;
  quad.right = static_cast<float>(texPart) / 21.0f;
  particle->Render(quad);
}
