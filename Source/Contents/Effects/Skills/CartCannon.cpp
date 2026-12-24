#include "Contents/Effects/Skills/CartCannon.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>

// OFFSET: 0x006FA900
// FUNCTION: fn_06894
CCartCannon::CCartCannon() : CEffect(EF_NONE) {
  this->currentPosition.x = 0.0f;
  this->currentPosition.y = 0.0f;
  this->currentPosition.z = 0.0f;
  this->stepDelta.x = 0.0f;
  this->stepDelta.y = 0.0f;
  this->stepDelta.z = 0.0f;
  this->startPosition.x = 0.0f;
  this->startPosition.y = 0.0f;
  this->startPosition.z = 0.0f;
  this->rotationParameter = 0;
}

// OFFSET: 0x006FA9C0
// FUNCTION: fn_46164
CCartCannon::~CCartCannon() {
}

// OFFSET: 0x006FAA80
// FUNCTION: fn_06896
void CCartCannon::Close() {
  FreeParticle(this->particle);
}

// OFFSET: 0x006FAA90
// FUNCTION: fn_06897
void CCartCannon::Open() {
  vector3d& current = this->currentPosition;
  current.x = this->positionVector.x;
  current.y = this->positionVector.y;
  current.z = this->positionVector.z;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&current, 5));
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
    particle->Open("mineffect\\new_cart_cannon\\new_cart_cannon\\new_cart_cannon.str");
  } else {
    particle->Open("new_cart_cannon\\new_cart_cannon\\new_cart_cannon.str");
  }
  particle->m_loop = true;
  this->particle = particle;

  this->speed = 1.0f;
  this->delay = 0;
  this->currentPosition.y -= 10.0f;
  vector3d target = this->sourcePositionVector;
  this->currentStep = 0;
  target.y -= 10.0f;

  const float deltaX = target.x - current.x;
  const float deltaY = target.y - current.y;
  const float deltaZ = target.z - current.z;
  this->stepDelta.x = deltaX;
  this->stepDelta.y = deltaY;
  this->stepDelta.z = deltaZ;

  const float length = SquareRoot(deltaY * deltaY + deltaX * deltaX + deltaZ * deltaZ);

  this->stepDelta.x /= 10.0f;
  this->stepDelta.y /= 10.0f;
  this->stepDelta.z /= 10.0f;

  if (length < 40.0f) {
    this->speed = 40.0f / length;
    this->stepDelta *= this->speed;
  }

  const float dy = target.y - current.y;
  const float dx = target.x - current.x;
  const float dz = target.z - current.z;
  const float inverse = 1.0f / SquareRoot(dx * dx + dy * dy + dz * dz);

  const vector3d moved = {inverse * dx * 4.0f + current.x, inverse * dy * 4.0f + current.y, inverse * dz * 4.0f + current.z};
  current.x = moved.x;
  this->startPosition.x = moved.x;
  current.y = moved.y;
  this->startPosition.y = moved.y;
  current.z = moved.z;
  this->startPosition.z = moved.z;

  this->positionVector.x = moved.x;
  this->positionVector.y = moved.y;
  this->positionVector.z = moved.z;

  CGameMode* mode = g_modeMgr.GetGameMode();
  const float angle = static_cast<float>(atan2(static_cast<double>(target.z - this->currentPosition.z), static_cast<double>(target.x - current.x)));
  float yaw = mode->CameraDesiredYaw() + angle / 3.141592f * 180.0f;
  if (yaw < 0.0f) {
    yaw += 360.0f;
  }
  yaw = 270.0f - yaw;
  if (yaw < 0.0f) {
    yaw += 360.0f;
  }
  this->particle->m_angle = yaw;
}

// OFFSET: 0x006FAEC0
// FUNCTION: fn_06898
bool CCartCannon::IsAlive() {
  if (static_cast<float>(this->currentStep) > 10.0f / this->speed) {
    return false;
  }

  return true;
}

// OFFSET: 0x006FAEF0
// FUNCTION: fn_06899
void CCartCannon::OnProcess() {
  if (this->delay > 0) {
    this->delay -= 16;
    return;
  }

  CEZ2STRParticle* particle = this->particle;
  if (particle) {
    const float step = static_cast<float>(this->currentStep);
    this->currentPosition.x = step * this->stepDelta.x + this->startPosition.x;
    this->currentPosition.y = step * this->stepDelta.y + this->startPosition.y;
    this->currentPosition.z = step * this->stepDelta.z + this->startPosition.z;

    this->positionVector.x = this->currentPosition.x;
    this->positionVector.y = this->currentPosition.y;
    this->positionVector.z = this->currentPosition.z;

    particle->position = this->currentPosition;
    particle->Process(0.0f, 0.0f, 0.0f);
  }

  ++this->currentStep;
}

// OFFSET: 0x006FAFC0
// FUNCTION: fn_46165
void CCartCannon::UpdateParticle(CEZ2STRParticle* particle) {
  if (!particle) {
    return;
  }

  const float step = static_cast<float>(this->currentStep);
  this->currentPosition.x = step * this->stepDelta.x + this->startPosition.x;
  this->currentPosition.y = step * this->stepDelta.y + this->startPosition.y;
  this->currentPosition.z = step * this->stepDelta.z + this->startPosition.z;
  this->positionVector.x = this->currentPosition.x;
  this->positionVector.y = this->currentPosition.y;
  this->positionVector.z = this->currentPosition.z;

  particle->position = this->currentPosition;
  particle->Process(0.0f, 0.0f, 0.0f);
}

// OFFSET: 0x006FB080
// FUNCTION: fn_06900
void CCartCannon::Render() {
  CEZ2STRParticle* particle = this->particle;
  if (particle) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    particle->DrawScreen(mode->camera->frame.view);
  }
}

// OFFSET: 0x006FB0B0
// FUNCTION: fn_46166
void CCartCannon::RenderParticle(CEZ2STRParticle* particle) {
  if (!particle) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  particle->DrawScreen(mode->camera->frame.view);
}

// OFFSET: 0x006FB0E0
// FUNCTION: fn_06901
void CCartCannon::SetDelay(int delay) {
  this->delay = delay;
}
