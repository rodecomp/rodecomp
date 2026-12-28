#include "Contents/Effects/Skills/SphereWind2Effect.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Actors/Pc.h"
#include "Contents/World/World.h"
#include "Utility/Math/AffineMatrix.h"

#include <cstdlib>

namespace {
struct SegmentState {
  /* 0000 */ int texPart;
  /* 0004 */ int angle;
  /* 0008 */ float scale;
  /* 000C */ float rotation;
};

// INLINED
int Random(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}
}

// GLOBAL: gl_29584
float g_pokjukScaleFactor = 1.01f;

// OFFSET: 0x00B76DF0
// FUNCTION: fn_46041
CSphereWind2Effect::CSphereWind2Effect() : CEffect(EF_BABY) {
}

// OFFSET: 0x00B76E90
// FUNCTION: fn_46042
CSphereWind2Effect::~CSphereWind2Effect() {
}

// OFFSET: 0x00B77340
// FUNCTION: fn_19182
void CSphereWind2Effect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B76F70
// FUNCTION: fn_46043
void CSphereWind2Effect::CreateRings(int baseAngle) {
  for (int ring = 0; ring < 4; ++ring) {
    const int angle = ring * 45 + baseAngle;
    const int delay = -Random(20);
    const float radius = static_cast<float>(Random(11)) * 0.2f + 2.0f;
    const float rotation = static_cast<float>(Random(360));
    const int step = Random(91) + 180;
    const float speed = static_cast<float>(Random(4) + 3);

    for (int part = 0; part < 21; ++part) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (particle) {
        const int effectId = this->id;
        particle->columnIndex = part;
        particle->rowIndex = ring;
        particle->effectId = effectId;
        particle->groupIndex = 1;
        particle->elapsedFrames = delay;
        particle->speedParameter = radius;
        particle->scale = 5.0f;
        particle->angle = rotation;
        particle->phaseParameter = angle;
        particle->alpha = 0;
        particle->angleParameter = step;
        particle->animationParameter = -10.0f;
        particle->animationParameters[0] = speed;
        particle->SetTexture("effect\\fire_ivy.bmp");
        particle->SetColor(255, 89, 182);
        particle->InitParticleQuad(particle->vertices);
        this->particles.push_back(particle);
      }
    }

  }
}

// OFFSET: 0x00B77380
// FUNCTION: fn_19183
void CSphereWind2Effect::Open() {
  for (int base = 0; base < 45; base += 9) {
    this->CreateRings(base);
  }

  CWorld* world = g_modeMgr.GetGameMode()->scene;
  const vector3d& player = world->player->placement.position;
  g_soundMgr->PlayWave("effect\\EF_Blessing.wav", this->positionVector.x - player.x, 0.0f, this->positionVector.z - player.z, 250, 40, 1.0f, 0);
  this->effectLifetime = 200;
}

// OFFSET: 0x00B775E0
// FUNCTION: fn_19184
bool CSphereWind2Effect::IsAlive() {
  return !this->IsFinished();
}

// INLINED
static void BuildSegmentPoints(const CParticle* particle, vector3d (&points)[4], int angle, int pitch, float scale) {
  points[0].x = g_cosTable[angle] * scale * g_cosTable[pitch];
  points[0].y = g_sinTable[angle] * scale * g_cosTable[pitch];
  points[0].z = scale * g_sinTable[pitch];
  const float radius = particle->speedParameter;
  points[1].x = -g_sinTable[angle] * radius;
  points[1].y = g_cosTable[angle] * radius;
  points[1].z = 0.0f;
  const vector3d offset = {0.0f, particle->animationParameter, 0.0f};
  points[3].x = points[0].x + points[1].x + offset.x;
  points[3].y = points[0].y + points[1].y + offset.y;
  points[3].z = points[0].z + points[1].z + offset.z;
  points[2].x = points[0].x - points[1].x + offset.x;
  points[2].y = points[0].y - points[1].y + offset.y;
  points[2].z = points[0].z - points[1].z + offset.z;
}

// INLINED
static void LinkSegment(vector3d (&lastPoints)[2], CParticle* particle, int texPart, const vector3d (&points)[4]) {
  if (texPart != 0) {
    particle->vertices[0].x = lastPoints[1].x;
    particle->vertices[0].y = lastPoints[1].y;
    particle->vertices[0].z = lastPoints[1].z;
    particle->vertices[2].x = lastPoints[0].x;
    particle->vertices[2].y = lastPoints[0].y;
    particle->vertices[2].z = lastPoints[0].z;
  }

  lastPoints[0].x = points[3].x;
  lastPoints[0].y = points[3].y;
  lastPoints[0].z = points[3].z;
  lastPoints[1].x = points[2].x;
  lastPoints[1].y = points[2].y;
  lastPoints[1].z = points[2].z;
}

// INLINED
static void StoreSegment(vector3d (&lastPoints)[2], CParticle* particle, int texPart, const vector3d (&points)[4]) {
  particle->vertices[1].x = points[2].x;
  particle->vertices[1].y = points[2].y;
  particle->vertices[1].z = points[2].z;
  particle->vertices[3].x = points[3].x;
  particle->vertices[3].y = points[3].y;
  particle->vertices[3].z = points[3].z;
  LinkSegment(lastPoints, particle, texPart, points);
}

// OFFSET: 0x00B77140
// FUNCTION: fn_46044
void CSphereWind2Effect::UpdateSegmentVertices(CParticle* particle) {
  if (particle && particle->elapsedFrames > 0) {
    const int texPart = particle->columnIndex;
    const int step = static_cast<int>(particle->angleParameter / 20.0f);
    const int pitch = static_cast<int>(step * texPart + particle->angle) % 360;

    vector3d points[4];
    const int angle = particle->phaseParameter;
    const float scale = particle->scale;
    BuildSegmentPoints(particle, points, angle, pitch, scale);
    StoreSegment(this->lastPoints, particle, texPart, points);
  }
}

// INLINED
static void SetVertexPosition(RenderVertex& vertex, const vector3d& position) {
  vertex.x = position.x;
  vertex.y = position.y;
  vertex.z = position.z;
}

// INLINED
static bool IsSegmentActive(const CParticle* particle) {
  if (!particle) {
    return false;
  }

  return particle->elapsedFrames > 0;
}


// INLINED
static void SetSegmentAxes(const CParticle* particle, int angle, int pitch, float scale, vector3d (&points)[4]) {
  const float cosPitch = g_cosTable[pitch];
  const float sinPitch = g_sinTable[pitch];
  const float cosAngle = g_cosTable[angle];
  const float sinAngle = g_sinTable[angle];
  points[0].Set(cosAngle * scale * cosPitch, sinAngle * scale * cosPitch, sinPitch * scale);
  points[1].Set(-sinAngle * particle->speedParameter, cosAngle * particle->speedParameter, 0.0f);
}

// INLINED
static void BuildSegment(CSphereWind2Effect& effect, CParticle* particle, int texPart, int angle, float scale, float rotation) {
  if (IsSegmentActive(particle)) {
    const int step = static_cast<int>(particle->angleParameter / 20.0f);
    const int pitch = static_cast<int>(step * texPart + rotation) % 360;
    vector3d points[4];
    SetSegmentAxes(particle, angle, pitch, scale, points);
    const vector3d offset = {0.0f, particle->animationParameter, 0.0f};
    points[3] = points[0];
    points[3] += points[1];
    points[3] += offset;
    points[2] = points[0];
    points[2] -= points[1];
    points[2] += offset;
    SetVertexPosition(particle->vertices[1], points[2]);
    SetVertexPosition(particle->vertices[3], points[3]);
    if (texPart != 0) {
      SetVertexPosition(particle->vertices[0], effect.lastPoints[1]);
      SetVertexPosition(particle->vertices[2], effect.lastPoints[0]);
    }

    for (int i = 0; i < 2; ++i) {
      effect.lastPoints[i] = points[3 - i];
    }
  }
}

// OFFSET: 0x00B778C0
// FUNCTION: fn_46045
void CSphereWind2Effect::UpdateSegment(CParticle* particle) {
  if (IsSegmentActive(particle)) {
    SegmentState state;
    auto AdvanceSegment = [](CParticle* particle, SegmentState& state) {
        int alpha = particle->alpha;
        if (particle->elapsedFrames <= 25) {
          alpha += 2;
        } else if (particle->elapsedFrames > 70) {
          alpha -= 2;
        }
        if (alpha < 0) {
          alpha = 0;
        }
        particle->alpha = alpha;

        int angle = particle->phaseParameter + 1;
        if (angle >= 360) {
          angle -= 360;
        }
        particle->phaseParameter = angle;
        particle->scale *= 1.01f;

        state.texPart = particle->columnIndex;
        state.angle = angle;
        state.scale = particle->scale;
        if (particle->animationParameters[0] + particle->angle >= 360.0f) {
          state.rotation = particle->animationParameters[0] + particle->angle - 360.0f;
        } else {
          state.rotation = particle->animationParameters[0] + particle->angle;
        }
        particle->angle = state.rotation;
    };
    AdvanceSegment(particle, state);
    BuildSegment(*this, particle, state.texPart, state.angle, state.scale, state.rotation);
  }
}

// INLINED
static void SetProcessedAxes(const CParticle* particle, int angle, int pitch, float scale, vector3d (&points)[4]) {
  const float cosPitch = g_cosTable[pitch];
  points[0].Set(g_cosTable[angle] * scale * cosPitch, g_sinTable[angle] * scale * cosPitch, g_sinTable[pitch] * scale);
  points[1].Set(-g_sinTable[angle] * particle->speedParameter, g_cosTable[angle] * particle->speedParameter, 0.0f);
}

// INLINED
static void BuildProcessedSegment(CSphereWind2Effect& effect, CParticle* particle, int texPart, int angle, float scale, float rotation) {
  if (IsSegmentActive(particle)) {
    const int step = static_cast<int>(particle->angleParameter / 20.0f);
    const int pitch = static_cast<int>(step * texPart + rotation) % 360;
    vector3d points[4];
    SetProcessedAxes(particle, angle, pitch, scale, points);
    vector3d offset;
    offset.y = particle->animationParameter;
    points[3] = points[0];
    points[3] += points[1];
    points[3] += offset;
    points[2] = points[0];
    points[2] -= points[1];
    points[2] += offset;
    SetVertexPosition(particle->vertices[1], points[2]);
    SetVertexPosition(particle->vertices[3], points[3]);
    if (texPart != 0) {
      SetVertexPosition(particle->vertices[0], effect.lastPoints[1]);
      SetVertexPosition(particle->vertices[2], effect.lastPoints[0]);
    }

    effect.lastPoints[0] = points[3];
    effect.lastPoints[1] = points[2];
  }
}

// OFFSET: 0x00B775F0
// FUNCTION: fn_19185
void CSphereWind2Effect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    particle->position = this->positionVector;
    if (IsSegmentActive(particle)) {
      SegmentState state;
      auto AdvanceSegment = [](CParticle* particle, SegmentState& state) {
          int alpha = particle->alpha;
          if (particle->elapsedFrames <= 25) {
            alpha += 2;
          } else if (particle->elapsedFrames > 70) {
            alpha -= 2;
          }
          if (alpha < 0) {
            alpha = 0;
          }
          particle->alpha = alpha;

          int angle = particle->phaseParameter + 1;
          if (angle >= 360) {
            angle -= 360;
          }
          particle->phaseParameter = angle;
          particle->scale *= 1.01f;

          state.texPart = particle->columnIndex;
          state.angle = angle;
          state.scale = particle->scale;
          if (particle->animationParameters[0] + particle->angle >= 360.0f) {
            state.rotation = particle->animationParameters[0] + particle->angle - 360.0f;
          } else {
            state.rotation = particle->animationParameters[0] + particle->angle;
          }
          particle->angle = state.rotation;
      };
      AdvanceSegment(particle, state);
      BuildProcessedSegment(*this, particle, state.texPart, state.angle, state.scale, state.rotation);
    }

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B77BF0
// FUNCTION: fn_46046
void CSphereWind2Effect::RenderSegment(CParticle* particle) {
  if (particle && particle->elapsedFrames > 0 && particle->columnIndex > 0) {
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
}

// OFFSET: 0x00B77B40
// FUNCTION: fn_19186
void CSphereWind2Effect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    this->RenderSegment(particle);
  }
}
