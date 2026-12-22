#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_PARTICLES_EZ2STREFFECTEX_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_PARTICLES_EZ2STREFFECTEX_H

#include "Contents/Effects/Core/Effect.h"

#include <cstddef>

struct CEZ2STRParticle;

class CEZ2STREffectEx : public CEffect {
public:
  CEZ2STREffectEx();
  ~CEZ2STREffectEx() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  void SetLifeTime(int argument) override;
  void SetDelay(int argument) override;
  void SetAngle(float argument) override;
  void SetPitch(float argument) override;
  void SetYaw(float argument) override;
  void SetScale(float argument) override;
  void SetAlpha(float argument) override;
  void SetFlipX(bool argument) override;
  void SetFlipY(bool argument) override;
  void EnableTimeLimit() override;
  void EnableGroundRender() override;

  unsigned char IsFinished();
  void UpdateParticle(CEZ2STRParticle* particle);
  void EndLoop(unsigned char fadeOut);

  /* 00CC */ CEZ2STRParticle* emitter;
  /* 00D0 */ unsigned char timed;
  /* 00D1 */ unsigned char padding_00D1[3];
  /* 00D4 */ int frameStep;
  /* 00D8 */ unsigned char alternateRender;
};

float ScreenAngle(const float* from, const float* to, const float* matrix);
float QuarterScreenAngle(const float* from, const float* to);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CEZ2STREffectEx, emitter) == 0xCC);
static_assert(offsetof(CEZ2STREffectEx, alternateRender) == 0xD8);
#endif

#endif
