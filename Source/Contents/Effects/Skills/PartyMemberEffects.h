#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_PARTYMEMBEREFFECTS_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_PARTYMEMBEREFFECTS_H

#include "Contents/Effects/Core/RagEffect.h"

class CRollingCutterRagEffect : public CRagEffect {
public:
  CRollingCutterRagEffect();
  ~CRollingCutterRagEffect() override;

  bool OnProcess() override;
  int GetDuration() override;
  void LaunchRings(std::int16_t alpha, const char* textureName);

  /* 11CA8 */ int duration;
  /* 11CAC */ int elapsed;
};

#endif
