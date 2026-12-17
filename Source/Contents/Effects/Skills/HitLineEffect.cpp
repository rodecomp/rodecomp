#include "Contents/Effects/Skills/HitLineEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Browser/BrowserPopupDispatch.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>

// OFFSET: 0x00704D60
// FUNCTION: fn_46201
CHitLineEffect::CHitLineEffect() : CEffect(EF_HITLINE) {
  this->effectLifetime = 200;
}

// OFFSET: 0x00704E10
// FUNCTION: fn_46202
__declspec(noinline) CHitLineEffect::~CHitLineEffect() {
}

// OFFSET: 0x00705040
// FUNCTION: fn_07035
void CHitLineEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00704EF0
// FUNCTION: fn_46203
__forceinline void CHitLineEffect::CreateLines() {
  for (int line = 0; line < 4; ++line) {
    const int delayRoll = rand() % 26;
    const int delay = -(delayRoll >= 0 ? delayRoll : 0);
    const int brightnessRoll = rand() % 51;
    const int brightness = (brightnessRoll >= 0 ? brightnessRoll : 0) + 125;
    const int angleRoll = rand() % 360;
    const int angle = angleRoll >= 0 ? angleRoll : 0;
    for (int segment = 0; segment < 20; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (particle) {
        particle->SetTexture("effect\\white02.bmp");
        const int id = this->id;
        particle->rowIndex = line;
        particle->effectId = id;
        particle->columnIndex = segment;
        particle->groupIndex = 4;
        particle->elapsedFrames = delay;
        particle->scale = 0.1f;
        particle->effectParameter = brightness;
        particle->phaseParameter = angle;
        particle->speedParameter = 14.0f;
        for (int index = 0; index < 21; ++index) {
          (&particle->animationState)[index] = 0;
          (&particle->animationParameter)[index] = 0.0f;
        }
        particle->InitParticleQuad(particle->vertices);
        this->particles.push_back(particle);
      }
    }
  }
}

// OFFSET: 0x00705100
// FUNCTION: fn_07036
void CHitLineEffect::Open() {
  for (int pass = 0; pass < 4; ++pass) {
    this->CreateLines();
  }
}

// OFFSET: 0x00705270
// FUNCTION: fn_07037
bool CHitLineEffect::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x007053F0
// FUNCTION: fn_46205
__forceinline void CHitLineEffect::UpdateParticle(CParticle* particle) {
  if (particle && particle->elapsedFrames > 0) {
    int& brightness = particle->effectParameter;
    short level = static_cast<short>(brightness);
    if (particle->elapsedFrames > 35) {
      level -= 5;
    }
    brightness = 0 <= level ? level : static_cast<short>(0);

    float* turns = &particle->animationParameter;
    signed char* halfTurns = &particle->animationState;
    float turn = turns[0] + 8.0f;
    if (turn > 180.0f) {
      ++halfTurns[0];
      turn -= 180.0f;
    }
    turns[0] = turn;

    for (int index = 0; index < 20; ++index) {
      turns[20 - index] = turns[19 - index];
      halfTurns[20 - index] = halfTurns[19 - index];
    }
  }
}

// OFFSET: 0x00705280
// FUNCTION: fn_07038
void CHitLineEffect::OnProcess() {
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

// OFFSET: 0x00705080
// FUNCTION: fn_46204
__forceinline short CHitLineEffect::LineDirection(float dx, float dz) {
  const float length = SquareRoot(dx * dx + dz * dz);
  const float cosine = dx / length;
  const float sine = dz / length;
  for (int index = 0; index < 180; ++index) {
    if (cosine >= g_cosTable[index]) {
      if (sine >= 0.0f) {
        return static_cast<short>(index);
      }
      return static_cast<short>(360 - index);
    }
  }
  return 180;
}

// INLINED
__forceinline void CHitLineEffect::RenderParticleTail(CParticle* particle, int segment, HitLineVector3d* points) {
    const int phase = particle->phaseParameter;
    const float* animationValues = particle->animationValues;
    for (int index = 0; index < 2; ++index) {
      const int count = (&particle->animationState)[segment + index];
      float distance = 0.0f;
      float factor = g_projectionDepthNumerator;
      for (int step = 0; step < count; ++step) {
        distance += particle->speedParameter * 2.0f * factor;
        factor *= g_effectScaleSeventyPercent;
      }

      const float turn = animationValues[segment + index];
      if (turn > 0.0f) {
        distance += particle->speedParameter * factor * (turn / g_cameraYawOffset);
      }

      float scale = g_projectionDepthNumerator;
      points[index].y = -particle->speedParameter * g_sinTable[static_cast<int>(turn)] * 1.5f;
      for (int step = 0; step < count; ++step) {
        scale *= g_effectScaleSeventyPercent;
      }

      points[index].y *= scale;
      points[index].x = g_cosTable[phase] * distance;
      points[index].z = g_sinTable[phase] * distance;
    }

    const float dx = points[0].x - points[1].x;
    const float dz = points[0].z - points[1].z;
    const int heading = (this->LineDirection(dx, dz) + 90) % 360;
    int corner = 0;
    for (int degree = 0; degree <= 360; degree += 120) {
      const float side = particle->scale * g_cosTable[degree];
      const float up = particle->scale * g_sinTable[degree];
      const float offsetX = side * g_cosTable[heading];
      const float offsetZ = side * g_sinTable[heading];
      HitLineVector3d edge[2];
      for (int index = 0; index < 2; ++index) {
        edge[index].x = offsetX;
        edge[index].y = up;
        edge[index].z = offsetZ;
        edge[index] += points[index];
      }

      auto& verticesRef = particle->vertices;
      verticesRef[1].x = edge[1].x;
      verticesRef[1].y = edge[1].y;
      verticesRef[3].x = edge[0].x;
      verticesRef[3].y = edge[0].y;
      verticesRef[3].z = edge[0].z;
      verticesRef[1].z = edge[1].z;
      if (corner > 0) {
        verticesRef[0].x = this->previous[1].x;
        verticesRef[0].y = this->previous[1].y;
        verticesRef[0].z = this->previous[1].z;
        verticesRef[2].x = this->previous[0].x;
        verticesRef[2].y = this->previous[0].y;
        verticesRef[2].z = this->previous[0].z;
        const int alpha = particle->effectParameter - segment * 5;
        if (alpha > 0) {
          particle->alpha = alpha;
          particle->SetColor(255, 200, static_cast<short>(segment * 7 + 10));
          particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
        }
      }

      this->previous[0] = edge[0];
      this->previous[1] = edge[1];
      ++corner;
    }
  }

// INLINED
__forceinline void CHitLineEffect::RenderParticleTailRender(CParticle* particle, int segment, HitLineVector3d* points) {
    const int phase = particle->phaseParameter;
    for (int index = 0; index < 2; ++index) {
      const int count = (&particle->animationState)[segment + index];
      float distance = 0.0f;
      float factor = g_projectionDepthNumerator;
      for (int step = 0; step < count; ++step) {
        distance += particle->speedParameter * 2.0f * factor;
        factor *= g_effectScaleSeventyPercent;
      }

      const float turn = particle->animationValues[segment + index];
      if (turn > 0.0f) {
        distance += particle->speedParameter * factor * (turn / g_cameraYawOffset);
      }

      float scaleHolder[1] = {g_projectionDepthNumerator};
      float& scale = scaleHolder[0];
      points[index].y = -particle->speedParameter * g_sinTable[static_cast<int>(turn)] * 1.5f;
      for (int step = 0; step < count; ++step) {
        scale *= g_effectScaleSeventyPercent;
      }

      points[index].y *= scale;
      points[index].x = g_cosTable[phase] * distance;
      points[index].z = g_sinTable[phase] * distance;
    }

    const float dx = points[0].x - points[1].x;
    const float dz = points[0].z - points[1].z;
    const int heading = (this->LineDirection(dx, dz) + 90) % 360;
    int corner = 0;
    for (int degree = 0; degree <= 360; degree += 120) {
      const float side = particle->scale * g_cosTable[degree];
      const float up = particle->scale * g_sinTable[degree];
      const float offsetX = side * g_cosTable[heading];
      const float offsetZ = side * g_sinTable[heading];
      HitLineVector3d edge[2];
      for (int index = 0; index < 2; ++index) {
        edge[index].x = offsetX;
        edge[index].y = up;
        edge[index].z = offsetZ;
        edge[index] += points[index];
      }

      auto& verticesRef = particle->vertices;
      verticesRef[1].x = edge[1].x;
      verticesRef[1].y = edge[1].y;
      verticesRef[3].x = edge[0].x;
      verticesRef[3].y = edge[0].y;
      verticesRef[3].z = edge[0].z;
      verticesRef[1].z = edge[1].z;
      if (corner > 0) {
        verticesRef[0].x = this->previous[1].x;
        verticesRef[0].y = this->previous[1].y;
        verticesRef[0].z = this->previous[1].z;
        verticesRef[2].x = this->previous[0].x;
        verticesRef[2].y = this->previous[0].y;
        verticesRef[2].z = this->previous[0].z;
        const int alpha = particle->effectParameter - segment * 5;
        if (alpha > 0) {
          particle->alpha = alpha;
          particle->SetColor(255, 200, static_cast<short>(segment * 7 + 10));
          particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
        }
      }

      this->previous[0] = edge[0];
      this->previous[1] = edge[1];
      ++corner;
    }
  }

// OFFSET: 0x00705A70
// FUNCTION: fn_46206
void CHitLineEffect::RenderParticle(CParticle* particle) {
  if (particle && particle->effectParameter > 0 && particle->elapsedFrames > 0) {
    HitLineVector3d points[2];
    const int segment = particle->columnIndex;
    this->RenderParticleTail(particle, segment, points);
  }
}

// OFFSET: 0x00705510
// FUNCTION: fn_07039
void CHitLineEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    if (particle && particle->effectParameter > 0 && particle->elapsedFrames > 0) {
      const int segment = particle->columnIndex;
      HitLineVector3d points[2];
      this->RenderParticleTailRender(particle, segment, points);
    }
  }
}
