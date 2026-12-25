#include "Contents/Effects/Skills/AMachineEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"

namespace {
  enum AMachineState : int {
    A_MACHINE_ATTACK_WAITING = 0,
    A_MACHINE_ATTACK = 1,
    A_MACHINE_WAITING = 2,
  };
}

// OFFSET: 0x006F6510
// FUNCTION: fn_06846
CAMachineEffect::CAMachineEffect() : CEffect(EF_NONE), state(A_MACHINE_ATTACK_WAITING) {
}

// OFFSET: 0x006F6770
// FUNCTION: fn_46157
CAMachineEffect::~CAMachineEffect() {
}

// OFFSET: 0x006F6A00
// FUNCTION: fn_46158
__forceinline CEZ2STRParticle* CAMachineEffect::FindStateParticle(int state) {
  auto it = this->stateParticles.find(state);
  if (it != this->stateParticles.end()) {
    return it->second;
  }
  return nullptr;
}

// OFFSET: 0x006F6A50
// FUNCTION: fn_06851
void CAMachineEffect::Open() {
  this->retained = 1;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (particle) {
    particle->Load("a_machine\\a_machine\\a_machine_attack_waiting.str");
    this->stateParticles[A_MACHINE_ATTACK_WAITING] = particle;
  }

  particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (particle) {
    particle->Load("a_machine\\a_machine\\a_machine_attack.str");
    this->stateParticles[A_MACHINE_ATTACK] = particle;
  }

  particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (particle) {
    particle->Load("a_machine\\a_machine\\a_machine_waiting.str");
    particle->m_loop = true;
    this->stateParticles[A_MACHINE_WAITING] = particle;
  }
}

// OFFSET: 0x006F6940
// FUNCTION: fn_06850
void CAMachineEffect::Close() {
  for (std::map<int, CEZ2STRParticle*>::iterator it = this->stateParticles.begin(); it != this->stateParticles.end(); ++it) {
    if (it->second) {
      FreeParticle(it->second);
      it->second = nullptr;
    }
  }
  this->stateParticles.clear();
}

// OFFSET: 0x006F6DB0
// FUNCTION: fn_06853
void CAMachineEffect::OnProcess() {
  const int key = this->state;
  std::map<int, CEZ2STRParticle*>::iterator it = this->stateParticles.find(key);
  CEZ2STRParticle* particle = it == this->stateParticles.end() ? nullptr : it->second;
  if (!particle) {
    return;
  }

  const vector3d position = this->positionVector;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  vector3d viewPosition;
  viewPosition.MatrixMult(position, view);
  const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
  viewPosition += vector3d(0.0f, -8.0f, 0.0f);
  vector3d& particlePosition = particle->position;
  vector3d worldPosition;
  worldPosition.MatrixMult(viewPosition, inverse);
  particlePosition = worldPosition;
  if (!particle->Process(0.0f, 0.0f, 0.0f)) {
    this->SetState(A_MACHINE_WAITING);
  }
}

// OFFSET: 0x006F7000
// FUNCTION: fn_06854
void CAMachineEffect::Render() {
  CEZ2STRParticle* particle = this->FindStateParticle(this->state);
  if (!particle) {
    return;
  }

  particle->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
}

// OFFSET: 0x006F6DA0
// FUNCTION: fn_06852
bool CAMachineEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x006F7070
// FUNCTION: fn_06855
void CAMachineEffect::PlayAttack() {
  CEZ2STRParticle* particle = this->FindStateParticle(A_MACHINE_ATTACK);
  if (!particle) {
    return;
  }

  particle->Restart();
  this->state = A_MACHINE_ATTACK;
}

// OFFSET: 0x006F70E0
// FUNCTION: fn_06856
void CAMachineEffect::SetState(int state) {
  CEZ2STRParticle* particle = this->FindStateParticle(state);
  if (!particle) {
    return;
  }

  particle->Restart();
  this->state = state;
}
