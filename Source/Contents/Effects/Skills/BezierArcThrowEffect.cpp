#include "Contents/Effects/Skills/BezierArcThrowEffect.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/World/World.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>
#include <cstring>

// INLINED
static inline vector3d Subtract(const vector3d& left, const vector3d& right) {
  return vector3d{left.x - right.x, left.y - right.y, left.z - right.z};
}

// INLINED
static vector3d TransformToView(const matrix& view, const vector3d& point) {
  vector3d result;
  result.x = point.x * view.values[0];
  result.x += point.y * view.values[3];
  result.x += point.z * view.values[6];
  result.x += view.values[9];
  result.y = point.y * view.values[4];
  result.y += point.x * view.values[1];
  result.y += point.z * view.values[7];
  result.y += view.values[10];
  result.z = point.y * view.values[5];
  result.z += point.x * view.values[2];
  result.z += point.z * view.values[8];
  result.z += view.values[11];
  return result;
}

// INLINED
static vector3d TransformToWorld(const matrix& inverse, const vector3d& point) {
  vector3d result;
  result.x = point.y * inverse.values[3];
  result.x += point.x * inverse.values[0];
  result.x += point.z * inverse.values[6];
  result.x += inverse.values[9];
  result.y = point.y * inverse.values[4];
  result.y += point.x * inverse.values[1];
  result.y += point.z * inverse.values[7];
  result.y += inverse.values[10];
  result.z = point.y * inverse.values[5];
  result.z += point.x * inverse.values[2];
  result.z += point.z * inverse.values[8];
  result.z += inverse.values[11];
  return result;
}

// INLINED
static inline vector3d TransformPoint(const matrix& transform, const vector3d& point) {
  vector3d result;
  result.x = point.x * transform.values[0] + point.y * transform.values[3] + point.z * transform.values[6] + transform.values[9];
  result.y = point.x * transform.values[1] + point.y * transform.values[4] + point.z * transform.values[7] + transform.values[10];
  result.z = point.x * transform.values[2] + point.y * transform.values[5] + point.z * transform.values[8] + transform.values[11];
  return result;
}

// OFFSET: 0x007AAE10
// FUNCTION: fn_46533
__forceinline CBezierArcThrowEffect::CBezierArcThrowEffect(const std::string& name) : CEffect(EF_NONE), m_name(name) {
  this->m_target.x = 0.0f;
  this->m_target.y = 0.0f;
  this->m_target.z = 0.0f;
}

// OFFSET: 0x007AAEA0
// FUNCTION: fn_09102
CThunderingOrb::CThunderingOrb(const std::string& name) : CBezierArcThrowEffect(name) {}

// OFFSET: 0x007AAF40
// FUNCTION: fn_09103
CWindBomb::CWindBomb(const std::string& name) : CBezierArcThrowEffect(name) {}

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


// INLINED
static __forceinline float BezierWeight(float value) {
  return static_cast<float>(std::pow(static_cast<double>(value), 2.0));
}


// OFFSET: 0x007AB1C0
// FUNCTION: fn_52059
vector3d CBezierArcThrowEffect::InterpolateArc(vector3d start, vector3d middle, vector3d end, float amount) {
  const float remaining = 1.0f - amount;
  const vector3d first = start * BezierWeight(remaining);
  const vector3d last = end * BezierWeight(amount);
  const vector3d arc = middle * ((amount + amount) * remaining);
  return vector3d{arc.x + last.x + first.x, arc.y + last.y + first.y, arc.z + last.z + first.z};
}

// INLINED
static __forceinline void StoreBezierPosition(CEZ2STRParticle* particle, float mx, float my, float mz, float lx, float ly, float lz, float fx, float fy, float fz) {
  particle->position.x = mx + lx + fx;
  particle->position.y = my + ly + fy;
  particle->position.z = mz + lz + fz;
}


// INLINED
static __forceinline vector3d BezierMiddleVec(vector3d rotated, float scale) {
  return rotated * scale;
}

// OFFSET: 0x007AB340
// FUNCTION: fn_09110
void CBezierArcThrowEffect::OnProcess() {
  if (this->m_active == false) {
    return;
  }

  const float& progress = this->m_progress;
  CRenderObject* const actor = FindRenderObject(this->actor);
  if (!actor || !this->m_particle) {
    this->m_active = 0;
    return;
  }

  const vector3d& startRef = this->m_target;
  matrix rotation;
  const vector3d actorPos = actor->placement.position;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  vector3d actorView{TransformToView(view, actorPos)};
  float targetViewX;
  targetViewX = this->m_target.y * view.values[3] + this->m_target.x * view.values[0] + this->m_target.z * view.values[6] + view.values[9];

  if (targetViewX >= actorView.x) {
    rotation.MakeYRotation(240.0f / 180.0f * 3.141592f);
  } else {
    rotation.MakeYRotation(120.0f / 180.0f * 3.141592f);
  }

  actorView.y = actorView.y - 10.0f;
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  vector3d ctrlPt{TransformToWorld(inverse, actorView)};
  this->m_progress = this->m_progress - 0.07f;

  const vector3d delta = Subtract(this->m_target, ctrlPt);

  const float distSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
  const float dist = SquareRoot(distSq);
  const float invDist = 1.0f / SquareRoot(distSq);

  vector3d norm;
  norm.x = invDist * delta.x * dist;
  norm.y = invDist * delta.y * dist;
  norm.z = invDist * delta.z * dist;

  vector3d rotated;
  rotated = TransformPoint(rotation, norm);
  vector3d start = startRef;
  float t = progress;
  float u = 1.0f - t;
  const vector3d firstVec = start * BezierWeight(u);
  const EffectPoint first{firstVec.x, firstVec.y, firstVec.z};
  const vector3d lastVec = ctrlPt * BezierWeight(t);
  const EffectPoint last{lastVec.x, lastVec.y, lastVec.z};
  rotated += this->m_target;
  CEZ2STRParticle* const& particle = this->m_particle;
  const float middleWeight = (t + t) * u;
  const vector3d middleVec = BezierMiddleVec(rotated, middleWeight);
  const EffectPoint middle{middleVec.x, middleVec.y, middleVec.z};

  StoreBezierPosition(particle, middle.x, middle.y, middle.z, last.x, last.y, last.z, first.x, first.y, first.z);

  particle->Process(0.0f, 0.0f, 0.0f);
  if (0.0f >= progress) {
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
