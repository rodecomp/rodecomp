#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_THROWEFFECTS_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_THROWEFFECTS_H

#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <vector>

class CParticle;

class CThrowItemEffect : public CEffect {
public:
  CThrowItemEffect();
  ~CThrowItemEffect() override;
  void Open() override;
  void UpdateParticle(CParticle* target);
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  void InitEvents() override;
  void InitFlameParticle(CParticle* particle);
  void InitEmptyBottleParticle(CParticle* particle);
  void InitOrbParticle(CParticle* particle);
  void InitializeParticle(CParticle* particle);
  void InitPotionParticle(CParticle* particle, int kind);
  void InitStoneParticle(CParticle* particle);
  void InitKunaiParticle(CParticle* particle);
  void InitCoinParticle(CParticle* particle);
  void InitSpinParticle(CParticle* particle);
  void InitTrajectory(CParticle* particle);
  void RenderParticle(CParticle* particle);
  void RotateOwner(CParticle* particle);
  void InitProjectileCount();
  short CalculateTrajectoryOffset(CParticle* particle);

  /* 00CC */ int travelFrames;
  /* 00D0 */ int launchDelay;
  /* 00D4 */ int projectileCount;
  /* 00D8 */ int trailCount;
  /* 00DC */ float heightDelta;
  /* 00E0 */ float arcHeight;
  /* 00E4 */ int trailAlpha;
  /* 00E8 */ float trailRotation;
  /* 00EC */ vector3d trail;
  /* 00F8 */ std::vector<CParticle*> particles;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CThrowItemEffect, particles) == 0xF8);
#endif

class CVolcanoEffect : public CEffect {
public:
  CVolcanoEffect();
  ~CVolcanoEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  void AddRings();
  void UpdateRing(CParticle* particle);
  void UpdateRingVertices(CParticle* particle);
  void SetRingTexture(CParticle* particle, int id);
  void RenderParticle(CParticle* particle);
  void UpdateAlpha(CParticle* particle, int id);

  /* 00CC */ EffectPoint lastPoints[2];
  /* 00E4 */ std::vector<CParticle*> particles;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CVolcanoEffect, lastPoints) == 0xCC);
static_assert(offsetof(CVolcanoEffect, particles) == 0xE4);
#endif

#endif
