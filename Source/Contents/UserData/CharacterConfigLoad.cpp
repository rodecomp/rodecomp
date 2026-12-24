#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/UserData/CharacterLinkedUserDataMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Async/AsyncDiagnostic.h"

#include <json/reader.h>
#include <json/value.h>

namespace {
  enum CharacterConfigLoadResult : int {
    CHARACTER_CONFIG_LOAD_SUCCESS = 1,
    CHARACTER_CONFIG_LOAD_USE_LOCAL_DEFAULTS = 4,
  };
}

// OFFSET: 0x005E5FD0
// FUNCTION: fn_03925
std::string CCharacterLinkedUserDataMgr::LoadUrl() const {
  return this->m_loadUrl;
}

// OFFSET: 0x005E6090
// FUNCTION: fn_03927
void CCharacterLinkedUserDataMgr::CompleteLoad(
  AsyncDiagnostic diagnostic, std::uint32_t accountId, std::uint32_t characterId, std::string worldName, std::string response
) {
  if (!std::get<0>(diagnostic)) {
    return;
  }

  Json::Value root;
  Json::Reader reader;

  if (!reader.parse(std::string(response.c_str()), root, true)) {
    return;
  }

  switch (root["Type"].asInt()) {
  case CHARACTER_CONFIG_LOAD_SUCCESS: {
    this->LoadUseSkillLevels(root["data"]);
    this->LoadHomunculusSkillLevels(root["data"]);

    this->LoadItemComparison(root["data"]);
    this->LoadSortPrivateTab(root["data"]);

    this->LoadNormalItemSlots(root["data"]);
    this->m_loaded = true;
    break;
  }
  case CHARACTER_CONFIG_LOAD_USE_LOCAL_DEFAULTS:
    g_windowMgr.LoadSkillUseLevelRegistry();
    g_session.SetOption(SESSION_OPTION_SAVE_USESKILL_LEVELS, 1);
    g_session.SetOption(SESSION_OPTION_SAVE_HOMUNSKILL_LEVELS, 1);
    this->m_loaded = true;
    break;
  }

  this->m_accountId = accountId;
  this->m_characterId = characterId;
  this->m_worldName = worldName;
}

// OFFSET: 0x005E6E20
// FUNCTION: fn_03932
void CCharacterLinkedUserDataMgr::Load(std::uint32_t accountId, std::uint32_t characterId, std::string worldName) {
  if (accountId == 0 || characterId == 0) {
    return;
  }

  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  manager->LoadCharacter(
    accountId, characterId, worldName, this->LoadUrl(), std::string(g_session.m_webAuthToken, 16)
  );
}

// OFFSET: 0x005E6550
// FUNCTION: fn_48978
void CCharacterLinkedUserDataMgr::LoadItemComparison(Json::Value& data) {
  const Json::Value comparison = data["ItemComparison"];
  g_serviceOptions.Set(TT_ITEM_COMPARE_ON_OFF, comparison.isNull() ? true : comparison.asBool());
}

// OFFSET: 0x005E6980
// FUNCTION: fn_48979
void CCharacterLinkedUserDataMgr::LoadSortPrivateTab(Json::Value& data) {
  const Json::Value sorting = data["SortPrivateTab"];
  g_session.m_sortPrivateTab = sorting.isNull() ? false : sorting.asBool();
}
