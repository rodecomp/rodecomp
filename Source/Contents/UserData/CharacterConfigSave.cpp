#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/UserData/CharacterLinkedUserDataMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Contents/Skills/PlayerSkillBundle.h"
#include "Contents/Configuration/ServiceOptions.h"

#include <json/value.h>
#include <json/writer.h>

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

  if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_SAVE_USESKILL_LEVELS)) != 0) {
    this->SaveUseSkillLevel(data);
  }

  if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_SAVE_HOMUNSKILL_LEVELS)) != 0) {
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
  mgr->SaveCharacter(this->m_accountId, this->m_characterId, this->m_worldName, this->SaveUrl(),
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

namespace {
#pragma pack(push, 1)
  struct PACKET_CZ_USE_SKILL_START {
    /* 0000 */ std::int16_t packetType;
    /* 0002 */ std::int16_t skillId;
    /* 0004 */ std::int16_t level;
    /* 0006 */ std::uint32_t targetId;
  };

  struct PACKET_CZ_USE_SKILL_END {
    /* 0000 */ std::int16_t packetType;
    /* 0002 */ std::uint16_t skillId;
  };
#pragma pack(pop)

  static_assert(sizeof(PACKET_CZ_USE_SKILL_START) == 10);
  static_assert(sizeof(PACKET_CZ_USE_SKILL_END) == 4);

  // INLINED
  void Cancel(std::int16_t id, int option) {
    const PACKET_CZ_USE_SKILL_END packet = {ID_CZ_USE_SKILL_END, static_cast<std::uint16_t>(id)};
    GetRagConnection().Send(sizeof(packet), &packet);
    g_session.SetOption(option, 0);
  }
}

// OFFSET: 0x007AF3C0
// FUNCTION: fn_46708
int AutomaticSkills::ActiveOption(int id) const {
  switch (static_cast<std::uint16_t>(id)) {
  case GC_ROLLINGCUTTER:
    return SESSION_OPTION_ROLLINGCUTTER_ACTIVE;
  case KR_CHOP_CHOP:
    return SESSION_OPTION_CHOP_CHOP_ACTIVE;
  case AT_FURIOS_STORM:
    return SESSION_OPTION_FURIOS_STORM_ACTIVE;
  default:
    return -1;
  }
}

// OFFSET: 0x007AF440
// FUNCTION: fn_46709
void AutomaticSkills::RegisterSkills() {
  this->m_ids.insert(GC_ROLLINGCUTTER);
  this->m_ids.insert(AT_FURIOS_STORM);
  this->m_ids.insert(KR_CHOP_CHOP);
}

// OFFSET: 0x007AEEE0
// FUNCTION: fn_09148
AutomaticSkills::AutomaticSkills() {
  RegisterSkills();
}

// OFFSET: 0x007AF130
// FUNCTION: fn_09149
AutomaticSkills::~AutomaticSkills() {
  this->DisableAll();
}

// OFFSET: 0x007AF490
// FUNCTION: fn_09152
bool AutomaticSkills::Contains(int id) const {
  return this->m_ids.find(static_cast<std::uint16_t>(id)) != this->m_ids.end();
}

// OFFSET: 0x007AF400
// FUNCTION: fn_09151
int AutomaticSkills::CancelOption(int id) const {
  switch (static_cast<std::uint16_t>(id)) {
  case GC_ROLLINGCUTTER:
    return SESSION_OPTION_ROLLINGCUTTER_CANCEL;
  case KR_CHOP_CHOP:
    return SESSION_OPTION_CHOP_CHOP_CANCEL;
  case AT_FURIOS_STORM:
    return SESSION_OPTION_FURIOS_STORM_CANCEL;
  default:
    return -1;
  }
}

// OFFSET: 0x007AF2A0
// FUNCTION: fn_09150
void AutomaticSkills::DisableAll() {
  g_session.automaticSkillHotkey = 0;

  for (int id : this->m_ids) {
    this->Disable(static_cast<std::int16_t>(id));
  }
}

// OFFSET: 0x007AF4E0
// FUNCTION: fn_48889
void AutomaticSkills::Disable(std::int16_t id) {
  const int option = ActiveOption(id);
  if (static_cast<int>(g_session.m_options.Get(option)) == 0) {
    return;
  }
  const PACKET_CZ_USE_SKILL_END packet = {ID_CZ_USE_SKILL_END, static_cast<std::uint16_t>(id)};
  GetRagConnection().Send(sizeof(packet), &packet);
  g_session.SetOption(option, 0);
}

// OFFSET: 0x007AF590
// FUNCTION: fn_09153
void AutomaticSkills::Use(std::int16_t id, std::int16_t level, std::uint32_t target) {
  const PACKET_CZ_USE_SKILL_START packet = {ID_CZ_USE_SKILL_START, id, level, target};
  GetRagConnection().Send(sizeof(packet), &packet);
  const int cancel = this->CancelOption(id);

  if (static_cast<int>(g_session.m_options.Get(cancel)) != 0) {
    Cancel(id, cancel);
  } else {
    g_session.automaticSkillHotkey = g_session.m_currentHotkey;
    g_session.SetOption(ActiveOption(id), 1);
  }
}

namespace {
#pragma pack(push, 1)
struct ActionRequestPacket {
  std::int16_t opcode;
  std::uint32_t aid;
  std::uint32_t target;
  unsigned char action;
};
#pragma pack(pop)

static_assert(sizeof(ActionRequestPacket) == 11);
}

// OFFSET: 0x00D9EAF0
// FUNCTION: fn_22335
int AiHomunAttack(lua_State* state) {
  if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_ENTER_PENDING)) > 0) {
    return 0;
  }

  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  std::uint32_t target = static_cast<std::uint32_t>(luaL_checknumber(state, 2));
  if (!g_session.IsHomunAid(aid) || (g_session.m_mercenaryAid != 0 && g_session.IsMercenaryAid(target))) {
    return 0;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGameActor* actor = mode->scene->GetGameActorByAID(aid);
  CGameActor* targetActor = mode->scene->GetGameActorByAID(target);
  if (
    !actor || !targetActor || IsInvisible(targetActor->GetStateFlags()) || IsHiding(targetActor->GetStateFlags()) || IsCloaking(targetActor->GetStateFlags())
  ) {
    return 0;
  }

  // GLOBAL: gl_24908
  static std::uint32_t lastHomunAttackTime;
  if (g_session.m_homunStats[7] + lastHomunAttackTime < timeGetTime()) {
    ActionRequestPacket packet;
    packet.opcode = ID_CZ_REQUEST_ACTNPC;
    packet.aid = aid;
    packet.target = target;
    packet.action = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.opcode), &packet);
    lastHomunAttackTime = timeGetTime();
  }

  return 0;
}

