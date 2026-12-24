#include "Client/Mode/GameModeEnums.h"
#include "UI/Items/UIItemCollectionWnd.h"
#include "UI/Menu/UIMenuIconWnd.h"
#include "UI/Status/UIPetInfoWnd.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeResultEnums.h"
#include "Client/Mode/CGameMode.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Actors/ActorEnums.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Skills/SkillUnitId.h"
#include "Network/Packets/ModeResultEnums.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Client/Replay/Replay.h"
#include "Contents/Achievement/AchievementMgr.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Skills/GraffiSkill.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "File/File.h"
#include "File/FileCreation.h"
#include "Script/LuaScript.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Renderer.h"
#include "Resource/World/TerrainResource.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "UI/Rodex/UIRodexInboxWnd.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "UI/Party/UISeekPartyWnd.h"
#include "UI/Party/UISeekPartyMBWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Math/Vector3d.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/LanguageCharset.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <map>
#include <new>
#include <string>
#include <utility>
#include <vector>
#include <direct.h>
#include <io.h>
#include <windows.h>
#include <timeapi.h>
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "UI/Items/UIItemShopWnd.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Party/UIPartySettingWnd.h"
#include "UI/Rodex/UIRodexContentsWnd.h"
#include "UI/Skill/UISkillListWnd.h"
#include "UI/Chat/UINewChatWnd.h"

namespace {
  enum PetActKind : int {
    PET_ACT_FEMALE_SPEECH = SEX_FEMALE,
    PET_ACT_MALE_SPEECH = SEX_MALE,
    PET_ACT_CASH_EMOTION = 2,
  };
}

#pragma pack(push, 1)
struct ClanInfoPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ int clanId;
  /* 0008 */ char clanName[24];
  /* 0020 */ char masterName[24];
  /* 0038 */ char mapName[16];
  /* 0048 */ unsigned char allyCount;
  /* 0049 */ unsigned char hostileCount;
  /* 004A */ char relationNames[1][24];
};

struct ActorClanNamePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ char name[1];
};

struct ClanMemberCountPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t connectedMembers;
  /* 0004 */ std::uint16_t totalMembers;
};

struct RuneSetGradeEntry {
  /* 0000 */ std::uint32_t id;
  /* 0004 */ std::uint16_t grade;
  /* 0006 */ std::uint16_t gradeLevel;
};

struct RuneRewardStepEntry {
  /* 0000 */ std::uint32_t id;
  /* 0004 */ unsigned char step;
};

struct RuneListPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ unsigned char padding_0004;
  /* 0005 */ std::uint16_t tagId;
  /* 0007 */ std::uint16_t count;
};

struct RuneActivationPacket : RuneListPacket {
  /* 0009 */ std::uint32_t ids[1];
};

struct RuneSetGradesPacket : RuneListPacket {
  /* 0009 */ RuneSetGradeEntry entries[1];
};

struct RuneRewardStepsPacket : RuneListPacket {
  /* 0009 */ RuneRewardStepEntry entries[1];
};

struct RuneDecomposeResultPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ int itemIds[8];
  /* 0022 */ std::int16_t counts[8];
  /* 0032 */ unsigned char result;
};
static_assert(sizeof(RuneDecomposeResultPacket) == 0x33);

struct PackageItemTestEntry {
  /* 0000 */ int itemId;
  /* 0004 */ std::uint16_t rate;
  /* 0006 */ int count;
};

struct Item1718BasicRecord {
  /* 0000 */ std::int32_t itemId;
  /* 0004 */ std::uint32_t price;
  /* 0008 */ std::uint32_t realPrice;
  /* 000C */ unsigned char type;
  /* 000D */ std::uint16_t sprite;
  /* 000F */ std::uint32_t location;
};

struct Item1718IndexRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ std::uint32_t price;
  /* 0006 */ std::uint32_t realPrice;
};

struct HomunculusInfoPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[24];
  /* 001A */ unsigned char flags;
  /* 001B */ std::int16_t level;
  /* 001D */ std::int16_t hunger;
  /* 001F */ std::int16_t intimacy;
  /* 0021 */ int accessory;
  /* 0025 */ std::int16_t stats[8];
  /* 0035 */ std::int16_t hp;
  /* 0037 */ std::int16_t maxHp;
  /* 0039 */ std::int16_t sp;
  /* 003B */ std::int16_t maxSp;
  /* 003D */ int exp;
  /* 0041 */ int maxExp;
  /* 0045 */ std::int16_t skillPoints;
  /* 0047 */ std::int16_t attackRange;
};

struct HomunculusInfoPacket2 {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[24];
  /* 001A */ unsigned char flags;
  /* 001B */ std::int16_t level;
  /* 001D */ std::int16_t hunger;
  /* 001F */ std::int16_t intimacy;
  /* 0021 */ std::int16_t stats[8];
  /* 0031 */ int hp;
  /* 0035 */ int maxHp;
  /* 0039 */ std::int16_t sp;
  /* 003B */ std::int16_t maxSp;
  /* 003D */ int exp;
  /* 0041 */ int maxExp;
  /* 0045 */ std::int16_t skillPoints;
  /* 0047 */ std::int16_t attackRange;
};

struct HomunculusInfoPacket3 {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[24];
  /* 001A */ unsigned char flags;
  /* 001B */ std::int16_t level;
  /* 001D */ std::int16_t hunger;
  /* 001F */ std::int16_t intimacy;
  /* 0021 */ std::int16_t stats[8];
  /* 0031 */ int hp;
  /* 0035 */ int maxHp;
  /* 0039 */ int sp;
  /* 003D */ int maxSp;
  /* 0041 */ std::int64_t exp;
  /* 0049 */ std::int64_t maxExp;
  /* 0051 */ std::int16_t skillPoints;
  /* 0053 */ std::int16_t attackRange;
};

using ItemRewardOption = ItemOptionRecord;

struct ItemRewardPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ std::int16_t index;
  /* 0005 */ std::int16_t quantity;
  /* 0007 */ int itemId;
  /* 000B */ unsigned char type;
  /* 000C */ unsigned char identified;
  /* 000D */ unsigned char damaged;
  /* 000E */ unsigned char refine;
  /* 000F */ std::uint32_t cards[4];
  /* 001F */ ItemRewardOption options[5];
  /* 0038 */ std::uint16_t value;
  /* 003A */ unsigned char bound;
  /* 003B */ int location;
};

struct ItemRewardPacket2 {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ std::int16_t index;
  /* 0005 */ std::int16_t quantity;
  /* 0007 */ int itemId;
  /* 000B */ unsigned char type;
  /* 000C */ unsigned char identified;
  /* 000D */ unsigned char damaged;
  /* 000E */ std::uint32_t cards[4];
  /* 001E */ ItemRewardOption options[5];
  /* 0037 */ std::uint16_t value;
  /* 0039 */ unsigned char bound;
  /* 003A */ int location;
  /* 003E */ unsigned char refine;
  /* 003F */ unsigned char grade;
};

struct MinimapMarkerPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t key;
  /* 0006 */ std::int16_t x;
  /* 0008 */ std::int16_t y;
  /* 000A */ std::int16_t type;
  /* 000C */ std::int16_t color;
};

struct ActorSkillResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t source;
  /* 0006 */ std::uint32_t target;
  /* 000A */ std::uint16_t skill;
  /* 000C */ std::uint16_t x;
  /* 000E */ std::uint16_t y;
  /* 0010 */ int tick;
  /* 0014 */ int level;
  /* 0018 */ unsigned char flag;
  /* 0019 */ int result;
};

struct SimulationResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint32_t kind;
};

struct GroundSkillPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t owner;
  /* 000A */ std::int16_t x;
  /* 000C */ std::int16_t y;
  /* 000E */ unsigned char type;
  /* 000F */ unsigned char visible;
  /* 0010 */ unsigned char graffiti;
  /* 0011 */ char text[1];
};

struct GroundSkillPacket8 {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ std::uint32_t owner;
  /* 000C */ std::int16_t x;
  /* 000E */ std::int16_t y;
  /* 0010 */ unsigned char type;
  /* 0011 */ signed char level;
  /* 0012 */ unsigned char visible;
  /* 0013 */ char text[1];
};

struct GroundSkillPacket32 {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ std::uint32_t owner;
  /* 000C */ std::int16_t x;
  /* 000E */ std::int16_t y;
  /* 0010 */ int type;
  /* 0014 */ signed char level;
  /* 0015 */ unsigned char visible;
  /* 0016 */ char text[1];
};

struct GroundSkillPacketExtended {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ std::uint32_t owner;
  /* 000C */ std::int16_t x;
  /* 000E */ std::int16_t y;
  /* 0010 */ int type;
  /* 0014 */ signed char level;
  /* 0015 */ unsigned char visible;
  /* 0016 */ unsigned char flags;
  /* 0017 */ char text[1];
};

struct PACKET_ZC_PARTY_BOOKING_ACK_DELETE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t result;
};

struct PACKET_ZC_PARTY_BOOKING_ACK_REGISTER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t result;
};

struct PACKET_ZC_PARTY_BOOKING_ACK_SEARCH {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ bool moreResults;
  /* 0005 */ PARTY_BOOKING_AD_INFO entries[1];
};

struct PACKET_ZC_PARTY_BOOKING_NOTIFY_DELETE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int index;
};

struct PACKET_ZC_PARTY_BOOKING_NOTIFY_INSERT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ PARTY_BOOKING_AD_INFO entry;
};

struct PACKET_ZC_PARTY_BOOKING_NOTIFY_UPDATE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int index;
  /* 0006 */ short jobs[6];
};

struct PACKET_ZC_PC_CASH_POINT_UPDATE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int cashPoints;
  /* 0006 */ int kafraPoints;
  /* 000A */ std::int16_t result;
};

struct PACKET_ZC_PC_PURCHASE_ITEMLIST2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ Item1718BasicRecord items[1];
};

struct PACKET_ZC_PC_SELL_ITEMLIST {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ Item1718IndexRecord items[1];
};

struct PACKET_ZC_PET_ACT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t GID;
  /* 0006 */ int data;
};

struct PACKET_ZC_READ_BOOK {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int bookId;
  /* 0006 */ int page;
};

struct PACKET_ZC_REPLY_REMAINTIME {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int type;
  /* 0006 */ __time32_t expireTime;
  /* 000A */ int remainingTime;
};

struct PACKET_ZC_REQ_GROUPINFO_CHANGE_V2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int expOption;
  /* 0006 */ unsigned char itemPickupRule;
  /* 0007 */ unsigned char itemShareRule;
};

struct PACKET_ZC_ROOM_NEWENTRY {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ std::uint32_t owner;
  /* 0008 */ std::uint32_t id;
  /* 000C */ std::int16_t limit;
  /* 000E */ std::int16_t users;
  /* 0010 */ unsigned char type;
  /* 0011 */ char title[1];
};

struct PACKET_ZC_SE_PC_BUY_CASHITEM_RESULT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int itemId;
  /* 0006 */ std::int16_t result;
  /* 0008 */ int cashPoints;
  /* 000C */ int kafraPoints;
};

struct PACKET_ZC_SKILLMSG {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int messageId;
};

struct PACKET_ZC_RESULT_PACKAGE_ITEM_TEST {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ int itemId;
  /* 0008 */ PackageItemTestEntry entries[1];
};

struct PACKET_ZC_ACK_REQNAMEALL2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ char name[24];
  /* 001E */ char partyName[24];
  /* 0036 */ char guildName[24];
  /* 004E */ char positionName[24];
  /* 0066 */ int titleId;
};

struct PACKET_ZC_GRADE_ENCHANT_ACK {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t index;
  /* 0004 */ std::int16_t grade;
  /* 0006 */ int result;
};

struct PACKET_ZC_PCBANG_EFFECT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int exp;
  /* 0006 */ int drop;
  /* 000A */ int death;
};

struct PACKET_ZC_ADD_MEMBER_TO_GROUP4 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int accountId;
  /* 0006 */ int characterId;
  /* 000A */ int leader;
  /* 000E */ std::uint16_t job;
  /* 0010 */ std::uint16_t level;
  /* 0012 */ short x;
  /* 0014 */ short y;
  /* 0016 */ unsigned char offline;
  /* 0017 */ char partyName[24];
  /* 002F */ char memberName[24];
  /* 0047 */ char mapName[16];
  /* 0057 */ unsigned char itemPickupRule;
  /* 0058 */ unsigned char itemShareRule;
};

struct PACKET_ZC_EFST_SET_ENTER2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t targetId;
  /* 0006 */ std::int16_t type;
  /* 0008 */ std::uint32_t duration;
  /* 000C */ std::uint32_t remainingTime;
  /* 0010 */ int value1;
  /* 0014 */ int value2;
  /* 0018 */ int value3;
};

struct PACKET_ZC_MSG_STATE_CHANGE3 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t type;
  /* 0004 */ std::uint32_t targetId;
  /* 0008 */ unsigned char state;
  /* 0009 */ std::uint32_t duration;
  /* 000D */ std::uint32_t remainingTime;
  /* 0011 */ int value1;
  /* 0015 */ int value2;
  /* 0019 */ int value3;
};

struct PACKET_ZC_NOTIFY_EFFECT4 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int type;
  /* 000A */ std::int64_t value;
};

struct PACKET_ZC_SELECTCART {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ int identity;
  /* 0008 */ unsigned char types[1];
};

struct PACKET_ZC_NOTIFY_CLAN_CHAT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ char memberName[24];
  /* 001C */ char message[1];
};

struct PACKET_ZC_PARTY_CONFIG {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char refuseInvite;
};

struct PACKET_ZC_PC_PURCHASE_RESULT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char result;
};

struct PACKET_ZC_PLAY_NPC_BGM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_ZC_REFUSE_ENTER_ROOM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char result;
};

struct PACKET_ZC_SEARCH_STORE_INFO_FAILED {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char reason;
};

struct PACKET_ZC_SETTING_WHISPER_PC {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char type;
  /* 0003 */ unsigned char result;
};

struct PACKET_ZC_SETTING_WHISPER_PC2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
  /* 001A */ unsigned char type;
  /* 001B */ unsigned char result;
};
#pragma pack(pop)

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(Item1718BasicRecord) == 0x13);
static_assert(sizeof(Item1718IndexRecord) == 0x0A);
static_assert(sizeof(HomunculusInfoPacket) == 0x49);
static_assert(sizeof(HomunculusInfoPacket2) == 0x49);
static_assert(sizeof(HomunculusInfoPacket3) == 0x55);
static_assert(sizeof(ItemRewardPacket) == 0x3F);
static_assert(sizeof(ItemRewardPacket2) == 0x40);
static_assert(sizeof(ActorSkillResultPacket) == 0x1D);
#endif

static_assert(sizeof(PACKET_ZC_PARTY_BOOKING_ACK_DELETE) == 4);
static_assert(sizeof(PACKET_ZC_PARTY_BOOKING_ACK_REGISTER) == 4);
static_assert(sizeof(PACKET_ZC_PARTY_BOOKING_ACK_SEARCH) == 0x35);
static_assert(sizeof(PACKET_ZC_PARTY_BOOKING_NOTIFY_DELETE) == 6);
static_assert(sizeof(PACKET_ZC_PARTY_BOOKING_NOTIFY_INSERT) == 0x32);
static_assert(sizeof(PACKET_ZC_PARTY_BOOKING_NOTIFY_UPDATE) == 0x12);
static_assert(sizeof(PACKET_ZC_PC_CASH_POINT_UPDATE) == 0xC);
static_assert(sizeof(PACKET_ZC_PC_PURCHASE_ITEMLIST2) == 0x17);
static_assert(sizeof(PACKET_ZC_PC_SELL_ITEMLIST) == 0xE);
static_assert(sizeof(PACKET_ZC_PET_ACT) == 0xA);
static_assert(sizeof(PACKET_ZC_READ_BOOK) == 0xA);
static_assert(sizeof(PACKET_ZC_REPLY_REMAINTIME) == 0xE);
static_assert(sizeof(PACKET_ZC_REQ_GROUPINFO_CHANGE_V2) == 8);
static_assert(sizeof(PACKET_ZC_ROOM_NEWENTRY) == 0x12);
static_assert(sizeof(PACKET_ZC_SE_PC_BUY_CASHITEM_RESULT) == 0x10);
static_assert(sizeof(PACKET_ZC_SKILLMSG) == 6);
static_assert(sizeof(PACKET_ZC_RESULT_PACKAGE_ITEM_TEST) == 0x12);
static_assert(sizeof(PACKET_ZC_ACK_REQNAMEALL2) == 0x6A);
static_assert(sizeof(PACKET_ZC_GRADE_ENCHANT_ACK) == 0xA);
static_assert(sizeof(PACKET_ZC_PCBANG_EFFECT) == 0xE);
static_assert(sizeof(PACKET_ZC_ADD_MEMBER_TO_GROUP4) == 0x59);
static_assert(sizeof(PACKET_ZC_EFST_SET_ENTER2) == 0x1C);
static_assert(sizeof(PACKET_ZC_MSG_STATE_CHANGE3) == 0x1D);
static_assert(sizeof(PACKET_ZC_NOTIFY_EFFECT4) == 0x12);
static_assert(sizeof(PACKET_ZC_SELECTCART) == 9);
static_assert(sizeof(PACKET_ZC_NOTIFY_CLAN_CHAT) == 0x1D);
static_assert(sizeof(PACKET_ZC_PARTY_CONFIG) == 0x3);
static_assert(sizeof(PACKET_ZC_PC_PURCHASE_RESULT) == 0x3);
static_assert(sizeof(PACKET_ZC_PLAY_NPC_BGM) == 0x1A);
static_assert(sizeof(PACKET_ZC_REFUSE_ENTER_ROOM) == 0x3);
static_assert(sizeof(PACKET_ZC_SEARCH_STORE_INFO_FAILED) == 0x3);
static_assert(sizeof(PACKET_ZC_SETTING_WHISPER_PC) == 0x4);
static_assert(sizeof(PACKET_ZC_SETTING_WHISPER_PC2) == 0x1C);
struct GroundSkillSpawnData {
  /* 0000 */ std::uint32_t aid;
  /* 0004 */ std::uint32_t owner;
  /* 0008 */ int type;
  /* 000C */ int x;
  /* 0010 */ int y;
  /* 0014 */ unsigned char visible;
  /* 0018 */ int level;
};

static_assert(sizeof(GroundSkillSpawnData) == 0x1C);
struct GroundSkillExtendedData {
  /* 0000 */ GroundSkillSpawnData skill;
  /* 001C */ unsigned flags;
};

struct GroundSkillArgumentData {
  /* 0000 */ GroundSkillExtendedData extended;
  /* 0020 */ int value;
};

static_assert(sizeof(GroundSkillExtendedData) == 0x20);
static_assert(sizeof(GroundSkillArgumentData) == 0x24);

// OFFSET: 0x00D40E40
// FUNCTION: fn_21822
void CGameMode::ReceiveGroundSkillExtended(const unsigned char* record) {
  const GroundSkillPacketExtended& packet = *reinterpret_cast<const GroundSkillPacketExtended*>(record);
  const int skillType = packet.type;
  switch (skillType) {
  case UNT_GRAFFITI: {
    if (packet.length <= 23) {
      return;
    }
    CGraffiSkill* skill = new CGraffiSkill;
    skill->SendMsg(nullptr, AM_SETMASTERGID, packet.aid, 0, 0, 0, 0, 0);
    const int address = reinterpret_cast<int>(packet.text);
    const int x = packet.x;
    const int y = packet.y;
    skill->SendMsg(nullptr, AM_SET_SKILL, address, x, y, 0, 0, 0);
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
    return;
  }
  case UNT_SHINKIROU:
    this->SpawnMirrorActor(packet.aid, packet.owner, packet.x, packet.y);
    return;
  }

  GroundSkillArgumentData arguments;
  GroundSkillExtendedData& data = arguments.extended;
  data.skill.x = packet.x;
  data.skill.y = packet.y;
  const unsigned char visible = packet.visible;
  data.skill.visible = visible;
  data.skill.type = skillType;
  data.skill.level = packet.level;
  data.skill.aid = packet.aid;
  data.skill.owner = packet.owner;
  data.flags = packet.flags;
  if (data.skill.owner != g_session.m_aid && !visible) {
    const auto found = std::find_if(this->m_skillUnitIds.begin(), this->m_skillUnitIds.end(), [&data](std::uint32_t id) { return data.skill.aid == id; });
    if (found != this->m_skillUnitIds.end()) {
      this->m_skillUnitIds.erase(found);
      data.skill.visible = 0;
    }
  }
  if (data.skill.visible) {
    this->m_skillUnitIds.push_back(packet.aid);
  }

  CSkill* skill = this->scene->GetSkillByAID(packet.aid);
  if (!skill) {
    const int type = packet.type;
    if (!((type >= JT_WARPNPC && type < JT_MON_BEGIN) || (type > JT_MON_BEGIN && type < JT_MONSTER_LAST) ||
          static_cast<unsigned>(type) - JT_EXTENDED_JOB_NAME_START <= JT_EXTENDED_JOB_NAME_END - JT_EXTENDED_JOB_NAME_START - 1u)) {
      return;
    }
    skill = new (std::nothrow) CSkill(packet.aid);
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
    if (!skill) {
      return;
    }
  }
  skill->sourceActorId = packet.owner;
  const int address = reinterpret_cast<int>(&data);
  skill->SendMsg(nullptr, AM_SKILLSTANDENTRY, address, 0, 0, 0, 0, 0);
}

// OFFSET: 0x00D413F0
// FUNCTION: fn_21824
void CGameMode::SpawnGroundSkill(std::uint32_t aid, std::uint32_t owner, int value, std::int16_t x, std::int16_t y, int type, signed char level, unsigned char visible, unsigned char flags) {
  if (type != UNT_SHINKIROU) {
    GroundSkillArgumentData data;
    data.extended.skill.aid = aid;
    data.extended.skill.type = type;
    data.extended.skill.x = x;
    data.extended.skill.y = y;
    data.extended.skill.visible = visible;
    data.extended.skill.owner = owner;
    data.value = value;
    data.extended.skill.level = level;
    data.extended.flags = flags;
    if (g_session.m_aid != owner && !visible) {
      const auto found = std::find_if(this->m_skillUnitIds.begin(), this->m_skillUnitIds.end(), [aid](std::uint32_t id) { return aid == id; });
      if (this->m_skillUnitIds.end() != found) {
        this->m_skillUnitIds.erase(found);
        data.extended.skill.visible = 0;
      }
    } else if (visible) {
      this->m_skillUnitIds.push_back(aid);
    }
    CSkill* skill = this->scene->GetSkillByAID(aid);
    if (!skill) {
      if (!((type >= JT_WARPNPC && type < JT_MON_BEGIN) || (type > JT_MON_BEGIN && type < JT_MONSTER_LAST) ||
            static_cast<unsigned>(type) - JT_EXTENDED_JOB_NAME_START <= JT_EXTENDED_JOB_NAME_END - JT_EXTENDED_JOB_NAME_START - 1u)) {
        return;
      }
      skill = new (std::nothrow) CSkill(aid);
      this->scene->objects.push_back(skill);
      this->scene->skills.push_back(skill);
      if (!skill) {
        return;
      }
    }
    skill->sourceActorId = owner;
    const int address = reinterpret_cast<int>(&data);
    skill->SendMsg(nullptr, AM_SKILLSTANDENTRY, address, 0, 0, 0, 0, 0);
  } else {
    this->SpawnMirrorActor(aid, owner, x, y);
  }

}

struct GameOptionEntry {
  /* 0000 */ int id;
  /* 0004 */ int value;
};

// OFFSET: 0x00D3B690
// FUNCTION: fn_21781
void CGameMode::ReceivePartyBookingRegisterResult(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PARTY_BOOKING_ACK_DELETE*>(packet);
  switch (value->result) {
  case PARTY_BOOKING_DELETE_FAILED:
    g_windowMgr.Confirm(LookupMessage(MSI_PARTY_AD_DELETE_FAILED), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case PARTY_BOOKING_DELETE_NOT_EXIST:
    g_windowMgr.Confirm(LookupMessage(MSI_PARTY_NOT_EXIST_AD), 0, true, false, 0, "메시지", 280, 120, 0);
    [[fallthrough]];
  case PARTY_BOOKING_DELETE_SUCCESS:
  case PARTY_BOOKING_DELETE_EXPIRED:
    g_windowMgr.CloseWindow(WID_SEEKPARTYWND);
    break;
  }
}

// OFFSET: 0x00D3B730
// FUNCTION: fn_21782
void CGameMode::ReceivePartyBookingUpdateResult(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PARTY_BOOKING_ACK_REGISTER*>(packet);
  const std::int16_t result = value->result;
  if (result == PARTY_BOOKING_REGISTER_SUCCESS) {
    g_session.m_partyBooking.registeredTick = GetTickCount();
    g_windowMgr.EnsureWindow(WID_SEEKPARTYWND);
    UISeekPartyWnd* seekWindow = static_cast<UISeekPartyWnd*>(g_windowMgr.LookupWindow(WID_SEEKPARTYWND));
    if (seekWindow) {
      UISeekPartyMBWnd* jobWindow = static_cast<UISeekPartyMBWnd*>(g_windowMgr.LookupWindow(WID_SEEKPARTYMBWND));
      if (jobWindow) {
        seekWindow->SetJobs(jobWindow->m_registration.detail.job);
        g_windowMgr.CloseWindow(WID_SEEKPARTYMBWND);
      }
    }
  } else if (result == PARTY_BOOKING_REGISTER_TIMEOUT) {
    g_windowMgr.Confirm(LookupMessage(MSI_PARTY_FAILED_TIMEOUT), 0, true, false, 0, "메시지", 280, 120, 0);
  } else {
    g_windowMgr.Confirm(LookupMessage(MSI_PARTY_REGISTRATION_FAILED), 0, true, false, 0, "메시지", 280, 120, 0);
  }
}

// OFFSET: 0x00D3B7F0
// FUNCTION: fn_21783
void CGameMode::ReceivePartyBookingSearchResult(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PARTY_BOOKING_ACK_SEARCH*>(packet);
  const int size = value->packetLength - 5;
  const int count = size / sizeof(PARTY_BOOKING_AD_INFO);
  PARTY_BOOKING_AD_INFO* infos = new PARTY_BOOKING_AD_INFO[count];
  std::memcpy(infos, value->entries, size);
  g_session.m_partyBooking.m_filterEnabled = true;
  UIWindow* window = g_windowMgr.LookupWindow(WID_SEEKPARTYLISTWND);
  if (!window) {
    return;
  }

  if (size == 0) {
    g_windowMgr.Confirm(LookupMessage(MSI_PARTY_SEARCH_FAILED), 0, true, false, 0, "메시지", 280, 120, 0);
    g_session.m_partyBooking.m_lastPage = false;
    window->Invalidate();
    return;
  }

  g_session.m_partyBooking.AddEntries(infos, count, value->moreResults);
  window->Invalidate();
}

// OFFSET: 0x00D3B8D0
// FUNCTION: fn_21784
void CGameMode::ReceivePartyBookingDelete(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PARTY_BOOKING_NOTIFY_DELETE*>(packet);
  g_session.m_partyBooking.Remove(value->index);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_SEEKPARTYLISTWND)) {
    window->Invalidate();
  }
}

// OFFSET: 0x00D3B910
// FUNCTION: fn_21785
void CGameMode::ReceivePartyBookingInsert(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PARTY_BOOKING_NOTIFY_INSERT*>(packet);
  g_session.m_partyBooking.OnAdvertisement(value->entry);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_SEEKPARTYLISTWND)) {
    window->Invalidate();
  }
}

// OFFSET: 0x00D3B960
// FUNCTION: fn_21786
void CGameMode::ReceivePartyBookingUpdate(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PARTY_BOOKING_NOTIFY_UPDATE*>(packet);
  g_session.m_partyBooking.SetJobs(value->index, value->jobs);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_SEEKPARTYLISTWND)) {
    window->Invalidate();
  }
}

// OFFSET: 0x00D3B9A0
// FUNCTION: fn_21787
void CGameMode::ReceiveToggleNotice(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_PARTY_CONFIG*>(data);
  g_session.replaySessionFlag = packet->refuseInvite;
  const char* message = LookupMessage(g_session.replaySessionFlag == 0 ? MSI_INVITE_PARTY_ACCEPT : MSI_INVITE_PARTY_REFUSE);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x64FFFF, 0, 0, 0);
}

// OFFSET: 0x00D3BF00
// FUNCTION: fn_21791
void CGameMode::ReceivePendingResult(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PC_CASH_POINT_UPDATE*>(packet);
  std::string text;
  std::uint32_t color = 0xFF;
  switch (value->result) {
  case ERROR_TYPE_NONE:
  case ERROR_TYPE_PURCHASE_PARTIAL:
    g_session.m_cashPoints = value->cashPoints;
    g_session.m_kafraPoints = value->kafraPoints;
    if (g_windowMgr.itemShopWnd) {
      g_windowMgr.itemShopWnd->Invalidate();
    }
    if (value->result == ERROR_TYPE_PURCHASE_PARTIAL) {
      text = LookupMessage(MSI_CASH_FAILED_BUY_SOME);
    } else {
      color = 0xFFFF00;
      text = LookupMessage(MSI_DEAL_SECCESS);
    }
    break;
  case ERROR_TYPE_NPC:
    text = LookupMessage(MSI_BUY_CASH_FAIL_NPC);
    break;
  case ERROR_TYPE_SYSTEM:
    text = LookupMessage(MSI_BUY_CASH_FAIL_SYSTEM);
    break;
  case ERROR_TYPE_INVENTORY_WEIGHT:
    text = LookupMessage(MSI_OVER_WEIGHT);
    break;
  case ERROR_TYPE_EXCHANGE:
    text = LookupMessage(MSI_BUY_CASH_FAIL_EXCHANGE);
    break;
  case ERROR_TYPE_ITEM_ID:
    text = LookupMessage(MSI_BUY_CASH_FAIL_ITEM_ID);
    break;
  case ERROR_TYPE_MONEY:
    text = LookupMessage(MSI_BUY_CASH_FAIL_MONEY);
    break;
  case ERROR_TYPE_AMOUNT:
    text = LookupMessage(MSI_CASH_FAILED_TOTAL_CNT);
    break;
  case ERROR_TYPE_KIND_COUNT_OVER:
    text = LookupMessage(MSI_SKILL_INVENTORY_KINDCNT_OVER);
    break;
  }

  if (!text.empty()) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), color, 0, 0, 0);
  }
}

// OFFSET: 0x00D3C1C0
// FUNCTION: fn_21792
void CGameMode::ReceiveItem1718BasicList(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PC_PURCHASE_ITEMLIST2*>(packet);
  g_session.ClearTradeItems();
  const std::int64_t count = (static_cast<std::int64_t>(value->packetLength) - 4) / 19;
  for (std::int64_t index = 0; index < count; ++index) {
    Item1718BasicRecord record;
    memcpy_s(&record, sizeof(record), &value->items[index], sizeof(record));
    RawItemBasic item = {};
    _itoa(record.itemId, item.itemId, 10);
    item.price = record.price;
    item.realPrice = record.realPrice;
    item.type = record.type;
    item.location = record.location;
    item.sprite = record.sprite;
    item.id = -1;
    item.identified = 1;
    g_session.AddShopItem(item, 0);
  }

  if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMSHOPWND)) {
    window->SendMsg(nullptr, UM_SETTITLE, 0, 0, 0, 0);
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMPURCHASEWND)) {
    window->SendMsg(nullptr, UM_SETTITLE, 0, 0, 0, 0);
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D3C4F0
// FUNCTION: fn_21793
void CGameMode::ReceiveItem1718Result(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_PC_PURCHASE_RESULT*>(data);
  switch (packet->result) {
  case PURCHASE_SUCCEED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DEAL_SECCESS)), 0xFFFF00, 0, 0, 0);
    break;
  case PURCHASE_FAIL_MONEY:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INSUFFICIENT_MONEY)), 0xFF, 0, 0, 0);
    break;
  case PURCHASE_FAIL_COUNT:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INSUFFICIENT_OVER_COUNT)), 0xFF, 0, 0, 0);
    break;
  case PURCHASE_FAIL_WEIGHT:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    break;
  case PURCHASE_FAIL_EACHITEM_COUNT:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PURCHASE_FAIL_EACHITEM_COUNT)), 0xFF, 0, 0, 0);
    break;
  case PURCHASE_SENT_BY_RODEX:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SEND_PURCHASES_BY_RODEX)), 0xFFFF00, 0, 0, 0);
    break;
  case PURCHASE_EXCHANGE_FAILED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCHANGED_FAILED)), 0xFF, 0, 0, 0);
    break;
  case PURCHASE_EXCHANGE_SUCCEEDED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EXCHANGED_SUCCEEDED)), 0xFFFF00, 0, 0, 0);
    break;
  case PURCHASE_OUT_OF_STOCK:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_OUT_OF_STOCK)), 0xFF, 0, 0, 0);
    break;
  case PURCHASE_NO_EXCHANGE_ITEM:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_ITEM_FOR_EXCHANGE)), 0xFF, 0, 0, 0);
    break;
  }

  g_windowMgr.CloseWindow(WID_ITEMSHOPWND);
  g_windowMgr.CloseWindow(WID_ITEMPURCHASEWND);
}

// OFFSET: 0x00D3C710
// FUNCTION: fn_21794
void CGameMode::ReceiveItem1718IndexList(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PC_SELL_ITEMLIST*>(packet);
  g_session.ClearTradeItems();
  const int count = (value->packetLength - 4) / sizeof(Item1718IndexRecord);
  for (int i = 0; i < count; ++i) {
    const Item1718IndexRecord record = value->items[i];
    ITEM_INFO owned = g_session.LookupClientItemByIdentity(record.index);
    if (owned.itemIndex > 0 && (owned.placeEtcTab == 0 || g_session.hotkeyAndSortOptions[10] == 0)) {
      RawItemBasic item = {};
      item.id = record.index;
      strcpy_s(item.itemId, sizeof(item.itemId), owned.itemId.c_str());
      item.price = record.price;
      item.realPrice = record.realPrice;
      item.type = owned.itemType;
      item.identified = owned.identified;
      g_session.AddShopItem(item, 1);
    }
  }

  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMSHOPWND);
  window->SendMsg(nullptr, UM_SETTITLE, 1, 0, 0, 0);
  window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  g_windowMgr.EnsureWindow(WID_ITEMSELLWND)->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

#pragma pack(push, 1)
struct PACKET_ZC_PC_SELL_RESULT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D3C910
// FUNCTION: fn_51055
void CGameMode::ReceiveSellResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_PC_SELL_RESULT*>(data);
  switch (packet->result) {
  case SELL_SUCCEED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DEAL_SECCESS)), 0xFFFF00, 0, 0, 0);
    break;
  case SELL_FAIL:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DEAL_FAIL)), 0xFF, 0, 0, 0);
    break;
  }
  g_session.ClearTradeItems();
  g_windowMgr.CloseWindow(WID_ITEMSHOPWND);
  g_windowMgr.CloseWindow(WID_ITEMSELLWND);
}

// OFFSET: 0x00D3CC10
// FUNCTION: fn_21796
void CGameMode::ReceivePetAct(unsigned char* packet) {
  auto* pet = reinterpret_cast<PACKET_ZC_PET_ACT*>(packet);
  CRenderObject* actor = this->scene->GetGameActorByAID(pet->GID);
  if (!actor) {
    return;
  }

  const auto [kind, value] = std::make_pair(pet->data % 10, pet->data / 10);
  if (kind == PET_ACT_CASH_EMOTION) {
    const std::int64_t emotion = value;
    const std::int64_t basePack = g_cashEmotionMgr->BasePackId();
    actor->SendMsg(nullptr, AM_CASH_EMOTION, basePack, emotion, 0, 0, 0, 0);
    return;
  }

  pet->data = value / 10;
  char talk[256];
  std::memset(talk, 0, sizeof(talk));
  g_session.GetPetTalkText(pet->data / 10, value % 10, pet->data % 10, talk);
  if (talk[0]) {
    char speech[256];
    g_session.FormatMonsterSpeech(talk, speech, pet->GID, 1 - kind);
    if (std::strcmp(speech, "") != 0) {
      const std::int64_t text = reinterpret_cast<std::intptr_t>(speech);
      actor->SendMsg(nullptr, AM_CHAT, text, 0, 0, 0, 0, 0);
      if (!g_serviceOptions.Get(TT_NOTALKMSG_ON_OFF) && !g_serviceOptions.Get(TT_NOTALKMSG2_ON_OFF)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(speech), 0xFAFAFA, 0, 0, 0);
      }
    }
  }
}

// OFFSET: 0x00D3CDF0
// FUNCTION: fn_21797
void CGameMode::NotifyPetEvolutionResult(int result) {
  switch (result) {
  case PET_EVOLUTION_UNKNOWN_FAILURE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PET_EVOLUTION_FAIL_UNKNOWN)), 0xFF, 0, 0, 0);
    break;
  case PET_EVOLUTION_NO_CALLED_PET:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PET_EVOLUTION_FAIL_NOTEXIST_CALLPET)), 0xFF, 0, 0, 0);
    break;
  case PET_EVOLUTION_NOT_PET_EGG:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PET_EVOLUTION_FAIL_NOT_PETEGG)), 0xFF, 0, 0, 0);
    break;
  case PET_EVOLUTION_NO_RECIPE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PET_EVOLUTION_FAIL_RECIPE)), 0xFF, 0, 0, 0);
    break;
  case PET_EVOLUTION_NO_MATERIAL:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PET_EVOLUTION_FAIL_MATERIAL)), 0xFF, 0, 0, 0);
    break;
  case PET_EVOLUTION_FAMILIAR_FAILURE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PET_EVOLUTION_FAIL_RG_FAMILIAR)), 0xFF, 0, 0, 0);
    break;
  case PET_EVOLUTION_RESET_SELECTION:
    g_session.ResetPetEggAndJob();
    break;
  }
}

// OFFSET: 0x00D3CEC0
// FUNCTION: fn_21798
void CGameMode::PlayBgm(unsigned char type, std::string name) {
  if (!g_serviceOptions.Get(TT_MUSIC_ON_OFF)) {
    return;
  }

  g_soundMgr->StopStreams();
  switch (type) {
  case SOUND_ACT_PLAY: {
    CSoundMgr* soundMgr = g_soundMgr;
    soundMgr->PlayStream(FormatOwnedString("bgm\\%s.mp3", name.c_str()).c_str(), 0, false);
    g_soundMgr->secondaryEnabled = 0;
    break;
  }
  case SOUND_ACT_REPEAT: {
    CSoundMgr* soundMgr = g_soundMgr;
    soundMgr->PlayStream(FormatOwnedString("bgm\\%s.mp3", name.c_str()).c_str(), 1, false);
    g_soundMgr->secondaryEnabled = 1;
    break;
  }
  case SOUNT_ACT_STOP: {
    CSoundMgr* soundMgr = g_soundMgr;
    soundMgr->SetDefaultName(g_session.GetBgmFileName(this->MapName().c_str()));
    g_soundMgr->secondaryEnabled = 0;
    break;
  }
  }
}

// OFFSET: 0x00D3D0F0
// FUNCTION: fn_21799
void CGameMode::ReceiveNpcBgm(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_PLAY_NPC_BGM*>(data);
  if (g_serviceOptions.Get(TT_MUSIC_ON_OFF)) {
    const std::string path = std::string("bgm\\") + packet->name + std::string(".mp3");
    g_soundMgr->PlayStream(path.c_str(), 1, true);
    g_soundMgr->secondaryEnabled = 1;
  }
}

// OFFSET: 0x00D3D2E0
// FUNCTION: fn_21800
void CGameMode::IgnoreRemovedPacket1(const unsigned char*) {
}

// OFFSET: 0x00D3D390
// FUNCTION: fn_21802
void CGameMode::ReceiveHomunculusInfo(const unsigned char* data) {
  const HomunculusInfoPacket* packet = reinterpret_cast<const HomunculusInfoPacket*>(data);
  char* name = g_session.m_homunName;
  int* stats = g_session.m_homunStats;
  if (g_serviceType == ServiceGermany || g_serviceType == ServiceBrazil || g_serviceType == ServiceVietnam) {
    std::sprintf(name, "%s", packet->name);
  } else {
    std::sprintf(name, packet->name);
  }

  g_session.homunFriendly = packet->intimacy;
  g_session.homunAccessory = packet->accessory;
  g_session.homunNameModified = packet->flags;
  for (int i = 0; i < 8; ++i) {
    stats[i] = packet->stats[i];
  }
  g_session.m_homunLevel = packet->level;
  g_session.m_homunHp = packet->hp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunSp = packet->sp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunMaxHp = packet->maxHp;
  g_session.RefreshHomunculusInfo();
  g_session.homunMaxSp = packet->maxSp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunExp = packet->exp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunMaxExp = packet->maxExp;
  g_session.RefreshHomunculusInfo();
  g_session.homunHunger = packet->hunger;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunSkillPoint = packet->skillPoints;
  g_session.InvalidateWindowFrames();
  g_session.m_homunAttackRange = packet->attackRange;
  if (g_windowMgr.homunculusSkillWnd) {
    g_windowMgr.homunculusSkillWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  int& notified = g_session.m_homunHungerNotified;
  const std::int16_t state = packet->hunger;
  if ((state == 1 || state == 5 || state == 10) && notified != state) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_HOMUN_HUNGRY)), 0xFF, 0, 0, 0);
    notified = packet->hunger;
  }
}

// OFFSET: 0x00D3D710
// FUNCTION: fn_21803
void CGameMode::ReceiveHomunculusInfo3(const unsigned char* data) {
  if (!data) {
    return;
  }

  const HomunculusInfoPacket3* packet = reinterpret_cast<const HomunculusInfoPacket3*>(data);
  int* stats = g_session.m_homunStats;
  StringFormat(g_session.m_homunName, 32, static_cast<std::size_t>(-1), "%s", packet->name);
  g_session.homunNameModified = packet->flags;
  g_session.m_homunLevel = packet->level;
  g_session.homunHunger = packet->hunger;
  g_session.RefreshHomunculusInfo();
  int& notified = g_session.m_homunHungerNotified;
  const int state = packet->hunger;
  switch (state) {
  case 1:
  case 5:
  case 10:
    if (notified != state) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_HOMUN_HUNGRY)), 0xFF, 0, 0, 0);
      notified = packet->hunger;
    }
  }

  g_session.homunFriendly = packet->intimacy;
  for (int i = 0; i < 8; ++i) {
    stats[i] = packet->stats[i];
  }
  g_session.m_homunHp = packet->hp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunMaxHp = packet->maxHp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunSp = packet->sp;
  g_session.RefreshHomunculusInfo();
  g_session.homunMaxSp = packet->maxSp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunExp = packet->exp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunMaxExp = packet->maxExp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunSkillPoint = packet->skillPoints;
  g_session.InvalidateWindowFrames();
  if (g_windowMgr.homunculusSkillWnd) {
    g_windowMgr.homunculusSkillWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  g_session.m_homunAttackRange = packet->attackRange;
  if (UIHomunInfoWnd* window = g_windowMgr.homunInfoWnd) {
    window->expBar->FillBackground(0xFFFFFF);
    window->expBar->SetValues(g_session.m_homunExp, g_session.m_homunMaxExp);
    window->intimacyBar->SetValues(&g_session.homunHunger, &g_session.homunMaxHunger);
  }
}

// OFFSET: 0x00D3D910
// FUNCTION: fn_21804
void CGameMode::ReceiveHomunculusInfo2(const unsigned char* data) {
  const HomunculusInfoPacket2* packet = reinterpret_cast<const HomunculusInfoPacket2*>(data);
  char* name = g_session.m_homunName;
  int* stats = g_session.m_homunStats;
  if (g_serviceType == ServiceGermany || g_serviceType == ServiceBrazil || g_serviceType == ServiceVietnam) {
    std::sprintf(name, "%s", packet->name);
  } else {
    std::sprintf(name, packet->name);
  }

  g_session.homunFriendly = packet->intimacy;
  g_session.homunNameModified = packet->flags;
  for (int i = 0; i < 8; ++i) {
    stats[i] = packet->stats[i];
  }
  g_session.m_homunLevel = packet->level;
  g_session.m_homunHp = packet->hp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunSp = packet->sp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunMaxHp = packet->maxHp;
  g_session.RefreshHomunculusInfo();
  g_session.homunMaxSp = packet->maxSp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunExp = packet->exp;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunMaxExp = packet->maxExp;
  g_session.RefreshHomunculusInfo();
  g_session.homunHunger = packet->hunger;
  g_session.RefreshHomunculusInfo();
  g_session.m_homunSkillPoint = packet->skillPoints;
  g_session.InvalidateWindowFrames();
  g_session.m_homunAttackRange = packet->attackRange;
  if (g_windowMgr.homunculusSkillWnd) {
    g_windowMgr.homunculusSkillWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  int& notified = g_session.m_homunHungerNotified;
  const std::int16_t state = packet->hunger;
  if ((state == 1 || state == 5 || state == 10) && notified != state) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_HOMUN_HUNGRY)), 0xFF, 0, 0, 0);
    notified = packet->hunger;
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_PROPERTY_PET {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
  /* 001A */ unsigned char modified;
  /* 001B */ std::int16_t level;
  /* 001D */ std::int16_t fullness;
  /* 001F */ std::int16_t relationship;
  /* 0021 */ std::uint16_t itemId;
  /* 0023 */ std::int16_t job;
};
#pragma pack(pop)

// OFFSET: 0x00D3DAE0
// FUNCTION: fn_51137
void CGameMode::ReceivePetProperty(unsigned char* data) {
  auto* packet = reinterpret_cast<PACKET_ZC_PROPERTY_PET*>(data);
  g_session.petJob = packet->job;
  std::int16_t &value = packet->level;
  if (value < 10000) {
    sprintf(g_session.petName, packet->name);
    g_session.petPreviousHunger = g_session.petHunger;
    g_session.petHunger = packet->fullness;
    g_session.m_petFriendly = packet->relationship;
    g_session.petAccessory = packet->itemId;
    if (UIPetInfoWnd *window = g_windowMgr.petInfoWnd) {
      window->UpdateFriendlyGauge();
      window->nameEdit->SetText(g_session.petName);
      window->Invalidate();
    }
    g_session.m_petNameModified = packet->modified;
    g_session.petLevel = value;
  } else {
    value -= 10000;
    if (UIItemCollectionWnd *window = static_cast<UIItemCollectionWnd *>(g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND))) {
      window->m_petLevel = value;
      window->m_petHunger = packet->fullness;
      window->m_petFriendly = packet->relationship;
      window->m_petAccessory = packet->itemId;
      window->m_petRenamed = packet->modified;
      sprintf(reinterpret_cast<char *>(window->m_petName), packet->name);
      window->SendMsg(nullptr, UM_SETTEXT, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D3DC00
// FUNCTION: fn_21805
void CGameMode::ReceiveMinimapMarker(const unsigned char* data) {
  const MinimapMarkerPacket* packet = reinterpret_cast<const MinimapMarkerPacket*>(data);
  std::int16_t x = packet->x;
  std::int16_t y = packet->y;
  if (packet->type == QTYPE_NONE) {
    x = -1;
    y = -1;
  }

  this->minimapMarkers[packet->key].x = x;
  this->minimapMarkers[packet->key].y = y;
  this->minimapMarkers[packet->key].effectType = packet->type;
  this->minimapMarkers[packet->key].questIconId = packet->color;
  if (g_windowMgr.miniMapWnd) {
    for (auto it = this->minimapMarkers.begin(); it != this->minimapMarkers.end(); ++it) {
      if (0 != it->second.questIconId) {
        g_windowMgr.miniMapWnd->SendMsg(nullptr, UM_MINIMAP_ADD_QUEST_MARK, it->second.effectType, it->second.questIconId, it->second.x, it->second.y);
      }
    }
  }
}

// OFFSET: 0x00D3DD20
// FUNCTION: fn_21806
void CGameMode::ReceiveBookOpen(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_READ_BOOK*>(packet);
  char number[12];
  _itoa(value->bookId, number, 10);
  char path[260];
  if (g_serviceType == ServiceGermany) {
    std::sprintf(path, "%sbook\\%s.txt", g_serverLanguage->servicePrefix.c_str(), number);
  } else {
    std::sprintf(path, "book\\%s.txt", number);
  }

  CFile file;
  if (!file.Open(path, 0, true, false)) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("책이 없습니다"), 0xFF, 0, 0, 0);
  } else {
    g_windowMgr.EnsureWindow(WID_BOOKWND)->SendMsg(nullptr, UM_GETBOOKCONTENTS, reinterpret_cast<std::intptr_t>(number), 287, value->page, 0);
    file.Close();
  }
}

// OFFSET: 0x00D3DF40
// FUNCTION: fn_21807
void CGameMode::ReceiveChatRoomEntryFailure(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_REFUSE_ENTER_ROOM*>(data);
  this->isWaitingEnterRoom = 0;

  switch (packet->result) {
  case ENTERROOM_FULL:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TOO_MANY_PEOPLE_IN_ROOM)), 0xFF, 0, 0, 0);
    break;
  case ENTERROOM_WRONG_PASSWORD:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INCORRECT_PASSWORD)), 0xFF, 0, 0, 0);
    break;
  case ENTERROOM_KICKED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_YOU_HAVE_BANNED_FROM_THE_ROOM)), 0xFF, 0, 0, 0);
    break;
  case REFUSETYPE_ZENY:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INSUFFICIENT_MONEY)), 0xFF, 0, 0, 0);
    break;
  case REFUSETYPE_LOWLEVEL:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_ENOUGH_LEVEL)), 0xFF, 0, 0, 0);
    break;
  case REFUSETYPE_HIGHLEVEL:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TOO_HIGH_LEVEL)), 0xFF, 0, 0, 0);
    break;
  case REFUSETYPE_JOB:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_ACCEPTABLE_JOB)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D3E0B0
// FUNCTION: fn_21808
void CGameMode::IgnoreRemovedPacket2(const unsigned char*) {
}

// OFFSET: 0x00D3E0C0
// FUNCTION: fn_21809
void CGameMode::ReceiveBillingInfo(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_REPLY_REMAINTIME*>(packet);
  char text[512];
  std::memset(text, 0, sizeof(text));
  if (g_serviceType == ServiceChina) {
    switch (value->type) {
    case BILLING_PLAN_EXPIRES_AT_DATE:
      std::sprintf(text, LookupMessage(MSI_BILLING_1), value->expireTime / 86400 + 1);
      break;
    case BILLING_PLAN_REMAINING_PLAY_TIME:
      std::sprintf(text, LookupMessage(MSI_BILLING_2), value->remainingTime / 3600, value->remainingTime % 3600 / 60, value->remainingTime % 60);
      break;
    }
  } else {
    __time32_t now;
    _time32(&now);
    _localtime32(&now);
    const __time32_t* expireTime = &value->expireTime;
    const tm* expire = _localtime32(expireTime);
    const int type = value->type;
    if (type >= BILLING_PLAN_PACKAGE_MIN && type <= BILLING_PLAN_PACKAGE_MAX) {
      if (type & BILLING_PACKAGE_PC_BANG_SILVER) {
        std::strcat(text, "(PC방-실버) ");
      }
      if (type & BILLING_PACKAGE_PC_BANG_GOLD) {
        std::strcat(text, "(PC방-골드) ");
      }
      if (type & BILLING_PACKAGE_PC_BANG_SPECIAL) {
        std::strcat(text, "(PC방-스페셜) ");
      }
      if (type & BILLING_PACKAGE_PREMIUM) {
        std::strcat(text, "프리미엄 정액 요금제");
        if (type & BILLING_PACKAGE_ADVANCED) {
          std::strcat(text, " + Advanced Package");
        } else {
          if (type & BILLING_PACKAGE_EXP_UP) {
            std::strcat(text, " + Exp UP");
          }
          if (type & BILLING_PACKAGE_ITEM_UP) {
            std::strcat(text, " + Item UP");
          }
          if (type & BILLING_PACKAGE_DEATH_DOWN) {
            std::strcat(text, " + Death Down");
          }

          char period[256];
          std::memset(period, 0, sizeof(period));
          const int remaining = value->remainingTime;
          if (*expireTime > now) {
            if (remaining > 0) {
              std::sprintf(
                period, " (종료일시 : %04d/%02d/%02d , 남은시간 : %d 시간 %d 분 %d 초)", expire->tm_year + 1900, expire->tm_mon + 1, expire->tm_mday,
                remaining / 3600, value->remainingTime / 60 % 60, value->remainingTime % 60
              );
            } else if (remaining == 0) {
              std::sprintf(period, " (종료일시 : %04d/%02d/%02d )", expire->tm_year + 1900, expire->tm_mon + 1, expire->tm_mday);
            }
          } else if (remaining > 0) {
            std::sprintf(period, " (남은시간 : %d 시간 %d 분 %d 초)", remaining / 3600, value->remainingTime / 60 % 60, value->remainingTime % 60);
          }
          std::strcat(text, period);
        }
      }
    } else {
      switch (type) {
      case BILLING_PLAN_PAID: {
        const int remaining = value->remainingTime;
        if (*expireTime > now) {
          if (remaining > 0) {
            std::sprintf(
              text, "귀하는 혼합요금제 사용자 입니다. (종료일시 : %04d/%02d/%02d , 남은시간 : %d 시간 %d 분 %d 초)", expire->tm_year + 1900, expire->tm_mon + 1,
              expire->tm_mday, remaining / 3600, value->remainingTime / 60 % 60, value->remainingTime % 60
            );
          } else if (remaining == 0) {
            std::sprintf(
              text, "귀하는 정액요금제 사용자 입니다. (종료일시 : %04d 년 %02d 월 %02d 일 %02d 시 %02d 분 %02d 초)", expire->tm_year + 1900, expire->tm_mon + 1,
              expire->tm_mday, expire->tm_hour, expire->tm_min, expire->tm_sec
            );
          }
        } else if (remaining > 0) {
          std::sprintf(
            text, "귀하는 정량요금제 사용자 입니다. (남은시간 : %d 시간 %d 분 %d 초)", remaining / 3600, value->remainingTime / 60 % 60,
            value->remainingTime % 60
          );
        }
        break;
      }
      case BILLING_PLAN_PC_BANG_UNAVAILABLE:
        std::sprintf(text, "PC방의 요금제 정보는 요청할 수 없습니다.");
        break;
      case BILLING_PLAN_SAKRAY_TWO_HOUR_FREE:
        std::sprintf(text, "귀하는 사크라이 2시간 무료요금제 사용자 입니다.");
        break;
      default:
        std::sprintf(text, "과금정보 요청에 실패 했습니다.");
        break;
      }
    }
  }

  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFFFF, 0, 0, 0);
}

#pragma pack(push, 1)
struct PACKET_ZC_REQ_COUPLE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t gid;
  /* 000A */ char name[24];
};
#pragma pack(pop)

// OFFSET: 0x00D3E600
// FUNCTION: fn_50876
void CGameMode::ReceiveBabyRequest(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_REQ_COUPLE*>(data);
  char name[25];
  strncpy(name, packet->name, 24);
  name[24] = 0;
  this->lastCoupleIds[0] = packet->aid;
  this->lastCoupleIds[1] = packet->gid;
  g_windowMgr.EnsureWindow(WID_BABYACCEPTWND)->SendMsg(nullptr, UM_SET_BABY_MSG, static_cast<int>(packet->gid), reinterpret_cast<std::intptr_t>(name), 0,
                                       0);
}

#pragma pack(push, 1)
struct PACKET_ZC_REQ_EXCHANGE_ITEM2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
  /* 001A */ int aid;
  /* 001E */ std::int16_t level;
};

struct PACKET_ZC_REQ_EXCHANGE_ITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};
#pragma pack(pop)

// OFFSET: 0x00D3E730
// FUNCTION: fn_51056
void CGameMode::ReceiveExchangeItemRequest2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_REQ_EXCHANGE_ITEM2*>(data);
  if (g_serviceOptions.Get(TT_NOTRADE_ON_OFF)) {
    g_modeMgr.currentMode->SendMsg(MM_ACK_EXCHANGE_ITEM, TRADE_ACK_CANCEL, 0, 0, 0);
    return;
  }

  char name[25];
  std::memcpy(name, packet->name, 24);
  name[24] = '\0';
  g_windowMgr.EnsureWindow(WID_EXCHANGEACCEPTWND)->SendMsg(nullptr, UM_SET_EXCHANGE_CHAR_NAME, reinterpret_cast<std::intptr_t>(name), packet->aid,
                                      packet->level, 0);
  this->exchangeName.assign(name, strlen(name));
}

// OFFSET: 0x00D3E7F0
// FUNCTION: fn_51057
void CGameMode::ReceiveExchangeItemRequest(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_REQ_EXCHANGE_ITEM*>(data);
  if (g_serviceOptions.Get(TT_NOTRADE_ON_OFF)) {
    g_modeMgr.currentMode->SendMsg(MM_ACK_EXCHANGE_ITEM, TRADE_ACK_CANCEL, 0, 0, 0);
    return;
  }

  char name[25];
  std::memcpy(name, packet->name, 24);
  name[24] = '\0';
  g_windowMgr.EnsureWindow(WID_EXCHANGEACCEPTWND)->SendMsg(nullptr, UM_SET_EXCHANGE_CHAR_NAME, reinterpret_cast<std::intptr_t>(name), 0, 0, 0);
  this->exchangeName.assign(name, strlen(name));
}

struct ActorMessage32 {
  /* 0000 */ std::string text;
  /* 0018 */ std::string extra;
  /* 0030 */ int flags;
  /* 0034 */ int userCount;
  /* 0038 */ int maxUsers;
  /* 003C */ int chatId;
};

// OFFSET: 0x00D3E8B0
// FUNCTION: fn_21810
void CGameMode::ReceiveServerRateNotice(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_REQ_GROUPINFO_CHANGE_V2*>(packet);
  g_session.partyExpShare = value->expOption;
  g_session.partyItemCollect = value->itemPickupRule;
  g_session.partyItemDistribute = value->itemShareRule;
  if (g_windowMgr.partySettingWnd) {
    static_cast<UIWindow*>(g_windowMgr.partySettingWnd)->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }

  char text[128];
  std::memset(text, 0, sizeof(text));
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  switch (g_session.partyExpShare) {
  case EXP_NOTSHARED:
    std::sprintf(text, "%s - %s : %s", LookupMessage(MSI_PARTYSETTING), LookupMessage(MSI_HOWEXPDIV), LookupMessage(MSI_EXPDIV1));
    break;
  case EXP_SHARED:
    std::sprintf(text, "%s - %s : %s", LookupMessage(MSI_PARTYSETTING), LookupMessage(MSI_HOWEXPDIV), LookupMessage(MSI_EXPDIV2));
    break;
  case EXP_CHANGE_IMPOSSIBLE:
    std::sprintf(text, "%s - %s : %s(%s)", LookupMessage(MSI_PARTYSETTING), LookupMessage(MSI_HOWEXPDIV), LookupMessage(MSI_EXPDIV1), LookupMessage(MSI_FAILED_CHANGE));
    break;
  }
  if (std::strlen(text) != 0) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_PARTY_SETUP, 0, 0);
  }

  switch (g_session.partyItemCollect) {
  case PARTY_ITEM_PICKUP_INDIVIDUAL:
    std::sprintf(text, "%s - %s : %s", LookupMessage(MSI_PARTYSETTING), LookupMessage(MSI_HOWITEMCOLLECT), LookupMessage(MSI_EXPDIV1));
    break;
  case PARTY_ITEM_PICKUP_SHARED:
    std::sprintf(text, "%s - %s : %s", LookupMessage(MSI_PARTYSETTING), LookupMessage(MSI_HOWITEMCOLLECT), LookupMessage(MSI_ITEMCOLLECT2));
    break;
  }
  if (std::strlen(text) != 0) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_PARTY_SETUP, 0, 0);
  }

  switch (g_session.partyItemDistribute) {
  case PARTY_ITEM_SHARE_INDIVIDUAL:
    std::sprintf(text, "%s - %s : %s", LookupMessage(MSI_PARTYSETTING), LookupMessage(MSI_HOWITEMDIV), LookupMessage(MSI_EXPDIV1));
    break;
  case PARTY_ITEM_SHARE_EVEN:
    std::sprintf(text, "%s - %s : %s", LookupMessage(MSI_PARTYSETTING), LookupMessage(MSI_HOWITEMDIV), LookupMessage(MSI_EXPDIV2));
    break;
  }
  if (std::strlen(text) != 0) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_PARTY_SETUP, 0, 0);
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_RESTART_ACK {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char type;
};
#pragma pack(pop)

// OFFSET: 0x00D3EB20
// FUNCTION: fn_51058
void CGameMode::ReceiveFriendRequest(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_REQ_COUPLE*>(data);
  char name[25];
  strncpy(name, packet->name, 24);
  name[24] = 0;
  const unsigned char option = g_serviceOptions.Get(TT_NOTRADE_ON_OFF);
  if (IsMonsterJob(g_session.m_aid) || option) {
    g_modeMgr.currentMode->SendMsg(MM_JOIN_FRIEND, static_cast<int>(packet->aid), static_cast<int>(packet->gid),
                                0, 0);
  } else {
    g_windowMgr.EnsureWindow(WID_JOINFRIENDACCEPTWND)->SendMsg(nullptr, UM_SET_JOIN_FRIEND_MSG, static_cast<int>(packet->aid),
                                         static_cast<int>(packet->gid), reinterpret_cast<std::intptr_t>(name), 0);
  }
}

// OFFSET: 0x00D3F040
// FUNCTION: fn_51059
void CGameMode::ReceiveRestartAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_RESTART_ACK*>(data);
  g_navigationManager.Reset(true);
  g_navigationManager.ClearData();
  g_navigationManager.displayMode = 0;
  g_clanInfo->Clear();
  if (packet->type == QUIT_EXIT) {
    g_timeScheduler->RemoveSchedulesByKey(6);
    g_timeScheduler->RemoveSchedulesByKey(5);
    g_timeScheduler->RemoveSchedulesByKey(7);
    GetRagConnection().Close();
    g_loginStartMode = LOGIN_STATE_CONNECT_CHARACTER_SERVER;
    g_modeMgr.Switch(0, "login.rsw");
  }
}

// OFFSET: 0x00D3F130
// FUNCTION: fn_21811
void CGameMode::ReceiveActorMessage32(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_ROOM_NEWENTRY*>(packet);
  this->chatRoomActorIds[value->id] = value->owner;
  CRenderObject* actor = this->scene->GetGameActorByAID(value->owner);
  if (!actor) {
    return;
  }

  ActorMessage32 message;
  message.text.assign(value->title, value->packetLength - 17);
  message.flags = value->type;
  message.userCount = value->users;
  message.maxUsers = value->limit;
  message.chatId = value->id;
  if (60 < message.text.size()) {
    message.text.resize(60);
  }

  actor->SendMsg(nullptr, AM_MAKE_CHAT_TITLE, reinterpret_cast<int>(&message), 0, 0, 0, 0, 0);
}

#pragma pack(push, 1)
struct PACKET_ZC_SE_CASHSHOP_OPEN2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int cashPoints;
  /* 0006 */ int kafraPoints;
};
#pragma pack(pop)

// OFFSET: 0x00D3F320
// FUNCTION: fn_51060
void CGameMode::ReceiveCashShopOpen2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SE_CASHSHOP_OPEN2*>(data);
  if (!g_windowMgr.CloseWindow(WID_CASHSHOP_WND)) {
    if (UIWindow *window = g_windowMgr.EnsureWindow(WID_CASHSHOP_WND)) {
      window->SendMsg(nullptr, UM_SET_CASHSHOP_BALANCE, packet->cashPoints, packet->kafraPoints,
                      0, 0);
    } else {
      std::int16_t request[1];
      request[0] = ID_CZ_SE_CASHSHOP_OPEN;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(request[0]), request);
    }
  }
}

// OFFSET: 0x00D3F3E0
// FUNCTION: fn_21812
void CGameMode::ReceiveRequestResult(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_SE_PC_BUY_CASHITEM_RESULT*>(packet);
  std::string text("");
  switch (value->result) {
  case CASH_BUY_SUCCESS:
  case CASH_BUY_FAILED_SOME: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_CASHSHOP_WND);
    if (window) {
      window->SendMsg(nullptr, UM_UPDATE_CASHSHOP_BALANCE, value->cashPoints, value->kafraPoints, 0, 0);
    }
    if (CASH_BUY_FAILED_SOME == value->result) {
      text = LookupMessage(MSI_CASH_FAILED_BUY_SOME);
    }
    break;
  }
  case CASH_BUY_RUNE_OVERCOUNT:
    text = LookupMessage(MSI_CASH_FAILED_RUNE_OVERCOUNT);
    break;
  case CASH_BUY_EACHITEM_OVERCOUNT:
    text = LookupMessage(MSI_CASH_FAILED_EACHITEM_OVERCOUNT);
    break;
  case CASH_BUY_UNKNOWN:
    text = LookupMessage(MSI_CASH_FAILED_UNKOWN);
    break;
  case CASH_BUY_BUSY:
    text = LookupMessage(MSI_CASH_FAILED_BUSY);
    break;
  case CASH_BUY_VTC_ERROR_303:
    text = "- " + IntToString(303, 0) + " : " + LookupMessage(MSI_RESULT_ERROR_VTC_303);
    g_windowMgr.Confirm(text.c_str(), 0, false, false, 0, "Error", 280, 120, 0);
    break;
  case CASH_BUY_VTC_ERROR_304:
    text = "- " + IntToString(304, 0) + " : " + LookupMessage(MSI_RESULT_ERROR_VTC_304);
    g_windowMgr.Confirm(text.c_str(), 0, false, false, 0, "Error", 280, 120, 0);
    break;
  default:
    text = LookupMessage(MSI_DEAL_FAIL);
    break;
  }

  if (!text.empty()) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0xFF, 0, 0, 0);
  }
}

// OFFSET: 0x00D3F760
// FUNCTION: fn_21813
void CGameMode::ReceiveStatusNotice(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_SKILLMSG*>(packet);
  const char* message;
  switch (value->messageId) {
  case SKILLMSG_GOSPEL1:
    message = LookupMessage(MSI_GOSPEL1);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL2:
    message = LookupMessage(MSI_GOSPEL2);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL3:
    message = LookupMessage(MSI_GOSPEL3);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL4:
    message = LookupMessage(MSI_GOSPEL4);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL5:
    message = LookupMessage(MSI_GOSPEL5);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL6:
    message = LookupMessage(MSI_GOSPEL6);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL7:
    message = LookupMessage(MSI_GOSPEL7);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL8:
    message = LookupMessage(MSI_GOSPEL8);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL9:
    message = LookupMessage(MSI_GOSPEL9);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_GOSPEL10:
    message = LookupMessage(MSI_GOSPEL10);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  case SKILLMSG_FULLSTRIP:
    message = LookupMessage(MSI_FULLSTRIP);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x9B9BFF, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    break;
  }
}

// OFFSET: 0x00D40080
// FUNCTION: fn_21816
void CGameMode::ReceiveWindow181Message(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SEARCH_STORE_INFO_FAILED*>(data);
  UIWindow* window = g_windowMgr.LookupWindow(WID_SEARCH_STORE_INFO);
  if (window) {
    window->SendMsg(nullptr, UM_REFRESH, 1, packet->reason, 0, 0);
  }
}

// OFFSET: 0x00D40120
// FUNCTION: fn_21817
void CGameMode::ReceiveNamedResultNotice(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SETTING_WHISPER_PC2*>(data);
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  std::string name(packet->name);
  switch (packet->type) {
  case WT_EXCLUDE_WHISPER:
    switch (packet->result) {
    case WHISPER_SETTING_SUCCEED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((name + LookupMessage(MSI_TO_BLOCK_WHISPER)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    case WHIPSER_SETTING_FAILED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((name + LookupMessage(MSI_TO_BLOCK_WHISPER_FAILED1)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    case WHISPER_SETTING_FAILED_OVERCOUNT:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((name + LookupMessage(MSI_TO_BLOCK_WHISPER_FAILED2)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    }
    break;
  case WT_INCLUDE_WHISPER:
    switch (packet->result) {
    case WHISPER_SETTING_SUCCEED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((name + LookupMessage(MSI_TO_UNBLOCK_WHISPER)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    case WHIPSER_SETTING_FAILED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((name + LookupMessage(MSI_TO_UNBLOCK_WHISPER_FAILED1)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    case WHISPER_SETTING_FAILED_OVERCOUNT:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((name + LookupMessage(MSI_TO_UNBLOCK_WHISPER_FAILED2)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    }
    break;
  }
}

// OFFSET: 0x00D40360
// FUNCTION: fn_21818
void CGameMode::ReceiveWhisperFilterResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SETTING_WHISPER_PC*>(data);
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  switch (packet->type) {
  case WT_EXCLUDE_WHISPER:
    switch (packet->result) {
    case WHIPSER_SETTING_FAILED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((this->refuseWhisperName + LookupMessage(MSI_WHISPERIGNOREFAILED1)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    case WHISPER_SETTING_FAILED_OVERCOUNT:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((this->refuseWhisperName + LookupMessage(MSI_WHISPERIGNOREFAILED2)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    }
    break;
  case WT_INCLUDE_WHISPER:
    switch (packet->result) {
    case WHISPER_SETTING_SUCCEED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((this->refuseWhisperName + LookupMessage(MSI_WHISPERNOIGNORESUCCESS)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    case WHIPSER_SETTING_FAILED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((this->refuseWhisperName + LookupMessage(MSI_WHISPERNOIGNOREFAILED1)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    case WHISPER_SETTING_FAILED_OVERCOUNT:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((this->refuseWhisperName + LookupMessage(MSI_WHISPERNOIGNOREFAILED2)).c_str()), 0xFFFF, 0, 0, 0);
      break;
    }
    break;
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_SETTING_WHISPER_STATE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char type;
  /* 0003 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D40500
// FUNCTION: fn_51061
void CGameMode::ReceiveWhisperSettingResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SETTING_WHISPER_STATE*>(data);
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  switch (packet->type) {
  case WT_EXCLUDE_WHISPER:
    switch (packet->result) {
    case WHISPER_SETTING_SUCCEED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_REFUSE_CHAT_TO_EVERYONE)), 0xFFFF, 0, 0, 0);
      break;
    case WHIPSER_SETTING_FAILED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_TO_ALL_CHAT_PERMIT)), 0xFFFF, 0, 0, 0);
      break;
    }
    break;
  case WT_INCLUDE_WHISPER:
    switch (packet->result) {
    case WHISPER_SETTING_SUCCEED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PERMIT_CHAT_TO_EVERYONE)), 0xFFFF, 0, 0, 0);
      break;
    case WHIPSER_SETTING_FAILED:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_TO_ASK_ALL_CHAT)), 0xFFFF, 0, 0, 0);
      break;
    }
    break;
  }
}

#pragma pack(push, 1)
struct DispelPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
};
#pragma pack(pop)

// OFFSET: 0x00D406A0
// FUNCTION: fn_50893
void CGameMode::ReceiveSkillDisappear(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const DispelPacket*>(data);
  std::vector<std::uint32_t>::iterator it = std::find(this->spriteMirrorActorIds.begin(), this->spriteMirrorActorIds.end(), packet->aid);
  if (it != this->spriteMirrorActorIds.end()) {
    if (this->scene->RemoveItem(packet->aid) == true) {
      this->SendMsg(MM_DELETEREGISTERPOS, packet->aid, 0, 0, 0);
      this->spriteMirrorActorIds.erase(it);
    }
  } else {
    this->scene->RemoveSkill(packet->aid);
  }
}

// OFFSET: 0x00D652E0
// FUNCTION: fn_21998
void CGameMode::ReceivePackageItemTest(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_RESULT_PACKAGE_ITEM_TEST*>(packet);
  const PackageItemTestEntry* entry = value->entries;
  char packageName[260];
  std::memset(packageName, 0, sizeof(packageName));
  ITEM_INFO item;
  item.SetItemId(value->itemId);
  int capacity = sizeof(packageName);
  item.GetIdDisplayName(packageName, capacity, 0);
  char path[2048];
  std::memset(path, 0, sizeof(path));
  int suffix = 0;
  std::sprintf(path, "%s\\PackageItemTest", g_applicationDirectory);
  if (_access(path, 0) != 0 && _mkdir(path) != 0) {
    return;
  }

  SYSTEMTIME time;
  GetLocalTime(&time);
  std::sprintf(path, "%s\\PackageItemTest\\%s(%d_%d_%d).txt", g_applicationDirectory, packageName, time.wYear, time.wMonth, time.wDay);
  while (_access(path, 0) == 0) {
    ++suffix;
    std::sprintf(path, "%s\\PackageItemTest\\%s(%d_%d_%d)_%d.txt", g_applicationDirectory, packageName, time.wYear, time.wMonth, time.wDay, suffix);
  }

  std::FILE* file = std::fopen(path, "w");
  if (!file) {
    return;
  }

  int total = 0;
  const int count = static_cast<unsigned int>(value->packetLength - 8) / sizeof(PackageItemTestEntry);
  std::fprintf(file, "============================START============================\n");
  for (int i = 0; i < count; ++i) {
    char itemName[260];
    std::memset(itemName, 0, sizeof(itemName));
    const PackageItemTestEntry current = *entry;
    item.SetItemId(current.itemId);
    int nameCapacity = sizeof(itemName);
    item.GetIdDisplayName(itemName, nameCapacity, 0);
    std::fprintf(file, "%s\t\t\t%d\t%c%d%c\n", itemName, current.count, '(', current.rate, ')');
    total += current.count;
    ++entry;
  }

  std::fprintf(file, "============================END============================\n");
  std::fprintf(file, "Unpacked %d Packages\n", total);
  std::fclose(file);
}

#pragma pack(push, 1)
struct SummonHpInitPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int32_t summonId;
  /* 0006 */ std::int32_t hp;
  /* 000A */ std::int32_t maxHp;
};

struct SummonHpUpdatePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int32_t summonId;
  /* 0006 */ std::uint16_t varId;
  /* 0008 */ std::int32_t value;
};
#pragma pack(pop)

// OFFSET: 0x00D655E0
// FUNCTION: fn_21999
void CGameMode::ReceiveSummonHpInit(const unsigned char* buffer) {
  const SummonHpInitPacket* packet = reinterpret_cast<const SummonHpInitPacket*>(buffer);
  g_session.summonHp[packet->summonId] = packet->hp;
  g_session.summonMaxHp[packet->summonId] = packet->maxHp;

  CRenderObject* actor = this->scene->GetGameActorByAID(packet->summonId);
  if (actor != nullptr) {
    const std::int64_t id = packet->summonId;
    actor->SendMsg(nullptr, AM_UPDATEGAGE, id, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D65680
// FUNCTION: fn_22000
void CGameMode::ReceiveSummonHpUpdate(const unsigned char* buffer) {
  const SummonHpUpdatePacket* packet = reinterpret_cast<const SummonHpUpdatePacket*>(buffer);
  if (-1 == g_session.FindSummonMaxHp(packet->summonId)) {
    return;
  }

  switch (packet->varId) {
  case SP_HP:
    g_session.summonHp[packet->summonId] = packet->value;
    break;
  case SP_MAXHP:
    g_session.summonMaxHp[packet->summonId] = packet->value;
    break;
  }

  CRenderObject* actor = this->scene->GetGameActorByAID(packet->summonId);
  if (actor != nullptr) {
    const std::int64_t id = packet->summonId;
    actor->SendMsg(nullptr, AM_UPDATEGAGE, id, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D65730
// FUNCTION: fn_22001
void CGameMode::ReceiveClanLeave(const unsigned char* packet) {
  g_clanInfo->Clear();
  this->nameCard.SetValue3(g_session.m_aid, g_clanInfo->m_clanName);
  if (this->scene->player) {
    this->scene->player->SetSpGauge(0, 0);
  }

  g_windowMgr.RefreshClanWnd();
}

// OFFSET: 0x00D657D0
// FUNCTION: fn_22002
void CGameMode::ReceiveActorNameCard(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_ACK_REQNAMEALL2*>(packet);
  char name[25] = "";

  memcpy_s(name, sizeof(name), value->name, 24);
  name[24] = '\0';
  this->SetActorNameCard(value->gid, name, value->partyName, value->guildName, value->positionName, value->titleId);
}

// OFFSET: 0x00D658C0
// FUNCTION: fn_22005
void CGameMode::ReceiveClanInfo(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ClanInfoPacket*>(data);
  g_clanInfo->Clear();
  g_clanInfo->m_hasClan = true;
  g_clanInfo->m_clanId = packet->clanId;

  char clanName[24] = {};
  strcpy_s(clanName, sizeof(clanName), packet->clanName);
  g_clanInfo->m_clanName = clanName;
  this->nameCard.SetValue3(g_session.m_aid, g_clanInfo->m_clanName);
  char masterName[24] = {};
  strcpy_s(masterName, sizeof(masterName), packet->masterName);
  g_clanInfo->m_masterName = masterName;

  char mapName[16] = {};
  strcpy_s(mapName, sizeof(mapName), packet->mapName);
  g_clanInfo->m_mapName = mapName;

  const char* relationName = packet->relationNames[0];
  for (int i = 0; i < packet->allyCount; ++i) {
    char name[24] = {};
    StringFormat(name, sizeof(name), static_cast<std::size_t>(-1), "%s", relationName);
    ClanRelation relation;
    relation.kind = 0;
    relation.name = name;
    g_clanInfo->m_relations.push_back(relation);
    relationName += sizeof(name);
  }

  for (int i = 0; i < packet->hostileCount; ++i) {
    char name[24] = {};
    StringFormat(name, sizeof(name), static_cast<std::size_t>(-1), "%s", relationName);
    ClanRelation relation;
    relation.kind = 1;
    relation.name = name;
    g_clanInfo->m_relations.push_back(relation);
    relationName += sizeof(name);
  }

  g_windowMgr.RefreshClanWnd();
}

// OFFSET: 0x00D65FF0
// FUNCTION: fn_22008
void CGameMode::SpawnSkillWarningPlanes(std::uint32_t aid, std::uint16_t skillId, int level, std::int16_t x, std::int16_t y, int duration) {
  CRenderObject* actor = g_session.FindGameActor(aid);
  if (!actor) {
    return;
  }

  int width = 0;
  int height = 0;
  if (!g_session.m_hotkeyScript->Call("GetSkillScale", "dd>dd", skillId, level, &width, &height)) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  CWarningPlaneEffect* effect = static_cast<CWarningPlaneEffect*>(effects->Spawn(actor->render.accountId, EF_WARNING_PLANE, ZeroVector3d(), 0, -1, 0, 0));
  if (!effect) {
    return;
  }

  for (int column = 0; column < width; ++column) {
    for (int row = 0; row < height; ++row) {
      vector3d position = {0.0f, 0.0f, 0.0f};
      this->CellCenter(x - width / 2 + column, y - height / 2 + row, position.x, position.z);
      CGameMode* mode = g_modeMgr.GetGameMode();
      position.y = mode->scene->terrain->Height(position.x, position.z);
      effect->AddPlane(position);
      effect->expireTime = timeGetTime() + duration;
    }
  }
}

// OFFSET: 0x00D66200
// FUNCTION: fn_22009
void CGameMode::ReceiveGameOptions(int count, const GameOptionEntry* entries) {
  for (int i = 0; i < count; ++i) {
    switch (entries[i].id) {
    case USER_CONFIG_RODEX_SPAM_FILTER:
      g_session.m_rodexSpamFilter = entries[i].value != 0;
      break;
    }
  }
}

// OFFSET: 0x00D66370
// FUNCTION: fn_22011
void CGameMode::ReceiveActorClanName(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ActorClanNamePacket*>(data);
  const char* name = packet->name;
  const int length = packet->length - offsetof(ActorClanNamePacket, name);
  const std::uint32_t aid = packet->aid;
  this->nameCard.SetValue3(aid, std::string(name, name + length));
}

// OFFSET: 0x00D66470
// FUNCTION: fn_22013
void CGameMode::ReceiveRuneRewardPacket(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RuneDecomposeResultPacket*>(data);
  if (!packet) {
    return;
  }

  switch (packet->result) {
  case RUNE_DECOMPOSE_SUCCESS: {
    CEffect* effect = g_effectMgr->Spawn(g_session.m_aid, EF_RUNE_BROKEN, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    const vector3d offset = {598.0f, 219.0f, 0.0f};
    effect->SetWindowOffset(offset, 1, WID_RUNESYSTEMWND);
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND)) {
      window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
    }
    if (UIWindow* window = g_windowMgr.EnsureWindow(WID_RUNESYSTEM_DECOMRESULTWND)) {
      window->SendMsg(nullptr, UM_SETSTATE, reinterpret_cast<std::intptr_t>(packet), 0, 0, 0);
      window->Invalidate();
    }
    break;
  }
  case RUNE_DECOMPOSE_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_FAIL)), 0xFF, 0, 0, 0);
    break;
  case RUNE_DECOMPOSE_ITEM_NOT_FOUND:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_CANNOT_FIND_ITEM)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_DECOM_CANNOT_FIND_ITEM), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_DECOMPOSE_INVENTORY_FULL:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_NOT_ENOUGH_INVENTORY)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_DECOM_NOT_ENOUGH_INVENTORY), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_DECOMPOSE_OVERWEIGHT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_HEAVY_INVENTORY)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_DECOM_HEAVY_INVENTORY), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_DECOMPOSE_ITEM_COUNT_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_OVER_ITEM_COUNT)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_DECOM_OVER_ITEM_COUNT), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_DECOMPOSE_WINDOW_NOT_OPEN:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_RUNE_UI_NOT_OPENED)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_DECOM_RUNE_UI_NOT_OPENED), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_DECOMPOSE_TABLE_NOT_FOUND:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_TABLE_NOT_EXIT)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_DECOM_TABLE_NOT_EXIT), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_DECOMPOSE_INSUFFICIENT_ITEMS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DECOM_NOT_ENOUGH_ITEM_COUNT)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_DECOM_NOT_ENOUGH_ITEM_COUNT), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  }

  g_runeSystemMgr->SetRequestPending(false);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND)) {
    window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
    window->SendMsg(nullptr, UM_SET_PRESSED, 1000, 0, 0, 0);
  }
}

// OFFSET: 0x00D66840
// FUNCTION: fn_22015
void CGameMode::ReceiveDeferredReset(const unsigned char*) {
  g_session.m_options.Set(5, 0);
  GetRagConnection().ResetDeferred();
}

// OFFSET: 0x00D66A00
// FUNCTION: fn_22017
void CGameMode::ReceiveClanMemberCount(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ClanMemberCountPacket*>(data);
  g_clanInfo->m_connectedMembers = packet->connectedMembers;
  g_clanInfo->m_totalMembers = packet->totalMembers;
}

// OFFSET: 0x00D67040
// FUNCTION: fn_22023
void CGameMode::ReceiveRuneActivation(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RuneActivationPacket*>(data);
  if (!packet) {
    return;
  }

  int count = packet->count;
  const int size = packet->length - sizeof(RuneListPacket);
  if (size != count * sizeof(std::uint32_t)) {
    count = size / sizeof(std::uint32_t);
  }

  for (int i = 0; i < count; ++i) {
    g_runeSystemMgr->SetRuneGrade(packet->tagId, 1, packet->ids[i], 0, 0);
  }

  CTagData* tag = g_runeSystemMgr->GetTag(packet->tagId);
  if (!tag) {
    return;
  }

  tag->UpdateActiveCount(1);
  UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
  if (window) {
    window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D670F0
// FUNCTION: fn_22024
void CGameMode::ReceiveRuneSetGrades(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RuneSetGradesPacket*>(data);
  if (!packet) {
    return;
  }

  int count = packet->count;
  const int size = packet->length - sizeof(RuneListPacket);
  if (size != count * sizeof(RuneSetGradeEntry)) {
    count = size / sizeof(RuneSetGradeEntry);
  }

  for (int i = 0; i < count; ++i) {
    g_runeSystemMgr->SetRuneGrade(packet->tagId, 0, packet->entries[i].id, packet->entries[i].grade, packet->entries[i].gradeLevel);
  }

  CTagData* tag = g_runeSystemMgr->GetTag(packet->tagId);
  if (!tag) {
    return;
  }

  tag->UpdateActiveCount(0);
  tag->m_locked = true;
  UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
  if (window) {
    window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D671A0
// FUNCTION: fn_22025
void CGameMode::ReceiveRuneRewardResult(int result, int tagId, std::int64_t id, int step) {
  switch (result) {
  case RUNE_REWARD_SUCCESS: {
    g_runeSystemMgr->SetRewardStep(tagId, id, step);
    UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
    if (window) {
      if (step > 0) {
        window->SendMsg(window, UM_RUNE_REWARD_EFFECT, RUNE_REWARD_EFFECT_PLAY, step - 1, 0, 0);
      }

      window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
    }
    break;
  }
  case RUNE_REWARD_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_FAIL)), 0x64FFFF, 0, 0, 0);
    break;
  case RUNE_REWARD_ITEM_NOT_FOUND:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_CANNOT_FIND_ITEM)), 0x64FFFF, 0, 0, 0);
    break;
  case RUNE_REWARD_INVENTORY_FULL:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_MAX_INVENTORY)), 0x64FFFF, 0, 0, 0);
    break;
  case RUNE_REWARD_OVERWEIGHT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_HEAVY_INVENTORY)), 0x64FFFF, 0, 0, 0);
    break;
  case RUNE_REWARD_ITEM_COUNT_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_OVER_ITEM_COUNT)), 0x64FFFF, 0, 0, 0);
    break;
  case RUNE_REWARD_WINDOW_NOT_OPEN:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_RUNE_UI_NOT_OPENED)), 0x64FFFF, 0, 0, 0);
    break;
  case RUNE_REWARD_TABLE_NOT_FOUND:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_TABLE_NOT_EXIT)), 0x64FFFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D672E0
// FUNCTION: fn_22026
void CGameMode::ReceiveRuneRewardSteps(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RuneRewardStepsPacket*>(data);
  if (!packet) {
    return;
  }

  const RuneRewardStepEntry* entry = packet->entries;
  for (int i = 0; i < packet->count; ++i) {
    g_runeSystemMgr->SetRewardStep(packet->tagId, entry->id, entry->step);
    ++entry;
  }

  UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
  if (window) {
    window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D66B10
// FUNCTION: fn_22021
void CGameMode::ReceiveRodexMailDeleteResult(int mailId, int result) {
  if (result == 0) {
    if (g_windowMgr.rodexContentsWnd) {
      static_cast<UIWindow*>(g_windowMgr.rodexContentsWnd)->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
    }

    RodexMailStore* store = g_rodexMailStore;
    RodexMailMap::iterator mail = store->m_mails0.find(mailId);
    if (mail != store->m_mails0.end()) {
      if (!mail->second.isRead) {
        --store->unreadCount;
        store = g_rodexMailStore;
        if (store->unreadCount == 0) {
          if (UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
            window->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, MENUICON_MAIL, 0, 0);
          }
          store = g_rodexMailStore;
        }
      }

      store->m_mails0.erase(mail);
      if (g_windowMgr.rodexInboxWnd) {
        g_windowMgr.rodexInboxWnd->RemoveInboxMail(mailId);
      }
    }
    g_windowMgr.Confirm(LookupMessage(MSI_RODEX_SPAMOPTION_RETURN_SUCCESS), 0, true, false, 0, "메시지", 280, 120, false);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_SPAMOPTION_RETURN_SUCCESS)), 0x64FFFF, 0, 0, 0);
  } else {
    g_windowMgr.Confirm(LookupMessage(MSI_RODEX_SPAMOPTION_RETURN_FAIL), 0, true, false, 0, "메시지", 280, 120, false);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_SPAMOPTION_RETURN_FAIL)), 0x64FFFF, 0, 0, 0);
  }
}

// OFFSET: 0x00D67360
// FUNCTION: fn_22027
void CGameMode::ReceiveRuneGradeResult(int result, int tagId, int type, std::int64_t id, int grade, int gradeLevel) {
  if (this->HandleRuneResult(result) == RUNE_SYSTEM_SUCCESS) {
    const int previousSlots = CRuneSystemMgr::GetInstance()->GetCurSlotCount();
    const int state = CRuneSystemMgr::GetInstance()->SetRuneGrade(tagId, type, id, grade, gradeLevel);
    if (state == RUNE_GRADE_UPDATE_GRADE_INCREASED) {
      CEffect* effect = g_effectMgr->Spawn(g_session.m_aid, EF_RUNESET_UPGRADE_SUCCESS, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      effect->SetWindowOffset(ZeroVector3d(vector3d{784.0f, 161.0f, 0.0f}), 1, WID_RUNESYSTEMWND);
    } else if (state == RUNE_GRADE_UPDATE_LEVEL_INCREASED) {
      CEffect* effect = g_effectMgr->Spawn(g_session.m_aid, EF_RUNESET_UPGRADE_FAIL, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      effect->SetWindowOffset(ZeroVector3d(vector3d{784.0f, 161.0f, 0.0f}), 1, WID_RUNESYSTEMWND);
    } else {
      CEffect* effect = g_effectMgr->Spawn(g_session.m_aid, type != 0 ? EF_RUNE_ACTIVE_FINISH : EF_RUNESET_ACTIVE, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      effect->SetWindowOffset(type == 0 ? vector3d{473.0f, 286.0f, 0.0f} : vector3d{598.0f, 271.0f, 0.0f}, 1, WID_RUNESYSTEMWND);
    }

    if (RuneSetData* runeSet = CRuneSystemMgr::GetInstance()->GetCurRuneSet()) {
      const int slots = runeSet->CountActiveSlots();
      if (previousSlots != slots) {
        CRuneSystemMgr::GetInstance()->SetCurSlotCount(slots);
        EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->RefreshExpansion(EQUIP_EXPANSION_RUNE, -1);
      }
    }
  }

  CRuneSystemMgr::GetInstance()->SetRequestPending(false);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND)) {
    window->SendMsg(window, UM_REFRESH, type, 0, 0, 0);
    window->SendMsg(nullptr, UM_SET_PRESSED, 1000, 0, 0, 0);
  }
}

// OFFSET: 0x00D66CE0
// FUNCTION: fn_22022
int CGameMode::HandleRuneResult(int result) {
  switch (result) {
  case RUNE_SYSTEM_SUCCESS:
    return RUNE_SYSTEM_SUCCESS;
  case RUNE_SYSTEM_ALREADY_EXIST:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_ALREADY_EXIST)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_ALREADY_EXIST), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_NOT_EXIST:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_NOT_EXIST)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_NOT_EXIST), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_LACK_OF_ITEM:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_LACK_OF_ITEM)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_LACK_OF_ITEM), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_ALREADY_EQUIPPED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_ALREADY_EQUIPED)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_ALREADY_EQUIPED), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_NOTHING_EQUIPPED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_NOTHING_EQUIPED)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_NOTHING_EQUIPED), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_INVALID_ID:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_INVALID_ID)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_INVALID_ID), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_MAX_LEVEL:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_MAX_LEVEL)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_MAX_LEVEL), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_INVALID_OWNER:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_INVALID_OWNER)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_INVALID_OWNER), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_TABLE_NOT_EXIST:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_DB_LOAD_NOT_YET)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_TABLE_NOT_EXIT), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_DB_LOAD_NOT_YET:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_DB_LOAD_NOT_YET)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_DB_LOAD_NOT_YET), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  case RUNE_SYSTEM_INVALID_TABLE_DATA:
  case RUNE_SYSTEM_UNKNOWN_13:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_INVALID_TABLE_DATA)), 0xFF, 0, 0, 0);
    g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_INVALID_TABLE_DATA), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  }

  return result;
}

// OFFSET: 0x00D67540
// FUNCTION: fn_22028
void CGameMode::ApplyRuneSetResult(int result, int tagId, int runeSetId) {
  if (this->HandleRuneResult(result) == RUNE_SYSTEM_SUCCESS) {
    g_runeSystemMgr->SetCurRuneSet(tagId, runeSetId, -1, -1);
  }

  UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
  if (window) {
    window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D67590
// FUNCTION: fn_22029
void CGameMode::ApplyRuneSetResultWithRequest(int result, int tagId, int runeSetId, int grade, int slotCount) {
  if (this->HandleRuneResult(result) == RUNE_SYSTEM_SUCCESS) {
    g_runeSystemMgr->SetCurRuneSet(tagId, runeSetId, grade, slotCount);
  }

  g_runeSystemMgr->SendRequest(ID_CZ_RUNE_REQ_TAG_INFO, nullptr, tagId);
  UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
  if (window) {
    window->SendMsg(window, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D677C0
// FUNCTION: fn_22033
void CGameMode::ReceiveGameOptionResult(int command, int result, int enabled) {
  switch (result) {
  case USER_CONFIG_RODEX_SPAM_FILTER:
    if (command == USER_CONFIG_UPDATE_FAILED) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_SPAMOPTION_FAIL)), 0x64FFFF, 0, 0, 0);
    }

    g_session.m_rodexSpamFilter = enabled != 0;
    g_windowMgr.RefreshGameSettings();
    if (!g_session.m_rodexSpamFilter) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_SPAMOPTION_ON)), 0x64FFFF, 0, 0, 0);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_SPAMOPTION_OFF)), 0x64FFFF, 0, 0, 0);
    }

    break;
  }
}

// OFFSET: 0x00D678E0
// FUNCTION: fn_22035
void CGameMode::ReceiveServiceRequest(unsigned char type, int value) {
  switch (type) {
  case SERVICE_WINDOW_BANK:
  case SERVICE_WINDOW_STYLING:
  case SERVICE_WINDOW_CAPTCHA_REGISTRATION:
  case SERVICE_WINDOW_MACRO_REPORT:
  case SERVICE_WINDOW_UNKNOWN_4:
    this->OpenServiceWindow(type);
    break;
  case OUT_UI_TIP:
    if (UITipboxWnd* window = static_cast<UITipboxWnd*>(g_windowMgr.EnsureWindow(WID_TIPBOXWND))) {
      window->ShowTip(value);
    }
    break;
  case OUT_UI_QUEST:
    g_renewQuestMgr->ShowQuestInfo(value);
    break;
  case OUT_UI_ATTENDANCE:
    if (UIWindow* window = g_windowMgr.EnsureWindow(WID_CHECKATTENDANCEWND)) {
      window->SendMsg(nullptr, UM_SETINFO, value, 0, 0, 0);
    }
    break;
  case OUT_UI_ENCHANTGRADE:
    g_windowMgr.EnsureWindow(WID_GRADEENCHANTWND);
    break;
  }
}

// OFFSET: 0x00D679E0
// FUNCTION: fn_22037
void CGameMode::ReceiveGradeEnchantResult(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_GRADE_ENCHANT_ACK*>(packet);
  ITEM_INFO item = g_session.LookupClientItemByIdentity(value->index);
  if (item.itemIndex > 0) {
    const int result = value->result;
    if (result == ENCHANTGRADE_UPGRADE_SUCCESS) {
      item.refiningLevel = 0;
      item.grade = value->grade;
      g_session.UpdateInventoryItem(item, 1);
    } else if (result == ENCHANTGRADE_UPGRADE_DOWNGRADE) {
      item.grade = value->grade;
      g_session.UpdateInventoryItem(item, 1);
    }
  }

  auto* window = static_cast<UIGradeEnchantWnd*>(g_windowMgr.LookupWindow(WID_GRADEENCHANTWND));
  if (window) {
    const int result = value->result;
    switch (result) {
    case ENCHANTGRADE_UPGRADE_SUCCESS:
      window->SetResult(2, 0);
      g_effectMgr->Spawn(g_session.m_aid, EF_GRADE_ENCHANT_INTRO, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      g_effectMgr->Spawn(g_session.m_aid, EF_GRADE_ENCHANT_SUCCESS, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0)->SetDelay(2800);
      break;
    case ENCHANTGRADE_UPGRADE_FAILED:
    case ENCHANTGRADE_UPGRADE_DOWNGRADE:
    case ENCHANTGRADE_UPGRADE_BREAK:
    case ENCHANTGRADE_UPGRADE_PROTECTED:
      window->SetResult(2, result);
      g_effectMgr->Spawn(g_session.m_aid, EF_GRADE_ENCHANT_INTRO, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      g_effectMgr->Spawn(g_session.m_aid, EF_GRADE_ENCHANT_FAILED, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0)->SetDelay(2800);
      break;
    }
  }
}

// OFFSET: 0x00D67C20
// FUNCTION: fn_22038
void CGameMode::ReceiveAchievementUpdate(
  int score, short achievementLevel, int completed, int total, int id, unsigned char achieved, const std::uint32_t* objectives,
  __time32_t completedAt, unsigned char rewarded
) {
  const bool isNew = g_session.FindAchievementRecord(id).completed == 0 && achieved == 1;
  if (isNew) {
    this->achievementBalloonTick = timeGetTime();
    if (!this->achievementBalloon) {
      UIAchBalloonText* balloon =
        new UIAchBalloonText();
      this->achievementBalloon = balloon;
      balloon->SetSize(g_renderer->viewport.width, 50);
      g_windowMgr.AddRenderedFront(this->achievementBalloon);
    }

    AchievementInfo info(id);
    g_achievementMgr->GetAchievement(info, id);
    const std::string text = FormatOwnedString(LookupMessage(MSI_NOTICE_COMPLETE_ACHIEVEMENT), info.title.c_str());
    this->achievementBalloon->WrapText(text.c_str(), 72);
    this->achievementBalloon->m_fontHeight = 20;
    {
      UIBalloonText* balloon = this->achievementBalloon;
      balloon->m_textColor = 0xFFFFFF;
      balloon->m_outlineColor = 0;
    }
    this->achievementBalloon->Move(0, 50);
    g_effectMgr->Spawn(g_session.m_aid, EF_ACH_COMPLETE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
      window->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, MENUICON_ACHIEVEMENT, 1, 0);
    }
  }

  g_session.achievementScore = score;
  g_session.achievementLevel = achievementLevel;
  g_session.achievementCompleted = completed;
  g_session.achievementTotal = total;

  AchievementRecordPacket record;
  record.id = id;
  record.completed = achieved;
  std::memcpy(record.objectives, objectives, sizeof(record.objectives));
  record.completedAt = completedAt;
  record.rewarded = rewarded;
  g_session.UpdateAchievementRecord(record);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_ACHIEVEMENTWND)) {
    window->SendMsg(nullptr, UM_REFRESH, id, 0, 0, 0);
  }

  g_session.RefreshTrackedAchievement(id);
  if (g_session.HasTrackedAchievements() == true) {
    if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ACHTRACINGWND)) {
      window->Invalidate();
    }
  }
}

// OFFSET: 0x00D681A0
// FUNCTION: fn_22039
void CGameMode::ReceiveAchievementResult(unsigned char result, int id) {
  if (result != 0) {
    return;
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_ACHIEVEMENTWND)) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }

  const int index = g_session.AddAchievementJobTitle(id);
  if (index != -1) {
    g_session.AddAchievementId(index);
  }
}

// OFFSET: 0x00D5A380
// FUNCTION: fn_49143
void CGameMode::ApplyItemReward(ITEM_INFO reward, unsigned char result, std::uint16_t value) {
  switch (result) {
  case MAIL_ATTACH_SUCCESS:
    g_session.AddStackedItem(reward);
    g_session.RemoveInventoryItem(reward.itemIndex, reward.quantity);
    g_session.rodexAttachedWeight = value;
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_SUCCEED)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ATTACH_OVERWEIGHT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_OVER_WEIGHT)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ATTACH_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_FAILED)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ATTACH_ITEM_COUNT_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_OVERCOUNT)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ATTACH_UNMOVABLE_ITEM:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_UNMOVEABLE_ITEM)), 0x64FFFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D68200
// FUNCTION: fn_22040
void CGameMode::ReceiveItemReward2(const unsigned char* data) {
  const ItemRewardPacket2* packet = reinterpret_cast<const ItemRewardPacket2*>(data);
  ITEM_INFO item;
  if (packet->result == MAIL_ATTACH_SUCCESS) {
    item.itemIndex = packet->index;
    item.quantity = packet->quantity;
    item.SetItemId(packet->itemId);
    item.itemType = packet->type;
    item.identified = packet->identified;
    item.damaged = packet->damaged;
    item.refiningLevel = packet->refine;
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = packet->cards[card];
    }

    int count = 0;
    for (int i = 0; i < 5; ++i) {
      if (0 != packet->options[i].id) {
        ++count;
      }
    }
    item.location = packet->location;
    item.optionCount = count;
    for (std::int64_t index = 0; index < item.optionCount; ++index) {
      item.options[index] = packet->options[index];
    }
    item.placeEtcTab = packet->bound;
    item.grade = packet->grade;
  }

  this->ApplyItemReward(item, packet->result, packet->value);
}

// OFFSET: 0x00D684C0
// FUNCTION: fn_22041
void CGameMode::ReceiveItemReward(const unsigned char* data) {
  const ItemRewardPacket* packet = reinterpret_cast<const ItemRewardPacket*>(data);
  switch (packet->result) {
  case MAIL_ATTACH_SUCCESS: {
    ITEM_INFO item;
    item.itemIndex = packet->index;
    item.quantity = packet->quantity;
    item.SetItemId(packet->itemId);
    item.itemType = packet->type;
    item.identified = packet->identified;
    item.damaged = packet->damaged;
    item.refiningLevel = packet->refine;
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = packet->cards[card];
    }
    const int optionCount = CountItemRandomOptions(packet->options);
    const int location = packet->location;
    item.optionCount = optionCount;
    item.location = location;
    for (int index = 0; index < item.optionCount; ++index) {
      item.options[index] = packet->options[index];
    }
    item.placeEtcTab = packet->bound;
    g_session.AddStackedItem(item);
    g_session.RemoveInventoryItem(packet->index, packet->quantity);
    g_session.rodexAttachedWeight = packet->value;
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_SUCCEED)), 0x64FFFF, 0, 0, 0);
    break;
  }
  case MAIL_ATTACH_OVERWEIGHT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_OVER_WEIGHT)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ATTACH_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_FAILED)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ATTACH_ITEM_COUNT_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_ITEMS_TO_MAIL_OVERCOUNT)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ATTACH_UNMOVABLE_ITEM:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SET_UNMOVEABLE_ITEM)), 0x64FFFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D686F0
// FUNCTION: fn_22042
void CGameMode::ReceiveGuildEmblemVersion(std::uint32_t aid, int guildId, int emblemVersion) {
  if (this->scene) {
    CRenderObject* actor = this->scene->GetGameActorByAID(aid);
    if (actor) {
      static_cast<CGameActor*>(actor)->SetGdid(guildId);
    }
  }

  if (guildId) {
    g_guildMgr->SetEmblemVersion(guildId, emblemVersion);
  }
}

// OFFSET: 0x00D658B0
// FUNCTION: fn_22004
int CGameMode::RejectRequest(int, int, int, int, int) {
  return -1;
}

// OFFSET: 0x00D65FA0
// FUNCTION: fn_22006
void CGameMode::EnsureWindow259(const unsigned char*) {
  g_windowMgr.EnsureWindow(WID_SECONDCOSTUMEWND);
}

// OFFSET: 0x00D66A50
// FUNCTION: fn_22019
void CGameMode::IgnoreRemovedPacket12(std::uint32_t, int, int, int, int) {
}

// OFFSET: 0x00D67670
// FUNCTION: fn_22031
void CGameMode::ToggleWindow169(unsigned char enable) {
  UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
  if (enable != 0) {
    if (!window) {
      g_windowMgr.EnsureWindow(WID_RUNESYSTEMWND);
    }
  } else if (window) {
    g_windowMgr.CloseWindow(WID_RUNESYSTEMWND);
  }
}

#pragma pack(push, 1)
struct RequestWindow169Packet {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char flags;
};
#pragma pack(pop)

// OFFSET: 0x00D67600
// FUNCTION: fn_22030
void CGameMode::RequestWindow169(unsigned char enable) {
  UIWindow* window = g_windowMgr.LookupWindow(WID_RUNESYSTEMWND);
  if (enable != 0) {
    if (!window) {
      RequestWindow169Packet packet;
      packet.id = ID_CZ_RUNE_UI_OPEN;
      packet.flags = 0;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    }
  } else if (window) {
    g_windowMgr.CloseWindow(WID_RUNESYSTEMWND);
  }
}

// OFFSET: 0x00D66A60
// FUNCTION: fn_22020
void CGameMode::ShowNoticeText(std::string text) {
  g_windowMgr.SendNotice(
    UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_RODEX_SPAMOPTION_USERBLOCK), text.c_str()).c_str()), 0x64FFFF,
    0, 0, 0
  );
}

struct DdukddakBoxTestEntry {
  /* 0000 */ int itemId;
  /* 0004 */ int count;
};

#pragma pack(push, 1)
struct PACKET_ZC_RESULT_DDUKDDAKBOX_TEST {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ int itemId;
  /* 0008 */ DdukddakBoxTestEntry entries[1];
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_RESULT_DDUKDDAKBOX_TEST) == 0x10);
// OFFSET: 0x00D64A90
// FUNCTION: fn_21997
void CGameMode::ReceiveDdukddakBoxTest(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_RESULT_DDUKDDAKBOX_TEST*>(packet);
  const DdukddakBoxTestEntry* source = value->entries;
  std::map<int, int> counts;
  int total = 0;
  const int count = static_cast<unsigned int>(value->packetLength - 8) / sizeof(DdukddakBoxTestEntry);
  for (int i = 0; i < count; ++i) {
    DdukddakBoxTestEntry entry;
    void* const destination = &entry;
    memcpy_s(destination, sizeof(entry), source, sizeof(entry));
    if (counts.end() == counts.find(entry.itemId)) {
      counts.insert(std::make_pair(entry.itemId, 0));
    }
    counts[entry.itemId] += entry.count;
    total += entry.count;
    ++source;
  }

  std::vector<std::pair<int, int>> items(counts.begin(), counts.end());
  std::sort(items.begin(), items.end(), [](const std::pair<int, int>& left, const std::pair<int, int>& right) {
    if (left.second != right.second) {
      return left.second > right.second;
    }
    return left.first < right.first;
  });

  char name[64];
  std::memset(name, 0, sizeof(name));
  ITEM_INFO box;
  box.SetItemId(value->itemId);
  int capacity = sizeof(name);
  box.GetIdDisplayName(name, capacity, 0);
  SYSTEMTIME time;
  GetLocalTime(&time);
  std::string folder = "DdukddakBoxTest";
  std::string fileName = FormatOwnedString("%d%02d%02d_(%s).txt", time.wYear, time.wMonth, time.wDay, name);
  std::string path = FormatOwnedString("%s\\%s\\%s", g_applicationDirectory, folder.c_str(), fileName.c_str());
  path = static_cast<const std::string&>(CreateUniqueFileName(path));
  std::ofstream output(path);
  output << FormatOwnedString("%s\t%s\t%s\t%s\n\n", "ID", "name", "count", "property");
  for (auto item = items.begin(); item != items.end(); ++item) {
    ITEM_INFO info;
    info.SetItemId(item->first);
    info.GetIdDisplayName(name, capacity, 0);
    std::string amount = FormatOwnedString("%d", item->second);
    std::string ratio = FormatOwnedString("%.5f%%", static_cast<float>(item->second) / static_cast<float>(total) * 100.0f);
    output << FormatOwnedString("%d\t%s\t%s\t%s\n", item->first, name, amount.c_str(), ratio.c_str());
  }

  output << FormatOwnedString("\nresult item count:%d\n", total);
  output.close();
}

#include "UI/Text/UIBroadcastBalloon.h"

#include <chrono>

// OFFSET: 0x00D3C9B0
// FUNCTION: fn_21795
void CGameMode::ReceiveBroadcastBalloonNotice(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PCBANG_EFFECT*>(packet);
  const int color = 0x62B0FF;
  std::string text = FormatOwnedString(LookupMessage(MSI_PCBANG_EVENT), value->exp, value->drop, value->death);
  if (g_serviceType == ServiceBrazil) {
    text = LookupMessage(MSI_BILLING_2);
  }

  if (!text.empty()) {
    if (UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon()) {
      BroadcastBalloonMessage message;
      message.lines.emplace_back(text, color);
      balloon->AddMessage(0, message);
    }
    if (g_serviceType == ServiceKorea) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0x62B0FF, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D65870
// FUNCTION: fn_22003
void CGameMode::ReceivePartyMemberInfoWithCharacterId(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_ADD_MEMBER_TO_GROUP4*>(packet);
  this->UpdatePartyMemberInfo(
    value->memberName, value->accountId, value->mapName, value->leader, value->offline, value->job, value->level, value->partyName, value->itemPickupRule,
    value->itemShareRule, value->characterId
  );
}

// OFFSET: 0x00D65FC0
// FUNCTION: fn_22007
void CGameMode::ReceiveStatusChangeEntry(const unsigned char* record) {
  const auto* value = reinterpret_cast<const PACKET_ZC_EFST_SET_ENTER2*>(record);
  this->ApplyStatusChange(value->targetId, 1, value->type, value->remainingTime, value->value1, value->value2, value->value3, 1, value->duration);
}

// OFFSET: 0x00D66810
// FUNCTION: fn_22014
void CGameMode::ReceiveStatusChangeEffect2(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_MSG_STATE_CHANGE3*>(packet);
  this->ApplyStatusChange(value->targetId, value->state, value->type, value->remainingTime, value->value1, value->value2, value->value3, 0, value->duration);
}

// OFFSET: 0x00D66A30
// FUNCTION: fn_22018
void CGameMode::ReceiveActorStatusValuePacket2(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_NOTIFY_EFFECT4*>(packet);
  this->ReceiveActorStatusValue(value->aid, value->type, value->value);
}

// OFFSET: 0x00D676C0
// FUNCTION: fn_22032
void CGameMode::ReceiveWindow95Data(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_SELECTCART*>(packet);
  const int size = value->packetLength - 8;
  if (size == 0) {
    return;
  }

  const unsigned char* const source = value->types;
  std::vector<unsigned char> data;
  data.insert(data.end(), source, source + size);
  if (UIWindow* window = g_windowMgr.EnsureWindow(WID_SELECTCARTWND)) {
    window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(data.data()), size, value->identity, 0);
  }
}

// OFFSET: 0x00D679A0
// FUNCTION: fn_22036
void CGameMode::ReceiveActorSkillResult(const unsigned char* packet) {
  const ActorSkillResultPacket& value = *reinterpret_cast<const ActorSkillResultPacket*>(packet);
  this->NotifySkillCasting(value.source, value.target, value.skill, value.x, value.y, value.tick, value.level, value.flag, value.result);
}

// OFFSET: 0x00D66400
// FUNCTION: fn_22012
void CGameMode::ReceiveSimulationResult(const unsigned char* packet) {
  const SimulationResultPacket& value = *reinterpret_cast<const SimulationResultPacket*>(packet);
  switch (value.kind) {
  case SIMULATION_START_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("Simulator Start Fail!!!!!!!!!!!!"), 255, 0, 0, 0);
    break;
  case SIMULATION_PACKAGE:
    this->ReceivePackageSimulation(packet);
    break;
  case SIMULATION_RANDOM_OPTION:
    this->ReceiveRandomOptionSimulation(packet);
    break;
  case SIMULATION_ENCHANT:
    this->ReceiveEnchantSimulation(packet);
    break;
  case SIMULATION_RANDOM_UPGRADE:
    this->ReceiveRandomUpgradeSimulation(packet);
    break;
  }
}

// OFFSET: 0x00D415C0
// FUNCTION: fn_21825
void CGameMode::UpdateSkillCooldown(std::uint16_t skill, std::uint32_t remaining, std::uint32_t duration) {
  ShortcutCooldownRecord value;
  value.id = skill;
  if (g_replayAnimationScaling == 1) {
    value.end = Replay::Instance().elapsed + remaining;
  } else {
    value.end = timeGetTime() + remaining;
  }
  value.duration = duration;

  for (auto iconIt = g_session.m_mainCooldownIcons.begin(); iconIt != g_session.m_mainCooldownIcons.end(); ++iconIt) {
    const ShortcutCooldownIcon& icon = *iconIt;
    if (icon.id == skill) {
      value.main.push_back(CooldownState(icon.slot, icon.x, icon.y, value.duration, value.end - remaining, value.duration - remaining, 0));
    }
  }

  for (auto iconIt = g_session.m_alternateCooldownIcons.begin(); iconIt != g_session.m_alternateCooldownIcons.end(); ++iconIt) {
    const ShortcutCooldownIcon& icon = *iconIt;
    if (icon.id == skill) {
      value.alternate.push_back(CooldownState(icon.slot, icon.x, icon.y, value.duration, value.end - remaining, value.duration - remaining, 0));
    }
  }

  const auto found = std::find_if(g_session.m_requestTimers.begin(), g_session.m_requestTimers.end(), [skill](const ShortcutCooldownRecord& timer) {
    return skill == timer.id;
  });
  if (found == g_session.m_requestTimers.end()) {
    g_session.m_requestTimers.push_back(value);
  }
}

// OFFSET: 0x00D41250
// FUNCTION: fn_21823
void CGameMode::Zc_Skill_Entry(unsigned char* record) {
  GroundSkillPacket& packet = *reinterpret_cast<GroundSkillPacket*>(record);
  GroundSkillArgumentData arguments;
  GroundSkillSpawnData& data = arguments.extended.skill;
  data.aid = packet.aid;
  data.type = packet.type;
  data.x = packet.x;
  data.y = packet.y;
  data.owner = packet.owner;
  data.visible = true;
  data.level = 0;
  packet.visible = 1;

  CSkill* skill = this->scene->GetSkillByAID(data.aid);
  if (data.owner != g_session.m_aid && !data.visible) {
    const auto found = std::find_if(this->m_skillUnitIds.begin(), this->m_skillUnitIds.end(), [&packet](std::uint32_t id) { return packet.aid == id; });
    if (found != this->m_skillUnitIds.end()) {
      this->m_skillUnitIds.erase(found);
      packet.visible = 0;
      data.visible = false;
    }
  } else if (data.visible) {
    this->m_skillUnitIds.push_back(packet.aid);
  }

  if (!skill) {
    if (packet.type < 45) {
      return;
    }
    skill = new CSkill(packet.aid);
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
  }

  skill->sourceActorId = packet.owner;
  const int address = reinterpret_cast<int>(&data);
  skill->SendMsg(nullptr, AM_SKILLSTANDENTRY, address, 0, 0, 0, 0, 0);
}

// INLINED
static bool FindSkillUnit(std::list<std::uint32_t>& ids, const GroundSkillPacket& packet, std::list<std::uint32_t>::iterator& found) {
  for (auto it = ids.begin(); it != ids.end(); ++it) {
    if (packet.aid == *it) {
      found = it;
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00D40730
// FUNCTION: fn_21819
void CGameMode::Zc_Skill_Entry2(unsigned char* record) {
  GroundSkillPacket& packet = *reinterpret_cast<GroundSkillPacket*>(record);
  GroundSkillArgumentData arguments;
  GroundSkillSpawnData& data = arguments.extended.skill;
  data.type = packet.type;
  data.x = packet.x;
  data.y = packet.y;
  data.aid = packet.aid;
  packet.visible = 1;
  data.owner = packet.owner;
  data.visible = true;
  data.level = 0;

  if (packet.graffiti == 1) {
    CGraffiSkill* skill = new CGraffiSkill;
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
    skill->SendMsg(nullptr, AM_SETMASTERGID, packet.aid, 0, 0, 0, 0, 0);
    const int address = reinterpret_cast<int>(packet.text);
    const int x = packet.x;
    const int y = packet.y;
    skill->SendMsg(nullptr, AM_SET_SKILL, address, x, y, 0, 0, 0);
    return;
  }

  CSkill* skill = this->scene->GetSkillByAID(data.aid);
  if (data.owner != g_session.m_aid && !data.visible) {
    std::list<std::uint32_t>::iterator found;
    if (FindSkillUnit(this->m_skillUnitIds, packet, found)) {
      this->m_skillUnitIds.erase(found);
      packet.visible = 0;
      data.visible = false;
    }
  } else if (data.visible) {
    this->m_skillUnitIds.push_back(packet.aid);
  }

  if (!skill) {
    if (packet.type < 45) {
      return;
    }
    skill = new CSkill(0);
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
  }

  const int address = reinterpret_cast<int>(&data);
  skill->SendMsg(nullptr, AM_SKILLSTANDENTRY, address, 0, 0, 0, 0, 0);
}

// OFFSET: 0x00D40970
// FUNCTION: fn_21820
void CGameMode::ReceiveGroundSkill8(const unsigned char* record) {
  const GroundSkillPacket8& packet = *reinterpret_cast<const GroundSkillPacket8*>(record);
  if (packet.type == UNT_GRAFFITI) {
    if (packet.length <= 19) {
      return;
    }
    CGraffiSkill* skill = new CGraffiSkill;
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
    skill->SendMsg(nullptr, AM_SETMASTERGID, packet.aid, 0, 0, 0, 0, 0);
    const int address = reinterpret_cast<int>(packet.text);
    const int x = packet.x;
    const int y = packet.y;
    skill->SendMsg(nullptr, AM_SET_SKILL, address, x, y, 0, 0, 0);
    return;
  }

  GroundSkillArgumentData arguments;
  GroundSkillSpawnData& data = arguments.extended.skill;
  data.aid = packet.aid;
  data.owner = packet.owner;
  data.type = packet.type;
  data.x = packet.x;
  data.y = packet.y;
  data.visible = packet.visible;
  data.level = packet.level;
  if (data.owner != g_session.m_aid && !data.visible) {
    for (auto it = this->m_skillUnitIds.begin(); it != this->m_skillUnitIds.end(); ++it) {
      if (packet.aid == *it) {
        this->m_skillUnitIds.erase(it);
        data.visible = 0;
        break;
      }
    }
  }
  if (data.visible) {
    this->m_skillUnitIds.push_back(packet.aid);
  }

  CSkill* skill = this->scene->GetSkillByAID(packet.aid);
  if (!skill) {
    if (packet.type < 45) {
      return;
    }
    skill = new CSkill(packet.aid);
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
    if (!skill) {
      return;
    }
  }
  skill->sourceActorId = packet.owner;
  const int address = reinterpret_cast<int>(&data);
  skill->SendMsg(nullptr, AM_SKILLSTANDENTRY, address, 0, 0, 0, 0, 0);
}

// OFFSET: 0x00D40BC0
// FUNCTION: fn_21821
void CGameMode::ReceiveGroundSkill32(const unsigned char* record) {
  const GroundSkillPacket32& packet = *reinterpret_cast<const GroundSkillPacket32*>(record);
  if (packet.type == UNT_GRAFFITI) {
    if (packet.length <= 22) {
      return;
    }
    CGraffiSkill* skill = new CGraffiSkill;
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
    skill->SendMsg(nullptr, AM_SETMASTERGID, packet.aid, 0, 0, 0, 0, 0);
    const int address = reinterpret_cast<int>(packet.text);
    const int x = packet.x;
    const int y = packet.y;
    skill->SendMsg(nullptr, AM_SET_SKILL, address, x, y, 0, 0, 0);
    return;
  }

  GroundSkillArgumentData arguments;
  GroundSkillSpawnData& data = arguments.extended.skill;
  data.aid = packet.aid;
  data.owner = packet.owner;
  data.type = packet.type;
  data.x = packet.x;
  data.y = packet.y;
  data.visible = packet.visible;
  data.level = packet.level;
  if (data.owner != g_session.m_aid && !data.visible) {
    for (auto it = this->m_skillUnitIds.begin(); it != this->m_skillUnitIds.end(); ++it) {
      if (packet.aid == *it) {
        this->m_skillUnitIds.erase(it);
        data.visible = 0;
        break;
      }
    }
  }
  if (data.visible) {
    this->m_skillUnitIds.push_back(packet.aid);
  }

  CSkill* skill = this->scene->GetSkillByAID(packet.aid);
  if (!skill) {
    const int type = packet.type;
    if (!((type >= JT_WARPNPC && type < JT_MON_BEGIN) || (type > JT_MON_BEGIN && type < JT_MONSTER_LAST) ||
          static_cast<unsigned>(type) - JT_EXTENDED_JOB_NAME_START <= JT_EXTENDED_JOB_NAME_END - JT_EXTENDED_JOB_NAME_START - 1u)) {
      return;
    }
    skill = new (std::nothrow) CSkill(packet.aid);
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
    if (!skill) {
      return;
    }
  }
  skill->sourceActorId = packet.owner;
  const int address = reinterpret_cast<int>(&data);
  skill->SendMsg(nullptr, AM_SKILLSTANDENTRY, address, 0, 0, 0, 0, 0);
}

#pragma pack(push, 1)
struct SpriteChange2RelayPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ unsigned char type;
  /* 0007 */ std::int64_t value;
};
#pragma pack(pop)

// OFFSET: 0x00D67850
// FUNCTION: fn_22034
void CGameMode::ReceiveSpriteChange2Mirrored(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const SpriteChange2RelayPacket*>(packet);
  this->ReceiveSpriteChange2(packet);
  if (value->aid == g_session.m_aid) {
    std::for_each(this->spriteMirrorActorIds.begin(), this->spriteMirrorActorIds.end(), [=](std::uint32_t aid) {
      SpriteChange2RelayPacket relay;
      relay.id = ID_ZC_SPRITE_CHANGE2;
      relay.aid = aid;
      relay.type = value->type;
      relay.value = value->value;
      this->ReceiveSpriteChange2(reinterpret_cast<const unsigned char*>(&relay));
    });
  }
}

namespace {
  enum TradeItemFilterType : int {
    TRADE_ITEM_FILTER_CHANGE_MATERIAL = 0,
    TRADE_ITEM_FILTER_ELEMENTAL_ANALYSIS_LEVEL_1 = 1,
    TRADE_ITEM_FILTER_ELEMENTAL_ANALYSIS_LEVEL_2 = 2,
  };
}

#pragma pack(push, 1)
struct TradeItemFilterPacket {
  /* 0000 */ std::uint16_t opcode;
  /* 0002 */ int type;
};
#pragma pack(pop)

// OFFSET: 0x00D198F0
// FUNCTION: fn_21612
void CGameMode::ReceiveTradeItemFilter(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const TradeItemFilterPacket*>(data);
  g_session.ClearTradeItems();
  const int count = g_session.GetNumInventoryItems();
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item = g_session.GetInventoryItemAt(i);
    if (item.itemIndex > 0) {
      if (packet->type == TRADE_ITEM_FILTER_ELEMENTAL_ANALYSIS_LEVEL_1 && !this->IsEffectId994Group(std::atoi(item.itemId.c_str()))) {
        continue;
      }
      if (packet->type == TRADE_ITEM_FILTER_ELEMENTAL_ANALYSIS_LEVEL_2 && !this->IsEffectId990Group(std::atoi(item.itemId.c_str()))) {
        continue;
      }
      if (item.itemIndex == g_session.equippedArrowIndex) {
        continue;
      }
      RawItemBasic raw = {};
      raw.id = item.itemIndex;
      strcpy_s(raw.itemId, sizeof(raw.itemId), item.itemId.c_str());
      raw.type = item.itemType;
      raw.identified = item.identified;
      raw.price = 1;
      raw.realPrice = 2;
      g_session.AddShopItem(raw, 1);
    }
  }
  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMSHOPWND2);
  window->SendMsg(nullptr, UM_SETTITLE, 1, 0, 0, 0);
  window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  g_windowMgr.EnsureWindow(WID_ITEMSELLWND2)->SendMsg(nullptr, UM_REFRESHITEM, packet->type, 0, 0, 0);
}

#pragma pack(push, 1)
struct Item1718PendingRecord {
  /* 0000 */ std::uint32_t price;
  /* 0004 */ std::uint32_t realPrice;
  /* 0008 */ unsigned char type;
  /* 0009 */ std::int32_t itemId;
};

struct PACKET_ZC_PC_CASH_POINT_ITEMLIST {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ int cashPoints;
  /* 0008 */ int kafraPoints;
  /* 000C */ Item1718PendingRecord items[1];
};
#pragma pack(pop)

static_assert(sizeof(Item1718PendingRecord) == 0x0D);
static_assert(sizeof(PACKET_ZC_PC_CASH_POINT_ITEMLIST) == 0x19);
// OFFSET: 0x00D3BD40
// FUNCTION: fn_21790
void CGameMode::ReceivePendingItem1718List(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_PC_CASH_POINT_ITEMLIST*>(packet);
  if (g_windowMgr.nCashWnd || g_windowMgr.LookupWindow(WID_CASHSHOP_WND)) {
    return;
  }

  g_session.ClearTradeItems();
  if (g_session.m_channelCopId == CHANNEL_COP_HANGAME) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("한게임 유저는 12월 3일부로 유료아이템 구매가 불가능합니다."), 0xFF, 0, 0, 0);
    return;
  }

  const int count = (value->packetLength - 12) / sizeof(Item1718PendingRecord);
  for (int i = 0; i < count; ++i) {
    const Item1718PendingRecord entry = value->items[i];
    RawItemBasic item = {};
    _itoa(entry.itemId, item.itemId, 10);
    item.price = entry.price;
    item.realPrice = entry.realPrice;
    item.type = entry.type;
    item.id = -1;
    item.identified = 1;
    g_session.AddShopItem(item, 0);
  }

  g_session.m_cashPoints = value->cashPoints;
  g_session.m_kafraPoints = value->kafraPoints;
  this->isOnQuest = 1;

  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMSHOPWND);
  window->SendMsg(nullptr, UM_SETTITLE, 0, 1, 0, 0);
  window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  window = g_windowMgr.EnsureWindow(WID_ITEMPURCHASEWND);
  window->SendMsg(nullptr, UM_SETTITLE, 1, 0, 0, 0);
  window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

// OFFSET: 0x00D66860
// FUNCTION: fn_22016
void CGameMode::ReceiveClanChat(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_NOTIFY_CLAN_CHAT*>(packet);
  const int messageLength = value->packetLength - 28;

  if (static_cast<unsigned int>(messageLength) > 220) {
    return;
  }

  char message[220];

  std::memset(message, 0, sizeof(message));
  strcpy_s(message, sizeof(message), value->message);
  if (g_forbiddenWords.Contains(message) == true) {
    std::string masked("");
    g_forbiddenWords.Mask(message, &masked);
  }

  if (!g_serviceOptions.Get(TT_NOTALKMSG2_ON_OFF)) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xB4B4FF, CHAT_MESSAGE_CLAN, 0, 0);
  }
}

#pragma pack(push, 1)
struct SearchStorePacketHeader {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ unsigned char reset;
  /* 0005 */ unsigned char hasNext;
  /* 0006 */ unsigned char count;
};

struct SearchStoreItemPacket {
  /* 0000 */ int storeId;
  /* 0004 */ int accountId;
  /* 0008 */ char storeName[80];
  /* 0058 */ int itemId;
  /* 005C */ unsigned char kind;
  /* 005D */ int price;
  /* 0061 */ std::uint16_t quantity;
  /* 0063 */ std::uint32_t cards[4];
  /* 0073 */ ItemOptionRecord options[5];
  /* 008C */ unsigned char refine;
  /* 008D */ unsigned char grade;
};

struct SearchStoreItemPacketOld {
  SearchStoreItemPacketOld() {
    SecureZeroMemory(this->storeName, sizeof(this->storeName));
    SecureZeroMemory(this->cards, sizeof(this->cards));
    SecureZeroMemory(this->options, sizeof(this->options));
  }

  /* 0000 */ int storeId;
  /* 0004 */ int accountId;
  /* 0008 */ char storeName[80];
  /* 0058 */ int itemId;
  /* 005C */ unsigned char kind;
  /* 005D */ int price;
  /* 0061 */ std::uint16_t quantity;
  /* 0063 */ unsigned char refine;
  /* 0064 */ unsigned char cards[16];
  /* 0074 */ ItemOptionRecord options[5];
};
#pragma pack(pop)

static_assert(sizeof(SearchStoreItemPacket) == 0x8E);
static_assert(sizeof(SearchStoreItemPacketOld) == 0x8D);
// OFFSET: 0x00D3FA20
// FUNCTION: fn_21814
void CGameMode::ReceiveSearchStoreItems(const unsigned char* packet) {
  const SearchStorePacketHeader* header = reinterpret_cast<const SearchStorePacketHeader*>(packet);
  const SearchStoreItemPacket* items = reinterpret_cast<const SearchStoreItemPacket*>(header + 1);
  UIWindow* window = g_windowMgr.LookupWindow(WID_SEARCH_STORE_INFO);
  if (header->reset) {
    if (window) {
      window->SendMsg(nullptr, UM_REFRESH, 1, ID_FIRST_PAGE, 0, 0);
    }
    g_session.storeSearchResults.clear();
  }
  const unsigned int count = (header->length - sizeof(SearchStorePacketHeader)) / sizeof(SearchStoreItemPacket);
  g_session.m_storeSearchHasNext = header->hasNext;
  g_session.storeSearchCount = header->count;
  for (long long i = 0; i < count; ++i) {
    const SearchStoreItemPacket record = items[i];
    SearchStoreResult entry;
    entry.storeId = record.storeId;
    entry.accountId = record.accountId;
    std::memcpy(entry.storeName, record.storeName, sizeof(entry.storeName));
    entry.price = record.price;
    entry.quantity = record.quantity;
    entry.item.SetItemId(record.itemId);
    entry.item.refiningLevel = record.refine;
    entry.item.itemType = record.kind;
    entry.item.identified = 1;
    int optionCount = 0;
    for (int j = 0; j < 5; ++j) {
      if (0 != record.options[j].id) {
        ++optionCount;
      }
    }
    entry.item.optionCount = optionCount;
    for (long long j = 0; j < entry.item.optionCount; ++j) {
      entry.item.options[j] = record.options[j];
    }
    for (long long j = 0; j < 4; ++j) {
      entry.item.cards[j] = record.cards[j];
    }
    entry.item.grade = record.grade;
    g_session.storeSearchResults.push_back(entry);
  }
  if (window) {
    window->SendMsg(nullptr, UM_REFRESH, 1, 184, 0, 0);
  }
}

// OFFSET: 0x00D3FD70
// FUNCTION: fn_21815
void CGameMode::ReceiveSearchStoreItemsOld(const unsigned char* packet) {
  const SearchStorePacketHeader* header = reinterpret_cast<const SearchStorePacketHeader*>(packet);
  const SearchStoreItemPacketOld* next = reinterpret_cast<const SearchStoreItemPacketOld*>(header + 1);
  UIWindow* window = g_windowMgr.LookupWindow(WID_SEARCH_STORE_INFO);
  if (header->reset) {
    if (window) {
      window->SendMsg(nullptr, UM_REFRESH, 1, ID_FIRST_PAGE, 0, 0);
    }
    g_session.storeSearchResults.clear();
  }
  const int count = (header->length - sizeof(SearchStorePacketHeader)) / sizeof(SearchStoreItemPacketOld);
  g_session.m_storeSearchHasNext = header->hasNext;
  g_session.storeSearchCount = header->count;
  for (int i = 0; i < count; ++i, ++next) {
    SearchStoreItemPacketOld record;
    std::memcpy(&record, next, sizeof(record));
    SearchStoreResult entry;
    entry.storeId = record.storeId;
    entry.accountId = record.accountId;
    std::memcpy(entry.storeName, record.storeName, sizeof(entry.storeName));
    entry.price = record.price;
    entry.quantity = record.quantity;
    entry.item.SetItemId(record.itemId);
    entry.item.refiningLevel = record.refine;
    entry.item.itemType = record.kind;
    entry.item.identified = 1;
    int optionCount = 0;
    for (int j = 0; j < 5; ++j) {
      if (0 != record.options[j].id) {
        ++optionCount;
      }
    }
    entry.item.optionCount = optionCount;
    for (int j = 0; j < entry.item.optionCount; ++j) {
      entry.item.options[j] = record.options[j];
    }
    std::memcpy(entry.item.cards, record.cards, sizeof(record.cards));
    g_session.storeSearchResults.push_back(entry);
  }
  if (window) {
    window->SendMsg(nullptr, UM_REFRESH, 1, 184, 0, 0);
  }
}

// OFFSET: 0x00D3E680
// FUNCTION: fn_50859
void CGameMode::ReceiveCoupleRequest(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_REQ_COUPLE*>(data);
  char name[25];
  strncpy(name, packet->name, 24);
  name[24] = 0;
  this->lastCoupleIds[0] = packet->aid;
  this->lastCoupleIds[1] = packet->gid;
  g_windowMgr.EnsureWindow(WID_COUPLEACCEPTWND)->SendMsg(nullptr, UM_SET_COUPLE_MSG, static_cast<int>(packet->gid), reinterpret_cast<std::intptr_t>(name), 0,
                                       0);
}

#pragma pack(push, 1)
struct PACKET_ZC_DELETE_FRIENDS {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t cid;
};
#pragma pack(pop)

// OFFSET: 0x00D3E700
// FUNCTION: fn_51419
void CGameMode::ReceiveFriendDeleted(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_DELETE_FRIENDS*>(data);
  if (g_session.RemoveFriendByCharacterId(packet->cid)) {
    g_session.RefreshMessengerGroupWindow();
  }
}

// OFFSET: 0x00D3F3A0
// FUNCTION: fn_51420
void CGameMode::ReceiveCashShopUpdate(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SE_CASHSHOP_OPEN2*>(data);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_CASHSHOP_WND)) {
    window->SendMsg(nullptr, UM_UPDATE_CASHSHOP_BALANCE, packet->cashPoints, packet->kafraPoints, 0, 0);
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_SSILIST_ITEM_CLICK_ACK {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t x;
  /* 0004 */ std::int16_t y;
};
#pragma pack(pop)

// OFFSET: 0x00D3F840
// FUNCTION: fn_51421
void CGameMode::ReceiveSearchStorePosition(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SSILIST_ITEM_CLICK_ACK*>(data);
  g_session.storeSearchX = packet->x;
  g_session.storeSearchY = packet->y;
}

#pragma pack(push, 1)
struct PACKET_ZC_SAY_DIALOG2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ int npcId;
  /* 0008 */ unsigned char type;
  /* 0009 */ char text[1];
};
#pragma pack(pop)

// OFFSET: 0x00D3F860
// FUNCTION: fn_51422
void CGameMode::ReceiveSayDialog2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SAY_DIALOG2*>(data);
  this->isOnQuest = 1;
  this->lastNaid = packet->npcId;
  unsigned int length = packet->length - 9;
  char text[0x803];
  if (g_serviceType == ServiceGermany) {
    sprintf(text, "|%02x", LanguageCharset(31));
    memcpy(text + 3, packet->text, length);
    length += 3;
  } else {
    memcpy(text, packet->text, length);
  }
  text[length] = 0;
  g_windowMgr.EnsureWindow(WID_SAYDIALOGWND_OVERLAY)->SendMsg(nullptr, UM_SETSAYDIALOG, reinterpret_cast<std::intptr_t>(text), packet->npcId, 0, 0);
}

#pragma pack(push, 1)
struct PACKET_ZC_SAY_DIALOG {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ int npcId;
  /* 0008 */ char text[1];
};
#pragma pack(pop)

// OFFSET: 0x00D3F940
// FUNCTION: fn_51423
void CGameMode::ReceiveSayDialog(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SAY_DIALOG*>(data);
  this->isOnQuest = 1;
  this->lastNaid = packet->npcId;
  unsigned int length = packet->length - 8;
  UIWindow* window = g_windowMgr.EnsureWindow(WID_SAYDIALOGWND);
  char text[0x803];
  if (g_serviceType == ServiceGermany) {
    sprintf(text, "|%02x", LanguageCharset(31));
    memcpy(text + 3, packet->text, length);
    length += 3;
  } else {
    memcpy(text, packet->text, length);
  }
  text[length] = 0;
  window->SendMsg(nullptr, UM_SETSAYDIALOG, reinterpret_cast<std::intptr_t>(text), packet->npcId, 0, 0);
}

#pragma pack(push, 1)
struct PACKET_ZC_SHOWDIGIT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char type;
  /* 0003 */ int value;
};
#pragma pack(pop)

// OFFSET: 0x00D405A0
// FUNCTION: fn_51424
void CGameMode::ReceiveShowDigit(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SHOWDIGIT*>(data);
  switch (packet->type) {
  case SHOW_DIGIT_STATIC:
    g_session.m_timeAttackCountdown = packet->value * 1000;
    g_session.m_timeAttackMode = TIME_ATTACK_STATIC;
    break;
  case SHOW_DIGIT_COUNTDOWN:
    g_session.m_timeAttackCountdown = timeGetTime() + packet->value * 1000;
    g_session.m_timeAttackMode = TIME_ATTACK_ELAPSED;
    break;
  case SHOW_DIGIT_ELAPSED:
    g_session.m_timeAttackCountdown = timeGetTime() - packet->value * 1000;
    g_session.m_timeAttackMode = TIME_ATTACK_REMAINING;
    break;
  case SHOW_DIGIT_FRAME_COUNTDOWN:
    g_session.m_timeAttackCountdown = packet->value * 30 + 29;
    g_session.m_timeAttackMode = TIME_ATTACK_FRAME_COUNTDOWN;
    break;
  }
  g_session.m_timeAttackVisible = 1;
}

#pragma pack(push, 1)
struct PACKET_ZC_SKILLINFO_DELETE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t skillId;
};
#pragma pack(pop)

// OFFSET: 0x00D40680
// FUNCTION: fn_51425
void CGameMode::ReceiveSkillDeleted(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SKILLINFO_DELETE*>(data);
  g_session.RemoveSkill(packet->skillId);
}

#pragma pack(push, 1)
struct PACKET_ZC_SKILL_ENTRY5 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ std::uint32_t creatorId;
  /* 000C */ int skillId;
  /* 0010 */ std::uint16_t x;
  /* 0012 */ std::uint16_t y;
  /* 0014 */ int job;
  /* 0018 */ unsigned char visible;
  /* 0019 */ unsigned char level;
  /* 001A */ unsigned char range;
  /* 001B */ char text[1];
};
#pragma pack(pop)

// OFFSET: 0x00D41100
// FUNCTION: fn_51431
void CGameMode::ReceiveGraffitiSkillEntry(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_SKILL_ENTRY5*>(data);
  if (packet->job != UNT_GRAFFITI) {
    this->SpawnGroundSkill(packet->aid, packet->creatorId, packet->skillId, packet->x, packet->y, packet->job, packet->visible, packet->level, packet->range);
    return;
  }
  const std::size_t textLength = packet->length - offsetof(PACKET_ZC_SKILL_ENTRY5, text);
  if (static_cast<int>(textLength) > 0) {
    CGraffiSkill* skill = new CGraffiSkill;
    skill->SendMsg(nullptr, AM_SETMASTERGID, packet->aid, 0, 0, 0, 0, 0);
    const int address = reinterpret_cast<int>(packet->text);
    const int x = static_cast<std::int16_t>(packet->x);
    const int y = static_cast<std::int16_t>(packet->y);
    skill->SendMsg(nullptr, AM_SET_SKILL, address, x, y, 0, 0, 0);
    this->scene->objects.push_back(skill);
    this->scene->skills.push_back(skill);
  }
}
