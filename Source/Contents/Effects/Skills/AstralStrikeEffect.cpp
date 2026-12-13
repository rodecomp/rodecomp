#include "Contents/Effects/Skills/AstralStrikeEffect.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include <algorithm>
#include <cstdlib>
#include <string>

namespace {
// INLINED
__forceinline int RandomIndex(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}
// INLINED
__forceinline bool IsParticleActive(const CEZ2STRParticle* particle) {
  if (0.0f == particle->life) {
    return true;
  }
  return particle->life * 60.0f > static_cast<float>(particle->elapsedFrames);
}
}

// OFFSET: 0x006F4830
// FUNCTION: fn_06828
CAstralStrikeEffect::CAstralStrikeEffect() : CEffect(EF_ASTRAL_STRIKE) {
}

// OFFSET: 0x006F48D0
// FUNCTION: fn_46102
__declspec(noinline) CAstralStrikeEffect::~CAstralStrikeEffect() {
}

// OFFSET: 0x006F49D0
// FUNCTION: fn_06830
void CAstralStrikeEffect::Init() {
  CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  bottom->Load(std::string("astralstrike\\astralstrike_bottom\\astralstrike_bottom.str"));
  this->emitters.push_back(bottom);

  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\AG_ASTRAL_STRIKE1.wav", 0, 0);

  CEZ2STRParticle* strike = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  strike->Load(std::string("astralstrike\\astralstrike\\astralstrike.str"));
  this->emitters.push_back(strike);
}

// OFFSET: 0x006F4C50
// FUNCTION: fn_06831
void CAstralStrikeEffect::SpawnStrike() {
  const __int64 ranges[10] = {5, 5, 5, 7, 7, 7, 9, 9, 9, 11};
  const __int64 range = ranges[std::min<unsigned int>(this->effectLevel, 10) - 1] * 50;

  vector3d position = this->positionVector;
  const int span = static_cast<int>(range) + 1;
  const int offsetX = RandomIndex(span);
  const float half = static_cast<float>(range) * 0.5f;
  position.x += (static_cast<float>(offsetX) - half) * 0.1f;
  const int offsetZ = RandomIndex(span);
  position.z += (static_cast<float>(offsetZ) - half) * 0.1f;

  int kind = rand() % 3;
  if (kind < 0) {
    kind = 0;
  }

  switch (kind) {
  case 0: {
    CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 13));
    bottom->Load(std::string("astralstrike\\astralstrike_sub_1_bottom\\astralstrike_sub_1_bottom.str"));
    this->strikes.push_back(bottom);
    CEZ2STRParticle* strike = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
    strike->Load(std::string("astralstrike\\astralstrike_sub_1\\astralstrike_sub_1.str"));
    this->strikes.push_back(strike);
    break;
  }
  case 1: {
    CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 13));
    bottom->Load(std::string("astralstrike\\astralstrike_sub_2_bottom\\astralstrike_sub_2_bottom.str"));
    this->strikes.push_back(bottom);
    CEZ2STRParticle* strike = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
    strike->Load(std::string("astralstrike\\astralstrike_sub_2\\astralstrike_sub_2.str"));
    this->strikes.push_back(strike);
    break;
  }
  case 2: {
    CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 13));
    bottom->Load(std::string("astralstrike\\astralstrike_sub_3_bottom\\astralstrike_sub_3_bottom.str"));
    this->strikes.push_back(bottom);
    CEZ2STRParticle* strike = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&position, 5));
    strike->Load(std::string("astralstrike\\astralstrike_sub_3\\astralstrike_sub_3.str"));
    this->strikes.push_back(strike);
    break;
  }
  }

  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\AG_ASTRAL_STRIKE2.wav", this->frame + 1, 0);
}

// OFFSET: 0x006F5430
// FUNCTION: fn_06832
void CAstralStrikeEffect::Close() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    FreeParticle(*it);
  }
  this->emitters.clear();

  for (auto it = this->strikes.begin(); it != this->strikes.end(); ++it) {
    FreeParticle(*it);
  }
  this->strikes.clear();
}

// OFFSET: 0x006F54A0
// FUNCTION: fn_06833
void CAstralStrikeEffect::Open() {
  this->Init();
}

// OFFSET: 0x006F54B0
// FUNCTION: fn_06834
bool CAstralStrikeEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x006F5730
// FUNCTION: fn_46278
__forceinline void CAstralStrikeEffect::ProcessParticle(CEZ2STRParticle* particle) {
  if (particle) {
    particle->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x006F54C0
// FUNCTION: fn_06835
void CAstralStrikeEffect::OnProcess() {
  for (auto it = this->emitters.begin(); it != this->emitters.end();) {
    if (IsParticleActive(*it) == true) {
      this->ProcessParticle(*it);
      ++it;
    } else {
      FreeParticle(*it);
      it = this->emitters.erase(it);
    }
  }

  if (this->ActorExists() == true && this->emitters.empty()) {
    const __int64 intervals[10] = {11, 11, 11, 9, 9, 9, 7, 7, 7, 5};
    if (0 == this->frame % intervals[std::min<unsigned int>(this->effectLevel, 10) - 1]) {
      this->SpawnStrike();
    }
  }

  for (auto it = this->strikes.begin(); it != this->strikes.end();) {
    if (IsParticleActive(*it) == true) {
      this->ProcessParticle(*it);
      ++it;
    } else {
      FreeParticle(*it);
      it = this->strikes.erase(it);
    }
  }
}

// OFFSET: 0x006F57F0
// FUNCTION: fn_46279
__forceinline void CAstralStrikeEffect::RenderParticle(CEZ2STRParticle* particle) {
  if (particle) {
    particle->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}

// OFFSET: 0x006F5760
// FUNCTION: fn_06836
void CAstralStrikeEffect::Render() {
  for (auto it = this->emitters.begin(); it != this->emitters.end(); ++it) {
    this->RenderParticle(*it);
  }

  for (auto it = this->strikes.begin(); it != this->strikes.end(); ++it) {
    this->RenderParticle(*it);
  }
}
