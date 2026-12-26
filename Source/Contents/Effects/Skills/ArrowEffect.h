#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_ARROWEFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_ARROWEFFECT_H

#include "Contents/Actors/RenderObject.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <cstdint>

class CArrowEffect : public CRenderObject {
public:
  CArrowEffect();
  ~CArrowEffect() override;

  bool OnProcess() override;
  void
  SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) override;

  void Reset();

  /* 0138 */ vector3d startPos;
  /* 0144 */ vector3d velocity;
  /* 0150 */ vector3d targetPos;
  /* 015C */ float speedScale;
  /* 0160 */ float startFrame;
  /* 0164 */ std::uint32_t targetAid;
  /* 0168 */ int frameCount;
  /* 016C */ int padding_016C;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CArrowEffect) == 0x170);
static_assert(offsetof(CArrowEffect, startPos) == 0x138);
static_assert(offsetof(CArrowEffect, speedScale) == 0x15C);
static_assert(offsetof(CArrowEffect, frameCount) == 0x168);
#endif

#endif
