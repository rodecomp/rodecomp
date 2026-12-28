#include "Contents/Effects/Skills/PokJukEffect.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>

namespace {
struct CornerVector : vector3d {
  // INLINED
  CornerVector() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
  }

  // INLINED
  CornerVector(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
  }
};

// INLINED
int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}
}

// OFFSET: 0x00B6F280
// FUNCTION: fn_46074
CPokJukEffect::CPokJukEffect() : CEffect(EF_POKJUK) {
}

// OFFSET: 0x00B6F320
// FUNCTION: fn_46075
CPokJukEffect::~CPokJukEffect() {
}

// OFFSET: 0x00B6F6C0
// FUNCTION: fn_46076
void CPokJukEffect::SetRandomColor(CParticle* particle) {
  switch (ClampedRandom(5)) {
  case 0:
    particle->SetColor(70, 70, 255);
    break;
  case 1:
    particle->SetColor(255, 70, 70);
    break;
  case 2:
    particle->SetColor(70, 255, 70);
    break;
  case 3:
    particle->SetColor(255, 255, 90);
    break;
  case 4:
    particle->SetColor(255, 70, 255);
    break;
  }
}

// OFFSET: 0x00B6F400
// FUNCTION: fn_19120
void CPokJukEffect::SpawnParticles() {
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 160; ++column) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (particle) {
        particle->effectId = this->id;
        particle->columnIndex = column;
        particle->rowIndex = row;
        particle->groupIndex = 1;
        particle->elapsedFrames = -300 - ClampedRandom(50);
        particle->angle = static_cast<float>(ClampedRandom(360));
        particle->alpha = 0;
        particle->speedParameter = 2.0f;
        particle->scale = static_cast<float>(ClampedRandom(100)) * 0.004f + 0.4f;
        particle->angleParameter = ClampedRandom(360);
        particle->phaseParameter = ClampedRandom(360);
        particle->InitParticleQuad(particle->vertices);
        this->particles.push_back(particle);

        const int index = row * 160 + column;
        this->SetRandomColor(particle);

        this->states[index] = 0;
        this->beats[index] = 0;
        this->delays[index] = ClampedRandom(4) * 20;
        for (int corner = 0; corner < 4; ++corner) {
          EffectPoint& point = this->trails[index][corner];
          point.x = -15.0f;
          point.y = 0.0f;
          point.z = 0.0f;
        }
      }
    }
  }
}

// OFFSET: 0x00B6F770
// FUNCTION: fn_19121
void CPokJukEffect::Close() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B6F7B0
// FUNCTION: fn_19122
void CPokJukEffect::Open() {
  this->SpawnParticles();
}

// OFFSET: 0x00B6F7C0
// FUNCTION: fn_19123
bool CPokJukEffect::IsAlive() {
  return this->ActorExists();
}

// INLINED
static void Copy(EffectPoint& target, const EffectPoint& source) {
  target.x = source.x;
  target.y = source.y;
  target.z = source.z;
}

// INLINED
static void Shift(EffectPoint& point, float x, float y, float z) {
  point.x += x;
  point.y += y;
  point.z += z;
}

// INLINED
template <int Site>
static inline void ShiftPokJukTrails(CPokJukEffect* self, int index, int age) {
  if (age % 3 == 0) {
    Copy(self->trails[index][3], self->trails[index][2]);
    Copy(self->trails[index][2], self->trails[index][1]);
    Copy(self->trails[index][1], self->trails[index][0]);
  }
}

// INLINED
template <int Site>
static inline void UpdatePokJukBeat(CPokJukEffect* self, int index, int age) {
  const int delay = self->delays[index];

  if (delay + 160 <= age && age <= delay + 180) {
    const char beat = static_cast<char>(age % 20);

    if (beat == 15 || beat == 19) {
      self->beats[index] = 1;
    } else if (beat == 17) {
      self->beats[index] = 2;
    } else {
      self->beats[index] = 0;
    }
  } else {
    self->beats[index] = 0;
  }
}

// INLINED
template <int Site>
static inline void AdvancePokJukState(CPokJukEffect* self, CParticle* particle, int index, int age) {
  if (self->states[index] == 0) {
    self->trails[index][0].y -= 0.25f;

    if (age > 154) {
      self->states[index] = 1;
      particle->alpha = 250;
    }
  } else if (self->states[index] == 1) {
    const int heading = particle->angleParameter;
    const float speed = particle->scale;
    const int phase = particle->phaseParameter;
    const float flat = speed * g_cosTable[heading];
    self->trails[index][0].y += speed * g_sinTable[heading];
    const float offsetX = flat * g_cosTable[phase];
    const float sine = g_sinTable[phase];
    Shift(self->trails[index][0], offsetX, 0.02f, sine * flat);
    particle->scale = speed * 0.98f;

    const int alpha = particle->alpha;
    particle->alpha = ClampedRandom(2) == 0 ? (alpha - 2 < 0 ? 0 : alpha - 2) : (alpha - 1 < 0 ? 0 : alpha - 1);
  }
}

// INLINED
template <int Site>
static inline void ResetPokJukParticle(CPokJukEffect* self, CParticle* particle, int index, int age) {
  if (age > 2000) {
    particle->elapsedFrames = 0;
    particle->phaseParameter = ClampedRandom(360);
    particle->scale = static_cast<float>(ClampedRandom(100)) * 0.004f + 0.4f;
    self->trails[index][0].x = -15.0f;
    self->trails[index][0].y = 0.0f;
    self->trails[index][0].z = 0.0f;
    self->states[index] = 0;
  }
}

// OFFSET: 0x00B6F7D0
// FUNCTION: fn_19124
void CPokJukEffect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    particle->position = this->positionVector;

    if (particle != nullptr) {
      const int index = particle->rowIndex * 160 + particle->columnIndex;
      const int age = particle->elapsedFrames;

      if (age > 0) {
        ShiftPokJukTrails<0>(this, index, age);

        UpdatePokJukBeat<0>(this, index, age);

        particle->angle = static_cast<float>((static_cast<int>(particle->angle) + 5) % 360);

        AdvancePokJukState<0>(this, particle, index, age);

        ResetPokJukParticle<0>(this, particle, index, age);
      }
    }

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B6FB60
// FUNCTION: fn_46077
void CPokJukEffect::UpdateParticle(CParticle* particle) {
  if (particle != nullptr) {
    const int index = particle->rowIndex * 160 + particle->columnIndex;
    const int age = particle->elapsedFrames;

    if (age > 0) {
      ShiftPokJukTrails<1>(this, index, age);

      UpdatePokJukBeat<1>(this, index, age);

      particle->angle = static_cast<float>((static_cast<int>(particle->angle) + 5) % 360);

      AdvancePokJukState<1>(this, particle, index, age);

      ResetPokJukParticle<1>(this, particle, index, age);
    }
  }
}

// OFFSET: 0x00B70200
// FUNCTION: fn_46078
void CPokJukEffect::RenderParticle(CParticle* particle) {
  if (particle && particle->alpha > 0) {
    const int index = particle->rowIndex * 160 + particle->columnIndex;
    float shrink = 0.0f;

    for (int layer = 0; layer < 2; ++layer) {
      CornerVector corners[4];
      const float rotation = particle->angle;
      const float radius = particle->speedParameter - shrink;
      vector3d* corner = corners;
      for (int offset = 0; offset < 360; offset += 90) {
        int angle = static_cast<int>(offset + rotation);
        angle = angle % 360;
        *corner = CornerVector(radius * g_cosTable[angle], 0.0f, radius * g_sinTable[angle]);
        ++corner;
      }

      this->FaceCamera(corners);

      const EffectPoint& base = this->trails[index][layer];

      corners[0].x += base.x;
      corners[0].y += base.y;
      corners[0].z += base.z;
      corners[1].x += base.x;
      corners[1].y += base.y;
      corners[1].z += base.z;
      corners[2].x += base.x;
      corners[2].y += base.y;
      corners[2].z += base.z;
      corners[3].x += base.x;
      corners[3].y += base.y;
      corners[3].z += base.z;

      particle->vertices[0].x = corners[3].x;
      particle->vertices[0].y = corners[3].y;
      particle->vertices[0].z = corners[3].z;
      particle->vertices[1].x = corners[0].x;
      particle->vertices[1].y = corners[0].y;
      particle->vertices[1].z = corners[0].z;
      particle->vertices[2].x = corners[2].x;
      particle->vertices[2].y = corners[2].y;
      particle->vertices[2].z = corners[2].z;
      particle->vertices[3].x = corners[1].x;
      particle->vertices[3].y = corners[1].y;
      particle->vertices[3].z = corners[1].z;

      const int beat = this->beats[index];
      if (beat == 0) {
        particle->SetTexture("effect\\pok1.tga");
      } else if (beat == 1) {
        particle->SetTexture("effect\\pok3.tga");
      } else if (beat == 2) {
        particle->SetTexture("effect\\pok2.tga");
      }

      const int alpha = particle->alpha;
      int shown = alpha / (layer + 1);

      if (this->beats[index] != 0) {
        shown /= 2;
      }

      particle->alpha = shown;
      particle->destinationBlend = 2;
      particle->sourceBlend = 5;
      particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
      particle->alpha = alpha;
      shrink += layer == 0 ? g_depthAverageHalf : 0.25f;
    }
  }
}

// OFFSET: 0x00B6FEA0
// FUNCTION: fn_19125
void CPokJukEffect::Render() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;

    this->RenderParticle(particle);
  }
}

// OFFSET: 0x00B70540
// FUNCTION: fn_19126
void CPokJukEffect::FaceCamera(vector3d* corners) {
  const int yaw = 360 - static_cast<int>(g_modeMgr.GetGameMode()->camera->camera.yaw);
  const int pitch = (450 - static_cast<int>(g_modeMgr.GetGameMode()->camera->camera.pitch)) % 360;

  for (int corner = 0; corner < 4; ++corner) {
    const float z = corners[corner].z;
    const float y = corners[corner].y;
    corners[corner].z = z * g_cosTable[pitch] - y * g_sinTable[pitch];
    corners[corner].y = y * g_cosTable[pitch] + z * g_sinTable[pitch];
  }

  for (int corner = 0; corner < 4; ++corner) {
    const float x = corners[corner].x;
    const float z = corners[corner].z;
    corners[corner].x = x * g_cosTable[yaw] - z * g_sinTable[yaw];
    corners[corner].z = z * g_cosTable[yaw] + x * g_sinTable[yaw];
  }
}
