#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_SOULCOLLECTEFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_SOULCOLLECTEFFECT_H

#include "Contents/Effects/Core/Effect.h"

#include <cstddef>
#include <list>

class CParticle;

class CSoulCollectEffect : public CEffect {
public:
  CSoulCollectEffect();
  ~CSoulCollectEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;

private:
  __forceinline void AddParticlePair();
  void RemoveParticlePair();
  void UpdateParticle(CParticle* particle);
  void RenderParticle(CParticle* particle);

public:
  /* 00CC */ std::list<CParticle*> particles;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CSoulCollectEffect) == 0xD4);
static_assert(offsetof(CSoulCollectEffect, particles) == 0xCC);
#endif

#endif
