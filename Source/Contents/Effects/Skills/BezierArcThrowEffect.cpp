#include "Contents/Effects/Skills/BezierArcThrowEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/World/World.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>

// INLINED
template <int Site>
CBezierArcThrowEffect::CBezierArcThrowEffect(const std::string& name, BezierArcTag<Site>) : CEffect(EF_NONE), m_name(name) {
}

// OFFSET: 0x007AAE10
// FUNCTION: fn_46533
CBezierArcThrowEffect::CBezierArcThrowEffect(const std::string& name) : CEffect(EF_NONE), m_name(name) {
}

// OFFSET: 0x007AAEA0
// FUNCTION: fn_09102
CThunderingOrb::CThunderingOrb(const std::string& name) : CBezierArcThrowEffect(name, BezierArcTag<0>()) {}

// OFFSET: 0x007AAF40
// FUNCTION: fn_09103
CWindBomb::CWindBomb(const std::string& name) : CBezierArcThrowEffect(name, BezierArcTag<1>()) {}

// OFFSET: 0x007AAFE0
// FUNCTION: fn_46016
CBezierArcThrowEffect::~CBezierArcThrowEffect() {
}

// OFFSET: 0x007AB290
// FUNCTION: fn_09107
void CBezierArcThrowEffect::Close() {
  if (this->m_particle) {
    FreeParticle(this->m_particle);
    this->m_particle = nullptr;
  }
}

// OFFSET: 0x007AB2C0
// FUNCTION: fn_09108
void CBezierArcThrowEffect::Open() {
  this->m_particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (this->m_particle) {
    this->m_particle->Load(this->m_name);
    this->m_particle->m_loop = true;
    this->m_target.x = 0.0f;
    this->m_target.y = 0.0f;
    this->m_target.z = 0.0f;
    this->m_progress = 1.0f;
    this->m_active = true;
  }
}

// OFFSET: 0x007AB1C0
// FUNCTION: fn_52059
vector3d CBezierArcThrowEffect::InterpolateArc(vector3d start, vector3d middle, vector3d end, float amount) {
  const float remaining = 1.0f - amount;
  const vector3d first = start * static_cast<float>(std::pow(remaining, 2));
  const vector3d last = end * static_cast<float>(std::pow(amount, 2));
  const vector3d arc = middle * ((amount + amount) * remaining);
  return vector3d{arc.x + last.x + first.x, arc.y + last.y + first.y, arc.z + last.z + first.z};
}

// OFFSET: 0x007AB340
// FUNCTION: fn_09110
void CBezierArcThrowEffect::OnProcess() {
  if (this->m_active == false) {
    return;
  }

  CRenderObject* const actor = FindRenderObject(this->actor);
  if (!actor || !this->m_particle) {
    this->m_active = false;
    return;
  }

  vector3d position = actor->placement.position;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  vector3d viewPosition;
  viewPosition.MatrixMult(position, view);
  vector3d targetView;
  targetView.MatrixMult(this->m_target, view);
  matrix rotation;
  if (targetView.x >= viewPosition.x) {
    rotation.MakeYRotation(240.0f / 180.0f * 3.141592f);
  } else {
    rotation.MakeYRotation(120.0f / 180.0f * 3.141592f);
  }
  viewPosition.y -= 10.0f;
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  position.MatrixMult(viewPosition, inverse);
  this->m_progress -= 0.07f;
  const vector3d& end = position;
  vector3d direction = this->m_target - end;
  const float distance = direction.Magnitude();
  const float inverseLength = 1.0f / direction.Magnitude();
  direction = direction * inverseLength * distance;
  vector3d middle;
  middle.MatrixMult(direction, rotation);
  middle.x += this->m_target.x;
  middle.y += this->m_target.y;
  middle.z += this->m_target.z;
  this->m_particle->position = this->InterpolateArc(this->m_target, middle, end, this->m_progress);

  this->m_particle->Process(0.0f, 0.0f, 0.0f);
  if (this->m_progress <= 0.0f) {
    FreeParticle(this->m_particle);
    this->m_particle = nullptr;
  }
}

// OFFSET: 0x007AB800
// FUNCTION: fn_09111
void CBezierArcThrowEffect::Render() {
  if (this->m_particle) {
    this->m_particle->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x007AB830
// FUNCTION: fn_09112
void CBezierArcThrowEffect::SetTarget(const vector3d& target) {
  this->m_target = target;
}
