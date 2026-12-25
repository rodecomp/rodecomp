#include "Contents/Actors/ActorEnums.h"
#include "Contents/Skills/SkillId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/CombatTypes.h"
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
#include "Contents/Skills/SkillInfo.h"
#include "Utility/Math/Vector3d.h"
#include "Utility/Text/FormatString.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>

namespace {

struct ShuffledSequence {
  std::vector<int> operator()(int count) const;
};

}

struct SkillEffectNameArray {
  /* 0000 */ std::string values[4];

  ~SkillEffectNameArray();
};

// OFFSET: 0x00796EA0
// FUNCTION: fn_47692
SkillEffectNameArray::~SkillEffectNameArray() {
}

class CSkillAction_SS_REIKETSUHOU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnGroundSkillEffect(vector3d position, int level, int argument3) override;
};

class CSkillAction_SS_RAIDENPOU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_SS_KINRYUUHOU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_SS_ANTENPOU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_SS_KAGEAKUMU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) override;
};

class CSkillAction_SS_HITOUAKUMU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_SS_ANKOKURYUUAKUMU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) override;
};

class CSkillAction_SS_FOUR_CHARM : public CSkillAction {
public:
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

// INLINED
static int RandomBelow(int range) {
  if (range == 0) {
    return 0;
  }

  const int value = std::rand() % range;
  return value >= 0 ? value : 0;
}

// INLINED
static CEffect* SpawnAt(CEffectMgr* effects, int id, const vector3d& position) {
  return effects->Spawn(0, id, position, 0, -1, 0, 0);
}

// OFFSET: 0x007950C0
// FUNCTION: fn_08785
void CSkillAction_SS_REIKETSUHOU::OnGroundSkillEffect(vector3d position, int level, int argument3) {
  CEffectMgr* effects = g_effectMgr;
  SpawnAt(effects, CEZ2STREffectMgr::GetInstance()->EffectId("reiketsuhou_bottom"), position);

  const int counts[] = {5, 5, 5, 5, 5, 6, 6, 6, 7, 7};
  const int count = counts[std::min<unsigned int>(level, 10) - 1];
  for (int index = 0; index < count; ++index) {
    vector3d spot = position;
    const int rollX = std::rand() % (count * 50 + 1);
    spot.x += ((rollX >= 0 ? rollX : 0) - count * 50 * 0.5f) * 0.1f;
    const int rollZ = std::rand() % (count * 50 + 1);
    spot.z += ((rollZ >= 0 ? rollZ : 0) - count * 50 * 0.5f) * 0.1f;
    effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("reiketsuhou"), spot, 0, -1, 0, 0)) {
      effect->SetDelay(index * 80);
    }
  }
}

// OFFSET: 0x00795450
// FUNCTION: fn_08786
int CSkillAction_SS_RAIDENPOU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x00795460
// FUNCTION: fn_08787
int CSkillAction_SS_RAIDENPOU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x00795470
// FUNCTION: fn_08788
void CSkillAction_SS_RAIDENPOU::OnSkillCast(int level, CGameActor* source) {
  CEffectMgr* effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_raidenpou_cast"),
                                       vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
    effect->SetLifeTime(level);
  }
}

// OFFSET: 0x007955F0
// FUNCTION: fn_08789
void CSkillAction_SS_RAIDENPOU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_raidenpou_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_raidenpou"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00795860
// FUNCTION: fn_08790
void CSkillAction_SS_RAIDENPOU::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_raidenpou_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007959E0
// FUNCTION: fn_08791
int CSkillAction_SS_KINRYUUHOU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x007959F0
// FUNCTION: fn_08792
int CSkillAction_SS_KINRYUUHOU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x00795A00
// FUNCTION: fn_08793
void CSkillAction_SS_KINRYUUHOU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL6, level / 16);
  }
}

// OFFSET: 0x00795A30
// FUNCTION: fn_08794
void CSkillAction_SS_KINRYUUHOU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source && target) {
    const float angle = ScreenAngle(&source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values);
    CEffectMgr* effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("kinryuuhou"), source->placement.position, 0, -1, 0, 0)) {
      effect->SetAngle(angle);
    }
  }
}

// OFFSET: 0x00795BD0
// FUNCTION: fn_08795
void CSkillAction_SS_KINRYUUHOU::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kinryuuhou_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00795D40
// FUNCTION: fn_08796
int CSkillAction_SS_ANTENPOU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x00795D50
// FUNCTION: fn_08797
int CSkillAction_SS_ANTENPOU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x00795D60
// FUNCTION: fn_08798
void CSkillAction_SS_ANTENPOU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL7, level / 16);
  }
}

// OFFSET: 0x00795D90
// FUNCTION: fn_08799
void CSkillAction_SS_ANTENPOU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("antenpou"), source->placement.position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00795EE0
// FUNCTION: fn_08800
int CSkillAction_SS_KAGEAKUMU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x00795EF0
// FUNCTION: fn_08801
int CSkillAction_SS_KAGEAKUMU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x00795F00
// FUNCTION: fn_08802
void CSkillAction_SS_KAGEAKUMU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BLACKBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_NEW_EPICLESIS_CAST, level / 16);
  }
}

// OFFSET: 0x00795F60
// FUNCTION: fn_08803
void CSkillAction_SS_KAGEAKUMU::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kageakumu"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007960C0
// FUNCTION: fn_08804
int CSkillAction_SS_HITOUAKUMU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x007960D0
// FUNCTION: fn_08805
int CSkillAction_SS_HITOUAKUMU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x007960E0
// FUNCTION: fn_08806
void CSkillAction_SS_HITOUAKUMU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BLACKBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_NEW_EPICLESIS_CAST, level / 16);
  }
}

// OFFSET: 0x00796140
// FUNCTION: fn_08807
void CSkillAction_SS_HITOUAKUMU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source) {
    return;
  }

  CEffectMgr* effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("hitouakumu"), source->placement.position, 0, -1, 0, 0);

  ShuffledSequence shuffle;
  for (int ring = 0; ring < 3; ++ring) {
    const int roll = std::rand() % 5;
    const int count = (roll >= 0 ? roll : 0) + 15;
    const float step = 360.0f / count;
    const std::vector<int> order = shuffle(count);
    for (int index = 0; index < count; ++index) {
      effects = g_effectMgr;
      CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(FormatOwnedString("hitouakumu_%02d", ring)), source->placement.position, 0, -1, 0, 0);
      if (effect) {
        effect->SetAngle(index * step + RandomBelow(static_cast<int>(step)));
        effect->SetDelay((order[index] + ring * 10) * 32);
      }
    }
  }
}

// OFFSET: 0x00796490
// FUNCTION: fn_08808
int CSkillAction_SS_ANKOKURYUUAKUMU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x007964A0
// FUNCTION: fn_08809
int CSkillAction_SS_ANKOKURYUUAKUMU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x007964B0
// FUNCTION: fn_08810
void CSkillAction_SS_ANKOKURYUUAKUMU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BLACKBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_NEW_EPICLESIS_CAST, level / 16);
  }
}

// OFFSET: 0x00796510
// FUNCTION: fn_08811
void CSkillAction_SS_ANKOKURYUUAKUMU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ankokuryuuakumu_00"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00796690
// FUNCTION: fn_08812
void CSkillAction_SS_ANKOKURYUUAKUMU::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ankokuryuuakumu_01"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00796810
// FUNCTION: fn_08813
void CSkillAction_SS_FOUR_CHARM::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source) {
    return;
  }

  CEffectMgr* effects;
  switch (source->charmType) {
  case CHARM_TYPE_WATER:
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_ice_bottom"), ZeroVector3d(), 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_ice"), ZeroVector3d(), 0, -1, 0, 0);
    break;
  case CHARM_TYPE_LAND:
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_earth_bottom"), ZeroVector3d(), 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_earth"), ZeroVector3d(), 0, -1, 0, 0);
    break;
  case CHARM_TYPE_FIRE:
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_fire_bottom"), ZeroVector3d(), 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_fire"), ZeroVector3d(), 0, -1, 0, 0);
    break;
  case CHARM_TYPE_WIND:
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_wind_bottom"), ZeroVector3d(), 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("four_charm_wind"), ZeroVector3d(), 0, -1, 0, 0);
    break;
  }
}

// OFFSET: 0x00796EF0
// FUNCTION: fn_08814
std::vector<int> ShuffledSequence::operator()(int count) const {
  std::vector<int> sequence;
  for (int index = 0; index < count; ++index) {
    sequence.push_back(index);
  }

  std::random_device device;
  std::mt19937 engine(device());
  std::shuffle(sequence.begin(), sequence.end(), engine);
  return sequence;
}

class CEfstAction_NIGHTMARE : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CEfstAction_SHADOW_CLOCK : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CSkillObjectAction_SS_SBUNSHIN : public CSkillObjectAction {
public:
  void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) override;
  void OnSkillObjectRemove(CRenderObject* object) override;
};

class CSkillObjectAction_SS_KUNAITRAP : public CSkillObjectAction {
public:
  void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) override;
  void OnSkillObjectRemove(CRenderObject* object) override;
};

class CSkillAction_SS_TOKEDASU : public CSkillAction {
public:
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_SS_AKUMUKESU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_SS_SHINKIROU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
};

class CSkillAction_SS_KAGEGARI : public CSkillAction {
public:
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_SS_KAGENOMAI : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_SS_KAGEGISSEN : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_SS_FUUMASHOUAKU : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
};

class CSkillObjectAction_NPC_FUUMA : public CSkillObjectAction {
public:
  void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) override;
};

class CSkillAction_SS_FUUMAKOUCHIKU : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_SS_FUUMASHOUAKU_HIT : public CSkillAction {
public:
  void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) override;
};

class CSkillAction_SS_KUNAIWAIKYOKU : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_SS_KUNAIKAITEN : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_SS_KUNAIKUSSETSU : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_SS_SEKIENHOU : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

// OFFSET: 0x00797280
// FUNCTION: fn_48022
template <>
CEfstAction* NewAction<CEfstAction_SHADOW_CLOCK, CEfstAction>() {
  return new CEfstAction_SHADOW_CLOCK;
}

// OFFSET: 0x007972A0
// FUNCTION: fn_48047
template <>
CSkillAction* NewAction<CSkillAction_SS_AKUMUKESU, CSkillAction>() {
  return new CSkillAction_SS_AKUMUKESU;
}

// OFFSET: 0x007972C0
// FUNCTION: fn_48048
template <>
CSkillAction* NewAction<CSkillAction_SS_ANKOKURYUUAKUMU, CSkillAction>() {
  return new CSkillAction_SS_ANKOKURYUUAKUMU;
}

// OFFSET: 0x007972E0
// FUNCTION: fn_48049
template <>
CSkillAction* NewAction<CSkillAction_SS_ANTENPOU, CSkillAction>() {
  return new CSkillAction_SS_ANTENPOU;
}

// OFFSET: 0x00797300
// FUNCTION: fn_48050
template <>
CSkillAction* NewAction<CSkillAction_SS_FOUR_CHARM, CSkillAction>() {
  return new CSkillAction_SS_FOUR_CHARM;
}

// OFFSET: 0x00797320
// FUNCTION: fn_48051
template <>
CSkillAction* NewAction<CSkillAction_SS_FUUMAKOUCHIKU, CSkillAction>() {
  return new CSkillAction_SS_FUUMAKOUCHIKU;
}

// OFFSET: 0x00797340
// FUNCTION: fn_48052
template <>
CSkillAction* NewAction<CSkillAction_SS_FUUMASHOUAKU, CSkillAction>() {
  return new CSkillAction_SS_FUUMASHOUAKU;
}

// OFFSET: 0x00797360
// FUNCTION: fn_48053
template <>
CSkillAction* NewAction<CSkillAction_SS_FUUMASHOUAKU_HIT, CSkillAction>() {
  return new CSkillAction_SS_FUUMASHOUAKU_HIT;
}

// OFFSET: 0x00797380
// FUNCTION: fn_48054
template <>
CSkillAction* NewAction<CSkillAction_SS_HITOUAKUMU, CSkillAction>() {
  return new CSkillAction_SS_HITOUAKUMU;
}

// OFFSET: 0x007973A0
// FUNCTION: fn_48055
template <>
CSkillAction* NewAction<CSkillAction_SS_KAGEAKUMU, CSkillAction>() {
  return new CSkillAction_SS_KAGEAKUMU;
}

// OFFSET: 0x007973C0
// FUNCTION: fn_48056
template <>
CSkillAction* NewAction<CSkillAction_SS_KAGEGARI, CSkillAction>() {
  return new CSkillAction_SS_KAGEGARI;
}

// OFFSET: 0x007973E0
// FUNCTION: fn_48057
template <>
CSkillAction* NewAction<CSkillAction_SS_KAGEGISSEN, CSkillAction>() {
  return new CSkillAction_SS_KAGEGISSEN;
}

// OFFSET: 0x00797400
// FUNCTION: fn_48058
template <>
CSkillAction* NewAction<CSkillAction_SS_KAGENOMAI, CSkillAction>() {
  return new CSkillAction_SS_KAGENOMAI;
}

// OFFSET: 0x00797420
// FUNCTION: fn_48059
template <>
CSkillAction* NewAction<CSkillAction_SS_KINRYUUHOU, CSkillAction>() {
  return new CSkillAction_SS_KINRYUUHOU;
}

// OFFSET: 0x00797440
// FUNCTION: fn_48060
template <>
CSkillAction* NewAction<CSkillAction_SS_KUNAIKAITEN, CSkillAction>() {
  return new CSkillAction_SS_KUNAIKAITEN;
}

// OFFSET: 0x00797460
// FUNCTION: fn_48061
template <>
CSkillAction* NewAction<CSkillAction_SS_KUNAIKUSSETSU, CSkillAction>() {
  return new CSkillAction_SS_KUNAIKUSSETSU;
}

// OFFSET: 0x00797480
// FUNCTION: fn_48062
template <>
CSkillAction* NewAction<CSkillAction_SS_KUNAIWAIKYOKU, CSkillAction>() {
  return new CSkillAction_SS_KUNAIWAIKYOKU;
}

// OFFSET: 0x007974A0
// FUNCTION: fn_48063
template <>
CSkillAction* NewAction<CSkillAction_SS_RAIDENPOU, CSkillAction>() {
  return new CSkillAction_SS_RAIDENPOU;
}

// OFFSET: 0x007974C0
// FUNCTION: fn_48064
template <>
CSkillAction* NewAction<CSkillAction_SS_REIKETSUHOU, CSkillAction>() {
  return new CSkillAction_SS_REIKETSUHOU;
}

// OFFSET: 0x007974E0
// FUNCTION: fn_48065
template <>
CSkillAction* NewAction<CSkillAction_SS_SEKIENHOU, CSkillAction>() {
  return new CSkillAction_SS_SEKIENHOU;
}

// OFFSET: 0x00797500
// FUNCTION: fn_48068
template <>
CSkillAction* NewAction<CSkillAction_SS_SHINKIROU, CSkillAction>() {
  return new CSkillAction_SS_SHINKIROU;
}

// OFFSET: 0x00797520
// FUNCTION: fn_48069
template <>
CSkillAction* NewAction<CSkillAction_SS_TOKEDASU, CSkillAction>() {
  return new CSkillAction_SS_TOKEDASU;
}

// OFFSET: 0x00797540
// FUNCTION: fn_48023
template <>
CSkillObjectAction* NewAction<CSkillObjectAction_NPC_FUUMA, CSkillObjectAction>() {
  return new CSkillObjectAction_NPC_FUUMA;
}

// OFFSET: 0x00797560
// FUNCTION: fn_48045
template <>
CSkillObjectAction* NewAction<CSkillObjectAction_SS_KUNAITRAP, CSkillObjectAction>() {
  return new CSkillObjectAction_SS_KUNAITRAP;
}

// OFFSET: 0x00797580
// FUNCTION: fn_48046
template <>
CSkillObjectAction* NewAction<CSkillObjectAction_SS_SBUNSHIN, CSkillObjectAction>() {
  return new CSkillObjectAction_SS_SBUNSHIN;
}


// OFFSET: 0x00793A40
// FUNCTION: fn_08757
int CSkillAction_SS_KAGENOMAI::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00793BE0
// FUNCTION: fn_08760
int CSkillAction_SS_KAGEGISSEN::GetSkillAttackMotion() {
  return 2;
}

// OFFSET: 0x00792500
// FUNCTION: fn_08738
void CEfstAction_NIGHTMARE::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("efst_nightmare"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00792670
// FUNCTION: fn_08739
void CEfstAction_NIGHTMARE::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("efst_nightmare"));
  }
}

// OFFSET: 0x00792790
// FUNCTION: fn_08740
void CEfstAction_NIGHTMARE::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x007927B0
// FUNCTION: fn_08741
void CEfstAction_SHADOW_CLOCK::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  CEffectMgr* effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("kagekakusi"), actor->placement.position, 0, -1, 0, 0);
  static_cast<CAbleToMakeEffect*>(actor)->LaunchEffect(EF_GRAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
}

// OFFSET: 0x00792930
// FUNCTION: fn_08742
void CEfstAction_SHADOW_CLOCK::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    while (static_cast<CAbleToMakeEffect*>(actor)->HasId(EF_GRAYBODY)) {
      actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GRAYBODY, 0, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00792990
// FUNCTION: fn_08743
void CEfstAction_SHADOW_CLOCK::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    static_cast<CAbleToMakeEffect*>(actor)->LaunchEffect(EF_GRAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  }
}

// OFFSET: 0x007929E0
// FUNCTION: fn_08744
void CSkillObjectAction_SS_SBUNSHIN::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  if (object) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("shinkirou_idle_start"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("shinkirou_idle_loop"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00792C60
// FUNCTION: fn_08745
void CSkillObjectAction_SS_SBUNSHIN::OnSkillObjectRemove(CRenderObject* object) {
  if (object) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("shinkirou_idle_start"));
    effects = g_effectMgr;
    effects->Retire(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("shinkirou_idle_loop"));
    effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("shinkirou_idle_end"), object->placement.position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00792F90
// FUNCTION: fn_08746
void CSkillObjectAction_SS_KUNAITRAP::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  if (object) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kunaiarea_01_start"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kunaiarea_01_loop"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00793210
// FUNCTION: fn_08747
void CSkillObjectAction_SS_KUNAITRAP::OnSkillObjectRemove(CRenderObject* object) {
  if (object) {
    CEffectMgr* effects = g_effectMgr;
    effects->Retire(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kunaiarea_01_loop"));
    effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("kunaiarea_01_end"), object->placement.position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00793450
// FUNCTION: fn_08748
void CSkillAction_SS_TOKEDASU::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  CGameActor* shadow = reinterpret_cast<CGameActor*>(argument3);
  CEffectMgr* effects = g_effectMgr;
  {
    CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
    const std::string name = "tokedasu";
    const int effectId = manager->EffectId(name);
    effects->Spawn(0, effectId, position, 0, -1, 0, 0);
  }
  if (shadow) {
    effects = g_effectMgr;
    effects->Spawn(shadow->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("tokedasu_shadow"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007936A0
// FUNCTION: fn_08749
int CSkillAction_SS_AKUMUKESU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x007936B0
// FUNCTION: fn_08750
int CSkillAction_SS_AKUMUKESU::GetSkillAttackMotion() {
  return 56;
}

// OFFSET: 0x007936C0
// FUNCTION: fn_08751
void CSkillAction_SS_AKUMUKESU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_GUMGANG6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL, level / 16);
  }
}

// OFFSET: 0x00793720
// FUNCTION: fn_08752
void CSkillAction_SS_AKUMUKESU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("akumukesu"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00793880
// FUNCTION: fn_08753
int CSkillAction_SS_SHINKIROU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x00793890
// FUNCTION: fn_08754
int CSkillAction_SS_SHINKIROU::GetSkillAttackMotion() {
  return 56;
}

// OFFSET: 0x007938A0
// FUNCTION: fn_08755
void CSkillAction_SS_SHINKIROU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_VOLCANO_BLACK, level / 16);
    if (CEffect* effect = g_effectMgr->Spawn(source->render.accountId, EF_MYSTERY_ILLUSION_CAST_BOTTOM, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0)) {
      effect->SetLifeTime(level);
    }
  }
}

// OFFSET: 0x00793920
// FUNCTION: fn_08756
void CSkillAction_SS_KAGEGARI::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  CEffectMgr* effects = g_effectMgr;
  CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
  const std::string name = "kagegari";
  const int effectId = manager->EffectId(name);
  effects->Spawn(0, effectId, position, 0, -1, 0, 0);
}

// OFFSET: 0x00793A50
// FUNCTION: fn_08758
void CSkillAction_SS_KAGENOMAI::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_DARKCASTING, level / 16);
  }
}

// OFFSET: 0x00793A80
// FUNCTION: fn_08759
void CSkillAction_SS_KAGENOMAI::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kagenomai"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x00793BF0
// FUNCTION: fn_08761
void CSkillAction_SS_KAGEGISSEN::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_DARKCASTING, level / 16);
  }
}

// OFFSET: 0x00793C20
// FUNCTION: fn_08762
void CSkillAction_SS_KAGEGISSEN::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source && target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_kagegissen"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_kagegissen_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_kagegissen_moon_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("new_kagegissen_hit"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007940C0
// FUNCTION: fn_08763
int CSkillAction_SS_FUUMASHOUAKU::GetSkillAttackMotion() {
  return 9;
}

// OFFSET: 0x007940D0
// FUNCTION: fn_08764
void CSkillAction_SS_FUUMASHOUAKU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    g_effectMgr->Spawn(source->render.accountId, EF_ROTATE_LINE_GRAY, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_DARKCASTING, level / 16);
  }
}

// OFFSET: 0x00794140
// FUNCTION: fn_08765
void CSkillObjectAction_NPC_FUUMA::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  if (object && source) {
    g_effectMgr->Spawn(object->render.accountId, EF_SS_FUUMASHOUAKU, source->placement.position,
                       object->render.accountId, -1, 0, 0);
  }
}

// OFFSET: 0x00794190
// FUNCTION: fn_08766
int CSkillAction_SS_FUUMAKOUCHIKU::GetSkillAttackMotion() {
  return 9;
}

// OFFSET: 0x007941A0
// FUNCTION: fn_08767
void CSkillAction_SS_FUUMAKOUCHIKU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    g_effectMgr->Spawn(source->render.accountId, EF_ROTATE_LINE_GRAY, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_DARKCASTING, level / 16);
  }
}

// OFFSET: 0x00794210
// FUNCTION: fn_08768
void CSkillAction_SS_FUUMAKOUCHIKU::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  CEffectMgr* effects = g_effectMgr;
  CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
  const std::string name = "new_fuumakouchiku";
  const int effectId = manager->EffectId(name);
  effects->Spawn(0, effectId, position, 0, -1, 0, 0);
}

// OFFSET: 0x00794350
// FUNCTION: fn_08769
void CSkillAction_SS_FUUMASHOUAKU_HIT::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  if (targetSkill) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("fuumakouchiku_blasting"), targetSkill->placement.position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x007944C0
// FUNCTION: fn_08770
int CSkillAction_SS_KUNAIWAIKYOKU::GetSkillAttackMotion() {
  return 9;
}

// OFFSET: 0x007944D0
// FUNCTION: fn_08771
void CSkillAction_SS_KUNAIWAIKYOKU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    g_effectMgr->Spawn(source->render.accountId, EF_ROTATE_LINE_GRAY, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_DARKCASTING, level / 16);
  }
}

// OFFSET: 0x00794540
// FUNCTION: fn_08772
void CSkillAction_SS_KUNAIWAIKYOKU::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  CGameActor* shadow = reinterpret_cast<CGameActor*>(argument3);
  if (shadow) {
    const float angle = ScreenAngle(&shadow->placement.position.x, &position.x, g_modeMgr.GetGameMode()->camera->frame.view.values);
    const vector3d spot = shadow->placement.position;
    CEffectMgr* effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("kunaiwaikyoku"), spot, 0, -1, 0, 0)) {
      effect->SetAngle(angle);
    }
  }
}

// OFFSET: 0x007946E0
// FUNCTION: fn_08773
int CSkillAction_SS_KUNAIKAITEN::GetSkillAttackMotion() {
  return 9;
}

// OFFSET: 0x007946F0
// FUNCTION: fn_08774
void CSkillAction_SS_KUNAIKAITEN::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    SkillEffectNameArray names = {{"kunaikaiten_bottom", "kunaikaiten_00", "kunaikaiten_01", "kunaikaiten_02"}};
    for (int wave = 0; wave < 4; ++wave) {
      std::for_each(std::begin(names.values), std::end(names.values), [&](const std::string& name) {
        CEffectMgr* effects = g_effectMgr;
        CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(name), source->placement.position, 0, -1, 0, 0);
        if (effect) {
          effect->SetDelay(wave * 480);
        }
      });
    }
  }
}

// OFFSET: 0x00794970
// FUNCTION: fn_08775
int CSkillAction_SS_KUNAIKUSSETSU::GetSkillAttackMotion() {
  return 56;
}

// OFFSET: 0x00794980
// FUNCTION: fn_08776
void CSkillAction_SS_KUNAIKUSSETSU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    g_effectMgr->Spawn(source->render.accountId, EF_ROTATE_LINE_GRAY, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_DARKCASTING, level / 16);
  }
}

// OFFSET: 0x007949F0
// FUNCTION: fn_08777
void CSkillAction_SS_KUNAIKUSSETSU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    CEffectMgr* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kunaikussetsu"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kunaikussetsu_end"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    if (!g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      effects = g_effectMgr;
      effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kunaikussetsu_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effects = g_effectMgr;
      effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("kunaikussetsu_bottom_end"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
  }
}

// OFFSET: 0x00794E80
// FUNCTION: fn_08778
int CSkillAction_SS_SEKIENHOU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x00794E90
// FUNCTION: fn_08779
int CSkillAction_SS_SEKIENHOU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x00794EA0
// FUNCTION: fn_08780
void CSkillAction_SS_SEKIENHOU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL3, level / 16);
  }
}

// OFFSET: 0x00794ED0
// FUNCTION: fn_08781
void CSkillAction_SS_SEKIENHOU::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    g_effectMgr->Spawn(0, EF_TETRA_VORTEX_FIRE_GROUND, target->placement.position, 0, -1, 0, 0);
    const vector3d position = target->placement.position;
    CEffectMgr* effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId("new_sekienhou"), position, 0, -1, 0, 0)) {
      effect->SetAngle(270.0f);
    }
  }
}

// OFFSET: 0x00795070
// FUNCTION: fn_08782
int CSkillAction_SS_REIKETSUHOU::GetSkillCastMotion() {
  return 55;
}

// OFFSET: 0x00795080
// FUNCTION: fn_08783
int CSkillAction_SS_REIKETSUHOU::GetSkillAttackMotion() {
  return 57;
}

// OFFSET: 0x00795090
// FUNCTION: fn_08784
void CSkillAction_SS_REIKETSUHOU::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    static_cast<CAbleToMakeEffect*>(source)->LaunchEffect(EF_BEGINSPELL2, level / 16);
  }
}

// OFFSET: 0x0045DFB0
// FUNCTION: fn_48018
// GLOBAL: gl_25844
static EfstActionRegistrar s_efstActionNightmare{EFST_NIGHTMARE, NewAction<CEfstAction_NIGHTMARE, CEfstAction>};
// OFFSET: 0x0045E030
// FUNCTION: fn_48019
// GLOBAL: gl_25845
static EfstActionRegistrar s_efstActionShadowClock{EFST_SHADOW_CLOCK, NewAction<CEfstAction_SHADOW_CLOCK, CEfstAction>};
// OFFSET: 0x0045E0B0
// FUNCTION: fn_48020
// GLOBAL: gl_25846
static CSkillObjectActionRegistration s_skillObjectAction290(290, NewAction<CSkillObjectAction_NPC_FUUMA, CSkillObjectAction>);
// OFFSET: 0x0045E130
// FUNCTION: fn_48024
// GLOBAL: gl_25847
static CSkillObjectActionRegistration s_skillObjectAction298(298, NewAction<CSkillObjectAction_SS_KUNAITRAP, CSkillObjectAction>);
// OFFSET: 0x0045E1B0
// FUNCTION: fn_48025
// GLOBAL: gl_25848
static CSkillObjectActionRegistration s_skillObjectAction294(294, NewAction<CSkillObjectAction_SS_SBUNSHIN, CSkillObjectAction>);
// OFFSET: 0x0045E230
// FUNCTION: fn_48026
// GLOBAL: gl_25849
static SkillActionRegistrar s_skillActionSsAkumukesu{SS_AKUMUKESU, NewAction<CSkillAction_SS_AKUMUKESU, CSkillAction>};
// OFFSET: 0x0045E2B0
// FUNCTION: fn_48027
// GLOBAL: gl_25850
static SkillActionRegistrar s_skillActionSsAnkokuryuuakumu{SS_ANKOKURYUUAKUMU, NewAction<CSkillAction_SS_ANKOKURYUUAKUMU, CSkillAction>};
// OFFSET: 0x0045E330
// FUNCTION: fn_48028
// GLOBAL: gl_25851
static SkillActionRegistrar s_skillActionSsAntenpou{SS_ANTENPOU, NewAction<CSkillAction_SS_ANTENPOU, CSkillAction>};
// OFFSET: 0x0045E3B0
// FUNCTION: fn_48029
// GLOBAL: gl_25852
static SkillActionRegistrar s_skillActionSsFourCharm{SS_FOUR_CHARM, NewAction<CSkillAction_SS_FOUR_CHARM, CSkillAction>};
// OFFSET: 0x0045E430
// FUNCTION: fn_48030
// GLOBAL: gl_25853
static SkillActionRegistrar s_skillActionSsFuumakouchiku{SS_FUUMAKOUCHIKU, NewAction<CSkillAction_SS_FUUMAKOUCHIKU, CSkillAction>};
// OFFSET: 0x0045E4B0
// FUNCTION: fn_48031
// GLOBAL: gl_25854
static SkillActionRegistrar s_skillActionSsFuumashouaku{SS_FUUMASHOUAKU, NewAction<CSkillAction_SS_FUUMASHOUAKU, CSkillAction>};
// OFFSET: 0x0045E530
// FUNCTION: fn_48032
// GLOBAL: gl_25855
static SkillActionRegistrar s_skillActionSsFuumashouakuHit(5498, NewAction<CSkillAction_SS_FUUMASHOUAKU_HIT, CSkillAction>);
// OFFSET: 0x0045E5B0
// FUNCTION: fn_48033
// GLOBAL: gl_25856
static SkillActionRegistrar s_skillActionSsHitouakumu{SS_HITOUAKUMU, NewAction<CSkillAction_SS_HITOUAKUMU, CSkillAction>};
// OFFSET: 0x0045E630
// FUNCTION: fn_48034
// GLOBAL: gl_25857
static SkillActionRegistrar s_skillActionSsKageakumu{SS_KAGEAKUMU, NewAction<CSkillAction_SS_KAGEAKUMU, CSkillAction>};
// OFFSET: 0x0045E6B0
// FUNCTION: fn_48035
// GLOBAL: gl_25858
static SkillActionRegistrar s_skillActionSsKagegari{SS_KAGEGARI, NewAction<CSkillAction_SS_KAGEGARI, CSkillAction>};
// OFFSET: 0x0045E730
// FUNCTION: fn_48036
// GLOBAL: gl_25859
static SkillActionRegistrar s_skillActionSsKagegissen{SS_KAGEGISSEN, NewAction<CSkillAction_SS_KAGEGISSEN, CSkillAction>};
// OFFSET: 0x0045E7B0
// FUNCTION: fn_48037
// GLOBAL: gl_25860
static SkillActionRegistrar s_skillActionSsKagenomai{SS_KAGENOMAI, NewAction<CSkillAction_SS_KAGENOMAI, CSkillAction>};
// OFFSET: 0x0045E830
// FUNCTION: fn_48038
// GLOBAL: gl_25861
static SkillActionRegistrar s_skillActionSsKinryuuhou{SS_KINRYUUHOU, NewAction<CSkillAction_SS_KINRYUUHOU, CSkillAction>};
// OFFSET: 0x0045E8B0
// FUNCTION: fn_48039
// GLOBAL: gl_25862
static SkillActionRegistrar s_skillActionSsKunaikaiten{SS_KUNAIKAITEN, NewAction<CSkillAction_SS_KUNAIKAITEN, CSkillAction>};
// OFFSET: 0x0045E930
// FUNCTION: fn_48040
// GLOBAL: gl_25863
static SkillActionRegistrar s_skillActionSsKunaikussetsu{SS_KUNAIKUSSETSU, NewAction<CSkillAction_SS_KUNAIKUSSETSU, CSkillAction>};
// OFFSET: 0x0045E9B0
// FUNCTION: fn_48041
// GLOBAL: gl_25864
static SkillActionRegistrar s_skillActionSsKunaiwaikyoku{SS_KUNAIWAIKYOKU, NewAction<CSkillAction_SS_KUNAIWAIKYOKU, CSkillAction>};
// OFFSET: 0x0045EA30
// FUNCTION: fn_48042
// GLOBAL: gl_25865
static SkillActionRegistrar s_skillActionSsRaidenpou{SS_RAIDENPOU, NewAction<CSkillAction_SS_RAIDENPOU, CSkillAction>};
// OFFSET: 0x0045EAB0
// FUNCTION: fn_48043
// GLOBAL: gl_25866
static SkillActionRegistrar s_skillActionSsReiketsuhou{SS_REIKETSUHOU, NewAction<CSkillAction_SS_REIKETSUHOU, CSkillAction>};
// OFFSET: 0x0045EB30
// FUNCTION: fn_48044
// GLOBAL: gl_25867
static SkillActionRegistrar s_skillActionSsSekienhou{SS_SEKIENHOU, NewAction<CSkillAction_SS_SEKIENHOU, CSkillAction>};
// OFFSET: 0x0045EBB0
// FUNCTION: fn_48066
// GLOBAL: gl_25868
static SkillActionRegistrar s_skillActionSsShinkirou{SS_SHINKIROU, NewAction<CSkillAction_SS_SHINKIROU, CSkillAction>};
// OFFSET: 0x0045EC30
// FUNCTION: fn_48067
// GLOBAL: gl_25869
static SkillActionRegistrar s_skillActionSsTokedasu{SS_TOKEDASU, NewAction<CSkillAction_SS_TOKEDASU, CSkillAction>};
