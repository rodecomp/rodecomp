#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_SHOWEFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_SHOWEFFECT_H

#include "Contents/Effects/Core/Effect.h"

#include "Contents/Effects/Core/EffectTypes.h"

#include <cstdint>
#include <map>

class CRenderObject;

class CShowEffect : public CEffect {
public:
  /* 00CC */ std::map<int, RagEffectID> effects;

  CShowEffect();
  void Close() override;
  void Add(int tag, int effectId);
  void Remove(int tag);
  unsigned Count() const;
  bool HasEffect(int tag) const;
  CRenderObject* FindActor(std::uint32_t actorId) const;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CShowEffect, effects) == 0xCC);
static_assert(sizeof(CShowEffect) == 0xD4);
#endif

#endif
