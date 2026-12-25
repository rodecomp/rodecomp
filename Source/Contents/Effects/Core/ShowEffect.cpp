#include "Contents/Effects/Core/ShowEffect.h"
#include "Contents/Actors/ActorEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/World/World.h"

// OFFSET: 0x00729400
// FUNCTION: fn_07441
CShowEffect::CShowEffect() : CEffect(EF_SHOW_EFFECT), effects() {
}

// OFFSET: 0x00729810
// FUNCTION: fn_07446
void CShowEffect::Add(int tag, int effectId) {
  const std::uint32_t actorId = this->actor;
  if (this->HasEffect(tag) || g_effectMgr->Find(actorId, effectId)) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  if (!effects->Spawn(actorId, effectId, ZeroVector3d(), 0, -1, 0, tag)) {
    if (!g_modeMgr.GetGameMode()) {
      return;
    }

    CWorld* world = g_modeMgr.GetGameMode()->scene;
    if (g_session.m_aid == actorId) {
      CAbleToMakeEffect* player = world->player;
      if (!player || !player->LaunchTaggedEffect(effectId, tag)) {
        return;
      }
    } else {
      CAbleToMakeEffect* target = static_cast<CAbleToMakeEffect*>(world->GetGameActorByAID(actorId));
      if (!target || !target->LaunchTaggedEffect(effectId, tag)) {
        return;
      }
    }
  }

  this->effects[tag] = static_cast<RagEffectID>(effectId);
}

// OFFSET: 0x00729910
// FUNCTION: fn_07447
void CShowEffect::Close() {
  if (this->effects.empty()) {
    return;
  }

  const std::uint32_t actorId = this->actor;
  CRenderObject* target = this->FindActor(actorId);

  for (auto it = this->effects.begin(); this->effects.end() != it; ++it) {
    if (target) {
      target->SendMsg(nullptr, AM_DELETE_TAGGED_EFFECT, it->first, static_cast<std::uint32_t>(it->second), 0, 0, 0, 0);
    } else if (g_effectMgr->HasAllocator(it->second)) {
      g_effectMgr->Retire(actorId, it->first, it->second);
    }
  }

  this->effects.clear();
}

// OFFSET: 0x007299F0
// FUNCTION: fn_52018
CRenderObject* CShowEffect::FindActor(std::uint32_t actorId) const {
  if (!g_modeMgr.GetGameMode()) {
    return nullptr;
  }

  CWorld* world = g_modeMgr.GetGameMode()->scene;
  if (!world) {
    return nullptr;
  }

  return world->GetGameActorByAID(actorId);
}

// OFFSET: 0x00729A30
// FUNCTION: fn_07448
int CShowEffect::Count() const {
  return this->effects.size();
}

// OFFSET: 0x00729A40
// FUNCTION: fn_52022
bool CShowEffect::HasEffect(int tag) const {
  return this->effects.find(tag) != this->effects.end();
}

// OFFSET: 0x00729A90
// FUNCTION: fn_07449
void CShowEffect::Remove(int tag) {
  if (!this->HasEffect(tag)) {
    return;
  }

  CRenderObject* target = this->FindActor(this->actor);
  if (!target) {
    return;
  }

  target->SendMsg(target, AM_DELETE_TAGGED_EFFECT, tag, static_cast<std::uint32_t>(this->effects[tag]), 0, 0, 0, 0);
  this->effects.erase(tag);
}
