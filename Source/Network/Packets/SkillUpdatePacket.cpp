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

// OFFSET: 0x00E07540
// FUNCTION: fn_23746
bool CSession::UpdateSkill(const CSkillInfo& value, unsigned char notify, unsigned char updateType) {
  {
    CSkillInfo snapshot(value);
    const auto update = [](CSkillInfo& target, const CSkillInfo& source, bool copyType, bool copyLearnedLevel) {
      target.level = source.level;
      target.spCost = source.spCost;
      target.range = source.range;
      target.upgradable = source.upgradable;

      if (copyType) {
        target.type = source.type;
      }

      if (copyLearnedLevel) {
        target.learnedLevel = source.learnedLevel;
      }

      target.apCost = source.apCost;
    };

    bool known = true;
    if (CSkillInfo* grouped = this->m_skillBundle.FindTreeSkill(snapshot.id)) {
      update(*grouped, snapshot, true, true);
    } else if (!snapshot.available) {
      known = false;
    } else if (CSkillInfo* extra = this->m_skillBundle.FindExtra(snapshot.id)) {
      update(*extra, snapshot, true, false);
    } else if (snapshot.available) {
      snapshot.treePosition = -1;
      snapshot.canPlanLevel = 0;
      this->m_skillBundle.AddExtra(snapshot);
    }

    if (known) {
      if (CSkillInfo::UsesLevel(snapshot.id) && snapshot.level != 0) {
        const int saved = this->UseLevel(snapshot.id);
        if (saved <= 0 || saved > snapshot.level) {
          this->m_skillBundle.SetUseLevel(snapshot.id, snapshot.level);
        }
      }
    }
  }

  if (CSkillInfo* existing = this->m_skillBundle.Find(value.id)) {
    existing->level = value.level;
    existing->spCost = value.spCost;
    existing->range = value.range;
    existing->upgradable = value.upgradable;

    existing->type = updateType == 1 ? value.type : existing->type;
    existing->learnedLevel = value.learnedLevel;
    existing->apCost = value.apCost;
    if (notify == 1) {
      this->NotifySkillWindows();
    }

    return false;
  }

  this->m_skillBundle.Add(value);
  if (notify != 0) {
    this->NotifySkillWindows();
  }

  return true;
}
