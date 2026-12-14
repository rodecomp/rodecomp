#include "Contents/Effects/Skills/RotateLineEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>

// OFFSET: 0x00B741B0
// FUNCTION: fn_19153
CRotateLineEffect::CRotateLineEffect() : CEffect(EF_NONE), scale(0), angle(0), spread(0), alpha(0), started(false) {
}

// OFFSET: 0x00B74280
// FUNCTION: fn_46072
__declspec(noinline) CRotateLineEffect::~CRotateLineEffect() {
}

// OFFSET: 0x00B74360
// FUNCTION: fn_19155
void CRotateLineEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B74520
// FUNCTION: fn_46213
__forceinline void CRotateLineEffect::SetParticleStyle(CParticle* particle) {
  if (particle) {
    switch (this->id) {
    case EF_ROTATE_LINE_GRAY:
      particle->SetColor(50, 50, 50);
      particle->destinationBlend = 6;
      break;
    case EF_ROTATE_LINE_BLUE:
      particle->SetColor(100, 100, 255);
      particle->scale += 3.0f;
      break;
    }
  }
}

// OFFSET: 0x00B743A0
// FUNCTION: fn_19156
void CRotateLineEffect::Open() {
  int ring = 0;
  for (int startAngle = 0; startAngle < 360; startAngle += 90) {
    const int tiltRoll = rand() % 21;
    const int tilt = (tiltRoll >= 0 ? tiltRoll : 0) + 80;
    for (int i = 0; i < 21; ++i) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      particle->effectId = this->id;
      int* indices = &particle->groupIndex;
      indices[1] = i;
      indices[2] = ring;
      indices[0] = 1;
      particle->SetTexture("effect\\cloud11.tga");
      particle->angleParameter = 30;
      particle->angle = static_cast<float>(startAngle);
      particle->alpha = 50;
      particle->phaseParameter = tilt;
      particle->scale = 7.0f - static_cast<float>(ring);
      particle->animationParameter = 28.0f - static_cast<float>(ring) * 5.0f;
      particle->animationParameters[0] = 3.0f;
      this->SetParticleStyle(particle);

      this->particles.push_back(particle);
    }
    ++ring;
  }
}

// OFFSET: 0x00B74580
// FUNCTION: fn_19157
bool CRotateLineEffect::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x00B74C20
// FUNCTION: fn_46216
void CRotateLineEffect::UpdateVertices(CParticle* particle) {
  if (particle) {
    const int segment = particle->columnIndex;
    const int& particleSpread = particle->angleParameter;
    const float& particleAngle = particle->angle;
    int index = static_cast<int>(static_cast<float>(static_cast<int>(particleSpread / 21.0f) * segment) + particleAngle) % 360;
    if (particleSpread == 360 && segment == 20) {
      index = static_cast<int>(particleAngle);
    }
    const float cosine = g_cosTable[index];
    const float sine = g_sinTable[index];
    const int tilt = particle->phaseParameter;
    const float tiltCosine = g_cosTable[tilt];
    const float tiltSine = g_sinTable[tilt];
    const float offsetZ = tiltCosine * sine;
    const float offsetX = tiltCosine * cosine;
    const float height = particle->animationParameters[0];
    const float offsetY = height - tiltSine;
    EffectPoint points[2];
    points[0].x = cosine * particle->scale;
    points[0].y = -particle->animationParameter;
    points[0].z = sine * particle->scale;

    points[1].x = points[0].x + offsetX;
    points[1].z = points[0].z + offsetZ;
    points[1].y = points[0].y + offsetY;

    particle->vertices[3].x = points[0].x;
    particle->vertices[3].y = points[0].y;
    particle->vertices[3].z = points[0].z;
    particle->vertices[1].x = points[1].x;
    particle->vertices[1].y = points[1].y;
    particle->vertices[1].z = points[1].z;

    EffectPoint* previous = this->previous;
    if (segment != 0) {
      particle->vertices[0].x = previous[1].x;
      particle->vertices[0].y = previous[1].y;
      particle->vertices[0].z = previous[1].z;
      particle->vertices[2].x = previous[0].x;
      particle->vertices[2].y = previous[0].y;
      particle->vertices[2].z = previous[0].z;
    }
    previous[0].x = points[0].x;
    previous[0].y = points[0].y;
    previous[0].z = points[0].z;
    previous[1].x = points[1].x;
    previous[1].y = points[1].y;
    previous[1].z = points[1].z;
  }
}

namespace {
// INLINED
__forceinline void UpdateVerticesInlined(CRotateLineEffect* self, CParticle* particle) {
  if (particle) {
    const int segment = particle->columnIndex;
    const int& particleSpread = particle->angleParameter;
    const float& particleAngle = particle->angle;
    int index = static_cast<int>(static_cast<float>(static_cast<int>(particleSpread / 21.0f) * segment) + particleAngle) % 360;
    if (particleSpread == 360 && segment == 20) {
      index = static_cast<int>(particleAngle);
    }
    const int& tilt = particle->phaseParameter;
    const float tiltSine = g_sinTable[tilt];
    const float offsetX = g_cosTable[tilt] * g_cosTable[index];
    const float offsetZ = g_cosTable[tilt] * g_sinTable[index];
    EffectPoint points[2];
    const float height = particle->animationParameters[0];
    float inner[3];
    float outer[3];
    inner[1] = -particle->animationParameter;
    inner[2] = g_sinTable[index] * particle->scale;
    inner[0] = g_cosTable[index] * particle->scale;
    outer[0] = inner[0] + offsetX;
    outer[1] = height - tiltSine + inner[1];
    outer[2] = inner[2] + offsetZ;
    points[0].x = inner[0];
    points[0].y = inner[1];
    points[0].z = inner[2];
    points[1].x = outer[0];
    points[1].y = outer[1];
    points[1].z = outer[2];

    particle->vertices[3].x = points[0].x;
    particle->vertices[3].y = points[0].y;
    particle->vertices[3].z = points[0].z;
    particle->vertices[1].x = points[1].x;
    particle->vertices[1].y = points[1].y;
    particle->vertices[1].z = points[1].z;
    if (segment != 0) {
      particle->vertices[0].x = self->previous[1].x;
      particle->vertices[0].y = self->previous[1].y;
      particle->vertices[0].z = self->previous[1].z;
      particle->vertices[2].x = self->previous[0].x;
      particle->vertices[2].y = self->previous[0].y;
      particle->vertices[2].z = self->previous[0].z;
    }
    self->previous[0].x = points[0].x;
    self->previous[0].y = points[0].y;
    self->previous[0].z = points[0].z;
    self->previous[1].x = points[1].x;
    self->previous[1].y = points[1].y;
    self->previous[1].z = points[1].z;
  }
}

// INLINED
__forceinline void UpdateParticleInlined(CRotateLineEffect* self, CParticle* particle) {
  if (particle) {
    if (particle->columnIndex == 0) {
      self->angle = static_cast<int>(particle->angle);
      self->spread = particle->angleParameter;
      self->alpha = particle->alpha;
      self->scale = particle->scale;
      self->started = true;
    } else if (!self->started) {
      return;
    }

    self->angle += 5;
    particle->angle = static_cast<float>(self->angle % 360);
    self->spread += 3;
    if (self->spread > 180) {
      self->spread = 180;
    }
    particle->angleParameter = self->spread;

    if (particle->elapsedFrames <= 12) {
      particle->alpha = ++self->alpha;
    } else {
      self->scale += 0.1f;
      particle->scale = self->scale;
      if (particle->elapsedFrames > 50) {
        if (--self->alpha < 0) {
          self->alpha = 0;
        }
        particle->alpha = self->alpha;
      }
    }

    UpdateVerticesInlined(self, particle);
  }
}

// INLINED
__forceinline void UpdateVerticesForParticle(CRotateLineEffect* self, CParticle* particle) {
  if (particle) {
    const int segment = particle->columnIndex;
    const int& particleSpread = particle->angleParameter;
    const float& particleAngle = particle->angle;
    int index = static_cast<int>(static_cast<float>(static_cast<int>(particleSpread / 21.0f) * segment) + particleAngle) % 360;
    if (particleSpread == 360 && segment == 20) {
      index = static_cast<int>(particleAngle);
    }
    const float cosine = g_cosTable[index];
    const float& sine = g_sinTable[index];
    const int tilt = particle->phaseParameter;
    const float tiltCosine = g_cosTable[tilt];
    const float tiltSine = g_sinTable[tilt];
    const float offsetZ = tiltCosine * sine;
    const float offsetX = tiltCosine * cosine;
    const float height = particle->animationParameters[0];
    const float offsetY = height - tiltSine;
    EffectPoint points[2];
    points[0].z = sine * particle->scale;
    points[0].y = -particle->animationParameter;
    points[0].x = cosine * particle->scale;

    points[1].x = points[0].x + offsetX;
    points[1].z = points[0].z + offsetZ;
    points[1].y = points[0].y + offsetY;

    particle->vertices[3].x = points[0].x;
    particle->vertices[3].y = points[0].y;
    particle->vertices[3].z = points[0].z;
    particle->vertices[1].x = points[1].x;
    particle->vertices[1].y = points[1].y;
    particle->vertices[1].z = points[1].z;

    EffectPoint* previous = self->previous;
    if (segment != 0) {
      particle->vertices[0].x = previous[1].x;
      particle->vertices[0].y = previous[1].y;
      particle->vertices[0].z = previous[1].z;
      particle->vertices[2].x = previous[0].x;
      particle->vertices[2].y = previous[0].y;
      particle->vertices[2].z = previous[0].z;
    }
    previous[0].x = points[0].x;
    previous[0].y = points[0].y;
    previous[0].z = points[0].z;
    previous[1].x = points[1].x;
    previous[1].y = points[1].y;
    previous[1].z = points[1].z;
  }
}

}

// OFFSET: 0x00B74870
// FUNCTION: fn_46214
void CRotateLineEffect::UpdateParticle(CParticle* particle) {
  if (particle) {
    if (particle->columnIndex == 0) {
      this->angle = static_cast<int>(particle->angle);
      this->spread = particle->angleParameter;
      this->alpha = particle->alpha;
      this->scale = particle->scale;
      this->started = true;
    } else if (!this->started) {
      return;
    }

    this->angle += 5;
    particle->angle = static_cast<float>(this->angle % 360);
    this->spread += 3;
    if (this->spread > 180) {
      this->spread = 180;
    }
    particle->angleParameter = this->spread;

    if (particle->elapsedFrames <= 12) {
      particle->alpha = ++this->alpha;
    } else {
      this->scale += 0.1f;
      particle->scale = this->scale;
      if (particle->elapsedFrames > 50) {
        if (--this->alpha < 0) {
          this->alpha = 0;
        }
        particle->alpha = this->alpha;
      }
    }

    UpdateVerticesForParticle(this, particle);
  }
}

// OFFSET: 0x00B74590
// FUNCTION: fn_19158
void CRotateLineEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];
    UpdateParticleInlined(this, particle);
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B74BA0
// FUNCTION: fn_46215
__forceinline void CRotateLineEffect::RenderParticle(CParticle* particle) {
  if (particle) {
    const int segment = particle->columnIndex;
    ParticleQuad quad;
    quad.billboard = false;
    quad.unused = false;
    quad.depth = true;
    quad.top = 0.0f;
    quad.bottom = 1.0f;
    quad.left = (segment - 1) / 21.0f;
    quad.right = segment / 21.0f;
    particle->Render(quad);
  }
}

// OFFSET: 0x00B74B00
// FUNCTION: fn_19159
void CRotateLineEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}
