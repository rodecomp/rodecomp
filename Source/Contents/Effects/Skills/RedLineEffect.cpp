#include "Contents/Effects/Skills/RedLineEffect.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>

namespace {
// INLINED
__forceinline int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}

// INLINED
void SetSegment(CParticle* particle, int effectId, int row, int segment) {
  particle->rowIndex = row;
  particle->effectId = effectId;
  particle->columnIndex = segment;
}
}

// OFFSET: 0x00B715F0
// FUNCTION: fn_46049
CRedLineEffect::CRedLineEffect() : CEffect(EF_REDLINE) {
}

// OFFSET: 0x00B71690
// FUNCTION: fn_46050
CRedLineEffect::~CRedLineEffect() {
}

// OFFSET: 0x00B71770
// FUNCTION: fn_19134
void CRedLineEffect::CreateLines(int layer) {
  for (int row = 0; row < 4; ++row) {
    const int life = ClampedRandom(40) + 60;
    const float scale = static_cast<float>(ClampedRandom(11)) * 0.015f + 0.15f;
    const short direction = static_cast<short>(ClampedRandom(360));
    const float directionX = g_cosTable[direction] * 5.0f;
    const float directionZ = g_sinTable[direction] * 5.0f;

    for (int segment = 0; segment <= 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (particle) {
        particle->SetTexture("effect\\ring_red.tga");
        SetSegment(particle, this->id, row, segment);
        particle->groupIndex = 3;
        particle->angleParameter = 360;
        particle->angle = static_cast<float>(row * 90);
        particle->alpha = 150;
        particle->speedParameter = 120.0f;
        particle->phaseParameter = 90;
        particle->scale = scale;
        particle->offsetX = directionX;
        particle->offsetZ = directionZ;
        particle->offsetY = 0.0f;
        particle->elapsedFrames = life;
        particle->animationParameter = static_cast<float>(layer);
        particle->InitParticleQuad(particle->vertices);
        this->lines.push_back(particle);
      }
    }
  }
}

// INLINED
__forceinline void CRedLineEffect::UpdateSegmentVerticesCore(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int age = particle->elapsedFrames;
  const int segment = particle->columnIndex;
  float width;

  if (age < 100) {
    width = 0.0f;
  } else if (age <= 115) {
    width = g_sinTable[(age - 100) * 6] * particle->speedParameter;
  } else {
    width = particle->speedParameter;
  }

  width = std::max(width, 0.0f);

  const int step = static_cast<int>(static_cast<float>(particle->angleParameter) / 20.0f);
  const int angle = static_cast<int>(static_cast<float>(step * segment) + particle->angle) % 360;
  const float cosAngle = g_cosTable[angle];
  const float flat = width * g_cosTable[particle->phaseParameter];
  const float rise = width * g_sinTable[particle->phaseParameter];
  const float offsetX = flat * cosAngle;
  const float sinAngle = g_sinTable[angle];

  EffectPoint points[2];
  EffectPoint& inner = points[0];
  EffectPoint& outer = points[1];
  const float offsetZ = flat * sinAngle;
  inner.x = particle->scale * cosAngle;
  inner.z = particle->scale * sinAngle;

  if (1.0f == particle->animationParameter) {
    inner.x *= 1.5f;
    inner.z *= 1.5f;
  }

  outer.x = offsetX + inner.x;
  outer.y = inner.y - rise;
  outer.z = offsetZ + inner.z;

  inner.x += particle->offsetX;
  inner.y += particle->offsetY;
  inner.z += particle->offsetZ;
  outer.x += particle->offsetX;
  outer.y += particle->offsetY;
  outer.z += particle->offsetZ;

  particle->vertices[3].x = inner.x;
  particle->vertices[3].y = inner.y;
  particle->vertices[3].z = inner.z;
  particle->vertices[1].x = outer.x;
  particle->vertices[1].y = outer.y;
  particle->vertices[1].z = outer.z;

  if (segment != 0) {
    particle->vertices[0].x = this->previousPoints[1].x;
    particle->vertices[0].y = this->previousPoints[1].y;
    particle->vertices[0].z = this->previousPoints[1].z;
    particle->vertices[2].x = this->previousPoints[0].x;
    particle->vertices[2].y = this->previousPoints[0].y;
    particle->vertices[2].z = this->previousPoints[0].z;
  }

  this->previousPoints[0].x = inner.x;
  this->previousPoints[0].y = inner.y;
  this->previousPoints[0].z = inner.z;
  this->previousPoints[1].x = outer.x;
  this->previousPoints[1].y = outer.y;
  this->previousPoints[1].z = outer.z;
}

// OFFSET: 0x00B71940
// FUNCTION: fn_46051
void CRedLineEffect::UpdateSegmentVertices(CParticle* particle) {
  constexpr int widthRampStartAge = 100;
  constexpr int widthRampEndAge = 115;
  if (!particle) {
    return;
  }

  const int age = particle->elapsedFrames;
  const int segment = particle->columnIndex;
  float width;

  if (age < widthRampStartAge) {
    width = 0.0f;
  } else if (age <= widthRampEndAge) {
    width = g_sinTable[(age - widthRampStartAge) * 6] * particle->speedParameter;
  } else {
    width = particle->speedParameter;
  }

  width = std::max(width, 0.0f);

  const int step = static_cast<int>(static_cast<float>(particle->angleParameter) / 20.0f);
  const int angle = static_cast<int>(static_cast<float>(step * segment) + particle->angle) % 360;
  float flatValues[1] = {width * g_cosTable[particle->phaseParameter]};
  const float& flat = flatValues[0];
  const float cosAngle = g_cosTable[angle];
  float offsetXValues[1] = {flat * cosAngle};
  const float& offsetX = offsetXValues[0];
  const float rise = width * g_sinTable[particle->phaseParameter];
  const float sinAngle = g_sinTable[angle];
  float offsetZValues[1] = {flat * sinAngle};
  const float& offsetZ = offsetZValues[0];

  EffectPoint points[2];
  EffectPoint& inner = points[0];
  EffectPoint& outer = points[1];
  inner.y = 0.0f;
  inner.x = particle->scale * cosAngle;
  inner.z = particle->scale * sinAngle;

  if (1.0f == particle->animationParameter) {
    inner.x *= 1.5f;
    inner.z *= 1.5f;
  }

  outer.x = offsetX + inner.x;
  outer.y = inner.y - rise;
  outer.z = offsetZ + inner.z;

  inner.x += particle->offsetX;
  inner.y += particle->offsetY;
  inner.z += particle->offsetZ;
  outer.x += particle->offsetX;
  outer.y += particle->offsetY;
  outer.z += particle->offsetZ;

  particle->vertices[3].x = inner.x;
  particle->vertices[3].y = inner.y;
  particle->vertices[3].z = inner.z;
  particle->vertices[1].x = outer.x;
  particle->vertices[1].y = outer.y;
  particle->vertices[1].z = outer.z;

  if (segment != 0) {
    particle->vertices[0].x = this->previousPoints[1].x;
    particle->vertices[0].y = this->previousPoints[1].y;
    particle->vertices[0].z = this->previousPoints[1].z;
    particle->vertices[2].x = this->previousPoints[0].x;
    particle->vertices[2].y = this->previousPoints[0].y;
    particle->vertices[2].z = this->previousPoints[0].z;
  }

  this->previousPoints[0].x = inner.x;
  this->previousPoints[0].y = inner.y;
  this->previousPoints[0].z = inner.z;
  this->previousPoints[1].x = outer.x;
  this->previousPoints[1].y = outer.y;
  this->previousPoints[1].z = outer.z;
}

// OFFSET: 0x00B71BF0
// FUNCTION: fn_46052
void CRedLineEffect::UpdateSegment(CParticle* particle) {
  if (!particle) {
    return;
  }

  float spin = particle->angle + 1.0f;
  const int age = particle->elapsedFrames;
  if (spin >= 360.0f) {
    spin -= 360.0f;
  }
  particle->angle = spin;

  if (age >= 125) {
    const int alpha = particle->alpha - 15;
    if (alpha < 0) {
      particle->alpha = 0;
    } else {
      particle->alpha = alpha;
    }
    particle->speedParameter = std::max(particle->speedParameter - 5.0f, 0.0f);
  }

  this->UpdateSegmentVertices(particle);
}

// INLINED
static __forceinline void UpdateSegmentInlined(CRedLineEffect* self, CParticle* particle) {
  if (!particle) {
    return;
  }

  float spin = particle->angle + 1.0f;
  const int age = particle->elapsedFrames;
  if (spin >= 360.0f) {
    spin -= 360.0f;
  }
  particle->angle = spin;

  if (age >= 125) {
    const int alpha = particle->alpha - 15;
    if (alpha < 0) {
      particle->alpha = 0;
    } else {
      particle->alpha = alpha;
    }
    particle->speedParameter = std::max(particle->speedParameter - 5.0f, 0.0f);
  }

  const int segment = particle->columnIndex;
  float width;

  if (age < 100) {
    width = 0.0f;
  } else if (age <= 115) {
    width = g_sinTable[(age - 100) * 6] * particle->speedParameter;
  } else {
    width = particle->speedParameter;
  }

  width = std::max(width, 0.0f);

  const int step = static_cast<int>(static_cast<float>(particle->angleParameter) / 20.0f);
  const float rotation = static_cast<float>(step * segment) + particle->angle;
  const float cosAngle = g_cosTable[static_cast<int>(rotation) % 360];
  const float sinAngle = g_sinTable[static_cast<int>(rotation) % 360];
  const float flat = width * g_cosTable[particle->phaseParameter];
  const float rise = width * g_sinTable[particle->phaseParameter];
  float outer[3];
  float& outerX = outer[0];
  float& outerY = outer[1];
  float& outerZ = outer[2];
  outerX = flat * cosAngle;
  outerZ = flat * sinAngle;

  EffectPoint points[2];
  float innerX = particle->scale * cosAngle;
  float innerY = 0.0f;
  float innerZ = particle->scale * sinAngle;

  if (1.0f == particle->animationParameter) {
    innerX *= 1.5f;
    innerZ *= 1.5f;
  }

  outerX += innerX;
  outerY = innerY - rise;
  outerZ += innerZ;

  RenderVertex& outerVertex = particle->vertices[1];
  RenderVertex& innerVertex = particle->vertices[3];
  const vector3d& offset = particle->offset;
  innerX += offset.x;
  innerY += offset.y;
  innerZ += offset.z;
  outerX += offset.x;
  outerY += offset.y;
  outerZ += offset.z;

  outerVertex.x = outerX;
  outerVertex.y = outerY;
  outerVertex.z = outerZ;
  innerVertex.x = innerX;
  innerVertex.y = innerY;
  innerVertex.z = innerZ;

  if (segment != 0) {
    particle->vertices[0].x = self->previousPoints[1].x;
    particle->vertices[0].y = self->previousPoints[1].y;
    particle->vertices[0].z = self->previousPoints[1].z;
    particle->vertices[2].x = self->previousPoints[0].x;
    particle->vertices[2].y = self->previousPoints[0].y;
    particle->vertices[2].z = self->previousPoints[0].z;
  }

  self->previousPoints[0].x = innerX;
  self->previousPoints[0].y = innerY;
  self->previousPoints[0].z = innerZ;
  self->previousPoints[1].x = outerX;
  self->previousPoints[1].y = outerY;
  self->previousPoints[1].z = outerZ;
}

// OFFSET: 0x00B71B80
// FUNCTION: fn_19135
void CRedLineEffect::Close() {
  for (std::vector<CParticle*>::iterator it = this->lines.begin(); it != this->lines.end(); ++it) {
    FreeParticle(*it);
  }

  this->lines.clear();
}

// OFFSET: 0x00B71BC0
// FUNCTION: fn_19136
void CRedLineEffect::Open() {
  this->CreateLines(0);
  this->CreateLines(1);
  this->effectLifetime = 75;
}

// OFFSET: 0x00B71BE0
// FUNCTION: fn_19137
bool CRedLineEffect::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x00B71EA0
// FUNCTION: fn_19138
void CRedLineEffect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->lines.begin(); it != this->lines.end(); ++it) {
    CParticle* particle = *it;
    vector3d& position = particle->position;
    position.x = this->positionVector.x;
    position.y = this->positionVector.y;
    position.z = this->positionVector.z;

    UpdateSegmentInlined(this, particle);

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B72180
// FUNCTION: fn_46053
void CRedLineEffect::RenderSegment(CParticle* particle) {
  if (particle && particle->columnIndex > 0) {
    if (0.0f == particle->animationParameter) {
      particle->destinationBlend = 6;
      particle->SetColor(255, 10, 10);
    } else {
      particle->destinationBlend = 2;
      particle->SetColor(255, 100, 100);
    }

    const int segment = particle->columnIndex;
    ParticleQuad quad;
    quad.billboard = false;
    quad.unused = false;
    quad.depth = true;
    quad.top = 0.0f;
    quad.bottom = 1.0f;
    quad.left = static_cast<float>(segment - 1) / 21.0f;
    quad.right = static_cast<float>(segment) / 21.0f;
    particle->Render(quad);
  }
}

// OFFSET: 0x00B72240
// FUNCTION: fn_19139
void CRedLineEffect::Render() {
  for (std::vector<CParticle*>::iterator it = this->lines.begin(); it != this->lines.end(); ++it) {
    CParticle* particle = *it;

    this->RenderSegment(particle);
  }
}
