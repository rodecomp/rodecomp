#include "Contents/Skills/PlayerSkillBundle.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Skill/UISkillListWnd.h"
#include "UI/Skill/UINewSkillListWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Skills/SkillId.h"
#include "Client/Session/Session.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Window/UIWindowMgr.h"

#include <algorithm>

bool IsIndexedSkill(int id);

// INLINED
std::size_t SkillIdHash::operator()(const int& id) const noexcept {
  return std::hash<int>()(id);
}

// INLINED
CPlayerSkillBundle::lcEXCInfo::lcEXCInfo() : previous(0), target(0) {
}

// INLINED
CPlayerSkillBundle::lcEXCInfo::lcEXCInfo(std::int32_t previous, std::int32_t target)
    : previous(previous), target(target) {
}

// OFFSET: 0x00770A30
// FUNCTION: fn_08260
CPlayerSkillBundle::lcEXCInfo::~lcEXCInfo() = default;

// OFFSET: 0x0076FB70
// FUNCTION: fn_08253
CPlayerSkillBundle::CPlayerSkillBundle() {
}

// OFFSET: 0x00770830
// FUNCTION: fn_08258
CPlayerSkillBundle::~CPlayerSkillBundle() = default;

// OFFSET: 0x00773390
// FUNCTION: fn_08309
void CPlayerSkillBundle::Add(const CSkillInfo& value) {
  this->skills.push_back(value);
  if (IsIndexedSkill(value.id)) {
    this->index[value.id] = this->Find(value.id);
  }
}

// OFFSET: 0x00771160
// FUNCTION: fn_08272
void CPlayerSkillBundle::Remove(std::uint32_t id) {
  const auto entry = std::find_if(this->skills.begin(), this->skills.end(),
                                  [id](const CSkillInfo& value) { return id == value.id; });
  if (entry == this->skills.end()) {
    return;
  }

  const auto indexed = this->index.find(entry->id);
  if (indexed != this->index.end()) {
    this->index.erase(indexed);
  }

  this->skills.erase(entry);
}

// OFFSET: 0x007715B0
// FUNCTION: fn_08279
CSkillInfo* CPlayerSkillBundle::Find(std::uint32_t id) {
  const auto entry = std::find_if(this->skills.begin(), this->skills.end(),
                                  [id](const CSkillInfo& value) { return id == value.id; });
  return entry != this->skills.end() ? &*entry : nullptr;
}

std::uint32_t ResolveSkillId(std::uint32_t id);

// OFFSET: 0x007716B0
// FUNCTION: fn_08280
CSkillInfo CPlayerSkillBundle::Lookup(std::uint32_t id) {
  if (this->skills.empty()) {
    return CSkillInfo(-1);
  }

  const std::uint32_t key = this->IndexKey(id);
  const auto entry = this->index.find(key);
  if (entry != this->index.end() && entry->second->IsValid()) {
    return *entry->second;
  }

  const auto found = std::find_if(this->skills.begin(), this->skills.end(),
                                  [id](const CSkillInfo& value) { return value.id == id; });
  if (found != this->skills.end()) {
    return *found;
  }

  return CSkillInfo(-1);
}

// OFFSET: 0x007717F0
// FUNCTION: fn_08281
std::optional<CSkillInfo*> CPlayerSkillBundle::FindIndexed(int id) {
  const auto entry = this->index.find(id);
  if (entry != this->index.end()) {
    return entry->second;
  }

  return std::nullopt;
}

// OFFSET: 0x00770EC0
// FUNCTION: fn_08269
bool CPlayerSkillBundle::UpdatePending(const CSkillInfo& value) {
  for (CSkillInfo& entry : this->pending) {
    if (value.id == entry.id) {
      entry.level = value.level;
      entry.id = value.id;
      entry.spCost = value.spCost;
      entry.upgradable = value.upgradable;
      entry.apCost = value.apCost;

      return false;
    }
  }

  this->pending.push_back(value);
  return true;
}

// OFFSET: 0x00771880
// FUNCTION: fn_08282
CSkillInfo CPlayerSkillBundle::Pending(std::uint32_t id) {
  if (this->pending.empty()) {
    return CSkillInfo(-1);
  }

  const auto entry = std::find_if(this->pending.begin(), this->pending.end(),
                                  [id](const CSkillInfo& value) { return value.id == id; });
  if (entry != this->pending.end()) {
    return *entry;
  }

  return CSkillInfo(-1);
}

// OFFSET: 0x00771560
// FUNCTION: fn_08277
CSkillInfo* CPlayerSkillBundle::FindExtra(std::uint32_t id) {
  const auto entry = std::find_if(this->extra.begin(), this->extra.end(),
                                  [id](const CSkillInfo& value) { return id == value.id; });
  return entry != this->extra.end() ? &*entry : nullptr;
}

// OFFSET: 0x00771450
// FUNCTION: fn_08275
void CPlayerSkillBundle::ClearExtra() {
  this->extra.clear();
  this->extraIds.clear();
}

// OFFSET: 0x007713E0
// FUNCTION: fn_08274
void CPlayerSkillBundle::AddExtra(const CSkillInfo& value) {
  this->extraIds.push_back(value.id);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_SKILLLISTWND)) {
    window->SendMsg(nullptr, UM_REFRESH_EXTRA_SKILL_TAB, 0, 0, 0, 0);
  }

  this->extra.push_back(value);
}

// OFFSET: 0x007714A0
// FUNCTION: fn_08276
bool CPlayerSkillBundle::RemoveExtra(std::uint32_t id) {
  for (auto entry = this->extra.begin(); entry != this->extra.end(); ++entry) {
    if (id != entry->id) {
      continue;
    }

    this->extra.erase(entry);
    const auto item = std::find(this->extraIds.begin(), this->extraIds.end(), id);
    if (item != this->extraIds.end()) {
      this->extraIds.erase(item);
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_SKILLLISTWND)) {
        window->SendMsg(nullptr, UM_REFRESH_EXTRA_SKILL_TAB, 0, 0, 0, 0);
      }
    }

    return true;
  }

  return false;
}

// OFFSET: 0x00771590
// FUNCTION: fn_08278
void CPlayerSkillBundle::NumberExtra() {
  unsigned number = 0;

  for (auto entry = this->extra.begin(); entry != this->extra.end(); ++entry, ++number) {
    entry->treePosition = number;
  }
}

// OFFSET: 0x00771C00
// FUNCTION: fn_08288
void CPlayerSkillBundle::AddGrouped(int group, const CSkillInfo& value) {
  this->groups[group].push_back(value);
}

// OFFSET: 0x00771D20
// FUNCTION: fn_08289
void CPlayerSkillBundle::ClearGroups() {
  this->groups.clear();
}

// OFFSET: 0x00771D50
// FUNCTION: fn_08290
CSkillInfo* CPlayerSkillBundle::FindGrouped(std::uint32_t id) {
  for (auto group = this->groups.begin(); group != this->groups.end(); ++group) {
    auto& skills = group->second;
    for (auto skill = skills.begin(); skill != skills.end(); ++skill) {
      if (id == skill->id) {
        return &*skill;
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00771EA0
// FUNCTION: fn_51667
int CPlayerSkillBundle::FindGroup(std::uint32_t id) const {
  for (const auto& group : this->groups) {
    for (const CSkillInfo& skill : group.second) {
      if (id == skill.id) {
        return group.first;
      }
    }
  }

  return -1;
}

// OFFSET: 0x00771DA0
// FUNCTION: fn_08291
std::list<CSkillInfo>& CPlayerSkillBundle::Group(int group) {
  static std::list<CSkillInfo> missing;
  const auto entry = this->groups.find(group);
  return entry != this->groups.end() ? entry->second : missing;
}

// OFFSET: 0x00771F30
// FUNCTION: fn_08292
int CPlayerSkillBundle::GroupSize(int group) const {
  const auto entry = this->groups.find(group);
  return entry != this->groups.end() ? entry->second.size() : 0;
}

// OFFSET: 0x00771F80
// FUNCTION: fn_08293
int CPlayerSkillBundle::GroupedLevel(std::uint32_t id) {
  const CSkillInfo* value = this->FindGrouped(id);
  return value ? value->level : 0;
}

// OFFSET: 0x00771980
// FUNCTION: fn_08284
bool CPlayerSkillBundle::HasHigherLevel(std::uint32_t id) {
  const CSkillInfo* value = this->FindGrouped(id);
  return value ? value->level > value->learnedLevel : false;
}

// OFFSET: 0x00770F20
// FUNCTION: fn_08270
void CPlayerSkillBundle::RecordLevelChange(const CSkillInfo& value) {
  if (value.level == 0) {
    return;
  }

  CSkillInfo* previous = this->FindGrouped(value.id);
  if (!previous) {
    return;
  }

  const int previousLevel = previous->level;
  if (previousLevel >= value.level) {
    return;
  }

  this->levelChanges[previous->id] = lcEXCInfo(previousLevel, value.level);
  this->changed[previous->id] = true;
}

// OFFSET: 0x00771250
// FUNCTION: fn_08273
std::pair<bool, int> CPlayerSkillBundle::PreviousLevel(int id) const {
  const auto entry = this->levelChanges.find(id);
  const bool found = entry != this->levelChanges.end();
  return found ? std::make_pair(true, entry->second.previous) : std::make_pair(false, 0);
}

// OFFSET: 0x00771FC0
// FUNCTION: fn_08295
void CPlayerSkillBundle::ApplyLevelChange(CSkillInfo& value) {
  const auto entry = this->levelChanges.find(value.id);
  if (entry != this->levelChanges.end()) {
    lcEXCInfo& change = entry->second;
    const int target = change.target;
    const int level = value.level;
    if (level == change.previous || target < level) {
      this->removals.push_back(value.id);
    } else if (change.previous < level && level < target) {
      change.previous = level;
      value.level = target;
    }
  }

  this->EraseRemovedLevelChanges();
}

// OFFSET: 0x00770FD0
// FUNCTION: fn_08271
void CPlayerSkillBundle::ClearLevelChanges() {
  this->levelChanges.clear();
  this->changed.clear();
  this->removals.clear();
}

// OFFSET: 0x00771920
// FUNCTION: fn_08283
void CPlayerSkillBundle::MarkLevelChanges() {
  for (auto entry = this->changed.begin(); entry != this->changed.end(); ++entry) {
    entry->second = true;
  }
}

// OFFSET: 0x00771AF0
// FUNCTION: fn_08286
void CPlayerSkillBundle::ResetFirstLevelChange() {
  const auto entry = this->levelChanges.begin();
  if (entry != this->levelChanges.end()) {
    entry->second.previous = 0;
  }
}

// OFFSET: 0x00771B10
// FUNCTION: fn_51666
std::uint32_t CPlayerSkillBundle::IndexKey(std::uint32_t id) {
  switch (id) {
  case AT_PRIMAL_CLAW:
  case AT_FERAL_CLAW:
    return ResolveSkillId(id);
  default:
    return id;
  }
}

// OFFSET: 0x00771FA0
// FUNCTION: fn_08294
void CPlayerSkillBundle::SetSkillValue(int id, int value) {
  if (static_cast<unsigned>(id) - 1u <= 0x1F3D) {
    this->skillValues[id] = value;
  }
}

// OFFSET: 0x00771B40
// FUNCTION: fn_08287
void CPlayerSkillBundle::ForEachGrouped(std::function<bool(const CSkillInfo&)> callback) {
  for (auto group = this->groups.begin(); group != this->groups.end(); ++group) {
    auto& skills = group->second;
    for (auto skill = skills.begin(); skill != skills.end(); ++skill) {
      if (!callback(*skill)) {
        return;
      }
    }
  }
}

// OFFSET: 0x007719B0
// FUNCTION: fn_08285
bool IsIndexedSkill(int id) {
  switch (id) {
  case AT_FERAL_CLAW:
  case AT_ALPHA_CLAW:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x007719D0
// FUNCTION: fn_45558
void CPlayerSkillBundle::RevertLevelChange(const CSkillInfo& current, CSkillInfo& value) {
  const auto entry = this->levelChanges.find(value.id);
  if (entry != this->levelChanges.end()) {
    value.level = entry->second.previous;
    if (current.level == entry->second.target) {
      this->removals.push_back(current.id);
    }
  }
}

// OFFSET: 0x00771A50
// FUNCTION: fn_45559
void CPlayerSkillBundle::TakePreviousLevel(int& level, int id, int key) {
  const auto entry = this->levelChanges.find(key);
  if (entry == this->levelChanges.end()) {
    return;
  }

  if (key == id) {
    if (this->changed[id]) {
      level = this->levelChanges[id].previous;
      this->changed[id] = false;
    }
  } else {
    level = this->levelChanges[key].previous;
  }
}

// OFFSET: 0x00771050
// FUNCTION: fn_51636
void CPlayerSkillBundle::EraseRemovedLevelChanges() {
  for (auto removedIt = this->removals.begin(); removedIt != this->removals.end(); ++removedIt) {
    this->EraseLevelChange(*removedIt);
  }

  this->removals.clear();
}

// OFFSET: 0x007712C0
// FUNCTION: fn_51639
void CPlayerSkillBundle::EraseLevelChange(int id) {
  const auto change = this->levelChanges.find(id);
  if (change != this->levelChanges.end()) {
    this->levelChanges.erase(change);
    this->EraseChanged(id);
  }
}

// OFFSET: 0x00771390
// FUNCTION: fn_51644
void CPlayerSkillBundle::EraseChanged(int id) {
  const auto flag = this->changed.find(id);
  if (flag != this->changed.end()) {
    this->changed.erase(flag);
  }
}

// OFFSET: 0x007715E0
// FUNCTION: fn_51648
CSkillInfo* CPlayerSkillBundle::FindInSkills(std::uint32_t id) {
  if (this->skills.empty()) {
    return nullptr;
  }

  for (CSkillInfo& skill : this->skills) {
    if (skill.id == id) {
      return &skill;
    }
  }
  return nullptr;
}

// OFFSET: 0x00771610
// FUNCTION: fn_51652
CSkillInfo CPlayerSkillBundle::GetAt(int position) {
  if (this->skills.empty()) {
    return CSkillInfo(-1);
  }

  int index = 0;
  for (auto entry = this->skills.begin(); entry != this->skills.end(); ++entry, ++index) {
    if (index == position) {
      return *entry;
    }
  }
  return CSkillInfo(-1);
}

// OFFSET: 0x00771950
// FUNCTION: fn_51658
bool CPlayerSkillBundle::HasExtra(std::uint32_t id) {
  const auto entry = std::find_if(this->extra.begin(), this->extra.end(),
                                  [id](const CSkillInfo& value) { return id == value.id; });
  return entry != this->extra.end();
}

// OFFSET: 0x00E16510
// FUNCTION: fn_23832
CSkillInfo* CSession::FindGroupedSkill(std::uint32_t id) {
  return this->m_skillBundle.FindGrouped(id);
}


// OFFSET: 0x00E09080
// FUNCTION: fn_23775
void SessionRecord6144::SplitDate(__time32_t time, std::int16_t& year, std::int16_t& month, std::int16_t& day) const {
  __time32_t clamped = time > 0 ? time : 0;
  const std::tm local = *_localtime32(&clamped);
  year = static_cast<std::int16_t>(local.tm_year + 1900);
  month = static_cast<std::int16_t>(local.tm_mon + 1);
  day = static_cast<std::int16_t>(local.tm_mday);
}

// OFFSET: 0x00E251C0
// FUNCTION: fn_23902
void CSession::NotifyHomunSkillWindows() {
  if (g_windowMgr.homunculusSkillWnd) {
    g_windowMgr.homunculusSkillWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  if (g_windowMgr.shortCutWnd) {
    g_windowMgr.shortCutWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E25200
// FUNCTION: fn_23903
void CSession::NotifyMercSkillWindows() {
  if (g_windowMgr.mercenarySkillWnd) {
    g_windowMgr.mercenarySkillWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  if (g_windowMgr.shortCutWnd) {
    g_windowMgr.shortCutWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}
