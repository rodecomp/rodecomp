#include "Contents/AdventureGuide/AdventureGuideMgr.h"
#include "Resource/Json/JsonCppLoader.h"

#include "Client/Session/Session.h"
#include "Contents/Items/JobCodeForItem.h"
#include "Script/LuaScript.h"
#include "Utility/Text/FormatString.h"

#include <algorithm>
#include <cstring>
#include <iterator>
#include <new>
#include <optional>
#include <windows.h>

// GLOBAL: gl_24502
CAdventureGuideMgr* g_adventureGuideMgr;

// OFFSET: 0x0066A120
// FUNCTION: fn_05278
int InsertIntro(lua_State* state) {
  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must string");
    return 2;
  }

  const double id = lua_tonumber(state, -4);
  const char* name = lua_tostring(state, -3);
  const std::size_t nameLength = std::strlen(name);
  const std::string_view title = lua_tostring(state, -2);
  const std::string_view text = lua_tostring(state, -1);
  g_adventureGuideMgr->SetIntroTitle(title);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertGuideMenu(0, static_cast<int>(id), std::string_view(name, nameLength), text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertInfo : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066A3C0
// FUNCTION: fn_05279
int InsertIntroContents(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  const double id = lua_tonumber(state, -3);
  const char* const title = lua_tostring(state, -2);
  const std::string_view titleView(title);
  const char* const text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertIntroContents(static_cast<int>(id), titleView, std::string_view(text));

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertIntroContents : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x006697A0
// FUNCTION: fn_05274
int InsertEpisode(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -3));
  const std::string name = lua_tostring(state, -2);
  const std::string text = lua_tostring(state, -1);
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertGuideMenu(ADVENTURE_GUIDE_EPISODE, id, name, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertEpisode : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00669F10
// FUNCTION: fn_05277
int InsertEpisodeSubMenu(lua_State* state) {
  if (!lua_isnumber(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 5th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -5));
  const int minLevel = static_cast<int>(lua_tonumber(state, -4));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -3));
  const int questId = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertEpisodeSubMenu(id, minLevel, maxLevel, questId, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertEpisodeSubMenu : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00669A40
// FUNCTION: fn_05275
int InsertEpisodeContents(lua_State* state) {
  if (!lua_isnumber(state, -8)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -7)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -6)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 5th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 6th is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 7th is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 8th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -8));
  const int menu = static_cast<int>(lua_tonumber(state, -7));
  const int minLevel = static_cast<int>(lua_tonumber(state, -6));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -5));
  const int questId = static_cast<int>(lua_tonumber(state, -4));
  const bool flag = lua_tonumber(state, -3) != 0;
  const std::string first = lua_tostring(state, -2);
  const std::string second = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertEpisodeContents(id, menu, minLevel, maxLevel, questId, flag, first, second);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertEpisodeContents : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00669D40
// FUNCTION: fn_05276
int InsertEpisodeReward(lua_State* state) {
  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertEpisodeReward(id, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertEpisodeReward : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066A550
// FUNCTION: fn_05280
int InsertMonster(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -3));
  const std::string name = lua_tostring(state, -2);
  const std::string text = lua_tostring(state, -1);
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertGuideMenu(2, id, name, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertMonster : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066A7F0
// FUNCTION: fn_05281
int InsertMonsterContents(lua_State* state) {
  if (!lua_isstring(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must string");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  const std::string name = lua_tostring(state, -3);
  const int minLevel = static_cast<int>(lua_tonumber(state, -2));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -1));
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertMonsterContents(name, minLevel, maxLevel);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertMonsterContents : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066AA00
// FUNCTION: fn_05282
int InsertMonsterReward(lua_State* state) {
  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  const std::string name = lua_tostring(state, -2);
  const std::string text = lua_tostring(state, -1);
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertMonsterReward(name, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertMonsterReward : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066AC70
// FUNCTION: fn_05283
int InsertQuest(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -3));
  const std::string name = lua_tostring(state, -2);
  const std::string text = lua_tostring(state, -1);
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertGuideMenu(ADVENTURE_GUIDE_QUEST, id, name, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertQuest : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066B3A0
// FUNCTION: fn_05286
int InsertQuestSubMenu(lua_State* state) {
  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -4));
  const int minLevel = static_cast<int>(lua_tonumber(state, -3));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertQuestSubMenu(id, minLevel, maxLevel, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertQuestSubMenu : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066AF10
// FUNCTION: fn_05284
int InsertQuestContents(lua_State* state) {
  if (!lua_isnumber(state, -7)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -6)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 5th is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 6th is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 7th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -7));
  const int menu = static_cast<int>(lua_tonumber(state, -6));
  const int minLevel = static_cast<int>(lua_tonumber(state, -5));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -4));
  const bool flag = lua_tonumber(state, -3) != 0;
  const std::string first = lua_tostring(state, -2);
  const std::string second = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertQuestContents(id, menu, minLevel, maxLevel, flag, first, second);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertQuestContents : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066B1D0
// FUNCTION: fn_05285
int InsertQuestReward(lua_State* state) {
  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertQuestReward(id, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertQuestReward : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00668EA0
// FUNCTION: fn_05270
int InsertDungeon(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -3));
  const std::string name = lua_tostring(state, -2);
  const std::string text = lua_tostring(state, -1);
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertGuideMenu(ADVENTURE_GUIDE_DUNGEON, id, name, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertDungeon : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x006695D0
// FUNCTION: fn_05273
int InsertDungeonSubMenu(lua_State* state) {
  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -4));
  const int minLevel = static_cast<int>(lua_tonumber(state, -3));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertDungeonSubMenu(id, minLevel, maxLevel, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertDungeonSubMenu : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00669140
// FUNCTION: fn_05271
int InsertDungeonContents(lua_State* state) {
  if (!lua_isnumber(state, -7)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -6)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 5th is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 6th is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 7th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -7));
  const int menu = static_cast<int>(lua_tonumber(state, -6));
  const int minLevel = static_cast<int>(lua_tonumber(state, -5));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -4));
  const bool flag = lua_tonumber(state, -3) != 0;
  const std::string first = lua_tostring(state, -2);
  const std::string second = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertDungeonContents(id, menu, minLevel, maxLevel, flag, first, second);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertDungeonContents : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00669400
// FUNCTION: fn_05272
int InsertDungeonReward(lua_State* state) {
  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertDungeonReward(id, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertDungeonReward : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066B570
// FUNCTION: fn_05287
int InsertWeapon(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -3));
  const std::string name = lua_tostring(state, -2);
  const std::string text = lua_tostring(state, -1);
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertGuideMenu(ADVENTURE_GUIDE_ITEM, id, name, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertWeapon : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066BCF0
// FUNCTION: fn_05290
int InsertWeaponSubMenu(lua_State* state) {
  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -4));
  const int minLevel = static_cast<int>(lua_tonumber(state, -3));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertEntrySubMenu(5, id, minLevel, maxLevel, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertWeaponSubMenu : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066B810
// FUNCTION: fn_05288
int InsertWeaponContents(lua_State* state) {
  if (!lua_isnumber(state, -8)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -7)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -6)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 5th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 6th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 7th is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 8th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -8));
  const int menu = static_cast<int>(lua_tonumber(state, -7));
  const int minLevel = static_cast<int>(lua_tonumber(state, -6));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -5));
  const bool flag0 = lua_tonumber(state, -4) != 0;
  const bool flag1 = lua_tonumber(state, -3) != 0;
  const bool flag2 = lua_tonumber(state, -2) != 0;
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result =
    g_adventureGuideMgr->InsertEntryContents(ADVENTURE_GUIDE_ITEM, id, menu, minLevel, maxLevel, flag0, flag1, flag2, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertWeaponContents : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x0066BB10
// FUNCTION: fn_05289
int InsertWeaponObtainGuide(lua_State* state) {
  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertObtainGuide(ADVENTURE_GUIDE_ITEM, id, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertWeaponObtainGuide : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00668550
// FUNCTION: fn_05266
int InsertArmor(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -3));
  const std::string name = lua_tostring(state, -2);
  const std::string text = lua_tostring(state, -1);
  CAdventureGuideMgr* const manager = g_adventureGuideMgr;
  const std::pair<bool, std::string> result = manager->InsertGuideMenu(ADVENTURE_GUIDE_EQUIPMENT, id, name, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertArmor : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00668CD0
// FUNCTION: fn_05269
int InsertArmorSubMenu(lua_State* state) {
  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -4));
  const int minLevel = static_cast<int>(lua_tonumber(state, -3));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertEntrySubMenu(6, id, minLevel, maxLevel, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertArmorSubMenu : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x006687F0
// FUNCTION: fn_05267
int InsertArmorContents(lua_State* state) {
  if (!lua_isnumber(state, -8)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -7)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -6)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 5th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 6th is must number");
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 7th is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 8th is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -8));
  const int menu = static_cast<int>(lua_tonumber(state, -7));
  const int minLevel = static_cast<int>(lua_tonumber(state, -6));
  const int maxLevel = static_cast<int>(lua_tonumber(state, -5));
  const bool flag0 = lua_tonumber(state, -4) != 0;
  const bool flag1 = lua_tonumber(state, -3) != 0;
  const bool flag2 = lua_tonumber(state, -2) != 0;
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result =
    g_adventureGuideMgr->InsertEntryContents(ADVENTURE_GUIDE_EQUIPMENT, id, menu, minLevel, maxLevel, flag0, flag1, flag2, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertArmorContents : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00668AF0
// FUNCTION: fn_05268
int InsertArmorObtainGuide(lua_State* state) {
  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must string");
    return 2;
  }

  const int id = static_cast<int>(lua_tonumber(state, -2));
  const std::string text = lua_tostring(state, -1);
  const std::pair<bool, std::string> result = g_adventureGuideMgr->InsertObtainGuide(ADVENTURE_GUIDE_EQUIPMENT, id, text);

  if (!result.first) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatString("InsertArmorObtainGuide : %s", result.second.c_str()));
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

using AdventureGuideEntryTable = std::map<int, AdventureGuideMenu<AdventureGuideEntry>>;
using AdventureGuideContentsTable = std::map<int, AdventureGuideMenu<AdventureGuideContents>>;

// OFFSET: 0x0065F5C0
// FUNCTION: fn_05188
AdventureGuideEpisode::AdventureGuideEpisode(AdventureGuideEpisodeSource&& source)
    : name(source.first), info(std::move(source.second)) {
}

// INLINED
static std::pair<bool, std::string> FailedResult(const std::string& message) {
  return std::pair<bool, std::string>(false, message);
}

// OFFSET: 0x0065F680
// FUNCTION: fn_05189
static std::optional<std::map<int, AdventureGuideEntry>*> FindMapped(AdventureGuideEntryTable& map, const int& key) {
  auto it = map.find(key);
  if (it != map.end()) {
    return &it->second.rows;
  }
  return std::nullopt;
}

// OFFSET: 0x0065F6D0
// FUNCTION: fn_05190
static std::optional<std::map<int, AdventureGuideContents>*> FindMapped(AdventureGuideContentsTable& map, const int& key) {
  auto it = map.find(key);
  if (it != map.end()) {
    return &it->second.rows;
  }
  return std::nullopt;
}

// OFFSET: 0x00660F70
// FUNCTION: fn_05222
CAdventureGuideMgr::CAdventureGuideMgr() : m_initialized(true) {
}

// OFFSET: 0x006611F0
// FUNCTION: fn_05224
void CAdventureGuideMgr::Init() {
}

// OFFSET: 0x006629D0
// FUNCTION: fn_05227
CAdventureGuideMgr::~CAdventureGuideMgr() {
}

// OFFSET: 0x006635C0
// FUNCTION: fn_05234
bool CAdventureGuideMgr::Create() {
  if (g_adventureGuideMgr) {
    return false;
  }

  g_adventureGuideMgr = new (std::nothrow) CAdventureGuideMgr();
  if (!g_adventureGuideMgr) {
    return false;
  }

  if (g_adventureGuideMgr->m_initialized) {
    if (!g_adventureGuideMgr->Load()) {
      if (g_adventureGuideMgr) {
        delete g_adventureGuideMgr;
      }

      g_adventureGuideMgr = nullptr;
      return false;
    }

    return true;
  }

  delete g_adventureGuideMgr;
  g_adventureGuideMgr = nullptr;
  return false;
}

// OFFSET: 0x00663680
// FUNCTION: fn_05235
void CAdventureGuideMgr::Destroy() {
  if (g_adventureGuideMgr) {
    delete g_adventureGuideMgr;
    g_adventureGuideMgr = nullptr;
  }
}

// OFFSET: 0x00667690
// FUNCTION: fn_46610
bool AdventureGuideEpisodeInfo::IsAvailable() const {
  return minLevel <= g_session.m_level && g_session.m_level <= maxLevel;
}

// OFFSET: 0x00663890
// FUNCTION: fn_05237
void CAdventureGuideMgr::GetEpisodeList(std::list<AdventureGuideEpisode>& out) {
  out.clear();

  const auto end = m_episodes.end();
  auto it = m_episodes.begin();
  if (it == end) {
    return;
  }

  for (; it != end; ++it) {
    if (it->info.IsAvailable()) {
      out.push_back(*it);
    }
  }
}

// OFFSET: 0x006676B0
// FUNCTION: fn_46611
bool AdventureGuideContents::IsAvailable() const {
  return minLevel <= g_session.m_level && g_session.m_level <= maxLevel;
}

// OFFSET: 0x006639D0
// FUNCTION: fn_05238
void CAdventureGuideMgr::GetContentsList(std::list<std::pair<int, AdventureGuideContents>>& out, int type, int id) {
  out.clear();

  std::optional<std::map<int, AdventureGuideContents>*> contents;
  switch (type) {
  case ADVENTURE_GUIDE_EPISODE:
    contents = FindMapped(episodeContents, id);
    break;
  case ADVENTURE_GUIDE_QUEST:
    contents = FindMapped(questContents, id);
    break;
  case ADVENTURE_GUIDE_DUNGEON:
    contents = FindMapped(dungeonContents, id);
    break;
  default:
    return;
  }

  if (!contents) {
    return;
  }

  std::for_each((*contents)->begin(), (*contents)->end(), [&out](const std::pair<const int, AdventureGuideContents>& entry) {
    if (entry.second.IsAvailable()) {
      out.push_back(std::make_pair(entry.first, entry.second));
    }
  });

  out.sort([](const std::pair<int, AdventureGuideContents>& lhs, const std::pair<int, AdventureGuideContents>& rhs) {
    return lhs.second.minLevel < rhs.second.minLevel;
  });
}

// OFFSET: 0x006636A0
// FUNCTION: fn_05236
void CAdventureGuideMgr::GetEntryList(std::list<std::pair<int, AdventureGuideEntry>>& out, int type, int id) {
  out.clear();

  std::optional<std::map<int, AdventureGuideEntry>*> entries;
  switch (type) {
  case ADVENTURE_GUIDE_ITEM:
    entries = FindMapped(itemEntries, id);
    break;
  case ADVENTURE_GUIDE_EQUIPMENT:
    entries = FindMapped(equipmentEntries, id);
    break;
  default:
    return;
  }

  if (!entries) {
    return;
  }

  std::for_each((*entries)->begin(), (*entries)->end(), [&out](const std::pair<const int, AdventureGuideEntry>& entry) {
    if (entry.second.IsAvailable(entry.first)) {
      out.push_back(std::make_pair(entry.first, entry.second));
    }
  });

  out.sort([](const std::pair<int, AdventureGuideEntry>& lhs, const std::pair<int, AdventureGuideEntry>& rhs) {
    return lhs.second.minLevel < rhs.second.minLevel;
  });
}

std::pair<bool, std::string>
// OFFSET: 0x00664EE0
// FUNCTION: fn_05240
CAdventureGuideMgr::InsertDungeonContents(int id, int menu, int minLevel, int maxLevel, bool flag, std::string_view first, std::string_view second) {
  AdventureGuideContents contents;
  contents.minLevel = minLevel;
  contents.maxLevel = maxLevel;
  contents.questId = 0;
  contents.flag = flag;
  contents.first = first;
  contents.second = second;
  dungeonContents[menu].rows.try_emplace(id, std::as_const(contents));
  return std::make_pair(true, "good");
}

// OFFSET: 0x00665150
// FUNCTION: fn_05241
std::pair<bool, std::string> CAdventureGuideMgr::InsertDungeonReward(int id, std::string_view text) {
  const auto it = std::find_if(dungeonContents.begin(), dungeonContents.end(), [id](const auto& entry) {
    return entry.second.rows.end() != entry.second.rows.find(id);
  });
  if (dungeonContents.end() == it) {
    return FailedResult(FormatOwnedString("[%d] cannot be find", id));
  }

  it->second.rows[id].values.emplace_back(text.data());
  return std::make_pair(true, "good");
}

// OFFSET: 0x00665340
// FUNCTION: fn_05242
std::pair<bool, std::string> CAdventureGuideMgr::InsertDungeonSubMenu(int id, int minLevel, int maxLevel, std::string_view text) {
  AdventureGuideDetail detail;
  detail.minLevel = minLevel;
  detail.maxLevel = maxLevel;
  detail.questId = 0;
  detail.text = text;
  for (auto it = m_intros.begin(); it != m_intros.end(); ++it) {
    if (it->second.type == ADVENTURE_GUIDE_DUNGEON) {
      it->second.details.try_emplace(id, std::as_const(detail));
      break;
    }
  }

  return std::make_pair(true, "good");
}

// OFFSET: 0x006654E0
// FUNCTION: fn_05243
std::pair<bool, std::string> CAdventureGuideMgr::InsertEpisodeContents(
  int id, int menu, int minLevel, int maxLevel, int questId, bool flag, std::string_view first, std::string_view second
) {
  AdventureGuideContents contents;
  contents.minLevel = minLevel;
  contents.maxLevel = maxLevel;
  contents.questId = questId;
  contents.flag = flag;
  contents.first = first;
  contents.second = second;
  episodeContents[menu].rows.try_emplace(id, std::as_const(contents));
  return std::make_pair(true, "good");
}

// OFFSET: 0x00665750
// FUNCTION: fn_05244
std::pair<bool, std::string> CAdventureGuideMgr::InsertEpisodeReward(int id, std::string_view text) {
  const auto it = std::find_if(episodeContents.begin(), episodeContents.end(), [id](const auto& entry) {
    return entry.second.rows.end() != entry.second.rows.find(id);
  });
  if (episodeContents.end() == it) {
    return FailedResult(FormatOwnedString("[%d] cannot be find", id));
  }

  it->second.rows[id].values.emplace_back(text.data());
  return std::make_pair(true, "good");
}

// OFFSET: 0x00665940
// FUNCTION: fn_05245
std::pair<bool, std::string> CAdventureGuideMgr::InsertEpisodeSubMenu(int id, int minLevel, int maxLevel, int questId, std::string_view text) {
  AdventureGuideDetail detail;
  detail.minLevel = minLevel;
  detail.maxLevel = maxLevel;
  detail.questId = questId;
  detail.text = text;
  for (auto it = m_intros.begin(); it != m_intros.end(); ++it) {
    if (it->second.type == ADVENTURE_GUIDE_EPISODE) {
      it->second.details.try_emplace(id, std::as_const(detail));
      break;
    }
  }

  return std::make_pair(true, "good");
}

std::pair<bool, std::string>
// OFFSET: 0x00665AD0
// FUNCTION: fn_05246
CAdventureGuideMgr::InsertEntryContents(int type, int id, int menu, int minLevel, int maxLevel, bool flag0, bool flag1, bool flag2, std::string_view text) {
  AdventureGuideEntry entry;
  entry.minLevel = minLevel;
  entry.maxLevel = maxLevel;
  entry.firstFlag = flag0;
  entry.secondFlag = flag1;
  entry.thirdFlag = flag2;
  entry.text = text;
  switch (type) {
  case ADVENTURE_GUIDE_ITEM:
    itemEntries[menu].rows.try_emplace(id, std::as_const(entry));
    break;
  case ADVENTURE_GUIDE_EQUIPMENT:
    equipmentEntries[menu].rows.try_emplace(id, std::as_const(entry));
    break;
  }

  return std::make_pair(true, "good");
}

// OFFSET: 0x00665CE0
// FUNCTION: fn_05247
std::pair<bool, std::string> CAdventureGuideMgr::InsertObtainGuide(int type, int id, std::string_view text) {
  std::map<int, AdventureGuideMenu<AdventureGuideEntry>>::iterator it{};

  switch (type) {
  case ADVENTURE_GUIDE_ITEM:
    it = std::find_if(itemEntries.begin(), itemEntries.end(), [id](const auto& entry) {
      return entry.second.rows.end() != entry.second.rows.find(id);
    });
    if (itemEntries.end() == it) {
      return FailedResult(FormatOwnedString("[%d] cannot be find", id));
    }
    break;
  case ADVENTURE_GUIDE_EQUIPMENT:
    it = std::find_if(equipmentEntries.begin(), equipmentEntries.end(), [id](const auto& entry) {
      return entry.second.rows.end() != entry.second.rows.find(id);
    });
    if (equipmentEntries.end() == it) {
      return FailedResult(FormatOwnedString("[%d] cannot be find", id));
    }
    break;
  }

  it->second.rows[id].values.emplace_back(text.data());
  return std::make_pair(true, "good");
}

// OFFSET: 0x00666080
// FUNCTION: fn_05248
std::pair<bool, std::string> CAdventureGuideMgr::InsertEntrySubMenu(int type, int id, int minLevel, int maxLevel, std::string_view text) {
  AdventureGuideDetail detail;
  detail.minLevel = minLevel;
  detail.maxLevel = maxLevel;
  detail.questId = 0;
  detail.text = text;
  for (auto it = m_intros.begin(); it != m_intros.end(); ++it) {
    if (type == it->second.type) {
      it->second.details.try_emplace(id, std::as_const(detail));
      break;
    }
  }

  return std::make_pair(true, "good");
}

// OFFSET: 0x00666220
// FUNCTION: fn_05249
std::pair<bool, std::string> CAdventureGuideMgr::InsertIntroContents(int id, std::string_view title, std::string_view text) {
  Guide_Intro::Contents entry;
  entry.first = title;
  entry.second = text;
  introPage.texts.try_emplace(id, std::as_const(entry));
  return std::make_pair(true, "good");
}

// OFFSET: 0x00666540
// FUNCTION: fn_05250
std::pair<bool, std::string> CAdventureGuideMgr::InsertGuideMenu(int type, int id, std::string_view name, std::string_view text) {
  if (type != id) {
    return std::make_pair(false, "GuideType Error");
  }

  AdventureGuideIntro intro;
  intro.title = name;
  intro.text = text;
  intro.type = type;
  m_intros.try_emplace(id, std::as_const(intro));
  return std::make_pair(true, "good");
}

// OFFSET: 0x00666860
// FUNCTION: fn_05251
std::pair<bool, std::string> CAdventureGuideMgr::InsertMonsterContents(std::string_view name, int minLevel, int maxLevel) {
  AdventureGuideEpisodeInfo info;
  info.minLevel = minLevel;
  info.maxLevel = maxLevel;
  m_episodes.emplace_back(std::make_pair(name.data(), info));
  return std::make_pair(true, "good");
}

// OFFSET: 0x00666A50
// FUNCTION: fn_05252
std::pair<bool, std::string> CAdventureGuideMgr::InsertMonsterReward(std::string_view name, std::string_view text) {
  if (m_episodes.empty()) {
    return std::make_pair(false, "Contents Empty");
  }

  AdventureGuideEpisode& episode = m_episodes.back();
  const std::string_view episodeName = m_episodes.back().name;
  if (name != episodeName) {
    return FailedResult(FormatOwnedString("[%s] cannot be find", name));
  }

  auto& values = episode.info.values;
  values.emplace_back(text.data());
  return std::make_pair(true, "good");
}

std::pair<bool, std::string>
// OFFSET: 0x00666C00
// FUNCTION: fn_05253
CAdventureGuideMgr::InsertQuestContents(int id, int menu, int minLevel, int maxLevel, bool flag, std::string_view first, std::string_view second) {
  AdventureGuideContents contents;
  contents.minLevel = minLevel;
  contents.maxLevel = maxLevel;
  contents.questId = 0;
  contents.flag = flag;
  contents.first = first;
  contents.second = second;
  questContents[menu].rows.try_emplace(id, std::as_const(contents));
  return std::make_pair(true, "good");
}

// OFFSET: 0x00666E70
// FUNCTION: fn_05254
std::pair<bool, std::string> CAdventureGuideMgr::InsertQuestReward(int id, std::string_view text) {
  const auto it = std::find_if(questContents.begin(), questContents.end(), [id](const auto& entry) {
    return entry.second.rows.end() != entry.second.rows.find(id);
  });
  if (questContents.end() == it) {
    return FailedResult(FormatOwnedString("[%d] cannot be find", id));
  }

  it->second.rows[id].values.emplace_back(text.data());
  return std::make_pair(true, "good");
}

// OFFSET: 0x00667060
// FUNCTION: fn_05255
std::pair<bool, std::string> CAdventureGuideMgr::InsertQuestSubMenu(int id, int minLevel, int maxLevel, std::string_view text) {
  AdventureGuideDetail detail;
  detail.minLevel = minLevel;
  detail.maxLevel = maxLevel;
  detail.questId = 0;
  detail.text = text;
  for (auto it = m_intros.begin(); it != m_intros.end(); ++it) {
    if (it->second.type == ADVENTURE_GUIDE_QUEST) {
      it->second.details.try_emplace(id, std::as_const(detail));
      break;
    }
  }

  return std::make_pair(true, "good");
}

// OFFSET: 0x00663470
// FUNCTION: fn_46608
bool CAdventureGuideMgr::CallGuideFunction(const std::string& function) {
  lua_State* state = m_lua.GetState();
  if (!state) {
    return false;
  }

  lua_getglobal(state, function.c_str());
  if (lua_pcall(state, 0, 2, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(state, -1), "CAdventureGuideMgr", MB_OK);
    return false;
  }

  if (lua_type(state, -2) != LUA_TBOOLEAN) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "1th argument must be boolean");
    return false;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "2th argument must be string");
    return false;
  }

  const bool ok = lua_toboolean(state, -2) != 0;
  const std::string message = lua_tostring(state, -1);
  if (!ok) {
    MessageBoxA(nullptr, message.c_str(), "CAdventureGuideMgr", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x00663BD0
// FUNCTION: fn_05239
bool CAdventureGuideMgr::Load() {
  m_lua.SetGlobal("InsertIntro", ::InsertIntro);
  m_lua.SetGlobal("InsertIntroContents", ::InsertIntroContents);
  m_lua.SetGlobal("InsertEpisode", ::InsertEpisode);
  m_lua.SetGlobal("InsertEpisodeSubMenu", ::InsertEpisodeSubMenu);
  m_lua.SetGlobal("InsertEpisodeContents", ::InsertEpisodeContents);
  m_lua.SetGlobal("InsertEpisodeReward", ::InsertEpisodeReward);
  m_lua.SetGlobal("InsertMonster", ::InsertMonster);
  m_lua.SetGlobal("InsertMonsterContents", ::InsertMonsterContents);
  m_lua.SetGlobal("InsertMonsterReward", ::InsertMonsterReward);
  m_lua.SetGlobal("InsertQuest", ::InsertQuest);
  m_lua.SetGlobal("InsertQuestSubMenu", ::InsertQuestSubMenu);
  m_lua.SetGlobal("InsertQuestContents", ::InsertQuestContents);
  m_lua.SetGlobal("InsertQuestReward", ::InsertQuestReward);
  m_lua.SetGlobal("InsertDungeon", ::InsertDungeon);
  m_lua.SetGlobal("InsertDungeonSubMenu", ::InsertDungeonSubMenu);
  m_lua.SetGlobal("InsertDungeonContents", ::InsertDungeonContents);
  m_lua.SetGlobal("InsertDungeonReward", ::InsertDungeonReward);
  m_lua.SetGlobal("InsertWeapon", ::InsertWeapon);
  m_lua.SetGlobal("InsertWeaponSubMenu", ::InsertWeaponSubMenu);
  m_lua.SetGlobal("InsertWeaponContents", ::InsertWeaponContents);
  m_lua.SetGlobal("InsertWeaponObtainGuide", ::InsertWeaponObtainGuide);
  m_lua.SetGlobal("InsertArmor", ::InsertArmor);
  m_lua.SetGlobal("InsertArmorSubMenu", ::InsertArmorSubMenu);
  m_lua.SetGlobal("InsertArmorContents", ::InsertArmorContents);
  m_lua.SetGlobal("InsertArmorObtainGuide", ::InsertArmorObtainGuide);

  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\AdventureGuide_F.lub")) {
    return false;
  }
  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\Guide_Intro.lub")) {
    return false;
  }
  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\Guide_Episode.lub")) {
    return false;
  }
  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\Guide_Monster.lub")) {
    return false;
  }
  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\Guide_Quest.lub")) {
    return false;
  }
  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\Guide_Dungeon.lub")) {
    return false;
  }
  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\Guide_Weapon.lub")) {
    return false;
  }
  if (!m_lua.LoadFile("luafiles514\\Lua Files\\AdventureGuide\\Guide_Armor.lub")) {
    return false;
  }

  if (!CallGuideFunction("main")) {
    return false;
  }

  m_episodes.sort([](const AdventureGuideEpisode& lhs, const AdventureGuideEpisode& rhs) {
    return lhs.info.minLevel < rhs.info.minLevel;
  });
  return true;
}

// OFFSET: 0x00667200
// FUNCTION: fn_05256
bool CAdventureGuideMgr::IsAvailable(int type, int id) {
  switch (type) {
  case ADVENTURE_GUIDE_EPISODE: {
    const std::optional<std::map<int, AdventureGuideContents>*> found = FindMapped(this->episodeContents, id);
    if (!found) {
      return true;
    }
    return std::any_of((*found)->begin(), (*found)->end(), [](const auto& entry) {
      return entry.second.IsAvailable();
    });
  }
  case ADVENTURE_GUIDE_DUNGEON: {
    const std::optional<std::map<int, AdventureGuideContents>*> found = FindMapped(this->dungeonContents, id);
    if (!found) {
      return true;
    }
    return std::any_of((*found)->begin(), (*found)->end(), [](const auto& entry) {
      return entry.second.IsAvailable();
    });
  }
  case ADVENTURE_GUIDE_QUEST: {
    const std::optional<std::map<int, AdventureGuideContents>*> found = FindMapped(this->questContents, id);
    if (!found) {
      return true;
    }
    return std::any_of((*found)->begin(), (*found)->end(), [](const auto& entry) {
      return entry.second.IsAvailable();
    });
  }
  case ADVENTURE_GUIDE_ITEM: {
    const std::optional<std::map<int, AdventureGuideEntry>*> found = FindMapped(this->itemEntries, id);
    if (!found) {
      return true;
    }
    return std::any_of((*found)->begin(), (*found)->end(), [](const auto& entry) { return entry.second.IsAvailable(entry.first); });
  }
  case ADVENTURE_GUIDE_EQUIPMENT: {
    const std::optional<std::map<int, AdventureGuideEntry>*> found = FindMapped(this->equipmentEntries, id);
    if (!found) {
      return true;
    }
    return std::any_of((*found)->begin(), (*found)->end(), [](const auto& entry) { return entry.second.IsAvailable(entry.first); });
  }
  default:
    return true;
  }
}

// OFFSET: 0x00667510
// FUNCTION: fn_05257
bool AdventureGuideEntry::IsAvailable(int itemId) const {
  if (this->minLevel > g_session.m_level || g_session.m_level > this->maxLevel) {
    return false;
  }

  int code = 0;
  g_session.m_hotkeyScript->Call("GetEquipJob", "d>d", itemId, &code);
  return CJobCodeForItem::GetInstance()->IsJobAllowed(static_cast<JobId>(g_session.m_job), code);
}
