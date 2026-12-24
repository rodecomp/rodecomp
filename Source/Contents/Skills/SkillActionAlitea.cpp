#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Resource/MSGSTRINGID.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/SkillInfo.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Math/Vector3d.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <string_view>

class CSkillAction_AnimalForm : public CSkillAction {
public:
  __declspec(noinline) bool CanUse(CGameActor* actor);
  virtual bool IsInForm(CGameActor* actor) = 0;
  virtual void PlayFormAttackEffect(CGameActor* actor) = 0;
};

class CSkillAction_Direction {
public:
  __declspec(noinline) int GetDirection(float angle);
  bool IsValidDirection(unsigned int direction);
};

class CSkillAction_DamageWereRaptorForm : public CSkillAction_AnimalForm, public CSkillAction_Direction {
public:
  void SpawnAttack00Effect(CGameActor* source, CGameActor* target);
  __declspec(noinline) void SpawnAttack01Effect(CGameActor* source, CGameActor* target);
  __declspec(noinline) void SpawnAttack02Effect(CGameActor* source, CGameActor* target);
  void SpawnDirectionalEffect(CGameActor* source, CGameActor* target, std::string_view name);
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
  bool IsInForm(CGameActor* actor) override;
  void PlayFormAttackEffect(CGameActor* actor) override;
};

class CSkillAction_DamageWereWolfForm : public CSkillAction_AnimalForm {
public:
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
  bool IsInForm(CGameActor* actor) override;
  void PlayFormAttackEffect(CGameActor* actor) override;
};

class CSkillAction_Earthing : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_Icing : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
  void SpawnIcing(CGameActor* target);
};

class CSkillAction_Thundering : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
  virtual void PlayThunderEffect(CGameActor* source) = 0;
};

class CSkillAction_ThunderingBasic : public CSkillAction_Thundering {
public:
  void PlayThunderEffect(CGameActor* source) override;
};

class CSkillAction_ThunderingExpand : public CSkillAction_Thundering {
public:
  void PlayThunderEffect(CGameActor* source) override;
};

class CEfstAction_BasicAction : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
  virtual int GetEffectId(int efstId, int argument4) = 0;
};

class CEfstAction_AnimalForm : public CEfstAction {
public:
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void ResetAnimalForm(CRenderObject* actor);
  void ApplyAnimalForm(CRenderObject* actor, int form);
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CSkillAction_AT_ALPHA_CLAW : public CSkillAction_DamageWereWolfForm {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_PULSE_OF_MADNESS : public CSkillAction_DamageWereWolfForm {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_PULSE_OF_MADNESS : public CEfstAction {
public:
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_AT_PRIMAL_CLAW : public CSkillAction_DamageWereWolfForm {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_FERAL_CLAW : public CSkillAction_DamageWereWolfForm {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_FRENZY_FANG : public CSkillAction_DamageWereWolfForm {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_PINION_SHOT : public CSkillAction_DamageWereRaptorForm {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) override;
};

class CSkillAction_AT_QUILL_SPEAR : public CSkillAction_DamageWereRaptorForm {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_QUILL_SPEAR_S : public CSkillAction_DamageWereRaptorForm {
public:
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_NATURE_HARMONY : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_NATURE_HARMONY : public CEfstAction {
public:
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_AT_GRAVITY_HOLE : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) override;
};

class CSkillAction_AT_CHILLING_BLAST : public CSkillAction_Icing {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_GLACIER_MONOLITH : public CSkillAction_Icing {
public:
  int GetSkillAttackMotion() override;
  int GetSkillScopeType() override;
};

class CSkillObjectAction_AT_GLACIER_MONOLITH : public CSkillObjectAction {
public:
  void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) override;
  void OnSkillObjectRemove(CRenderObject* object) override;
};

class CSkillAction_AT_GLACIER_NOVA : public CSkillAction_Icing {
public:
  int GetSkillAttackMotion() override;
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_AT_GLACIER_SHARD : public CSkillAction_Icing {
public:
  void OnGroundSkillCast(int level, CGameActor* source, vector3d position) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_GLACIER_STOMP : public CSkillAction_Icing {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_ROARING_CHARGE : public CSkillAction_ThunderingBasic {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_ROARING_CHARGE_S : public CSkillAction_ThunderingExpand {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_ROARING_PIERCER : public CSkillAction_ThunderingBasic {
public:
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_ROARING_PIERCER_S : public CSkillAction_ThunderingExpand {
public:
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_FURIOS_STORM : public CSkillAction_Thundering {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
  void PlayThunderEffect(CGameActor* source) override;
};

class CEfstAction_FURIOS_STORM : public CEfstAction {
public:
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
};

class CSkillAction_AT_ALPHA_PHASE : public CSkillAction {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_ALPHA_PHASE : public CEfstAction {
public:
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_AT_APEX_PHASE : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_AT_APEX_PHASE : public CEfstAction {
public:
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_AT_FLIP_FLAP : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_FLIP_FLAP : public CEfstAction {
public:
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_AT_AERO_SYNC : public CSkillAction {
public:
  bool IsSupport() override;
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_FLIP_FLAP_TARGET : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_AT_SAVAGE_LUNGE : public CSkillAction_DamageWereWolfForm {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_TEMPEST_FLAP : public CSkillAction_DamageWereRaptorForm {
public:
  int GetSkillCastMotion() override;
  int GetSkillAttackMotion() override;
  void OnSkillCast(int level, CGameActor* source) override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_TERRA_HARVEST : public CSkillAction_Earthing {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CSkillAction_AT_TERRA_WAVE : public CSkillAction_Earthing {
public:
  void OnGroundSkillEffect(vector3d position, int argument2, int argument3) override;
};

class CSkillAction_AT_SOLID_STOMP : public CSkillAction_Earthing {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

class CEfstAction_SOLID_STOMP : public CEfstAction {
public:
  EfstActionMessage GetEfstBeginMessage() override;
  EfstActionMessage GetEfstEndMessage() override;
};

class CSkillAction_AT_ZEPHYR_LINK : public CSkillAction {
public:
  int GetSkillAttackMotion() override;
};

class CEfstAction_ZEPHYR_LINK : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CEfstAction_INSANE : public CEfstAction {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
  void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) override;
  void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) override;
};

class CEfstAction_INSANE2 : public CEfstAction_INSANE {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
};

class CEfstAction_INSANE3 : public CEfstAction_INSANE {
public:
  void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) override;
};

// OFFSET: 0x005A50B0
// FUNCTION: fn_03155
void CSkillAction_DamageWereRaptorForm::PlayFormAttackEffect(CGameActor* actor) {
  if (actor) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("dr_hit_wereraptor", 0x1D6D75EDE7CD311FULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A52B0
// FUNCTION: fn_03156
void CSkillAction_DamageWereWolfForm::PlayFormAttackEffect(CGameActor* actor) {
  if (actor) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("dr_hit_werewolf", 0x3375B1C7DBB5FD55ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A54B0
// FUNCTION: fn_03157
void CSkillAction_Icing::SpawnIcing(CGameActor* target) {
  if (target) {
    EffectLists* effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("ice_hit", 0x91651D81F559F971ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
      effect->SetScale(0.9f);
    }
  }
}

// OFFSET: 0x005A56C0
// FUNCTION: fn_03158
void CSkillAction_ThunderingBasic::PlayThunderEffect(CGameActor* source) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("thundering_attack_g", 0x3FAF85D995034FD7ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A58C0
// FUNCTION: fn_03159
void CSkillAction_ThunderingExpand::PlayThunderEffect(CGameActor* source) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("thundering_attack_y", 0x490FFB43A12F0DB9ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// INLINED
static bool ScreenDirection(float angle, int& direction) {
  if (angle > 60.0f && angle <= 120.0f) {
    direction = 0;
  } else if (angle > 120.0f && angle <= 240.0f) {
    direction = 1;
  } else if (angle > 240.0f && angle <= 300.0f) {
    direction = 2;
  } else if ((angle > 300.0f && angle <= 360.0f) || (angle >= 0.0f && angle <= 60.0f)) {
    direction = 3;
  } else {
    return false;
  }
  return true;
}

// OFFSET: 0x005A5AC0
// FUNCTION: fn_03160
void CSkillAction_DamageWereRaptorForm::SpawnDirectionalEffect(CGameActor* source, CGameActor* target, std::string_view name) {
  const float angle = ScreenAngle(
    &source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values
  );
  int direction = 0;
  if (!ScreenDirection(angle, direction)) {
    return;
  }

  bool flipped;
  if (direction == 1 || direction == 2) {
    flipped = true;
  } else {
    flipped = false;
  }
  EffectLists* effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(name.data()), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
    effect->SetFlipX(flipped);
    const float offset = flipped ? -180.0f : 0.0f;
    effect->SetAngle(static_cast<float>((static_cast<int>(angle + offset) + 360) % 360));
  }
}

// OFFSET: 0x005A5D20
// FUNCTION: fn_03161
int CSkillAction_Earthing::GetSkillCastMotion() {
  return 60;
}

// OFFSET: 0x005A5D30
// FUNCTION: fn_03162
int CSkillAction_Icing::GetSkillCastMotion() {
  return 61;
}

// OFFSET: 0x005A5D40
// FUNCTION: fn_03163
int CSkillAction_Thundering::GetSkillCastMotion() {
  return 61;
}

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

// OFFSET: 0x005A5DE0
// FUNCTION: fn_03165
int CSkillAction_Earthing::GetSkillAttackMotion() {
  return 62;
}

// OFFSET: 0x005A5DF0
// FUNCTION: fn_03166
int CSkillAction_Icing::GetSkillAttackMotion() {
  return 64;
}

// OFFSET: 0x005A5E00
// FUNCTION: fn_03167
int CSkillAction_Thundering::GetSkillAttackMotion() {
  return 64;
}

// OFFSET: 0x005A5E10
// FUNCTION: fn_03168
bool CSkillAction_DamageWereRaptorForm::IsInForm(CGameActor* actor) {
  return actor->GetShapeShift() == 2;
}

// OFFSET: 0x005A5E30
// FUNCTION: fn_03169
bool CSkillAction_DamageWereWolfForm::IsInForm(CGameActor* actor) {
  return actor->GetShapeShift() == 1;
}

// OFFSET: 0x005A5E90
// FUNCTION: fn_03171
bool CSkillAction_Direction::IsValidDirection(unsigned int direction) {
  return direction <= 3;
}

// OFFSET: 0x005A5EA0
// FUNCTION: fn_03172
void CSkillAction_DamageWereRaptorForm::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  this->PlayFormAttackEffect(target);
}

// OFFSET: 0x005A5EB0
// FUNCTION: fn_03173
void CSkillAction_DamageWereWolfForm::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  this->PlayFormAttackEffect(target);
}

// OFFSET: 0x005A5EC0
// FUNCTION: fn_03174
void CSkillAction_Earthing::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (!target) {
    return;
  }

  if (CRagEffect* effect = target->LaunchEffect(EF_HIT1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
    effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&target->placement.position), 0, 0);
  }
}

// OFFSET: 0x005A5F30
// FUNCTION: fn_03175
void CSkillAction_Icing::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  this->SpawnIcing(target);
}

// OFFSET: 0x005A5F40
// FUNCTION: fn_03176
void CSkillAction_Thundering::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  this->PlayThunderEffect(target);
}

// OFFSET: 0x005A5F50
// FUNCTION: fn_03177
void CEfstAction_BasicAction::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    const int id = this->GetEffectId(efstId, argument4);
    if (id >= 0) {
      g_effectMgr->Spawn(actor->render.accountId, id, ZeroVector3d(), 0, -1, 0, 0);
    }
  }
}

// OFFSET: 0x005A5FB0
// FUNCTION: fn_03178
void CSkillAction_Earthing::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    source->LaunchEffect(EF_BEGINSPELL5, level / 16);
  }
}

// OFFSET: 0x005A5FE0
// FUNCTION: fn_03179
void CSkillAction_Icing::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ice_cast"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
      effect->SetLifeTime(level);
    }
    effects = g_effectMgr;
    if (CEffect* effect =
            effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId("ice_cast_bottom"), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
      effect->SetLifeTime(level);
    }
  }
}

// OFFSET: 0x005A6260
// FUNCTION: fn_03180
void CSkillAction_Thundering::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("thundering_cast", 0x93E7A3A1F587CDC5ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
      effect->SetLifeTime(level);
    }
  }
}

// OFFSET: 0x005A6470
// FUNCTION: fn_03181
void CEfstAction_AnimalForm::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  this->ResetAnimalForm(actor);
}

// OFFSET: 0x005A6480
// FUNCTION: fn_03182
void CEfstAction_BasicAction::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    const int id = this->GetEffectId(efstId, argument4);
    if (id >= 0) {
      g_effectMgr->Retire(actor->render.accountId, id);
    }
  }
}

// OFFSET: 0x005A64C0
// FUNCTION: fn_03183
void CEfstAction_AnimalForm::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  this->OnEfstBegin(efstId, value, 0, 0, actor, false);
}

// OFFSET: 0x005A64E0
// FUNCTION: fn_03184
void CEfstAction_BasicAction::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    this->OnEfstBegin(efstId, value, argument3, argument4, actor, false);
  }
}

// OFFSET: 0x005A6510
// FUNCTION: fn_03185
void CEfstAction_AnimalForm::ResetAnimalForm(CRenderObject* actor) {
  if (!actor) {
    return;
  }

  CGameActor* gameActor = static_cast<CGameActor*>(actor);
  if (g_session.m_aid == actor->render.accountId) {
    g_session.SetPlayerSkillMode(0);
  }
  gameActor->SetShapeShift(0);
  gameActor->SetSprJob(gameActor->GetShapeShiftJob());
  EffectLists* effects = g_effectMgr;
  effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("return", 0x812BE72BCD5707B7ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  gameActor->SetBodyPaletteName();
}

// OFFSET: 0x005A6740
// FUNCTION: fn_03186
void CEfstAction_AnimalForm::ApplyAnimalForm(CRenderObject* actor, int form) {
  if (actor) {
    CGameActor* gameActor = static_cast<CGameActor*>(actor);
    if (g_session.m_aid == actor->render.accountId) {
      g_session.SetPlayerSkillMode(form);
    }

    gameActor->SetShapeShift(form);
    gameActor->SetSprJob(gameActor->GetShapeShiftJob());
  }
}

// OFFSET: 0x005A6790
// FUNCTION: fn_03187
int CSkillAction_AT_ALPHA_CLAW::GetSkillAttackMotion() {
  return 76;
}

// OFFSET: 0x005A67A0
// FUNCTION: fn_03188
void CSkillAction_AT_ALPHA_CLAW::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!this->CanUse(source) || !target) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("alpha_claw", 0x1D6D75EDE7CD311FULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
}

// OFFSET: 0x005A69B0
// FUNCTION: fn_03189
int CSkillAction_AT_PULSE_OF_MADNESS::GetSkillCastMotion() {
  return 66;
}

// OFFSET: 0x005A69C0
// FUNCTION: fn_03190
int CSkillAction_AT_PULSE_OF_MADNESS::GetSkillAttackMotion() {
  return 68;
}

// OFFSET: 0x005A69D0
// FUNCTION: fn_03191
void CSkillAction_AT_PULSE_OF_MADNESS::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    source->LaunchEffect(EF_BEGINSPELL2, level / 16);
  }
}

// OFFSET: 0x005A6A00
// FUNCTION: fn_03192
void CSkillAction_AT_PULSE_OF_MADNESS::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  this->CanUse(source);

  EffectLists* effects = g_effectMgr;
  effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("pulse_of_madness", 0x2FF3C5036D070127ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
}

// OFFSET: 0x005A6C00
// FUNCTION: fn_03193
EfstActionMessage CEfstAction_PULSE_OF_MADNESS::GetEfstBeginMessage() {
  return {LookupMessage(MSI_AT_PULSE_OF_MADNESS_ON), 0xFFFF00};
}

// OFFSET: 0x005A6C30
// FUNCTION: fn_03194
EfstActionMessage CEfstAction_PULSE_OF_MADNESS::GetEfstEndMessage() {
  return {LookupMessage(MSI_AT_PULSE_OF_MADNESS_OFF), 0xFF};
}

// OFFSET: 0x005A6C60
// FUNCTION: fn_03195
int CSkillAction_AT_FRENZY_FANG::GetSkillAttackMotion() {
  return 70;
}

// OFFSET: 0x005A6C70
// FUNCTION: fn_03196
void CSkillAction_AT_FRENZY_FANG::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!this->CanUse(source)) {
    return;
  }

  if (!target) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("frenzy_fang", 0x17359BF953C367B3ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
    const float angle = ScreenAngle(
      &source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values
    );
    bool flip;
    if (angle >= 90.0f && angle <= 270.0f) {
      flip = false;
    } else {
      flip = true;
    }
    effect->SetFlipX(flip);
  }
}

// OFFSET: 0x005A6EE0
// FUNCTION: fn_03197
int CSkillAction_AT_PINION_SHOT::GetSkillCastMotion() {
  return 60;
}

// OFFSET: 0x005A6EF0
// FUNCTION: fn_03198
int CSkillAction_AT_PINION_SHOT::GetSkillAttackMotion() {
  return 78;
}

// OFFSET: 0x005A6F00
// FUNCTION: fn_03199
void CSkillAction_AT_PINION_SHOT::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    source->LaunchEffect(EF_BEGINSPELL4, level / 16);
  }
}

// OFFSET: 0x005A6F30
// FUNCTION: fn_03200
void CSkillAction_AT_PINION_SHOT::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!target) {
    return;
  }

  if (!this->CanUse(source)) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("pinion_shot", 0xC52FB5FBB94FF917ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
    const float angle = ScreenAngle(
      &source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values
    );
    effect->SetAngle(angle);
  }
}

// OFFSET: 0x005A7180
// FUNCTION: fn_03201
void CSkillAction_AT_PINION_SHOT::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  this->SpawnAttack01Effect(source, target);
}

// OFFSET: 0x005A71A0
// FUNCTION: fn_03202
int CSkillAction_AT_QUILL_SPEAR::GetSkillCastMotion() {
  return 60;
}

// OFFSET: 0x005A71B0
// FUNCTION: fn_03203
int CSkillAction_AT_QUILL_SPEAR::GetSkillAttackMotion() {
  return 79;
}

// OFFSET: 0x005A71C0
// FUNCTION: fn_03204
void CSkillAction_AT_QUILL_SPEAR::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    source->LaunchEffect(EF_BEGINSPELL4, level / 16);
  }
}

// OFFSET: 0x005A71F0
// FUNCTION: fn_03205
void CSkillAction_AT_QUILL_SPEAR::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!target || !this->CanUse(source)) {
    return;
  }

  const int effectId = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("quill_spear_3x7", 0x93E7A3A1F587CDC5ULL));
  if (CEffect* effect = g_effectMgr->Spawn(source->render.accountId, effectId, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0)) {
    const float angle = ScreenAngle(
      &source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values
    );
    effect->SetAngle(angle);
    if (CRagEffect* ragEffect = source->LaunchEffect(EF_QUILL_SPEAR_LINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
      ragEffect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&target->placement.position), 0, 0);
    }
  }
}

// OFFSET: 0x005A74A0
// FUNCTION: fn_03206
void CSkillAction_AT_QUILL_SPEAR_S::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!target || !this->CanUse(source)) {
    return;
  }

  const int effectId = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("quill_spear_5x7", 0x3FAF85D995034FD7ULL));
  if (CEffect* effect = g_effectMgr->Spawn(source->render.accountId, effectId, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0)) {
    const float angle = ScreenAngle(
      &source->placement.position.x, &target->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values
    );
    effect->SetAngle(angle);
    if (CRagEffect* ragEffect = source->LaunchEffect(EF_QUILL_SPEAR_LINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
      ragEffect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&target->placement.position), 0, 0);
    }
  }
}

// OFFSET: 0x005A7750
// FUNCTION: fn_03207
int CSkillAction_AT_NATURE_HARMONY::GetSkillCastMotion() {
  return 61;
}

// OFFSET: 0x005A7760
// FUNCTION: fn_03208
int CSkillAction_AT_NATURE_HARMONY::GetSkillAttackMotion() {
  return 64;
}

// OFFSET: 0x005A7770
// FUNCTION: fn_03209
void CSkillAction_AT_NATURE_HARMONY::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    source->LaunchEffect(EF_BEGINSPELL, level / 16);
  }
}

// OFFSET: 0x005A77A0
// FUNCTION: fn_03210
void CSkillAction_AT_NATURE_HARMONY::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("nature_harmony", 0x490FFB43A12F0DB9ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A79B0
// FUNCTION: fn_03211
EfstActionMessage CEfstAction_NATURE_HARMONY::GetEfstBeginMessage() {
  return {LookupMessage(MSI_AT_NATURE_HARMONY_ON), 0xFFFF00};
}

// OFFSET: 0x005A79E0
// FUNCTION: fn_03212
EfstActionMessage CEfstAction_NATURE_HARMONY::GetEfstEndMessage() {
  return {LookupMessage(MSI_AT_NATURE_HARMONY_OFF), 0xFF};
}

// OFFSET: 0x005A7A10
// FUNCTION: fn_03213
int CSkillAction_AT_GRAVITY_HOLE::GetSkillCastMotion() {
  return 61;
}

// OFFSET: 0x005A7A20
// FUNCTION: fn_03214
int CSkillAction_AT_GRAVITY_HOLE::GetSkillAttackMotion() {
  return 64;
}

// OFFSET: 0x005A7A30
// FUNCTION: fn_03215
void CSkillAction_AT_GRAVITY_HOLE::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    source->LaunchEffect(EF_BEGINSPELL, level / 16);
  }
}

// OFFSET: 0x005A7A60
// FUNCTION: fn_03216
void CSkillAction_AT_GRAVITY_HOLE::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  if (target) {
    if (CRagEffect* effect = target->LaunchEffect(EF_HIT1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
      effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&target->placement.position), 0, 0);
    }
  }
}

// OFFSET: 0x005A7AD0
// FUNCTION: fn_03217
void CSkillAction_AT_GRAVITY_HOLE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("gravity_hole", 0x91651D81F559F971ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("gravity_hole_bottom", 0x73D1674B61DF7B0BULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A7E70
// FUNCTION: fn_03218
int CSkillAction_AT_CHILLING_BLAST::GetSkillAttackMotion() {
  return 65;
}

// OFFSET: 0x005A7E80
// FUNCTION: fn_03219
void CSkillAction_AT_CHILLING_BLAST::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("chilling_blast", 0xD98F03A52D35636DULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("chilling_blast_bottom", 0x0F0F8B6B8F9D19D1ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A8230
// FUNCTION: fn_03220
int CSkillAction_AT_GLACIER_MONOLITH::GetSkillScopeType() {
  return 9;
}

// OFFSET: 0x005A8240
// FUNCTION: fn_03221
int CSkillAction_AT_GLACIER_MONOLITH::GetSkillAttackMotion() {
  return 65;
}

// OFFSET: 0x005A8250
// FUNCTION: fn_03222
void CSkillObjectAction_AT_GLACIER_MONOLITH::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  if (!object) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_start", 0xD3755DD95F47A909ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  effects = g_effectMgr;
  effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_start_bottom", 0x31D7C1EDA345E36DULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);

  effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_loop", 0xC7912587FFF31B71ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
    effect->SetDelay(990);
  }
  effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_loop_bottom", 0x69D345DB950F336DULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
    effect->SetDelay(990);
  }
}

// OFFSET: 0x005A8960
// FUNCTION: fn_03223
void CSkillObjectAction_AT_GLACIER_MONOLITH::OnSkillObjectRemove(CRenderObject* object) {
  if (!object) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  effects->Retire(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_loop", 0x9B17C9EFDBB39F2FULL)));
  effects = g_effectMgr;
  effects->Retire(object->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_loop_bottom", 0x2D3B15774149D5DDULL)));

  effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_end", 0x61FF87ED7BF39BE1ULL)), object->placement.position, 0, -1, 0, 0);
  effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_monolith_end_bottom", 0x7D993F650D2785FFULL)), object->placement.position, 0, -1, 0, 0);
}

// OFFSET: 0x005A8FC0
// FUNCTION: fn_03224
int CSkillAction_AT_GLACIER_NOVA::GetSkillAttackMotion() {
  return 65;
}

// OFFSET: 0x005A8FD0
// FUNCTION: fn_03225
void CSkillAction_AT_GLACIER_NOVA::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  EffectLists* effects = g_effectMgr;
  CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
  const std::string name = OBFUSCATE_KEY_TEXT("glacier_nova", 0x2D394DBD0F332733ULL);
  const int effectId = manager->EffectId(name);
  effects->Spawn(0, effectId, position, 0, -1, 0, 0);
}

// OFFSET: 0x005A91A0
// FUNCTION: fn_03226
void CSkillAction_AT_GLACIER_SHARD::OnGroundSkillCast(int level, CGameActor* source, vector3d position) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_shard_target", 0x151F77EBEBBB2147ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
      effect->SetLifeTime(level);
    }
  }
}

// OFFSET: 0x005A93B0
// FUNCTION: fn_03227
void CSkillAction_AT_GLACIER_SHARD::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_shard", 0x69FD1D9733D3CFC1ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A95C0
// FUNCTION: fn_03228
int CSkillAction_AT_GLACIER_STOMP::GetSkillAttackMotion() {
  return 65;
}

// OFFSET: 0x005A95D0
// FUNCTION: fn_03229
void CSkillAction_AT_GLACIER_STOMP::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("glacier_stomp", 0xF5657D1F3DE5CDC7ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A97E0
// FUNCTION: fn_03230
int CSkillAction_AT_ROARING_CHARGE::GetSkillAttackMotion() {
  return 65;
}

// OFFSET: 0x005A97F0
// FUNCTION: fn_03231
void CSkillAction_AT_ROARING_CHARGE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("roaring_charge", 0x8B65CD61012B5931ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("roaring_charge_bottom", 0xF7530137154D8FE5ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A9BA0
// FUNCTION: fn_03232
int CSkillAction_AT_ROARING_CHARGE_S::GetSkillAttackMotion() {
  return 65;
}

// OFFSET: 0x005A9BB0
// FUNCTION: fn_03233
void CSkillAction_AT_ROARING_CHARGE_S::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("roaring_charge_s", 0x8B3FEB5B8BD5C3C3ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("roaring_charge_s_bottom", 0x0BEB63A5C905B3A7ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005A9F50
// FUNCTION: fn_03234
void CSkillAction_AT_ROARING_PIERCER::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source) {
    return;
  }

  if (!target) {
    return;
  }

  const int effectId = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("roaring_piercer_g", 0x078333BB9725B7C9ULL));
  EffectLists* effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(source->render.accountId, effectId, ZeroVector3d(), 0, -1, 0, 0)) {
    const float angle = ScreenAngle(
      &target->placement.position.x, &source->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values
    );
    effect->SetAngle(angle);
  }
}

// OFFSET: 0x005AA180
// FUNCTION: fn_03235
void CSkillAction_AT_ROARING_PIERCER_S::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source) {
    return;
  }

  if (!target) {
    return;
  }

  const int effectId = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("roaring_piercer_y", 0x8F1B5BFD5F6175B5ULL));
  EffectLists* effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(source->render.accountId, effectId, ZeroVector3d(), 0, -1, 0, 0)) {
    const float angle = ScreenAngle(
      &target->placement.position.x, &source->placement.position.x, g_modeMgr.GetGameMode()->camera->frame.view.values
    );
    effect->SetAngle(angle);
  }
}

// OFFSET: 0x005AA3B0
// FUNCTION: fn_03236
int CSkillAction_AT_FURIOS_STORM::GetSkillAttackMotion() {
  return 65;
}

// OFFSET: 0x005AA3C0
// FUNCTION: fn_03237
void CSkillAction_AT_FURIOS_STORM::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!source) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("thundering_cast_mute", 0x5B8F49AF09390D1BULL)), ZeroVector3d(), 0, -1, 0, 0)) {
    effect->SetLifeTime(1000);
  }

  const int stormA = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_a", 0x3B915119EFD523EFULL));
  const int stormABottom = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_a_bottom", 0x474DC581D5E98357ULL));
  const int stormB = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_b", 0x3F557BE333F95F6DULL));
  const int stormBBottom = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_b_bottom", 0x0753A7E1EFA9E139ULL));

  const vector3d stormPosition = {0.0f, 0.0f, 0.0f};
  const vector3d bottomPosition = {0.0f, 0.0f, 0.0f};
  for (int delay = 0; delay < 1000; delay += 250) {
    const int roll = std::rand() % 2;
    const int variant = roll >= 0 ? roll : 0;
    if (CEffect* effect = g_effectMgr->Spawn(source->render.accountId, variant ? stormA : stormB, stormPosition, 0, -1, 0, 0)) {
      effect->SetDelay(delay);
    }
    if (CEffect* effect = g_effectMgr->Spawn(source->render.accountId, variant ? stormABottom : stormBBottom, bottomPosition, 0, -1, 0, 0)) {
      effect->SetDelay(delay);
    }
  }
}

// OFFSET: 0x005AABF0
// FUNCTION: fn_03238
void CSkillAction_AT_FURIOS_STORM::PlayThunderEffect(CGameActor* source) {
}

// OFFSET: 0x005AAC00
// FUNCTION: fn_03239
void CEfstAction_FURIOS_STORM::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    EffectLists* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("thundering_cast", 0x7FC1015DFFCF6D19ULL)));
    for (int index = 0; index < 4; ++index) {
      effects = g_effectMgr;
      effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_a", 0xCB3FBD4183DB8323ULL)));
      effects = g_effectMgr;
      effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_a_bottom", 0x7FCD77F9C7CBD14DULL)));
      effects = g_effectMgr;
      effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_b", 0xD1538513DF975701ULL)));
      effects = g_effectMgr;
      effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("furios_storm_b_bottom", 0x91E147EBBD47C39FULL)));
    }
  }
}

// OFFSET: 0x005AB5F0
// FUNCTION: fn_03240
int CSkillAction_AT_ALPHA_PHASE::GetSkillCastMotion() {
  return 66;
}

// OFFSET: 0x005AB600
// FUNCTION: fn_03241
int CSkillAction_AT_ALPHA_PHASE::GetSkillAttackMotion() {
  return 68;
}

// OFFSET: 0x005AB610
// FUNCTION: fn_03242
void CSkillAction_AT_ALPHA_PHASE::OnSkillCast(int level, CGameActor* source) {
  if (source) {
    source->LaunchEffect(EF_BEGINSPELL2, level / 16);
  }
}

// OFFSET: 0x005AB640
// FUNCTION: fn_03243
void CSkillAction_AT_ALPHA_PHASE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("alpha_phase", 0x4F1791FB1503C713ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005AB840
// FUNCTION: fn_03244
EfstActionMessage CEfstAction_ALPHA_PHASE::GetEfstBeginMessage() {
  return {LookupMessage(MSI_AT_ALPHA_PHASE_ON), 0xFFFF00};
}

// OFFSET: 0x005AB870
// FUNCTION: fn_03245
EfstActionMessage CEfstAction_ALPHA_PHASE::GetEfstEndMessage() {
  return {LookupMessage(MSI_AT_ALPHA_PHASE_OFF), 0xFF};
}

// OFFSET: 0x005AB8A0
// FUNCTION: fn_03246
int CSkillAction_AT_APEX_PHASE::GetSkillAttackMotion() {
  return 80;
}

// OFFSET: 0x005AB8B0
// FUNCTION: fn_03247
void CSkillAction_AT_APEX_PHASE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("apex_phase", 0xA1A55B4D1597EDD3ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005ABAB0
// FUNCTION: fn_03248
EfstActionMessage CEfstAction_AT_APEX_PHASE::GetEfstBeginMessage() {
  return {LookupMessage(MSI_AT_APEX_PHASE_ON), 0xFFFF00};
}

// OFFSET: 0x005ABAE0
// FUNCTION: fn_03249
EfstActionMessage CEfstAction_AT_APEX_PHASE::GetEfstEndMessage() {
  return {LookupMessage(MSI_AT_APEX_PHASE_OFF), 0xFF};
}

// OFFSET: 0x005ABB10
// FUNCTION: fn_03250
int CSkillAction_AT_FLIP_FLAP::GetSkillAttackMotion() {
  return 80;
}

// OFFSET: 0x005ABB20
// FUNCTION: fn_03251
void CSkillAction_AT_FLIP_FLAP::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("flip_flap", 0x1BF915E1F37DFDFDULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005ABD20
// FUNCTION: fn_03252
EfstActionMessage CEfstAction_FLIP_FLAP::GetEfstBeginMessage() {
  return {LookupMessage(MSI_AT_FLIP_FLAP_ON), 0xFFFF00};
}

// OFFSET: 0x005ABD50
// FUNCTION: fn_03253
EfstActionMessage CEfstAction_FLIP_FLAP::GetEfstEndMessage() {
  return {LookupMessage(MSI_AT_FLIP_FLAP_OFF), 0xFF};
}

// OFFSET: 0x005ABD80
// FUNCTION: fn_03254
bool CSkillAction_AT_AERO_SYNC::IsSupport() {
  return true;
}

// OFFSET: 0x005ABD90
// FUNCTION: fn_03255
int CSkillAction_AT_AERO_SYNC::GetSkillAttackMotion() {
  return 70;
}

// OFFSET: 0x005ABDA0
// FUNCTION: fn_03256
void CSkillAction_AT_AERO_SYNC::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (source) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("aero_sync_sync", 0x01FF9313695DD9DFULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("aero_sync_main", 0x6DED3DD1CF75AD9BULL)), source->placement.position, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("aero_sync_main_bottom", 0x49C3759B77DBD3C1ULL)), source->placement.position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005AC300
// FUNCTION: fn_03257
EfstActionMessage CEfstAction_FLIP_FLAP_TARGET::GetEfstBeginMessage() {
  return {LookupMessage(MSI_FLIP_FLAP_TAGET_ON), 0xFFFF00};
}

// OFFSET: 0x005AC330
// FUNCTION: fn_03258
EfstActionMessage CEfstAction_FLIP_FLAP_TARGET::GetEfstEndMessage() {
  return {LookupMessage(MSI_FLIP_FLAP_TAGET_OFF), 0xFF};
}

// OFFSET: 0x005AC360
// FUNCTION: fn_03259
void CEfstAction_FLIP_FLAP_TARGET::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("aero_sync_sync", 0x3F5315DFE32B4FAFULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005AC570
// FUNCTION: fn_03260
int CSkillAction_AT_SAVAGE_LUNGE::GetSkillAttackMotion() {
  return 73;
}

// OFFSET: 0x005AC970
// FUNCTION: fn_03262
int CSkillAction_AT_TEMPEST_FLAP::GetSkillCastMotion() {
  return 66;
}

// OFFSET: 0x005AC980
// FUNCTION: fn_03263
int CSkillAction_AT_TEMPEST_FLAP::GetSkillAttackMotion() {
  return 67;
}

// OFFSET: 0x005ACBA0
// FUNCTION: fn_03265
void CSkillAction_AT_TEMPEST_FLAP::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("tempest_flap", 0x17FFC98B398FAF61ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("tempest_flap_bottom", 0x9B5B959B954D9333ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005ACF40
// FUNCTION: fn_03266
int CSkillAction_AT_TERRA_HARVEST::GetSkillAttackMotion() {
  return 62;
}

// OFFSET: 0x005ACF50
// FUNCTION: fn_03267
void CSkillAction_AT_TERRA_HARVEST::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!target) {
    return;
  }

  const int roll = std::rand() % 2;
  const int variant = roll >= 0 ? roll : 0;
  const int effectId = CEZ2STREffectMgr::GetInstance()->EffectId(variant ? std::string(OBFUSCATE_KEY_TEXT("terra_harvest_red", 0xAFA5617F178B6185ULL)) : std::string(OBFUSCATE_KEY_TEXT("terra_harvest_yellow", 0x078143534999254DULL)));
  const int bottomId = CEZ2STREffectMgr::GetInstance()->EffectId(variant ? std::string(OBFUSCATE_KEY_TEXT("terra_harvest_red_bottom", 0x8741152D8FB34B4FULL)) : std::string(OBFUSCATE_KEY_TEXT("terra_harvest_yellow_bottom", 0x955D4DF94DE9BB07ULL)));
  g_effectMgr->Spawn(target->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  g_effectMgr->Spawn(target->render.accountId, bottomId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
}

// OFFSET: 0x005AD630
// FUNCTION: fn_03268
void CSkillAction_AT_TERRA_WAVE::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  {
    EffectLists* effects = g_effectMgr;
    CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
    const std::string name = OBFUSCATE_KEY_TEXT("terra_wave", 0xC399B7091589B50BULL);
    const int effectId = manager->EffectId(name);
    effects->Spawn(0, effectId, position, 0, -1, 0, 0);
  }
  {
    EffectLists* effects = g_effectMgr;
    CEZ2STREffectMgr* manager = CEZ2STREffectMgr::GetInstance();
    const std::string name = OBFUSCATE_KEY_TEXT("terra_wave_bottom", 0xB739073FE921AD6FULL);
    const int effectId = manager->EffectId(name);
    effects->Spawn(0, effectId, position, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005AD970
// FUNCTION: fn_03269
int CSkillAction_AT_SOLID_STOMP::GetSkillAttackMotion() {
  return 63;
}

// OFFSET: 0x005AD980
// FUNCTION: fn_03270
void CSkillAction_AT_SOLID_STOMP::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (target) {
    EffectLists* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("solid_stomp", 0xFF7D83CB791339D9ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("solid_stomp_bottom", 0xED5143E7C1B39315ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005ADD10
// FUNCTION: fn_03271
EfstActionMessage CEfstAction_SOLID_STOMP::GetEfstBeginMessage() {
  return {LookupMessage(MSI_AT_SOLID_STOMP_ON), 0xFFFF00};
}

// OFFSET: 0x005ADD40
// FUNCTION: fn_03272
EfstActionMessage CEfstAction_SOLID_STOMP::GetEfstEndMessage() {
  return {LookupMessage(MSI_AT_SOLID_STOMP_OFF), 0xFF};
}

// OFFSET: 0x005ADD70
// FUNCTION: fn_03273
int CSkillAction_AT_ZEPHYR_LINK::GetSkillAttackMotion() {
  return 0;
}

// OFFSET: 0x005ADD80
// FUNCTION: fn_03274
void CEfstAction_ZEPHYR_LINK::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    this->OnEfstEnd(efstId, value, argument3, argument4, actor);
    EffectLists* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("zephyr_link", 0x393D916561BDC391ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("zephyr_link_bottom", 0x31956551B311FD95ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
  }
}

// OFFSET: 0x005AE130
// FUNCTION: fn_03275
void CEfstAction_ZEPHYR_LINK::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    EffectLists* effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("zephyr_link", 0x2F2701A7E56D3D89ULL)));
    effects = g_effectMgr;
    effects->Retire(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("zephyr_link_bottom", 0x6B3301E1A3079125ULL)));
  }
}

// OFFSET: 0x005AE460
// FUNCTION: fn_03276
void CEfstAction_ZEPHYR_LINK::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    this->OnEfstBegin(efstId, value, 0, 0, actor, false);
  }
}

// OFFSET: 0x005AE480
// FUNCTION: fn_03277
void CEfstAction_INSANE::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    this->OnEfstEnd(efstId, value, argument3, argument4, actor);
    EffectLists* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("efst_insane_01", 0x71B7691737C5A1AFULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("efst_insane_bottom_01", 0xC39FB559A17D3963ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    static_cast<CPc*>(actor)->outlineColor = static_cast<int>(0xFFFFF200);
  }
}

// OFFSET: 0x005AE840
// FUNCTION: fn_03278
void CEfstAction_INSANE::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    static_cast<CPc*>(actor)->outlineColor = 0;
  }
}

// OFFSET: 0x005AE860
// FUNCTION: fn_03279
void CEfstAction_INSANE::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  if (actor) {
    this->OnEfstBegin(efstId, value, 0, 0, actor, false);
  }
}

// OFFSET: 0x005AE880
// FUNCTION: fn_03280
void CEfstAction_INSANE2::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    this->OnEfstEnd(efstId, value, argument3, argument4, actor);
    EffectLists* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("efst_insane_02", 0x45E3F103CBB5F157ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("efst_insane_bottom_02", 0x07112F85A39F4FABULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    static_cast<CPc*>(actor)->outlineColor = static_cast<int>(0xFFFF7F27);
  }
}

// OFFSET: 0x005AEC40
// FUNCTION: fn_03281
void CEfstAction_INSANE3::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  if (actor) {
    this->OnEfstEnd(efstId, value, argument3, argument4, actor);
    EffectLists* effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("efst_insane_03", 0x2D33791F67AD47DFULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effects = g_effectMgr;
    effects->Spawn(actor->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("efst_insane_bottom_03", 0x936F3D2FFDFD87F5ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    static_cast<CPc*>(actor)->outlineColor = static_cast<int>(0xFFED1C24);
  }
}

// OFFSET: 0x005AF030
// FUNCTION: fn_03285
bool CSkillAction::KeepSkillAttackMotion(int argument) {
  return false;
}

// OFFSET: 0x005A5E50
// FUNCTION: fn_03170
bool CSkillAction_AnimalForm::CanUse(CGameActor* actor) {
  return actor && actor->HasShapeShift() && this->IsInForm(actor);
}

// OFFSET: 0x005AC580
// FUNCTION: fn_03261
void CSkillAction_AT_SAVAGE_LUNGE::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!target || !this->CanUse(source)) {
    return;
  }

  if (CRagEffect* effect = source->LaunchEffect(EF_CRUEL_BITE_LINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
    effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&target->placement.position), 0, 0);
  }
  EffectLists* effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("savage_lunge", 0xE50B2935073DD3E9ULL)), target->placement.position, 0, -1, 0, 0);
  effects = g_effectMgr;
  effects->Spawn(0, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("savage_lunge_bottom", 0x7D750DADBDE9C3F1ULL)), target->placement.position, 0, -1, 0, 0);
}

// OFFSET: 0x005AC990
// FUNCTION: fn_03264
void CSkillAction_AT_TEMPEST_FLAP::OnSkillCast(int level, CGameActor* source) {
  if (this->CanUse(source)) {
        EffectLists* effects = g_effectMgr;
        if (CEffect* effect = effects->Spawn(source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("tempest_flap_cast", 0x33832D4D3FDFBDBFULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0)) {
      effect->SetLifeTime(level);
    }
  }
}

// OFFSET: 0x005AF000
// FUNCTION: fn_03282
bool CSkillAction::IsSupport() {
  return false;
}

// OFFSET: 0x005AF010
// FUNCTION: fn_03283
int CSkillAction::GetSkillCastMotion() {
  return 8;
}

// OFFSET: 0x005AF020
// FUNCTION: fn_03284
int CSkillAction::GetSkillAttackMotion() {
  return 7;
}

// OFFSET: 0x005AF040
// FUNCTION: fn_03286
bool CSkillAction::IsSkillWithoutMotion() {
  return false;
}

// OFFSET: 0x005AF050
// FUNCTION: fn_03287
bool CSkillAction::KeepSkillAttackSpeed() {
  return false;
}

// OFFSET: 0x005AF060
// FUNCTION: fn_03288
bool CSkillAction::SuppressSupportSkillArrow() {
  return false;
}

// OFFSET: 0x005AF070
// FUNCTION: fn_03289
bool CSkillAction::SuppressAttackSkillArrow() {
  return false;
}

// OFFSET: 0x005AF080
// FUNCTION: fn_03290
void CSkillAction::OnSkillCast(int level, CGameActor* source) {
}

// OFFSET: 0x005AF090
// FUNCTION: fn_03291
void CSkillAction::OnTargetSkillCast(CGameActor* source, CGameActor* target, int delay) {
}

// OFFSET: 0x005AF0A0
// FUNCTION: fn_03292
void CSkillAction::OnGroundSkillCast(int level, CGameActor* source, vector3d position) {
}

// OFFSET: 0x005AF0B0
// FUNCTION: fn_03293
void CSkillAction::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
}

// OFFSET: 0x005AF0C0
// FUNCTION: fn_03294
void CSkillAction::OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
}

// OFFSET: 0x005AF0D0
// FUNCTION: fn_03295
bool CSkillAction::UseGroundSkillLastFrame() {
  return false;
}

// OFFSET: 0x005AF0E0
// FUNCTION: fn_03296
int CSkillAction::GetSkillScopeType() {
  return 0;
}

// OFFSET: 0x005AF0F0
// FUNCTION: fn_03297
void CSkillAction::OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
}

// OFFSET: 0x005AF100
// FUNCTION: fn_03298
void CSkillAction::OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
}

// OFFSET: 0x005AF110
// FUNCTION: fn_03299
void CEfstAction::OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
}

// OFFSET: 0x005AF120
// FUNCTION: fn_03300
void CEfstAction::OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
}

// OFFSET: 0x005AF130
// FUNCTION: fn_03301
void CEfstAction::OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
}

// OFFSET: 0x005AF140
// FUNCTION: fn_03302
EfstActionMessage CEfstAction::GetEfstBeginMessage() {
  return {nullptr, 0xFFFF00};
}

// OFFSET: 0x005AF160
// FUNCTION: fn_03303
EfstActionMessage CEfstAction::GetEfstEndMessage() {
  return {nullptr, 0xFF};
}

// OFFSET: 0x005AF180
// FUNCTION: fn_03304
void CSkillObjectAction::OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
}

// OFFSET: 0x005AF190
// FUNCTION: fn_03305
void CSkillObjectAction::OnSkillObjectRemove(CRenderObject* object) {
}

// OFFSET: 0x005AF4E0
// FUNCTION: fn_03326
int CSkillAction_AT_PRIMAL_CLAW::GetSkillAttackMotion() {
  return 72;
}

// OFFSET: 0x005AF4F0
// FUNCTION: fn_03327
void CSkillAction_AT_PRIMAL_CLAW::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!this->CanUse(source) || !target) {
    return;
  }

    EffectLists* effects = g_effectMgr;
    effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("primal_claw", 0x812BE72BCD5707B7ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
}

// OFFSET: 0x005AF700
// FUNCTION: fn_03328
int CSkillAction_AT_FERAL_CLAW::GetSkillAttackMotion() {
  return 71;
}

// OFFSET: 0x005AF710
// FUNCTION: fn_03329
void CSkillAction_AT_FERAL_CLAW::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!this->CanUse(source) || !target) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  effects->Spawn(target->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("feral_claw", 0x3375B1C7DBB5FD55ULL)), vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
}

// GLOBAL: gl_25058
const float g_featherOffsets[3] = {0.0f, 0.1f, -0.1f};

// OFFSET: 0x005A4760
// FUNCTION: fn_03152
void CSkillAction_DamageWereRaptorForm::SpawnAttack00Effect(CGameActor* source, CGameActor* target) {
  if (source && target) {
    const std::string effectName = OBFUSCATE_KEY_TEXT("attack_00", 0x2FF3C5036D070127ULL);
    this->SpawnDirectionalEffect(source, target, effectName);
  }
}

// OFFSET: 0x005A4930
// FUNCTION: fn_03153
void CSkillAction_DamageWereRaptorForm::SpawnAttack01Effect(CGameActor* source, CGameActor* target) {
  if (source && target) {
    const std::string effectName = OBFUSCATE_KEY_TEXT("attack_01", 0x17359BF953C367B3ULL);
    this->SpawnDirectionalEffect(source, target, effectName);
  }
}

// OFFSET: 0x005A4B00
// FUNCTION: fn_03154
void CSkillAction_DamageWereRaptorForm::SpawnAttack02Effect(CGameActor* source, CGameActor* target) {
  if (!target || !source) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  const vector3d& targetPosition = target->placement.position;
  const vector3d& sourcePosition = source->placement.position;
  const float angle = ScreenAngle(
    &sourcePosition.x, &targetPosition.x, mode->camera->frame.view.values
  );
  const int direction = this->GetDirection(angle);
  if (!this->IsValidDirection(direction)) {
    return;
  }

  const int effectId = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_TEXT("attack_02", 0xC52FB5FBB94FF917ULL));
  const bool flipped = direction == 1 || direction == 2;

  const float deltaX = targetPosition.x - sourcePosition.x;
  const float deltaY = targetPosition.y - sourcePosition.y;
  const float deltaZ = targetPosition.z - sourcePosition.z;
  const float inverseLength = 1.0f / SquareRoot(deltaY * deltaY + deltaX * deltaX + deltaZ * deltaZ);
  vector3d forward = {deltaX * inverseLength * 35.0f, deltaY * inverseLength * 35.0f, deltaZ * inverseLength * 35.0f};

  vector3d right = {forward.y * 0.0f - forward.z, forward.z * 0.0f - forward.x * 0.0f, forward.x - forward.y * 0.0f};
  right *= 1.0f / SquareRoot(right.y * right.y + right.x * right.x + right.z * right.z);
  right *= 7.5f;

  int row = 0;
  int count = 1;
  for (int alpha = 150; alpha < 525; alpha += 125) {
    const float advance = static_cast<float>(row + 1) / 3.0f;
    const float shift = static_cast<float>(row);
    const float baseX = (forward.x * advance + sourcePosition.x) - right.x * shift;
    const float baseY = (forward.y * advance + sourcePosition.y) - right.y * shift;
    const float baseZ = (forward.z * advance + sourcePosition.z) - right.z * shift;

    for (int column = 0; column < count; ++column) {
      const int skip = std::rand() % 2;
      if ((skip >= 0 ? skip : 0) != 0) {
        continue;
      }

      const int pick = std::rand() % 3;
      const vector3d ahead = forward * g_featherOffsets[pick >= 0 ? pick : 0];
      const float step = static_cast<float>(column);
      const vector3d position = {right.x * step + baseX + ahead.x, right.y * step + baseY + ahead.y, right.z * step + baseZ + ahead.z};
      int jitter = std::rand() % 101;
      if (jitter < 0) {
        jitter = 0;
      }
      const int fade = jitter + alpha;
      int scale = std::rand() % 11;
      if (scale < 7) {
        scale = 7;
      }
      EffectLists* effects = g_effectMgr;
      if (CEffect* effect = effects->Spawn(0, effectId, position, 0, -1, 0, 0)) {
        effect->SetFlipX(flipped);
        effect->SetDelay(fade);
        effect->SetScale(static_cast<float>(scale) * 0.1f);
      }
    }

    count += 2;
    ++row;
  }
}

// OFFSET: 0x0040CBD0
// FUNCTION: fn_47714
// GLOBAL: gl_25618
static EfstActionRegistrar s_efstActionAlphaPhase{EFST_ALPHA_PHASE, NewAction<CEfstAction_ALPHA_PHASE, CEfstAction>};
// OFFSET: 0x0040CC50
// FUNCTION: fn_47715
// GLOBAL: gl_25619
static EfstActionRegistrar s_efstActionAtApexPhase{EFST_APEX_PHASE, NewAction<CEfstAction_AT_APEX_PHASE, CEfstAction>};
// OFFSET: 0x0040CCD0
// FUNCTION: fn_47716
// GLOBAL: gl_25620
static EfstActionRegistrar s_efstActionFlipFlap{EFST_FLIP_FLAP, NewAction<CEfstAction_FLIP_FLAP, CEfstAction>};
// OFFSET: 0x0040CD50
// FUNCTION: fn_47717
// GLOBAL: gl_25621
static EfstActionRegistrar s_efstActionFlipFlapTarget{EFST_FLIP_FLAP_TARGET, NewAction<CEfstAction_FLIP_FLAP_TARGET, CEfstAction>};
// OFFSET: 0x0040CDD0
// FUNCTION: fn_47718
// GLOBAL: gl_25622
static EfstActionRegistrar s_efstActionFuriosStorm{EFST_TASK_FURIOS_STORM, NewAction<CEfstAction_FURIOS_STORM, CEfstAction>};
// OFFSET: 0x0040CE50
// FUNCTION: fn_47719
// GLOBAL: gl_25623
static EfstActionRegistrar s_efstActionInsane2{EFST_INSANE2, NewAction<CEfstAction_INSANE2, CEfstAction>};
// OFFSET: 0x0040CED0
// FUNCTION: fn_47720
// GLOBAL: gl_25624
static EfstActionRegistrar s_efstActionInsane3{EFST_INSANE3, NewAction<CEfstAction_INSANE3, CEfstAction>};
// OFFSET: 0x0040CF50
// FUNCTION: fn_47721
// GLOBAL: gl_25625
static EfstActionRegistrar s_efstActionInsane{EFST_INSANE, NewAction<CEfstAction_INSANE, CEfstAction>};
// OFFSET: 0x0040CFD0
// FUNCTION: fn_47722
// GLOBAL: gl_25626
static EfstActionRegistrar s_efstActionNatureHarmony{EFST_NATURE_HARMONY, NewAction<CEfstAction_NATURE_HARMONY, CEfstAction>};
// OFFSET: 0x0040D050
// FUNCTION: fn_47723
// GLOBAL: gl_25627
static EfstActionRegistrar s_efstActionPulseOfMadness{EFST_PULSE_OF_MADNESS, NewAction<CEfstAction_PULSE_OF_MADNESS, CEfstAction>};
// OFFSET: 0x0040D0D0
// FUNCTION: fn_47724
// GLOBAL: gl_25628
static EfstActionRegistrar s_efstActionSolidStomp{EFST_SOLID_STOMP, NewAction<CEfstAction_SOLID_STOMP, CEfstAction>};
// OFFSET: 0x0040D150
// FUNCTION: fn_47725
// GLOBAL: gl_25629
static EfstActionRegistrar s_efstActionZephyrLink{EFST_ZEPHYR_LINK, NewAction<CEfstAction_ZEPHYR_LINK, CEfstAction>};

struct SkillObjectActionRegistration {
  // INLINED
  __forceinline SkillObjectActionRegistration(int skillId, std::function<CSkillObjectAction*()> factory) {
    CSkillActionMgr::GetInstance()->RegisterSkillObjectAction(skillId, factory);
  }
};

// OFFSET: 0x005B06D0
// FUNCTION: fn_45576
template <>
CSkillObjectAction* NewAction<CSkillObjectAction_AT_GLACIER_MONOLITH, CSkillObjectAction>() {
    return new CSkillObjectAction_AT_GLACIER_MONOLITH;
}

// OFFSET: 0x0040D1D0
// FUNCTION: fn_45560
static SkillObjectActionRegistration s_skillObjectActionRegistered314(314, NewAction<CSkillObjectAction_AT_GLACIER_MONOLITH, CSkillObjectAction>);

// OFFSET: 0x0040D2A0
// FUNCTION: fn_47726
// GLOBAL: gl_25630
static SkillActionRegistrar s_skillActionAtAeroSync{AT_AERO_SYNC, NewAction<CSkillAction_AT_AERO_SYNC, CSkillAction>};
// OFFSET: 0x0040D320
// FUNCTION: fn_47727
// GLOBAL: gl_25631
static SkillActionRegistrar s_skillActionAtAlphaClaw{AT_ALPHA_CLAW, NewAction<CSkillAction_AT_ALPHA_CLAW, CSkillAction>};
// OFFSET: 0x0040D3A0
// FUNCTION: fn_47728
// GLOBAL: gl_25632
static SkillActionRegistrar s_skillActionAtAlphaPhase{AT_ALPHA_PHASE, NewAction<CSkillAction_AT_ALPHA_PHASE, CSkillAction>};
// OFFSET: 0x0040D420
// FUNCTION: fn_47729
// GLOBAL: gl_25633
static SkillActionRegistrar s_skillActionAtApexPhase{AT_APEX_PHASE, NewAction<CSkillAction_AT_APEX_PHASE, CSkillAction>};
// OFFSET: 0x0040D4A0
// FUNCTION: fn_47730
// GLOBAL: gl_25634
static SkillActionRegistrar s_skillActionAtChillingBlast{AT_CHILLING_BLAST, NewAction<CSkillAction_AT_CHILLING_BLAST, CSkillAction>};
// OFFSET: 0x0040D520
// FUNCTION: fn_47731
// GLOBAL: gl_25635
static SkillActionRegistrar s_skillActionAtFeralClaw{AT_FERAL_CLAW, NewAction<CSkillAction_AT_FERAL_CLAW, CSkillAction>};
// OFFSET: 0x0040D5A0
// FUNCTION: fn_47732
// GLOBAL: gl_25636
static SkillActionRegistrar s_skillActionAtFlipFlap{AT_FLIP_FLAP, NewAction<CSkillAction_AT_FLIP_FLAP, CSkillAction>};
// OFFSET: 0x0040D620
// FUNCTION: fn_47733
// GLOBAL: gl_25637
static SkillActionRegistrar s_skillActionAtFrenzyFang{AT_FRENZY_FANG, NewAction<CSkillAction_AT_FRENZY_FANG, CSkillAction>};
// OFFSET: 0x0040D6A0
// FUNCTION: fn_47734
// GLOBAL: gl_25638
static SkillActionRegistrar s_skillActionAtFuriosStorm{AT_FURIOS_STORM, NewAction<CSkillAction_AT_FURIOS_STORM, CSkillAction>};
// OFFSET: 0x0040D720
// FUNCTION: fn_47735
// GLOBAL: gl_25639
static SkillActionRegistrar s_skillActionAtGlacierMonolith{AT_GLACIER_MONOLITH, NewAction<CSkillAction_AT_GLACIER_MONOLITH, CSkillAction>};
// OFFSET: 0x0040D7A0
// FUNCTION: fn_47736
// GLOBAL: gl_25640
static SkillActionRegistrar s_skillActionAtGlacierNova{AT_GLACIER_NOVA, NewAction<CSkillAction_AT_GLACIER_NOVA, CSkillAction>};
// OFFSET: 0x0040D820
// FUNCTION: fn_47737
// GLOBAL: gl_25641
static SkillActionRegistrar s_skillActionAtGlacierShard{AT_GLACIER_SHARD, NewAction<CSkillAction_AT_GLACIER_SHARD, CSkillAction>};
// OFFSET: 0x0040D8A0
// FUNCTION: fn_47738
// GLOBAL: gl_25642
static SkillActionRegistrar s_skillActionAtGlacierStomp{AT_GLACIER_STOMP, NewAction<CSkillAction_AT_GLACIER_STOMP, CSkillAction>};
// OFFSET: 0x0040D920
// FUNCTION: fn_47739
// GLOBAL: gl_25643
static SkillActionRegistrar s_skillActionAtGravityHole{AT_GRAVITY_HOLE, NewAction<CSkillAction_AT_GRAVITY_HOLE, CSkillAction>};
// OFFSET: 0x0040D9A0
// FUNCTION: fn_47740
// GLOBAL: gl_25644
static SkillActionRegistrar s_skillActionAtNatureHarmony{AT_NATURE_HARMONY, NewAction<CSkillAction_AT_NATURE_HARMONY, CSkillAction>};
// OFFSET: 0x0040DA20
// FUNCTION: fn_47741
// GLOBAL: gl_25645
static SkillActionRegistrar s_skillActionAtPinionShot{AT_PINION_SHOT, NewAction<CSkillAction_AT_PINION_SHOT, CSkillAction>};
// OFFSET: 0x0040DAA0
// FUNCTION: fn_47742
// GLOBAL: gl_25646
static SkillActionRegistrar s_skillActionAtPrimalClaw{AT_PRIMAL_CLAW, NewAction<CSkillAction_AT_PRIMAL_CLAW, CSkillAction>};
// OFFSET: 0x0040DB20
// FUNCTION: fn_47743
// GLOBAL: gl_25647
static SkillActionRegistrar s_skillActionAtPulseOfMadness{AT_PULSE_OF_MADNESS, NewAction<CSkillAction_AT_PULSE_OF_MADNESS, CSkillAction>};
// OFFSET: 0x0040DBA0
// FUNCTION: fn_47744
// GLOBAL: gl_25648
static SkillActionRegistrar s_skillActionAtQuillSpear{AT_QUILL_SPEAR, NewAction<CSkillAction_AT_QUILL_SPEAR, CSkillAction>};
// OFFSET: 0x0040DC20
// FUNCTION: fn_47745
// GLOBAL: gl_25649
static SkillActionRegistrar s_skillActionAtQuillSpearS{AT_QUILL_SPEAR_S, NewAction<CSkillAction_AT_QUILL_SPEAR_S, CSkillAction>};
// OFFSET: 0x0040DCA0
// FUNCTION: fn_47746
// GLOBAL: gl_25650
static SkillActionRegistrar s_skillActionAtRoaringCharge{AT_ROARING_CHARGE, NewAction<CSkillAction_AT_ROARING_CHARGE, CSkillAction>};
// OFFSET: 0x0040DD20
// FUNCTION: fn_47747
// GLOBAL: gl_25651
static SkillActionRegistrar s_skillActionAtRoaringChargeS{AT_ROARING_CHARGE_S, NewAction<CSkillAction_AT_ROARING_CHARGE_S, CSkillAction>};
// OFFSET: 0x0040DDA0
// FUNCTION: fn_47748
// GLOBAL: gl_25652
static SkillActionRegistrar s_skillActionAtRoaringPiercer{AT_ROARING_PIERCER, NewAction<CSkillAction_AT_ROARING_PIERCER, CSkillAction>};
// OFFSET: 0x0040DE20
// FUNCTION: fn_47749
// GLOBAL: gl_25653
static SkillActionRegistrar s_skillActionAtRoaringPiercerS{AT_ROARING_PIERCER_S, NewAction<CSkillAction_AT_ROARING_PIERCER_S, CSkillAction>};
// OFFSET: 0x0040DEA0
// FUNCTION: fn_47750
// GLOBAL: gl_25654
static SkillActionRegistrar s_skillActionAtSavageLunge{AT_SAVAGE_LUNGE, NewAction<CSkillAction_AT_SAVAGE_LUNGE, CSkillAction>};
// OFFSET: 0x0040DF20
// FUNCTION: fn_47751
// GLOBAL: gl_25655
static SkillActionRegistrar s_skillActionAtSolidStomp{AT_SOLID_STOMP, NewAction<CSkillAction_AT_SOLID_STOMP, CSkillAction>};
// OFFSET: 0x0040DFA0
// FUNCTION: fn_47752
// GLOBAL: gl_25656
static SkillActionRegistrar s_skillActionAtTempestFlap{AT_TEMPEST_FLAP, NewAction<CSkillAction_AT_TEMPEST_FLAP, CSkillAction>};
// OFFSET: 0x0040E020
// FUNCTION: fn_47753
// GLOBAL: gl_25657
static SkillActionRegistrar s_skillActionAtTerraHarvest{AT_TERRA_HARVEST, NewAction<CSkillAction_AT_TERRA_HARVEST, CSkillAction>};
// OFFSET: 0x0040E0A0
// FUNCTION: fn_47754
// GLOBAL: gl_25658
static SkillActionRegistrar s_skillActionAtTerraWave{AT_TERRA_WAVE, NewAction<CSkillAction_AT_TERRA_WAVE, CSkillAction>};
// OFFSET: 0x0040E120
// FUNCTION: fn_47755
// GLOBAL: gl_25659
static SkillActionRegistrar s_skillActionAtZephyrLink{AT_ZEPHYR_LINK, NewAction<CSkillAction_AT_ZEPHYR_LINK, CSkillAction>};
