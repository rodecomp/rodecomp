#include "Client/Session/Session.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Session/Session.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/UserData/CharacterLinkedUserDataMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Contents/Skills/PlayerSkillBundle.h"
#include "Contents/Configuration/ServiceOptions.h"

#include <json/value.h>
#include <json/writer.h>

// OFFSET: 0x00DE0E40
// FUNCTION: fn_23474
int CSession::UseLevel(int id) const {
  const auto key = static_cast<std::uint32_t>(id);

  if (key - 1u <= 0x1F3D) {
    return this->m_skillBundle.skillValues[key];
  }

  if (id > 10000) {
    return this->extendedSkillLevels[key - 10000u];
  }

  if (this->IsHomunculusSkill(key)) {
    const int index = id - 8000;

    if (index > -1) {
      return this->m_homunSkillLevels[index];
    }
  }

  return 0;
}

namespace {

struct UseSkillLevelAppender {
  Json::Value* values;

  // INLINED
  bool operator()(const CSkillInfo& skill) const {
    const int level = g_session.UseLevel(skill.id);
    if (level != 0) {
      Json::Value value;
      value["SKID"] = skill.id;
      value["SKLv"] = level;
      this->values->append(value);
    }

    return true;
  }
};

}

// OFFSET: 0x005E7AE0
// FUNCTION: fn_03940
template <> bool std::_Func_impl_no_alloc<UseSkillLevelAppender, bool, const CSkillInfo&>::_Do_call(const CSkillInfo& skill) {
  return this->_Callee(skill);
}

// OFFSET: 0x005E6030
// FUNCTION: fn_03926
std::string CCharacterLinkedUserDataMgr::SaveUrl() const {
  return this->m_saveUrl;
}

// OFFSET: 0x005E6EF0
// FUNCTION: fn_03933
void CCharacterLinkedUserDataMgr::Save() {
  if (!this->m_loaded) {
    return;
  }

  Json::Value root;
  Json::Value data;

  if (static_cast<int>(g_session.m_options.Get(7)) != 0) {
    this->SaveUseSkillLevel(data);
  }

  if (static_cast<int>(g_session.m_options.Get(8)) != 0) {
    this->SaveHomunSkillLevel(data);
  }

  this->SaveItemComparison(data);
  this->SaveSortPrivateTab(data);
  this->ExportNormalItemSlots(data);

  if (data.isNull() == true) {
    return;
  }

  root["data"] = data;
  Json::StyledWriter writer;
  const std::string response = writer.write(root);
  CAsyncWorkMgr* mgr = g_asyncWorkMgr;
  mgr->SaveCharacter(this->m_accountId, this->m_characterId, this->m_accountName, this->SaveUrl(),
                     std::string(g_session.m_webAuthToken, 16), response);

  ++this->m_pendingSaves;
}

// OFFSET: 0x005E73E0
// FUNCTION: fn_48973
void CCharacterLinkedUserDataMgr::SaveHomunSkillLevel(Json::Value& data) {
  Json::Value values;

  for (auto skillIt = g_session.m_homunSkills.begin(); skillIt != g_session.m_homunSkills.end(); ++skillIt) {
    const CSkillInfo& skill = *skillIt;
    const int level = g_session.HomunSkillLevel(skill.id);

    if (level != 0) {
      Json::Value value;
      value["HomunSKID"] = skill.id;
      value["HomunSKLv"] = level;
      values.append(value);
    }
  }

  data["HomunSkillInfo"] = values;
}

// OFFSET: 0x005E7520
// FUNCTION: fn_48974
void CCharacterLinkedUserDataMgr::SaveItemComparison(Json::Value& data) {
  data["ItemComparison"] = g_serviceOptions.Get(TT_ITEM_COMPARE_ON_OFF);
}

// OFFSET: 0x005E7830
// FUNCTION: fn_48976
void CCharacterLinkedUserDataMgr::SaveSortPrivateTab(Json::Value& data) {
  data["SortPrivateTab"] = g_session.m_sortPrivateTab;
}

// OFFSET: 0x005E78C0
// FUNCTION: fn_48977
void CCharacterLinkedUserDataMgr::SaveUseSkillLevel(Json::Value& data) {
  Json::Value values;

  g_session.m_skillBundle.ForEachGrouped(UseSkillLevelAppender{&values});
  data["UseSkillInfo"] = values;
}
