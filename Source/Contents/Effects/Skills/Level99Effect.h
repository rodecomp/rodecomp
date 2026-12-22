#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_LEVEL99EFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_LEVEL99EFFECT_H

#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectPoint.h"

#include <cstddef>
#include <string>
#include <vector>

class CParticle;

class CLevel99Effect : public CEffect {
public:
  CLevel99Effect();
  ~CLevel99Effect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  void SetColor(short red, short green, short blue) override;
  void SetParticleTexture(std::string name) override;

  void AddRings();

  /* 00CC */ EffectPoint previousRingPoints[2];
  /* 00E4 */ std::vector<CParticle*> sparkles;
  /* 00F0 */ std::vector<CParticle*> sprites;

private:
  bool IsBaseEffect() const;
  void AddSparkles();
  void UpdateRingVertices(CParticle* particle);
  void UpdateRing(CParticle* particle);
  void UpdateSparkle(CParticle* particle);
  void RenderRing(CParticle* particle);
  void RenderSparkle(CParticle* particle);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CLevel99Effect, previousRingPoints) == 0xCC);
static_assert(offsetof(CLevel99Effect, sparkles) == 0xE4);
static_assert(offsetof(CLevel99Effect, sprites) == 0xF0);
#endif

#endif
