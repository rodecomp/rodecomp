#include "Contents/ClientState.h"
#include "Contents/Jobs/JobId.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/ReplayChunkTag.h"

#include "Client/Mode/CGameMode.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/World/World.h"
#include "UI/EntryQueue/UIEntryQueueWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Items/UIEquipWnd.h"
#include "Contents/Items/ItemType.h"

namespace {
#pragma pack(push, 1)
  struct ReplayModifiedItemSkillMapRecord {
    /* 0000 */ std::int16_t reserved;
    /* 0002 */ char name[16];
    /* 0012 */ int listId;
  };
#pragma pack(pop)

  struct ReplayModifiedItemSkillEntryRecord {
    // INLINED
    ReplayModifiedItemSkillEntryRecord() = default;
    // INLINED
    ReplayModifiedItemSkillEntryRecord(int listId, unsigned int index, int itemId, int first, int second)
      : listId(listId), index(index), itemId(itemId), first(first), second(second) {}

    /* 0000 */ int listId = 0;
    /* 0004 */ unsigned int index = 0;
    /* 0008 */ int itemId = 0;
    /* 000C */ int first = 0;
    /* 0010 */ int second = 0;
  };

  struct ReplayModifiedItemSkillFlagRecord {
    /* 0000 */ int listId = 0;
    /* 0004 */ char flag = 0;
  };
}

#pragma pack(push, 1)
struct ReplayStatusPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint16_t status;
  /* 0004 */ std::uint32_t accountId;
  /* 0008 */ unsigned char enabled;
  /* 0009 */ std::uint32_t remaining;
  /* 000D */ std::uint32_t total;
  /* 0011 */ std::uint32_t mode;
  /* 0015 */ unsigned char padding_0015[8];
};

struct ReplayMapPropertyPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::int16_t type;
};

struct ReplaySkillInfo {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ int type;
  /* 0006 */ std::int16_t level;
  /* 0008 */ std::int16_t spCost;
  /* 000A */ std::int16_t range;
  /* 000C */ char name[24];
  /* 0024 */ unsigned char upgradable;
};

struct ReplaySkillInfoListHeader {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint16_t bytes;
};
#pragma pack(pop)

static_assert(sizeof(ReplaySkillInfo) == 0x25);
static_assert(sizeof(ReplaySkillInfoListHeader) == 4);
static_assert(sizeof(ReplayStatusPacket) == 29);
static_assert(sizeof(ReplayMapPropertyPacket) == 4);
static_assert(offsetof(ReplayStatusPacket, mode) == 17);

// OFFSET: 0x00E30A90
// FUNCTION: fn_24171
std::vector<unsigned char> MessengerMember::Serialize() const {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_VALID, &this->valid, sizeof(this->valid)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_ACCOUNT_ID, &this->accountId, sizeof(this->accountId)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_CHARACTER_ID, &this->characterId, sizeof(this->characterId)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_ROLE, &this->role, sizeof(this->role)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_OFFLINE, &this->offline, sizeof(this->offline)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_COLOR, &this->color, sizeof(this->color)));
  AppendBytes(records, BuildReplayTaggedRecord(MESSENGER_MEMBER_RECORD_NAME, this->name.c_str(), this->name.size()));
  AppendBytes(records, BuildReplayTaggedRecord(MESSENGER_MEMBER_RECORD_MAP, this->map.c_str(), this->map.size()));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E31240
// FUNCTION: fn_24172
std::vector<char> BuildSkillInfoListPacket(int id, const std::list<CSkillInfo>& skills) {
  const int bytes = static_cast<int>(skills.size()) * sizeof(ReplaySkillInfo) + sizeof(ReplaySkillInfoListHeader);
  std::vector<char> packet(bytes, 0);
  ReplaySkillInfoListHeader* header = reinterpret_cast<ReplaySkillInfoListHeader*>(packet.data());
  header->id = static_cast<std::uint16_t>(id);
  header->bytes = static_cast<std::uint16_t>(bytes);
  int index = 0;
  for (auto it = skills.begin(); it != skills.end(); ++it) {
    ReplaySkillInfo& record = reinterpret_cast<ReplaySkillInfo*>(header + 1)[index];
    record.id = static_cast<std::uint16_t>(it->id);
    record.type = it->type;
    record.level = static_cast<std::int16_t>(it->level);
    record.spCost = static_cast<std::int16_t>(it->spCost);
    record.upgradable = it->upgradable != 0;
    record.range = static_cast<std::int16_t>(it->range);
    const char* name = it->name;
    std::memcpy(record.name, name, (std::min)(sizeof(record.name), std::strlen(name)));
    record.name[sizeof(record.name) - 1] = 0;
    ++index;
  }
  return packet;
}

// OFFSET: 0x00E3DBA0
// FUNCTION: fn_24195
std::vector<unsigned char> CSession::BuildEntryQueueReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_BEGIN, nullptr, 0));
  if (g_entryQueueMgr->current != nullptr) {
    const int id = g_entryQueueMgr->current->id;
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_ID, &id, sizeof(id)));
  }
  const unsigned char ready = g_entryQueueMgr->ready;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_READY, &ready, sizeof(ready)));
  std::string text = g_entryQueueMgr->queueName.text;
  if (text.size() != 0) {
    AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_NAME, text.c_str(), text.size()));
  }
  text = g_entryQueueMgr->characterName.text;
  if (text.size() != 0) {
    AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_CHARACTER_NAME, text.c_str(), text.size()));
  }
  if (UIEntryQueueWnd* window = dynamic_cast<UIEntryQueueWnd*>(g_windowMgr.LookupWindow(WID_JOINTO_BATTLEFIELDWND))) {
    const int selected = window->SelectedIndex();
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_SELECTION, &selected, sizeof(selected)));
  }
  if (UIEntryQueueStandByWnd* window = dynamic_cast<UIEntryQueueStandByWnd*>(g_windowMgr.LookupWindow(WID_ENTRYQUEUESTANDBYWND))) {
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_WAITING, &window->m_waiting, sizeof(window->m_waiting)));
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_RANKING, &window->m_ranking, sizeof(window->m_ranking)));
    AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_STAND_BY_NAME, window->m_queueName.c_str(), window->m_queueName.size()));
  }
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E3E460
// FUNCTION: fn_24196
std::vector<char> CSession::BuildCartReplayPacket() {
  std::vector<char> packet(29, 0);
  auto* data = reinterpret_cast<ReplayStatusPacket*>(packet.data());
  data->id = ID_ZC_MSG_STATE_CHANGE3;
  data->status = 0x2A1;
  data->remaining = 9999;
  data->accountId = this->m_aid;
  data->enabled = 1;
  data->total = 9999;
  data->mode = this->cartType;
  return packet;
}

// OFFSET: 0x00E3E550
// FUNCTION: fn_24197
std::vector<unsigned char> CSession::BuildCharacterReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_AID, &this->m_aid, sizeof(this->m_aid)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_GID, &this->m_gid, sizeof(this->m_gid)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_VALUE_0, &this->replayCharacterValues[0], sizeof(this->replayCharacterValues[0])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_VALUE_1, &this->replayCharacterValues[1], sizeof(this->replayCharacterValues[1])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB, &this->m_job, sizeof(this->m_job)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EXP, &this->m_exp, 8));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_LEVEL, &this->m_level, sizeof(this->m_level)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT, &this->m_statusPoint, sizeof(this->m_statusPoint)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_NEXT_EXP, &this->m_nextExp, 8));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB_LEVEL, &this->m_jobLevel, sizeof(this->m_jobLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SKILL_POINT, &this->m_skillPoint, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_GUILD_SKILL_POINT, &this->m_guildSkillPoint, sizeof(this->m_guildSkillPoint)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HOMUN_SKILL_POINT, &this->m_homunSkillPoint, sizeof(this->m_homunSkillPoint)));
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MERCENARY_SKILL_POINT, &this->m_mercenarySkillPoint, sizeof(this->m_mercenarySkillPoint))
  );
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_0, &this->m_standardStats[0], sizeof(this->m_standardStats[0])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_1, &this->m_standardStats[1], sizeof(this->m_standardStats[1])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_2, &this->m_standardStats[2], sizeof(this->m_standardStats[2])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_3, &this->m_standardStats[3], sizeof(this->m_standardStats[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_4, &this->m_standardStats[4], sizeof(this->m_standardStats[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_5, &this->m_standardStats[5], sizeof(this->m_standardStats[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_0, &this->m_statusPointCost[0], sizeof(this->m_statusPointCost[0])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_1, &this->m_statusPointCost[1], sizeof(this->m_statusPointCost[1])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_2, &this->m_statusPointCost[2], sizeof(this->m_statusPointCost[2])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_3, &this->m_statusPointCost[3], sizeof(this->m_statusPointCost[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_4, &this->m_statusPointCost[4], sizeof(this->m_statusPointCost[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_5, &this->m_statusPointCost[5], sizeof(this->m_statusPointCost[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ASPD, &this->m_aspd, sizeof(this->m_aspd)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ATK1, &this->m_atk1, sizeof(this->m_atk1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MDEF1, &this->m_mdef1, sizeof(this->m_mdef1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PLUS_ASPD, &this->m_plusAspd, sizeof(this->m_plusAspd)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_DEF1, &this->m_def1, sizeof(this->m_def1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_DEF2, &this->m_def2, sizeof(this->m_def2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ATK2, &this->m_atk2, sizeof(this->m_atk2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MATK1, &this->m_matk1, sizeof(this->m_matk1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MATK2, &this->m_matk2, sizeof(this->m_matk2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MDEF2, &this->m_mdef2, sizeof(this->m_mdef2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HIT, &this->m_hit, sizeof(this->m_hit)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_FLEE1, &this->m_flee1, sizeof(this->m_flee1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CRITICAL, &this->m_critical, sizeof(this->m_critical)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_FLEE2, &this->m_flee2, sizeof(this->m_flee2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIPPED_ARROW_INDEX, &this->equippedArrowIndex, sizeof(this->equippedArrowIndex)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ZENY, &this->m_zeny, sizeof(this->m_zeny)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MOVE_SPEED, &this->m_moveSpeed, sizeof(this->m_moveSpeed)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MANNER, &this->m_manner, sizeof(this->m_manner)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_NEXT_JOB_EXP, &this->m_nextJobExp, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB_EXP, &this->m_jobExp, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_KARMA, &this->m_karma, sizeof(this->m_karma)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MONSTER_SNAP_ENABLED, &this->monsterSnapEnabled, sizeof(this->monsterSnapEnabled)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CLIENT_TIME_OFFSET, &this->m_clientTimeOffset, sizeof(this->m_clientTimeOffset)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CHARACTER_FLAGS, &this->m_characterFlags, sizeof(this->m_characterFlags)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HEAD, &this->m_head, sizeof(this->m_head)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_WEAPON_LOOK, &this->m_weaponLook, sizeof(this->m_weaponLook)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SHIELD, &this->m_shield, sizeof(this->m_shield)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BODY_PALETTE, &this->m_bodyPalette, sizeof(this->m_bodyPalette)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HEAD_PALETTE, &this->m_headPalette, sizeof(this->m_headPalette)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ACCESSORY, &this->m_accessory, sizeof(this->m_accessory)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ACCESSORY2, &this->m_accessory2, sizeof(this->m_accessory2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ACCESSORY3, &this->m_accessory3, sizeof(this->m_accessory3)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BODY_STATE, &this->m_bodyState, sizeof(this->m_bodyState)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HEALTH_STATE, &this->m_healthState, sizeof(this->m_healthState)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB_FLAGS, &this->m_jobFlags, sizeof(this->m_jobFlags)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ROBE, &this->m_robe, sizeof(this->m_robe)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_0, &this->m_equipViewLook[0], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_1, &this->m_equipViewLook[1], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_2, &this->m_equipViewLook[2], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_3, &this->m_equipViewLook[3], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_4, &this->m_equipViewLook[4], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_5, &this->m_equipViewLook[5], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_6, &this->m_equipViewLook[6], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_7, &this->m_equipViewLook[7], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_8, &this->m_equipViewLook[8], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_NAME, this->m_equipViewName, 0x18));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PLAYER_TEAM, &this->playerTeam, 1));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SCORE1, &this->m_score1, sizeof(this->m_score1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SCORE2, &this->m_score2, sizeof(this->m_score2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CHAT_FONT, &this->chatFont, 1));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_COUNT, &this->cartCount, sizeof(this->cartCount)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_MAX_COUNT, &this->cartMaxCount, sizeof(this->cartMaxCount)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_WEIGHT, &this->cartWeight, sizeof(this->cartWeight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_MAX_WEIGHT, &this->cartMaxWeight, sizeof(this->cartMaxWeight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_VENDING_SLOT_COUNT, &this->m_vendingSlotCount, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BUYING_STORE_SLOT_COUNT, &this->m_buyingStoreSlotCount, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CHAT_TARGET, &this->m_chatTarget, sizeof(this->m_chatTarget)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_REPLAY_VALUE, &this->m_replayValue1093, sizeof(this->m_replayValue1093)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PARTY_EXP_SHARE, &this->partyExpShare, sizeof(this->partyExpShare)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PARTY_ITEM_COLLECT, &this->partyItemCollect, sizeof(this->partyItemCollect)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PARTY_ITEM_DISTRIBUTE, &this->partyItemDistribute, sizeof(this->partyItemDistribute)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STORE_TITLE, this->storeTitle.c_str(), this->storeTitle.size()));
  const unsigned char option = g_serviceOptions.Get(TT_SHOW_EMBLEM_ON_OFF);
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SHOW_EMBLEM, &option, sizeof(option)));
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ADOPTION_SKILL_AVAILABLE, &this->adoptionSkillAvailable, sizeof(this->adoptionSkillAvailable))
  );
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BODY_COSTUME, &this->m_bodyCostume, sizeof(this->m_bodyCostume)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EXTRA_INVENTORY_SLOTS, &this->extraInventorySlots, sizeof(this->extraInventorySlots)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E3FF30
// FUNCTION: fn_24198
std::vector<unsigned char> CSession::BuildStatsReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_STRENGTH_BONUS, &this->strengthBonus, sizeof(this->strengthBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_AGILITY_BONUS, &this->agilityBonus, sizeof(this->agilityBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_VITALITY_BONUS, &this->vitalityBonus, sizeof(this->vitalityBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_INTELLIGENCE_BONUS, &this->intelligenceBonus, sizeof(this->intelligenceBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_DEXTERITY_BONUS, &this->dexterityBonus, sizeof(this->dexterityBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_LUCK_BONUS, &this->luckBonus, sizeof(this->luckBonus)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_STORE_ITEM_LIMIT, &this->attackRange, sizeof(this->attackRange)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_WEIGHT, &this->m_weight, sizeof(this->m_weight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MAX_WEIGHT, &this->m_maxWeight, sizeof(this->m_maxWeight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_A, &this->randomStatIndexA, sizeof(this->randomStatIndexA)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_B, &this->randomStatIndexB, sizeof(this->randomStatIndexB)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_C, &this->randomStatIndexC, sizeof(this->randomStatIndexC)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_D, &this->randomStatIndexD, sizeof(this->randomStatIndexD)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_E, &this->randomStatIndexE, sizeof(this->randomStatIndexE)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_VALUES, this->randomStatValues, sizeof(this->randomStatValues)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_A, this->replayStatValuesA, sizeof(this->replayStatValuesA)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_B, this->replayStatValuesB, sizeof(this->replayStatValuesB)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_C, this->replayStatValuesC, sizeof(this->replayStatValuesC)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_D, this->replayStatValuesD, 0x30));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_HP, &this->hp, sizeof(this->hp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MAX_HP, &this->maxHp, sizeof(this->maxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_SP, &this->m_sp, sizeof(this->m_sp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MAX_SP, &this->m_maxSp, sizeof(this->m_maxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_PROHIBITION_TARGET, &this->m_prohibitionTarget, sizeof(this->m_prohibitionTarget)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_BATTLE_MODE, &this->battleMode, sizeof(this->battleMode)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_BATTLE_CHAT, &this->battleChat, sizeof(this->battleChat)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_BATTLE_MODE_DISABLED, &this->battleModeDisabled, sizeof(this->battleModeDisabled)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_SESSION_FLAG, &this->sessionFlag, sizeof(this->sessionFlag)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_WORLD_NAME, this->m_worldName.c_str(), this->m_worldName.size()));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MADOGEAR_TYPE, &this->madogearType, sizeof(this->madogearType)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E40C60
// FUNCTION: fn_24199
std::vector<unsigned char> CSession::BuildMessengerReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_SESSION_FLAG, &this->refusePartyInvite, 1));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_BLOCKED, &this->partyBlocked, sizeof(this->partyBlocked)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_LEADER, &this->partyLeader, sizeof(this->partyLeader)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_REQUEST_NAME, this->partyRequestName.c_str(), this->partyRequestName.size()));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_NAME, this->partyName.c_str(), this->partyName.size()));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_MESSENGER_PARTY_MEMBERS, SerializeMessengerMembers(this->m_partyMembers)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_MESSENGER_FRIENDS, SerializeMessengerMembers(this->m_friends)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E41290
// FUNCTION: fn_24200
std::vector<unsigned char> CSession::BuildItemReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_EXCHANGE_MONEY, &this->exchangeMoney, sizeof(this->exchangeMoney)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_OTHER_EXCHANGE_MONEY, &this->otherExchangeMoney, sizeof(this->otherExchangeMoney)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_INVENTORY, SerializeItems(this->m_inventoryItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_SHOP, SerializeItems(this->m_shopItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_PURCHASE, SerializeItems(this->m_purchaseItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_SELL, SerializeItems(this->m_sellItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_ITEMS_TO_SELL, SerializeItems(this->m_itemsToSell)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_STORAGE, SerializeItems(this->m_storageItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_CART, SerializeItems(this->m_cartItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_OTHER_SHOP, SerializeItems(this->m_otherShopItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_MERCHANT_MIRROR, SerializeItems(this->m_merchantMirrorItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_MY_SHOP, SerializeItems(this->m_myShopItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_SHOP_PURCHASE, SerializeItems(this->m_shopPurchaseItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_SHOP_MAKE, SerializeItems(this->m_shopMakeItems)));
  AppendBytes(records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_LAST_SHOP_PURCHASE, SerializeItems(this->m_lastShopPurchaseItems)));
  auto& equippedItemsRef = this->equippedItems;
  AppendBytes(
    records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_EQUIPPED, SerializeItems(std::list<ITEM_INFO>(std::begin(equippedItemsRef), std::end(equippedItemsRef))))
  );
  auto& alternateEquippedItemsRef = this->otherPlayerEquippedItems;
  AppendBytes(
    records,
    BuildReplayChunk(
      REPLAY_CHUNK_ITEMS_OTHER_PLAYER_EQUIPPED, SerializeItems(std::list<ITEM_INFO>(std::begin(alternateEquippedItemsRef), std::end(alternateEquippedItemsRef)))
    )
  );
  auto& costumeItemsRef = this->costumeItems;
  AppendBytes(
    records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_COSTUME, SerializeItems(std::list<ITEM_INFO>(std::begin(costumeItemsRef), std::end(costumeItemsRef))))
  );
  auto& alternateCostumeItemsRef = this->otherPlayerCostumeItems;
  AppendBytes(
    records,
    BuildReplayChunk(
      REPLAY_CHUNK_ITEMS_OTHER_PLAYER_COSTUME, SerializeItems(std::list<ITEM_INFO>(std::begin(alternateCostumeItemsRef), std::end(alternateCostumeItemsRef)))
    )
  );
  AppendBytes(
    records,
    BuildReplayChunk(REPLAY_CHUNK_ITEMS_EXCHANGE, SerializeItems(std::list<ITEM_INFO>(std::begin(this->m_exchangeItems), std::end(this->m_exchangeItems))))
  );
  AppendBytes(
    records, BuildReplayChunk(REPLAY_CHUNK_ITEMS_OTHER_EXCHANGE, SerializeItems(std::list<ITEM_INFO>(std::begin(this->m_otherExchangeItems), std::end(this->m_otherExchangeItems))))
  );
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E41E60
// FUNCTION: fn_24201
std::vector<unsigned char> CSession::BuildModifiedItemSkillReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_BEGIN, nullptr, 0));
  for (auto it = this->m_modifiedItemSkillListIds.begin(); it != this->m_modifiedItemSkillListIds.end(); ++it) {
    ReplayModifiedItemSkillMapRecord value = {};
    value.reserved = 0;
    value.listId = it->second;
    const std::size_t length = (std::min)(it->first.size(), sizeof(value.name));
    std::memcpy(value.name, it->first.c_str(), length);
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_NAME, &value, sizeof(value)));
  }
  for (const auto& list : this->m_modifiedItemSkillLists) {
    for (unsigned int index = 0; index < list.second.items.size(); ++index) {
      const std::map<int, std::pair<int, int>>& items = list.second.items[index];
      for (const auto& item : items) {
        const ReplayModifiedItemSkillEntryRecord value(list.first, index, item.first, item.second.first, item.second.second);
        AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_ITEM, &value, sizeof(value)));
      }
    }
    ReplayModifiedItemSkillFlagRecord value;
    value.listId = list.first;
    value.flag = list.second.flag;
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_FLAG, &value, sizeof(value)));
  }
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E42540
// FUNCTION: fn_52120
std::vector<unsigned char> CSession::BuildMapPropertyPacket() const {
  std::vector<unsigned char> bytes(sizeof(ReplayMapPropertyPacket), 0);
  ReplayMapPropertyPacket* packet = reinterpret_cast<ReplayMapPropertyPacket*>(bytes.data());
  packet->id = ID_ZC_NOTIFY_MAPPROPERTY2;
  packet->type = static_cast<std::int16_t>(this->mapPropertyId);
  return bytes;
}

// OFFSET: 0x00E42600
// FUNCTION: fn_24202
std::vector<unsigned char> CSession::BuildMemorialDungeonReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_WINDOW_OPEN, &this->memorialWindowOpen, sizeof(this->memorialWindowOpen)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_WINDOW_X, &this->memorialWindowX, sizeof(this->memorialWindowX)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_WINDOW_Y, &this->memorialWindowY, sizeof(this->memorialWindowY)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_DUNGEON_STATE, &this->memorialDungeonState, sizeof(this->memorialDungeonState)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_VALUE, &this->memorialReplayValue, sizeof(this->memorialReplayValue)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_DUNGEON_NAME, this->memorialDungeonName.c_str(), this->memorialDungeonName.size()));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_QUEUE_POSITION, &this->memorialQueuePosition, sizeof(this->memorialQueuePosition)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_CREATION_TIME, &this->memorialCreationTime, sizeof(this->memorialCreationTime)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_EXPIRATION_TIME, &this->memorialExpirationTime, sizeof(this->memorialExpirationTime)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E42EB0
// FUNCTION: fn_24203
std::vector<unsigned char> CSession::BuildReservedReplayRecords() {
  std::vector<unsigned char> records;
  return records;
}

// OFFSET: 0x00E42F20
// FUNCTION: fn_24204
std::vector<unsigned char> CSession::BuildCompanionReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_AID, &this->m_homunAid, sizeof(this->m_homunAid)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_NAME, this->m_homunName, sizeof(this->m_homunName)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_0, &this->m_homunStats[0], sizeof(this->m_homunStats[0])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_1, &this->m_homunStats[1], sizeof(this->m_homunStats[1])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_2, &this->m_homunStats[2], sizeof(this->m_homunStats[2])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_3, &this->m_homunStats[3], sizeof(this->m_homunStats[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_4, &this->m_homunStats[4], sizeof(this->m_homunStats[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_5, &this->m_homunStats[5], sizeof(this->m_homunStats[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_6, &this->m_homunStats[6], sizeof(this->m_homunStats[6])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_7, &this->m_homunStats[7], sizeof(this->m_homunStats[7])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_JOB, &this->m_homunJob, sizeof(this->m_homunJob)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_LEVEL, &this->m_homunLevel, sizeof(this->m_homunLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_HP, &this->m_homunHp, sizeof(this->m_homunHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_HP, &this->m_homunMaxHp, sizeof(this->m_homunMaxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_SP, &this->m_homunSp, sizeof(this->m_homunSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_SP, &this->homunMaxSp, sizeof(this->homunMaxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_FRIENDLY, &this->homunFriendly, sizeof(this->homunFriendly)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ACCESSORY, &this->homunAccessory, sizeof(this->homunAccessory)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_EXP, &this->m_homunExp, sizeof(this->m_homunExp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_EXP, &this->m_homunMaxExp, sizeof(this->m_homunMaxExp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_HUNGER, &this->homunHunger, sizeof(this->homunHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_HUNGER, &this->homunMaxHunger, sizeof(this->homunMaxHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_NAME_MODIFIED, &this->homunNameModified, sizeof(this->homunNameModified)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_GID, &this->homunEnemyGid, sizeof(this->homunEnemyGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_X, &this->homunEnemyX, sizeof(this->homunEnemyX)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_Y, &this->homunEnemyY, sizeof(this->homunEnemyY)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MOVE_ENEMY, &this->moveHomunEnemy, sizeof(this->moveHomunEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_SELECT_ENEMY, &this->selectHomunEnemy, sizeof(this->selectHomunEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ATTACK_ENEMY, &this->attackHomunEnemy, sizeof(this->attackHomunEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ALIVE, &this->homunAlive, sizeof(this->homunAlive)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_TRACE_AI, &this->m_traceAi, sizeof(this->m_traceAi)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ACTION_STATE, &this->m_homunActionState, sizeof(this->m_homunActionState)));
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_HUNGER_NOTIFIED, &this->m_homunHungerNotified, sizeof(this->m_homunHungerNotified))
  );
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ATTACK_RANGE, &this->m_homunAttackRange, sizeof(this->m_homunAttackRange)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_AID, &this->m_mercenaryAid, sizeof(this->m_mercenaryAid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_NAME, this->m_mercenaryName, sizeof(this->m_mercenaryName)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_0, &this->m_mercenaryStats[0], sizeof(this->m_mercenaryStats[0])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_1, &this->m_mercenaryStats[1], sizeof(this->m_mercenaryStats[1])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_2, &this->m_mercenaryStats[2], sizeof(this->m_mercenaryStats[2])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_3, &this->m_mercenaryStats[3], sizeof(this->m_mercenaryStats[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_4, &this->m_mercenaryStats[4], sizeof(this->m_mercenaryStats[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_5, &this->m_mercenaryStats[5], sizeof(this->m_mercenaryStats[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_6, &this->m_mercenaryStats[6], sizeof(this->m_mercenaryStats[6])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_7, &this->m_mercenaryStats[7], sizeof(this->m_mercenaryStats[7])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_HP, &this->m_mercenaryHp, sizeof(this->m_mercenaryHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_MAX_HP, &this->m_mercenaryMaxHp, sizeof(this->m_mercenaryMaxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_CLASS, &this->m_mercenaryClass, sizeof(this->m_mercenaryClass)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_LEVEL, &this->m_mercenaryLevel, sizeof(this->m_mercenaryLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_SP, &this->m_mercenarySp, sizeof(this->m_mercenarySp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_MAX_SP, &this->m_mercenaryMaxSp, sizeof(this->m_mercenaryMaxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_LOYALTY, &this->m_mercenaryLoyalty, sizeof(this->m_mercenaryLoyalty)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_SUMMONS, &this->m_mercenarySummons, sizeof(this->m_mercenarySummons)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_KILLS, &this->m_mercenaryKills, sizeof(this->m_mercenaryKills)));
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ATTACK_RANGE, &this->m_mercenaryAttackRange, sizeof(this->m_mercenaryAttackRange))
  );
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_EXPIRATION, &this->m_mercenaryExpiration, sizeof(this->m_mercenaryExpiration))
  );
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_GID, &this->mercenaryEnemyGid, sizeof(this->mercenaryEnemyGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_X, &this->mercenaryEnemyX, sizeof(this->mercenaryEnemyX)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_Y, &this->mercenaryEnemyY, sizeof(this->mercenaryEnemyY)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_MOVE_ENEMY, &this->moveMercenaryEnemy, sizeof(this->moveMercenaryEnemy)));
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_SELECT_ENEMY, &this->selectMercenaryEnemy, sizeof(this->selectMercenaryEnemy))
  );
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ATTACK_ENEMY, &this->attackMercenaryEnemy, sizeof(this->attackMercenaryEnemy))
  );
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ALIVE, &this->mercenaryAlive, sizeof(this->mercenaryAlive)));
  AppendBytes(
    records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ACTION_STATE, &this->m_mercenaryActionState, sizeof(this->m_mercenaryActionState))
  );
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_GID, &this->petGid, sizeof(this->petGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_NAME_MODIFIED, &this->m_petNameModified, sizeof(this->m_petNameModified)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_NAME, this->petName, 32));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_ACCESSORY, &this->petAccessory, sizeof(this->petAccessory)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_JOB, &this->petJob, sizeof(this->petJob)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_LEVEL, &this->petLevel, sizeof(this->petLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_HUNGER, &this->petHunger, sizeof(this->petHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_FRIENDLY, &this->m_petFriendly, sizeof(this->m_petFriendly)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_EGG_INDEX, &this->petEggIndex, sizeof(this->petEggIndex)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_PREVIOUS_HUNGER, &this->petPreviousHunger, sizeof(this->petPreviousHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_GID, &this->elementalGid, sizeof(this->elementalGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_HP, &this->elementalHp, sizeof(this->elementalHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_SP, &this->elementalSp, sizeof(this->elementalSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_MAX_HP, &this->elementalMaxHp, sizeof(this->elementalMaxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_MAX_SP, &this->elementalMaxSp, sizeof(this->elementalMaxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E44640
// FUNCTION: fn_24205
std::vector<unsigned char> CSession::BuildRenewQuestReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_QUESTS_BEGIN, nullptr, 0));
  {
    const int huntNameLength = 51;
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_QUESTS_HUNT_NAME_LENGTH, &huntNameLength, sizeof(huntNameLength)));
  }
  const int size = g_renewQuestMgr->GetOngoingQuestsSize();
  char* buffer = new char[size];
  g_renewQuestMgr->WriteOngoingQuests(buffer);
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_QUESTS_ONGOING, buffer, size));
  if (buffer != nullptr) {
    delete buffer;
  }
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_QUESTS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E449C0
// FUNCTION: fn_24206
std::vector<unsigned char> CSession::BuildShortcutReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_SLOTS, this->m_shortcutSlots, sizeof(this->m_shortcutSlots)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_QUICK_SLOT, &this->quickSlot, sizeof(this->quickSlot) + sizeof(this->alternateQuickSlot)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E44DF0
// FUNCTION: fn_24207
std::vector<char> CSession::BuildSkillListReplayPacket(short id) {
  switch (id) {
  case ID_ZC_SKILLINFO_LIST:
    return BuildSkillInfoListPacket(ID_ZC_SKILLINFO_LIST, this->m_skillBundle.skills);
  case ID_ZC_HOSKILLINFO_LIST:
    return BuildSkillInfoListPacket(ID_ZC_HOSKILLINFO_LIST, this->m_homunSkills);
  case ID_ZC_MER_SKILLINFO_LIST:
    return BuildSkillInfoListPacket(ID_ZC_MER_SKILLINFO_LIST, this->m_mercSkills);
  default:
    return {};
  }
}

// OFFSET: 0x00E46040
// FUNCTION: fn_24210
std::uint32_t CSession::ReadReplayStats(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_STATS_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_STATS_END:
      this->InvalidateWindowFrames();
      return offset;
    case REPLAY_CHUNK_STATS_STRENGTH_BONUS:
      std::memcpy(&this->strengthBonus, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_AGILITY_BONUS:
      std::memcpy(&this->agilityBonus, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_VITALITY_BONUS:
      std::memcpy(&this->vitalityBonus, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_INTELLIGENCE_BONUS:
      std::memcpy(&this->intelligenceBonus, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_DEXTERITY_BONUS:
      std::memcpy(&this->dexterityBonus, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_LUCK_BONUS:
      std::memcpy(&this->luckBonus, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_STORE_ITEM_LIMIT:
      std::memcpy(&this->attackRange, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_WEIGHT:
      std::memcpy(&this->m_weight, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_MAX_WEIGHT:
      std::memcpy(&this->m_maxWeight, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_A:
      std::memcpy(&this->randomStatIndexA, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_B:
      std::memcpy(&this->randomStatIndexB, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_C:
      std::memcpy(&this->randomStatIndexC, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_D:
      std::memcpy(&this->randomStatIndexD, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_E:
      std::memcpy(&this->randomStatIndexE, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_RANDOM_STAT_VALUES:
      std::memcpy(this->randomStatValues, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_VALUES_A:
      std::memcpy(this->replayStatValuesA, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_VALUES_B:
      std::memcpy(this->replayStatValuesB, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_VALUES_C:
      std::memcpy(this->replayStatValuesC, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_VALUES_D:
      std::memcpy(this->replayStatValuesD, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_HP:
      std::memcpy(&this->hp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_MAX_HP:
      std::memcpy(&this->maxHp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_SP:
      std::memcpy(&this->m_sp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_MAX_SP:
      std::memcpy(&this->m_maxSp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_PROHIBITION_TARGET:
      std::memcpy(&this->m_prohibitionTarget, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_BATTLE_MODE:
      std::memcpy(&this->battleMode, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_BATTLE_CHAT:
      std::memcpy(&this->battleChat, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_BATTLE_MODE_DISABLED:
      std::memcpy(&this->battleModeDisabled, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_SESSION_FLAG:
      std::memcpy(&this->sessionFlag, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_WORLD_NAME:
      this->m_worldName.resize(header.bytes);
      std::memcpy(this->m_worldName.data(), data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_STATS_MADOGEAR_TYPE: {
      std::memcpy(&this->madogearType, data.data() + offset, header.bytes);
      offset += header.bytes;
      CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
      if (player) {
        player->SetMadogearType(this->madogearType);
        if (this->madogearType != MADOGEAR_TYPE_NONE) {
          player->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
        } else {
          player->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
        }
      }
      break;
    }
    default:
      offset += header.bytes;
      break;
    }
  }

  this->InvalidateWindowFrames();

  return offset;
}

// OFFSET: 0x00E46620
// FUNCTION: fn_24211
std::uint32_t CSession::ReadReplayMessenger(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_MESSENGER_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_ITEMS_END:
      return offset;
    case REPLAY_CHUNK_MESSENGER_SESSION_FLAG:
      std::memcpy(&this->refusePartyInvite, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MESSENGER_PARTY_BLOCKED:
      std::memcpy(&this->partyBlocked, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MESSENGER_PARTY_LEADER:
      std::memcpy(&this->partyLeader, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MESSENGER_PARTY_REQUEST_NAME: {
      char buffer[260];
      std::memset(buffer, 0, sizeof(buffer));
      std::memcpy(buffer, data.data() + offset, header.bytes);
      offset += header.bytes;
      this->partyRequestName = buffer;
      break;
    }
    case REPLAY_CHUNK_MESSENGER_PARTY_NAME: {
      char buffer[260];
      std::memset(buffer, 0, sizeof(buffer));
      std::memcpy(buffer, data.data() + offset, header.bytes);
      offset += header.bytes;
      this->partyName = buffer;
      break;
    }
    case REPLAY_CHUNK_MESSENGER_PARTY_MEMBERS:
      offset = ReadMessengerMembers(this->m_partyMembers, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_MESSENGER_FRIENDS:
      offset = ReadMessengerMembers(this->m_friends, offset, header.bytes, data);
      break;
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00E46920
// FUNCTION: fn_24212
std::uint32_t CSession::ReadReplayItems(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_ITEMS_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_ITEMS_END:
    case REPLAY_CHUNK_ITEMS_EXCHANGE_END:
      return offset;
    case REPLAY_CHUNK_ITEMS_EXCHANGE_MONEY:
      std::memcpy(&this->exchangeMoney, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_ITEMS_OTHER_EXCHANGE_MONEY:
      std::memcpy(&this->otherExchangeMoney, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_ITEMS_INVENTORY:
      offset = ReadItemList(this->m_inventoryItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_SHOP:
      offset = ReadItemList(this->m_shopItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_PURCHASE:
      offset = ReadItemList(this->m_purchaseItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_SELL:
      offset = ReadItemList(this->m_sellItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_ITEMS_TO_SELL:
      offset = ReadItemList(this->m_itemsToSell, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_STORAGE:
      offset = ReadItemList(this->m_storageItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_CART:
      offset = ReadItemList(this->m_cartItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_OTHER_SHOP:
      offset = ReadItemList(this->m_otherShopItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_MERCHANT_MIRROR:
      offset = ReadItemList(this->m_merchantMirrorItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_MY_SHOP:
      offset = ReadItemList(this->m_myShopItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_SHOP_PURCHASE:
      offset = ReadItemList(this->m_shopPurchaseItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_SHOP_MAKE:
      offset = ReadItemList(this->m_shopMakeItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_LAST_SHOP_PURCHASE:
      offset = ReadItemList(this->m_lastShopPurchaseItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_EQUIPPED:
      offset = ReadItemArray(this->equippedItems.data(), offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_OTHER_PLAYER_EQUIPPED:
      offset = ReadItemArray(this->otherPlayerEquippedItems.data(), offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_COSTUME:
      offset = ReadItemArray(this->costumeItems.data(), offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_OTHER_PLAYER_COSTUME:
      offset = ReadItemArray(this->otherPlayerCostumeItems.data(), offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_EXCHANGE:
      offset = ReadItemArray(this->m_exchangeItems, offset, header.bytes, data);
      break;
    case REPLAY_CHUNK_ITEMS_OTHER_EXCHANGE:
      offset = ReadItemArray(this->m_otherExchangeItems, offset, header.bytes, data);
      break;
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00E46DC0
// FUNCTION: fn_24213
std::uint32_t CSession::ReadReplayModifiedItemSkills(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_END:
      return offset;
    case REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_NAME: {
      ReplayModifiedItemSkillMapRecord record{};
      std::memcpy(&record, data.data() + offset, header.bytes);
      offset += header.bytes;
      std::string name(record.name);
      this->AddModifiedItemSkillListMap(name, record.listId);
      break;
    }
    case REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_ITEM: {
      ReplayModifiedItemSkillEntryRecord record;
      std::memcpy(&record, data.data() + offset, header.bytes);
      offset += header.bytes;
      g_session.AddModifiedItemSkillEntry(record.listId, record.index, record.itemId, record.first, record.second);
      break;
    }
    case REPLAY_CHUNK_MODIFIED_ITEM_SKILLS_FLAG: {
      ReplayModifiedItemSkillFlagRecord record;
      std::memcpy(&record, data.data() + offset, header.bytes);
      offset += header.bytes;
      g_session.SetModifiedItemSkillListFlag(record.listId, record.flag);
      break;
    }
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00E470D0
// FUNCTION: fn_24214
std::uint32_t CSession::ReadReplayMemorialDungeon(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_MEMORIAL_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    bool done = false;
    switch (header.id) {
    case REPLAY_CHUNK_MEMORIAL_END:
      done = true;
      break;
    case REPLAY_CHUNK_MEMORIAL_WINDOW_OPEN:
      std::memcpy(&this->memorialWindowOpen, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MEMORIAL_WINDOW_X:
      std::memcpy(&this->memorialWindowX, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MEMORIAL_WINDOW_Y:
      std::memcpy(&this->memorialWindowY, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MEMORIAL_DUNGEON_STATE:
      std::memcpy(&this->memorialDungeonState, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MEMORIAL_VALUE:
      std::memcpy(&this->memorialReplayValue, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MEMORIAL_DUNGEON_NAME: {
      char buffer[260];
      std::memset(buffer, 0, sizeof(buffer));
      std::memcpy(buffer, data.data() + offset, header.bytes);
      offset += header.bytes;
      this->memorialDungeonName = buffer;
      break;
    }
    case REPLAY_CHUNK_MEMORIAL_QUEUE_POSITION:
      std::memcpy(&this->memorialQueuePosition, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MEMORIAL_CREATION_TIME:
      std::memcpy(&this->memorialCreationTime, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_MEMORIAL_EXPIRATION_TIME:
      std::memcpy(&this->memorialExpirationTime, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    default:
      offset += header.bytes;
      break;
    }

    if (done) {
      break;
    }
  }

  if (this->memorialWindowOpen == 1) {
    g_windowMgr.EnsureWindow(WID_MEMORIALDUNWND);
  }

  return offset;
}

// OFFSET: 0x00E47410
// FUNCTION: fn_24215
std::uint32_t CSession::ReadReplayReserved(const std::vector<unsigned char>&) {
  return 0;
}

// OFFSET: 0x00E47420
// FUNCTION: fn_24216
std::uint32_t CSession::ReadReplayCompanions(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_COMPANIONS_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_COMPANIONS_END:
      return offset;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_AID:
      std::memcpy(&this->m_homunAid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_NAME:
      std::memcpy(this->m_homunName, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_0:
      std::memcpy(&this->m_homunStats[0], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_1:
      std::memcpy(&this->m_homunStats[1], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_2:
      std::memcpy(&this->m_homunStats[2], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_3:
      std::memcpy(&this->m_homunStats[3], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_4:
      std::memcpy(&this->m_homunStats[4], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_5:
      std::memcpy(&this->m_homunStats[5], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_6:
      std::memcpy(&this->m_homunStats[6], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_7:
      std::memcpy(&this->m_homunStats[7], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_JOB:
      std::memcpy(&this->m_homunJob, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_LEVEL:
      std::memcpy(&this->m_homunLevel, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_HP:
      std::memcpy(&this->m_homunHp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_HP:
      std::memcpy(&this->m_homunMaxHp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_SP:
      std::memcpy(&this->m_homunSp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_SP:
      std::memcpy(&this->homunMaxSp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_FRIENDLY:
      std::memcpy(&this->homunFriendly, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ACCESSORY:
      std::memcpy(&this->homunAccessory, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_EXP:
      std::memcpy(&this->m_homunExp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_EXP:
      std::memcpy(&this->m_homunMaxExp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_HUNGER:
      std::memcpy(&this->homunHunger, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_HUNGER:
      std::memcpy(&this->homunMaxHunger, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_NAME_MODIFIED:
      std::memcpy(&this->homunNameModified, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_GID:
      std::memcpy(&this->homunEnemyGid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_X:
      std::memcpy(&this->homunEnemyX, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_Y:
      std::memcpy(&this->homunEnemyY, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_MOVE_ENEMY:
      std::memcpy(&this->moveHomunEnemy, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_SELECT_ENEMY:
      std::memcpy(&this->selectHomunEnemy, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ATTACK_ENEMY:
      std::memcpy(&this->attackHomunEnemy, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ALIVE:
      std::memcpy(&this->homunAlive, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_TRACE_AI:
      std::memcpy(&this->m_traceAi, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ACTION_STATE:
      std::memcpy(&this->m_homunActionState, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_HUNGER_NOTIFIED:
      std::memcpy(&this->m_homunHungerNotified, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_HOMUN_ATTACK_RANGE:
      std::memcpy(&this->m_homunAttackRange, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_AID:
      std::memcpy(&this->m_mercenaryAid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_NAME:
      std::memcpy(this->m_mercenaryName, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_0:
      std::memcpy(&this->m_mercenaryStats[0], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_1:
      std::memcpy(&this->m_mercenaryStats[1], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_2:
      std::memcpy(&this->m_mercenaryStats[2], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_3:
      std::memcpy(&this->m_mercenaryStats[3], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_4:
      std::memcpy(&this->m_mercenaryStats[4], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_5:
      std::memcpy(&this->m_mercenaryStats[5], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_6:
      std::memcpy(&this->m_mercenaryStats[6], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_7:
      std::memcpy(&this->m_mercenaryStats[7], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_HP:
      std::memcpy(&this->m_mercenaryHp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_MAX_HP:
      std::memcpy(&this->m_mercenaryMaxHp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_CLASS:
      std::memcpy(&this->m_mercenaryClass, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_LEVEL:
      std::memcpy(&this->m_mercenaryLevel, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_SP:
      std::memcpy(&this->m_mercenarySp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_MAX_SP:
      std::memcpy(&this->m_mercenaryMaxSp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_LOYALTY:
      std::memcpy(&this->m_mercenaryLoyalty, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_SUMMONS:
      std::memcpy(&this->m_mercenarySummons, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_KILLS:
      std::memcpy(&this->m_mercenaryKills, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_ATTACK_RANGE:
      std::memcpy(&this->m_mercenaryAttackRange, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_EXPIRATION:
      std::memcpy(&this->m_mercenaryExpiration, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_GID:
      std::memcpy(&this->mercenaryEnemyGid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_X:
      std::memcpy(&this->mercenaryEnemyX, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_Y:
      std::memcpy(&this->mercenaryEnemyY, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_MOVE_ENEMY:
      std::memcpy(&this->moveMercenaryEnemy, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_SELECT_ENEMY:
      std::memcpy(&this->selectMercenaryEnemy, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_ATTACK_ENEMY:
      std::memcpy(&this->attackMercenaryEnemy, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_ALIVE:
      std::memcpy(&this->mercenaryAlive, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_MERCENARY_ACTION_STATE:
      std::memcpy(&this->m_mercenaryActionState, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_GID:
      std::memcpy(&this->petGid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_NAME_MODIFIED:
      std::memcpy(&this->m_petNameModified, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_NAME:
      std::memcpy(this->petName, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_ACCESSORY:
      std::memcpy(&this->petAccessory, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_JOB:
      std::memcpy(&this->petJob, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_LEVEL:
      std::memcpy(&this->petLevel, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_HUNGER:
      std::memcpy(&this->petHunger, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_FRIENDLY:
      std::memcpy(&this->m_petFriendly, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_EGG_INDEX:
      std::memcpy(&this->petEggIndex, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_PET_PREVIOUS_HUNGER:
      std::memcpy(&this->petPreviousHunger, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_ELEMENTAL_GID:
      std::memcpy(&this->elementalGid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_ELEMENTAL_HP:
      std::memcpy(&this->elementalHp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_ELEMENTAL_SP:
      std::memcpy(&this->elementalSp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_ELEMENTAL_MAX_HP:
      std::memcpy(&this->elementalMaxHp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_COMPANIONS_ELEMENTAL_MAX_SP:
      std::memcpy(&this->elementalMaxSp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00E48100
// FUNCTION: fn_24217
std::uint32_t CSession::ReadReplayQuests(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_QUESTS_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  g_renewQuestMgr->m_ongoingQuests.clear();
  g_renewQuestMgr->SetReplayHuntNameLength(REPLAY_CHUNK_QUESTS_HUNT_NAME_LENGTH, 0x18);
  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_QUESTS_END:
      return offset;
    case REPLAY_CHUNK_QUESTS_HUNT_NAME_LENGTH: {
      int huntNameLength;
      std::memcpy(&huntNameLength, data.data() + offset, header.bytes);
      offset += header.bytes;
      g_renewQuestMgr->SetReplayHuntNameLength(REPLAY_CHUNK_QUESTS_HUNT_NAME_LENGTH, huntNameLength);
      break;
    }
    case REPLAY_CHUNK_QUESTS_ONGOING: {
      const std::uint32_t bytes = header.bytes;
      char* buffer = new char[bytes];
      std::memcpy(buffer, data.data() + offset, bytes);
      offset += bytes;
      g_renewQuestMgr->ReadOngoingQuests(buffer, bytes);
      delete buffer;
      break;
    }
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00E482B0
// FUNCTION: fn_24218
std::uint32_t CSession::ReadReplayShortcuts(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_SHORTCUTS_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_SHORTCUTS_END:
      return offset;
    case REPLAY_CHUNK_SHORTCUTS_SLOTS:
      g_session.ClearShortcutSlots();
      std::memcpy(this->m_shortcutSlots, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_SHORTCUTS_QUICK_SLOT:
      g_session.ClearQuickSlots();
      std::memcpy(&this->quickSlot, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00E3D300
// FUNCTION: fn_24186
bool CSession::IsSecondBodyCostume(int job) {
  return job >= JT_RUNE_KNIGHT_2ND && job < JT_SECOND_JOB_END;
}

// OFFSET: 0x00E2F710
// FUNCTION: fn_24158
int CSession::GetBodyPalette(int job, int palette, int renderJob) {
  int bodyPalette = palette;
  if (palette < 2 && !g_session.IsSecondBodyCostume(renderJob)) {
    if (job >= JT_NOVICE_H && job <= JT_CHICKEN2_H) {
      bodyPalette = job >= JT_NOVICE_H && job <= JT_THIEF_H;
    } else {
      const int bodyJob = g_session.GetBodyPaletteJob(job);
      bodyPalette = bodyJob >= JT_NOVICE_H && bodyJob <= JT_THIEF_H;
    }
  }
  return bodyPalette;
}

// OFFSET: 0x00E488C0
// FUNCTION: fn_24221
void CSession::UpdateBodyPalette(int job, int palette, int renderJob) {
  this->m_bodyPalette = this->GetBodyPalette(job, palette, renderJob);
}

// OFFSET: 0x00E48930
// FUNCTION: fn_24222
void CSession::SetHomunculusAutoFeed(bool enabled) {
  int message;
  if (enabled == true) {
    this->m_homunculusAutoFeed = true;
    message = MSI_HOMUN_SELF_FEEDING_ON;
  } else {
    g_session.m_homunculusAutoFeed = false;
    message = MSI_HOMUN_SELF_FEEDING_OFF;
  }

  const char* text = LookupMessage(message);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x64FFFF, 0, 0, 0);
}

// OFFSET: 0x00E48980
// FUNCTION: fn_24223
void CSession::SetPetAutoFeed(bool enabled) {
  int message;
  if (enabled == true) {
    g_session.m_petAutoFeed = true;
    message = MSI_PET_AUTO_FEEDING_ON;
  } else {
    g_session.m_petAutoFeed = false;
    message = MSI_PET_AUTO_FEEDING_OFF;
  }

  const char* text = LookupMessage(message);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x64FFFF, 0, 0, 0);
}

// OFFSET: 0x00E489C0
// FUNCTION: fn_24224
void CSession::SetPetInfoAlert(bool enabled) {
  std::string notice = LookupMessage(enabled ? MSI_PETINFO_SHOW_OPTION_ON : MSI_PETINFO_SHOW_OPTION_OFF);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(notice.c_str()), 0x64FFFF, 0, 0, 0);
  g_serviceOptions.Set(TT_PETINFO_ALERT_ONOFF, enabled);
  g_windowMgr.RefreshGameSettingOption(TT_PETINFO_ALERT_ONOFF);
}

// OFFSET: 0x00E48B00
// FUNCTION: fn_24225
void CSession::CollectCardItems() {
  this->m_cardItems.clear();
  for (std::list<ITEM_INFO>::iterator it = this->m_inventoryItems.begin(); it != this->m_inventoryItems.end(); ++it) {
    if (it->itemType == TYPE_CARD) {
      this->m_cardItems.push_back(*it);
    }
  }
}

// OFFSET: 0x00E48B70
// FUNCTION: fn_24226
void CSession::RefreshTakeOffAllButton() {
  if (g_windowMgr.equipWnd != nullptr) {
    g_windowMgr.equipWnd->SendMsg(nullptr, UM_SET_DISABLE, ID_TAKEOFF_ALL, 0, 0, 0);
  }
}

// OFFSET: 0x00E49280
// FUNCTION: fn_52060
void CSession::SetSessionIndex(int value) {
  this->sessionIndex = value;
}

// OFFSET: 0x00E49290
// FUNCTION: fn_24232
void CSession::SetElementalGid(int value) {
  this->elementalGid = value;
  UIWindow* window = g_windowMgr.LookupWindow(WID_SKILLDELAYINFO);
  if (window != nullptr) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E44EE0
// FUNCTION: fn_24208
std::uint32_t CSession::ReadReplayEntryQueue(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  int waiting;
  int ranking;
  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_ENTRY_QUEUE_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_ENTRY_QUEUE_END:
      return offset;
    case REPLAY_CHUNK_ENTRY_QUEUE_ID: {
      int queueId = 0;
      std::memcpy(&queueId, data.data() + offset, header.bytes);
      offset += header.bytes;
      const std::map<unsigned int, EntryQueueInfo*>::iterator end = g_entryQueueList.end();
      for (std::map<unsigned int, EntryQueueInfo*>::iterator it = g_entryQueueList.begin(); it != end; ++it) {
        if (queueId == it->second->id) {
          g_entryQueueMgr->current = it->second;
        }
      }
      break;
    }
    case REPLAY_CHUNK_ENTRY_QUEUE_READY: {
      unsigned char ready = 1;
      std::memcpy(&ready, data.data() + offset, header.bytes);
      offset += header.bytes;
      g_entryQueueMgr->ready = ready;
      break;
    }
    case REPLAY_CHUNK_ENTRY_QUEUE_NAME: {
      char queueName[0x30];
      std::memset(queueName, 0, sizeof(queueName));
      std::memcpy(queueName, data.data() + offset, header.bytes);
      offset += header.bytes;
      g_entryQueueMgr->SetQueueName(queueName);
      break;
    }
    case REPLAY_CHUNK_ENTRY_QUEUE_CHARACTER_NAME: {
      char characterName[0x30];
      std::memset(characterName, 0, sizeof(characterName));
      std::memcpy(characterName, data.data() + offset, header.bytes);
      offset += header.bytes;
      g_entryQueueMgr->SetCharacterName(characterName);
      break;
    }
    case REPLAY_CHUNK_ENTRY_QUEUE_SELECTION: {
      int value;
      std::memcpy(&value, data.data() + offset, header.bytes);
      offset += header.bytes;
      UIEntryQueueWnd* window = dynamic_cast<UIEntryQueueWnd*>(g_windowMgr.LookupWindow(WID_JOINTO_BATTLEFIELDWND));
      if (window) {
        window->SendMsg(nullptr, UM_LIST_SELECTION, 0, value, 0, 0);
      }
      break;
    }
    case REPLAY_CHUNK_ENTRY_QUEUE_WAITING:
      std::memcpy(&waiting, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_ENTRY_QUEUE_RANKING:
      std::memcpy(&ranking, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_ENTRY_QUEUE_STAND_BY_NAME: {
      char queueText[100];
      std::memset(queueText, 0, sizeof(queueText));
      std::memcpy(queueText, data.data() + offset, header.bytes);
      offset += header.bytes;
      UIEntryQueueStandByWnd* window = dynamic_cast<UIEntryQueueStandByWnd*>(g_windowMgr.LookupWindow(WID_ENTRYQUEUESTANDBYWND));
      if (window) {
        window->SetInfo(queueText, waiting, ranking);
      }
      break;
    }
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00E452D0
// FUNCTION: fn_24209
std::uint32_t CSession::ReadReplayCharacter(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (REPLAY_CHUNK_CHARACTER_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case REPLAY_CHUNK_CHARACTER_END:
      return offset;
    case REPLAY_CHUNK_CHARACTER_AID:
      std::memcpy(&this->m_aid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_GID:
      std::memcpy(&this->m_gid, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_VALUE_0:
      std::memcpy(&this->replayCharacterValues[0], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_VALUE_1:
      std::memcpy(&this->replayCharacterValues[1], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_JOB:
      std::memcpy(&this->m_job, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EXP:
      std::memcpy(&this->m_exp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_LEVEL:
      std::memcpy(&this->m_level, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STATUS_POINT:
      std::memcpy(&this->m_statusPoint, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_NEXT_EXP:
      std::memcpy(&this->m_nextExp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_JOB_LEVEL:
      std::memcpy(&this->m_jobLevel, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_SKILL_POINT:
      std::memcpy(&this->m_skillPoint, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_GUILD_SKILL_POINT:
      std::memcpy(&this->m_guildSkillPoint, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_HOMUN_SKILL_POINT:
      std::memcpy(&this->m_homunSkillPoint, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MERCENARY_SKILL_POINT:
      std::memcpy(&this->m_mercenarySkillPoint, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STANDARD_STAT_0:
      std::memcpy(&this->m_standardStats[0], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STANDARD_STAT_1:
      std::memcpy(&this->m_standardStats[1], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STANDARD_STAT_2:
      std::memcpy(&this->m_standardStats[2], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STANDARD_STAT_3:
      std::memcpy(&this->m_standardStats[3], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STANDARD_STAT_4:
      std::memcpy(&this->m_standardStats[4], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STANDARD_STAT_5:
      std::memcpy(&this->m_standardStats[5], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_0:
      std::memcpy(&this->m_statusPointCost[0], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_1:
      std::memcpy(&this->m_statusPointCost[1], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_2:
      std::memcpy(&this->m_statusPointCost[2], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_3:
      std::memcpy(&this->m_statusPointCost[3], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_4:
      std::memcpy(&this->m_statusPointCost[4], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_5:
      std::memcpy(&this->m_statusPointCost[5], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ASPD:
      std::memcpy(&this->m_aspd, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ATK1:
      std::memcpy(&this->m_atk1, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MDEF1:
      std::memcpy(&this->m_mdef1, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_PLUS_ASPD:
      std::memcpy(&this->m_plusAspd, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_DEF1:
      std::memcpy(&this->m_def1, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_DEF2:
      std::memcpy(&this->m_def2, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ATK2:
      std::memcpy(&this->m_atk2, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MATK1:
      std::memcpy(&this->m_matk1, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MATK2:
      std::memcpy(&this->m_matk2, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MDEF2:
      std::memcpy(&this->m_mdef2, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_HIT:
      std::memcpy(&this->m_hit, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_FLEE1:
      std::memcpy(&this->m_flee1, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CRITICAL:
      std::memcpy(&this->m_critical, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_FLEE2:
      std::memcpy(&this->m_flee2, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIPPED_ARROW_INDEX:
      std::memcpy(&this->equippedArrowIndex, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ZENY:
      std::memcpy(&this->m_zeny, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MOVE_SPEED:
      std::memcpy(&this->m_moveSpeed, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MANNER:
      std::memcpy(&this->m_manner, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_NEXT_JOB_EXP:
      std::memcpy(&this->m_nextJobExp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_JOB_EXP:
      std::memcpy(&this->m_jobExp, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_KARMA:
      std::memcpy(&this->m_karma, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_MONSTER_SNAP_ENABLED:
      std::memcpy(&this->monsterSnapEnabled, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CLIENT_TIME_OFFSET:
      std::memcpy(&this->m_clientTimeOffset, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CHARACTER_FLAGS:
      std::memcpy(&this->m_characterFlags, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_HEAD:
      std::memcpy(&this->m_head, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_WEAPON_LOOK:
      std::memcpy(&this->m_weaponLook, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_SHIELD:
      std::memcpy(&this->m_shield, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_BODY_PALETTE:
      std::memcpy(&this->m_bodyPalette, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_HEAD_PALETTE:
      std::memcpy(&this->m_headPalette, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ACCESSORY:
      std::memcpy(&this->m_accessory, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ACCESSORY2:
      std::memcpy(&this->m_accessory2, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ACCESSORY3:
      std::memcpy(&this->m_accessory3, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_BODY_STATE:
      std::memcpy(&this->m_bodyState, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_HEALTH_STATE:
      std::memcpy(&this->m_healthState, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_JOB_FLAGS:
      std::memcpy(&this->m_jobFlags, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ROBE:
      std::memcpy(&this->m_robe, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_0:
      std::memcpy(&this->m_equipViewLook[0], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_1:
      std::memcpy(&this->m_equipViewLook[1], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_2:
      std::memcpy(&this->m_equipViewLook[2], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_3:
      std::memcpy(&this->m_equipViewLook[3], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_4:
      std::memcpy(&this->m_equipViewLook[4], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_5:
      std::memcpy(&this->m_equipViewLook[5], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_6:
      std::memcpy(&this->m_equipViewLook[6], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_7:
      std::memcpy(&this->m_equipViewLook[7], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_8:
      std::memcpy(&this->m_equipViewLook[8], data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_NAME:
      std::memcpy(this->m_equipViewName, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_PLAYER_TEAM:
      std::memcpy(&this->playerTeam, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_SCORE1:
      std::memcpy(&this->m_score1, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_SCORE2:
      std::memcpy(&this->m_score2, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CHAT_FONT:
      std::memcpy(&this->chatFont, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CART_COUNT:
      std::memcpy(&this->cartCount, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CART_MAX_COUNT:
      std::memcpy(&this->cartMaxCount, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CART_WEIGHT:
      std::memcpy(&this->cartWeight, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CART_MAX_WEIGHT:
      std::memcpy(&this->cartMaxWeight, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_VENDING_SLOT_COUNT:
      std::memcpy(&this->m_vendingSlotCount, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_BUYING_STORE_SLOT_COUNT:
      std::memcpy(&this->m_buyingStoreSlotCount, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_CHAT_TARGET:
      std::memcpy(&this->m_chatTarget, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_REPLAY_VALUE:
      std::memcpy(&this->m_replayValue1093, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_PARTY_EXP_SHARE:
      std::memcpy(&this->partyExpShare, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_PARTY_ITEM_COLLECT:
      std::memcpy(&this->partyItemCollect, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_PARTY_ITEM_DISTRIBUTE:
      std::memcpy(&this->partyItemDistribute, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_STORE_TITLE:
      this->storeTitle.resize(header.bytes);
      std::memcpy(this->storeTitle.data(), data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_ADOPTION_SKILL_AVAILABLE:
      std::memcpy(&this->adoptionSkillAvailable, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_BODY_COSTUME:
      std::memcpy(&this->m_bodyCostume, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case REPLAY_CHUNK_CHARACTER_EXTRA_INVENTORY_SLOTS:
      std::memcpy(&this->extraInventorySlots, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x00DE93F0
// FUNCTION: fn_23500
void CSession::ResetMercenaryStats() {
  this->moveMercenaryEnemy = 0;
  this->selectMercenaryEnemy = 0;
  this->attackMercenaryEnemy = 0;
  this->mercenaryEnemyGid = 0;
  this->mercenaryEnemyX = 0;
  this->mercenaryEnemyY = 0;
}

// INLINED
static void ReadBytes(std::vector<unsigned char>& buffer, const std::vector<unsigned char>& data, int& offset, int size) {
  std::memcpy(buffer.data(), data.data() + offset, size);
  offset += size;
}

// OFFSET: 0x00E48E90
// FUNCTION: fn_24229
int ReadItemList(std::list<ITEM_INFO>& items, int offset, int size, const std::vector<unsigned char>& data) {
  if (size <= 0) {
    return offset;
  }

  std::vector<unsigned char> buffer(size, 0);
  ReadBytes(buffer, data, offset, size);
  std::uint32_t consumed = 0;
  std::vector<unsigned char> remaining(buffer);
  while (consumed < buffer.size()) {
    ITEM_INFO item;
    consumed += item.Deserialize(remaining);
    items.push_back(item);
    int left = static_cast<int>(buffer.size()) - static_cast<int>(consumed);
    if (left > 0) {
      std::memcpy(remaining.data(), buffer.data() + consumed, left);
    }
  }

  return offset;
}

// OFFSET: 0x00E49090
// FUNCTION: fn_24230
int ReadItemArray(ITEM_INFO* items, int offset, int size, const std::vector<unsigned char>& data) {
  if (size <= 0) {
    return offset;
  }

  std::vector<unsigned char> buffer(size, 0);
  ReadBytes(buffer, data, offset, size);
  std::uint32_t consumed = 0;
  ITEM_INFO item;
  std::vector<unsigned char> remaining(buffer);
  for (int i = 0; i < 10; ++i) {
    consumed += item.Deserialize(remaining);
    items[i] = item;
    if (consumed >= buffer.size()) {
      break;
    }

    std::memcpy(remaining.data(), buffer.data() + consumed, buffer.size() - consumed);
  }

  return offset;
}
