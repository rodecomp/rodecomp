#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_SKILLEFFECTS_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_SKILLEFFECTS_H

#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include <cstddef>
#include <list>
#include <vector>

class CEZ2STRParticle;
class CParticle;
class CSpriteParticle;

class CMeteorEffect : public CEffect {
public:
  CMeteorEffect() : CEffect(EF_NONE), quakeFrame(12) {}

  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  ~CMeteorEffect() override;

  /* 00CC */ std::vector<CSpriteParticle*> particles;
  /* 00D8 */ long long quakeFrame;

private:
  void CreateMeteor();
  void CreateMeteorShower();
  void UpdateParticle(CSpriteParticle* particle);
  void RenderParticle(CSpriteParticle* particle);
};

class CShadowExceedNew : public CEffect {
public:
  CShadowExceedNew() : CEffect(EF_SHC_SHADOW_EXCEED), drawBackEmitters(0) {}

  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  ~CShadowExceedNew() override;

  /* 00CC */ unsigned char drawBackEmitters;
  /* 00D0 */ std::list<CEZ2STRParticle*> frontEmitters;
  /* 00D8 */ std::list<CEZ2STRParticle*> backEmitters;
};

class CSprArrowEffect : public CEffect {
public:
  CSprArrowEffect()
      : CEffect(EF_SPR_ARROW), spriteParticle(nullptr), startTick(0), start{0.0f, 0.0f, 0.0f}, velocity{0.0f, 0.0f, 0.0f},
        travelSpeedScale(1.0f), heading(0), delayFrames(0), spriteFrame(0), launched(0),
        alive(1) {}

  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  ~CSprArrowEffect() override;
  void SetBulletSprite(int job);
  /* 00CC */ CSpriteParticle* spriteParticle;
  /* 00D0 */ std::uint32_t startTick;
  /* 00D4 */ vector3d start;
  /* 00E0 */ vector3d velocity;
  /* 00EC */ float travelSpeedScale;
  /* 00F0 */ float heading;
  /* 00F4 */ float delayFrames;
  /* 00F8 */ int spriteFrame;
  /* 00FC */ unsigned char launched;
  /* 00FD */ bool alive;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CMeteorEffect) == 0xE0);
static_assert(offsetof(CMeteorEffect, quakeFrame) == 0xD8);
static_assert(sizeof(CShadowExceedNew) == 0xE0);
static_assert(offsetof(CShadowExceedNew, backEmitters) == 0xD8);
static_assert(sizeof(CSprArrowEffect) == 0x100);
static_assert(offsetof(CSprArrowEffect, alive) == 0xFD);
#endif

#endif
