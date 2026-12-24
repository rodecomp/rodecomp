#include "Contents/Effects/Skills/ScatterEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

// OFFSET: 0x00B75D10
// FUNCTION: fn_19167
CScatterEffect::CScatterEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00B75D90
// FUNCTION: fn_46040
CScatterEffect::~CScatterEffect() {
}

// OFFSET: 0x00B75E70
// FUNCTION: fn_19169
void CScatterEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B76020
// FUNCTION: fn_46190
__forceinline void CScatterEffect::InitializeParticle(CSpriteParticle* particle) {
  if (particle && this->id == EF_KO_HUUMARANKA) {
    this->effectLifetime = 300;
    particle->SetSprite("이팩트\\sakura01.spr");
    particle->SetAction("이팩트\\sakura01.act");
    const int scaleRoll = rand() % 6;
    particle->scale = static_cast<float>((scaleRoll >= 0 ? scaleRoll : 0) + 22) / 70.0f;
    const int delayRoll = rand() % 3;
    particle->frameDelay = static_cast<float>((delayRoll >= 0 ? delayRoll : 0) + 2) * 0.15f;
    const int spinRoll = rand() % 360;
    particle->angle = static_cast<float>(spinRoll >= 0 ? spinRoll : 0);
    const int angleRoll = rand() % 360;
    const int angle = angleRoll >= 0 ? angleRoll : 0;
    particle->velocity = vector3d{0.0f, 0.0f, 0.0f};
    particle->phaseParameter = angle;
    particle->alpha = 250;
    particle->destinationBlend = 6;
  }
}

// OFFSET: 0x00B75EB0
// FUNCTION: fn_19170
void CScatterEffect::Open() {
  constexpr int particleCount = 50;
  for (int i = 0; i < particleCount; ++i) {
    CSpriteParticle* particle = static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 1));
    if (!particle) {
      continue;
    }

    particle->effectId = this->id;
    particle->columnIndex = i;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    this->InitializeParticle(particle);

    this->particles.push_back(particle);
  }
}

// OFFSET: 0x00B76120
// FUNCTION: fn_19171
bool CScatterEffect::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x00B76280
// FUNCTION: fn_46191
__forceinline void CScatterEffect::UpdateParticle(CSpriteParticle* particle) {
  if (particle) {
    particle->alpha = std::ranges::max(particle->alpha - 3, 0);

    const int angle = particle->phaseParameter;
    const float rise = particle->frameDelay;
    const float driftX = g_cosTable[angle] * 0.2f;
    const float driftZ = g_sinTable[angle] * 0.2f;
    vector3d velocity{driftX, rise, driftZ};
    velocity += particle->velocity;
    particle->velocity = velocity;

    matrix translate;
    std::memcpy(translate.values, g_identityMatrix, sizeof(translate.values));
    translate.MakeTranslate(velocity.x + 0.0f, velocity.y - 40.0f, velocity.z + 0.0f);
    particle->transform = translate;
  }
}

// OFFSET: 0x00B76130
// FUNCTION: fn_19172
void CScatterEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CSpriteParticle* particle = *it;
    vector3d& position = (*it)->position;
    position.x = this->position[0];
    position.y = this->position[1];
    position.z = this->position[2];
    this->UpdateParticle(particle);
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B763C0
// FUNCTION: fn_46192
__forceinline void CScatterEffect::RenderParticle(CSpriteParticle* particle) {
  if (particle) {
    particle->Draw(1);
  }
}

// OFFSET: 0x00B76390
// FUNCTION: fn_19173
void CScatterEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}
