#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Skills/PartyMemberEffects.h"
#include "Contents/Effects/Skills/WhirlwindEffect.h"
#include "Client/Application/LaunchInfo.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Textures/TextureCache.h"
#include "Script/LuaScript.h"
#include "Utility/Math/AffineMatrix.h"

#include <cstring>

struct CRollingCutterRagEffect : CRagEffect {
  __declspec(noinline) CRollingCutterRagEffect();
  ~CRollingCutterRagEffect() override;

  bool OnProcess() override;
  int GetDuration() override;
  void LaunchRings(std::int16_t alpha, const char* textureName);

  /* 11CA8 */ int duration;
  /* 11CAC */ int elapsed;
};

namespace {
  // INLINED
  void RecordLaunch(int effectId) {
    std::uint32_t recent[32];
    recent[0] = effectId;
    std::memcpy(recent + 1, g_launchInfo, 31);
    std::memcpy(g_launchInfo, recent, 8 * sizeof(recent[0]));
  }
}

// OFFSET: 0x00611ED0
// FUNCTION: fn_04336
CRollingCutterRagEffect::CRollingCutterRagEffect() : duration(60), elapsed(0) {
}

// OFFSET: 0x00611F40
// FUNCTION: fn_51225
CRollingCutterRagEffect::~CRollingCutterRagEffect() {
}

// OFFSET: 0x00612000
// FUNCTION: fn_04338
int CRollingCutterRagEffect::GetDuration() {
  return this->duration;
}

// OFFSET: 0x00612010
// FUNCTION: fn_04339
std::uint32_t CRagEffect::GetStateFlags() {
  return 0;
}

// OFFSET: 0x00612080
// FUNCTION: fn_51843
void CRollingCutterRagEffect::LaunchRings(std::int16_t alpha, const char* textureName) {
  this->lastPrim = this->LaunchEffectPrim(PP_GI_1, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->state.renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->state.duration = this->duration;
  this->lastPrim->state.textures = new CTexture*[this->lastPrim->state.totalTexture];
  this->lastPrim->state.textures[0] = g_texMgr.Load(textureName, 0, false, true, false);
  this->lastPrim->state.size = 4.0f;

  this->lastPrim->state.slots[0].life = 1;
  this->lastPrim->state.slots[0].process = 0;
  this->lastPrim->state.slots[0].fullDisplayAngle = 360;
  this->lastPrim->state.slots[0].maxHeight = 20.0f;
  this->lastPrim->state.slots[0].rotStart = 180;
  this->lastPrim->state.slots[0].alphaB = alpha + 135;
  this->lastPrim->state.slots[0].distance = 4.1f;
  this->lastPrim->state.slots[0].riseAngle = 80;
  this->lastPrim->state.slots[0].alphaT = 5;
  this->lastPrim->state.slots[0].vecBNow.y = 0.0f;

  this->lastPrim->state.slots[1].life = 1;
  this->lastPrim->state.slots[1].process = 0;
  this->lastPrim->state.slots[1].fullDisplayAngle = 360;
  this->lastPrim->state.slots[1].maxHeight = 19.0f;
  this->lastPrim->state.slots[1].rotStart = 270;
  this->lastPrim->state.slots[1].alphaB = alpha + 90;
  this->lastPrim->state.slots[1].distance = 4.1f;
  this->lastPrim->state.slots[1].riseAngle = 80;
  this->lastPrim->state.slots[1].alphaT = 5;
  this->lastPrim->state.slots[1].vecBNow.y = 0.0f;

  this->lastPrim->state.slots[2].life = 1;
  this->lastPrim->state.slots[2].process = 0;
  this->lastPrim->state.slots[2].fullDisplayAngle = 360;
  this->lastPrim->state.slots[2].maxHeight = 18.0f;
  this->lastPrim->state.slots[2].rotStart = 0;
  this->lastPrim->state.slots[2].alphaB = alpha + 45;
  this->lastPrim->state.slots[2].distance = 4.1f;
  this->lastPrim->state.slots[2].riseAngle = 80;
  this->lastPrim->state.slots[2].alphaT = 5;
  this->lastPrim->state.slots[2].vecBNow.y = 0.0f;

  this->lastPrim->state.slots[3].life = 1;
  this->lastPrim->state.slots[3].process = 0;
  this->lastPrim->state.slots[3].fullDisplayAngle = 360;
  this->lastPrim->state.slots[3].maxHeight = 17.0f;
  this->lastPrim->state.slots[3].rotStart = 90;
  this->lastPrim->state.slots[3].alphaB = alpha;
  this->lastPrim->state.slots[3].distance = 4.1f;
  this->lastPrim->state.slots[3].riseAngle = 80;
  this->lastPrim->state.slots[3].alphaT = 5;
  this->lastPrim->state.slots[3].vecBNow.y = 0.0f;

  for (int slot = 0; slot < 4; ++slot) {
    for (int height = 0; height < 21; ++height) {
      this->lastPrim->state.slots[slot].height[height] = 0.0f;
      this->lastPrim->state.slots[slot].flag1[height] = 0;
    }

    if (this->duration <= 60) {
      this->lastPrim->state.slots[slot].alphaB = 0;
      this->lastPrim->state.slots[slot].process = -5 * slot;
    }
  }
}

// OFFSET: 0x00612500
// FUNCTION: fn_04341
bool CRollingCutterRagEffect::OnProcess() {
  if (!this->parent) {
    return false;
  }

  if (g_updateTick > 0 && this->parent->render.flagsResetPending == 1) {
    this->parent->render.flags = 0;
    this->parent->render.flagsResetPending = 0;
  }

  const vector3d& parentPosition = this->parent->placement.position;
  this->placement.position = parentPosition;

  if (this->elapsed == 0) {
    const vector3d& player = g_modeMgr.GetGameMode()->scene->player->placement.position;
    const vector3d soundPosition = {this->placement.position.x - player.x, -100.0f, this->placement.position.z - player.z};
    g_soundMgr->PlayWave("effect\\EF_BeginSpell.wav", soundPosition.x, soundPosition.y, soundPosition.z, 250, 40, 1.0f, 0);
  }

  this->parent->render.angle += 12.0f;
  if (this->parent->render.angle >= 360.0f) {
    this->parent->render.angle -= 360.0f;
  }

  ++this->elapsed;
  if (this->elapsed >= this->GetDuration()) {
    CGameActor* actor = dynamic_cast<CGameActor*>(static_cast<CRenderObject*>(this->parent));
    if (actor) {
      actor->instant.Values()[1] = static_cast<int>(actor->GetInstant(1)) - 1;
      if (static_cast<int>(actor->GetInstant(1)) <= 0) {
        actor->render.angle = static_cast<int>(actor->GetInstant(0)) / 1000.0f;
      }
    }

    return false;
  }

  return true;
}

// OFFSET: 0x00CAA740
// FUNCTION: fn_49053
CRagEffect* EffectActor::CreateEffect(int effectId) {
  switch (effectId) {
  case EF_ROLLINGCAST:
    return new CRollingCutterRagEffect();
  case EF_KR_CHOP_CHOP_WHIRLWIND:
    return new CWhirlwindEffect();
  default:
    return new CRagEffect();
  }
}

// OFFSET: 0x00CADD60
// FUNCTION: fn_21069
CRagEffect* EffectActor::LaunchEffect(int effectId, vector3d deltaPos, float rotation) {
  if (effectId == EF_POISONREACT2) {
    this->effectLaunched = 1;
  } else if (effectId < 0) {
    return nullptr;
  } else if (effectId > kEffectIdLimit) {
    return nullptr;
  }

  RecordLaunch(effectId);

  CRagEffect* effect = this->CreateEffect(effectId);
  if (!effect) {
    return nullptr;
  }

  bool force = false;
  g_session.m_hotkeyScript->Call("IsForceRenderEffect", "d>b", effectId, &force);
  effect->forceRender = force;

  const int degrees = static_cast<int>(rotation);
  const float sine = ClientSine(degrees);
  const float cosine = ClientCosine(degrees);
  const float x = deltaPos.x * cosine - deltaPos.z * sine;
  const float z = deltaPos.z * cosine + deltaPos.x * sine;
  deltaPos.x = x;
  deltaPos.z = z;

  if (effectId == EF_MAKEBLUR && this->render.isCharacter == 0) {
    return nullptr;
  }

  if (!this) {
    return nullptr;
  }

  effect->Init(this, effectId, deltaPos);
  CGameMode* mode = g_modeMgr.GetGameMode();
  mode->scene->objects.push_back(effect);
  this->effectList.push_back(effect);
  return effect;
}

// OFFSET: 0x00CAE0F0
// FUNCTION: fn_21070
CRagEffect* EffectActor::LaunchEffect(int effectId, int duration) {
  CRagEffect* effect = this->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  if (effect) {
    effect->SendMsg(nullptr, AM_SET_DURATION, duration, 0, 0);
  }

  return effect;
}

// OFFSET: 0x00CAE160
// FUNCTION: fn_21071
CRagEffect* EffectActor::LaunchTaggedEffect(int effectId, std::uint32_t tag) {
  CRagEffect* effect = this->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  if (effect) {
    effect->tag = tag;
  }

  return effect;
}

// INLINED
bool PartyMemberEffects::Enabled() const {
  return this->mode && (this->mode->scene->isPKZone != 0 || this->mode->scene->isEventPVPMode != 0);
}

// INLINED
void PartyMemberEffects::EnsurePartyEffect(std::uint32_t accountId) {
  EffectActor* actor = static_cast<EffectActor*>(this->mode->scene->GetGameActorByAID(accountId));
  if (actor && !actor->HasId(EF_PARTY)) {
    actor->LaunchEffect(EF_PARTY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  }
}

