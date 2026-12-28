#include "Contents/Effects/Skills/Level99Orb1Effect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace {
  // INLINED
  void SetIndices(CParticle* particle, int effectId, int column, int row, int group) {
    particle->effectId = effectId;
    particle->columnIndex = column;
    particle->rowIndex = row;
    particle->groupIndex = group;
  }

  // INLINED
  inline int Random(int range) {
    if (range == 0) {
      return 0;
    }

    const int value = rand() % range;
    return value >= 0 ? value : 0;
  }
}

// OFFSET: 0x00B6B210
// FUNCTION: fn_19089
CLevel99Orb1Effect::CLevel99Orb1Effect() : CEffect(EF_LEVEL99_ORB1) {
}

// OFFSET: 0x00B6B2B0
// FUNCTION: fn_46229
CLevel99Orb1Effect::~CLevel99Orb1Effect() {
}

// OFFSET: 0x00B6B390
// FUNCTION: fn_19091
void CLevel99Orb1Effect::Close() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B6B3D0
// FUNCTION: fn_19092
void CLevel99Orb1Effect::Open() {
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (particle) {
        particle->SetTexture("effect\\whitelight.tga");
        SetIndices(particle, this->id, column, row, 2);
        particle->speedParameter = 0.15f;
        particle->scale = 1.8f;
        particle->SetColor(80, 80, 255);
        particle->alpha = 0;

        EffectPoint offset;
        offset.x = 0.0f;
        offset.y = static_cast<float>(Random(100));
        offset.z = 0.0f;
        this->offsets[row * 4 + column] = offset;

        for (int i = 0; i < 4; ++i) {
          particle->animationValues[i] = static_cast<float>(Random(360));
        }

        this->particles.push_back(particle);
      }
    }
  }
}

// OFFSET: 0x00B6B520
// FUNCTION: fn_19093
bool CLevel99Orb1Effect::IsAlive() {
  return this->ActorExists();
}

// INLINED
template <int Site>
static inline void ResetOrbParticle(CLevel99Orb1Effect* self, CParticle* particle, int index) {
  EffectPoint offset;
  offset.y = static_cast<float>(Random(100));
  self->offsets[index] = offset;

  for (int i = 0; i < 4; ++i) {
    particle->animationValues[i] = static_cast<float>(Random(360));
  }

  particle->alpha = 0;
}

// INLINED
template <int Site>
static inline void AdvanceOrbParticle(CLevel99Orb1Effect* self, CParticle* particle, int index, float speed) {
  for (int i = 0; i < 2; ++i) {
    const int current = static_cast<int>(particle->animationValues[i]);
    const int delta = static_cast<int>(particle->animationValues[i + 2]) - current;
    particle->animationValues[i] = static_cast<float>(current + (delta > 0 ? 3 : -2));
    if (std::abs(delta) < 3) {
      int target;
      if (delta > 0) {
        target = Random(current);
      } else {
        target = 359 - Random(current);
      }
      particle->animationValues[i + 2] = static_cast<float>(target);
    }
  }

  self->offsets[index].x += speed * g_sinTable[static_cast<int>(particle->animationValues[0])];
  self->offsets[index].z += speed * g_sinTable[static_cast<int>(particle->animationValues[1])];
  if (self->offsets[index].y < -20.0f) {
    const int alpha = particle->alpha - 4;
    particle->alpha = alpha >= 0 ? alpha : 0;
  } else if (particle->alpha != 255) {
    particle->alpha = 255;
  }
}

// INLINED
template <int Site>
static inline void BuildOrbTransform(CLevel99Orb1Effect* self, CParticle* particle, int index) {
  matrix rotation;
  rotation.Identity();
  rotation.MakeXRotation(g_modeMgr.GetGameMode()->camera->camera.pitch / 180.0f * 3.141592f);

  matrix translation;
  translation.Identity();
  const EffectPoint& position = self->offsets[index];
  translation.MakeTranslate(position.x, position.y, position.z);

  matrix scale;
  scale.Identity();
  scale.SetScale(particle->scale, particle->scale, 1.0f);

  matrix scaled;
  scaled.Compose(scale, rotation);
  matrix result;
  result.Compose(scaled, translation);
  particle->transform = result;
}

// OFFSET: 0x00B6B530
// FUNCTION: fn_19094
void CLevel99Orb1Effect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& position = (*it)->position;
    position = this->positionVector;
    if (particle) {
      const int index = particle->columnIndex + particle->rowIndex * 4;
      const float speed = particle->speedParameter;
      if (this->offsets[index].y < 0.0f) {
        if (this->offsets[index].y < -30.0f) {
          ResetOrbParticle<0>(this, particle, index);
        } else {
          AdvanceOrbParticle<0>(this, particle, index, speed);
        }
      }

      this->offsets[index].y -= speed;
      BuildOrbTransform<0>(this, particle, index);
    }
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B6B960
// FUNCTION: fn_46230
void CLevel99Orb1Effect::UpdateParticle(CParticle* particle) {
  if (particle) {
    const int index = particle->columnIndex + particle->rowIndex * 4;
    const float speed = particle->speedParameter;
    if (this->offsets[index].y < 0.0f) {
      if (this->offsets[index].y < -30.0f) {
        ResetOrbParticle<1>(this, particle, index);
      } else {
        AdvanceOrbParticle<1>(this, particle, index, speed);
      }
    }

    this->offsets[index].y -= speed;
    BuildOrbTransform<1>(this, particle, index);
  }
}

// OFFSET: 0x00B6BD30
// FUNCTION: fn_19095
void CLevel99Orb1Effect::Render() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    this->RenderParticle(particle);
  }
}

// OFFSET: 0x00B6BDB0
// FUNCTION: fn_46231
inline void CLevel99Orb1Effect::RenderParticle(CParticle* particle) {
  if (particle) {
    for (int pass = 0; pass < 2; ++pass) {
      particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
    }
  }
}
