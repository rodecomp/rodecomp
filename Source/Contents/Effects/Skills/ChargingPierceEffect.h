#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_CHARGINGPIERCEEFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_CHARGINGPIERCEEFFECT_H

#include "Contents/Effects/Core/Effect.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <cstdint>
#include <list>

class CParticle;
class CEZ2STRParticle;

struct ChargingPierceOffset : vector3d {
  // INLINED
  ChargingPierceOffset() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
  }

  // INLINED
  ChargingPierceOffset(float offsetX, float offsetY, float offsetZ) {
    this->x = offsetX;
    this->y = offsetY;
    this->z = offsetZ;
  }
};

class CChargingPierceEffect : public CEffect {
public:
  CChargingPierceEffect();
  ~CChargingPierceEffect() override;

  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;

  int ActiveCount();
  void CreateSpark(int index, int count);
  __declspec(noinline) void SetCount(std::uint64_t count);
  void UpdateSpark(CParticle* spark, int index);
  void RenderSpark(CParticle* spark);
  __declspec(noinline) void UpdateParticle(CEZ2STRParticle* particle, int index);

  /* 00CC */ ChargingPierceOffset offsets[10];
  /* 0144 */ CParticle* sparks[10];
  /* 016C */ CEZ2STRParticle* emitters[10];
};

class CChargingPierceNewEffect : public CEffect {
public:
  CChargingPierceNewEffect();
  ~CChargingPierceNewEffect() override;

  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;

  void SetCount(int count);

  __declspec(noinline) CEZ2STRParticle* CreateParticle(const vector3d* position);
  __declspec(noinline) void RenderParticle(CEZ2STRParticle* particle);

  /* 00CC */ std::list<CEZ2STRParticle*> emitters;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CChargingPierceEffect) == 0x194);
static_assert(offsetof(CChargingPierceEffect, sparks) == 0x144);
static_assert(offsetof(CChargingPierceEffect, emitters) == 0x16C);
static_assert(sizeof(CChargingPierceNewEffect) == 0xD4);
#endif

#endif
