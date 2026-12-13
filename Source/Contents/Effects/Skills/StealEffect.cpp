#include "Contents/Effects/Skills/StealEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/World/World.h"
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>

// INLINED
static void MatrixMult(vector3d& result, vector3d v, const matrix& m) {
  result.x = v.y * m.values[3] + v.x * m.values[0] + v.z * m.values[6] + m.values[9];
  result.y = v.y * m.values[4] + v.x * m.values[1] + v.z * m.values[7] + m.values[10];
  result.z = v.y * m.values[5] + v.x * m.values[2] + v.z * m.values[8] + m.values[11];
}

// OFFSET: 0x00B4CBE0
// FUNCTION: fn_45992
CSteal::CSteal() : CEffect(EF_STEAL), particles() {
  this->effectLifetime = 50;
}

// OFFSET: 0x00B4CCA0
// FUNCTION: fn_18967
__declspec(noinline) CSteal::~CSteal() {
}

// OFFSET: 0x00B4CDF0
// FUNCTION: fn_18969
void CSteal::SpawnParticles() {
  for (int i = 0; i < 10; ++i) {
    const int life = this->effectLifetime;
    const int yawRoll = rand() % 360;
    const int yaw = yawRoll >= 0 ? yawRoll : 0;
    const int pitchRoll = rand() % 100;
    const int pitch = (pitchRoll >= 0 ? pitchRoll : 0) - 50;

    const int frameDelayRoll = rand() % 50;
    const float frameDelay = static_cast<float>((frameDelayRoll >= 0 ? frameDelayRoll : 0) + 50) / 100.0f;
    const float shrink = -(frameDelay / static_cast<float>(life)) * g_depthAverageHalf;

    const int liftRoll = rand() % 90;
    const float lift = -static_cast<float>((liftRoll >= 0 ? liftRoll : 0) + 60) / 100.0f;
    const float liftStep = -(lift / static_cast<float>(life));

    const int scaleRoll = rand() % 100;
    const float scale = static_cast<float>((scaleRoll >= 0 ? scaleRoll : 0) + 100) / 100.0f;
    const float scaleStep = -(scale / static_cast<float>(life));
    const int fadeStart = life - life / 3;

    matrix rotation;
    rotation.MakeYRotation(GetRadian(static_cast<int>(static_cast<float>(yaw))));
    rotation.AppendXRotation(GetRadian(static_cast<int>(static_cast<float>(pitch))));

    const int distanceRoll = rand() % 4;
    const int distance = (distanceRoll >= 0 ? distanceRoll : 0) + 4;

    EffectPoint& offset = this->offsets[i];
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;

    vector3d velocity;
    MatrixMult(velocity, vector3d{0.0f, 0.0f, static_cast<float>(distance)}, rotation);
    velocity += vector3d{0.0f, -10.0f, 0.0f};

    CSpriteParticle* particle = static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 1));
    particle->effectId = this->id;
    particle->columnIndex = i;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->scale = scale;
    particle->frameDelay = frameDelay;

    float* params = &particle->animationParameter;
    params[0] = shrink;
    params[1] = static_cast<float>(yaw);
    params[2] = static_cast<float>(pitch);
    params[3] = lift;
    params[4] = liftStep + liftStep;
    params[5] = scaleStep;
    params[6] = static_cast<float>(fadeStart);

    particle->velocity.x = velocity.x;
    particle->velocity.y = velocity.y;
    particle->velocity.z = velocity.z;
    particle->SetSprite("이팩트\\particle7.spr");
    particle->SetAction("이팩트\\particle7.act");
    particle->alpha = 255;

    this->particles.push_back(particle);
  }
}

// OFFSET: 0x00B4D200
// FUNCTION: fn_18971
void CSteal::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B4D270
// FUNCTION: fn_18972
void CSteal::Open() {
  this->SpawnParticles();
}

// OFFSET: 0x00B4D280
// FUNCTION: fn_18973
bool CSteal::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x00B4D290
// FUNCTION: fn_18974
void CSteal::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CSpriteParticle* particle = *it;
    this->UpdateParticle(particle);
    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B4D4F0
// FUNCTION: fn_46188
void CSteal::UpdateParticle(CSpriteParticle* particle) {
  const float scale = particle->scale;
  const int index = particle->columnIndex;
  const float scaleStep = particle->animationParameters[4];
  const vector3d origin = this->positionVector;
  vector3d position;
  position = particle->velocity;
  float lift = particle->animationParameters[2] + particle->animationParameters[3];
  const float distance = std::max(particle->animationParameter + particle->frameDelay, 0.0f);

  matrix rotation;
  rotation.MakeYRotation(GetRadian(static_cast<int>(particle->animationParameters[0])));

  EffectPoint& offset = this->offsets[index];
  float moveX = 0.0f * rotation.values[3];
  moveX += 0.0f * rotation.values[0];
  moveX += distance * rotation.values[6];
  moveX += rotation.values[9];
  float moveZ = 0.0f * rotation.values[5];
  moveZ += 0.0f * rotation.values[2];
  moveZ += distance * rotation.values[8];
  moveZ += rotation.values[11];
  this->offsets[index].y += lift;
  offset.z += moveZ;
  offset.x += moveX;

  position += origin;
  position.x += offset.x;
  const float& offsetY = offset.y;
  position.y += offsetY;
  position.z += offset.z;
  const float newScale = scaleStep + scale;

  if (lift > 0.0f) {
    if (position.y > g_modeMgr.GetGameMode()->scene->terrain->Height(position.x, position.z)) {
      lift /= -1.5f;
    }
  }

  particle->scale = newScale;
  particle->frameDelay = distance;
  particle->animationParameters[2] = lift;
  particle->position = position;
}

// OFFSET: 0x00B4D720
// FUNCTION: fn_18975
void CSteal::Render() {
  for (std::list<CSpriteParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    (*it)->Draw(1);
  }
}

// OFFSET: 0x00B4D750
// FUNCTION: fn_46189
__declspec(noinline) void CSteal::RenderParticle(CSpriteParticle* particle) {
  particle->Draw(1);
}

