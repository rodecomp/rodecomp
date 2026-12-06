#ifndef RAGNAROK_SOURCE_CONTENTS_SKILLS_SKILLINFO_H
#define RAGNAROK_SOURCE_CONTENTS_SKILLS_SKILLINFO_H

#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <new>
#include <utility>
#include <vector>

enum SkillElementSelection : int {
  SKILL_ELEMENT_WATER = 1,
  SKILL_ELEMENT_WIND = 2,
  SKILL_ELEMENT_EARTH = 3,
  SKILL_ELEMENT_FIRE = 4,
  SKILL_ELEMENT_DARKNESS = 5,
  SKILL_ELEMENT_HOLY = 6,
  SKILL_ELEMENT_RESET = 7,
};

class CGameActor;
class CRenderObject;
class LuaScript;
struct NormalItemSlot;

struct EfstActionMessage {
  /* 0000 */ const char* text;
  /* 0004 */ std::uint32_t color;
};

class CSkillAction {
public:
  virtual bool IsSupport() {
    return false;
  }
  virtual int GetSkillCastMotion() {
    return 8;
  }
  virtual int GetSkillAttackMotion() {
    return 7;
  }
  virtual bool KeepSkillAttackMotion(int argument) {
    return false;
  }
  virtual bool IsSkillWithoutMotion() {
    return false;
  }
  virtual bool KeepSkillAttackSpeed() {
    return false;
  }
  virtual bool SuppressSupportSkillArrow() {
    return false;
  }
  virtual bool SuppressAttackSkillArrow() {
    return false;
  }
  virtual void OnSkillCast(int level, CGameActor* source) {
  }
  // INLINED
  virtual void OnTargetSkillCast(CGameActor* source, CGameActor* target, int delay) {
  }
  // INLINED
  virtual void OnGroundSkillCast(int level, CGameActor* source, vector3d position) {
  }
  virtual void OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  }
  virtual void OnGroundSkillEffect(vector3d position, int argument2, int argument3) {
  }
  virtual bool UseGroundSkillLastFrame() {
    return false;
  }
  virtual int GetSkillScopeType() {
    return 0;
  }
  // INLINED
  virtual void OnSkillHit(CGameActor* source, CGameActor* target, CRenderObject* targetSkill) {
  }
  // INLINED
  virtual void OnSkillDamage(CGameActor* source, CGameActor* target, int hitIndex) {
  }
};

class CEfstAction {
public:
  virtual void OnEfstBegin(int efstId, int value, int argument3, int argument4, CRenderObject* actor, bool argument6) {
  }
  virtual void OnEfstEnd(int efstId, int argument2, int argument3, int argument4, CRenderObject* actor) {
  }
  virtual void OnEfstUpdate(int efstId, int value, int argument3, int argument4, CRenderObject* actor) {
  }
  virtual EfstActionMessage GetEfstBeginMessage();
  virtual EfstActionMessage GetEfstEndMessage();
};

class CSkillObjectAction {
public:
  virtual void OnSkillObjectCreate(int argument, CRenderObject* object, CGameActor* source) {
  }
  virtual void OnSkillObjectRemove(CRenderObject* object) {
  }
};

struct EfstActionRegistrar {
  EfstActionRegistrar(int efstId, std::function<CEfstAction*()> factory);
};

struct SkillActionRegistrar {
  SkillActionRegistrar(int skillId, std::function<CSkillAction*()> factory);
};

class CSkillObjectActionRegistration {
public:
  CSkillObjectActionRegistration(int skillId, std::function<CSkillObjectAction*()> factory);
};

// OFFSET: 0x005B0190
// FUNCTION: fn_47756
// OFFSET: 0x005B01B0
// FUNCTION: fn_47757
// OFFSET: 0x005B01D0
// FUNCTION: fn_47758
// OFFSET: 0x005B01F0
// FUNCTION: fn_47759
// OFFSET: 0x005B0210
// FUNCTION: fn_47760
// OFFSET: 0x005B0230
// FUNCTION: fn_47761
// OFFSET: 0x005B0250
// FUNCTION: fn_47762
// OFFSET: 0x005B0270
// FUNCTION: fn_47763
// OFFSET: 0x007A6F00
// FUNCTION: fn_47710
// OFFSET: 0x007A6F20
// FUNCTION: fn_47711
// OFFSET: 0x007A6F40
// FUNCTION: fn_47712
// OFFSET: 0x007A6F60
// FUNCTION: fn_47713
template <class Action, class Base>
Base* NewAction() {
  return new Action;
}

struct SkillInfoEntry {
  // INLINED
  SkillInfoEntry& operator=(const SkillInfoEntry& other) {
    this->skillId = other.skillId;
    this->requiredLevel = other.requiredLevel;
    return *this;
  }

  /* 0000 */ std::uint32_t skillId;
  /* 0004 */ std::uint32_t requiredLevel;
};

class CSkillInfo {
public:
  CSkillInfo();
  explicit CSkillInfo(int unused);
  CSkillInfo(const CSkillInfo& other);
  // OFFSET: 0x009149F0
  // FUNCTION: fn_12543
  CSkillInfo& operator=(const CSkillInfo& other) = default;

  virtual ~CSkillInfo();
  __declspec(noinline) static bool IsValid(const CSkillInfo& skill);
  // INLINED
  bool IsValid() const {
    return CSkillInfo::IsValid(*this);
  }
  bool MatchesShortcut(const NormalItemSlot* slot) const;
  int UseApAmount(int skillLevel) const;
  // INLINED
  __declspec(noinline) int UseApAmount(LuaScript&, int skillLevel) const {
    return this->UseApAmount(skillLevel);
  }
  int UseSpAmount(int skillLevel) const;
  // INLINED
  __declspec(noinline) int UseSpAmount(LuaScript&, int skillLevel) const {
    return this->UseSpAmount(skillLevel);
  }
  const char* DisplayName() const;
  const char* IdName() const;
  // INLINED
  __declspec(noinline) const char* IdName(LuaScript&) const {
    return this->IdName();
  }
  static const char* DisplayName(int skillId);
  // INLINED
  __declspec(noinline) static const char* DisplayName(LuaScript&, int skillId) {
    return CSkillInfo::DisplayName(skillId);
  }
  static const char* IdName(int skillId);
  // INLINED
  __declspec(noinline) static const char* IdName(LuaScript&, int skillId) {
    return CSkillInfo::IdName(skillId);
  }
  static bool UsesLevel(int skillId);
  // INLINED
  __declspec(noinline) static bool UsesLevel(LuaScript&, int skillId) {
    return CSkillInfo::UsesLevel(skillId);
  }

  /* 0004 */ std::int32_t available;
  /* 0008 */ std::int32_t id;
  /* 000C */ std::uint32_t type;
  /* 0010 */ std::int32_t level;
  /* 0014 */ std::uint32_t spCost;
  /* 0018 */ std::uint32_t upgradable;
  /* 001C */ std::uint32_t range;
  /* 0020 */ const char* name;
  /* 0024 */ std::uint32_t treePosition;
  /* 0028 */ std::uint32_t maxLevel;
  /* 002C */ std::uint32_t canPlanLevel;
  /* 0030 */ std::int16_t learnedLevel;
  /* 0034 */ std::uint32_t apCost;
  /* 0038 */ std::vector<SkillInfoEntry> entries;
};

// VTABLE: vt_00159
class CSkillActionMgr {
public:
  /* 0004 */ std::map<int, std::function<CSkillAction*()>> m_skillActions;
  /* 000C */ std::map<int, std::function<CEfstAction*()>> m_efstActions;
  /* 0014 */ std::map<int, std::function<CSkillObjectAction*()>> m_skillObjectActions;

  // INLINED
  __forceinline CSkillActionMgr() = default;
  virtual ~CSkillActionMgr();

  static CSkillActionMgr* GetInstance();

  __declspec(noinline) bool IsSupportAction(int skillId);
  std::pair<bool, int> GetSkillCastMotion(int skillId);
  std::pair<bool, int> GetSkillAttackMotion(int skillId);
  int GetSkillScopeType(int skillId);
  bool KeepSkillAttackMotion(int skillId, int skillMessageType);
  bool IsSkillWithoutMotion(int skillId);
  EfstActionMessage GetEfstBeginMessage(int efstId);
  EfstActionMessage GetEfstEndMessage(int efstId);
  bool HasEfstAction(int efstId);
  bool SuppressAttackSkillArrow(int skillId);
  bool SuppressSupportSkillArrow(int skillId);
  bool UseGroundSkillLastFrame(int skillId);
  bool KeepSkillAttackSpeed(int skillId);
  bool OnSkillDamage(int skillId, CGameActor* source, CGameActor* target, int hitIndex);
  bool OnEfstBegin(int efstId, int value1, int value2, int value3, CRenderObject* actor, bool flag);
  bool OnSkillCast(int skillId, int level, CGameActor* source);
  bool OnTargetSkillCast(int skillId, CGameActor* source, CGameActor* target, int delay);
  bool OnGroundSkillCast(int skillId, int castDelay, CGameActor* target, short column, short row);
  bool OnEfstEnd(int efstId, int value1, int value2, int value3, CRenderObject* actor);
  bool OnGroundSkillEffect(int skillId, int column, int row, int level, int actor);
  bool OnSkillHit(int skillId, CGameActor* source, CGameActor* target, CRenderObject* targetSkill);
  bool OnEfstUpdate(int efstId, int value, int statusValue2, int statusValue3, CRenderObject* actor);
  bool OnSkillObjectRemove(int skillId, CRenderObject* object);
  bool OnSkillObjectCreate(int skillId, int level, CRenderObject* object, CGameActor* source);
  bool OnSkillEffect(int skillId, int level, CGameActor* source, CGameActor* target);
  void RegisterEfstAction(int efstId, std::function<CEfstAction*()> factory);
  void RegisterSkillObjectAction(int skillId, std::function<CSkillObjectAction*()> factory);
  void RegisterSkillAction(int skillId, std::function<CSkillAction*()> factory);
};

extern CSkillActionMgr* g_skillActionMgr;

void __stdcall Sub7739F0();
bool IsOptionalSelfTargetSkill(int skillId);
bool HidesUseFailureMessage(int skillId);
bool IsSupportSkill(int skillId);
bool ShowsCastEffect(int skillId);
vector3d CellWorldPosition(int column, int row);
static_assert(sizeof(SkillInfoEntry) == 8);
#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(SkillInfoEntry, requiredLevel) == 0x4);
static_assert(sizeof(CSkillInfo) == 68);
static_assert(offsetof(CSkillActionMgr, m_efstActions) == 0x0C);
static_assert(offsetof(CSkillActionMgr, m_skillObjectActions) == 0x14);
static_assert(sizeof(CSkillActionMgr) == 0x1C);
static_assert(sizeof(CSkillAction) == 4);
static_assert(sizeof(CEfstAction) == 4);
static_assert(sizeof(CSkillObjectAction) == 4);
static_assert(sizeof(EfstActionMessage) == 8);
#endif

#endif
