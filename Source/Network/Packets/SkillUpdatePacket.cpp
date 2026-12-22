#include "Client/Mode/CGameMode.h"
#include "Network/Packets/PacketId.h"
#include "Client/Session/Session.h"

#pragma pack(push, 1)
struct PACKET_ZC_SKILLINFO_UPDATE {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t skillId;
  /* 0004 */ std::int16_t level;
  /* 0006 */ std::int16_t spCost;
  /* 0008 */ std::int16_t range;
  /* 000A */ std::uint8_t upgradable;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_SKILLINFO_UPDATE) == 0xB);

// OFFSET: 0x00D42AA0
// FUNCTION: fn_21829
void CGameMode::ApplySkillUpdatePacket(const void* packet) {
  this->isReqUpgradeSkillLevel = 0;

  const auto* update = static_cast<const PACKET_ZC_SKILLINFO_UPDATE*>(packet);
  CSkillInfo value;

  if (update->packetType == ID_ZC_SKILLINFO_UPDATE) {
    value = g_session.m_skillBundle.Lookup(update->skillId);
  } else if (update->packetType == ID_ZC_HOSKILLINFO_UPDATE) {
    value = g_session.LookupHomunSkill(update->skillId);
  } else if (update->packetType == ID_ZC_MER_SKILLINFO_UPDATE) {
    value = g_session.LookupMercSkill(update->skillId);
  }

  value.id = update->skillId;
  value.level = update->level;
  value.spCost = update->spCost;
  value.upgradable = update->upgradable;
  value.range = update->range;
  value.apCost = value.UseApAmount(update->level);
  g_session.m_skillBundle.ApplyLevelChange(value);

  if (update->packetType == ID_ZC_SKILLINFO_UPDATE) {
    g_session.UpdateSkill(value, 1, 0);
  } else if (update->packetType == ID_ZC_HOSKILLINFO_UPDATE) {
    g_session.UpdateHomunSkill(value, 1);
  } else if (update->packetType == ID_ZC_MER_SKILLINFO_UPDATE) {
    g_session.UpdateMercSkill(value, 1);
  }
}

// OFFSET: 0x00D06AF0
// FUNCTION: fn_21577
void CGameMode::ReceiveLearnedSkill(
  std::uint16_t id, std::int16_t level, int type, std::uint8_t upgradable, std::int16_t spCost, std::int16_t range, std::int16_t learnedLevel
) {
  CSkillInfo value;
  value.type = type;
  value.id = id;
  value.level = level;
  value.upgradable = upgradable;
  value.name = value.IdName();
  value.spCost = spCost;
  value.range = range;
  value.learnedLevel = learnedLevel;
  value.apCost = value.UseApAmount(level);

  g_session.m_skillBundle.RecordLevelChange(value);
  if (value.id == 336) {
    g_session.adoptionSkillAvailable = 1;
  }

  g_session.UpdateSkill(value, 1, 0);
}
