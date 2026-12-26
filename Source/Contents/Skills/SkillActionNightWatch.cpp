#include "Client/Mode/CGameMode.h"
#include "Contents/Effects/Core/EffectTypes.h"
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
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillInfo.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"
#include "Utility/Text/FormatString.h"

#include <algorithm>
#include <cstdlib>
#include <string>

// INLINED
static int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}

// INLINED
static vector3d Add(const vector3d& left, const vector3d& right) {
  return vector3d{left.x + right.x, left.y + right.y, left.z + right.z};
}

// INLINED
static CEffect* SpawnAt(CEffectMgr* effects, int id, const vector3d& position) {
  return effects->Spawn(0, id, position, 0, -1, 0, 0);
}

class CSkillAction_NW_INTENSIVE_AIM : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_INTENSIVE_AIM_COUNT : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CEfstAction_INTENSIVE_AIM : public CEfstAction {
public:
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
};

class CSkillAction_NW_GRENADE_FRAGMENT : public CSkillAction {
public:
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_NW_THE_VIGILANTE_AT_NIGHT : public CSkillAction {
public:
  void OnSkillCast(int level, CGameActor* source) override;
};

class CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_GATLING : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_SHOTGUN : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_NW_ONLY_ONE_BULLET : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnTargetSkillCast(CGameActor* source, CGameActor* target, int delay) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_NW_SPIRAL_SHOOTING : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_NW_MAGAZINE_FOR_ONE : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_NW_WILD_FIRE : public CSkillAction {
public:
  int GetSkillScopeType() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_NW_BASIC_GRENADE : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
  int GetSkillScopeType() override;
};

class CSkillAction_NW_HASTY_FIRE_IN_THE_HOLE : public CSkillAction {
public:
  int GetSkillScopeType() override;
  int GetSkillAttackMotion() override;
  bool KeepSkillAttackMotion(int argument) override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_NW_GRENADES_DROPPING : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  bool KeepSkillAttackMotion(int argument) override;
  void OnSkillCast(int level, CGameActor* source) override;
  int GetSkillScopeType() override;
};

class CSkillObjectAction_NW_GRENADES_DROPPING : public CSkillObjectAction {
public:
  void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) override;
};

class CSkillAction_NW_AUTO_FIRING_LAUNCHER : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_NW_HIDDEN_CARD : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_HIDDEN_CARD : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CSkillAction_NW_MISSION_BOMBARD : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  bool KeepSkillAttackMotion(int argument) override;
  void OnSkillCast(int level, CGameActor* source) override;
  int GetSkillScopeType() override;
};

class CSkillObjectAction_NW_MISSION_BOMBARD : public CSkillObjectAction {
public:
  void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) override;
};

class CSkillAction_NW_WILD_SHOT : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_NW_MIDNIGHT_FALLEN : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  bool KeepSkillAttackMotion(int argument) override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
  int GetSkillScopeType() override;
};

// OFFSET: 0x0078E460
// FUNCTION: fn_08675
int CSkillAction_NW_INTENSIVE_AIM::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078E470
// FUNCTION: fn_08676
void CSkillAction_NW_INTENSIVE_AIM::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("intensiveaim_helix"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078E5F0
// FUNCTION: fn_08677
void CEfstAction_INTENSIVE_AIM_COUNT::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    for (int index = 0; index <= 10; ++index) {
      CEffectMgr* effectLists = g_effectMgr;
      effectLists->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(FormatOwnedString("intensive_aim_%02d", index)));
    }
    CEffectMgr* effectLists = g_effectMgr;
    effectLists->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("intensiveaim_full"));
    effectLists = g_effectMgr;
    effectLists->Spawn(
      actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(FormatOwnedString("intensive_aim_%02d", value)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0,
      0
    );
    if (value == 10) {
      effectLists = g_effectMgr;
      effectLists->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("intensiveaim_full"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
  }
}

// OFFSET: 0x0078E9A0
// FUNCTION: fn_08678
void CEfstAction_INTENSIVE_AIM_COUNT::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x0078E9C0
// FUNCTION: fn_08679
void CEfstAction_INTENSIVE_AIM::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    for (int index = 0; index <= 10; ++index) {
      CEffectMgr* effectLists = g_effectMgr;
      effectLists->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(FormatOwnedString("intensive_aim_%02d", index)));
    }
    CEffectMgr* effectLists = g_effectMgr;
    effectLists->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("intensiveaim_full"));
  }
}

// OFFSET: 0x0078EBC0
// FUNCTION: fn_08680
void CSkillAction_NW_GRENADE_FRAGMENT::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source) {
    return;
  }

  CEffectMgr* effectLists;
  switch (level) {
  case SKILL_ELEMENT_WATER:
    effectLists = g_effectMgr;
    effectLists->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("grenade_fragment_water"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  case SKILL_ELEMENT_WIND:
    effectLists = g_effectMgr;
    effectLists->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("grenade_fragment_wind"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  case SKILL_ELEMENT_EARTH:
    effectLists = g_effectMgr;
    effectLists->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("grenade_fragment_earth"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  case SKILL_ELEMENT_FIRE:
    effectLists = g_effectMgr;
    effectLists->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("grenade_fragment_fire"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  case SKILL_ELEMENT_DARKNESS:
    effectLists = g_effectMgr;
    effectLists->Spawn(
      source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("grenade_fragment_darkness"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0
    );
    break;
  case SKILL_ELEMENT_HOLY:
    effectLists = g_effectMgr;
    effectLists->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("grenade_fragment_saint"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  case SKILL_ELEMENT_RESET:
    effectLists = g_effectMgr;
    effectLists->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("grenade_fragment_reset"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  }
}

// OFFSET: 0x0078F0D0
// FUNCTION: fn_08681
void CSkillAction_NW_THE_VIGILANTE_AT_NIGHT::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_RING_YELLOW, level / 16);
  }
}

// OFFSET: 0x0078F100
// FUNCTION: fn_08682
int CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_GATLING::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078F110
// FUNCTION: fn_08683
void CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_GATLING::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(
      source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("the_vigilante_at_night_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0
    );
  }

  if (!target) {
    return;
  }

  for (int index = 0; index < 7; ++index) {
    const vector3d position = target->placement.position;
    CEffectMgr* effects = g_effectMgr;
    CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("the_vigilante_at_night_crack"), position, 0, -1, 0, 0);
    if (!effect) {
      return;
    }

    const int first = rand() % 15;
    const int second = rand() % 15;
    effect->positionVector = vector3d{
      static_cast<float>(index % 2 * 15 - (second >= 0 ? second : 0)) + target->placement.position.x,
      static_cast<float>(index % 4 / 2 * 15 - (first >= 0 ? first : 0)) + target->placement.position.y, target->placement.position.z + 0.0f
    };
    effect->SetDelay(index * 32);
    effect->SetScale(static_cast<float>(ClampedRandom(51) + 50) * 0.01f);
  }
}

// OFFSET: 0x0078F530
// FUNCTION: fn_08684
int CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_SHOTGUN::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078F540
// FUNCTION: fn_08685
void CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_SHOTGUN::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(
      source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("the_vigilante_at_night_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0
    );
  }

  if (!target) {
    return;
  }

  for (int index = 0; index < 4; ++index) {
    const vector3d position = target->placement.position;
    CEffectMgr* effects = g_effectMgr;
    CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("the_vigilante_at_night_crack"), position, 0, -1, 0, 0);
    if (!effect) {
      return;
    }

    const int first = rand() % 10;
    const int second = rand() % 10;
    effect->positionVector = vector3d{
      static_cast<float>(index % 2 * 10 - (second >= 0 ? second : 0)) + target->placement.position.x,
      static_cast<float>(index % 4 / 2 * 10 - (first >= 0 ? first : 0)) + target->placement.position.y, target->placement.position.z + 0.0f
    };
    effect->SetDelay(index * 32);
    effect->SetScale(static_cast<float>(ClampedRandom(31) + 70) * 0.01f);
  }
}

// OFFSET: 0x0078F950
// FUNCTION: fn_08686
int CSkillAction_NW_ONLY_ONE_BULLET::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078F960
// FUNCTION: fn_08687
void CSkillAction_NW_ONLY_ONE_BULLET::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_RING_YELLOW, level / 16);
  }
}

// OFFSET: 0x0078F990
// FUNCTION: fn_08688
void CSkillAction_NW_ONLY_ONE_BULLET::OnTargetSkillCast(CGameActor* source, CGameActor* target, int delay) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("only_one_bullet"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078FB00
// FUNCTION: fn_08689
void CSkillAction_NW_ONLY_ONE_BULLET::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (!source || !target) {
    return;
  }

  const float angle = ScreenAngle(&source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values);
  CEffectMgr* effects = g_effectMgr;
  CEffect* effect =
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("only_one_bullet_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetAngle(angle);
  }
}

// OFFSET: 0x0078FCD0
// FUNCTION: fn_08690
int CSkillAction_NW_SPIRAL_SHOOTING::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078FCE0
// FUNCTION: fn_08691
void CSkillAction_NW_SPIRAL_SHOOTING::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_RING_YELLOW, level / 16);
  }
}

// OFFSET: 0x0078FD10
// FUNCTION: fn_08692
void CSkillAction_NW_SPIRAL_SHOOTING::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("spiral_shooting"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x0078FE80
// FUNCTION: fn_08693
int CSkillAction_NW_MAGAZINE_FOR_ONE::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x0078FE90
// FUNCTION: fn_08694
void CSkillAction_NW_MAGAZINE_FOR_ONE::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_RING_YELLOW, level / 16);
  }
}

// OFFSET: 0x0078FEC0
// FUNCTION: fn_08695
void CSkillAction_NW_MAGAZINE_FOR_ONE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("magazine_for_one"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00790030
// FUNCTION: fn_08696
int CSkillAction_NW_WILD_FIRE::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00790040
// FUNCTION: fn_08697
void CSkillAction_NW_WILD_FIRE::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_RING_YELLOW, level / 16);
  }
}

// OFFSET: 0x00790070
// FUNCTION: fn_08698
void CSkillAction_NW_WILD_FIRE::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  {
    CEffectMgr* effects = g_effectMgr;
    CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
    const std::string name = "wild_fire";
    const int effectId = manager->EffectId(name);
    effects->Spawn(0, effectId, position, 0, -1, 0, 0);
  }
  {
    CEffectMgr* effects = g_effectMgr;
    CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
    const std::string name = "wild_fire_bottom";
    const int effectId = manager->EffectId(name);
    effects->Spawn(0, effectId, position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00790280
// FUNCTION: fn_08699
int CSkillAction_NW_WILD_FIRE::GetSkillScopeType() {
  return 5;
}

// OFFSET: 0x00790290
// FUNCTION: fn_08700
int CSkillAction_NW_BASIC_GRENADE::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x007902A0
// FUNCTION: fn_08701
void CSkillAction_NW_BASIC_GRENADE::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_N1, level / 16);
  }
}

// OFFSET: 0x007902D0
// FUNCTION: fn_08702
void CSkillAction_NW_BASIC_GRENADE::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  {
    CEffectMgr* effects = g_effectMgr;
    CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
    const std::string name = "basic_grenade";
    const int effectId = manager->EffectId(name);
    effects->Spawn(0, effectId, position, 0, -1, 0, 0);
  }
  {
    CEffectMgr* effects = g_effectMgr;
    CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
    const std::string name = "basic_grenade_bottom";
    const int effectId = manager->EffectId(name);
    effects->Spawn(0, effectId, position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007904F0
// FUNCTION: fn_08703
int CSkillAction_NW_BASIC_GRENADE::GetSkillScopeType() {
  return 3;
}

// OFFSET: 0x00790500
// FUNCTION: fn_08704
int CSkillAction_NW_HASTY_FIRE_IN_THE_HOLE::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00790510
// FUNCTION: fn_08705
bool CSkillAction_NW_HASTY_FIRE_IN_THE_HOLE::KeepSkillAttackMotion(int argument) {
  return true;
}

// OFFSET: 0x00790520
// FUNCTION: fn_08706
void CSkillAction_NW_HASTY_FIRE_IN_THE_HOLE::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_N1, level / 16);
  }
}

// OFFSET: 0x00790550
// FUNCTION: fn_08707
void CSkillAction_NW_HASTY_FIRE_IN_THE_HOLE::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  for (int index = 0; index < 3; ++index) {
    CEffectMgr* effectLists = g_effectMgr;
    CEffect* effect = SpawnAt(
      effectLists, CEZ2STREffectMgr::GetInstance()->EffectId(FormatOwnedString("hasty_fire_in_the_hole_%d", index).c_str()), position
    );
    if (effect) {
      effect->SetDelay(index * 288);
    }

    effectLists = g_effectMgr;
    effect = SpawnAt(
      effectLists, CEZ2STREffectMgr::GetInstance()->EffectId(FormatOwnedString("hasty_fire_in_the_hole_bottom_%d", index).c_str()), position
    );
    if (effect) {
      effect->SetDelay(index * 288);
    }
  }
}

// OFFSET: 0x007908C0
// FUNCTION: fn_08708
int CSkillAction_NW_HASTY_FIRE_IN_THE_HOLE::GetSkillScopeType() {
  return 5;
}

// OFFSET: 0x007908D0
// FUNCTION: fn_08709
int CSkillAction_NW_GRENADES_DROPPING::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x007908E0
// FUNCTION: fn_08710
bool CSkillAction_NW_GRENADES_DROPPING::KeepSkillAttackMotion(int argument) {
  return true;
}

// OFFSET: 0x007908F0
// FUNCTION: fn_08711
void CSkillAction_NW_GRENADES_DROPPING::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_N1, level / 16);
  }
}

// OFFSET: 0x00790920
// FUNCTION: fn_08712
int CSkillAction_NW_GRENADES_DROPPING::GetSkillScopeType() {
  return 3;
}

// OFFSET: 0x00790930
// FUNCTION: fn_08713
void CSkillObjectAction_NW_GRENADES_DROPPING::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  if (object) {
    g_effectMgr->Spawn(object->render.accountId, EF_NW_GRENADES_DROPPING, object->placement.position, 0, argument, 0, 0);
  }
}

// OFFSET: 0x00790980
// FUNCTION: fn_08714
int CSkillAction_NW_AUTO_FIRING_LAUNCHER::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00790990
// FUNCTION: fn_08715
void CSkillAction_NW_AUTO_FIRING_LAUNCHER::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_N1, level / 16);
  }
}

// OFFSET: 0x007909C0
// FUNCTION: fn_08716
void CSkillAction_NW_AUTO_FIRING_LAUNCHER::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("auto_firing_launcher"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("auto_firing_launcher_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00790C50
// FUNCTION: fn_08717
int CSkillAction_NW_HIDDEN_CARD::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00790C60
// FUNCTION: fn_08718
void CSkillAction_NW_HIDDEN_CARD::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_N3, level / 16);
  }
}

// OFFSET: 0x00790C90
// FUNCTION: fn_08719
void CSkillAction_NW_HIDDEN_CARD::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("hiddencard"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00790DF0
// FUNCTION: fn_08720
void CEfstAction_HIDDEN_CARD::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("hiddencard_thunder"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00790F70
// FUNCTION: fn_08721
void CEfstAction_HIDDEN_CARD::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("hiddencard_thunder"));
  }
}

// OFFSET: 0x007910A0
// FUNCTION: fn_08722
void CEfstAction_HIDDEN_CARD::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x007910C0
// FUNCTION: fn_08723
int CSkillAction_NW_MISSION_BOMBARD::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x007910D0
// FUNCTION: fn_08724
bool CSkillAction_NW_MISSION_BOMBARD::KeepSkillAttackMotion(int argument) {
  return true;
}

// OFFSET: 0x007910E0
// FUNCTION: fn_08725
void CSkillAction_NW_MISSION_BOMBARD::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL_N3, level / 16);
  }
}

// OFFSET: 0x00791110
// FUNCTION: fn_08726
int CSkillAction_NW_MISSION_BOMBARD::GetSkillScopeType() {
  return 9;
}

// OFFSET: 0x00791120
// FUNCTION: fn_08727
void CSkillObjectAction_NW_MISSION_BOMBARD::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  if (object) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("mission_bombard"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("mission_bombard_fire"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("mission_bombard_fire_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(object->render.accountId, EF_NW_MISSION_BOMBARD, object->placement.position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007914E0
// FUNCTION: fn_08728
int CSkillAction_NW_WILD_SHOT::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x007914F0
// FUNCTION: fn_08729
void CSkillAction_NW_WILD_SHOT::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect =
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("wild_shot_cast"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x00791670
// FUNCTION: fn_08730
void CSkillAction_NW_WILD_SHOT::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!target) {
    return;
  }

  int delay = 0;
  for (int angle = 0; angle < 360; angle += 45) {
    int first = rand() % 5;
    if (first < 3) {
      first = 3;
    }
    const float radians = static_cast<float>(angle) / 180.0f * 3.141592f;
    const float offsetZ = ClientCos(radians) * static_cast<float>(first * 5);
    int second = rand() % 5;
    if (second < 3) {
      second = 3;
    }
    const float offsetX = ClientSin(radians) * static_cast<float>(second * 5);
    const vector3d spawn = Add(vector3d{offsetX, 0.0f, offsetZ}, target->placement.position);
    CEffectMgr* effects = g_effectMgr;
    CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("wild_shot"), vector3d{spawn.x, spawn.y, spawn.z}, 0, -1, 0, 0);
    if (effect) {
      effect->SetScale(0.8f);
      effect->SetDelay(delay);
      effect->SetAngle(static_cast<float>(std::ranges::max(rand() % 360, 0)));
    }
    delay += 240;
  }
}

// OFFSET: 0x00791950
// FUNCTION: fn_08731
void CSkillAction_NW_WILD_SHOT::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (!target) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  effects->Retire(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("wild_shot_hit"));
  effects = g_effectMgr;
  CEffect* effect =
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("wild_shot_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetScale(0.8f);
  }
}

// OFFSET: 0x00791BA0
// FUNCTION: fn_08732
int CSkillAction_NW_MIDNIGHT_FALLEN::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00791BB0
// FUNCTION: fn_08733
bool CSkillAction_NW_MIDNIGHT_FALLEN::KeepSkillAttackMotion(int argument) {
  return true;
}

// OFFSET: 0x00791BC0
// FUNCTION: fn_08734
void CSkillAction_NW_MIDNIGHT_FALLEN::OnSkillCast(int level, CGameActor* source) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  CEffect* effect =
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("midnight_fallen_cast_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  if (effect) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x00791D60
// FUNCTION: fn_08735
void CSkillAction_NW_MIDNIGHT_FALLEN::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  int delay = 0;
  for (int angle = 45; angle < 405; angle += 120) {
    const float radians = static_cast<float>(angle) / 180.0f * 3.141592f;
    vector3d offset;
    offset.z = ClientSin(radians) * 10.0f;
    offset.x = ClientCos(radians) * 10.0f;
    offset.y = 0.0f;
    const float x = offset.x + position.x;
    const float y = offset.y + position.y;
    const float z = offset.z + position.z;
    CEffectMgr* effects = g_effectMgr;
    CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("midnight_fallen_bottom"), vector3d{x, y, z}, 0, -1, 0, 0);
    if (effect) {
      effect->SetDelay(delay);
    }
    delay += 96;
  }
}

// OFFSET: 0x00791FD0
// FUNCTION: fn_08736
void CSkillAction_NW_MIDNIGHT_FALLEN::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("midnight_fallen_hit"));
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("midnight_fallen_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00792230
// FUNCTION: fn_08737
int CSkillAction_NW_MIDNIGHT_FALLEN::GetSkillScopeType() {
  return 7;
}

// OFFSET: 0x0045C3F0
// FUNCTION: fn_47974
// GLOBAL: gl_25822
static EfstActionRegistrar s_efstActionHiddenCard{EFST_HIDDEN_CARD, NewAction<CEfstAction_HIDDEN_CARD, CEfstAction>};
// OFFSET: 0x0045C470
// FUNCTION: fn_47975
// GLOBAL: gl_25823
static EfstActionRegistrar s_efstActionIntensiveAim{EFST_INTENSIVE_AIM, NewAction<CEfstAction_INTENSIVE_AIM, CEfstAction>};
// OFFSET: 0x0045C4F0
// FUNCTION: fn_47976
// GLOBAL: gl_25824
static EfstActionRegistrar s_efstActionIntensiveAimCount{EFST_INTENSIVE_AIM_COUNT, NewAction<CEfstAction_INTENSIVE_AIM_COUNT, CEfstAction>};
// OFFSET: 0x0045C570
// FUNCTION: fn_47977
// GLOBAL: gl_25825
static CSkillObjectActionRegistration s_skillObjectAction288(288, NewAction<CSkillObjectAction_NW_GRENADES_DROPPING, CSkillObjectAction>);
// OFFSET: 0x0045C5F0
// FUNCTION: fn_47978
// GLOBAL: gl_25826
static CSkillObjectActionRegistration s_skillObjectAction291(291, NewAction<CSkillObjectAction_NW_MISSION_BOMBARD, CSkillObjectAction>);
// OFFSET: 0x0045C670
// FUNCTION: fn_47979
// GLOBAL: gl_25827
static SkillActionRegistrar s_skillActionNwAutoFiringLauncher{NW_AUTO_FIRING_LAUNCHER, NewAction<CSkillAction_NW_AUTO_FIRING_LAUNCHER, CSkillAction>};
// OFFSET: 0x0045C6F0
// FUNCTION: fn_48002
// GLOBAL: gl_25828
static SkillActionRegistrar s_skillActionNwBasicGrenade{NW_BASIC_GRENADE, NewAction<CSkillAction_NW_BASIC_GRENADE, CSkillAction>};
// OFFSET: 0x0045C770
// FUNCTION: fn_48003
// GLOBAL: gl_25829
static SkillActionRegistrar s_skillActionNwGrenadesDropping{NW_GRENADES_DROPPING, NewAction<CSkillAction_NW_GRENADES_DROPPING, CSkillAction>};
// OFFSET: 0x0045C7F0
// FUNCTION: fn_48004
// GLOBAL: gl_25830
static SkillActionRegistrar s_skillActionNwGrenadeFragment{NW_GRENADE_FRAGMENT, NewAction<CSkillAction_NW_GRENADE_FRAGMENT, CSkillAction>};
// OFFSET: 0x0045C870
// FUNCTION: fn_48005
// GLOBAL: gl_25831
static SkillActionRegistrar s_skillActionNwHastyFireInTheHole{NW_HASTY_FIRE_IN_THE_HOLE, NewAction<CSkillAction_NW_HASTY_FIRE_IN_THE_HOLE, CSkillAction>};
// OFFSET: 0x0045C8F0
// FUNCTION: fn_48006
// GLOBAL: gl_25832
static SkillActionRegistrar s_skillActionNwHiddenCard{NW_HIDDEN_CARD, NewAction<CSkillAction_NW_HIDDEN_CARD, CSkillAction>};
// OFFSET: 0x0045C970
// FUNCTION: fn_48007
// GLOBAL: gl_25833
static SkillActionRegistrar s_skillActionNwIntensiveAim{NW_INTENSIVE_AIM, NewAction<CSkillAction_NW_INTENSIVE_AIM, CSkillAction>};
// OFFSET: 0x0045C9F0
// FUNCTION: fn_48008
// GLOBAL: gl_25834
static SkillActionRegistrar s_skillActionNwMagazineForOne{NW_MAGAZINE_FOR_ONE, NewAction<CSkillAction_NW_MAGAZINE_FOR_ONE, CSkillAction>};
// OFFSET: 0x0045CA70
// FUNCTION: fn_48009
// GLOBAL: gl_25835
static SkillActionRegistrar s_skillActionNwMidnightFallen{NW_MIDNIGHT_FALLEN, NewAction<CSkillAction_NW_MIDNIGHT_FALLEN, CSkillAction>};
// OFFSET: 0x0045CAF0
// FUNCTION: fn_48010
// GLOBAL: gl_25836
static SkillActionRegistrar s_skillActionNwMissionBombard{NW_MISSION_BOMBARD, NewAction<CSkillAction_NW_MISSION_BOMBARD, CSkillAction>};
// OFFSET: 0x0045CB70
// FUNCTION: fn_48011
// GLOBAL: gl_25837
static SkillActionRegistrar s_skillActionNwOnlyOneBullet{NW_ONLY_ONE_BULLET, NewAction<CSkillAction_NW_ONLY_ONE_BULLET, CSkillAction>};
// OFFSET: 0x0045CBF0
// FUNCTION: fn_48012
// GLOBAL: gl_25838
static SkillActionRegistrar s_skillActionNwSpiralShooting{NW_SPIRAL_SHOOTING, NewAction<CSkillAction_NW_SPIRAL_SHOOTING, CSkillAction>};
// OFFSET: 0x0045CC70
// FUNCTION: fn_48013
// GLOBAL: gl_25839
static SkillActionRegistrar s_skillActionNwTheVigilanteAtNight{NW_THE_VIGILANTE_AT_NIGHT, NewAction<CSkillAction_NW_THE_VIGILANTE_AT_NIGHT, CSkillAction>};
// OFFSET: 0x0045CCF0
// FUNCTION: fn_48014
// GLOBAL: gl_25840
static SkillActionRegistrar s_skillActionNwTheVigilanteAtNightGunGatling{
  NW_THE_VIGILANTE_AT_NIGHT_GUN_GATLING, NewAction<CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_GATLING, CSkillAction>
};
// OFFSET: 0x0045CD70
// FUNCTION: fn_48015
// GLOBAL: gl_25841
static SkillActionRegistrar s_skillActionNwTheVigilanteAtNightGunShotgun{
  NW_THE_VIGILANTE_AT_NIGHT_GUN_SHOTGUN, NewAction<CSkillAction_NW_THE_VIGILANTE_AT_NIGHT_GUN_SHOTGUN, CSkillAction>
};
// OFFSET: 0x0045CDF0
// FUNCTION: fn_48016
// GLOBAL: gl_25842
static SkillActionRegistrar s_skillActionNwWildFire{NW_WILD_FIRE, NewAction<CSkillAction_NW_WILD_FIRE, CSkillAction>};
// OFFSET: 0x0045CE70
// FUNCTION: fn_48017
// GLOBAL: gl_25843
static SkillActionRegistrar s_skillActionNwWildShot{NW_WILD_SHOT, NewAction<CSkillAction_NW_WILD_SHOT, CSkillAction>};
