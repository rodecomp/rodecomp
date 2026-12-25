#ifndef RAGNAROK_SOURCE_CONTENTS_QUEST_RENEWQUESTMGR_H
#define RAGNAROK_SOURCE_CONTENTS_QUEST_RENEWQUESTMGR_H

#include <windows.h>

#include <list>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

enum QuestHuntTarget : int {
  QUEST_HUNT_DEATH = 4249,
  QUEST_HUNT_PVP = 4250,
  QUEST_HUNT_MAP_VISIT = 10363,
  QUEST_HUNT_CONDITIONAL_MONSTER = 31999,
};

enum QuestFilterMode : int {
  QUEST_FILTER_ALL = 0,
  QUEST_FILTER_OTHER = 1,
};

struct lua_State;

struct RenewQuestInfo {
  /* 0000 */ bool m_state;
  /* 0004 */ std::string m_title;
  /* 001C */ std::string m_icon;
  /* 0034 */ std::string m_iconTooltip;
  /* 004C */ std::string summary;
  /* 0064 */ std::string unknown_0064;
  /* 007C */ std::string npcSprite;
  /* 0094 */ std::string destinationMap;
  /* 00AC */ int destinationX;
  /* 00B0 */ int destinationY;

  RenewQuestInfo();
  // OFFSET: 0x006764E0
  // FUNCTION: fn_05419
  RenewQuestInfo(const RenewQuestInfo&) = default;
  // OFFSET: 0x006762A0
  // FUNCTION: fn_05418
  RenewQuestInfo(RenewQuestInfo&&) = default;
  // OFFSET: 0x00D05570
  // FUNCTION: fn_21567
  RenewQuestInfo& operator=(const RenewQuestInfo&) = default;
  // OFFSET: 0x006773A0
  // FUNCTION: fn_05425
  __declspec(noinline) ~RenewQuestInfo() {
  }
};

struct RenewQuestOngoingInfo : RenewQuestInfo {
  /* 00B4 */ bool m_simpleView;
  /* 00B8 */ std::vector<std::string> m_descriptions;
  /* 00C4 */ short m_year;
  /* 00C6 */ short m_month;
  /* 00C8 */ short m_day;
  /* 00CA */ short m_hour;
  /* 00CC */ short m_minute;
  /* 00CE */ short unknown_00CE;
  /* 00D0 */ short unknown_00D0;
  /* 00D2 */ char m_huntCount;
  /* 00D4 */ int m_huntMobId[3];
  /* 00E0 */ short m_huntKillCount[3];
  /* 00E6 */ char m_huntName[3][0x33];
  /* 0180 */ short m_huntMaxCount[3];
  /* 0188 */ __int64 m_huntId[3];
  /* 01A0 */ int m_huntConditionFlags[3];
  /* 01AC */ short m_huntMinLevel[3];
  /* 01B2 */ short m_huntMaxLevel[3];
  /* 01B8 */ std::string baseExpReward;
  /* 01D0 */ std::string jobExpReward;
  /* 01E8 */ std::vector<std::pair<unsigned int, unsigned int>> m_rewards;
  /* 01F8 */ __int64 questType;

  // OFFSET: 0x00676110
  // FUNCTION: fn_05417
  RenewQuestOngoingInfo() : m_simpleView(true), baseExpReward(""), jobExpReward("") {
    this->m_descriptions.clear();
    this->m_rewards.clear();
    for (unsigned int index = 0; index < 3; ++index) {
      this->m_huntMobId[index] = QUEST_HUNT_CONDITIONAL_MONSTER;
      this->m_huntMinLevel[index] = -1;
      this->m_huntMaxLevel[index] = -1;
    }

    SecureZeroMemory(this->m_huntName, sizeof(this->m_huntName));
  }

  // OFFSET: 0x00675E70
  // FUNCTION: fn_05416
  RenewQuestOngoingInfo(const RenewQuestOngoingInfo&) = default;
  // OFFSET: 0x00675B60
  // FUNCTION: fn_05415
  RenewQuestOngoingInfo(RenewQuestOngoingInfo&&) = default;
  RenewQuestOngoingInfo& operator=(const RenewQuestOngoingInfo&) = default;
  RenewQuestOngoingInfo& operator=(RenewQuestOngoingInfo&&) = default;

  // OFFSET: 0x00677310
  // FUNCTION: fn_46553
  ~RenewQuestOngoingInfo() {
  }

  std::string GetDateString() const;
  std::string GetHuntText(int index) const;
};

struct RenewQuestRecommendedInfo : RenewQuestInfo {
  /* 00B4 */ std::string backgroundImage;
  /* 00CC */ std::vector<std::string> m_descriptions[3];

  // OFFSET: 0x00676770
  // FUNCTION: fn_05421
  RenewQuestRecommendedInfo() : backgroundImage("") {
    this->m_descriptions[0].clear();
    this->m_descriptions[1].clear();
    this->m_descriptions[2].clear();
  }
  RenewQuestRecommendedInfo(const RenewQuestRecommendedInfo&) = default;
  RenewQuestRecommendedInfo(RenewQuestRecommendedInfo&&) = default;
  RenewQuestRecommendedInfo& operator=(const RenewQuestRecommendedInfo&) = default;
  RenewQuestRecommendedInfo& operator=(RenewQuestRecommendedInfo&&) = default;

  // OFFSET: 0x00677440
  // FUNCTION: fn_46554
  ~RenewQuestRecommendedInfo() {
  }
};

struct RenewQuestFilter {
  RenewQuestFilter(std::string_view name, std::list<std::string>&& icons) : m_name(name), m_icons(std::move(icons)) {}
  RenewQuestFilter(RenewQuestFilter&&) = default;

  /* 0000 */ std::string m_name;
  /* 0018 */ std::list<std::string> m_icons;

  // OFFSET: 0x006772B0
  // FUNCTION: fn_48580
  ~RenewQuestFilter() = default;
};

class CRenewQuestMgr {
public:
  static bool Create();
  static void Destroy();
  static int L_AddQuestFilterInfo(lua_State* state);
  static int L_AddQuestIconTooltip(lua_State* state);
  static int L_SetRecommendedQuestActive(lua_State* state);
  static int L_AddOngoingDescription(lua_State* state);
  static int L_AddOngoingRewardInfo(lua_State* state);
  static int L_AddRecommendedQuestInfo(lua_State* state);
  static int L_InsertRecommendedQuestInfo(lua_State* state);

  /* 0004 */ std::map<unsigned long, RenewQuestOngoingInfo> m_ongoingQuests;
  /* 000C */ std::map<unsigned long, RenewQuestRecommendedInfo> m_recommendedQuests;
  /* 0014 */ bool m_initialized;
  /* 0018 */ int m_parameter;
  /* 001C */ std::set<unsigned int> m_newQuests;
  /* 0024 */ std::set<unsigned int> m_statusRequests;
  /* 002C */ std::map<std::string, std::string> m_iconTooltips;
  /* 0034 */ std::map<int, RenewQuestFilter> m_filters;

  virtual ~CRenewQuestMgr() = default;

  CRenewQuestMgr();
  bool Clear();
  void LoadQuestInfo();
  void AddOngoingQuest(unsigned long id, RenewQuestOngoingInfo& info);
  void ReadOngoingQuests(const char* buffer, unsigned int size);
  void RemoveStatusRequest(unsigned long id);
  void AddStatusRequest(unsigned long id);
  void AddIconTooltip(std::string_view icon, std::string_view tooltip);
  std::string GetFilterName(int filter);
  std::string GetMonsterConditionText(unsigned int flags, int minLevel, int maxLevel);
  std::string GetIconTooltip(std::string_view icon);
  const RenewQuestOngoingInfo& GetOngoingQuest(unsigned long id);
  RenewQuestOngoingInfo* FindOngoingQuest(unsigned long id);
  const RenewQuestRecommendedInfo& GetRecommendedQuest(unsigned long id);
  RenewQuestRecommendedInfo* FindRecommendedQuest(unsigned long id);
  RenewQuestInfo* FindQuest(bool ongoing, unsigned long id);
  void WriteOngoingQuests(char* buffer);
  int GetOngoingQuestsSize();
  void AddNewQuest(unsigned long id);
  void AddRecommendedQuest(unsigned long id, const RenewQuestRecommendedInfo& info);
  bool IsNewQuest(unsigned long id);
  bool IsInFilter(int filter, std::string_view icon);
  void SendQuestStatusRequest();
  bool SetOngoingQuestState(unsigned long id, bool state);
  bool SetRecommendedQuestActive(unsigned long id, bool active);
  bool SetOngoingSimpleView(unsigned long id, bool simpleView);
  void SetParameter(int key, int value);
  void SaveOngoingSimpleViewList();
  void SaveRecommendedActiveList();
  void ShowOngoingQuestInfo(unsigned int questId);
  void ShowQuestInfo(unsigned int questId);
  void UpdateOngoingQuestInfo();
  void UpdateQuestWindows();
  void SetOngoingQuest(unsigned long id, const RenewQuestOngoingInfo& info);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RenewQuestInfo) == 0xB4);
static_assert(sizeof(RenewQuestOngoingInfo) == 0x200);
static_assert(sizeof(RenewQuestRecommendedInfo) == 0xF0);
static_assert(sizeof(RenewQuestFilter) == 0x20);
static_assert(sizeof(CRenewQuestMgr) == 0x3C);
#endif

extern CRenewQuestMgr* g_renewQuestMgr;

#endif
