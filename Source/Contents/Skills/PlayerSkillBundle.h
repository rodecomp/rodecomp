#ifndef RAGNAROK_SOURCE_CONTENTS_SKILLS_PLAYERSKILLBUNDLE_H
#define RAGNAROK_SOURCE_CONTENTS_SKILLS_PLAYERSKILLBUNDLE_H

#include "Contents/Skills/SkillInfo.h"

#include <optional>

struct SkillIdHash {
  std::size_t operator()(const int& id) const noexcept;
};

class CPlayerSkillBundle {
public:
  class lcEXCInfo {
  public:
    lcEXCInfo();
    lcEXCInfo(std::int32_t previous, std::int32_t target);
    virtual ~lcEXCInfo();
    /* 0004 */ std::int32_t previous;
    /* 0008 */ std::int32_t target;
  };

  CPlayerSkillBundle();
  virtual ~CPlayerSkillBundle();
  void Add(const CSkillInfo& value);
  void Remove(std::uint32_t id);
  CSkillInfo* Find(std::uint32_t id);
  CSkillInfo Lookup(std::uint32_t id);
  CSkillInfo* FindInSkills(std::uint32_t id);
  CSkillInfo GetAt(int position);
  std::uint32_t IndexKey(std::uint32_t id);
  std::optional<CSkillInfo*> FindIndexed(int id);
  bool UpdateAutorunSkill(const CSkillInfo& value);
  CSkillInfo AutorunSkill(std::uint32_t id);
  CSkillInfo* FindExtra(std::uint32_t id);
  bool HasExtra(std::uint32_t id);
  void ClearExtra();
  bool RemoveExtra(std::uint32_t id);
  void AddExtra(const CSkillInfo& value);
  void NumberExtra();
  void AddTreeSkill(int group, const CSkillInfo& value);
  void ClearTree();
  CSkillInfo* FindTreeSkill(std::uint32_t id);
  int FindTreePage(std::uint32_t id) const;
  std::list<CSkillInfo>& TreePage(int group);
  void ForEachTreeSkill(std::function<bool(const CSkillInfo&)> callback);
  int TreePageSize(int group) const;
  int TreeSkillLevel(std::uint32_t id);
  bool HasHigherLevel(std::uint32_t id);
  void RecordLevelChange(const CSkillInfo& value);
  std::pair<bool, int> PreviousLevel(int id) const;
  void ApplyLevelChange(CSkillInfo& value);
  void RevertLevelChange(const CSkillInfo& current, CSkillInfo& value);
  void TakePreviousLevel(int& level, int id, int key);
  void ClearLevelChanges();
  void EraseRemovedLevelChanges();
  void EraseLevelChange(int id);
  void EraseChanged(int id);
  void MarkLevelChanges();
  void ResetFirstLevelChange();
  void SetUseLevel(int id, int value);

  /* 0004 */ std::list<CSkillInfo> skills;
  /* 000C */ std::unordered_map<int, CSkillInfo*, SkillIdHash> index;
  /* 002C */ std::map<int, std::list<CSkillInfo>> treePages;
  /* 0034 */ std::list<CSkillInfo> extra;
  /* 003C */ std::vector<int> extraIds;
  /* 0048 */ std::map<int, lcEXCInfo> levelChanges;
  /* 0050 */ std::map<int, bool> changed;
  /* 0058 */ std::vector<int> removals;
  /* 0064 */ std::vector<int> useLevels;
  /* 0070 */ std::list<CSkillInfo> autorunSkills;

private:
  CPlayerSkillBundle(const CPlayerSkillBundle&) = delete;
  CPlayerSkillBundle& operator=(const CPlayerSkillBundle&) = delete;
};

bool IsIndexedSkill(int id);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CPlayerSkillBundle::lcEXCInfo) == 12);
static_assert(offsetof(CPlayerSkillBundle::lcEXCInfo, previous) == 0x4);
static_assert(offsetof(CPlayerSkillBundle::lcEXCInfo, target) == 0x8);
static_assert(sizeof(CPlayerSkillBundle) == 120);
#endif

#endif
