#ifndef RAGNAROK_SOURCE_CONTENTS_ACTORS_SKILL_H
#define RAGNAROK_SOURCE_CONTENTS_ACTORS_SKILL_H

#include "Contents/Actors/GameActor.h"

#include <cstddef>
#include <cstdint>
#include <vector>

class C3dActor;
struct CRagEffect;

struct SkillUnitMessage {
  /* 0000 */ std::uint32_t aid;
  /* 0004 */ std::uint32_t owner;
  /* 0008 */ int type;
  /* 000C */ int x;
  /* 0010 */ int y;
  /* 0014 */ unsigned char visible;
  /* 0018 */ int range;
  /* 001C */ int level;
  /* 0020 */ std::uint32_t characterId;
};

class CSkill : public CGameActor {
public:
  explicit CSkill(std::uint32_t aid);
  ~CSkill() override;
  bool OnProcess() override;
  void
  SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) override;

  void Init(std::uint32_t aid);
  const char* GetTrapModelName();
  void ReleaseModel();
  void Clear();
  void LaunchGroundEffects(int effectId, int unused, int duration);
  void Render(int argument) override;
  void SetRenderInfo(const float* box, float x, float y);
  void ShowModel(const char* modelName);

  /* 0410 */ int sourceActorId;
  /* 0414 */ unsigned m_effectTimer;
  /* 0418 */ std::uint32_t skillAid;
  /* 041C */ C3dActor* m_model;
  /* 0420 */ CRagEffect* m_effect;
  /* 0424 */ int m_effectId;
  /* 0428 */ bool m_hasEffect;
  /* 0429 */ unsigned char padding_0429[0x03];
  /* 042C */ int range;
  /* 0430 */ std::vector<std::uint64_t> m_targets;
  /* 043C */ int padding_043C;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(SkillUnitMessage) == 0x24);
static_assert(sizeof(CSkill) == 0x440);
static_assert(offsetof(CSkill, skillAid) == 0x418);
static_assert(offsetof(CSkill, m_hasEffect) == 0x428);
static_assert(offsetof(CSkill, range) == 0x42C);
static_assert(offsetof(CSkill, m_targets) == 0x430);
#endif

#endif
