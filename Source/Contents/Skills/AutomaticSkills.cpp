#include "Contents/Skills/AutomaticSkills.h"
#include "Contents/Skills/SkillId.h"
#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"

#include <cstdint>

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

