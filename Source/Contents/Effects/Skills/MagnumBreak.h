#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_MAGNUMBREAK_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_MAGNUMBREAK_H

#include "Contents/Effects/Core/Effect.h"

class CParticle;

class CMagnumBreak : public CEffect {
public:
  CMagnumBreak();
  ~CMagnumBreak() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;

  void AddRing();
  void AddFireball();

  static void UpdateFireballVertices(CParticle* particle);

  /* 00CC */ std::vector<CParticle*> rings;
  /* 00D8 */ std::vector<CParticle*> fireballPieces;
  /* 00E4 */ float fadeStep;
  /* 00E8 */ int fadeFrame;
  /* 00EC */ int alpha;

private:
  void AdvanceRing(CParticle* ring);
  void AdvanceFireball(CParticle* wave);
  void RenderRing(CParticle* ring);
  void RenderFireball(CParticle* wave);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CMagnumBreak, fireballPieces) == 0xD8);
static_assert(offsetof(CMagnumBreak, alpha) == 0xEC);
static_assert(sizeof(CMagnumBreak) == 0xF0);
#endif

#endif
