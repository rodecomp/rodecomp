#include "Contents/Effects/Skills/SmokeEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Render/Primitives/RenderQueues.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

// OFFSET: 0x00B763E0
// FUNCTION: fn_19174
CSmokeEffect::CSmokeEffect() : CEffect(EF_SMOKE), visibleCount(1) {
}

// OFFSET: 0x00B76460
// FUNCTION: fn_46093
CSmokeEffect::~CSmokeEffect() {
}

// OFFSET: 0x00B76540
// FUNCTION: fn_19176
void CSmokeEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B76580
// FUNCTION: fn_19177
void CSmokeEffect::Open() {
  for (int i = 0; i < 4; ++i) {
    CSpriteParticle* particle = static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 1));
    if (particle) {
      particle->effectId = this->id;
      particle->columnIndex = i;
      particle->rowIndex = 0;
      particle->groupIndex = 1;
      this->particles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B76710
// FUNCTION: fn_19178
bool CSmokeEffect::IsAlive() {
  return this->ActorExists();
}

// INLINED
template <int Site>
static inline void AdvanceSmokeParticle(CSpriteParticle* particle, int elapsed) {
  matrix& rotation = particle->rotation;
  float& angle = particle->angle;
  float& spin = particle->spin;
    const float speed = particle->frameDelay;
    const float* values = rotation.values;
    vector3d delta{
      values[3] * 0.0f + values[0] * 0.0f + speed * values[6] + values[9],
      values[4] * 0.0f + values[1] * 0.0f + speed * values[7] + values[10],
      values[5] * 0.0f + values[2] * 0.0f + speed * values[8] + values[11],
    };
    delta += particle->velocity;
    particle->velocity = delta;
    angle += spin;
    if (elapsed > 34) {
      particle->alpha = std::ranges::max(particle->alpha - 15, 0);
    }
}

// INLINED
template <int Site>
static inline void ResetSmokeParticle(CSmokeEffect* self, CSpriteParticle* particle) {
  matrix& rotation = particle->rotation;
  float& spin = particle->spin;
    particle->SetSprite("이팩트\\굴뚝연기.spr");
    particle->SetAction("이팩트\\굴뚝연기.act");
    particle->scale = 1.5f;
    spin = 0.75f;
    particle->frameDelay = static_cast<float>(std::ranges::max(rand() % 3, 0) + 3) / 10.0f;
    particle->elapsedFrames = 0;
    particle->velocity.x = 0.0f;
    particle->velocity.y = 0.0f;
    particle->velocity.z = 0.0f;
    particle->flags = RSF_ALPHA;
    particle->alpha = 255;
    rotation.IsIdentity();
    rotation.MakeXRotation(static_cast<float>(std::ranges::max(rand() % 30, 0) + 75) / 180.0f * 3.141592f);
    rotation.AppendYRotation(static_cast<float>(std::ranges::max(rand() % 360, 0)) / 180.0f * 3.141592f);
    self->visibleCount = static_cast<int>(RandomRange(1.0f, static_cast<float>(self->particles.size())));
}

// INLINED
template <int Site>
static inline void BuildSmokeTransform(CSpriteParticle* particle, vector3d& velocity) {
  matrix translate;
  translate.Identity();
  const vector3d offset{velocity.x + 0.0f, velocity.y - 9.0f, velocity.z + 0.0f};
  translate.MakeTranslate(offset.x, offset.y, offset.z);
  particle->transform = translate;
}

// OFFSET: 0x00B76720
// FUNCTION: fn_19179
void CSmokeEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CSpriteParticle* particle = *it;
    vector3d& position = (*it)->position;
    position = this->positionVector;
    if (particle) {
      vector3d& velocity = particle->velocity;
      const int elapsed = particle->elapsedFrames;
      if (elapsed < 50) {
        AdvanceSmokeParticle<0>(particle, elapsed);
      } else {
        ResetSmokeParticle<0>(this, particle);
      }

      BuildSmokeTransform<0>(particle, velocity);
    }
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B765F0
// FUNCTION: fn_51857
void CSmokeEffect::InitializeParticle(CSpriteParticle* particle) {
  if (particle) {
    particle->SetSprite("이팩트\\굴뚝연기.spr");
    particle->SetAction("이팩트\\굴뚝연기.act");
    particle->scale = 1.5f;
    particle->spin = 0.75f;
    particle->frameDelay = static_cast<float>(std::ranges::max(rand() % 3, 0) + 3) / 10.0f;
    particle->elapsedFrames = 0;
    particle->velocity.x = 0.0f;
    particle->velocity.y = 0.0f;
    particle->velocity.z = 0.0f;
    particle->flags = RSF_ALPHA;
    particle->alpha = 255;
    matrix& rotation = particle->rotation;
    rotation.IsIdentity();
    rotation.MakeXRotation(static_cast<float>(std::ranges::max(rand() % 30, 0) + 75) / 180.0f * 3.141592f);
    rotation.AppendYRotation(static_cast<float>(std::ranges::max(rand() % 360, 0)) / 180.0f * 3.141592f);
  }
}

// OFFSET: 0x00B76A70
// FUNCTION: fn_46187
void CSmokeEffect::UpdateParticle(CSpriteParticle* particle) {
  if (particle) {
    vector3d& velocity = particle->velocity;
    const int elapsed = particle->elapsedFrames;
    if (elapsed < 50) {
      AdvanceSmokeParticle<1>(particle, elapsed);
    } else {
      ResetSmokeParticle<1>(this, particle);
    }

    BuildSmokeTransform<1>(particle, velocity);
  }
}

// OFFSET: 0x00B76DC0
// FUNCTION: fn_51388
void CSmokeEffect::RenderParticle(CSpriteParticle* particle) {
  if (particle && particle->columnIndex < this->visibleCount) {
    particle->Draw(1);
  }
}

// OFFSET: 0x00B76D80
// FUNCTION: fn_19180
void CSmokeEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}
