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
// OFFSET: 0x005B0290
// FUNCTION: fn_47764
// OFFSET: 0x005B02B0
// FUNCTION: fn_47765
// OFFSET: 0x005B02D0
// FUNCTION: fn_47766
// OFFSET: 0x005B02F0
// FUNCTION: fn_47767
// OFFSET: 0x005B0310
// FUNCTION: fn_47768
// OFFSET: 0x005B0330
// FUNCTION: fn_47769
// OFFSET: 0x005B0350
// FUNCTION: fn_47770
// OFFSET: 0x005B0370
// FUNCTION: fn_47771
// OFFSET: 0x005B0390
// FUNCTION: fn_47772
// OFFSET: 0x005B03B0
// FUNCTION: fn_47773
// OFFSET: 0x005B03D0
// FUNCTION: fn_47774
// OFFSET: 0x005B03F0
// FUNCTION: fn_47775
// OFFSET: 0x005B0410
// FUNCTION: fn_47776
// OFFSET: 0x005B0430
// FUNCTION: fn_47777
// OFFSET: 0x005B0450
// FUNCTION: fn_47778
// OFFSET: 0x005B0470
// FUNCTION: fn_47779
// OFFSET: 0x005B0490
// FUNCTION: fn_47780
// OFFSET: 0x005B04B0
// FUNCTION: fn_47781
// OFFSET: 0x005B04D0
// FUNCTION: fn_47782
// OFFSET: 0x005B04F0
// FUNCTION: fn_47783
// OFFSET: 0x005B0510
// FUNCTION: fn_47784
// OFFSET: 0x005B0530
// FUNCTION: fn_47785
// OFFSET: 0x005B0550
// FUNCTION: fn_47786
// OFFSET: 0x005B0570
// FUNCTION: fn_47787
// OFFSET: 0x005B0590
// FUNCTION: fn_47788
// OFFSET: 0x005B05B0
// FUNCTION: fn_47789
// OFFSET: 0x005B05D0
// FUNCTION: fn_47790
// OFFSET: 0x005B05F0
// FUNCTION: fn_47791
// OFFSET: 0x005B0610
// FUNCTION: fn_47792
// OFFSET: 0x005B0630
// FUNCTION: fn_47793
// OFFSET: 0x005B0650
// FUNCTION: fn_47794
// OFFSET: 0x005B0670
// FUNCTION: fn_47795
// OFFSET: 0x005B0690
// FUNCTION: fn_47796
// OFFSET: 0x005B06B0
// FUNCTION: fn_47797
// OFFSET: 0x005B6610
// FUNCTION: fn_47933
// OFFSET: 0x005B6630
// FUNCTION: fn_47934
// OFFSET: 0x005B6650
// FUNCTION: fn_47935
// OFFSET: 0x005B6670
// FUNCTION: fn_47936
// OFFSET: 0x005B6690
// FUNCTION: fn_47937
// OFFSET: 0x005B66B0
// FUNCTION: fn_47938
// OFFSET: 0x005B66D0
// FUNCTION: fn_47939
// OFFSET: 0x005B66F0
// FUNCTION: fn_47940
// OFFSET: 0x005B6710
// FUNCTION: fn_47941
// OFFSET: 0x005B6730
// FUNCTION: fn_47942
// OFFSET: 0x005B6750
// FUNCTION: fn_47943
// OFFSET: 0x005B6770
// FUNCTION: fn_47944
// OFFSET: 0x005B6790
// FUNCTION: fn_47945
// OFFSET: 0x005B67B0
// FUNCTION: fn_47946
// OFFSET: 0x005B67D0
// FUNCTION: fn_47947
// OFFSET: 0x005B67F0
// FUNCTION: fn_47948
// OFFSET: 0x005B6810
// FUNCTION: fn_47949
// OFFSET: 0x005B6830
// FUNCTION: fn_47950
// OFFSET: 0x005B6850
// FUNCTION: fn_47951
// OFFSET: 0x005B6870
// FUNCTION: fn_47952
// OFFSET: 0x005B6890
// FUNCTION: fn_47953
// OFFSET: 0x005B68B0
// FUNCTION: fn_47954
// OFFSET: 0x005B68D0
// FUNCTION: fn_47955
// OFFSET: 0x005B68F0
// FUNCTION: fn_47956
// OFFSET: 0x00632100
// FUNCTION: fn_47809
// OFFSET: 0x00632120
// FUNCTION: fn_47810
// OFFSET: 0x00632140
// FUNCTION: fn_47811
// OFFSET: 0x00632160
// FUNCTION: fn_47812
// OFFSET: 0x00632180
// FUNCTION: fn_47813
// OFFSET: 0x006321A0
// FUNCTION: fn_47814
// OFFSET: 0x006321C0
// FUNCTION: fn_47815
// OFFSET: 0x006321E0
// FUNCTION: fn_47816
// OFFSET: 0x00632200
// FUNCTION: fn_47817
// OFFSET: 0x00632220
// FUNCTION: fn_47818
// OFFSET: 0x00632240
// FUNCTION: fn_47819
// OFFSET: 0x00632260
// FUNCTION: fn_47845
// OFFSET: 0x00632280
// FUNCTION: fn_47846
// OFFSET: 0x006322A0
// FUNCTION: fn_47847
// OFFSET: 0x006322C0
// FUNCTION: fn_47848
// OFFSET: 0x006322E0
// FUNCTION: fn_47849
// OFFSET: 0x00632300
// FUNCTION: fn_47850
// OFFSET: 0x00632320
// FUNCTION: fn_47851
// OFFSET: 0x00632340
// FUNCTION: fn_47852
// OFFSET: 0x00632360
// FUNCTION: fn_47853
// OFFSET: 0x00632380
// FUNCTION: fn_47854
// OFFSET: 0x006323A0
// FUNCTION: fn_47855
// OFFSET: 0x006323C0
// FUNCTION: fn_47856
// OFFSET: 0x006323E0
// FUNCTION: fn_47857
// OFFSET: 0x00632400
// FUNCTION: fn_47858
// OFFSET: 0x00632420
// FUNCTION: fn_47859
// OFFSET: 0x00632440
// FUNCTION: fn_47860
// OFFSET: 0x00632460
// FUNCTION: fn_47861
// OFFSET: 0x00632480
// FUNCTION: fn_47862
// OFFSET: 0x006324A0
// FUNCTION: fn_47863
// OFFSET: 0x006324C0
// FUNCTION: fn_47864
// OFFSET: 0x006324E0
// FUNCTION: fn_47865
// OFFSET: 0x00632500
// FUNCTION: fn_47866
// OFFSET: 0x00632520
// FUNCTION: fn_47867
// OFFSET: 0x00632540
// FUNCTION: fn_47868
// OFFSET: 0x00632560
// FUNCTION: fn_47869
// OFFSET: 0x00774800
// FUNCTION: fn_48232
// OFFSET: 0x00774820
// FUNCTION: fn_48233
// OFFSET: 0x00774E40
// FUNCTION: fn_48234
// OFFSET: 0x00774F50
// FUNCTION: fn_48235
// OFFSET: 0x00774F70
// FUNCTION: fn_48236
// OFFSET: 0x00774F90
// FUNCTION: fn_48237
// OFFSET: 0x00775BA0
// FUNCTION: fn_48238
// OFFSET: 0x00776240
// FUNCTION: fn_48239
// OFFSET: 0x00778010
// FUNCTION: fn_48240
// OFFSET: 0x00778030
// FUNCTION: fn_48241
// OFFSET: 0x00778050
// FUNCTION: fn_48242
// OFFSET: 0x00778070
// FUNCTION: fn_48243
// OFFSET: 0x00778090
// FUNCTION: fn_48244
// OFFSET: 0x007780B0
// FUNCTION: fn_48245
// OFFSET: 0x007780D0
// FUNCTION: fn_48246
// OFFSET: 0x007780F0
// FUNCTION: fn_48247
// OFFSET: 0x00778110
// FUNCTION: fn_48248
// OFFSET: 0x007797D0
// FUNCTION: fn_48249
// OFFSET: 0x007797F0
// FUNCTION: fn_48250
// OFFSET: 0x00779810
// FUNCTION: fn_48251
// OFFSET: 0x00779830
// FUNCTION: fn_48252
// OFFSET: 0x00779850
// FUNCTION: fn_48253
// OFFSET: 0x00779E00
// FUNCTION: fn_48254
// OFFSET: 0x0077A430
// FUNCTION: fn_48255
// OFFSET: 0x0077DEF0
// FUNCTION: fn_48256
// OFFSET: 0x0077DF10
// FUNCTION: fn_48257
// OFFSET: 0x0077DF30
// FUNCTION: fn_48258
// OFFSET: 0x0077DF50
// FUNCTION: fn_48259
// OFFSET: 0x00781890
// FUNCTION: fn_48260
// OFFSET: 0x007818B0
// FUNCTION: fn_48261
// OFFSET: 0x007818D0
// FUNCTION: fn_48262
// OFFSET: 0x007818F0
// FUNCTION: fn_48263
// OFFSET: 0x00781910
// FUNCTION: fn_48264
// OFFSET: 0x00781930
// FUNCTION: fn_48265
// OFFSET: 0x00781950
// FUNCTION: fn_48266
// OFFSET: 0x00781970
// FUNCTION: fn_48267
// OFFSET: 0x00781990
// FUNCTION: fn_48268
// OFFSET: 0x007819B0
// FUNCTION: fn_48269
// OFFSET: 0x007819D0
// FUNCTION: fn_48270
// OFFSET: 0x007819F0
// FUNCTION: fn_48271
// OFFSET: 0x00781A10
// FUNCTION: fn_48272
// OFFSET: 0x00781A30
// FUNCTION: fn_48273
// OFFSET: 0x00781A50
// FUNCTION: fn_48274
// OFFSET: 0x00781A70
// FUNCTION: fn_48275
// OFFSET: 0x00781A90
// FUNCTION: fn_48276
// OFFSET: 0x00783180
// FUNCTION: fn_48277
// OFFSET: 0x007831A0
// FUNCTION: fn_48278
// OFFSET: 0x007831C0
// FUNCTION: fn_48279
// OFFSET: 0x007831E0
// FUNCTION: fn_48280
// OFFSET: 0x00783200
// FUNCTION: fn_48281
// OFFSET: 0x00783220
// FUNCTION: fn_48282
// OFFSET: 0x00783240
// FUNCTION: fn_48283
// OFFSET: 0x00783260
// FUNCTION: fn_48284
// OFFSET: 0x00783280
// FUNCTION: fn_48285
// OFFSET: 0x007832A0
// FUNCTION: fn_48286
// OFFSET: 0x007832C0
// FUNCTION: fn_48287
// OFFSET: 0x00786870
// FUNCTION: fn_48288
// OFFSET: 0x00786890
// FUNCTION: fn_48289
// OFFSET: 0x007868B0
// FUNCTION: fn_48290
// OFFSET: 0x007868D0
// FUNCTION: fn_48322
// OFFSET: 0x007868F0
// FUNCTION: fn_48323
// OFFSET: 0x00786910
// FUNCTION: fn_48324
// OFFSET: 0x00786930
// FUNCTION: fn_48325
// OFFSET: 0x00786950
// FUNCTION: fn_48326
// OFFSET: 0x00786970
// FUNCTION: fn_48327
// OFFSET: 0x00786990
// FUNCTION: fn_48328
// OFFSET: 0x007869B0
// FUNCTION: fn_48329
// OFFSET: 0x007869D0
// FUNCTION: fn_48330
// OFFSET: 0x007869F0
// FUNCTION: fn_48331
// OFFSET: 0x00786A10
// FUNCTION: fn_48332
// OFFSET: 0x00786A30
// FUNCTION: fn_48333
// OFFSET: 0x00786A50
// FUNCTION: fn_48334
// OFFSET: 0x00786A70
// FUNCTION: fn_48335
// OFFSET: 0x0078E2B0
// FUNCTION: fn_47967
// OFFSET: 0x0078E2D0
// FUNCTION: fn_47968
// OFFSET: 0x0078E2F0
// FUNCTION: fn_47969
// OFFSET: 0x0078E310
// FUNCTION: fn_47970
// OFFSET: 0x0078E330
// FUNCTION: fn_47971
// OFFSET: 0x0078E350
// FUNCTION: fn_47972
// OFFSET: 0x0078E440
// FUNCTION: fn_47973
// OFFSET: 0x00792240
// FUNCTION: fn_47980
// OFFSET: 0x00792260
// FUNCTION: fn_47981
// OFFSET: 0x00792280
// FUNCTION: fn_47982
// OFFSET: 0x007922A0
// FUNCTION: fn_47983
// OFFSET: 0x007922C0
// FUNCTION: fn_47984
// OFFSET: 0x007922E0
// FUNCTION: fn_47985
// OFFSET: 0x00792300
// FUNCTION: fn_47986
// OFFSET: 0x00792320
// FUNCTION: fn_47987
// OFFSET: 0x00792340
// FUNCTION: fn_47988
// OFFSET: 0x00792360
// FUNCTION: fn_47989
// OFFSET: 0x00792380
// FUNCTION: fn_47990
// OFFSET: 0x007923A0
// FUNCTION: fn_47991
// OFFSET: 0x007923C0
// FUNCTION: fn_47992
// OFFSET: 0x007923E0
// FUNCTION: fn_47993
// OFFSET: 0x00792400
// FUNCTION: fn_47994
// OFFSET: 0x00792420
// FUNCTION: fn_47995
// OFFSET: 0x00792440
// FUNCTION: fn_47996
// OFFSET: 0x00792460
// FUNCTION: fn_47997
// OFFSET: 0x00792480
// FUNCTION: fn_47998
// OFFSET: 0x007924A0
// FUNCTION: fn_47999
// OFFSET: 0x007924C0
// FUNCTION: fn_48000
// OFFSET: 0x007924E0
// FUNCTION: fn_48001
// OFFSET: 0x00797260
// FUNCTION: fn_48021
// OFFSET: 0x00797500
// FUNCTION: fn_48068
// OFFSET: 0x00797520
// FUNCTION: fn_48069
// OFFSET: 0x0079B6A0
// FUNCTION: fn_48087
// OFFSET: 0x0079B6C0
// FUNCTION: fn_48088
// OFFSET: 0x0079B6E0
// FUNCTION: fn_48089
// OFFSET: 0x0079B700
// FUNCTION: fn_48090
// OFFSET: 0x0079B720
// FUNCTION: fn_48091
// OFFSET: 0x0079B740
// FUNCTION: fn_48092
// OFFSET: 0x0079B760
// FUNCTION: fn_48093
// OFFSET: 0x0079B780
// FUNCTION: fn_48094
// OFFSET: 0x0079B7A0
// FUNCTION: fn_48095
// OFFSET: 0x0079B7C0
// FUNCTION: fn_48096
// OFFSET: 0x0079B7E0
// FUNCTION: fn_48097
// OFFSET: 0x0079B800
// FUNCTION: fn_48098
// OFFSET: 0x0079B820
// FUNCTION: fn_48099
// OFFSET: 0x0079B840
// FUNCTION: fn_48100
// OFFSET: 0x0079B860
// FUNCTION: fn_48101
// OFFSET: 0x0079B880
// FUNCTION: fn_48102
// OFFSET: 0x0079B8A0
// FUNCTION: fn_48103
// OFFSET: 0x0079B8C0
// FUNCTION: fn_48104
// OFFSET: 0x0079B8E0
// FUNCTION: fn_48105
// OFFSET: 0x0079B900
// FUNCTION: fn_48106
// OFFSET: 0x0079B920
// FUNCTION: fn_48107
// OFFSET: 0x0079B940
// FUNCTION: fn_48108
// OFFSET: 0x0079B960
// FUNCTION: fn_48109
// OFFSET: 0x0079B980
// FUNCTION: fn_48110
// OFFSET: 0x0079E8B0
// FUNCTION: fn_48135
// OFFSET: 0x0079E8D0
// FUNCTION: fn_48136
// OFFSET: 0x0079E8F0
// FUNCTION: fn_48137
// OFFSET: 0x0079E910
// FUNCTION: fn_48138
// OFFSET: 0x0079E930
// FUNCTION: fn_48139
// OFFSET: 0x0079E950
// FUNCTION: fn_48140
// OFFSET: 0x0079E970
// FUNCTION: fn_48141
// OFFSET: 0x0079E990
// FUNCTION: fn_48142
// OFFSET: 0x0079E9B0
// FUNCTION: fn_48143
// OFFSET: 0x0079E9D0
// FUNCTION: fn_48144
// OFFSET: 0x0079E9F0
// FUNCTION: fn_48145
// OFFSET: 0x0079EA10
// FUNCTION: fn_48146
// OFFSET: 0x0079EA30
// FUNCTION: fn_48147
// OFFSET: 0x0079EA50
// FUNCTION: fn_48148
// OFFSET: 0x0079EA70
// FUNCTION: fn_48149
// OFFSET: 0x0079EA90
// FUNCTION: fn_48150
// OFFSET: 0x0079EAB0
// FUNCTION: fn_48151
// OFFSET: 0x0079EAD0
// FUNCTION: fn_48152
// OFFSET: 0x0079EAF0
// FUNCTION: fn_48153
// OFFSET: 0x0079EB10
// FUNCTION: fn_48154
// OFFSET: 0x0079EB30
// FUNCTION: fn_48155
// OFFSET: 0x007A1E90
// FUNCTION: fn_48174
// OFFSET: 0x007A1EB0
// FUNCTION: fn_48175
// OFFSET: 0x007A1ED0
// FUNCTION: fn_48176
// OFFSET: 0x007A1EF0
// FUNCTION: fn_48177
// OFFSET: 0x007A1F10
// FUNCTION: fn_48178
// OFFSET: 0x007A1F30
// FUNCTION: fn_48179
// OFFSET: 0x007A1F50
// FUNCTION: fn_48181
// OFFSET: 0x007A1F70
// FUNCTION: fn_48182
// OFFSET: 0x007A1F90
// FUNCTION: fn_48183
// OFFSET: 0x007A1FB0
// FUNCTION: fn_48184
// OFFSET: 0x007A1FD0
// FUNCTION: fn_48185
// OFFSET: 0x007A1FF0
// FUNCTION: fn_48186
// OFFSET: 0x007A2010
// FUNCTION: fn_48187
// OFFSET: 0x007A2030
// FUNCTION: fn_48188
// OFFSET: 0x007A2050
// FUNCTION: fn_48189
// OFFSET: 0x007A2070
// FUNCTION: fn_48191
// OFFSET: 0x007A2090
// FUNCTION: fn_48192
// OFFSET: 0x007A20B0
// FUNCTION: fn_48193
// OFFSET: 0x007A5830
// FUNCTION: fn_48196
// OFFSET: 0x007A5850
// FUNCTION: fn_48197
// OFFSET: 0x007A5870
// FUNCTION: fn_48198
// OFFSET: 0x007A5890
// FUNCTION: fn_48199
// OFFSET: 0x007A58B0
// FUNCTION: fn_48200
// OFFSET: 0x007A58D0
// FUNCTION: fn_48219
// OFFSET: 0x007A58F0
// FUNCTION: fn_48220
// OFFSET: 0x007A5910
// FUNCTION: fn_48221
// OFFSET: 0x007A5930
// FUNCTION: fn_48222
// OFFSET: 0x007A5950
// FUNCTION: fn_48223
// OFFSET: 0x007A5970
// FUNCTION: fn_48224
// OFFSET: 0x007A5990
// FUNCTION: fn_48225
// OFFSET: 0x007A59B0
// FUNCTION: fn_48226
// OFFSET: 0x007A59D0
// FUNCTION: fn_48227
// OFFSET: 0x007A59F0
// FUNCTION: fn_48228
// OFFSET: 0x007A5A10
// FUNCTION: fn_48229
// OFFSET: 0x007A5A30
// FUNCTION: fn_48230
// OFFSET: 0x007A5A50
// FUNCTION: fn_48231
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
