#include "Client/Mode/CGameMode.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Utility/Math/Vector3d.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstdlib>
#include <format>
#include <string>

class CSkillAction_IG_GUARDIAN_SHIELD : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_IG_GUARDIAN_SHIELD : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_IG_HOLY_SHIELD : public CSkillAction {
public:
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_IG_HOLY_SHIELD : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_IG_JUDGEMENT_CROSS : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_IG_OVERSLASH : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_IG_REBOUND_SHIELD : public CSkillAction {
public:
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_REBOUND_S : public CEfstAction {
public:
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_IG_ULTIMATE_SACRIFICE : public CSkillAction {
public:
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_IG_ULTIMATE_SACRIFICE : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CSkillAction_IG_IMPERIAL_CROSS : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_IG_RADIANT_SPEAR : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_IG_IMPERIAL_PRESSURE : public CSkillAction {
public:
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_IG_SHIELD_SHOOTING : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_IG_ATTACK_STANCE : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_IG_ATTACK_STANCE : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_IG_GUARD_STANCE : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_IG_GUARD_STANCE : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

// OFFSET: 0x007879C0
// FUNCTION: fn_08588
int CSkillAction_IG_GUARDIAN_SHIELD::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00787A30
// FUNCTION: fn_08590
void CSkillAction_IG_GUARDIAN_SHIELD::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guardianshield"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guardianshield_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00787CC0
// FUNCTION: fn_08591
void CEfstAction_IG_GUARDIAN_SHIELD::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(
      actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guardianshield_buff_start"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0
    );
    effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guardianshield_buff_loop"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00787F60
// FUNCTION: fn_08592
void CEfstAction_IG_GUARDIAN_SHIELD::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guardianshield_buff_loop"));
  }
}

// OFFSET: 0x007880A0
// FUNCTION: fn_08593
void CEfstAction_IG_GUARDIAN_SHIELD::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x007880C0
// FUNCTION: fn_08594
EfstActionMessage CEfstAction_IG_GUARDIAN_SHIELD::GetEfstBeginMessage() {
  return {LookupMessage(MSI_IG_GUARDIAN_SHIELD_ON), 0xFFFF00};
}

// OFFSET: 0x007880F0
// FUNCTION: fn_08595
EfstActionMessage CEfstAction_IG_GUARDIAN_SHIELD::GetEfstEndMessage() {
  return {LookupMessage(MSI_IG_GUARDIAN_SHIELD_OFF), 0xFF};
}

// OFFSET: 0x00788120
// FUNCTION: fn_08596
void CSkillAction_IG_HOLY_SHIELD::OnSkillCast(int level, CGameActor* source) {
  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }

  effects = g_effectMgr;
  effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield_cast_bottom"),
                          vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x007883D0
// FUNCTION: fn_08597
void CSkillAction_IG_HOLY_SHIELD::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00788650
// FUNCTION: fn_08598
void CEfstAction_IG_HOLY_SHIELD::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield_loop"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield_loop_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007888E0
// FUNCTION: fn_08599
void CEfstAction_IG_HOLY_SHIELD::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield_loop"));
    effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_holy_shield_loop_bottom"));
  }
}

// OFFSET: 0x00788B00
// FUNCTION: fn_08600
void CEfstAction_IG_HOLY_SHIELD::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x00788B20
// FUNCTION: fn_08601
EfstActionMessage CEfstAction_IG_HOLY_SHIELD::GetEfstBeginMessage() {
  return {LookupMessage(MSI_IG_HOLY_SHIELD_ON), 0xFFFF00};
}

// OFFSET: 0x00788B50
// FUNCTION: fn_08602
EfstActionMessage CEfstAction_IG_HOLY_SHIELD::GetEfstEndMessage() {
  return {LookupMessage(MSI_IG_HOLY_SHIELD_OFF), 0xFF};
}

// OFFSET: 0x00788B80
// FUNCTION: fn_08603
int CSkillAction_IG_JUDGEMENT_CROSS::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00788B90
// FUNCTION: fn_08604
void CSkillAction_IG_JUDGEMENT_CROSS::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_judgement_cross_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }

  effects = g_effectMgr;
  effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_judgement_cross_cast_bottom"),
                          vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x00788E50
// FUNCTION: fn_08605
void CSkillAction_IG_JUDGEMENT_CROSS::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source && target) {
    const vector3d position = source->placement.position;
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_judgement_cross_shot"), position,
                   target->render.accountId, -1, 0, 0);
  }
}

// OFFSET: 0x00788FE0
// FUNCTION: fn_08606
void CSkillAction_IG_JUDGEMENT_CROSS::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("new_judgement_cross_bottom"), target->placement.position, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("new_judgement_cross"), target->placement.position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00789260
// FUNCTION: fn_08607
void CSkillAction_IG_JUDGEMENT_CROSS::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_judgement_cross_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007893F0
// FUNCTION: fn_08608
int CSkillAction_IG_OVERSLASH::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00789400
// FUNCTION: fn_08609
void CSkillAction_IG_OVERSLASH::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_overslash_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x00789590
// FUNCTION: fn_08610
void CSkillAction_IG_OVERSLASH::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_overslash"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_overslash_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00789800
// FUNCTION: fn_08611
void CSkillAction_IG_OVERSLASH::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_overslash_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00789980
// FUNCTION: fn_08612
void CSkillAction_IG_REBOUND_SHIELD::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_rebound_shield_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }

  effects = g_effectMgr;
  effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_rebound_shield_cast_bottom"),
                          vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x00789C50
// FUNCTION: fn_08613
void CSkillAction_IG_REBOUND_SHIELD::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_rebound_shield"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_rebound_shield_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00789EE0
// FUNCTION: fn_08614
EfstActionMessage CEfstAction_REBOUND_S::GetEfstBeginMessage() {
  return {LookupMessage(MSI_IG_REBOUND_SHIELD_ON), 0xFFFF00};
}

// OFFSET: 0x00789F10
// FUNCTION: fn_08615
EfstActionMessage CEfstAction_REBOUND_S::GetEfstEndMessage() {
  return {LookupMessage(MSI_IG_REBOUND_SHIELD_OFF), 0xFF};
}

// OFFSET: 0x00789F40
// FUNCTION: fn_08616
void CSkillAction_IG_ULTIMATE_SACRIFICE::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL6, level / 16);
    g_soundMgr->PlayWave("effect\\EF_BeginSpell.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }
}

// OFFSET: 0x00789FA0
// FUNCTION: fn_08617
void CSkillAction_IG_ULTIMATE_SACRIFICE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ultimatesacrifice_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ultimatesacrifice"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078A220
// FUNCTION: fn_08618
void CEfstAction_IG_ULTIMATE_SACRIFICE::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ultimate_sacrifice_buff"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078A3B0
// FUNCTION: fn_08619
void CEfstAction_IG_ULTIMATE_SACRIFICE::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ultimate_sacrifice_buff"));
  }
}

// OFFSET: 0x0078A500
// FUNCTION: fn_08620
void CEfstAction_IG_ULTIMATE_SACRIFICE::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x0078A520
// FUNCTION: fn_08621
int CSkillAction_IG_IMPERIAL_CROSS::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078A530
// FUNCTION: fn_08622
void CSkillAction_IG_IMPERIAL_CROSS::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("imperial_cross"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078A6A0
// FUNCTION: fn_08623
void CSkillAction_IG_IMPERIAL_CROSS::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("imperial_cross_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078A820
// FUNCTION: fn_08624
int CSkillAction_IG_RADIANT_SPEAR::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078A830
// FUNCTION: fn_08625
void CSkillAction_IG_RADIANT_SPEAR::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("radiant_spear_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x0078A9C0
// FUNCTION: fn_08626
void CSkillAction_IG_RADIANT_SPEAR::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source || !target) {
    return;
  }

  const float angle = ScreenAngle(&source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values);
  const std::string side = angle > 90.0f && angle < 270.0f ? "right" : "left";
  CEffectMgr* effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(std::format("radiant_spear_{}down_bottom", side)), target->placement.position, 0, -1, 0, 0);
  effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(std::format("radiant_spear_{}down", side)), target->placement.position, 0, -1, 0, 0);
}

// OFFSET: 0x0078AC80
// FUNCTION: fn_08627
void CSkillAction_IG_RADIANT_SPEAR::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("radiant_spear_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078AE00
// FUNCTION: fn_08628
void CSkillAction_IG_IMPERIAL_PRESSURE::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("imperal_pressure_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x0078AF90
// FUNCTION: fn_08629
void CSkillAction_IG_IMPERIAL_PRESSURE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("imperial_pressure"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("imperial_pressure_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078B210
// FUNCTION: fn_08630
void CSkillAction_IG_IMPERIAL_PRESSURE::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("imperial_pressure_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078B390
// FUNCTION: fn_08631
int CSkillAction_IG_SHIELD_SHOOTING::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078B3A0
// FUNCTION: fn_08632
void CSkillAction_IG_SHIELD_SHOOTING::OnSkillCast(int level, CGameActor* source) {
  CEffectMgr* effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("shield_shooting_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x0078B520
// FUNCTION: fn_08633
void CSkillAction_IG_SHIELD_SHOOTING::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source || !target) {
    return;
  }

  const vector3d position = source->placement.position;
  g_effectMgr->Spawn(source->render.accountId, EF_SHIELD_SHOOTING, position, target->render.accountId, -1, 0, 0);

  const vector3d& listener = g_modeMgr.GetGameMode()->scene->player->placement.position;
  const vector3d soundPosition = {target->placement.position.x - listener.x, 0.0f, target->placement.position.z - listener.z};
  g_soundMgr->PlayWave("effect\\IG_SHIELD_SHOOTING.wav", soundPosition.x, soundPosition.y, soundPosition.z, 250, 40, 1.0f, 0);
}

// OFFSET: 0x0078B5E0
// FUNCTION: fn_08634
void CSkillAction_IG_SHIELD_SHOOTING::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("shield_shooting_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078B760
// FUNCTION: fn_08635
int CSkillAction_IG_ATTACK_STANCE::GetSkillAttackMotion() {
  return 7;
}

// OFFSET: 0x0078B770
// FUNCTION: fn_08636
void CSkillAction_IG_ATTACK_STANCE::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_attack_stance_cast_start"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);

  effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_attack_stance_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level - 100);
  }

  effects = g_effectMgr;
  effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_attack_stance_cast_bottom"),
                          vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level - 100);
  }
}

// OFFSET: 0x0078BB40
// FUNCTION: fn_08637
void CSkillAction_IG_ATTACK_STANCE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_attack_stance"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078BCC0
// FUNCTION: fn_08638
void CEfstAction_IG_ATTACK_STANCE::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(
      actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_attack_stance_loop_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0
    );
  }
}

// OFFSET: 0x0078BE50
// FUNCTION: fn_08639
void CEfstAction_IG_ATTACK_STANCE::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_attack_stance_loop_bottom"));
  }
}

// OFFSET: 0x0078BFA0
// FUNCTION: fn_08640
void CEfstAction_IG_ATTACK_STANCE::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x0078BFC0
// FUNCTION: fn_08641
EfstActionMessage CEfstAction_IG_ATTACK_STANCE::GetEfstBeginMessage() {
  return {LookupMessage(MSI_IG_ATTACK_STANCE_ON), 0xFFFF00};
}

// OFFSET: 0x0078BFF0
// FUNCTION: fn_08642
EfstActionMessage CEfstAction_IG_ATTACK_STANCE::GetEfstEndMessage() {
  return {LookupMessage(MSI_IG_ATTACK_STANCE_OFF), 0xFF};
}

// OFFSET: 0x0078C020
// FUNCTION: fn_08643
int CSkillAction_IG_GUARD_STANCE::GetSkillAttackMotion() {
  return 7;
}

// OFFSET: 0x0078C030
// FUNCTION: fn_08644
void CSkillAction_IG_GUARD_STANCE::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guard_stance_cast_start"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);

  effects = g_effectMgr;
  CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guard_stance_cast"),
                                   vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level - 100);
  }

  effects = g_effectMgr;
  effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guard_stance_cast_bottom"),
                          vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level - 100);
  }
}

// OFFSET: 0x0078C400
// FUNCTION: fn_08645
void CSkillAction_IG_GUARD_STANCE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guard_stance"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078C570
// FUNCTION: fn_08646
void CEfstAction_IG_GUARD_STANCE::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guard_stance_loop_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

class CSkillAction_IG_CROSS_RAIN : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  int GetSkillScopeType() override;
};

class CSkillObjectAction_IG_CROSS_RAIN : public CSkillObjectAction {
public:
  void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) override;
};

// OFFSET: 0x0078CC20
// FUNCTION: fn_45577
template <>
CSkillObjectAction* NewAction<CSkillObjectAction_IG_CROSS_RAIN, CSkillObjectAction>() {
  return new CSkillObjectAction_IG_CROSS_RAIN;
}

class CSkillAction_IG_GRAND_JUDGEMENT : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_IG_GRAND_JUDGEMENT : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

// OFFSET: 0x0078C980
// FUNCTION: fn_47886
template <>
CEfstAction* NewAction<CEfstAction_IG_ATTACK_STANCE, CEfstAction>() {
  return new CEfstAction_IG_ATTACK_STANCE;
}

// OFFSET: 0x0078C9A0
// FUNCTION: fn_47887
template <>
CEfstAction* NewAction<CEfstAction_IG_GRAND_JUDGEMENT, CEfstAction>() {
  return new CEfstAction_IG_GRAND_JUDGEMENT;
}

// OFFSET: 0x0078C9C0
// FUNCTION: fn_47888
template <>
CEfstAction* NewAction<CEfstAction_IG_GUARDIAN_SHIELD, CEfstAction>() {
  return new CEfstAction_IG_GUARDIAN_SHIELD;
}

// OFFSET: 0x0078C9E0
// FUNCTION: fn_47889
template <>
CEfstAction* NewAction<CEfstAction_IG_GUARD_STANCE, CEfstAction>() {
  return new CEfstAction_IG_GUARD_STANCE;
}

// OFFSET: 0x0078CA00
// FUNCTION: fn_47890
template <>
CEfstAction* NewAction<CEfstAction_IG_HOLY_SHIELD, CEfstAction>() {
  return new CEfstAction_IG_HOLY_SHIELD;
}

// OFFSET: 0x0078CA20
// FUNCTION: fn_47891
template <>
CEfstAction* NewAction<CEfstAction_IG_ULTIMATE_SACRIFICE, CEfstAction>() {
  return new CEfstAction_IG_ULTIMATE_SACRIFICE;
}

// OFFSET: 0x0078CA40
// FUNCTION: fn_47892
template <>
CEfstAction* NewAction<CEfstAction_REBOUND_S, CEfstAction>() {
  return new CEfstAction_REBOUND_S;
}

// OFFSET: 0x0078CA60
// FUNCTION: fn_47893
template <>
CSkillAction* NewAction<CSkillAction_IG_ATTACK_STANCE, CSkillAction>() {
  return new CSkillAction_IG_ATTACK_STANCE;
}

// OFFSET: 0x0078CA80
// FUNCTION: fn_47894
template <>
CSkillAction* NewAction<CSkillAction_IG_CROSS_RAIN, CSkillAction>() {
  return new CSkillAction_IG_CROSS_RAIN;
}

// OFFSET: 0x0078CAA0
// FUNCTION: fn_47895
template <>
CSkillAction* NewAction<CSkillAction_IG_GRAND_JUDGEMENT, CSkillAction>() {
  return new CSkillAction_IG_GRAND_JUDGEMENT;
}

// OFFSET: 0x0078CAC0
// FUNCTION: fn_47896
template <>
CSkillAction* NewAction<CSkillAction_IG_GUARDIAN_SHIELD, CSkillAction>() {
  return new CSkillAction_IG_GUARDIAN_SHIELD;
}

// OFFSET: 0x0078CAE0
// FUNCTION: fn_47897
template <>
CSkillAction* NewAction<CSkillAction_IG_GUARD_STANCE, CSkillAction>() {
  return new CSkillAction_IG_GUARD_STANCE;
}

// OFFSET: 0x0078CB00
// FUNCTION: fn_47898
template <>
CSkillAction* NewAction<CSkillAction_IG_HOLY_SHIELD, CSkillAction>() {
  return new CSkillAction_IG_HOLY_SHIELD;
}

// OFFSET: 0x0078CB20
// FUNCTION: fn_47899
template <>
CSkillAction* NewAction<CSkillAction_IG_IMPERIAL_CROSS, CSkillAction>() {
  return new CSkillAction_IG_IMPERIAL_CROSS;
}

// OFFSET: 0x0078CB40
// FUNCTION: fn_47900
template <>
CSkillAction* NewAction<CSkillAction_IG_IMPERIAL_PRESSURE, CSkillAction>() {
  return new CSkillAction_IG_IMPERIAL_PRESSURE;
}

// OFFSET: 0x0078CB60
// FUNCTION: fn_47901
template <>
CSkillAction* NewAction<CSkillAction_IG_JUDGEMENT_CROSS, CSkillAction>() {
  return new CSkillAction_IG_JUDGEMENT_CROSS;
}

// OFFSET: 0x0078CB80
// FUNCTION: fn_47906
template <>
CSkillAction* NewAction<CSkillAction_IG_OVERSLASH, CSkillAction>() {
  return new CSkillAction_IG_OVERSLASH;
}

// OFFSET: 0x0078CBA0
// FUNCTION: fn_47907
template <>
CSkillAction* NewAction<CSkillAction_IG_RADIANT_SPEAR, CSkillAction>() {
  return new CSkillAction_IG_RADIANT_SPEAR;
}

// OFFSET: 0x0078CBC0
// FUNCTION: fn_47908
template <>
CSkillAction* NewAction<CSkillAction_IG_REBOUND_SHIELD, CSkillAction>() {
  return new CSkillAction_IG_REBOUND_SHIELD;
}

// OFFSET: 0x0078CBE0
// FUNCTION: fn_47909
template <>
CSkillAction* NewAction<CSkillAction_IG_SHIELD_SHOOTING, CSkillAction>() {
  return new CSkillAction_IG_SHIELD_SHOOTING;
}

// OFFSET: 0x0078CC00
// FUNCTION: fn_47911
template <>
CSkillAction* NewAction<CSkillAction_IG_ULTIMATE_SACRIFICE, CSkillAction>() {
  return new CSkillAction_IG_ULTIMATE_SACRIFICE;
}

// OFFSET: 0x00786F20
// FUNCTION: fn_08582
int CSkillAction_IG_GRAND_JUDGEMENT::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00786A90
// FUNCTION: fn_08578
int CSkillAction_IG_CROSS_RAIN::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00786AA0
// FUNCTION: fn_08579
void CSkillAction_IG_CROSS_RAIN::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect =
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_cross_rain_cast"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
  effects = g_effectMgr;
  effect =
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_cross_rain_cast_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x00786D50
// FUNCTION: fn_08580
int CSkillAction_IG_CROSS_RAIN::GetSkillScopeType() {
  return 9;
}

// OFFSET: 0x00786D60
// FUNCTION: fn_08581
void CSkillObjectAction_IG_CROSS_RAIN::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  if (object && source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_cross_rain_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(object->render.accountId, EF_IG_CROSS_RAIN, object->placement.position, 0, argument, 0, 0);
  }
}

// OFFSET: 0x00786F30
// FUNCTION: fn_08583
void CSkillAction_IG_GRAND_JUDGEMENT::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect =
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_grand_judgement_cast"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
  effects = g_effectMgr;
  effect = effects->Spawn(
    source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_grand_judgement_cast_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0
  );
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// INLINED
static int RandomInRange(int low, int high) {
  if (high == 0) {
    return 0;
  }

  const int value = rand() % high;
  return value >= low ? value : low;
}

// INLINED
static CEffect* SpawnAt(CEffectMgr* effects, int id, const vector3d& position) {
  return effects->Spawn(0, id, position, 0, -1, 0, 0);
}

// OFFSET: 0x007871F0
// FUNCTION: fn_08584
void CSkillAction_IG_GRAND_JUDGEMENT::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!target) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_grand_judgement"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  effects = g_effectMgr;
  effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_grand_judgement_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  const int subEffectId = CEZ2STREffectMgr::GetInstance()->EffectId("new_grand_judgement_sub");
  for (int index = 0; index < 8; ++index) {
    vector3d position = {target->placement.position.x, target->placement.position.y, target->placement.position.z};
    const int quadrant = index & 3;
    if (quadrant == 1) {
      position.x += static_cast<float>(RandomInRange(0, 8));
      position.z += static_cast<float>(RandomInRange(0, 8));
    } else if (quadrant == 2) {
      position.x += static_cast<float>(RandomInRange(0, 8));
      position.z -= static_cast<float>(RandomInRange(0, 8));
    } else if (quadrant == 3) {
      position.x -= static_cast<float>(RandomInRange(0, 8));
      position.z += static_cast<float>(RandomInRange(0, 8));
    }
    CEffect* effect = SpawnAt(g_effectMgr, subEffectId, position);
    if (effect) {
      effect->SetDelay(140 * (index + 1));
    }
  }
}

// OFFSET: 0x007876E0
// FUNCTION: fn_08585
void CEfstAction_IG_GRAND_JUDGEMENT::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_grand_judgement_buff"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00787860
// FUNCTION: fn_08586
void CEfstAction_IG_GRAND_JUDGEMENT::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_grand_judgement_buff"));
  }
}

// OFFSET: 0x007879A0
// FUNCTION: fn_08587
void CEfstAction_IG_GRAND_JUDGEMENT::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x007879D0
// FUNCTION: fn_08589
void CSkillAction_IG_GUARDIAN_SHIELD::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL6, level / 16);
    g_soundMgr->PlayWave("effect\\EF_BeginSpell.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }
}

// OFFSET: 0x0078C6F0
// FUNCTION: fn_08647
void CEfstAction_IG_GUARD_STANCE::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_guard_stance_loop_bottom"));
  }
}

// OFFSET: 0x0078C830
// FUNCTION: fn_08648
void CEfstAction_IG_GUARD_STANCE::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x0078C850
// FUNCTION: fn_08649
EfstActionMessage CEfstAction_IG_GUARD_STANCE::GetEfstBeginMessage() {
  return {LookupMessage(MSI_IG_GUARD_STANCE_ON), 0xFFFF00};
}

// OFFSET: 0x0078C880
// FUNCTION: fn_08650
EfstActionMessage CEfstAction_IG_GUARD_STANCE::GetEfstEndMessage() {
  return {LookupMessage(MSI_IG_GUARD_STANCE_OFF), 0xFF};
}

// OFFSET: 0x0045A460
// FUNCTION: fn_47870
// GLOBAL: gl_25794
static EfstActionRegistrar s_efstActionIgAttackStance{EFST_ATTACK_STANCE, NewAction<CEfstAction_IG_ATTACK_STANCE, CEfstAction>};
// OFFSET: 0x0045A4E0
// FUNCTION: fn_47871
// GLOBAL: gl_25795
static EfstActionRegistrar s_efstActionIgGrandJudgement{EFST_SPEAR_SCAR, NewAction<CEfstAction_IG_GRAND_JUDGEMENT, CEfstAction>};
// OFFSET: 0x0045A560
// FUNCTION: fn_47872
// GLOBAL: gl_25796
static EfstActionRegistrar s_efstActionIgGuardianShield{EFST_GUARDIAN_S, NewAction<CEfstAction_IG_GUARDIAN_SHIELD, CEfstAction>};
// OFFSET: 0x0045A5E0
// FUNCTION: fn_47873
// GLOBAL: gl_25797
static EfstActionRegistrar s_efstActionIgGuardStance{EFST_GUARD_STANCE, NewAction<CEfstAction_IG_GUARD_STANCE, CEfstAction>};
// OFFSET: 0x0045A660
// FUNCTION: fn_47874
// GLOBAL: gl_25798
static EfstActionRegistrar s_efstActionIgHolyShield{EFST_HOLY_S, NewAction<CEfstAction_IG_HOLY_SHIELD, CEfstAction>};
// OFFSET: 0x0045A6E0
// FUNCTION: fn_47875
// GLOBAL: gl_25799
static EfstActionRegistrar s_efstActionIgUltimateSacrifice{EFST_ULTIMATE_S, NewAction<CEfstAction_IG_ULTIMATE_SACRIFICE, CEfstAction>};
// OFFSET: 0x0045A760
// FUNCTION: fn_47876
// GLOBAL: gl_25800
static EfstActionRegistrar s_efstActionReboundS{EFST_REBOUND_S, NewAction<CEfstAction_REBOUND_S, CEfstAction>};

struct SkillObjectActionRegistration {
  // INLINED
  __forceinline SkillObjectActionRegistration(int skillId, std::function<CSkillObjectAction*()> factory) {
    CSkillActionMgr::GetInstance()->RegisterSkillObjectAction(skillId, factory);
  }
};

// OFFSET: 0x0045A7E0
// FUNCTION: fn_45565
static SkillObjectActionRegistration s_skillObjectActionRegistered275(275, NewAction<CSkillObjectAction_IG_CROSS_RAIN, CSkillObjectAction>);

// OFFSET: 0x0045A8B0
// FUNCTION: fn_47877
// GLOBAL: gl_25801
static SkillActionRegistrar s_skillActionIgAttackStance{IG_ATTACK_STANCE, NewAction<CSkillAction_IG_ATTACK_STANCE, CSkillAction>};
// OFFSET: 0x0045A930
// FUNCTION: fn_47878
// GLOBAL: gl_25802
static SkillActionRegistrar s_skillActionIgCrossRain{IG_CROSS_RAIN, NewAction<CSkillAction_IG_CROSS_RAIN, CSkillAction>};
// OFFSET: 0x0045A9B0
// FUNCTION: fn_47879
// GLOBAL: gl_25803
static SkillActionRegistrar s_skillActionIgGrandJudgement{IG_GRAND_JUDGEMENT, NewAction<CSkillAction_IG_GRAND_JUDGEMENT, CSkillAction>};
// OFFSET: 0x0045AA30
// FUNCTION: fn_47880
// GLOBAL: gl_25804
static SkillActionRegistrar s_skillActionIgGuardianShield{IG_GUARDIAN_SHIELD, NewAction<CSkillAction_IG_GUARDIAN_SHIELD, CSkillAction>};
// OFFSET: 0x0045AAB0
// FUNCTION: fn_47881
// GLOBAL: gl_25805
static SkillActionRegistrar s_skillActionIgGuardStance{IG_GUARD_STANCE, NewAction<CSkillAction_IG_GUARD_STANCE, CSkillAction>};
// OFFSET: 0x0045AB30
// FUNCTION: fn_47882
// GLOBAL: gl_25806
static SkillActionRegistrar s_skillActionIgHolyShield{IG_HOLY_SHIELD, NewAction<CSkillAction_IG_HOLY_SHIELD, CSkillAction>};
// OFFSET: 0x0045ABB0
// FUNCTION: fn_47883
// GLOBAL: gl_25807
static SkillActionRegistrar s_skillActionIgImperialCross{IG_IMPERIAL_CROSS, NewAction<CSkillAction_IG_IMPERIAL_CROSS, CSkillAction>};
// OFFSET: 0x0045AC30
// FUNCTION: fn_47884
// GLOBAL: gl_25808
static SkillActionRegistrar s_skillActionIgImperialPressure{IG_IMPERIAL_PRESSURE, NewAction<CSkillAction_IG_IMPERIAL_PRESSURE, CSkillAction>};
// OFFSET: 0x0045ACB0
// FUNCTION: fn_47885
// GLOBAL: gl_25809
static SkillActionRegistrar s_skillActionIgJudgementCross{IG_JUDGEMENT_CROSS, NewAction<CSkillAction_IG_JUDGEMENT_CROSS, CSkillAction>};
// OFFSET: 0x0045AD30
// FUNCTION: fn_47902
// GLOBAL: gl_25810
static SkillActionRegistrar s_skillActionIgOverslash{IG_OVERSLASH, NewAction<CSkillAction_IG_OVERSLASH, CSkillAction>};
// OFFSET: 0x0045ADB0
// FUNCTION: fn_47903
// GLOBAL: gl_25811
static SkillActionRegistrar s_skillActionIgRadiantSpear{IG_RADIANT_SPEAR, NewAction<CSkillAction_IG_RADIANT_SPEAR, CSkillAction>};
// OFFSET: 0x0045AE30
// FUNCTION: fn_47904
// GLOBAL: gl_25812
static SkillActionRegistrar s_skillActionIgReboundShield{IG_REBOUND_SHIELD, NewAction<CSkillAction_IG_REBOUND_SHIELD, CSkillAction>};
// OFFSET: 0x0045AEB0
// FUNCTION: fn_47905
// GLOBAL: gl_25813
static SkillActionRegistrar s_skillActionIgShieldShooting{IG_SHIELD_SHOOTING, NewAction<CSkillAction_IG_SHIELD_SHOOTING, CSkillAction>};
// OFFSET: 0x0045AF30
// FUNCTION: fn_47910
// GLOBAL: gl_25814
static SkillActionRegistrar s_skillActionIgUltimateSacrifice{IG_ULTIMATE_SACRIFICE, NewAction<CSkillAction_IG_ULTIMATE_SACRIFICE, CSkillAction>};
