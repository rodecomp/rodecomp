#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTMAKER_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTMAKER_H

#include "Contents/Effects/Core/EffectActor.h"

#include <cstddef>

class CEffectMaker : public CAbleToMakeEffect {
public:
  CEffectMaker();
  ~CEffectMaker() override;
  bool OnProcess() override;
  void
  SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) override;
  void Render(int argument) override;

  void Reset();

  /* 0158 */ unsigned elapsedFrames;
  /* 015C */ unsigned spawnInterval;
  /* 0160 */ int effectId;
  /* 0164 */ float parameters[4];
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CEffectMaker, elapsedFrames) == 0x158);
static_assert(offsetof(CEffectMaker, parameters) == 0x164);
#endif

#endif
