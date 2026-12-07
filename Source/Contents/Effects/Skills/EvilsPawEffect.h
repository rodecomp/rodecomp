#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_EVILSPAWEFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_EVILSPAWEFFECT_H

#include "Contents/Effects/Core/Effect.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <string>
#include <vector>

class CParticle;

class CEvilsPawEffect : public CEffect {
public:
  CEvilsPawEffect();
  ~CEvilsPawEffect() override;

  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  void ResetParticles() override;
  void AddParticle();
  __forceinline void InitializeParticle(CParticle* particle);
  void UpdateParticle(CParticle* particle);
  void RenderParticle(CParticle* particle);

  /* 00CC */ std::vector<CParticle*> particles;
  /* 00D8 */ int frameDelay;
  /* 00DC */ int size;
  /* 00E0 */ int delayCounter;
  /* 00E4 */ vector3d offset;
  /* 00F0 */ std::vector<std::string> textures;
  /* 00FC */ int textureIndex;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CEvilsPawEffect) == 0x100);
static_assert(offsetof(CEvilsPawEffect, particles) == 0xCC);
static_assert(offsetof(CEvilsPawEffect, offset) == 0xE4);
static_assert(offsetof(CEvilsPawEffect, textures) == 0xF0);
static_assert(offsetof(CEvilsPawEffect, textureIndex) == 0xFC);
#endif

#endif
