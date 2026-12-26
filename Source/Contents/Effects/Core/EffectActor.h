#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTACTOR_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTACTOR_H

#include "Contents/Actors/RenderObject.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <list>

struct CRagEffect;

class CAbleToMakeEffect : public CRenderObject {
public:
  CAbleToMakeEffect();
  ~CAbleToMakeEffect() override;
  void
  SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) override;
  bool HasId(int id) const;
  bool Contains(const CRagEffect* effect) const;
  CRagEffect* FindEffect(int id) const;
  void ReleaseEffects();
  void ResetEffect(int id, bool launch, short red, short green, short blue, int destinationBlend);
  void ResetEffectState();
  CRagEffect* CreateEffect(int effectId);
  CRagEffect* LaunchEffect(int effectId, vector3d deltaPos, float rotation);
  CRagEffect* LaunchEffect(int effectId, int duration);
  CRagEffect* LaunchTaggedEffect(int effectId, std::uint32_t tag);
  void LaunchGreenCasting();

  /* 0138 */ int launchEffectId;
  /* 013C */ int launchSkillLevel;
  /* 0140 */ std::uint32_t effectLaunched;
  /* 0144 */ std::list<CRagEffect*> effectList;
  /* 014C */ CRagEffect* firstEffect;
  /* 0150 */ CRagEffect* secondEffect;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CAbleToMakeEffect) == 0x158);
static_assert(offsetof(CAbleToMakeEffect, launchEffectId) == 0x138);
static_assert(offsetof(CAbleToMakeEffect, effectList) == 0x144);
static_assert(offsetof(CAbleToMakeEffect, secondEffect) == 0x150);
#endif

#endif
