#ifndef RAGNAROK_SOURCE_CONTENTS_ADVENTUREGUIDE_ADVENTUREGUIDEMGR_H
#define RAGNAROK_SOURCE_CONTENTS_ADVENTUREGUIDE_ADVENTUREGUIDEMGR_H

#include "Script/LuaInstance.h"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <list>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

enum AdventureGuideCategory : int {
  ADVENTURE_GUIDE_EPISODE = 1,
  ADVENTURE_GUIDE_QUEST = 3,
  ADVENTURE_GUIDE_DUNGEON = 4,
  ADVENTURE_GUIDE_ITEM = 5,
  ADVENTURE_GUIDE_EQUIPMENT = 6,
  ADVENTURE_GUIDE_UNKNOWN_7 = 7,
};

struct AdventureGuideDetail {
  AdventureGuideDetail() = default;
  AdventureGuideDetail(const AdventureGuideDetail&) = default;
  AdventureGuideDetail(AdventureGuideDetail&&) = default;
  AdventureGuideDetail& operator=(const AdventureGuideDetail&) = default;
  AdventureGuideDetail& operator=(AdventureGuideDetail&&) = default;

  // OFFSET: 0x00662E90
  // FUNCTION: fn_48493
  ~AdventureGuideDetail() = default;

  /* 0000 */ int minLevel;
  /* 0004 */ int maxLevel;
  /* 0008 */ int questId;
  /* 000C */ std::string text;
};

struct AdventureGuideIntro {
  /* 0000 */ int type;
  /* 0004 */ std::string title;
  /* 001C */ std::string text;
  /* 0034 */ std::map<int, AdventureGuideDetail> details;

  // OFFSET: 0x00662E00
  // FUNCTION: fn_46571
  ~AdventureGuideIntro() {
  }
};

namespace Guide_Intro {
struct Contents {
  Contents() = default;
  Contents(const Contents&) = default;
  Contents(Contents&&) = default;
  Contents& operator=(const Contents&) = default;
  Contents& operator=(Contents&&) = default;

  // OFFSET: 0x00662C70
  // FUNCTION: fn_48491
  ~Contents() = default;

  /* 0000 */ std::string first;
  /* 0018 */ std::string second;
};
}

struct AdventureGuideIntroPage {
  /* 0000 */ std::string title;
  /* 0018 */ std::map<int, Guide_Intro::Contents> texts;

  AdventureGuideIntroPage() = default;
  AdventureGuideIntroPage(const AdventureGuideIntroPage&) = default;
  AdventureGuideIntroPage(AdventureGuideIntroPage&&) = default;
  AdventureGuideIntroPage& operator=(const AdventureGuideIntroPage&) = default;
  AdventureGuideIntroPage& operator=(AdventureGuideIntroPage&&) = default;

  // OFFSET: 0x00662EE0
  // FUNCTION: fn_46572
  ~AdventureGuideIntroPage() = default;
};

struct AdventureGuideEpisodeInfo {
  AdventureGuideEpisodeInfo() = default;
  AdventureGuideEpisodeInfo(const AdventureGuideEpisodeInfo&) = default;
  AdventureGuideEpisodeInfo(AdventureGuideEpisodeInfo&&) = default;
  AdventureGuideEpisodeInfo& operator=(const AdventureGuideEpisodeInfo&) = default;
  AdventureGuideEpisodeInfo& operator=(AdventureGuideEpisodeInfo&&) = default;

  // OFFSET: 0x00662CD0
  // FUNCTION: fn_48492
  ~AdventureGuideEpisodeInfo() = default;

  bool IsAvailable() const;

  /* 0000 */ int minLevel;
  /* 0004 */ int maxLevel;
  /* 0008 */ std::vector<std::string> values;
};

using AdventureGuideEpisodeSource = std::pair<const char*, AdventureGuideEpisodeInfo>;

struct AdventureGuideEpisode {
  AdventureGuideEpisode(AdventureGuideEpisodeSource&& source);

  /* 0000 */ std::string name;
  /* 0018 */ AdventureGuideEpisodeInfo info;
};

struct AdventureGuideContents {
  // OFFSET: 0x00661160
  // FUNCTION: fn_05223
  AdventureGuideContents() = default;
  bool IsAvailable() const;

  /* 0000 */ std::uint8_t flag;
  /* 0004 */ int minLevel;
  /* 0008 */ int maxLevel;
  /* 000C */ int questId;
  /* 0010 */ std::string first;
  /* 0028 */ std::string second;
  /* 0040 */ std::vector<std::string> values;

  // OFFSET: 0x00662D20
  // FUNCTION: fn_46570
  ~AdventureGuideContents() {
  }
};

struct AdventureGuideEntry {
  AdventureGuideEntry() = default;
  AdventureGuideEntry(const AdventureGuideEntry&) = default;
  AdventureGuideEntry(AdventureGuideEntry&&) = default;
  AdventureGuideEntry& operator=(const AdventureGuideEntry&) = default;
  AdventureGuideEntry& operator=(AdventureGuideEntry&&) = default;

  // OFFSET: 0x00662C10
  // FUNCTION: fn_48490
  ~AdventureGuideEntry() = default;

  bool IsAvailable(int itemId) const;

  /* 0000 */ std::uint8_t firstFlag;
  /* 0001 */ std::uint8_t secondFlag;
  /* 0002 */ std::uint8_t thirdFlag;
  /* 0004 */ int minLevel;
  /* 0008 */ int maxLevel;
  /* 000C */ std::string text;
  /* 0024 */ std::vector<std::string> values;
};

struct AdventureGuideResult {
  AdventureGuideResult(bool ok, std::string_view message) : ok(ok), message(message) {
  }

  // INLINED
  AdventureGuideResult(bool ok, const std::same_as<std::string> auto& message) : ok(ok), message(message) {
  }

  /* 0000 */ bool ok;
  /* 0004 */ std::string message;
};

class AdventureGuideEpisodeList : public std::list<AdventureGuideEpisode> {
public:
  AdventureGuideEpisodeList() = default;
  AdventureGuideEpisodeList(const AdventureGuideEpisodeList&) = default;
  AdventureGuideEpisodeList(AdventureGuideEpisodeList&&) = default;
  AdventureGuideEpisodeList& operator=(const AdventureGuideEpisodeList&) = default;
  AdventureGuideEpisodeList& operator=(AdventureGuideEpisodeList&&) = default;

  // OFFSET: 0x00662F60
  // FUNCTION: fn_46573
  ~AdventureGuideEpisodeList() = default;
};

template <class T>
struct AdventureGuideMenu {
  /* 0000 */ std::map<int, T> rows;
};

// VTABLE: vt_00350
class CAdventureGuideMgr {
public:
  static bool Create();
  static void Destroy();

  /* 0004 */ CLuaInstance m_lua;
  /* 000C */ std::map<int, AdventureGuideIntro> m_intros;
  /* 0014 */ AdventureGuideIntroPage introPage;
  /* 0034 */ AdventureGuideEpisodeList m_episodes;
  /* 003C */ std::map<int, AdventureGuideMenu<AdventureGuideContents>> episodeContents;
  /* 0044 */ std::map<int, AdventureGuideMenu<AdventureGuideContents>> questContents;
  /* 004C */ std::map<int, AdventureGuideMenu<AdventureGuideContents>> dungeonContents;
  /* 0054 */ std::map<int, AdventureGuideMenu<AdventureGuideEntry>> itemEntries;
  /* 005C */ std::map<int, AdventureGuideMenu<AdventureGuideEntry>> equipmentEntries;
  /* 0064 */ bool m_initialized;
  CAdventureGuideMgr();
  virtual ~CAdventureGuideMgr();

  bool IsAvailable(int type, int id);
  void Init();
  bool Load();
  void GetEpisodeList(std::list<AdventureGuideEpisode>& out);
  void GetContentsList(std::list<std::pair<int, AdventureGuideContents>>& out, int type, int id);
  void GetEntryList(std::list<std::pair<int, AdventureGuideEntry>>& out, int type, int id);

  // OFFSET: 0x006664B0
  // FUNCTION: fn_46609
  AdventureGuideResult SetIntroTitle(std::string_view title) {
    introPage.title = title;
    return AdventureGuideResult(true, "good");
  }

  __declspec(noinline) AdventureGuideResult InsertGuideMenu(int type, int id, std::string_view name, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertIntroContents(int id, std::string_view title, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertEpisodeSubMenu(int id, int minLevel, int maxLevel, int questId, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertEpisodeContents(int id, int menu, int minLevel, int maxLevel, int questId, bool flag, std::string_view first, std::string_view second);
  __declspec(noinline) AdventureGuideResult InsertEpisodeReward(int id, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertQuestSubMenu(int id, int minLevel, int maxLevel, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertQuestContents(int id, int menu, int minLevel, int maxLevel, bool flag, std::string_view first, std::string_view second);
  __declspec(noinline) AdventureGuideResult InsertQuestReward(int id, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertDungeonSubMenu(int id, int minLevel, int maxLevel, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertDungeonContents(int id, int menu, int minLevel, int maxLevel, bool flag, std::string_view first, std::string_view second);
  __declspec(noinline) AdventureGuideResult InsertDungeonReward(int id, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertEntrySubMenu(int type, int id, int minLevel, int maxLevel, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertEntryContents(int type, int id, int menu, int minLevel, int maxLevel, bool flag0, bool flag1, bool flag2, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertObtainGuide(int type, int id, std::string_view text);
  __declspec(noinline) AdventureGuideResult InsertMonsterContents(std::string_view name, int minLevel, int maxLevel);
  __declspec(noinline) AdventureGuideResult InsertMonsterReward(std::string_view name, std::string_view text);

private:
  bool CallGuideFunction(const std::string& function);
};

extern CAdventureGuideMgr* g_adventureGuideMgr;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(AdventureGuideDetail) == 0x24);
static_assert(sizeof(AdventureGuideIntro) == 0x3C);
static_assert(offsetof(AdventureGuideIntro, details) == 0x34);
static_assert(sizeof(Guide_Intro::Contents) == 0x30);
static_assert(sizeof(AdventureGuideEpisodeSource) == 0x18);
static_assert(sizeof(AdventureGuideEpisode) == 0x2C);
static_assert(sizeof(AdventureGuideResult) == 0x1C);
static_assert(offsetof(AdventureGuideEpisode, info) == 0x18);
static_assert(offsetof(AdventureGuideEpisode, info) + offsetof(AdventureGuideEpisodeInfo, values) == 0x20);
static_assert(sizeof(AdventureGuideContents) == 0x4C);
static_assert(offsetof(AdventureGuideContents, values) == 0x40);
static_assert(sizeof(AdventureGuideEntry) == 0x30);
static_assert(offsetof(AdventureGuideEntry, text) == 0xC);
static_assert(offsetof(AdventureGuideEntry, values) == 0x24);
static_assert(offsetof(CAdventureGuideMgr, m_lua) == 0x4);
static_assert(offsetof(CAdventureGuideMgr, m_intros) == 0xC);
static_assert(offsetof(CAdventureGuideMgr, introPage) == 0x14);
static_assert(offsetof(CAdventureGuideMgr, m_episodes) == 0x34);
static_assert(offsetof(CAdventureGuideMgr, episodeContents) == 0x3C);
static_assert(offsetof(CAdventureGuideMgr, itemEntries) == 0x54);
static_assert(offsetof(CAdventureGuideMgr, m_initialized) == 0x64);
static_assert(sizeof(CAdventureGuideMgr) == 0x68);
#endif

#endif
