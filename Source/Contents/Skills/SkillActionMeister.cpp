#include "Contents/Actors/ActorEnums.h"
#include "Contents/Skills/SkillId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Skills/SkillActionForms.h"
#include "Utility/Math/Vector3d.h"

class CSkillAction_MT_SPARK_BLASTER : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_MT_TRIPLE_LASER : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) override;
};

class CSkillAction_MT_MIGHTY_SMASH : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  bool KeepSkillAttackSpeed() override;
};

class CSkillAction_MT_ENERGY_CANNONADE : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_MT_RUSH_STRIKE : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_MT_POWERFUL_SWING : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CEfstAction_GRADUAL_GRAVITY : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

// OFFSET: 0x0078CC40
// FUNCTION: fn_08651
int CSkillAction_MT_SPARK_BLASTER::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078CC50
// FUNCTION: fn_08652
void CSkillAction_MT_SPARK_BLASTER::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_NEW_BATTLE_W_ENTITY, level / 16);
  }
}

// OFFSET: 0x0078CC80
// FUNCTION: fn_08653
void CSkillAction_MT_SPARK_BLASTER::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("spark_blaster"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("spark_blaster_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078CEF0
// FUNCTION: fn_08654
int CSkillAction_MT_TRIPLE_LASER::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078CF00
// FUNCTION: fn_08655
void CSkillAction_MT_TRIPLE_LASER::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_NEW_BATTLE_W_ENTITY, level / 16);
  }
}

// OFFSET: 0x0078CF30
// FUNCTION: fn_08656
void CSkillAction_MT_TRIPLE_LASER::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
}

// OFFSET: 0x0078CF40
// FUNCTION: fn_08657
void CSkillAction_MT_TRIPLE_LASER::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("triple_laser"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078D0A0
// FUNCTION: fn_08658
int CSkillAction_MT_MIGHTY_SMASH::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078D0B0
// FUNCTION: fn_08659
void CSkillAction_MT_MIGHTY_SMASH::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("mighty_smash"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078D210
// FUNCTION: fn_08660
bool CSkillAction_MT_MIGHTY_SMASH::KeepSkillAttackSpeed() {
  return true;
}

// OFFSET: 0x0078D220
// FUNCTION: fn_08661
int CSkillAction_MT_ENERGY_CANNONADE::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078D230
// FUNCTION: fn_08662
void CSkillAction_MT_ENERGY_CANNONADE::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(
    source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("energy_cannonade_cast_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0
  );
  if (effect) {
    effect->SetLifeTime(level);
  }
  effects = g_effectMgr;
  effect =
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("energy_cannonade_cast"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x0078D4E0
// FUNCTION: fn_08663
void CSkillAction_MT_ENERGY_CANNONADE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source || !target) {
    return;
  }

  const float angle = ScreenAngle(&source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values);
  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("energy_cannonade"), source->placement.position, 0, -1, 0, 0);
  if (effect) {
    effect->SetAngle(angle + 180.0f);
  }
}

// OFFSET: 0x0078D690
// FUNCTION: fn_08664
void CSkillAction_MT_ENERGY_CANNONADE::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("energy_cannonade_hit_big"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078D810
// FUNCTION: fn_08665
void CSkillAction_MT_ENERGY_CANNONADE::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("energy_cannonade_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078D990
// FUNCTION: fn_08666
int CSkillAction_MT_RUSH_STRIKE::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078D9A0
// FUNCTION: fn_08667
void CSkillAction_MT_RUSH_STRIKE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source || !target) {
    return;
  }

  if (CRagEffect* ragEffect = static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_NEW_CROSSIMPACT_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
    ragEffect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&target->placement.position), 0, 0);
  }
  CEffectMgr* effects = g_effectMgr;
  effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("rush_strike_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  effects = g_effectMgr;
  CEffect* effect = effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("rush_strike"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetFlipX(source->render.previousAnimation % 8 >= 4);
  }
}

// OFFSET: 0x0078DCA0
// FUNCTION: fn_08668
void CSkillAction_MT_RUSH_STRIKE::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("rush_strike_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078DE10
// FUNCTION: fn_08669
int CSkillAction_MT_POWERFUL_SWING::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078DE20
// FUNCTION: fn_08670
void CSkillAction_MT_POWERFUL_SWING::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source || !target) {
    return;
  }

  if (!g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
    CEffectMgr* effects = g_effectMgr;
    CEffect* effect =
      effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("powerful_swing_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    if (effect) {
      const float angle = ScreenAngle(&source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values);
      effect->SetAngle(angle + 180.0f);
    }
  }
  CEffectMgr* effects = g_effectMgr;
  CEffect* effect =
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("powerful_swing"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetFlipX(source->render.previousAnimation % 8 >= 4);
  }
}

// OFFSET: 0x0078E130
// FUNCTION: fn_08671
void CSkillAction_MT_POWERFUL_SWING::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("powerful_swing_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078E370
// FUNCTION: fn_08672
void CEfstAction_GRADUAL_GRAVITY::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    static_cast<CAbleToMakeEffect*>(actor)->LaunchEffect(EF_AGIUP3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  }
}

// OFFSET: 0x0078E3C0
// FUNCTION: fn_08673
void CEfstAction_GRADUAL_GRAVITY::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    while (static_cast<CAbleToMakeEffect*>(actor)->HasId(EF_AGIUP3)) {
      actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_AGIUP3, 0, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x0078E420
// FUNCTION: fn_08674
void CEfstAction_GRADUAL_GRAVITY::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x0045B500
// FUNCTION: fn_47960
// GLOBAL: gl_25815
static SkillActionRegistrar s_skillActionMtEnergyCannonade{MT_ENERGY_CANNONADE, NewAction<CSkillAction_MT_ENERGY_CANNONADE, CSkillAction>};
// OFFSET: 0x0045B580
// FUNCTION: fn_47961
// GLOBAL: gl_25816
static SkillActionRegistrar s_skillActionMtMightySmash{MT_MIGHTY_SMASH, NewAction<CSkillAction_MT_MIGHTY_SMASH, CSkillAction>};
// OFFSET: 0x0045B600
// FUNCTION: fn_47962
// GLOBAL: gl_25817
static SkillActionRegistrar s_skillActionMtPowerfulSwing{MT_POWERFUL_SWING, NewAction<CSkillAction_MT_POWERFUL_SWING, CSkillAction>};
// OFFSET: 0x0045B680
// FUNCTION: fn_47963
// GLOBAL: gl_25818
static SkillActionRegistrar s_skillActionMtRushStrike{MT_RUSH_STRIKE, NewAction<CSkillAction_MT_RUSH_STRIKE, CSkillAction>};
// OFFSET: 0x0045B700
// FUNCTION: fn_47964
// GLOBAL: gl_25819
static SkillActionRegistrar s_skillActionMtSparkBlaster{MT_SPARK_BLASTER, NewAction<CSkillAction_MT_SPARK_BLASTER, CSkillAction>};
// OFFSET: 0x0045B780
// FUNCTION: fn_47965
// GLOBAL: gl_25820
static SkillActionRegistrar s_skillActionMtTripleLaser{MT_TRIPLE_LASER, NewAction<CSkillAction_MT_TRIPLE_LASER, CSkillAction>};
// OFFSET: 0x0045BE20
// FUNCTION: fn_47966
// GLOBAL: gl_25821
static EfstActionRegistrar s_efstActionGradualGravity{EFST_GRADUAL_GRAVITY, NewAction<CEfstAction_GRADUAL_GRAVITY, CEfstAction>};

// OFFSET: 0x005A5D50
// FUNCTION: fn_03164
int CSkillAction_Direction::GetDirection(float angle) {
  if (angle > 60.0f && angle <= 120.0f) {
    return 0;
  }
  if (angle > 120.0f && angle <= 240.0f) {
    return 1;
  }
  if (angle > 240.0f && angle <= 300.0f) {
    return 2;
  }
  if ((angle > 300.0f && angle <= 360.0f) || (angle >= 0.0f && angle <= 60.0f)) {
    return 3;
  }
  return -1;
}

// OFFSET: 0x005A5E50
// FUNCTION: fn_03170
bool CSkillAction_AnimalForm::CanUse(CGameActor* actor) {
  return actor && actor->HasShapeShift() && this->IsInForm(actor);
}
