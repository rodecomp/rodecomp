#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"

// OFFSET: 0x00CA8C40
// FUNCTION: fn_20993
EffectActor::~EffectActor() {
  if (!this->effectList.empty()) {
    for (std::list<CRagEffect*>::iterator it = this->effectList.begin(); it != this->effectList.end(); ++it) {
      if (*it) {
        CRagEffect* effect = *it;
        effect->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
      }
    }
    this->effectList.erase(this->effectList.begin(), this->effectList.end());
  }
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
}

// OFFSET: 0x00CAF170
// FUNCTION: fn_51884
void EffectActor::ReleaseEffects() {
  if (!this->effectList.empty()) {
    for (std::list<CRagEffect*>::iterator it = this->effectList.begin(); it != this->effectList.end(); ++it) {
      if (*it) {
        (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
      }
    }
    this->effectList.erase(this->effectList.begin(), this->effectList.end());
  }
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
}

// OFFSET: 0x00CAFC60
// FUNCTION: fn_51968
void EffectActor::ResetEffect(int id, bool launch, short red, short green, short blue, int destinationBlend) {
  while (this->HasId(id)) {
    const std::int64_t effectId = id;
    this->SendMsg(nullptr, AM_DELETE_EFFECT, effectId, 0, 0, 0, 0, 0);
  }

  if (launch) {
    const vector3d position = this->placement.position;
    CEffect* effect = g_effectMgr->Spawn(this->render.accountId, id, position, 0, -1, 0, 0);
    if (effect) {
      effect->SetColor(red, green, blue);
      effect->SetDestinationBlend(destinationBlend);
    }
  }
}

// OFFSET: 0x00CAF4B0
// FUNCTION: fn_21083
void EffectActor::ResetEffectState() {
  this->launchEffectId = -1;
  this->launchSkillLevel = 0;
  this->effectLaunched = 0;
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
  this->hover.translucentOther[0] = 0;
}
