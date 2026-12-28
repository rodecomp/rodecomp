#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Achievement/AchievementMgr.h"
#include "Contents/Jobs/JobInheritance.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

struct JobTitleLess {
  bool operator()(int left, int right) const;
};

// OFFSET: 0x00E063F0
// FUNCTION: fn_23735
bool JobTitleLess::operator()(int left, int right) const {
  const int& leftId = left;
  const int& rightId = right;
  std::string leftTitle = g_session.GetJobTitleString(leftId);
  std::string rightTitle = g_session.GetJobTitleString(rightId);
  return leftTitle < rightTitle;
}

template std::pair<int*, int*> std::_Partition_by_median_guess_unchecked<int*, JobTitleLess>(int*, int*, JobTitleLess);
template __declspec(noinline) int* std::_Insertion_sort_unchecked<int*, JobTitleLess>(int* const, int* const, JobTitleLess);
template __declspec(noinline) void std::_Make_heap_unchecked<int*, JobTitleLess>(int*, int*, JobTitleLess);
template void std::_Pop_heap_hole_by_index<int*, int, JobTitleLess>(int*, int, const int, int&&, JobTitleLess);

// OFFSET: 0x00E05C10
// FUNCTION: fn_23726
template <>
constexpr void std::_Sort_unchecked<int *, JobTitleLess>(int * _First, int * _Last, std::_Iter_diff_t<int *> _Ideal, JobTitleLess _Pred) {
  for (;;) {
    if (_Last - _First <= _ISORT_MAX) {
      _Insertion_sort_unchecked(_First, _Last, _Pred);
      return;
    }

    if (_Ideal <= 0) {
      _Make_heap_unchecked(_First, _Last, _Pred);
      _Sort_heap_unchecked(_First, _Last, _Pred);
      return;
    }

    auto _Mid = _Partition_by_median_guess_unchecked(_First, _Last, _Pred);
    _Ideal = (_Ideal >> 1) + (_Ideal >> 2);
    if (_Mid.first - _First < _Last - _Mid.second) {
      _Sort_unchecked(_First, _Mid.first, _Ideal, _Pred);
      _First = _Mid.second;
    } else {
      _Sort_unchecked(_Mid.second, _Last, _Ideal, _Pred);
      _Last = _Mid.first;
    }
  }
}

// OFFSET: 0x00E064C0
// FUNCTION: fn_23736
int CSession::AddAchievementJobTitle(int id) {
  CAchievementMgr* achievementMgr = g_achievementMgr;
  int value = achievementMgr->GetRewardTitleId(id);
  if (value == -1) {
    return -1;
  }

  if (std::find(this->jobTitles.begin(), this->jobTitles.end(), value) != this->jobTitles.end()) {
    return -1;
  }

  this->jobTitles.push_back(value);
  std::sort(this->jobTitles.begin(), this->jobTitles.end(), JobTitleLess());
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_EQUIPWND)) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }

  return value;
}

// OFFSET: 0x00E25A70
// FUNCTION: fn_51586
SessionRecord6144* CSession::FindOrRegisterAchievement(int id) {
  auto record = this->achievements.find(id);
  if (record != this->achievements.end()) {
    return &record->second;
  }

  SessionRecord6144 initial;
  this->achievements.insert(std::make_pair(id, initial));
  this->achievements[id].registered = 1;
  return &this->achievements[id];
}

// OFFSET: 0x00E06580
// FUNCTION: fn_23737
bool CSession::ToggleTrackedAchievement(int id) {
  auto found = std::find_if(this->trackedAchievements.begin(), this->trackedAchievements.end(), [id](SessionRecord6178 record) { return id == record.id; });
  SessionRecord6144* progress = this->FindOrRegisterAchievement(id);
  if (!progress) {
    return false;
  }

  if (found != this->trackedAchievements.end()) {
    this->trackedAchievements.erase(found);
  } else {
    if (this->trackedAchievements.size() >= 3) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAIL_ADD_ACHIEVEMENT_TRACING)), 0x64FFFF, 0, 0, 0);
      return false;
    }

    AchievementInfo info;
    g_achievementMgr->GetAchievement(info, id);
    SessionRecord6178 entry;
    entry.id = id;
    entry.completed = progress->completed;
    entry.title = info.title;

    for (unsigned int i = 0; i < info.rewards.size(); ++i) {
      SessionRecord6178Entry objective;

      if (info.progressMode == 0) {
        if (info.rewards[i].text.size() > 40) {
          objective.text = static_cast<const std::string&>(FormatOwnedString("- %s...", info.rewards[i].text.substr(0, 40).c_str()));
        } else {
          objective.text = static_cast<const std::string&>(FormatOwnedString("- %s", info.rewards[i].text.c_str()));
        }

        objective.completed = progress->objectives[i] > 0;
      } else if (info.progressMode == 1) {
        std::string count = FormatOwnedString("(%d/%d)", progress->objectives[i], info.rewards[i].targetCount);
        if (info.rewards[i].text.size() + count.size() > 40) {
          objective.text =
            static_cast<const std::string&>(FormatOwnedString("- %s...%s", info.rewards[i].text.substr(0, 40 - count.size()).c_str(), count.c_str()));
        } else {
          objective.text = static_cast<const std::string&>(FormatOwnedString("- %s %s", info.rewards[i].text.c_str(), count.c_str()));
        }

        objective.completed = progress->objectives[i] == info.rewards[i].targetCount;
      }

      entry.objectives.push_back(objective);
    }

    this->trackedAchievements.push_back(entry);
  }

  if (this->trackedAchievements.size() == 0) {
    g_windowMgr.CloseWindow(WID_ACHTRACINGWND);
    return false;
  }

  return true;
}

// INLINED
static inline void SplitDate(const __time32_t& time, std::int16_t& year, std::int16_t& month, std::int16_t& day) {
  const std::tm local = *_localtime32(&time);
  year = static_cast<std::int16_t>(local.tm_year + 1900);
  month = static_cast<std::int16_t>(local.tm_mon + 1);
  day = static_cast<std::int16_t>(local.tm_mday);
}

// OFFSET: 0x00E06FD0
// FUNCTION: fn_23738
void CSession::UpdateAchievementRecord(const AchievementRecordPacket& packet) {
  auto found = this->achievements.find(packet.id);
  if (found != this->achievements.end()) {
    found->second.completed = packet.completed;
    std::memcpy(found->second.objectives, packet.objectives, sizeof(found->second.objectives));
    found->second.completedAt = packet.completedAt;
    found->second.rewarded = packet.rewarded;
    found->second.SplitDate(packet.completedAt, found->second.year, found->second.month, found->second.day);
    return;
  }

  SessionRecord6144 record(packet);
  __time32_t time = record.completedAt > 0 ? record.completedAt : 0;
  ::SplitDate(time, record.year, record.month, record.day);
  this->achievements.insert(std::make_pair(packet.id, record));
}

