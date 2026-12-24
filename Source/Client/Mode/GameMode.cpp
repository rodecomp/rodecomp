#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/EffectActors.h"
#include "Render/Projection/RenderProjection.h"
#include "Client/Mode/GameModeResultEnums.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Network/Packets/ActorNamePacket.h"
#include "Network/Packets/UiOpenPacket.h"
#include "Client/Mode/CGameMode.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Items/ItemId.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillUnitId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Replay/ReplayEvent.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/MemorialDungeonState.h"
#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Npc.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/DummyEffectLauncher.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Skills/SkillEffects.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/MousePointer.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemDescriptionCopy.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/UseSkillPacket.h"
#include "Render/Renderer.h"
#include "Resource/World/TerrainResource.h"
#include "Script/LuaScript.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Actors/GrannyGameActor.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/TextTokens.h"
#include "Client/Application/Launcher.h"
#include "UI/Navigation/NavigationLink.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Party/AdventurerAgencyMgr.h"
#include "Contents/Skills/AutomaticSkills.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "Contents/Map/MapInfoMgr.h"
#include <timeapi.h>
#include "File/File.h"
#include "Client/Stove/StoveMgr.h"
#include "Contents/Events/ShowRankingScheduler.h"
#include "Render/Primitives/TextureQuad.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include "Utility/Text/HexString.h"
#include "Client/Application/Timer.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Items/BarterMarketItemMgr.h"
#include "Client/Input/Language.h"
#include "UI/Chat/UIChatRoomMakeWnd.h"
#include "UI/Gauges/UIPcGage.h"
#include "Render/Projection/ScreenGeometry.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Items/UISwapEquipmentWnd.h"
#include "UI/Monster/UIMonsterInfoWnd.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Contents/Jobs/JobNames.h"
#include "Contents/Navigation/NavigationManager.h"
#include "UI/Guild/UIGuildWnd.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "File/ShortcutFilename.h"
#include "UI/Dialogs/UICntWnd.h"
#include "UI/Dialogs/UINormalMB.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fmt/core.h>
#include <mbstring.h>
#include <new>
#include "Client/Application/ApplicationWindow.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Network/TextEncoding.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "UI/Chat/UIChatRoomWnd.h"
#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Replay/UIReplayControlWnd.h"
#include "UI/Replay/UIReplayRECControlWnd.h"

extern "C" long long _Xtime_get_ticks();
#pragma pack(push, 1)
struct GameModeTextRecordHeader {
  /* 0000 */ std::uint32_t type;
  /* 0004 */ std::int16_t length;
  /* 0006 */ int firstLength;
  /* 000A */ int secondLength;
  /* 000E */ int roomOptionA;
  /* 0012 */ int roomOptionB;
  /* 0016 */ int roomOptionC;
  /* 001A */ int roomOptionD;
};

struct GameModeTextRecord {
  /* 0000 */ GameModeTextRecordHeader header;
  /* 001E */ char buffer[0x172];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct GameModeReplayPacket {
  /* 0000 */ std::uint32_t header;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ unsigned char info[0x19];
  /* 001F */ unsigned char data[0xDF];
};

struct GameModeReplayValueRecord {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t recordType;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ int value;
};
#pragma pack(pop)

namespace {
  struct RodexSendMailRequest {
    /* 0000 */ int recipientId;
    /* 0004 */ std::string recipient;
    /* 001C */ std::string title;
    /* 0034 */ std::string body;
    /* 004C */ int zeny;
  };
}

class ICashEmotionAction {
public:
  virtual ~ICashEmotionAction();
  virtual bool Execute(int packId, int argument) = 0;
  bool ExecuteNamed(const char* name);
};

class CCashEmotionAction_Play : public ICashEmotionAction {
public:
  CCashEmotionAction_Play();
  ~CCashEmotionAction_Play() override;
  bool Execute(int packId, int emotionId) override;
protected:
  /* 0004 */ int m_diceEmotion;
  /* 0008 */ int m_yutEmotion;
};

#pragma pack(push, 1)
struct PACKET_CZ_NPC_EXPANDED_BARTER_MARKET_PURCHASE_sub {
  /* 0000 */ std::uint32_t itemId;
  /* 0004 */ std::uint32_t shopIndex;
  /* 0008 */ std::uint32_t amount;
};

struct PACKET_CZ_NPC_MARKETGEAR_PURCHASE_sub {
  /* 0000 */ std::int32_t itemId;
  /* 0004 */ std::int32_t amount;
  /* 0008 */ std::uint16_t identity;
};

struct PACKET_CZ_NPC_MARKET_PURCHASE_sub {
  /* 0000 */ std::int32_t itemId;
  /* 0004 */ std::int32_t amount;
};

struct PACKET_CZ_PC_PURCHASE_ITEMLIST_sub {
  /* 0000 */ std::uint16_t count;
  /* 0002 */ std::uint32_t itemId;
};

struct PACKET_CZ_PC_BUY_CASH_POINT_ITEM_sub {
  /* 0000 */ std::uint16_t count;
  /* 0002 */ std::uint32_t itemId;
};

struct PACKET_CZ_REQ_TRADE_BUYING_STORE_sub {
  /* 0000 */ std::uint16_t index;
  /* 0002 */ std::int32_t itemId;
  /* 0006 */ std::uint16_t count;
};

struct PACKET_CZ_NPC_BARTER_MARKET_PURCHASE_sub {
  /* 0000 */ std::uint32_t itemId;
  /* 0004 */ std::uint32_t amount;
  /* 0008 */ std::uint16_t invIndex;
  /* 000A */ std::uint32_t shopIndex;
};

struct PACKET_CZ_ACK_EXCHANGE_ITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t result;
};

struct PACKET_CZ_ACK_REQ_ADD_FRIENDS {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t gid;
  /* 000A */ std::uint32_t result;
};

struct PACKET_CZ_ACK_SELECT_DEALTYPE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
  /* 0006 */ std::uint8_t type;
};

struct PACKET_CZ_ADD_EXCHANGE_ITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t count;
};

struct PACKET_CZ_ADVANCED_STATUS_CHANGE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint16_t amount;
};

struct PACKET_CZ_AGREE_STARPLACE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t which;
};

struct PACKET_CZ_ALLY_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t otherGuildId;
  /* 0006 */ std::uint32_t answer;
};

struct PACKET_CZ_CHANGE_CHATROOM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t packetLength;
  /* 0004 */ std::uint16_t limit;
  /* 0006 */ std::uint8_t type;
  /* 0007 */ char password[8];
};

struct PACKET_CZ_CHANGE_DIRECTION2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t headDirection;
  /* 0004 */ std::uint8_t direction;
};

struct PACKET_CZ_CHANGE_EFFECTSTATE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t effectState;
};

struct PACKET_CZ_CHANGE_GROUPEXPOPTION {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t expOption;
};

struct PACKET_CZ_CHANGE_GROUP_MASTER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_CHANGE_MAPTYPE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t x;
  /* 0004 */ std::uint16_t y;
  /* 0006 */ std::uint16_t type;
};

struct PACKET_CZ_CHOOSE_MENU {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
  /* 0006 */ std::uint8_t select;
};

struct PACKET_CZ_CLOSE_DIALOG {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
};

struct PACKET_CZ_COMMAND_MER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t type;
  /* 0004 */ std::uint8_t command;
};

struct PACKET_CZ_COMMAND_PET {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t command;
};

struct PACKET_CZ_CONFIG {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t config;
  /* 0006 */ std::uint32_t enable;
};

struct PACKET_CZ_CONTACTNPC {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
  /* 0006 */ std::uint8_t type;
};

struct PACKET_CZ_CREATE_CHATROOM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t packetLength;
  /* 0004 */ std::uint16_t limit;
  /* 0006 */ std::uint8_t type;
  /* 0007 */ char password[8];
};

struct PACKET_CZ_DELETE_FRIENDS {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t gid;
};

struct PACKET_CZ_DISCONNECT_CHARACTER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_EQUIPWIN_MICROSCOPE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_GROUPINFO_CHANGE_V2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t expOption;
  /* 0006 */ std::uint8_t itemPickupRule;
  /* 0007 */ std::uint8_t itemDivisionRule;
};

struct PACKET_CZ_GUILD_NOTICE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t guildId;
  /* 0006 */ char subject[60];
  /* 0042 */ char notice[120];
};

struct PACKET_CZ_ITEMLISTWIN_RES {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ std::uint32_t type;
  /* 0008 */ std::uint32_t action;
};

struct PACKET_CZ_ITEM_THROW {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::int16_t count;
};

struct PACKET_CZ_MAKE_GROUP2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char groupName[24];
  /* 001A */ std::uint8_t itemPickupRule;
  /* 001B */ std::uint8_t itemDivisionRule;
};

struct PACKET_CZ_SHORTCUT_KEY_CHANGE_V2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t bank;
  /* 0004 */ std::uint16_t index;
  /* 0006 */ NormalItemSlot slot;
};

struct PACKET_CZ_PRISON {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char requesterName[24];
  /* 001A */ char targetName[24];
};

struct PACKET_CZ_REQ_BAN_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t guildId;
  /* 0006 */ std::uint32_t accountId;
  /* 000A */ std::uint32_t characterId;
  /* 000E */ char reason[40];
};

struct PACKET_CZ_STOVE_AUTHENTICATION {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned long long memberNumber;
  /* 000A */ char accessToken[600];
};

struct PACKET_CZ_REQ_SEND_RODEX2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ char receiverName[24];
  /* 001C */ char senderName[24];
  /* 0034 */ std::int64_t zeny;
  /* 003C */ std::int16_t titleLength;
  /* 003E */ std::int16_t bodyLength;
  /* 0040 */ int receiverId;
};

struct PACKET_CZ_REQ_LEAVE_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t guildId;
  /* 0006 */ std::uint32_t accountId;
  /* 000A */ std::uint32_t characterId;
  /* 000E */ char reason[40];
};

struct PACKET_CZ_INPUT_EDITDLG {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
  /* 0006 */ std::uint32_t value;
};

struct PACKET_CZ_INPUT_EDITDLGSTR {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ std::uint32_t npcId;
  /* 0008 */ char text[1];
};

struct PACKET_CZ_INVENTORY_TAB {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint8_t favorite;
};

struct PACKET_CZ_ITEM_CREATE_EX {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char command[100];
};

struct PACKET_CZ_ITEM_PICKUP2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t objectId;
};

struct PACKET_CZ_JOIN_BABY {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t gid;
  /* 000A */ std::uint32_t answer;
};

struct PACKET_CZ_JOIN_COUPLE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t gid;
  /* 000A */ std::uint32_t answer;
};

struct PACKET_CZ_JOIN_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t guildId;
  /* 0006 */ std::uint32_t answer;
};

struct PACKET_CZ_MAIL_GET_ITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t mailId;
};

struct PACKET_CZ_MAIL_RESET_ITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
};

struct PACKET_CZ_MEMORIALDUNGEON_COMMAND {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t command;
};

struct PACKET_CZ_MER_COMMAND {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t command;
};

struct PACKET_CZ_MOVETO_MAP {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char mapName[16];
  /* 0012 */ std::uint16_t x;
  /* 0014 */ std::uint16_t y;
};

struct PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_CART {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t count;
};

struct PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t packetLength;
};

struct PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t count;
};

struct PACKET_CZ_MOVE_ITEM_FROM_CART_TO_BODY {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t count;
};

struct PACKET_CZ_MOVE_ITEM_FROM_CART_TO_STORE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t count;
};

struct PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_BODY2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t count;
};

struct PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_CART {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t count;
};

struct PACKET_CZ_MOVE_ITEM_TO_PERSONAL {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t source;
  /* 0006 */ std::uint16_t index;
  /* 0008 */ std::uint32_t amount;
};

struct PACKET_CZ_NOTIFY_ACTORINIT {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_PARTY_JOIN_REQ {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_PARTY_JOIN_REQ_ACK {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ std::uint8_t accept;
};

struct PACKET_CZ_PARTY_REQ_ACK_MASTER_TO_JOIN {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ std::uint32_t aid;
  /* 000A */ std::uint8_t accept;
};

struct PACKET_CZ_PARTY_REQ_MASTER_TO_JOIN {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ std::uint32_t aid;
};

struct PACKET_CZ_PETEGG_INFO {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
};

struct PACKET_CZ_PET_ACT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t data;
};

struct PACKET_CZ_PING_LIVE {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_RECALL_GID {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_RECALL_SSO {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_REMOVE_AID_SSO {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_RENAME_MER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_RENAME_PET {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_REQMAKINGITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t itemId;
  /* 0006 */ std::uint32_t material1;
  /* 000A */ std::uint32_t material2;
  /* 000E */ std::uint32_t material3;
};

struct PACKET_CZ_REQUEST_ACT2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t targetId;
  /* 0006 */ std::uint8_t action;
};

struct PACKET_CZ_REQUEST_MOVE2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t destination[3];
};

struct PACKET_CZ_REQ_ADD_ITEM_RODEX {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint16_t count;
};

struct PACKET_CZ_REQ_ADD_SWAP_EQUIPITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t location;
};

struct PACKET_CZ_REQ_AGIT_INVESTMENT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t agitIndex;
};

struct PACKET_CZ_REQ_ALLY_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t targetAid;
  /* 0006 */ std::uint32_t aid;
  /* 000A */ std::uint32_t gid;
};

struct PACKET_CZ_REQ_BUY_FROMMC {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_REQ_CHANGECART {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t number;
};

struct PACKET_CZ_REQ_CLICK_TO_BUYING_STORE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t makerAid;
};

struct PACKET_CZ_REQ_DELETE_RELATED_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t otherGuildId;
  /* 0006 */ std::uint32_t relation;
};

struct PACKET_CZ_REQ_DELETE_RODEX {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t openType;
  /* 0003 */ std::int64_t mailId;
};

struct PACKET_CZ_REQ_DESTROY_STORE_ASSISTANT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t storeId;
};

struct PACKET_CZ_REG_CHANGE_GUILD_POSITIONINFO {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
};

struct GUILD_REG_POSITION_INFO {
  /* 0000 */ int positionId;
  /* 0004 */ int right;
  /* 0008 */ int ranking;
  /* 000C */ int payRate;
  /* 0010 */ char positionName[24];
};

struct PACKET_CZ_REQ_DISORGANIZE_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char key[40];
};

struct PACKET_CZ_REQ_EMOTION_EXPANSION {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t packId;
  /* 0004 */ std::uint16_t emotionId;
};

struct PACKET_CZ_REQ_ENTER_ROOM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t roomId;
  /* 0006 */ std::uint32_t password[2];
};

struct PACKET_CZ_REQ_EXCHANGE_ITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_REQ_EXPEL_GROUP_MEMBER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ char name[24];
};

struct PACKET_CZ_REQ_EXPEL_MEMBER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_REQ_GIVE_MANNER_BYNAME {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_REQ_GIVE_MANNER_POINT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint8_t type;
  /* 0007 */ std::uint16_t point;
};

struct PACKET_CZ_REQ_GUILD_MENU {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t type;
};

struct PACKET_CZ_REQ_HOSTILE_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t guildId;
};

struct PACKET_CZ_REQ_ITEMCOMPOSITION {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t cardIndex;
  /* 0004 */ std::uint16_t equipIndex;
};

struct PACKET_CZ_REQ_ITEMCOMPOSITION_LIST {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t cardIndex;
};

struct PACKET_CZ_REQ_ITEMIDENTIFY {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
};

struct PACKET_CZ_REQ_ITEMREPAIR2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t item[24];
};

struct PACKET_CZ_REQ_JOIN_BABY {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_REQ_JOIN_COUPLE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
};

struct PACKET_CZ_REQ_JOIN_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t targetAid;
  /* 0006 */ std::uint32_t aid;
  /* 000A */ std::uint32_t gid;
};

struct PACKET_CZ_REQ_JOIN_GUILD2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_REQ_MAIL_RETURN {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t mailId;
  /* 0006 */ char receiveName[24];
};

struct PACKET_CZ_REQ_MAKE_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ char name[24];
};

struct PACKET_CZ_REQ_MAKINGARROW {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t itemId;
};

struct PACKET_CZ_REQ_MAKINGITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint32_t itemId;
};

struct PACKET_CZ_REQ_MOVE_GUILD_AGIT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t agitIndex;
};

struct PACKET_CZ_REQ_NEXT_SCRIPT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
};

struct PACKET_CZ_REQ_OPEN_MEMBER_INFO {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t gid;
};

struct PACKET_CZ_REQ_OPEN_WRITE_RODEX {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char receiveName[24];
};

struct PACKET_CZ_REQ_RANKING {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t rankingType;
};

struct PACKET_CZ_REQ_READ_RODEX {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t openType;
  /* 0003 */ std::int64_t mailId;
};

struct PACKET_CZ_REQ_REMOVE_RODEX_ITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint16_t count;
};

struct PACKET_CZ_REQ_REMOVE_SWQP_EQUIPITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
};

struct PACKET_CZ_REQ_ROLE_CHANGE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t role;
  /* 0006 */ char name[24];
};

struct PACKET_CZ_REQ_STATUS_GM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_REQ_SWAP_EQUIPITEM_1_ON_1 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
};

struct PACKET_CZ_REQ_TAKEOFF_EQUIP {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
};

struct PACKET_CZ_REQ_WEAPONREFINE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t index;
};

struct PACKET_CZ_REQ_WEAR_EQUIP_V5 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t location;
};

struct PACKET_CZ_RESET {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
};

struct PACKET_CZ_RESET_SKILL {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t type;
};

struct PACKET_CZ_RESTART {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t type;
};

struct PACKET_CZ_SELECTAUTOSPELL {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t skillId;
};

struct PACKET_CZ_SELECTCART {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t identity;
  /* 0006 */ std::uint8_t type;
};

struct PACKET_CZ_SELECT_PETEGG {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
};

struct PACKET_CZ_SELECT_WARPPOINT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t skillId;
  /* 0004 */ char mapName[16];
};

struct PACKET_CZ_SE_CASHSHOP_OPEN_V2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t tab;
};

struct PACKET_CZ_SHIFT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};

struct PACKET_CZ_SKILL_SELECT_RESPONSE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t why;
  /* 0006 */ std::uint16_t skillId;
};

struct PACKET_CZ_STATUS_CHANGE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t statusId;
  /* 0004 */ std::uint8_t amount;
};

struct PACKET_CZ_TRYCAPTURE_MONSTER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t targetId;
};

struct PACKET_CZ_TRYCOLLECTION {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t targetId;
};

struct PACKET_CZ_UNINSTALLATION {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint8_t type;
};

struct PACKET_CZ_UPGRADE_SKILLLEVEL {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t skillId;
};

struct PACKET_CZ_USE_ITEM2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t aid;
};

struct PACKET_CZ_USE_SKILL_TOGROUND3 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t level;
  /* 0004 */ std::uint16_t skillId;
  /* 0006 */ std::uint16_t x;
  /* 0008 */ std::uint16_t y;
  /* 000A */ std::uint8_t flag;
};

struct PACKET_CZ_USE_SKILL_TOGROUND_WITHTALKBOX2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t level;
  /* 0004 */ std::uint16_t skillId;
  /* 0006 */ std::uint16_t x;
  /* 0008 */ std::uint16_t y;
  /* 000A */ char contents[21];
};

struct PACKET_CZ_USE_PACKAGEITEM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint32_t accountId;
  /* 0008 */ std::uint32_t itemId;
  /* 000C */ std::uint32_t boxIndex;
};

struct PACKET_CZ_REQ_USER_COUNT {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_REQ_STATUS {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_DISCONNECT_ALL_CHARACTER {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_REQ_REMAINTIME {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_MAIL_GET_LIST {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_REQ_CANCEL_WRITE_RODEX {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_HUNTINGLIST {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_STANDING_RESURRECTION {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_REQ_DO_SWAP_EQUIPITEM {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_REQ_OPEN_MSGBOX_EXTEND_BODYITEM_SIZE {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_REQ_EXTEND_BODYITEM_SIZE {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_CLOSE_MSGBOX_EXTEND_BODYITEM_SIZE {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_OPEN_ACCOUNT_LIMTIED_SALE_TOOL {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_CLOSE_ACCOUNT_LIMTIED_SALE_TOOL {
  /* 0000 */ std::int16_t packetType;
};

struct PACKET_CZ_GET_ACCOUNT_LIMTIED_SALE_LIST {
  /* 0000 */ std::int16_t packetType;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_CZ_ACK_EXCHANGE_ITEM) == 3);
static_assert(sizeof(PACKET_CZ_ACK_REQ_ADD_FRIENDS) == 14);
static_assert(sizeof(PACKET_CZ_ACK_SELECT_DEALTYPE) == 7);
static_assert(sizeof(PACKET_CZ_ADD_EXCHANGE_ITEM) == 8);
static_assert(sizeof(PACKET_CZ_ADVANCED_STATUS_CHANGE) == 6);
static_assert(sizeof(PACKET_CZ_AGREE_STARPLACE) == 3);
static_assert(sizeof(PACKET_CZ_ALLY_GUILD) == 10);
static_assert(sizeof(PACKET_CZ_CHANGE_CHATROOM) == 15);
static_assert(sizeof(PACKET_CZ_CHANGE_DIRECTION2) == 5);
static_assert(sizeof(PACKET_CZ_CHANGE_EFFECTSTATE) == 6);
static_assert(sizeof(PACKET_CZ_CHANGE_GROUPEXPOPTION) == 6);
static_assert(sizeof(PACKET_CZ_CHANGE_GROUP_MASTER) == 6);
static_assert(sizeof(PACKET_CZ_CHANGE_MAPTYPE) == 8);
static_assert(sizeof(PACKET_CZ_CHOOSE_MENU) == 7);
static_assert(sizeof(PACKET_CZ_CLOSE_DIALOG) == 6);
static_assert(sizeof(PACKET_CZ_COMMAND_MER) == 5);
static_assert(sizeof(PACKET_CZ_COMMAND_PET) == 3);
static_assert(sizeof(PACKET_CZ_CONFIG) == 10);
static_assert(sizeof(PACKET_CZ_CONTACTNPC) == 7);
static_assert(sizeof(PACKET_CZ_CREATE_CHATROOM) == 15);
static_assert(sizeof(PACKET_CZ_DELETE_FRIENDS) == 10);
static_assert(sizeof(PACKET_CZ_DISCONNECT_CHARACTER) == 6);
static_assert(sizeof(PACKET_CZ_EQUIPWIN_MICROSCOPE) == 6);
static_assert(sizeof(PACKET_CZ_GROUPINFO_CHANGE_V2) == 8);
static_assert(sizeof(PACKET_CZ_GUILD_NOTICE) == 186);
static_assert(sizeof(PACKET_CZ_INPUT_EDITDLG) == 10);
static_assert(sizeof(PACKET_CZ_INVENTORY_TAB) == 5);
static_assert(sizeof(PACKET_CZ_ITEM_CREATE_EX) == 102);
static_assert(sizeof(PACKET_CZ_ITEM_PICKUP2) == 6);
static_assert(sizeof(PACKET_CZ_JOIN_BABY) == 14);
static_assert(sizeof(PACKET_CZ_JOIN_COUPLE) == 14);
static_assert(sizeof(PACKET_CZ_JOIN_GUILD) == 10);
static_assert(sizeof(PACKET_CZ_MAIL_GET_ITEM) == 6);
static_assert(sizeof(PACKET_CZ_MAIL_RESET_ITEM) == 4);
static_assert(sizeof(PACKET_CZ_MEMORIALDUNGEON_COMMAND) == 6);
static_assert(sizeof(PACKET_CZ_MER_COMMAND) == 3);
static_assert(sizeof(PACKET_CZ_MOVETO_MAP) == 22);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_CART) == 8);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE) == 4);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE2) == 8);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_FROM_CART_TO_BODY) == 8);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_FROM_CART_TO_STORE) == 8);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_BODY2) == 8);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_CART) == 8);
static_assert(sizeof(PACKET_CZ_MOVE_ITEM_TO_PERSONAL) == 12);
static_assert(sizeof(PACKET_CZ_NOTIFY_ACTORINIT) == 2);
static_assert(sizeof(PACKET_CZ_PARTY_JOIN_REQ) == 26);
static_assert(sizeof(PACKET_CZ_PARTY_JOIN_REQ_ACK) == 7);
static_assert(sizeof(PACKET_CZ_PARTY_REQ_ACK_MASTER_TO_JOIN) == 11);
static_assert(sizeof(PACKET_CZ_PARTY_REQ_MASTER_TO_JOIN) == 10);
static_assert(sizeof(PACKET_CZ_PETEGG_INFO) == 4);
static_assert(sizeof(PACKET_CZ_PET_ACT) == 6);
static_assert(sizeof(PACKET_CZ_PING_LIVE) == 2);
static_assert(sizeof(PACKET_CZ_RECALL_GID) == 26);
static_assert(sizeof(PACKET_CZ_RECALL_SSO) == 6);
static_assert(sizeof(PACKET_CZ_REMOVE_AID_SSO) == 6);
static_assert(sizeof(PACKET_CZ_RENAME_MER) == 26);
static_assert(sizeof(PACKET_CZ_RENAME_PET) == 26);
static_assert(sizeof(PACKET_CZ_REQMAKINGITEM) == 18);
static_assert(sizeof(PACKET_CZ_REQUEST_ACT2) == 7);
static_assert(sizeof(PACKET_CZ_REQUEST_MOVE2) == 5);
static_assert(sizeof(PACKET_CZ_REQ_ADD_ITEM_RODEX) == 6);
static_assert(sizeof(PACKET_CZ_REQ_ADD_SWAP_EQUIPITEM) == 8);
static_assert(sizeof(PACKET_CZ_REQ_AGIT_INVESTMENT) == 3);
static_assert(sizeof(PACKET_CZ_REQ_ALLY_GUILD) == 14);
static_assert(sizeof(PACKET_CZ_REQ_BUY_FROMMC) == 6);
static_assert(sizeof(PACKET_CZ_REQ_CHANGECART) == 4);
static_assert(sizeof(PACKET_CZ_REQ_CLICK_TO_BUYING_STORE) == 6);
static_assert(sizeof(PACKET_CZ_REQ_DELETE_RELATED_GUILD) == 10);
static_assert(sizeof(PACKET_CZ_REQ_DELETE_RODEX) == 11);
static_assert(sizeof(PACKET_CZ_REQ_DESTROY_STORE_ASSISTANT) == 6);
static_assert(sizeof(PACKET_CZ_REQ_DISORGANIZE_GUILD) == 42);
static_assert(sizeof(PACKET_CZ_REQ_EMOTION_EXPANSION) == 6);
static_assert(sizeof(PACKET_CZ_REQ_ENTER_ROOM) == 14);
static_assert(sizeof(PACKET_CZ_REQ_EXCHANGE_ITEM) == 6);
static_assert(sizeof(PACKET_CZ_REQ_EXPEL_GROUP_MEMBER) == 30);
static_assert(sizeof(PACKET_CZ_REQ_EXPEL_MEMBER) == 26);
static_assert(sizeof(PACKET_CZ_REQ_GIVE_MANNER_BYNAME) == 26);
static_assert(sizeof(PACKET_CZ_REQ_GIVE_MANNER_POINT) == 9);
static_assert(sizeof(PACKET_CZ_REQ_GUILD_MENU) == 6);
static_assert(sizeof(PACKET_CZ_REQ_HOSTILE_GUILD) == 6);
static_assert(sizeof(PACKET_CZ_REQ_ITEMCOMPOSITION) == 6);
static_assert(sizeof(PACKET_CZ_REQ_ITEMCOMPOSITION_LIST) == 4);
static_assert(sizeof(PACKET_CZ_REQ_ITEMIDENTIFY) == 4);
static_assert(sizeof(PACKET_CZ_REQ_ITEMREPAIR2) == 26);
static_assert(sizeof(PACKET_CZ_REQ_JOIN_BABY) == 6);
static_assert(sizeof(PACKET_CZ_REQ_JOIN_COUPLE) == 6);
static_assert(sizeof(PACKET_CZ_REQ_JOIN_GUILD) == 14);
static_assert(sizeof(PACKET_CZ_REQ_JOIN_GUILD2) == 26);
static_assert(sizeof(PACKET_CZ_REQ_MAIL_RETURN) == 30);
static_assert(sizeof(PACKET_CZ_REQ_MAKE_GUILD) == 30);
static_assert(sizeof(PACKET_CZ_REQ_MAKINGARROW) == 6);
static_assert(sizeof(PACKET_CZ_REQ_MAKINGITEM) == 8);
static_assert(sizeof(PACKET_CZ_REQ_MOVE_GUILD_AGIT) == 3);
static_assert(sizeof(PACKET_CZ_REQ_NEXT_SCRIPT) == 6);
static_assert(sizeof(PACKET_CZ_REQ_OPEN_MEMBER_INFO) == 6);
static_assert(sizeof(PACKET_CZ_REQ_OPEN_WRITE_RODEX) == 26);
static_assert(sizeof(PACKET_CZ_REQ_RANKING) == 4);
static_assert(sizeof(PACKET_CZ_REQ_READ_RODEX) == 11);
static_assert(sizeof(PACKET_CZ_REQ_REMOVE_RODEX_ITEM) == 6);
static_assert(sizeof(PACKET_CZ_REQ_REMOVE_SWQP_EQUIPITEM) == 4);
static_assert(sizeof(PACKET_CZ_REQ_ROLE_CHANGE) == 30);
static_assert(sizeof(PACKET_CZ_REQ_STATUS_GM) == 26);
static_assert(sizeof(PACKET_CZ_REQ_SWAP_EQUIPITEM_1_ON_1) == 4);
static_assert(sizeof(PACKET_CZ_REQ_TAKEOFF_EQUIP) == 4);
static_assert(sizeof(PACKET_CZ_REQ_WEAPONREFINE) == 6);
static_assert(sizeof(PACKET_CZ_REQ_WEAR_EQUIP_V5) == 8);
static_assert(sizeof(PACKET_CZ_RESET_SKILL) == 3);
static_assert(sizeof(PACKET_CZ_RESTART) == 3);
static_assert(sizeof(PACKET_CZ_SELECTAUTOSPELL) == 6);
static_assert(sizeof(PACKET_CZ_SELECTCART) == 7);
static_assert(sizeof(PACKET_CZ_SELECT_PETEGG) == 4);
static_assert(sizeof(PACKET_CZ_SELECT_WARPPOINT) == 20);
static_assert(sizeof(PACKET_CZ_SE_CASHSHOP_OPEN_V2) == 6);
static_assert(sizeof(PACKET_CZ_SHIFT) == 26);
static_assert(sizeof(PACKET_CZ_SKILL_SELECT_RESPONSE) == 8);
static_assert(sizeof(PACKET_CZ_STATUS_CHANGE) == 5);
static_assert(sizeof(PACKET_CZ_TRYCAPTURE_MONSTER) == 6);
static_assert(sizeof(PACKET_CZ_TRYCOLLECTION) == 6);
static_assert(sizeof(PACKET_CZ_UNINSTALLATION) == 3);
static_assert(sizeof(PACKET_CZ_UPGRADE_SKILLLEVEL) == 4);
static_assert(sizeof(PACKET_CZ_USE_ITEM2) == 8);
static_assert(sizeof(PACKET_CZ_USE_SKILL_TOGROUND3) == 11);
static_assert(sizeof(PACKET_CZ_USE_SKILL_TOGROUND_WITHTALKBOX2) == 31);
#pragma pack(push, 1)
struct OpenStoreEntry {
  /* 0000 */ std::uint16_t index;
  /* 0002 */ std::uint16_t amount;
  /* 0004 */ std::uint32_t price;
};

struct OpenStorePacket {
  /* 0000 */ std::uint16_t packetId;
  /* 0002 */ std::int16_t length;
  /* 0004 */ char title[80];
  /* 0054 */ unsigned char open;
  /* 0055 */ OpenStoreEntry entries[245];
};

struct BuyingStoreEntry {
  /* 0000 */ std::int32_t itemId;
  /* 0004 */ std::uint16_t count;
  /* 0006 */ std::int32_t price;
};

struct AssistantBuyingPacket {
  /* 0000 */ std::uint16_t packetId;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::int32_t limitZeny;
  /* 0008 */ std::int32_t reserved;
  /* 000C */ char title[80];
  /* 005C */ std::int16_t column;
  /* 005E */ std::int16_t row;
  /* 0060 */ BuyingStoreEntry entries[195];
};

struct AssistantVendingPacket {
  /* 0000 */ std::uint16_t packetId;
  /* 0002 */ std::int16_t length;
  /* 0004 */ char title[80];
  /* 0054 */ std::int16_t column;
  /* 0056 */ std::int16_t row;
  /* 0058 */ OpenStoreEntry entries[245];
};
#pragma pack(pop)

static_assert(sizeof(GameModeReplayPacket) == 0xFE);
static_assert(sizeof(GameModeTextRecord) == 0x190);
static_assert(offsetof(GameModeTextRecord, buffer) == 0x1E);
static_assert(sizeof(OpenStoreEntry) == 8);
static_assert(offsetof(OpenStorePacket, entries) == 85);
static_assert(sizeof(OpenStorePacket) == 0x7FD);
// GLOBAL: gl_24661
std::vector<ActiveSkillEffect> g_activeSkillEffects;

// OFFSET: 0x00CCF480
// FUNCTION: fn_21242
void CGameMode::AddPendingItemPickup(int value) {
  this->pickupReqItemNaidList.push_back(value);
}

// OFFSET: 0x00CCF530
// FUNCTION: fn_21243
bool CGameMode::IsOverWeight(bool notify) {
  int maxWeight = g_session.m_maxWeight;
  if (maxWeight < 1) {
    maxWeight = 1;
  }

  if (g_session.m_weight * 100 / maxWeight >= 90) {
    if (notify) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_ATTACK_OVERWEIGHT)), 255, 0, 0, 0);
    }

    return true;
  }

  return false;
}

// OFFSET: 0x00CCFCF0
// FUNCTION: fn_21247
__declspec(noinline) void CGameMode::CompleteGuildMemberStatusLookup(std::uint32_t id, const std::string& text) {
  auto it = this->guildMemberStatusCache.find(id);
  if (it != this->guildMemberStatusCache.end()) {
    this->SendMsg(MM_GUILD_MEMBER_STATUS_CHANGE, reinterpret_cast<int>(text.c_str()), it->second, 0, 0);
    this->guildMemberStatusCache.erase(it);
  }
}

// OFFSET: 0x00CD52F0
// FUNCTION: fn_21279
int CGameMode::GetSkillAttackRange(int id, int level) {
  if (id == TARGET_SELECTION_SKILL_CAPTURE) {
    return 5;
  }

  int range = 1;
  CSkillInfo skill = g_session.LookupSkill(id);
  if (!skill.available) {
    skill = g_session.m_skillBundle.Pending(id);
    level = skill.level;
    if (!skill.available) {
      return range;
    }
  }

  const int skillRange = skill.range;
  {
    int reduction = 0;
    g_session.m_hotkeyScript->Call("GetSkillAttackRange", "ddd>dd", id, level, skill.level, &range, &reduction);
    range += skillRange - reduction;
  }
  return range;
}

// OFFSET: 0x00CD35C0
// FUNCTION: fn_46336
int CGameMode::TerrainCellType(int column, int row) const {
  const TerrainHeightCell* cell = this->scene->terrain->CellAt(column, row);
  return cell ? cell->type : TERRAIN_CELL_BLOCKED;
}

// OFFSET: 0x00CD54D0
// FUNCTION: fn_21280
int CGameMode::TerrainHeight() const {
  if (!this->scene || !this->scene->terrain) {
    return 0;
  }

  return this->scene->terrain->height;
}

// OFFSET: 0x00CD54F0
// FUNCTION: fn_21281
int CGameMode::TerrainWidth() const {
  if (!this->scene || !this->scene->terrain) {
    return 0;
  }

  return this->scene->terrain->width;
}

// OFFSET: 0x00CD5510
// FUNCTION: fn_21282
void CGameMode::PlayerCell(int* column, int* row) const {
  const auto* player = static_cast<const CRenderObject*>(this->scene->player);
  this->WorldCell(player->placement.position.x, player->placement.position.z, *column, *row);
}

// OFFSET: 0x00CD5550
// FUNCTION: fn_21283
std::string CGameMode::LocationText() {
  char text[120];
  std::memset(text, 0, sizeof(text));
  int column;
  int row;
  const auto* player = static_cast<const CRenderObject*>(this->scene->player);
  this->WorldCell(player->placement.position.x, player->placement.position.z, column, row);
  std::string name = this->mapName;
  if (name.size() > 4) {
    name.resize(name.size() - 4);
  }

  std::sprintf(text, "Location: %s ( %d , %d )", name.c_str(), column, row);
  std::string result(text);
  return result;
}

// OFFSET: 0x00CD5780
// FUNCTION: fn_49020
bool CGameMode::HasPetFriendlyNoticeId(std::uint32_t id) {
  return this->petFriendlyNoticeIds.end() != this->petFriendlyNoticeIds.find(id);
}

// OFFSET: 0x00CD5800
// FUNCTION: fn_21284
bool CGameMode::HasInventoryItem(int id) {
  const ITEM_INFO item = g_session.LookupClientItem(id, 0);
  return item.itemIndex > 0 && item.quantity > 0;
}

// OFFSET: 0x00CD58B0
// FUNCTION: fn_21285
bool CGameMode::HasResurrectionItem() {
  ITEM_INFO item = g_session.LookupClientItem(7621, 0);
  const CWorld* world = this->scene;
  if (world->isPKZone || world->isSiegeMode || world->isEventPVPMode) {
    return false;
  }

  if (item.itemIndex > 0 && item.quantity > 0) {
    return true;
  }

  item = g_session.LookupClientItem(6833, 0);
  if (item.itemIndex > 0 && item.quantity > 0) {
    return true;
  }

  item = g_session.LookupClientItem(6316, 0);
  if (item.itemIndex > 0 && item.quantity > 0) {
    return true;
  }

  item = g_session.LookupClientItem(6293, 0);
  if (item.itemIndex > 0 && item.quantity > 0) {
    return true;
  }

  item = g_session.LookupClientItem(25310, 0);
  return item.itemIndex > 0 && item.quantity > 0;
}

// OFFSET: 0x00CD5CD0
// FUNCTION: fn_21287
void CGameMode::SendMousePointerState(int value) {
  if (this->mousePointer) {
    this->mousePointer->SendMsg(nullptr, AM_HIDEMOUSE, value, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00CECE00
// FUNCTION: fn_21360
void CGameMode::ClearGroundAlphaCheck() {
  this->checkGroundAlpha = 0;
}

// OFFSET: 0x00CECE10
// FUNCTION: fn_21361
void CGameMode::SetDragIds(int source, int id) {
  if (id != -1) {
    this->drag.source = source;
    this->drag.id = static_cast<std::uint32_t>(id);
  }
}

// OFFSET: 0x00CED190
// FUNCTION: fn_21363
__declspec(noinline) void CGameMode::UpdatePetFriendlyNoticeIds(std::uint32_t id, bool add) {
  if (add == true) {
    this->petFriendlyNoticeIds.insert(id);
  } else {
    this->petFriendlyNoticeIds.erase(id);
  }
}

// OFFSET: 0x00CF0070
// FUNCTION: fn_21410
const char* UIWindowMgr::ChatInputText() {
  return this->chatInputText.c_str();
}

// OFFSET: 0x00CF0320
// FUNCTION: fn_21412
CPlayer* CGameMode::Player() {
  if (!this->scene) {
    return nullptr;
  }
  return this->scene->player;
}

// OFFSET: 0x00CF0330
// FUNCTION: fn_21413
MinimapMarker* CGameMode::FindMinimapMarker(std::uint32_t key) {
  const auto it = this->minimapMarkers.find(key);
  if (it == this->minimapMarkers.end()) {
    return nullptr;
  }
  return &it->second;
}

// OFFSET: 0x00CF05E0
// FUNCTION: fn_21415
std::string CGameMode::GetMapResource(unsigned int index) {
  const MapResourceList& resources = this->mapResources;
  if (resources.first != resources.last && index <= static_cast<unsigned int>(resources.last - resources.first)) {
    return resources.first[index];
  }

  return "";
}

// OFFSET: 0x00CF06B0
// FUNCTION: fn_21416
float CGameMode::CameraDesiredYaw() {
  if (!this->camera) {
    return 0.0f;
  }
  return this->camera->camera.desiredYaw;
}

// OFFSET: 0x00CF06D0
// FUNCTION: fn_45499
int ConfirmGameModeActionB8() {
  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_HOMUN_AUTO_FEEDING_BY_ITEMACTION)), 0xFF, 0, 0, 0);
    return 0;
  }
  g_modeMgr.currentMode->SendMsg(MM_COMMAND_HOMUN, 1, 0, 0, 0);
  return 0;
}

// OFFSET: 0x00CF0380
// FUNCTION: fn_21414
std::string CGameMode::GetActiveSkillEffectTimeText(int skillId, int* activeSkillId) {
  std::string output;
  *activeSkillId = skillId;

  for (auto it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end(); ++it) {
    const ActiveSkillEffect& effect = *it;
    const int effectId = static_cast<int>(effect.id);
    if (skillId != (effectId == 0x2A ? 0x0C : effectId)) {
      continue;
    }

    *activeSkillId = effectId;
    const std::uint32_t expiration = effect.expiration;
    if (expiration == 999999 || expiration == 0) {
      break;
    }

    int remainingSeconds;
    if (g_replayAnimationScaling != 0) {
      const int remainingMilliseconds = static_cast<int>(expiration) - static_cast<int>(Replay::Instance().elapsed);
      if (remainingMilliseconds < 1000) {
        remainingSeconds = 0;
      } else {
        remainingSeconds = remainingMilliseconds / 1000;
      }
    } else {
      remainingSeconds = static_cast<int>((expiration - timeGetTime()) / 1000);
    }

    char buffer[100];
    const int hours = remainingSeconds / 3600;
    if (hours != 0) {
      std::sprintf(buffer, "%d %s", hours, LookupMessage(MSI_TIME));
      output = buffer;
    }

    const int remainder = remainingSeconds - hours * 3600;
    const auto divide = [&remainder](int divisor) { return std::pair<int, int>(remainder / divisor, remainder % divisor); };
    const auto [minutes, seconds] = divide(60);
    if (minutes != 0) {
      std::sprintf(buffer, " %d %s", minutes, LookupMessage(MSI_MINUTE));
      output = output + buffer;
    }
    if (seconds != 0) {
      std::sprintf(buffer, " %d %s", seconds, LookupMessage(MSI_SECOND));
      output = output + buffer;
    }

    break;
  }

  return output;
}

// OFFSET: 0x00CF0A80
// FUNCTION: fn_21420
bool CGameMode::IsActiveSkillEffectId(std::uint32_t id) {
  if (this->IsExcludedSkillEffectId(id)) {
    return false;
  }

  for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
    if (effect.id == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00D07720
// FUNCTION: fn_21582
int CGameMode::IsExcludedSkillEffectId(std::uint32_t id) {
  return id == 0x28 || id == 0x2A;
}

// OFFSET: 0x00D07740
// FUNCTION: fn_21583
int CGameMode::SubD07740(int id, int defaultResult) {
  switch (id) {
  case JT_BARD:
  case JT_BARD_H:
  case JT_BARD_B:
  case JT_MINSTREL:
  case JT_MINSTREL_H:
  case JT_MINSTREL_B:
  case JT_TROUBADOUR:
    return 1;
  case JT_DANCER:
  case JT_DANCER_H:
  case JT_DANCER_B:
  case JT_WANDERER:
  case JT_WANDERER_H:
  case JT_WANDERER_B:
  case JT_TROUVERE:
    return 0;
  }

  return defaultResult;
}

// OFFSET: 0x00CEB8E0
// FUNCTION: fn_21352
void CGameMode::RecordChatRoomSettings() {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

  GameModeTextRecord record;
  std::memset(record.buffer, 0, sizeof(record.buffer));
  GameModeTextRecordHeader header;
  header.type = ReplayUiRecordHeader(REPLAY_UI_CHATROOM_SETTINGS);
  header.length = static_cast<std::int16_t>(this->chatRoom.title.size() + sizeof(GameModeTextRecordHeader) + this->chatRoom.password.size());
  header.firstLength = static_cast<int>(this->chatRoom.title.size());
  header.secondLength = static_cast<int>(this->chatRoom.password.size());
  header.roomOptionA = this->chatRoom.type;
  header.roomOptionB = this->chatRoom.memberCount;
  header.roomOptionC = this->chatRoom.memberLimit;
  header.roomOptionD = this->chatRoom.id;
  record.header = header;

  std::memcpy(record.buffer, this->chatRoom.title.data(), header.firstLength);
  std::memcpy(record.buffer + header.firstLength, this->chatRoom.password.data(), header.secondLength);
  Replay::Instance().Record(header.length, &record, REPLAY_PACKET_TIME_CURRENT, 0);
}

// INLINED
__forceinline std::vector<unsigned char> MakeEmptyChunk(std::int16_t type) {
  std::vector<unsigned char> chunk(sizeof(ReplayTaggedRecordHeader), 0);
  auto* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
  header->id = type;
  header->bytes = 0;
  return chunk;
}

// INLINED
template <class Record>
__forceinline std::vector<unsigned char> MakeRecordChunk(std::int16_t type, Record value) {
  std::vector<unsigned char> chunk(sizeof(ReplayTaggedRecordHeader) + sizeof(Record));
  auto* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
  header->id = type;
  header->bytes = sizeof(Record);
  *reinterpret_cast<Record*>(chunk.data() + sizeof(ReplayTaggedRecordHeader)) = value;
  return chunk;
}

// INLINED
template <class Record>
__forceinline std::vector<unsigned char> MakeFilledRecordChunk(std::int16_t type, const Record& value) {
  std::vector<unsigned char> chunk(sizeof(ReplayTaggedRecordHeader) + sizeof(Record), 0);
  auto* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
  header->id = type;
  header->bytes = sizeof(Record);
  *reinterpret_cast<Record*>(chunk.data() + sizeof(ReplayTaggedRecordHeader)) = value;
  return chunk;
}

// INLINED
template <class Element>
__forceinline std::vector<unsigned char> MakeDataChunk(std::int16_t type, const std::vector<Element>& payload) {
  std::vector<unsigned char> chunk(payload.size() + sizeof(ReplayTaggedRecordHeader), 0);
  auto* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
  header->id = type;
  header->bytes = payload.size();
  if (payload.size() != 0) {
    const Element* source = payload.data();
    std::memcpy(chunk.data() + sizeof(ReplayTaggedRecordHeader), source, payload.size());
  }
  return chunk;
}

// INLINED
__forceinline void AppendChunk(std::vector<unsigned char>& data, const std::vector<unsigned char>& chunk) {
  data.insert(data.end(), chunk.begin(), chunk.end());
}

// OFFSET: 0x00CEC6A0
// FUNCTION: fn_21356
unsigned CGameMode::ReadReplayGroundSkills(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return 0xFFFFFFFFu;
  }

  ReplayTaggedRecordHeader header;
  header.Clear();
  header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_GROUND_SKILLS_BEGIN != header.id) {
    offset = 0xFFFFFFFFu;
  } else {
    while (data.size() > offset) {
      header.Clear();
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data() + offset);
      offset += 6;

      switch (header.id) {
      case REPLAY_CHUNK_GROUND_SKILLS_ENTRY: {
        std::vector<unsigned char> record(0x10, 0);
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->Zc_Skill_Entry(record.data());
        break;
      }
      case REPLAY_CHUNK_GROUND_SKILLS_ENTRY2: {
        std::vector<unsigned char> record(0x61, 0);
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->Zc_Skill_Entry2(record.data());
        break;
      }
      case REPLAY_CHUNK_GROUND_SKILLS_END:
        return offset;
      default:
        offset += header.bytes;
        break;
      }
    }
  }

  return offset;
}

// OFFSET: 0x00CEFE50
// FUNCTION: fn_21407
void UIWindowMgr::ClearChatInputText() {
  this->chatInputText.assign("", 0);
}

// GLOBAL: gl_24846
int g_followUpdateTick;

// GLOBAL: gl_24847
int g_followLostTick;

// OFFSET: 0x00CECB60
// FUNCTION: fn_21358
void CGameMode::SetFollowTicks(int updateTick, int lostTick) {
  g_followUpdateTick = updateTick != -1 ? updateTick : g_followUpdateTick;
  g_followLostTick = lostTick != -1 ? lostTick : g_followLostTick;
}

// OFFSET: 0x00CF0AC0
// FUNCTION: fn_21421
bool CGameMode::IsMenuWindowOpen() const {
  return g_windowMgr.LookupWindow(WID_LAPINEBOXWND) != nullptr || g_windowMgr.LookupWindow(WID_LAPINEUPGRADEBOXWND) != nullptr ||
         g_windowMgr.LookupWindow(WID_ITEMREFORMWND) != nullptr || g_windowMgr.LookupWindow(WID_ENCHANTUI) != nullptr ||
         g_windowMgr.LookupWindow(WID_RUNESYSTEMWND) != nullptr;
}

// OFFSET: 0x00CF0B30
// FUNCTION: fn_21422
bool CGameMode::ShowRestrictedNotice(int grade) {
  if (g_serviceMode == ServerInstantEvent || g_serviceType == ServiceGermany || grade < 2) {
    return false;
  }

  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_SAME_SENTANCE)), 255, 0, 0, 0);
  g_windowMgr.chatInputText.assign("", 0);
  return true;
}

int ConfirmGameModeAction96();
// INLINED
static __forceinline void PushChatNotice(const char* text, int color, int type) {
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), color, type, 0, 0);
}

// OFFSET: 0x00CF10B0
// FUNCTION: fn_45487
int CGameMode::SendMsg(int event, int argument1, int argument2, int argument3, int argument4) {
  std::uint16_t header[2];
  std::int16_t entry[2];
  switch (event) {
  case MM_QUAKE: {
    if (!g_serviceOptions.Get(TT_QUAKE_ON_OFF)) {
      break;
    }
    if (argument1 == CAMERA_SHAKE_SHORT) {
      this->camera->Start(1, CAMERA_SHAKE_SHORT, 1.0f, 0.24f, 0.2f);
    } else if (argument1 >= 650) {
      this->camera->Start(1, argument1, 1.0f, 0.24f, 0.2f);
    } else {
      this->camera->Start(1, CAMERA_SHAKE_DEFAULT, 1.0f, 0.24f, 0.2f);
    }
    break;
  }
  case MM_SETQUAKEINFO:
      this->camera->SetAmplitudes(*reinterpret_cast<const float*>(argument1), *reinterpret_cast<const float*>(argument2), *reinterpret_cast<const float*>(argument3));
    break;
  case MM_SHOW_IMAGE: {
    const std::string text(reinterpret_cast<const char*>(argument1));
    this->miniMapIllustration.id = argument2;
    this->miniMapIllustration.text = text;
    if (text.empty() && argument2 == ILLUSTRATION_CLEAR && argument3 == 0) {
      this->miniMapIllustration.id = ILLUSTRATION_MULTI_RESTORE;
    }
    LowercaseText(this->miniMapIllustration.text);
    if (this->miniMapIllustration.text.find(".bmp") == std::string::npos && this->miniMapIllustration.text.find(".png") == std::string::npos) {
      this->miniMapIllustration.text.append(".bmp", 4);
    }
    this->UpdateMiniMapTooltip();
    break;
  }
  case MM_GET_SKILL_USE_LEVEL:
    return this->skillUseLevel;
  case MM_GET_SKILL_USE_TYPE:
    return this->skillUseType;
  case MM_USESKILL_LEVEL_MINUS: {
    if (CSkillInfo::UsesLevel(this->skillId)) {
      const CSkillInfo skill = g_session.m_skillBundle.Lookup(this->skillId);
      if (skill.available != 0) {
        this->skillUseLevel -= argument1;
        if (this->skillUseLevel > skill.level) {
          this->skillUseLevel = skill.level;
        }
        if (this->skillUseLevel <= 0) {
          this->skillUseLevel = 1;
        }
      }
    }
    break;
  }
  case MM_USESKILL_LEVEL_PLUS: {
    if (CSkillInfo::UsesLevel(this->skillId)) {
      CSkillInfo skill = g_session.m_skillBundle.Lookup(this->skillId);
      if (skill.available) {
        this->skillUseLevel += argument1;
        if (this->skillUseLevel > skill.level) {
          this->skillUseLevel = skill.level;
        }
        if (this->skillUseLevel <= 0) {
          this->skillUseLevel = 1;
        }
      }
    }
    break;
  }
  case MM_MAKE_SKILL_USED_MSG: {
    int allowed = 1;
    if (argument3 < 0 || argument1 < 0) {
      allowed = 0;
    }
    switch (argument1) {
    case MC_IDENTIFY:
    case MC_VENDING:
    case TF_HIDING:
    case AS_CLOAKING:
    case ST_CHASEWALK:
    case GC_CLOAKINGEXCEED:
    case RA_CAMOUFLAGE:
    case SC_INVISIBILITY:
    case SR_CRESCENTELBOW_AUTOSPELL:
    case ALL_BUYING_STORE:
    case KO_YAMIKUMO:
    case ABC_CHAIN_REACTION_SHOT_ATK:
    case ABC_FROM_THE_ABYSS_ATK:
      allowed = 0;
      break;
    }
    CGameActor* actor = reinterpret_cast<CGameActor*>(argument2);
    if (g_session.IsMonsterActor(actor) == 1) {
      allowed = 1;
    }
    if (actor == nullptr || !allowed) {
      break;
    }
    char text[64];
    char skillName[64];
    const bool callPartner = argument1 == WE_CALLPARTNER;
    if (argument1 == WE_MALE || argument1 == WE_FEMALE) {
      const std::string actorName = g_modeMgr.GetGameMode()->ActorName(argument3);
      std::strcpy(text, actorName.c_str());
      std::strcpy(skillName, CSkillInfo::DisplayName(argument1));
      if (g_serviceType == ServiceKorea) {
        std::strcat(skillName, " \xA2\xBD");
      }
      std::strcat(text, " !!  ");
      std::strcat(text, LookupMessage(MSI_LOVE_SKILL));
      const int address = reinterpret_cast<int>(text);
      actor->SendMsg(nullptr, AM_CHAT, address, 0, 0, 0, 0, 0);
      break;
    } else if (callPartner) {
      wsprintfA(text, "%s", this->coupleName);
      std::strcpy(skillName, CSkillInfo::DisplayName(argument1));
      if (g_serviceType == ServiceKorea) {
        std::strcat(skillName, " \xA2\xBD");
      }
      std::strcat(text, " !!  ");
      std::strcat(text, skillName);
      const int address = reinterpret_cast<int>(text);
      actor->SendMsg(nullptr, AM_CHAT, address, 0, 0, 0, 0, 0);
      break;
    }
    if (argument1 == DC_SCREAM || argument1 == BA_FROSTJOKER || argument1 == ITEM_ENCHANTARMS ||
        (g_session.IsMonsterActor(actor) == 1 && actor->render.visible == 0)) {
      break;
    }
    std::strcpy(skillName, CSkillInfo::DisplayName(argument1));
    std::strcat(skillName, " !!");
    const int address = reinterpret_cast<int>(skillName);
    actor->SendMsg(nullptr, AM_CHAT, address, 0, 0, 0, 0, 0);
    break;
  }
  case MM_TOGGLE_PLAYERGAGE: {
    if (this->playerGaugeWindow != nullptr) {
      g_windowMgr.Schedule(this->playerGaugeWindow);
      this->playerGaugeWindow = nullptr;
    } else {
      this->playerGaugeWindow = new UIPlayerGage;
      this->playerGaugeWindow->SetFirstValues([] { return static_cast<std::int64_t>(g_session.hp); }, [] { return static_cast<std::int64_t>(g_session.maxHp); });
      this->playerGaugeWindow->SetSecondValues([] { return static_cast<std::int64_t>(g_session.m_sp); }, [] { return static_cast<std::int64_t>(g_session.m_maxSp); });
      if (g_session.IsTreeGroupThree(g_session.GetDisplayJob()) == true) {
        this->playerGaugeWindow->SetFourthValues(
          [] { return static_cast<std::int64_t>(g_session.GetTraitStat(0xE8)); }, [] { return static_cast<std::int64_t>(g_session.GetTraitStat(0xE9)); }
        );
        this->playerGaugeWindow->SetSize(60, 13);
        CGameActor* player = this->scene->player;
        const int y = static_cast<int>(static_cast<float>(ScaleByScreenHeight(12)) * player->render.distanceScale + static_cast<float>(player->render.screenY));
        this->playerGaugeWindow->Move(player->render.screenX - 30, y);
        g_windowMgr.AddRenderedFront(this->playerGaugeWindow);
      } else {
        this->playerGaugeWindow->SetFourthValues(nullptr, nullptr);
        this->playerGaugeWindow->SetSize(60, 9);
        CGameActor* player = this->scene->player;
        const int y = static_cast<int>(static_cast<float>(ScaleByScreenHeight(12)) * player->render.distanceScale + static_cast<float>(player->render.screenY));
        this->playerGaugeWindow->Move(player->render.screenX - 30, y);
        g_windowMgr.AddRenderedFront(this->playerGaugeWindow);
      }
    }
    break;
  }
  case MM_REFRESH_PLAYERGAGE: {
    if (this->playerGaugeWindow == nullptr)
      break;
    this->playerGaugeWindow->SetFirstValues([] { return static_cast<std::int64_t>(g_session.hp); }, [] { return static_cast<std::int64_t>(g_session.maxHp); });
    this->playerGaugeWindow->SetSecondValues([] { return static_cast<std::int64_t>(g_session.m_sp); }, [] { return static_cast<std::int64_t>(g_session.m_maxSp); });
    if (g_session.IsTreeGroupThree(g_session.GetDisplayJob()) == true) {
      this->playerGaugeWindow->SetFourthValues(
        [] { return static_cast<std::int64_t>(g_session.GetTraitStat(0xE8)); }, [] { return static_cast<std::int64_t>(g_session.GetTraitStat(0xE9)); }
      );
      this->playerGaugeWindow->Resize(60, 13);
    } else {
      this->playerGaugeWindow->SetFourthValues(nullptr, nullptr);
      this->playerGaugeWindow->Resize(60, 9);
    }
    CPlayer* player = this->scene->player;
    const int y = static_cast<int>(static_cast<float>(ScaleByScreenHeight(12)) * player->render.distanceScale + static_cast<float>(player->render.screenY));
    this->playerGaugeWindow->Move(player->render.screenX - 30, y);
    break;
  }
  case MM_REQ_SELL: {
    const int count = g_session.GetNumStorageItems();
    argument2 = static_cast<int>(4U + static_cast<std::uint32_t>(count) * 4U);
    if (static_cast<std::uint32_t>(argument2) > 0x800) {
      break;
    }
    unsigned char packet[0x800];
    header[0] = ID_CZ_PC_SELL_ITEMLIST;
    header[1] = static_cast<std::uint16_t>(argument2);
    std::memcpy(packet, header, sizeof(header));
    for (int i = 0; i < count; ++i) {
      const ITEM_INFO item = g_session.GetStorageItemInfoBySequence(i);
      header[1] = static_cast<std::uint16_t>(item.quantity);
      header[0] = static_cast<std::uint16_t>(item.itemIndex);
      std::memcpy(packet + 4 + i * 4, header, sizeof(header));
    }
    if (count != 0 && this->isPlayerDead == 0) {
      GetRagConnection().Send(static_cast<std::int16_t>(argument2), packet);
    }
    g_session.ClearTradeItems();
    g_windowMgr.CloseWindow(WID_CHOOSESELLBUYWND);
    g_windowMgr.CloseWindow(WID_ITEMSHOPWND);
    g_windowMgr.CloseWindow(WID_ITEMSELLWND);
    break;
  }
  case MM_ITEMLISTWIN_RES: {
    const int count = g_session.GetNumStorageItems();
    const std::uint32_t length = 12U + static_cast<std::uint32_t>(count) * 4U;
    if (length > 0x800) {
      break;
    }
    unsigned char packet[0x800];
    const std::uint16_t packetLength = static_cast<std::uint16_t>(length);
    const std::uint16_t header[2] = {ID_CZ_ITEMLISTWIN_RES, packetLength};
    const int flag = 1;
    std::memcpy(packet, header, sizeof(header));
    std::memcpy(packet + 4, &argument1, sizeof(argument1));
    std::memcpy(packet + 8, &flag, sizeof(flag));
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetStorageItemInfoBySequence(index);
      std::int16_t entry[2];
      entry[0] = static_cast<std::int16_t>(item.itemIndex);
      entry[1] = static_cast<std::int16_t>(item.quantity);
      std::memcpy(packet + 12 + index * 4, entry, sizeof(entry));
    }
    if (count != 0) {
      GetRagConnection().Send(static_cast<std::int16_t>(packetLength), packet);
    }
    g_session.ClearTradeItems();
    break;
  }
  case MM_CANCEL_ITEMLISTWIN: {
    const PACKET_CZ_ITEMLISTWIN_RES packet{ID_CZ_ITEMLISTWIN_RES, 12, static_cast<std::uint32_t>(argument1), 0};
    GetRagConnection().Send(packet.packetLength, &packet);
    g_session.ClearTradeItems();
    break;
  }
  case MM_REQ_PURCHASE: {
    const int count = g_session.GetNumPurchaseItems();
    const std::uint32_t length = 4U + static_cast<std::uint32_t>(count) * 6U;
    if (length > 0x800) {
      break;
    }
    unsigned char packet[0x800];
    header[1] = static_cast<std::uint16_t>(length);
    header[0] = ID_CZ_PC_PURCHASE_ITEMLIST;
    std::memcpy(packet, header, sizeof(header));
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(index);
      PACKET_CZ_PC_PURCHASE_ITEMLIST_sub entry;
      entry.count = static_cast<std::uint16_t>(item.quantity);
      entry.itemId = std::atoi(item.itemId.c_str());
      std::memcpy(packet + 4 + index * sizeof(entry), &entry, sizeof(entry));
    }
    if (count != 0 && this->isPlayerDead == 0) {
      GetRagConnection().Send(static_cast<std::int16_t>(header[1]), packet);
    }
    g_session.ClearTradeItems();
    g_windowMgr.CloseWindow(WID_CHOOSESELLBUYWND);
    g_windowMgr.CloseWindow(WID_ITEMSHOPWND);
    g_windowMgr.CloseWindow(WID_ITEMPURCHASEWND);
    break;
  }
  case MM_NPC_TRADE_QUIT: {
    const std::uint16_t packet[1] = {ID_CZ_NPC_TRADE_QUIT};
    GetRagConnection().Send(2, packet);
    break;
  }
  case MM_RELEASE_QUEST:
    this->isOnQuest = 0;
    if (argument1 == 0 && g_windowMgr.choose3Wnd != nullptr) {
      g_windowMgr.choose3Wnd->SendMsg(nullptr, UM_CANCEL_NPC_CHOICE, 0, 0, 0, 0);
      g_windowMgr.CloseWindow(WID_CHOOSEWND);
    }
    if (g_windowMgr.sayDialogWnd != nullptr) {
      if (CGameMode* mode = g_modeMgr.GetGameMode()) {
        mode->SendMsg(MM_CLOSE_DIALOG, 0, 0, 0, 0);
      }
    }
    g_windowMgr.CloseWindow(WID_CHOOSESELLBUYWND);
    g_windowMgr.CloseWindow(WID_ITEMSHOPWND);
    g_windowMgr.CloseWindow(WID_ITEMPURCHASEWND);
    g_windowMgr.CloseWindow(WID_ITEMSELLWND);
    g_windowMgr.CloseWindow(WID_MERCHANTITEMSHOPWND);
    g_windowMgr.CloseWindow(WID_MERCHANTITEMPURCHASEWND);
    g_windowMgr.CloseWindow(WID_ITEMCOLLECTIONWND);
    g_windowMgr.CloseWindow(WID_ITEMPARAMCHANGEDISPLAYWND);
    g_windowMgr.CloseWindow(WID_MERCHANTITEMSHOPWND_MODE_1);
    g_windowMgr.CloseWindow(WID_MERCHANTITEMPURCHASEWND_MODE_1);
    g_windowMgr.CloseWindow(WID_MERCHANTMIRRORITEMWND_MODE_2);
    g_windowMgr.CloseWindow(WID_PARAITEMSHOPWND);
    g_windowMgr.CloseWindow(WID_PARARESULTWND);
    g_windowMgr.CloseWindow(WID_PARAITEMPURCHASEWND);
    g_windowMgr.CloseWindow(WID_BARTERMARKETWND);
    g_windowMgr.CloseWindow(WID_BARTERITEMPURCHASEWND);
    g_windowMgr.CloseWindow(WID_EXPANDEDBARTERMARKETWND);
    g_windowMgr.CloseWindow(WID_EXPANDEDBARTERITEMPURCHASEWND);
    this->SendMsg(MM_SHOW_IMAGE, reinterpret_cast<int>(""), ILLUSTRATION_CLEAR, 0, 0);
    break;
  case MM_RELEASE_QUEST_SH:
    this->isOnQuest = 0;
    g_windowMgr.CloseWindow(WID_MERCHANTITEMSHOPWND);
    g_windowMgr.CloseWindow(WID_MERCHANTITEMPURCHASEWND);
    g_windowMgr.CloseWindow(WID_ITEMCOLLECTIONWND);
    g_windowMgr.CloseWindow(WID_MERCHANTITEMSHOPWND_MODE_1);
    g_windowMgr.CloseWindow(WID_MERCHANTITEMPURCHASEWND_MODE_1);
    g_windowMgr.CloseWindow(WID_MERCHANTMIRRORITEMWND_MODE_2);
    break;
  case MM_ACK_SELL: {
    const PACKET_CZ_ACK_SELECT_DEALTYPE packet{ID_CZ_ACK_SELECT_DEALTYPE, static_cast<std::uint32_t>(argument1), 1};
    if (this->isPlayerDead == 0) {
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  }
  case MM_ACK_BUY: {
    const PACKET_CZ_ACK_SELECT_DEALTYPE packet{ID_CZ_ACK_SELECT_DEALTYPE, static_cast<std::uint32_t>(argument1), 0};
    if (this->isPlayerDead == 0) {
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  }
  case MM_PLAYER_EMOTION_END:
    this->isEmotionRequested = 0;
    break;
  case MM_NPC_MARKET_PURCHASE_V2: {
    unsigned char packet[0x800]{};
    const int count = g_session.GetNumPurchaseItems();
    const std::uint32_t length = static_cast<std::uint32_t>(count) * 10U + 4U;
    if (length > sizeof(packet)) {
      break;
    }
    const std::uint16_t packetLength = static_cast<std::uint16_t>(length);
    const std::uint16_t header[2]{ID_CZ_NPC_MARKETGEAR_PURCHASE, packetLength};
    std::memcpy(packet, header, sizeof(header));
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(index);
      PACKET_CZ_NPC_MARKETGEAR_PURCHASE_sub entry;
      entry.amount = item.quantity;
      entry.itemId = std::atoi(item.itemId.c_str());
      entry.identity = static_cast<std::uint16_t>(item.itemIndex);
      std::memcpy(packet + 4 + index * sizeof(entry), &entry, sizeof(entry));
    }
    if (count > 0) {
      if (this->isPlayerDead == 0) {
        GetRagConnection().Send(static_cast<std::int16_t>(packetLength), packet);
      }
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_PARAITEMPURCHASEWND)) {
        window->Show(WINDOW_HIDDEN);
      }
      g_windowMgr.CloseWindow(WID_ITEMCOLLECTIONWND);
    } else {
      g_windowMgr.CloseWindow(WID_PARAITEMPURCHASEWND);
      if (g_modeMgr.currentMode != nullptr) {
        g_modeMgr.currentMode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
      }
    }
    g_session.ClearTradeItems();
    g_windowMgr.CloseWindow(WID_PARAITEMSHOPWND);
    break;
  }
  case MM_NPC_MARKET_PURCHASE: {
    unsigned char packet[2048]{};
    const int count = g_session.GetNumPurchaseItems();
    const std::uint32_t length = 4U + static_cast<std::uint32_t>(count) * 8U;
    if (length > sizeof(packet)) {
      break;
    }
    header[0] = ID_CZ_NPC_MARKET_PURCHASE;
    header[1] = static_cast<std::uint16_t>(length);
    std::memcpy(packet, header, sizeof(header));
    if (count > 0) {
      for (int index = 0; index < count; ++index) {
        const ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(index);
        PACKET_CZ_NPC_MARKET_PURCHASE_sub entry;
        entry.amount = item.quantity;
        entry.itemId = std::atoi(item.itemId.c_str());
        std::memcpy(packet + 4 + index * sizeof(entry), &entry, sizeof(entry));
      }
      if (this->isPlayerDead == 0) {
        GetRagConnection().Send(static_cast<std::int16_t>(header[1]), packet);
      }
      g_windowMgr.LookupWindow(WID_PARAITEMPURCHASEWND)->Show(WINDOW_HIDDEN);
      g_windowMgr.CloseWindow(WID_ITEMCOLLECTIONWND);
    } else {
      g_windowMgr.CloseWindow(WID_PARAITEMPURCHASEWND);
      g_modeMgr.currentMode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
    }
    g_session.ClearTradeItems();
    g_windowMgr.CloseWindow(WID_PARAITEMSHOPWND);
    break;
  }
  case MM_NPC_MARKET_CLOSE: {
    const std::uint16_t packet[1] = {ID_CZ_NPC_MARKET_CLOSE};
    GetRagConnection().Send(2, packet);
    break;
  }
  case MM_NPC_BARTER_MARKET_PURCHASE: {
    unsigned char packet[0x800]{};
    const int count = g_barterMarketItemMgr->GetAllItemCount();
    const std::uint32_t size = 4U + static_cast<std::uint32_t>(count) * 14U;
    if (size > sizeof(packet)) {
      break;
    }
    const std::uint16_t header[2] = {ID_CZ_NPC_BARTER_MARKET_PURCHASE, static_cast<std::uint16_t>(size)};
    memcpy_s(packet, sizeof(packet), header, sizeof(header));
    std::list<BarterMarketItem>* items = g_barterMarketItemMgr->GetAllItems();
    int index = 0;
    for (std::list<BarterMarketItem>::iterator it = items->begin(); it != items->end(); ++it, ++index) {
      const BarterMarketItem item = *it;
      PACKET_CZ_NPC_BARTER_MARKET_PURCHASE_sub entry;
      entry.amount = item.value;
      entry.itemId = std::atoi(item.name.c_str());
      entry.invIndex = static_cast<std::uint16_t>(g_session.FindInventoryIndexByItemId(item.currencyItemId));
      entry.shopIndex = item.id;
      std::memcpy(packet + sizeof(header) + index * sizeof(entry), &entry, sizeof(entry));
    }
    if (count > 0 && this->isPlayerDead == 0) {
      GetRagConnection().Send(static_cast<std::int16_t>(header[1]), packet);
    }
    break;
  }
  case MM_NPC_BARTER_MARKET_CLOSE: {
    const std::uint16_t packet[1] = {ID_CZ_NPC_BARTER_MARKET_CLOSE};
    GetRagConnection().Send(2, packet);
    break;
  }
  case MM_NPC_EXPANDED_BARTER_MARKET_PURCHASE: {
    unsigned char packet[0x800] = {};
    const int count = g_expandedBarterMarketItemMgr->GetEntryCount();
    const std::uint32_t length = static_cast<std::uint32_t>(count) * 12U + 4U;
    if (length > sizeof(packet)) {
      break;
    }
    const std::uint16_t header[2] = {ID_CZ_NPC_EXPANDED_BARTER_MARKET_PURCHASE, static_cast<std::uint16_t>(length)};
    memcpy_s(packet, sizeof(packet), header, sizeof(header));
    std::vector<BarterMarketEntry>* entries = g_expandedBarterMarketItemMgr->GetEntries();
    int index = 0;
    for (std::vector<BarterMarketEntry>::iterator it = entries->begin(); it != entries->end(); ++it, ++index) {
      const BarterMarketEntry entry = *it;
      PACKET_CZ_NPC_EXPANDED_BARTER_MARKET_PURCHASE_sub item;
      item.itemId = std::atoi(entry.name.c_str());
      item.shopIndex = entry.id;
      item.amount = entry.value;
      std::memcpy(packet + sizeof(header) + index * sizeof(item), &item, sizeof(item));
    }
    if (count > 0 && this->isPlayerDead == 0) {
      GetRagConnection().Send(static_cast<std::int16_t>(header[1]), packet);
    }
    break;
  }
  case MM_NPC_EXPANDED_BARTER_MARKET_CLOSE: {
    const std::uint16_t packet[1] = {ID_CZ_NPC_EXPANDED_BARTER_MARKET_CLOSE};
    GetRagConnection().Send(2, packet);
    break;
  }
  case MM_REFRESH_MUSIC:
    if (g_serviceOptions.Get(TT_MUSIC_ON_OFF) != 0) {
      if (g_soundMgr->secondaryEnabled == 0) {
        g_soundMgr->PlayStream(nullptr, 0, false);
      }
    } else {
      g_soundMgr->secondaryEnabled = 0;
      g_soundMgr->StopStreams();
    }
    break;
  case MM_REQ_NUM_USER: {
    if (g_serviceType == ServiceChina || g_serviceType == ServiceMalaysia || g_serviceType == ServiceSingapore) {
      break;
    }
    const PACKET_CZ_REQ_USER_COUNT packet{ID_CZ_REQ_USER_COUNT};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_HOMUN_WAIT: {
    CGameActor* actor = this->scene->GetGameActorByAID(g_session.m_homunAid);
    if (actor != nullptr && actor->HasActiveHomunculusAI()) {
      AiMessage message = {};
      message.type = FOLLOW_CMD;
      actor->SetMsg2AI(&message, 0);
    }
    break;
  }
  case MM_REQ_RANKING: {
    const PACKET_CZ_REQ_RANKING packet{ID_CZ_REQ_RANKING, static_cast<std::uint16_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_EMOTION: {
    auto& tick = this->emotionRequestTick;
    if (this->isEmotionRequested || timeGetTime() <= tick + 2500U) {
      break;
    }
    bool usable;
    if (g_session.IsDoramJob(g_session.GetDisplayJob())) {
      const CSkillInfo* skill = g_session.m_skillBundle.Find(0x139A);
      usable = skill != nullptr && skill->level > 0;
    } else {
      const CSkillInfo* skill = g_session.m_skillBundle.Find(1);
      usable = skill != nullptr && skill->level > 1;
    }
    if (usable) {
      if (g_cashEmotionMgr->BasePackId() != argument2 && g_cashEmotionMgr->IsOwnedPack(argument2) != true) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_USE_FAIL_UNPURCHASED")), 0xFF, 0, 0, 0);
      } else if (g_cashEmotionMgr->GetEmotionData(argument2, argument1)) {
        const PACKET_CZ_REQ_EMOTION_EXPANSION packet{ID_CZ_REQ_EMOTION_EXPANSION, static_cast<std::uint16_t>(argument2), static_cast<std::uint16_t>(argument1)};
        tick = timeGetTime();
        this->isEmotionRequested = 1;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      }
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_USE_FAIL_SKILL_LEVEL")), 0xFF, 0, 0, 0);
    }
    return 0;
  }
  case MM_CASH_EMOTION: {
    CCashEmotionAction_Play action;
    action.ExecuteNamed(reinterpret_cast<const char*>(argument1));
    break;
  }
  case MM_STATUS_CHANGE:
    if (this->waitingReqStatusAck == 0) {
      this->waitingReqStatusAck = 1;
      const PACKET_CZ_STATUS_CHANGE packet{ID_CZ_STATUS_CHANGE, static_cast<std::uint16_t>(argument1), static_cast<std::uint8_t>(argument2)};
      if (this->isPlayerDead == 0) {
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      }
    }
    break;
  case MM_ADVANCED_STATUS_CHANGE:
    if (this->waitingReqStatusAck == 0) {
      const PACKET_CZ_ADVANCED_STATUS_CHANGE packet{ID_CZ_ADVANCED_STATUS_CHANGE, static_cast<std::uint16_t>(argument1), static_cast<std::uint16_t>(argument2)};
      if (this->isPlayerDead == 0) {
        this->waitingReqStatusAck = 1;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      }
    }
    break;
  case MM_REQ_STATUS:
    if (this->waitingReqStatusAck == 0) {
      this->waitingReqStatusAck = 1;
      const PACKET_CZ_REQ_STATUS packet{ID_CZ_REQ_STATUS};
      if (this->isPlayerDead == 0) {
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      }
    }
    break;
  case MM_SETLOCKONMOUSE:
    this->lockOnMouse = argument1;
    if (argument1 == 0) {
      this->lastPcGid = 0;
      this->lastMonGid = 0;
    }
    break;
  case MM_QUIT_GAME:
    this->SendMsg(MM_REQ_DISCONNECT, 0, 0, 0, 0);
    break;
  case MM_RESTART: {
    const PACKET_CZ_RESTART packet{ID_CZ_RESTART, static_cast<std::uint8_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_INITWHISPERMENU:
    this->lastWhisperMenuCharacterName = reinterpret_cast<const char*>(argument1);
    this->actorMenuIds.clear();
    this->actorMenuIds.push_back(MENUID_WRITE_CHAT_TO_FILE);
    this->actorMenuIds.push_back(MENUID_ADD_TO_FRIEND_CHAR_LIST_FROM_WINDOW);
    break;
  case MM_MENUSELECTED: {
    if (g_windowMgr.menuWnd) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (g_windowMgr.itemStoreWnd || this->actorMenuIds.size() <= static_cast<std::uint32_t>(argument1)) {
      break;
    }
    const int action = this->actorMenuIds[argument1];
    switch (action) {
    case MENUID_DISCONNECT_CHARACTER:
      this->SendMsg(MM_DISCONNECT_CHARACTER, this->menuTargetAid, 0, 0, 0);
      break;
    case MENUID_DEAL:
      if (this->isOnQuest == 1 || g_windowMgr.sayDialogWnd || g_windowMgr.choose3Wnd || g_windowMgr.sayDialogOverlayWnd) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUSY)), 0xFFFFFF, 0, 0, 0);
      } else if (g_modeMgr.GetGameMode()->scene->player->GetStateFlags() != 2) {
        this->SendMsg(MM_REQ_EXCHANGE_ITEM, this->menuTargetAid, 0, 0, 0);
      }
      break;
    case MENUID_INVITE_IN_GUILD:
      this->SendMsg(MM_REQ_JOIN_GUILD, this->menuTargetAid, 0, 0, 0);
      break;
    case MENUID_ALLY_GUILD:
      this->SendMsg(MM_REQ_ALLY_GUILD, this->menuTargetAid, 0, 0, 0);
      break;
    case MENUID_HOSTILE_GUILD:
      this->SendMsg(MM_REQ_HOSTILE_GUILD, this->menuTargetAid, 0, 0, 0);
      break;
    case MENUID_INVITE_IN_PARTY: {
      this->SendMsg(MM_REQ_JOIN_GROUP, reinterpret_cast<int>(this->ActorName(this->menuTargetAid).c_str()), 0, 0, 0);
      break;
    }
    case MENUID_INVITE_IN_BABY:
      this->SendMsg(MM_REQ_JOIN_BABY, this->menuTargetAid, 0, 0, 0);
      break;
    case MENUID_ADD_TO_FRIEND_CHAR_LIST:
      g_windowMgr.RequestAddFriend(this->ActorName(this->menuTargetAid).c_str());
      break;
    case MENUID_MAKE_WHISPER_WINDOW: {
      const std::string name = this->ActorName(this->menuTargetAid);
      const char* category = nullptr;
      if (g_windowMgr.IsFriend(name.c_str())) {
        category = LookupMessage(MSI_FRIEND);
      } else if (g_session.IsGuildMemberAccount(this->menuTargetAid)) {
        category = "GuildMember";
      }
      std::string code("");
      if (auto* actor = dynamic_cast<CPc*>(this->scene->GetGameActorByAID(this->menuTargetAid))) {
        code = g_session.ShortcutFilename(actor->GetPkState());
      }
      g_windowMgr.SendNotice(
        UIM_MAKE_WHISPER_WINDOW, reinterpret_cast<std::intptr_t>(name.c_str()), reinterpret_cast<std::intptr_t>(category),
            reinterpret_cast<std::intptr_t>(code.c_str()), 0, 0);
      break;
    }
    case MENUID_REQ_EX_LIST: {
      std::string name = this->ActorName(this->menuTargetAid);
      this->ExecuteTalkType(TT_REQ_WHISPER_PC_EX, &name);
      break;
    }
    case MENUID_REQ_IN: {
      std::string name = this->ActorName(this->menuTargetAid);
      this->ExecuteTalkType(TT_REQ_WHISPER_PC_IN, &name);
      break;
    }
    case MENUID_WRITE_CHAT_TO_FILE:
      g_windowMgr.SendMsgToNamedWindow(this->lastWhisperMenuCharacterName.c_str());
      break;
    case MENUID_ADD_TO_FRIEND_CHAR_LIST_FROM_WINDOW:
      g_windowMgr.RequestAddFriend(this->lastWhisperMenuCharacterName.c_str());
      break;
    case MENUID_REQ_MANNER_POINT_PLUS: {
      if (!IsMonsterJob(g_session.m_aid)) {
        break;
      }
      auto* window = new UICntWnd;
      window->SetSize(182, 46);
      const int y = ScaleByScreenHeight(200);
      const int x = UIWindowMgr::CenterOnViewportX(200);
      window->Move(x, y);
      g_windowMgr.AddRendered(window);
      window->SendMsg(nullptr, UM_SET_TARGET, MM_REQ_GIVE_MANNER_POINT_PLUS, 0, 0, 0);
      window->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GIVE_PLUS_MANNER_POINT)), 0, 0, 0);
      window->SendMsg(nullptr, UM_SET_COUNT, 1, 0, 0, 0);
      break;
    }
    case MENUID_REQ_MANNER_POINT_MINUS: {
      if (!IsAdminAccount(g_session.m_aid)) {
        break;
      }
      auto* window = new UICntWnd;
      window->SetSize(182, 46);
      const int y = ScaleByScreenHeight(200);
      const int x = UIWindowMgr::CenterOnViewportX(200);
      window->Move(x, y);
      g_windowMgr.AddRendered(window);
      window->SendMsg(nullptr, UM_SET_TARGET, MM_REQ_GIVE_MANNER_POINT_MINUS, 0, 0, 0);
      window->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GIVE_MINUS_MANNER_POINT)), 0, 0, 0);
      window->SendMsg(nullptr, UM_SET_COUNT, 1, 0, 0, 0);
      break;
    }
    case MENUID_SHOW_CHAT_PROHIBIT_LOG:
      g_windowMgr.EnsureWindow(WID_PROHIBITLISTWND)->SendMsg(nullptr, UM_SETINFO, this->menuTargetAid, 0, 0, 0);
      break;
    case MENUID_PET_FEEDING: {
      if (g_windowMgr.rodexComposeWnd) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_PET_AUTO_FEEDING_CLOSE_RODEX)), 0xFF, 0, 0, 0);
      } else {
        auto* window = new UINormalMB;
        window->Create(nullptr, LookupMessage(MSI_SURE_TO_FEED_PET), 2, true, nullptr, 280, 120, nullptr);
        g_windowMgr.AddRendered(window);
        window->SetAction(ID_YES, reinterpret_cast<void (*)()>(ConfirmGameModeAction96));
      }
      break;
    }
    case MENUID_PET_PERFORMANCE:
      this->SendMsg(MM_COMMAND_PET, 2, 0, 0, 0);
      break;
    case MENUID_PET_ACC_OFF:
      this->SendMsg(MM_COMMAND_PET, 4, 0, 0, 0);
      break;
    case MENUID_PET_RETURN_EGG:
      this->SendMsg(MM_COMMAND_PET, 3, 0, 0, 0);
      break;
    case MENUID_PET_SHOWINFO:
      this->SendMsg(MM_COMMAND_PET, 0, 0, 0, 0);
      if (!g_windowMgr.CloseWindow(WID_PETINFOWND)) {
        g_windowMgr.EnsureWindow(WID_PETINFOWND);
      }
      break;
    case MENUID_COPY_GID: {
      char text[128];
      std::sprintf(text, "%s : %d (GID)", g_session.m_serverName.c_str(), this->menuTargetAid);
      CLanguageBase* language = g_serverLanguage;
      language->ResetInput();
      language->Insert(text);
      break;
    }
    case MENUID_HOMUN_SHOWINFO:
      this->SendMsg(MM_COMMAND_HOMUN, 0, 0, 0, 0);
      if (!g_windowMgr.CloseWindow(WID_HOMUNINFOWND)) {
        g_windowMgr.EnsureWindow(WID_HOMUNINFOWND);
      }
      break;
    case MENUID_HOMUN_FEEDING: {
      auto* window = new UINormalMB;
      window->Create(nullptr, LookupMessage(MSI_SURE_TO_FEED_PET), 2, true, nullptr, 280, 120, nullptr);
      g_windowMgr.AddRendered(window);
      window->SetAction(ID_YES, reinterpret_cast<void (*)()>(ConfirmGameModeActionB8));
      break;
    }
    case MENUID_HOMUN_FOLLOW: {
      auto* actor = this->scene->GetGameActorByAID(g_session.m_homunAid);
      if (actor && actor->HasActiveHomunculusAI()) {
        AiMessage value = {};
        value.type = FOLLOW_CMD;
        actor->SetMsg2AI(&value, 0);
      }
      break;
    }
    case MENUID_MER_SHOWINFO:
      this->SendMsg(MM_COMMAND_MER, 1, 0, 0, 0);
      if (!g_windowMgr.CloseWindow(WID_MERINFOWND)) {
        g_windowMgr.EnsureWindow(WID_MERINFOWND);
      }
      break;
    case MENUID_MER_FOLLOW: {
      auto* actor = this->scene->GetGameActorByAID(g_session.m_mercenaryAid);
      if (actor && actor->merAI && actor->merAI->state) {
        AiMessage value = {};
        value.type = FOLLOW_CMD;
        actor->SetMsg2AI(&value, 1);
      }
      break;
    }
    case MENUID_VIEW_OTHERUSER_EQUIPWND: {
      const PACKET_CZ_EQUIPWIN_MICROSCOPE packet{ID_CZ_EQUIPWIN_MICROSCOPE, static_cast<std::uint32_t>(this->menuTargetAid)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      break;
    }
    case MENUID_GM_FULLSTRIP: {
      if (!IsAdminAccount(g_session.m_aid)) {
        break;
      }
      const PACKET_CZ_EQUIPWIN_MICROSCOPE packet{ID_CZ_GM_FULLSTRIP, static_cast<std::uint32_t>(this->menuTargetAid)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      break;
    }
    case MENUID_COPY_CCODE: {
      auto* actor = dynamic_cast<CPc*>(this->scene->GetGameActorByAID(this->menuTargetAid));
      if (!actor) {
        break;
      }
      const std::string code = g_session.ShortcutFilename(actor->GetPkState());
      HGLOBAL memory = GlobalAlloc(0x42, code.size() + 1);
      void* destination = GlobalLock(memory);
      std::memcpy(destination, code.data(), code.size());
      GlobalUnWire(memory);
      if (OpenClipboard(hWnd)) {
        EmptyClipboard();
        SetClipboardData(1, memory);
        CloseClipboard();
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("C-Code copied to clipboard"), 0x64FFFF, 0, 0, 0);
      }
      break;
    }
    case MENUID_WRITE_RODEX: {
      this->SendMsg(MM_OPEN_WRITE_RODEX, reinterpret_cast<int>(this->ActorName(this->menuTargetAid).c_str()), 0, 0, 0);
      break;
    }
    case MENUID_KICK_STORE_ASSISTANT: {
      const PACKET_CZ_EQUIPWIN_MICROSCOPE packet{ID_CZ_KICK_STORE_ASSISTANT, static_cast<std::uint32_t>(this->menuTargetAid)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      break;
    }
    case MENUID_MACRO_REPORT:
      g_windowMgr.EnsureWindow(WID_MACROREPORT);
      break;
    default:
      return 0;
    }
    return 0;
  }
  case MM_REQ_NEXT_SCRIPT: {
    const PACKET_CZ_REQ_NEXT_SCRIPT packet{ID_CZ_REQ_NEXT_SCRIPT, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_TAKE_OFF_EQUIP: {
    if (g_windowMgr.LookupWindow(WID_EXCHANGEUI) != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_USE_WHEN_OPENED_EXCHANGEWND)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->IsMenuWindowOpen() == true || this->waitingTakeoffEquipAck + 2000U > timeGetTime() || this->isPlayerDead != 0) {
      break;
    }
    ITEM_INFO item(0);
    if (argument2 != 0) {
      item = g_session.GetCostumeItemAt(argument1);
    } else {
      item = g_session.GetEquippedItemAt(argument1);
    }
    if (item.itemIndex > 0) {
      if (item.quantity > 0) {
        this->waitingTakeoffEquipAck = timeGetTime();
        const PACKET_CZ_REQ_TAKEOFF_EQUIP packet{ID_CZ_REQ_TAKEOFF_EQUIP, static_cast<std::uint16_t>(item.itemIndex)};
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        return 1;
      }
      return 0;
    }
    return 0;
  }
  case MM_REQ_ITEM_EXPLANATION_BYNAME:
  case MM_PKMODE_CHANGE:
  case MM_CHANGE_SKILL_NAME:
  case MM_FORCING_MOVE_AID:
  case MM_FORCING_MOVE_GID:
  case MM_REQ_ACCOUNT_NAME:
  case MM_UNKNOWN_295:
    break;
  case MM_CHOOSE_MENU: {
    PACKET_CZ_CHOOSE_MENU packet;
    packet.packetType = ID_CZ_CHOOSE_MENU;
    packet.select = static_cast<std::uint8_t>(argument1);
    packet.npcId = static_cast<std::uint32_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_CLOSE_DIALOG: {
    this->isOnQuest = 0;
    g_windowMgr.CloseWindow(WID_SAYDIALOGWND);
    g_windowMgr.CloseWindow(WID_CHOOSEWND);
    const PACKET_CZ_CLOSE_DIALOG packet{ID_CZ_CLOSE_DIALOG, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_WEAR_EQUIP_ARROW:
    if (this->IsMenuWindowOpen() != true && this->waitingWearEquipAck + 2000U <= timeGetTime() && this->isPlayerDead == 0) {
      this->waitingWearEquipAck = timeGetTime();
      const PACKET_CZ_REQ_WEAR_EQUIP_V5 packet{ID_CZ_REQ_WEAR_EQUIP_V5, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  case MM_WEAR_EQUIP: {
    if (g_windowMgr.LookupWindow(WID_EXCHANGEUI) != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_USE_WHEN_OPENED_EXCHANGEWND)), 255, 0, 0, 0);
      break;
    }
    if (this->IsMenuWindowOpen() == true) {
      break;
    }
    if (g_windowMgr.barterMarketWnd != nullptr || g_windowMgr.expandedBarterMarketWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EQUIP_FAIL_DURING_BARTER)), 255, 0, 0, 0);
      break;
    }
    if (this->waitingWearEquipAck + 2000U > timeGetTime() || this->isPlayerDead != 0) {
      break;
    }
    const EquipSlots slots = g_session.GetEquipSlots(argument2);
    const ITEM_INFO equipped = g_session.GetEquippedItemAt(std::get<0>(slots));
    if (equipped.damaged != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DAMAGED_ITEM)), 255, 0, 0, 0);
      break;
    }
    if (equipped.itemIndex > 0 && equipped.quantity == 1) {
      g_session.GetEquipSlots(equipped.wearLocation);
    }
    const ITEM_INFO item = g_session.LookupClientItemByIdentity(static_cast<std::uint32_t>(argument1));
    if (item.bindOnEquip == 1) {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_YOURITEMWND);
      this->waitingWearEquipAck = timeGetTime();
      window->SendMsg(nullptr, UM_SET_BABY_MSG, argument1, argument2, 0, 0);
    } else {
      this->waitingWearEquipAck = timeGetTime();
      const PACKET_CZ_REQ_WEAR_EQUIP_V5 packet{ID_CZ_REQ_WEAR_EQUIP_V5, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  }
  case MM_DROP: {
    if (this->drag.source == DRAG_NONE) {
      break;
    }
    if (this->drag.source == DRAG_ITEM_INVENTORY) {
      if (!g_session.HasInventoryItem(this->drag.id) || this->waitingWearEquipAck + 2000U > timeGetTime()) {
        this->drag.source = DRAG_NONE;
        break;
      }
    } else if (this->drag.source == DRAG_ITEM_EQUIP && !g_session.IsSlotItemIdentity(this->drag.id)) {
      this->drag.source = DRAG_NONE;
      break;
    }
    if (g_windowMgr.DropAt(argument1, argument2, &this->drag)) {
      break;
    }
    if (this->drag.source == DRAG_QUICKSLOT || this->drag.source == DRAG_SHORTCUT) {
      if (this->drag.skill) {
        UIWindow* window = nullptr;
        if (this->drag.source == DRAG_QUICKSLOT) {
          window = g_windowMgr.LookupWindow(WID_QUIKSLOTWND);
        } else if (this->drag.source == DRAG_SHORTCUT) {
          window = g_windowMgr.LookupWindow(WID_SHORTCUTWND);
        }
        if (window) {
          window->RecordDrop(argument1, argument2, this->drag, -1);
          window->DragAndDrop(argument1, argument2, reinterpret_cast<std::intptr_t>(&this->drag));
        }
      } else {
        ITEM_INFO item = g_session.LookupClientItemByIdentity(this->drag.id);
        if (item.itemIndex > 0) {
          g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CAN_DROP_ITEM_TO_ITEMWND)), 0xFF, 0, 0, 0);
        }
      }
      this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      break;
    }
    if (this->drag.source == DRAG_ITEM_INVENTORY) {
      if (g_windowMgr.itemWnd == nullptr) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_ITEMWND_TO_THROW)), 0xFF, 0, 0, 0);
        this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        break;
      }
      if (g_session.m_lockItemDrop) {
        this->drag.source = DRAG_NONE;
        break;
      }
    }
    if (this->drag.source == DRAG_REFINING) {
      UIWindow* window = g_windowMgr.LookupWindow(WID_REFININGWND);
      if (window) {
        static_cast<UIRefiningWnd*>(window)->Reset();
      }
      this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    }
    if (this->drag.source == DRAG_GRADE_ENCHANT) {
      UIWindow* window = g_windowMgr.LookupWindow(WID_GRADEENCHANTWND);
      if (window) {
        static_cast<UIGradeEnchantWnd*>(window)->ResetItem();
      }
      this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    }
    if (this->isOnQuest == 0 && !g_windowMgr.LookupWindow(WID_EXCHANGEUI) && !g_windowMgr.equipWnd && !g_windowMgr.itemStoreWnd &&
        !g_windowMgr.rodexComposeWnd && !g_windowMgr.LookupWindow(WID_LAPINEBOXWND) && !g_windowMgr.LookupWindow(WID_LAPINEUPGRADEBOXWND) &&
        !g_windowMgr.LookupWindow(WID_REFININGWND) && !g_windowMgr.LookupWindow(WID_SWAPEQUIPMENTWND) && !g_windowMgr.LookupWindow(WID_BARTERMARKETWND) &&
        !g_windowMgr.LookupWindow(WID_GRADEENCHANTWND)) {
      switch (this->drag.source) {
      case DRAG_ITEM_INVENTORY:
        if (this->ConfirmDraggedItemUse()) {
          break;
        }
        if (this->drag.quantity == 1) {
          this->SendMsg(MM_ITEMTHROW, this->drag.id, 1, 0, 0);
        } else {
          g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
          g_windowMgr.itemDropCntWnd->SendMsg(nullptr, UM_SETSTATE, 0, 0, 0, 0);
        }
        g_windowMgr.RetireTransientWindow();
        break;
      default:
        this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        g_windowMgr.RetireTransientWindow();
        break;
      }
      break;
    }
    this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    if (g_windowMgr.LookupWindow(WID_SWAPEQUIPMENTWND)) {
      break;
    }
    if (g_windowMgr.equipWnd) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CLOSEEQUIPWND)), 0xFF, 0, 0, 0);
    }
    if (g_windowMgr.rodexComposeWnd) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_UNLOCK_ITEM_DROP_IN_COMPOSE_WND)), 0xFF, 0, 0, 0);
    }
    g_windowMgr.RetireTransientWindow();
    break;
  }
  case MM_CANCEL_USE_SKILL:
    this->skillUseType = SUT_NOSKILL;
    this->skillId = SKILLID_NONE;
    this->skillUseLevel = 0;
    g_pickInvert = 0;
    break;
  case MM_CANCEL_DRAG:
    if (g_replayAnimationScaling == 0 || this->isDragAllowed == 0) {
      this->drag.source = DRAG_NONE;
      this->drag.id = 0;
      this->drag.quantity = 0;
      g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 0);
    }
    break;
  case MM_ITEMTHROW_THROUGH_DROPCNTWND:
    this->SendMsg(MM_ITEMTHROW, static_cast<int>(this->drag.id), argument1, 0, 0);
    break;
  case MM_ITEMTHROW:
    if (this->IsMenuWindowOpen() != true && this->waitingWearEquipAck + 2000U <= timeGetTime() && this->waitingUseItemAck == 0 &&
        this->waitingItemThrowAck == 0 && argument1 != 0 && this->isPlayerDead == 0) {
      this->waitingItemThrowAck = 1;
      const PACKET_CZ_ITEM_THROW packet{ID_CZ_ITEM_THROW2, static_cast<std::uint16_t>(argument1), static_cast<std::int16_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    return 0;
  case MM_USEITEM: {
    if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_USE_WHEN_OPENED_EXCHANGEWND)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->IsMenuWindowOpen() == true || this->waitingUseItemAck != 0 || this->waitingItemThrowAck != 0 || argument1 == 0 || this->isPlayerDead != 0) {
      break;
    }
    ITEM_INFO item = g_session.LookupClientItemByIdentity(argument1);
    const std::uint32_t state = this->scene->player->GetStateFlags();
    const int bodyState = this->scene->player->bodyState;
    if (IsHiding(state) || ((bodyState == OPT1_SLEEP || bodyState == OPT1_STONE) && item.GetItemId() != ITEMID_RUNSTONE_NOSIEGE)) {
      break;
    }
    if (this->scene->player->render.state == ST_SIT &&
        (item.GetItemId() == ITEMID_WING_OF_FLY || item.GetItemId() == ITEMID_WING_OF_BUTTERFLY || item.GetItemId() == ITEMID_MAGNIFIER ||
         item.GetItemId() == ITEMID_ANODYNE || item.GetItemId() == ITEMID_ALOEBERA || item.GetItemId() == ITEMID_ANODYNE_B)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_USE_WHEN_SITDOWN)), 0xFF, 0, 0, 0);
      break;
    }
    if (!CSelectPackageItemMgr::s_instance) {
      CSelectPackageItemMgr::s_instance = new (std::nothrow) CSelectPackageItemMgr;
    }

    if (CSelectPackageItemMgr::s_instance->OpenItem(argument1)) {
      break;
    }
    if (item.GetItemId() == ITEMID_CHANGE_GENDER_CARD) {
      if (g_session.IsPlayerPerformerJob(g_session.m_job)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_FAILED_CAUSE_JOB)), 0xFF, 0, 0, 0);
        break;
      }
      if (this->scene->player->isRiding != 0 || g_session.GetDisplayJob() != g_session.BaseJob(g_session.GetDisplayJob())) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_FAILED_CAUSE_RIDING)), 0xFF, 0, 0, 0);
        break;
      }
      if (this->scene->player->GetGdid() > 0 || g_session.PartyCount() > 0) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_FAILED_CAUSE_GROUP)), 0xFF, 0, 0, 0);
        break;
      }
      if (g_session.m_genderChangeBlocked) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_FAILED_CAUSE_MARRIED)), 0xFF, 0, 0, 0);
        break;
      }
        const auto effect = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& entry) { return entry.id == EFST_MONSTER_TRANSFORM; });
      if (g_activeSkillEffects.end() != effect) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_FAILED_CAUSE_MONSTER_TRANSFORM)), 0xFF, 0, 0, 0);
        break;
      }
      if (g_windowMgr.Confirm(LookupMessage(MSI_GENDER_CHANGE_MESSAGE_CONFIRM), 2, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_MESSAGE_OK)), 0, 0, 0, 0);
      } else {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_MESSAGE_CANCEL)), 0xFF, 0, 0, 0);
        break;
      }
    }
    this->waitingUseItemAck = 1;
    PACKET_CZ_USE_ITEM2 packet;
    packet.packetType = ID_CZ_USE_ITEM2;
    packet.aid = g_session.m_aid;
    packet.index = static_cast<std::uint16_t>(argument1);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_USE_PACKAGEITEM: {
    if (g_windowMgr.LookupWindow(WID_EXCHANGEUI) != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_USE_WHEN_OPENED_EXCHANGEWND)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->IsMenuWindowOpen() == true) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PACKAGEITEM_USEFAIL)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->waitingUseItemAck != 0 || this->waitingItemThrowAck != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PACKAGEITEM_USEFAIL)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->isPlayerDead != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_DEAD)), 0xFF, 0, 0, 0);
      break;
    }
    if (IsHiding(this->scene->player->GetStateFlags())) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PACKAGEITEM_BURROWFAIL)), 0xFF, 0, 0, 0);
      break;
    }
    const ITEM_INFO item = g_session.LookupClientItemByIdentity(argument1);
    if (this->scene->player->bodyState == OPT1_SLEEP || this->scene->player->bodyState == OPT1_STONE) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PACKAGEITEM_SLEEPSTONECURSEFAIL)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->scene->player->render.state == ST_SIT) {
      const int itemId = item.GetItemId();
        if (itemId == ITEMID_WING_OF_FLY || itemId == ITEMID_WING_OF_BUTTERFLY || itemId == ITEMID_MAGNIFIER || itemId == ITEMID_ANODYNE || itemId == ITEMID_ALOEBERA || itemId == ITEMID_ANODYNE_B) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_USE_WHEN_SITDOWN)), 0xFF, 0, 0, 0);
        break;
      }
    }
    this->waitingUseItemAck = 1;
    PACKET_CZ_USE_PACKAGEITEM packet;
    packet.packetType = ID_CZ_USE_PACKAGEITEM;
    packet.index = static_cast<std::uint16_t>(argument1);
    packet.accountId = g_session.m_aid;
    packet.itemId = static_cast<std::uint32_t>(argument2);
    packet.boxIndex = static_cast<std::uint32_t>(argument3);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    g_windowMgr.CloseWindow(WID_SELECTPACKAGEITEMBOX);
    break;
  }
  case MM_SOCKETERROR:
    this->noMove = 1;
    this->noMoveStartTick = timeGetTime();
    GetRagConnection().Close();
    if (g_windowMgr.Confirm(LookupMessage(MSI_UNABLE_TO_CONNECT_SERVER), 0, true, true, 0, "메시지", 280, 120, 0) != ID_CONNECTION_FAILED_UNUSED_269) {
      this->SendMsg(MM_QUIT_TO_IDENTRY, 0, 0, 0, 0);
    }
    break;
  case MM_SHOWMOUSEPOINTER:
    this->SendMousePointerPosition(static_cast<float>(argument1), static_cast<float>(argument2), argument3);
    break;
  case MM_HIDEMOUSEPOINTER:
    this->SendMousePointerState(argument1);
    break;
  case MM_BROADCASTMSG: {
    char chatText[0x16A];
    std::strcpy(chatText, g_windowMgr.ChatInputText());
    std::string text;
    if (argument1 == BROADCAST_NAMED || argument1 == BROADCAST_NAMED_LOCAL) {
      text = std::string(g_session.DecodePlayerName()) + ": " + g_windowMgr.ChatInputText();
    } else if (argument1 == BROADCAST_NAMELESS_BLUE || argument1 == BROADCAST_NAMELESS_BLUE_LOCAL) {
      text = std::string("blue") + g_windowMgr.ChatInputText();
    } else {
      text = g_windowMgr.ChatInputText();
    }
    char message[0x16A];
    std::strcpy(message, text.c_str());
    message[0x169] = 0;
    std::size_t length = std::strlen(message);
    if (std::strlen(g_windowMgr.ChatInputText()) != 0) {
      ++length;
      std::uint16_t packetId;
      if (argument1 == BROADCAST_NAMED) {
        packetId = ID_CZ_BROADCAST;
      } else if (argument1 == BROADCAST_NAMED_LOCAL) {
        packetId = ID_CZ_LOCALBROADCAST;
      } else if (argument1 == BROADCAST_NAMELESS) {
        packetId = ID_CZ_BROADCAST;
      } else if (argument1 == BROADCAST_NAMELESS_LOCAL) {
        packetId = ID_CZ_LOCALBROADCAST;
      } else if (argument1 == BROADCAST_NAMELESS_BLUE) {
        packetId = ID_CZ_BROADCAST;
      } else if (argument1 == BROADCAST_NAMELESS_BLUE_LOCAL) {
        packetId = ID_CZ_LOCALBROADCAST;
      }
      unsigned char packet[0x400];
      const std::uint16_t header[2] = {packetId, static_cast<std::uint16_t>(length + 4)};
      std::memcpy(packet, header, sizeof(header));
      std::memcpy(packet + 4, message, length);
      GetRagConnection().Send(static_cast<std::uint16_t>(length + 4), packet);
    }
    g_windowMgr.ClearChatInputText();
    break;
  }
  case MM_CHAT_BATTLEFIELD: {
    if (std::strlen(g_windowMgr.ChatInputText()) == 0 || g_session.IsBerserkActive() == 1) {
      break;
    }
    char text[0x16A];
    std::strcpy(text, g_windowMgr.ChatInputText());
    if (g_forbiddenWords.Contains(text)) {
      g_forbiddenWords.Mask(text, &(std::string&)std::string(""));
      g_windowMgr.chatInputText.assign(text, std::strlen(text));
    }
    if (this->lastChat == text) {
      ++this->sameChatRepeatCount;
    } else {
      this->sameChatRepeatCount = 0;
    }
    if (this->ShowRestrictedNotice(this->sameChatRepeatCount)) {
      break;
    }
    this->lastChat.assign(text, std::strlen(text));
    const char* message = g_windowMgr.ChatInputText();
    const char* prefix = g_serverLanguage->Prefix(false);
    const char* name = g_session.DecodePlayerName();
    char formatted[0x16A];
    std::sprintf(formatted, "%s : %s%s", name, prefix, message);
    const std::size_t length = std::strlen(formatted);
    g_windowMgr.ClearChatInputText();
    const int packetLength = static_cast<int>(length + 5);
    std::uint16_t packet[0x200];
    const std::uint16_t header[2] = {ID_CZ_BATTLEFIELD_CHAT, static_cast<std::uint16_t>(packetLength)};
    std::memcpy(packet, header, sizeof(header));
    std::memcpy(packet + 2, formatted, length + 1);
    GetRagConnection().Send(static_cast<std::uint16_t>(packetLength), packet);
    break;
  }
  case MM_CHATMSG: {
    if (std::strlen(g_windowMgr.ChatInputText()) == 0 || g_session.IsBerserkActive() == 1) {
      break;
    }
    char text[0x16A];
    std::strcpy(text, g_windowMgr.ChatInputText());
    if (g_forbiddenWords.Contains(text)) {
      g_forbiddenWords.Mask(text, &(std::string&)std::string(""));
      g_windowMgr.chatInputText.assign(text);
    }
    if (this->lastChat == text) {
      ++this->sameChatRepeatCount;
    } else {
      this->sameChatRepeatCount = 0;
    }
    if (this->ShowRestrictedNotice(this->sameChatRepeatCount)) {
      break;
    }
    this->lastChat.assign(text);
    char extendedPair[0x16A];
    char extendedByte[0x16A];
    char shortenedByte[0x16A];
    char shortenedPair[0x16A];
    std::memcpy(extendedPair, text, sizeof(text));
    int length = static_cast<int>(std::strlen(extendedPair));
    if (length > 6) {
      if (length + 3 < 0x16A) {
        extendedPair[length + 2] = extendedPair[length];
        extendedPair[length + 3] = extendedPair[length + 1];
        extendedPair[length] = extendedPair[length - 2];
        extendedPair[length + 1] = extendedPair[length - 1];
      }
      std::memcpy(extendedByte, text, sizeof(text));
      length = static_cast<int>(std::strlen(extendedByte));
      if (length + 1 < 0x16A) {
        extendedByte[length + 1] = extendedByte[length];
        extendedByte[length] = extendedByte[length - 1];
      }
      std::memcpy(shortenedByte, text, sizeof(text));
      length = static_cast<int>(std::strlen(shortenedByte));
      if (length + 1 < 0x16A) {
        shortenedByte[length - 1] = shortenedByte[length];
        shortenedByte[length] = shortenedByte[length + 1];
      }
      std::memcpy(shortenedPair, text, sizeof(text));
      length = static_cast<int>(std::strlen(shortenedPair));
      if (length + 1 < 0x16A) {
        shortenedPair[length - 2] = shortenedPair[length];
        shortenedPair[length - 1] = shortenedPair[length + 1];
      }
    }
    const bool historyFull = this->recordChatCount >= 0 && this->recordChatCount == 10;
    if (historyFull) {
      for (int i = 0; i < 10; ++i) {
        this->recordChat[i] = this->recordChat[i + 1];
        this->recordChatTime[i] = this->recordChatTime[i + 1];
      }
    }
    this->recordChat[this->recordChatCount].assign(text);
    this->recordChatTime[this->recordChatCount] = timeGetTime();
    ++this->recordChatCount;
    if (this->recordChatCount > 10) {
      this->recordChatCount = 10;
    }
    int matches = 0;
    for (int i = 0; i <= this->recordChatCount; ++i) {
      if (i == 10) {
        const std::uint32_t elapsed = timeGetTime() - this->recordChatTime[0];
        if (elapsed != 0 && elapsed < 10000) {
          this->RequestAdminStatus();
          this->strikeCount = 0;
          break;
        }
        if (elapsed != 0 && elapsed < 30000) {
          for (int j = 0; j < this->recordChatCount; ++j) {
            if (this->recordChat[j].size() < 20) {
              break;
            }
            if (j == this->recordChatCount - 1) {
              g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("TOO FAST CHATTING!"), 0x6E96FF, 0, 0, 0);
              this->RequestAdminStatus();
              this->strikeCount = 0;
              break;
            }
          }
        }
        if (g_session.IsSuperNoviceClass(g_session.GetDisplayJob())) {
          char first[0x100];
          char middle[0x100];
          char last[0x100];
          if (g_serviceType == ServiceKorea) {
            std::sprintf(first, LookupMessage(MSI_SUPERNOVICE1));
            const char* suffix = LookupMessage(MSI_SUPERNOVICE3);
            const char* name = g_session.DecodePlayerName();
            const char* prefix = LookupMessage(MSI_SUPERNOVICE2);
            std::sprintf(middle, "%s %s%s", prefix, name, suffix);
            std::sprintf(last, LookupMessage(MSI_SUPERNOVICE4));
          } else {
            std::sprintf(first, GetMessageString(0x316));
            const char* suffix = GetMessageString(0x318);
            const char* name = g_session.DecodePlayerName();
            const char* prefix = GetMessageString(0x317);
            std::sprintf(middle, "%s %s%s", prefix, name, suffix);
            std::sprintf(last, GetMessageString(0x319));
          }
          if (this->recordChat[9] == last && this->recordChat[7] == first && this->scene->player->render.state != ST_DEAD) {
            if ((g_session.IsSuperNoviceJob(g_session.GetDisplayJob()) && g_session.m_level >= g_session.m_maxBaseLevel) ||
                (g_session.IsSuperNovice2Job(g_session.GetDisplayJob()) && g_session.m_level >= g_session.m_maxBaseLevelExtend2)) {
                g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_SUPERNOVICE_CHOPOKGI_CAPPEDLEVEL)), 0xFF, 0, 0, 0);
              break;
            }
            const std::uint16_t packet[1] = {ID_CZ_CHOPOKGI};
            GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_CHOPOKGI), packet);
          }
        }
      }
      if (std::strlen(text) > 6 &&
          (this->recordChat[i] == text || this->recordChat[i] == extendedPair || this->recordChat[i] == extendedByte || this->recordChat[i] == shortenedByte ||
           this->recordChat[i] == shortenedPair) &&
          this->recordChatTime[0] < timeGetTime() && timeGetTime() - this->recordChatTime[i] < 30000 && ++matches >= 3) {
        std::uint32_t* repeatTicks = this->strikeTime;
        if (this->strikeCount == 3) {
          repeatTicks[0] = repeatTicks[1];
          repeatTicks[1] = repeatTicks[2];
          this->strikeCount = 2;
        }
        repeatTicks[this->strikeCount] = timeGetTime();
        if (this->strikeCount >= 2 && repeatTicks[2] - repeatTicks[0] < 90000) {
          this->RequestAdminStatus();
          this->strikeCount = 0;
        } else if (this->strikeCount < 3) {
          ++this->strikeCount;
        }
        break;
      }
    }
    if (GetNavigationLinkParser()->HasUnownedItemLink(std::string(g_windowMgr.ChatInputText())) == true) {
      break;
    }
    char message[0x169]{};
    const char* input = g_windowMgr.ChatInputText();
    const char* prefix = g_serverLanguage->Prefix(false);
    const char* name = g_session.DecodePlayerName();
    StringFormat(message, sizeof(message), static_cast<std::size_t>(-1), "%s : %s%s", name, prefix, input);
    g_windowMgr.ClearChatInputText();
    const std::size_t size = std::strlen(message);
    const std::size_t packetSize = size + 4;
    unsigned char* packet = static_cast<unsigned char*>(_malloca(packetSize));
    if (packet == nullptr) {
      break;
    }
    *reinterpret_cast<std::uint16_t*>(packet) = ID_CZ_MOVE_ITEM_FROM_BODY_TO_STORE;
    *reinterpret_cast<std::uint16_t*>(packet + 2) = static_cast<std::uint16_t>(packetSize);
    memcpy_s(packet + 4, size, message, size);
    GetRagConnection().Send(*reinterpret_cast<std::uint16_t*>(packet + 2), packet);
    _freea(packet);
    break;
  }
  case MM_CHAT_ALLY: {
    if (std::strlen(g_windowMgr.ChatInputText()) == 0 || g_guildInfo.m_guildId == 0 || g_session.IsBerserkActive() == 1) {
      break;
    }
    char filtered[0x16A];
    strncpy_s(filtered, g_windowMgr.ChatInputText(), _TRUNCATE);
    if (g_forbiddenWords.Contains(filtered)) {
      g_forbiddenWords.Mask(filtered, &(std::string&)std::string(""));
      g_windowMgr.chatInputText.assign(filtered, std::strlen(filtered));
      break;
    }
    if (this->lastChat == filtered) {
      ++this->sameChatRepeatCount;
    } else {
      this->sameChatRepeatCount = 0;
    }
    if (this->ShowRestrictedNotice(this->sameChatRepeatCount)) {
      break;
    }
    this->lastChat.assign(filtered, std::strlen(filtered));
    if (GetNavigationLinkParser()->HasUnownedItemLink(std::string(g_windowMgr.ChatInputText())) == true) {
      break;
    }
    char text[0x169]{};
    const char* message = g_windowMgr.ChatInputText();
    const char* prefix = g_serverLanguage->Prefix(false);
    const char* name = g_session.DecodePlayerName();
    *fmt::format_to_n(text, sizeof(text) - 1, "{} : {}{}", name, prefix, message).out = 0;
    g_windowMgr.ClearChatInputText();
    const std::size_t length = std::strlen(text);
    const std::size_t packetSize = length + 4;
    unsigned char* packet = static_cast<unsigned char*>(_malloca(packetSize));
    if (packet == nullptr) {
      break;
    }
    *reinterpret_cast<std::uint16_t*>(packet) = ID_CZ_ALLY_CHAT;
    *reinterpret_cast<std::uint16_t*>(packet + 2) = static_cast<std::uint16_t>(packetSize);
    memcpy_s(packet + 4, length, text, length);
    GetRagConnection().Send(*reinterpret_cast<std::uint16_t*>(packet + 2), packet);
    _freea(packet);
    break;
  }
  case MM_CHAT_GUILD: {
    if (std::strlen(g_windowMgr.ChatInputText()) == 0 || g_guildInfo.m_guildId == 0 || g_session.IsBerserkActive() == 1) {
      break;
    }
    char text[0x16A];
    std::strcpy(text, g_windowMgr.ChatInputText());
    if (g_forbiddenWords.Contains(text)) {
      g_forbiddenWords.Mask(text, &(std::string&)std::string(""));
      g_windowMgr.chatInputText.assign(text, std::strlen(text));
    }
    if (this->lastChat == text) {
      ++this->sameChatRepeatCount;
    } else {
      this->sameChatRepeatCount = 0;
    }
    if (this->ShowRestrictedNotice(this->sameChatRepeatCount)) {
      break;
    }
    this->lastChat.assign(text, std::strlen(text));
    if (GetNavigationLinkParser()->HasUnownedItemLink(std::string(g_windowMgr.ChatInputText())) == true) {
      break;
    }
    char message[0x169] = {};
    const char* body = g_windowMgr.ChatInputText();
    const char* prefix = g_serverLanguage->Prefix(false);
    const char* name = g_session.DecodePlayerName();
    StringFormat(message, sizeof(message), static_cast<std::size_t>(-1), "%s : %s%s", name, prefix, body);
    g_windowMgr.ClearChatInputText();
    const std::size_t length = std::strlen(message);
    const std::size_t packetSize = length + 4;
    unsigned char* packet = static_cast<unsigned char*>(_malloca(packetSize));
    if (packet == nullptr) {
      break;
    }
    *reinterpret_cast<std::uint16_t*>(packet) = ID_CZ_GUILD_CHAT;
    *reinterpret_cast<std::uint16_t*>(packet + 2) = static_cast<std::uint16_t>(packetSize);
    memcpy_s(packet + 4, length, message, length);
    GetRagConnection().Send(*reinterpret_cast<std::uint16_t*>(packet + 2), packet);
    _freea(packet);
    break;
  }
  case MM_CHAT_PARTY: {
    if (std::strlen(g_windowMgr.ChatInputText()) == 0 || g_session.IsBerserkActive() == 1) {
      break;
    }
    char text[0x16A];
    std::strcpy(text, g_windowMgr.ChatInputText());
    if (g_forbiddenWords.Contains(text)) {
      g_forbiddenWords.Mask(text, &(std::string&)std::string(""));
      g_windowMgr.chatInputText.assign(text, std::strlen(text));
    }
    if (this->lastChat == text) {
      ++this->sameChatRepeatCount;
    } else {
      this->sameChatRepeatCount = 0;
    }
    if (this->ShowRestrictedNotice(this->sameChatRepeatCount)) {
      break;
    }
    this->lastChat.assign(text, std::strlen(text));
    if (GetNavigationLinkParser()->HasUnownedItemLink(std::string(g_windowMgr.ChatInputText())) == true) {
      break;
    }
    char message[0x169] = {};
    const char* input = g_windowMgr.ChatInputText();
    const char* prefix = g_serverLanguage->Prefix(false);
    const char* name = g_session.DecodePlayerName();
    StringFormat(message, sizeof(message), static_cast<std::size_t>(-1), "%s : %s%s", name, prefix, input);
    g_windowMgr.ClearChatInputText();
    const std::size_t size = std::strlen(message);
    const std::size_t packetSize = size + 4;
    unsigned char* packet = static_cast<unsigned char*>(_malloca(packetSize));
    if (packet == nullptr) {
      break;
    }
    *reinterpret_cast<std::uint16_t*>(packet) = ID_CZ_REQUEST_CHAT_PARTY;
    *reinterpret_cast<std::uint16_t*>(packet + 2) = static_cast<std::uint16_t>(packetSize);
    memcpy_s(packet + 4, size, message, size);
    GetRagConnection().Send(*reinterpret_cast<std::uint16_t*>(packet + 2), packet);
    _freea(packet);
    break;
  }
  case MM_WHISPERMSG: {
    if (std::strlen(g_windowMgr.ChatInputText()) == 0 || g_session.IsBerserkActive() == 1) {
      break;
    }
    char text[0x152];
    std::strncpy(text, g_windowMgr.ChatInputText(), 0x151);
    text[0x151] = 0;
    if (g_forbiddenWords.Contains(text)) {
      g_forbiddenWords.Mask(text, &(std::string&)std::string(""));
      g_windowMgr.chatInputText.assign(text, std::strlen(text));
    }
    if (g_pendingWhisperCount == 0) {
      if (this->lastChat == text) {
        ++this->sameChatRepeatCount;
      } else {
        this->sameChatRepeatCount = 0;
      }
    }
    if (g_session.m_autoReplyEnabled == 0 && this->ShowRestrictedNotice(this->sameChatRepeatCount)) {
      break;
    }
    this->lastChat.assign(text, std::strlen(text));
    char target[25] = {};
    std::strcpy(target, reinterpret_cast<const char*>(argument1));
    this->lastWhisperName.assign(target, std::strlen(target));
    if (std::strcmp(this->lastWhisperName.c_str(), g_session.DecodePlayerName()) != 0) {
      char message[0x152];
      if (g_inlineCharset != 0) {
        std::strcpy(message, g_serverLanguage->Prefix(false));
        std::strncpy(message + 3, g_windowMgr.ChatInputText(), 0x14E);
      } else {
        std::strncpy(message, g_windowMgr.ChatInputText(), 0x151);
      }
      message[0x151] = 0;
      this->lastWhisper.assign(message, std::strlen(message));
      const std::size_t length = std::strlen(message);
      if (length - 1 <= 0x14F) {
        g_windowMgr.ClearChatInputText();
        this->RecordWhisper(target, reinterpret_cast<const unsigned char*>(message));
        const std::size_t packetSize = length + 28;
        unsigned char* packet = static_cast<unsigned char*>(_malloca(packetSize));
        if (packet == nullptr) {
          break;
        }
        *reinterpret_cast<std::uint16_t*>(packet) = ID_CZ_WHISPER;
        *reinterpret_cast<std::uint16_t*>(packet + 2) = static_cast<std::uint16_t>(packetSize);
        memcpy_s(packet + 4, 24, target, std::min<std::size_t>(24, sizeof(target)));
        memcpy_s(packet + 0x1C, length, message, length);
        GetRagConnection().Send(*reinterpret_cast<std::uint16_t*>(packet + 2), packet);
        _freea(packet);
        break;
      }
    }
    g_windowMgr.ClearChatInputText();
    break;
  }
  case MM_DISCONNECT_CHARACTER: {
    const PACKET_CZ_DISCONNECT_CHARACTER packet{ID_CZ_DISCONNECT_CHARACTER, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_DISCONNECT_ALL_CHARACTER: {
    const PACKET_CZ_DISCONNECT_ALL_CHARACTER packet{ID_CZ_DISCONNECT_ALL_CHARACTER};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_QUERYRSWNAME:
    return reinterpret_cast<int>(this->mapName);
  case MM_CONTACTNPC: {
    if (this->scene->player != nullptr) {
      this->scene->player->SendMsg(nullptr, AM_FREEZE, 0, 0, 0, 0, 0, 0);
    }
    const auto* request = reinterpret_cast<const std::uint32_t*>(argument1);
    if (request[1] == 0x2D) {
      if (this->noMove == 1) {
        break;
      }
      this->noMove = 1;
      this->noMoveStartTick = timeGetTime();
    }
    const PACKET_CZ_CONTACTNPC packet{ID_CZ_CONTACTNPC, request[0], *reinterpret_cast<const std::uint8_t*>(request + 2)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_ADDGUILDPOS: {
    const std::uint32_t guildId = argument1;
    this->guildPosList[guildId].x = argument2;
    this->guildPosList[guildId].y = argument3;
    this->guildPosList[guildId].color = 0xFFFFA6D2;
    break;
  }
  case MM_DELETEGUILDPOS: {
    const auto entry = this->guildPosList.find(static_cast<std::uint32_t>(argument1));
    if (entry != this->guildPosList.end()) {
      this->guildPosList.erase(entry);
    }
    break;
  }
  case MM_DELETEGUILDPOSALL:
    this->guildPosList.erase(this->guildPosList.begin(), this->guildPosList.end());
    break;
  case MM_ADDREGISTERPOS: {
    const std::uint32_t actorId = argument1;
    this->actorPosList[actorId].first = argument2;
    this->actorPosList[actorId].second = argument3;
    break;
  }
  case MM_DELETEREGISTERPOS: {
    const auto position = this->actorPosList.find(static_cast<std::uint32_t>(argument1));
    if (position != this->actorPosList.end()) {
      this->actorPosList.erase(position);
    }
    break;
  }
  case MM_PROCESS_TALK_TYPE:
    this->ExecuteTalkType(argument1, reinterpret_cast<std::string*>(argument2));
    break;
  case MM_ADDPARTYPOS: {
    const std::uint32_t accountId = static_cast<std::uint32_t>(argument1);
    this->partyPosList[accountId].x = argument2;
    this->partyPosList[accountId].y = argument3;
    this->partyPosList[accountId].color = g_session.PartyByAccount(accountId).color;
    break;
  }
  case MM_DELETEPARTYPOSALL:
    this->partyPosList.erase(this->partyPosList.begin(), this->partyPosList.end());
    break;
  case MM_DELETEPARTYPOS: {
    const auto found = this->partyPosList.find(static_cast<std::uint32_t>(argument1));
    if (found != this->partyPosList.end()) {
      this->partyPosList.erase(found);
    }
    break;
  }
  case MM_REQ_ROLE_CHANGE: {
    PACKET_CZ_REQ_ROLE_CHANGE packet;
    packet.packetType = ID_CZ_REQ_ROLE_CHANGE;
    char text[25];
    std::strcpy(text, reinterpret_cast<const char*>(argument1));
    packet.role = static_cast<std::uint32_t>(argument2);
    std::memcpy(packet.name, text, sizeof(packet.name));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_ROLE_CHANGE), &packet);
    break;
  }
  case MM_REQ_EXPEL_MEMBER: {
    PACKET_CZ_REQ_EXPEL_MEMBER packet;
    packet.packetType = ID_CZ_REQ_EXPEL_MEMBER;
    char text[25];
    std::strcpy(text, reinterpret_cast<const char*>(argument1));
    std::memcpy(packet.name, text, sizeof(packet.name));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_EXPEL_MEMBER), &packet);
    break;
  }
  case MM_REQ_EXIT_ROOM:
    if (g_windowMgr.chatRoomWnd != nullptr) {
      const std::uint16_t packet[1] = {ID_CZ_EXIT_ROOM};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_EXIT_ROOM), packet);
    }
    break;
  case MM_REQ_EXCHANGE_ITEM: {
    if (this->IsMenuWindowOpen() == true) {
      break;
    }
    if (g_serviceType == ServiceIndonesia && g_windowMgr.exchangeAcceptWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_DEALING)), 255, 0, 0, 0);
      break;
    }
    this->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
    g_session.ClearTradeItems();
    const std::string name = this->ActorName(argument1);
    if (name.size() > 0) {
      this->exchangeName = name;
      const PACKET_CZ_REQ_EXCHANGE_ITEM packet{ID_CZ_REQ_EXCHANGE_ITEM, static_cast<std::uint32_t>(argument1)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_EXCHANGE_ITEM), &packet);
    }
    break;
  }
  case MM_ACK_EXCHANGE_ITEM: {
    this->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
    g_session.ClearTradeItems();
    const PACKET_CZ_ACK_EXCHANGE_ITEM packet{ID_CZ_ACK_EXCHANGE_ITEM, static_cast<std::uint8_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_ACK_EXCHANGE_ITEM), &packet);
    break;
  }
  case MM_ADD_EXCHANGE_ITEM: {
    if (g_session.HasExchangeItem(static_cast<std::uint32_t>(argument1))) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CAN_DRAG_ITEM_OLNY_ONETIME)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_session.IsExchangeItemListFull() && argument1 != 0) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MAXEXCHANGE_IS_10_KIND)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->isWaitingAddExchangeItem != 0) {
      break;
    }
    this->isWaitingAddExchangeItem = 1;
    const PACKET_CZ_ADD_EXCHANGE_ITEM packet{ID_CZ_ADD_EXCHANGE_ITEM, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
    this->exchangeItemCnt = argument2;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_ADD_EXCHANGE_ITEM), &packet);
    if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
      GameModeReplayValueRecord record;
      record.packetType = 0x08AE;
      record.recordType = REPLAY_UI_EXCHANGE_ITEM_COUNT;
      record.length = 10;
      record.value = this->exchangeItemCnt;
      Replay::Instance().Record(record.length, &record, 0x2A, 0);
    }
    break;
  }
  case MM_CREATE_CHATROOM: {
    const ChatRoomSetting& setting = *reinterpret_cast<const ChatRoomSetting*>(argument1);
    this->chatRoom.title = setting.title;
    this->chatRoom.type = setting.isPublic;
    this->chatRoom.memberCount = setting.memberCount;
    this->chatRoom.memberLimit = setting.limit;
    this->chatRoom.id = setting.roomId;
    this->chatRoom.password = setting.password;
    PACKET_CZ_CREATE_CHATROOM header;
    header.packetType = ID_CZ_CREATE_CHATROOM;
    std::memset(header.password, 0, sizeof(header.password));
    header.packetLength = static_cast<std::uint16_t>(setting.title.size() + sizeof(header));
    std::memcpy(header.password, setting.password.c_str(), setting.password.size());
    header.limit = static_cast<std::uint16_t>(setting.limit);
    header.type = static_cast<std::uint8_t>(setting.isPublic);
    unsigned char packet[0x400];
    std::memcpy(packet, &header, sizeof(header));
    std::memcpy(packet + sizeof(header), setting.title.c_str(), setting.title.size());
    this->RecordChatRoomSettings();
    GetRagConnection().Send(static_cast<std::int16_t>(header.packetLength), packet);
    break;
  }
  case MM_CHANGE_CHATROOM: {
    if (g_windowMgr.chatRoomWnd == nullptr) {
      break;
    }
    const ChatRoomSetting& settings = *reinterpret_cast<const ChatRoomSetting*>(argument1);
    this->chatRoom.title = settings.title;
    this->chatRoom.type = settings.isPublic;
    this->chatRoom.memberCount = settings.memberCount;
    this->chatRoom.memberLimit = settings.limit;
    this->chatRoom.id = settings.roomId;
    this->chatRoom.password = settings.password;
    PACKET_CZ_CHANGE_CHATROOM header;
    header.packetType = ID_CZ_CHANGE_CHATROOM;
    std::memset(header.password, 0, sizeof(header.password));
    header.packetLength = static_cast<std::uint16_t>(settings.title.size() + sizeof(header));
    std::memcpy(header.password, settings.password.c_str(), settings.password.size());
    header.limit = static_cast<std::uint16_t>(settings.limit);
    header.type = static_cast<std::uint8_t>(settings.isPublic);
    unsigned char packet[0x400];
    std::memcpy(packet, &header, sizeof(header));
    std::memcpy(packet + sizeof(header), settings.title.c_str(), settings.title.size());
    this->RecordChatRoomSettings();
    GetRagConnection().Send(static_cast<std::int16_t>(header.packetLength), packet);
    break;
  }
  case MM_REQ_ENTER_ROOM: {
    UIWindow* window = g_windowMgr.chatRoomWnd;
    std::uint32_t& lastTick = this->chatRoomRequestTick;
    if (timeGetTime() > lastTick + 1000U) {
      this->isWaitingEnterRoom = 0;
    }
    if (window || this->isWaitingEnterRoom) {
      break;
    }
    this->isWaitingEnterRoom = 1;
    lastTick = timeGetTime();
    PACKET_CZ_REQ_ENTER_ROOM packet;
    packet.packetType = ID_CZ_REQ_ENTER_ROOM;
    packet.roomId = static_cast<std::uint32_t>(argument1);
    if (argument2) {
      char text[9];
      std::strcpy(text, reinterpret_cast<const char*>(argument2));
      std::memcpy(packet.password, text, sizeof(packet.password));
    } else {
      std::memset(packet.password, 0, sizeof(packet.password));
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_ENTER_ROOM), &packet);
    break;
  }
  case MM_ADD_ITEM_TO_STORE: {
    g_session.FlagInventoryItem(static_cast<std::uint32_t>(argument1));
    if (g_session.m_buyingStoreMode != 0) {
        const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE2 packet{ID_CZ_MOVE_ITEM_FROM_BODY_TO_GUILDSTORAGE, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      break;
    }
      const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE2 packet{ID_CZ_MOVE_ITEM_FROM_BODY_TO_STORE2, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_MOVE_ITEM_FROM_STORE_TO_BODY: {
    g_session.FlagCartItem(static_cast<std::uint32_t>(argument1));
    if (g_session.m_buyingStoreMode != 0) {
        const PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_BODY2 packet{ID_CZ_MOVE_ITEM_FROM_GUILDSTORAGE_TO_BODY, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      break;
    }
      const PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_BODY2 packet{ID_CZ_MOVE_ITEM_FROM_STORE_TO_BODY2, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_INVENTORY_TAB: {
    const PACKET_CZ_INVENTORY_TAB packet{ID_CZ_INVENTORY_TAB, static_cast<std::uint16_t>(argument1), static_cast<std::uint8_t>(argument2 == 1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_MOVE_ITEM_TO_PERSONAL_FROM_STORAGE:
    if (this->IsMenuWindowOpen() != true) {
      g_session.FlagMerchantShopItem(static_cast<std::uint32_t>(argument1));
      const PACKET_CZ_MOVE_ITEM_TO_PERSONAL packet{
        ID_CZ_MOVE_ITEM_TO_PERSONAL, 2, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)
      };
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  case MM_MOVE_ITEM_TO_PERSONAL: {
    g_session.FlagCartItem(static_cast<std::uint32_t>(argument1));
    PACKET_CZ_MOVE_ITEM_TO_PERSONAL packet;
    packet.packetType = ID_CZ_MOVE_ITEM_TO_PERSONAL;
    packet.index = static_cast<std::uint16_t>(argument1);
    packet.amount = static_cast<std::uint32_t>(argument2);
    packet.source = 0;
    if (g_session.m_buyingStoreMode != 0) {
      packet.source = 1;
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_CLOSE_STORE:
    if (g_session.m_buyingStoreMode != 0) {
      const std::uint16_t packet[1] = {ID_CZ_REQ_CLOSE_GUILD_STORAGE};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_CLOSE_GUILD_STORAGE), packet);
    } else {
      const std::uint16_t packet[1] = {ID_CZ_REQNAME_BYGID};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQNAME_BYGID), packet);
    }
    break;
  case MM_MOVE_ITEM_FROM_BODY_TO_CART:
    if (this->IsMenuWindowOpen() != true) {
      g_session.FlagInventoryItem(static_cast<std::uint32_t>(argument1));
      const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_CART packet{
        ID_CZ_MOVE_ITEM_FROM_BODY_TO_CART, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)
      };
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_MOVE_ITEM_FROM_BODY_TO_CART), &packet);
    }
    break;
  case MM_MOVE_ITEM_FROM_CART_TO_BODY:
    if (this->IsMenuWindowOpen() != true) {
      g_session.FlagMerchantShopItem(static_cast<std::uint32_t>(argument1));
      const PACKET_CZ_MOVE_ITEM_FROM_CART_TO_BODY packet{
        ID_CZ_MOVE_ITEM_FROM_CART_TO_BODY, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)
      };
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_MOVE_ITEM_FROM_CART_TO_BODY), &packet);
    }
    break;
  case MM_MOVE_ITEM_FROM_STORE_TO_CART:
    if (this->IsMenuWindowOpen() != true) {
      g_session.FlagCartItem(static_cast<std::uint32_t>(argument1));
      if (g_session.m_buyingStoreMode != 0) {
          const PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_CART packet{ID_CZ_MOVE_ITEM_FROM_GUILDSTORAGE_TO_CART, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      } else {
          const PACKET_CZ_MOVE_ITEM_FROM_STORE_TO_CART packet{ID_CZ_MOVE_ITEM_FROM_STORE_TO_CART, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
        GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_MOVE_ITEM_FROM_STORE_TO_CART), &packet);
      }
    }
    break;
  case MM_MOVE_ITEM_FROM_CART_TO_STORE:
    if (this->IsMenuWindowOpen() == true) {
      break;
    }
    g_session.FlagMerchantShopItem(static_cast<std::uint32_t>(argument1));
    if (g_session.m_buyingStoreMode != 0) {
        const PACKET_CZ_MOVE_ITEM_FROM_CART_TO_STORE packet{ID_CZ_MOVE_ITEM_FROM_CART_TO_GUILDSTORAGE, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    } else {
        const PACKET_CZ_MOVE_ITEM_FROM_CART_TO_STORE packet{ID_CZ_MOVE_ITEM_FROM_CART_TO_STORE, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_MOVE_ITEM_FROM_CART_TO_STORE), &packet);
    }
    break;
  case MM_CONCLUDE_EXCHANGE_ITEM: {
    const std::uint16_t packet[1] = {ID_CZ_CONCLUDE_EXCHANGE_ITEM};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_CONCLUDE_EXCHANGE_ITEM), packet);
    break;
  }
  case MM_CANCEL_EXCHANGE_ITEM: {
    const std::uint16_t packet[1] = {ID_CZ_CANCEL_EXCHANGE_ITEM};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_CANCEL_EXCHANGE_ITEM), packet);
    break;
  }
  case MM_EXEC_EXCHANGE_ITEM: {
    const std::uint16_t packet[1] = {ID_CZ_EXEC_EXCHANGE_ITEM};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_EXEC_EXCHANGE_ITEM), packet);
    break;
  }
  case MM_MAKE_GROUP: {
    if (g_session.partyBlocked != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOPARTY)), 0x6E96FF, 0, 0, 0);
      break;
    }
    if (g_session.PartyCount() != 0) {
      break;
    }
    const char* name = reinterpret_cast<const char*>(argument1);
    if (_mbsstr(reinterpret_cast<const unsigned char*>(name), reinterpret_cast<const unsigned char*>("#"))) {
      g_windowMgr.Confirm(LookupMessage(MSI_NOT_USING_SPECIALLETTERS_ON_PARTYNAME), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    if (std::strlen(name) >= 24) {
      g_windowMgr.Confirm(LookupMessage(MSI_NAMELENGTH_TOO_LONG), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
    g_windowMgr.EnsureWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
    g_session.partyRequestName = name;
    break;
  }
  case MM_WHISPER_FILTER:
    if (g_session.partyBlocked != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOPARTY)), 0x6E96FF, 0, 0, 0);
    } else if (g_session.PartyCount() == 0) {
      g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_HEIGHT_220);
      g_session.partyRequestName = reinterpret_cast<const char*>(argument1);
    }
    break;
  case MM_OPEN_SEEKPARTY_MEMBER:
    g_windowMgr.EnsureWindow(WID_SEEKPARTYMBWND);
    break;
  case MM_OPEN_SEEKPARTY_LIST:
    g_windowMgr.EnsureWindow(WID_SEEKPARTYLISTWND);
    break;
  case MM_CONFORM_MAKEGROUP: {
    if (g_forbiddenWords.Contains(g_session.partyRequestName.c_str())) {
      g_windowMgr.Confirm(LookupMessage(MSI_BAD_SENTANGE), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    PACKET_CZ_MAKE_GROUP2 packet;
    packet.packetType = ID_CZ_MAKE_GROUP2;
    std::strncpy(packet.groupName, g_session.partyRequestName.c_str(), 24);
    packet.itemPickupRule = static_cast<std::uint8_t>(argument2);
    packet.itemDivisionRule = static_cast<std::uint8_t>(argument3);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_MAKE_GROUP2), &packet);
    break;
  }
  case MM_REQ_JOIN_GROUP: {
    const char* name = reinterpret_cast<const char*>(argument1);
    PACKET_CZ_PARTY_JOIN_REQ packet;
    packet.packetType = ID_CZ_PARTY_JOIN_REQ;
    if (std::strlen(name) >= 24) {
      g_windowMgr.Confirm(LookupMessage(MSI_NAMELENGTH_TOO_LONG), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    std::strncpy(packet.name, name, sizeof(packet.name));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    if (g_session.partyLeader != 0) {
      const std::string characterName(name);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>((characterName + LookupMessage(MSI_CHARACTER_PARTY_INVITATION_TO_JOIN)).c_str()), 0xFFFF00, 0, 0, 0);
    }
    break;
  }
  case MM_STARPLACE_ACCEPT: {
    const PACKET_CZ_AGREE_STARPLACE packet{ID_CZ_AGREE_STARPLACE, static_cast<std::uint8_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_AGREE_STARPLACE), &packet);
    break;
  }
  case MM_REQ_JOIN_BABY: {
    const PACKET_CZ_REQ_JOIN_BABY packet{ID_CZ_REQ_JOIN_BABY, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_JOIN_BABY), &packet);
    break;
  }
  case MM_JOIN_GROUP: {
    if (argument2 == 0) {
      g_session.partyName = "";
    } else {
      g_windowMgr.EnsureWindow(WID_MESSENGERGROUPWND);
    }
    const PACKET_CZ_PARTY_JOIN_REQ_ACK packet{ID_CZ_PARTY_JOIN_REQ_ACK, static_cast<std::uint32_t>(argument1), static_cast<std::uint8_t>(argument2 != 0)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_JOIN_COUPLE: {
    PACKET_CZ_JOIN_COUPLE packet;
    packet.packetType = ID_CZ_JOIN_COUPLE;
    packet.gid = this->lastCoupleIds[1];
    packet.aid = this->lastCoupleIds[0];
    packet.answer = static_cast<std::uint32_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_JOIN_COUPLE), &packet);
    break;
  }
  case MM_PARTY_REQ_ACK_MASTER_TO_JOIN: {
    PACKET_CZ_PARTY_REQ_ACK_MASTER_TO_JOIN packet;
    packet.packetType = ID_CZ_PARTY_REQ_ACK_MASTER_TO_JOIN;
    packet.gid = static_cast<std::uint32_t>(argument1);
    packet.accept = static_cast<std::uint8_t>(argument2 != 0);
    packet.aid = static_cast<std::uint32_t>(*reinterpret_cast<const int*>(argument3));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_PARTY_REQ_MASTER_TO_JOIN: {
    PACKET_CZ_PARTY_REQ_MASTER_TO_JOIN packet;
    packet.packetType = ID_CZ_PARTY_REQ_MASTER_TO_JOIN;
    packet.aid = static_cast<std::uint32_t>(*reinterpret_cast<const int*>(argument1));
    packet.gid = static_cast<std::uint32_t>(*reinterpret_cast<const int*>(argument2));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_JOIN_BABY: {
    PACKET_CZ_JOIN_BABY packet;
    packet.packetType = ID_CZ_JOIN_BABY;
    packet.gid = this->lastCoupleIds[1];
    packet.aid = this->lastCoupleIds[0];
    packet.answer = static_cast<std::uint32_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_JOIN_BABY), &packet);
    break;
  }
  case MM_DORIDORI: {
    const std::uint16_t packet[1] = {ID_CZ_DORIDORI};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_DORIDORI), packet);
    break;
  }
  case MM_REQ_LEAVE_GROUP: {
    if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_READY || g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_IN_PROGRESS) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_JOIN_AND_LEAVE_PARTY_IN_MAKING_MEMORIALDUNGEON)), 0xFF, 0, 0, 0);
    }
    const int count = g_session.PartyCount();
    if (g_session.partyLeader != 0) {
      if (count > 1) {
        bool online = false;
        bool transferred = false;
        for (int index = 0; index < count; ++index) {
          const MessengerMember member = g_session.PartyAt(index);
          if (member.accountId == g_session.m_aid) {
            continue;
          }
          if (member.offline == 0) {
            online = true;
            if (member.map == this->mapName) {
              g_modeMgr.currentMode->SendMsg(MM_GROUP_CHANGE_MASTER, member.accountId, 0, 0, 0);
              transferred = true;
              break;
            }
            continue;
          }
        }
        if (!transferred) {
          if (online) {
              g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PARTY_NOT_LEAVE_PARTY_UNTIL_YIELD_PARTYMASTER)), 0xFF, 0, 0, 0);
            break;
          }
          if (g_windowMgr.Confirm(LookupMessage(MSI_PARTY_DO_YOU_WANT_BREAKING_UP), 2, false, false, 0, "메시지", 280, 120, 0) != ID_YES) {
            break;
          }
        }
      } else if (count == 1) {
        g_adventurerAgencyMgr->RequestStop();
      }
    }
    if (g_windowMgr.partyInvitationToWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_PARTYINVITATIONTOWND);
    }
    const std::uint16_t packet[1] = {ID_CZ_REQ_LEAVE_GROUP};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_LEAVE_GROUP), packet);
    break;
  }
  case MM_REQ_EXPEL_GROUP_MEMBER: {
    if (g_session.partyLeader == 0) {
      break;
    }
    PACKET_CZ_REQ_EXPEL_GROUP_MEMBER packet;
    packet.packetType = ID_CZ_REQ_EXPEL_GROUP_MEMBER;
    std::strncpy(packet.name, reinterpret_cast<const char*>(argument1), 24);
    const MessengerMember member = g_session.PartyByName(reinterpret_cast<const char*>(argument1));
    packet.aid = member.accountId;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_EXPEL_GROUP_MEMBER), &packet);
    break;
  }
  case MM_USING_SKILL: {
    if (g_replayAnimationScaling != 0) {
      break;
    }
    const auto* skill = reinterpret_cast<const CSkillInfo*>(argument1);
    if (argument3 == 0 && this->scene->player->isRiding != 0 && !g_session.IsHomunculusSkill(skill->id) && !g_session.IsMercenarySkill(skill->id)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_USE_SKILL_IN_RIDING_STATE)), 0xFF, 0, 0, 0);
      this->CompleteAutomaticSkill(skill->id);
      break;
    }
    this->SendMsg(MM_CANCEL_USE_SKILL, 0, 0, 0, 0);
    if (argument4 == -1) {
      this->ignoreSkillInterval = 1;
    } else {
      this->ignoreSkillInterval = 0;
    }
    switch (skill->type) {
    case SKILLTYPE_TOCHARACTER:
      this->SendMsg(MM_HANG_USE_SKILL, SUT_TO_CHARACTER, argument1, argument2, 0);
      break;
    case SKILLTYPE_TOGROUND:
      this->SendMsg(MM_HANG_USE_SKILL, SUT_TO_GROUND, argument1, argument2, 0);
      break;
    case SKILLTYPE_TOALL:
      this->SendMsg(MM_HANG_USE_SKILL, SUT_TO_ALL, argument1, argument2, 0);
      break;
    case SKILLTYPE_TOME: {
      std::uint32_t target;
      if (g_session.IsHomunculusSkill(skill->id)) {
        target = g_session.m_homunAid;
      } else {
        const bool mercenary = g_session.IsMercenarySkill(skill->id) != 0;
        target = mercenary ? g_session.m_mercenaryAid : g_session.m_aid;
      }
      this->SendMsg(MM_USE_SKILL, skill->id, target, argument2, argument3);
      this->SendMsg(MM_HANG_USE_SKILL, SUT_NOSKILL, 0, 0, 0);
      break;
    }
    case SKILLTYPE_TOITEM:
      this->SendMsg(MM_HANG_USE_SKILL, SUT_TO_ITEM, argument1, argument2, 0);
      break;
    case SKILLTYPE_TOSKILL:
      this->SendMsg(MM_HANG_USE_SKILL, SUT_TO_SKILL, argument1, argument2, 0);
      break;
    default:
      break;
    }
    break;
  }
  case MM_UPGRADE_SKILLLEVEL: {
    this->isReqUpgradeSkillLevel = 1;
    const PACKET_CZ_UPGRADE_SKILLLEVEL packet{ID_CZ_UPGRADE_SKILLLEVEL, static_cast<std::uint16_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_UPGRADE_SKILLLEVEL), &packet);
    break;
  }
  case MM_HANG_USE_SKILL: {
    if (g_windowMgr.LookupWindow(WID_COLLECTIONSYSTEMWND) != nullptr || g_windowMgr.merchantItemMyShopWnd != nullptr) {
      break;
    }
    this->skillUseType = argument1;
    if (argument2 == 0) {
      break;
    }
    const CSkillInfo* skill = reinterpret_cast<const CSkillInfo*>(argument2);
    this->skillId = skill->id;
    this->skillAttackRange = skill->range;
    if (CSkillInfo::UsesLevel(skill->id)) {
      this->skillUseLevel = argument3;
    } else {
      const CSkillInfo learned = g_session.LookupSkill(this->skillId);
      this->skillUseLevel = learned.available != 0 ? learned.level : 0;
    }
    g_pickInvert = IsSupportSkill(this->skillId);
    break;
  }
  case MM_USE_SKILL: {
    const int skillId = argument1;
    if (g_windowMgr.LookupWindow(WID_COLLECTIONSYSTEMWND) != nullptr) {
      this->CompleteAutomaticSkill(skillId);
      break;
    }
    if (argument4 == 0 && this->scene->player->isRiding != 0 && !g_session.IsHomunculusSkill(skillId) && !g_session.IsMercenarySkill(skillId)) {
      const char* message = LookupMessage(MSI_CANNOT_USE_SKILL_IN_RIDING_STATE);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 11, 0, 0);
      this->CompleteAutomaticSkill(skillId);
      break;
    }
    if (this->IsMenuWindowOpen() == true) {
      break;
    }
    this->RecordReplayMessage(event, skillId, argument2, argument3);
    if (skillId == TARGET_SELECTION_SKILL_CAPTURE) {
      if (static_cast<std::uint32_t>(argument2) == g_session.petGid) {
        break;
      }
      const CGameActor* actor = this->scene->GetGameActorByAID(argument2);
      if (actor != nullptr && actor->objectType == PC_TYPE) {
        break;
      }
      g_windowMgr.EnsureWindow(WID_PETTAMINGDECEIVEWND)->SendMsg(nullptr, UM_SET_TARGET, 0, argument2, 0, 0);
      break;
    }
    if (skillId == TARGET_SELECTION_SKILL_COUPLE) {
      const PACKET_CZ_REQ_JOIN_COUPLE packet{ID_CZ_REQ_JOIN_COUPLE, static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_JOIN_COUPLE), &packet);
      break;
    }
    if (skillId == TARGET_SELECTION_SKILL_BABY) {
      char message[256];
      std::sprintf(message, "[ (val1 == 20001) ]");
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x6E96FF, 0, 0, 0);
      const PACKET_CZ_REQ_JOIN_BABY packet{ID_CZ_REQ_JOIN_BABY, static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_JOIN_BABY), &packet);
      break;
    }
    if (skillId == TARGET_SELECTION_SKILL_COLLECTION) {
      if (static_cast<std::uint32_t>(argument2) != g_session.petGid) {
        g_windowMgr.EnsureWindow(WID_COLLECTIONSYSTEMWND)->SendMsg(nullptr, UM_SET_TARGET, 0, argument2, 0, 0);
      }
      break;
    }
    if (g_windowMgr.merchantItemMyShopWnd != nullptr) {
      break;
    }
    if (this->ignoreSkillInterval == 0 && !g_session.IsRequestReady(skillId)) {
      char message[260];
      std::sprintf(message, LookupMessage(MSI_SKILLINTERVAL2), CSkillInfo::DisplayName(skillId));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 11, 0, 0);
      this->CompleteAutomaticSkill(skillId);
      break;
    }
    int skillLevel = argument3;
    if (skillLevel == 0) {
      const CSkillInfo skill = g_session.LookupSkill(skillId);
      if (skill.available != 0) {
        skillLevel = skill.level;
      } else {
        const CSkillInfo pending = g_session.m_skillBundle.Pending(skillId);
        skillLevel = pending.available != 0 ? pending.level : 0;
      }
    }
    if ((!g_session.IsHomunculusSkill(skillId) && !g_session.IsMercenarySkill(skillId) && this->scene->player->render.state == ST_SIT) ||
        g_windowMgr.chatRoomWnd != nullptr) {
      this->CompleteAutomaticSkill(skillId);
      break;
    }
    if (skillId == 154) {
      if (g_session.m_sp < 40) {
        char message[256];
        std::sprintf(message, LookupMessage(MSI_USESKILL_FAIL_SP_INSUFFICIENT));
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 11, 0, 0);
        break;
      }
      if (g_session.cartType <= 0) {
        char message[256];
        std::sprintf(message, LookupMessage(MSI_MUST_EQUIP_CART));
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 11, 0, 0);
        break;
      }
      g_windowMgr.EnsureWindow(WID_SELECTCARTWND);
    } else if (skillId == 41) {
      if (g_session.m_sp < 30) {
        char message[256];
        std::sprintf(message, LookupMessage(MSI_USESKILL_FAIL_SP_INSUFFICIENT));
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 11, 0, 0);
        break;
      }
      if (g_session.cartType <= 0) {
        char message[256];
        std::sprintf(message, LookupMessage(MSI_MUST_EQUIP_CART));
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 11, 0, 0);
        break;
      }
    }
    const std::uint16_t id = static_cast<std::uint16_t>(skillId);
    const std::uint16_t level = static_cast<std::uint16_t>(skillLevel);
    if (g_session.m_automaticSkills.Contains(id)) {
      g_session.m_automaticSkills.Use(static_cast<std::int16_t>(id), static_cast<std::int16_t>(level), argument2);
      break;
    }
    PACKET_CZ_USE_SKILL2 packet;
    packet.packetType = ID_CZ_USE_SKILL2;
    packet.level = static_cast<std::uint16_t>(level);
    packet.skillId = static_cast<std::uint16_t>(id);
    packet.targetId = argument2;
    if (0x5D == packet.skillId) {
      g_session.m_monsterInfoActorId = argument2;
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_USE_SKILL_TOGROUND: {
    if (this->scene->player->isRiding != 0 && !g_session.IsHomunculusSkill(argument1) && !g_session.IsMercenarySkill(argument1)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_USE_SKILL_IN_RIDING_STATE)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->IsMenuWindowOpen() == true) {
      break;
    }
    const auto* request = reinterpret_cast<const int*>(argument1);
    const int skill = request[0];
    const int x = request[1];
    const int y = request[2];
    int level = request[3];
    if (this->ignoreSkillInterval == 0 && !g_session.IsRequestReady(skill)) {
      char message[260];
      std::sprintf(message, LookupMessage(MSI_SKILLINTERVAL2), CSkillInfo::DisplayName(skill));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 0xB, 0, 0);
      break;
    }
    if (level == 0) {
      level = g_session.m_skillBundle.Lookup(skill).level;
    }
    PACKET_CZ_USE_SKILL_TOGROUND3 packet;
    packet.skillId = static_cast<std::uint16_t>(skill);
    packet.packetType = ID_CZ_USE_SKILL_TOGROUND3;
    packet.flag = static_cast<std::uint8_t>(argument2);
    packet.level = static_cast<std::uint16_t>(level);
    packet.x = static_cast<std::uint16_t>(x);
    packet.y = static_cast<std::uint16_t>(y);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_USE_SKILL_TOGROUND_WITH_TALKBOX: {
    const int* request = reinterpret_cast<const int*>(argument1);
    PACKET_CZ_USE_SKILL_TOGROUND_WITHTALKBOX2 packet;
    packet.packetType = ID_CZ_USE_SKILL_TOGROUND_WITHTALKBOX2;
    packet.level = static_cast<std::uint16_t>(request[3]);
    packet.skillId = static_cast<std::uint16_t>(request[0]);
    packet.x = static_cast<std::uint16_t>(request[1]);
    packet.y = static_cast<std::uint16_t>(request[2]);
    if (this->ignoreSkillInterval == 0 && !g_session.IsRequestReady(packet.skillId)) {
      char text[260];
      std::sprintf(text, LookupMessage(MSI_SKILLINTERVAL2), CSkillInfo::DisplayName(packet.skillId));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 11, 0, 0);
      break;
    }
    char* text = packet.contents;
    StringFormat(text, sizeof(packet.contents), static_cast<std::size_t>(-1), "%s", reinterpret_cast<const char*>(request[4]));
    if (g_forbiddenWords.Contains(text)) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_SEND_BECAUSE_INSULT)), 0xFF, 0, 0, 0);
      break;
    }
    if (packet.level == 0) {
      packet.level = static_cast<std::uint16_t>(g_session.m_skillBundle.Lookup(packet.skillId).level);
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_CANCEL_LOCKON: {
    const std::uint16_t packet[1] = {ID_CZ_CANCEL_LOCKON};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_CANCEL_LOCKON), packet);
    break;
  }
  case MM_SELECT_WARPPOINT: {
    PACKET_CZ_SELECT_WARPPOINT packet;
    packet.packetType = ID_CZ_SELECT_WARPPOINT;
    std::strncpy(packet.mapName, reinterpret_cast<const char*>(argument1), sizeof(packet.mapName));
    packet.skillId = static_cast<std::uint16_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_SELECT_WARPPOINT), &packet);
    break;
  }
  case MM_REMEMBER_WARPPOINT: {
    const std::uint16_t packet[1] = {ID_CZ_REMEMBER_WARPPOINT};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REMEMBER_WARPPOINT), packet);
    break;
  }
  case MM_REQ_CARTOFF: {
    const PACKET_CZ_UNINSTALLATION packet{ID_CZ_UNINSTALLATION, static_cast<std::uint8_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_UNINSTALLATION), &packet);
    break;
  }
  case MM_REQ_CLOSESTORE: {
    const std::uint16_t packet[1] = {ID_CZ_REQ_CLOSESTORE};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_CLOSESTORE), packet);
    break;
  }
  case MM_REQ_OPENSTORE: {
    const int count = g_session.GetNumMerchantPurchaseSavedItems();
    char buffer[0x800];
    OpenStorePacket* packet = reinterpret_cast<OpenStorePacket*>(buffer);
    packet->packetId = ID_CZ_REQ_OPENSTORE2;
    packet->length = static_cast<std::int16_t>(85 + count * 8);
    char* title = packet->title;
    if (argument2 == 1) {
      std::strncpy(title, reinterpret_cast<const char*>(argument1), 79);
      title[79] = 0;
      packet->open = 1;
    } else {
      title[0] = 0;
      packet->open = 0;
    }
    if (!g_replayAnimationScaling) {
      g_session.storeTitle = title;
    }
    OpenStoreEntry* entry = packet->entries;
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetMerchantPurchaseSavedItemInfoBySequence(index);
      if (item.itemIndex) {
        entry->index = static_cast<std::uint16_t>(item.itemIndex);
        entry->amount = static_cast<std::uint16_t>(item.quantity);
        entry->price = item.realPrice;
        ++entry;
      }
    }
    if (count == 0) {
      std::memset(&packet->open, 0, 1);
    }
    GetRagConnection().Send(packet->length, packet);
    g_session.ClearMerchantPurchaseSavedItems();
    break;
  }
  case MM_PC_PURCHASE_ITEMLIST_FROMMC: {
    g_session.CopyItems1760To1770();
    const int count = g_session.GetNumMerchantHopeToSellItems();
    const std::uint32_t length = 12U + static_cast<std::uint32_t>(count) * 4U;
    const std::uint16_t packetLength = static_cast<std::uint16_t>(length);
    if (length > 0x800U) {
      break;
    }
    unsigned char packet[0x800];
    *reinterpret_cast<std::uint16_t*>(packet) = ID_CZ_PC_PURCHASE_ITEMLIST_FROMMC2;
    *reinterpret_cast<std::uint16_t*>(packet + 2) = packetLength;
    std::memcpy(packet + 4, &argument1, sizeof(argument1));
    std::memcpy(packet + 8, &argument2, sizeof(argument2));
    for (int index = 0; index < count; ++index) {
      ITEM_INFO item = g_session.GetMerchantHopeToSellItemInfoBySequence(index);
      if (item.itemIndex != 0) {
        std::int16_t entry[2];
        entry[0] = static_cast<std::int16_t>(item.quantity);
        entry[1] = static_cast<std::int16_t>(item.itemIndex);
        std::memcpy(packet + 12 + index * 4, entry, sizeof(entry));
      }
    }
    if (count != 0) {
      GetRagConnection().Send(static_cast<std::int16_t>(packetLength), packet);
    }
    break;
  }
  case MM_REQ_BUY_FROMMC: {
    if (this->scene != nullptr && this->scene->player != nullptr && this->scene->player->render.state == ST_DEAD) {
      break;
    }
    if (static_cast<std::uint32_t>(argument1) == g_session.m_aid || g_windowMgr.merchantItemShopWnd != nullptr) {
      break;
    }
    auto& previousTick = this->merchantShopRequestTick;
    if (timeGetTime() <= previousTick + 1000U) {
      break;
    }
    previousTick = timeGetTime();
    const PACKET_CZ_REQ_BUY_FROMMC packet{ID_CZ_REQ_BUY_FROMMC, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_BUY_FROMMC), &packet);
    break;
  }
  case MM_MOVETO_MAP: {
    PACKET_CZ_MOVETO_MAP packet;
    packet.packetType = ID_CZ_MOVETO_MAP;
    std::strncpy(packet.mapName, reinterpret_cast<const char*>(argument1), sizeof(packet.mapName));
    packet.x = static_cast<std::uint16_t>(argument2);
    packet.y = static_cast<std::uint16_t>(argument3);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_MOVETO_MAP), &packet);
    break;
  }
  case MM_CHANGE_GROUPEXPOPTION: {
    const PACKET_CZ_CHANGE_GROUPEXPOPTION packet{ID_CZ_CHANGE_GROUPEXPOPTION, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_CHANGE_GROUPEXPOPTION), &packet);
    break;
  }
  case MM_SEND_NUMBER_TO_NPC:
    if (this->scene->GetGameActorByAID(argument1) != nullptr) {
      const PACKET_CZ_INPUT_EDITDLG packet{ID_CZ_INPUT_EDITDLG, static_cast<std::uint32_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_INPUT_EDITDLG), &packet);
    }
    break;
  case MM_SEND_TEXT_TO_NPC:
    this->SendNpcInputText(argument1, reinterpret_cast<const char*>(argument2), reinterpret_cast<const char*>(argument3), argument4);
    break;
  case MM_SEND_GUILD_EMBLEM: {
    const int size = argument2;
    if (g_guildInfo.isMaster == 0 || size + 4 > 0x800) {
      break;
    }
    unsigned char packet[0x800];
    entry[0] = ID_CZ_REGISTER_GUILD_EMBLEM_IMG;
    const int length = static_cast<std::uint16_t>(size) + 4;
    entry[1] = static_cast<std::int16_t>(length);
    *reinterpret_cast<int*>(packet) = *reinterpret_cast<int*>(entry);
    std::memcpy(packet + 4, reinterpret_cast<const void*>(argument1), size);
    GetRagConnection().Send(static_cast<std::int16_t>(length), packet);
    break;
  }
  case MM_REQ_CHANGE_MEMBERPOS: {
    if (g_guildInfo.isMaster == 0) {
      break;
    }
    entry[0] = ID_CZ_REQ_CHANGE_MEMBERPOS;
    const int length = static_cast<int>(4U + 12U * g_guildInfo.pendingMemberPositions.size());
    entry[1] = static_cast<std::int16_t>(length);
    if (2048 < static_cast<std::int16_t>(length)) {
      break;
    }
    unsigned char packet[2048];
    *reinterpret_cast<int*>(packet) = *reinterpret_cast<int*>(entry);
    unsigned char* output = packet + sizeof(entry);
    for (auto it = g_guildInfo.pendingMemberPositions.begin(); it != g_guildInfo.pendingMemberPositions.end(); ++it) {
      GuildMemberManageEntry info;
      info.accountId = it->second.accountId;
      info.characterId = it->second.characterId;
      info.positionId = it->second.positionId;
      std::memcpy(output, &info, sizeof(info));
      output += sizeof(info);
    }
    g_guildInfo.pendingMemberPositions.clear();
    GetRagConnection().Send(entry[1], packet);
    break;
  }
  case MM_REQ_CHANGE_GUILD_POSITIONINFO: {
    if (g_guildInfo.isMaster == 0) {
      break;
    }
    auto& positions = g_guildInfo.pendingPositionChanges;
    entry[0] = ID_CZ_REG_CHANGE_GUILD_POSITIONINFO;
    const int length = static_cast<int>(sizeof(entry) + sizeof(GUILD_REG_POSITION_INFO) * positions.size());
    entry[1] = static_cast<std::int16_t>(length);
    if (0x800 < static_cast<std::int16_t>(length)) {
      break;
    }
    unsigned char packet[0x800];
    *reinterpret_cast<int*>(packet) = *reinterpret_cast<int*>(entry);
    int index = 0;
    for (auto it = positions.begin(); it != positions.end(); ++it) {
      const GuildPositionEntry& position = it->second;
      GUILD_REG_POSITION_INFO info;
      info.positionId = position.positionId;
      int right = 0;
      if (position.canInvite != 0) {
        right = 1;
      }
      if (position.canExpel != 0) {
        right |= 0x10;
      }
      if (position.canStorage != 0) {
        right |= 0x100;
      }
      info.right = right;
      info.ranking = position.id;
      info.payRate = position.tax;
      std::strncpy(info.positionName, position.name.c_str(), sizeof(info.positionName) - 1);
      info.positionName[sizeof(info.positionName) - 1] = 0;
      std::memcpy(packet + sizeof(entry) + index * sizeof(info), &info, sizeof(info));
      ++index;
    }
    positions.clear();
    GetRagConnection().Send(entry[1], packet);
    break;
  }
  case MM_REQ_GUILD_MENUINTERFACE: {
    const std::uint16_t packet[1] = {ID_CZ_REQ_GUILD_MENUINTERFACE};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_GUILD_MENUINTERFACE), packet);
    break;
  }
  case MM_REQ_DISORGANIZE_GUILD: {
    if (g_guildInfo.isMaster == 0) {
      break;
    }
    PACKET_CZ_REQ_DISORGANIZE_GUILD packet;
    packet.packetType = ID_CZ_REQ_DISORGANIZE_GUILD;
    const char* name = reinterpret_cast<const char*>(argument1);
    std::strncpy(packet.key, name, 39);
    packet.key[39] = 0;
    if (std::strcmp(name, g_guildInfo.guildName.c_str()) != 0) {
      g_windowMgr.Confirm(LookupMessage(MSI_DISORGANIZE_GUILD_FAILURE), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_DISORGANIZE_GUILD), &packet);
    break;
  }
  case MM_REQ_GUILD_MENU: {
    const PACKET_CZ_REQ_GUILD_MENU packet{ID_CZ_REQ_GUILD_MENU, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_GUILD_MENU), &packet);
    break;
  }
  case MM_REQ_OPEN_MEMBER_INFO: {
    const PACKET_CZ_REQ_OPEN_MEMBER_INFO packet{ID_CZ_REQ_OPEN_MEMBER_INFO, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_OPEN_MEMBER_INFO), &packet);
    break;
  }
  case MM_REQ_LEAVE_GUILD: {
    PACKET_CZ_REQ_LEAVE_GUILD packet;
    packet.packetType = ID_CZ_REQ_LEAVE_GUILD;
    packet.guildId = g_guildInfo.m_guildId;
    packet.accountId = g_session.m_aid;
    packet.characterId = g_session.m_gid;
    if (g_inlineCharset) {
      std::strcpy(packet.reason, g_serverLanguage->Prefix(false));
      std::strncpy(packet.reason + 3, reinterpret_cast<const char*>(argument1), 36);
    } else {
      std::strncpy(packet.reason, reinterpret_cast<const char*>(argument1), 39);
    }
    packet.reason[39] = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_LEAVE_GUILD), &packet);
    break;
  }
  case MM_REQ_BAN_GUILD: {
    if (g_guildInfo.isMaster == 0 && g_guildInfo.canExpel == 0) {
      break;
    }
    PACKET_CZ_REQ_BAN_GUILD packet;
    packet.packetType = ID_CZ_REQ_BAN_GUILD;
    const std::uint32_t* ids = reinterpret_cast<const std::uint32_t*>(argument1);
    packet.guildId = ids[0];
    packet.accountId = ids[1];
    packet.characterId = ids[2];
    if (g_inlineCharset != 0) {
      std::strcpy(packet.reason, g_serverLanguage->Prefix(false));
      std::strncpy(packet.reason + 3, reinterpret_cast<const char*>(argument2), 0x24);
    } else {
      std::strncpy(packet.reason, reinterpret_cast<const char*>(argument2), 0x27);
    }
    packet.reason[0x27] = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_BAN_GUILD), &packet);
    break;
  }
  case MM_REQ_MAKE_GUILD: {
    const char* name = reinterpret_cast<const char*>(argument1);
    char text[256];
    char edge[2];
    std::memcpy(edge, name, 2);
    if (std::strcmp(edge, "\xA1\xA1") == 0) {
      std::sprintf(text, LookupMessage(MSI_GUILDNAME_CHECK));
      if (std::strstr(text, "NO MSG")) {
        std::sprintf(text, "Can NOT use space in Guild Name !!");
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6E96FF, 0, 0, 0);
      break;
    }
    std::memcpy(edge, name + std::strlen(name) - 2, 2);
    if (std::strcmp(edge, "\xA1\xA1") == 0) {
      std::sprintf(text, LookupMessage(MSI_GUILDNAME_CHECK));
      if (std::strstr(text, "NO MSG")) {
        std::sprintf(text, "Can NOT use space in Guild Name !!");
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6E96FF, 0, 0, 0);
      break;
    }
    if (std::strchr(name, ' ')) {
      std::sprintf(text, LookupMessage(MSI_GUILDNAME_CHECK));
      if (std::strstr(text, "NO MSG")) {
        std::sprintf(text, "Can NOT use space in Guild Name !!");
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6E96FF, 0, 0, 0);
      break;
    }
    if (g_forbiddenWords.Contains(name) == true) {
      StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), LookupMessage(MSI_CANNOT_REGISTER_NAME_THAT_CONTAINS_BADWORDS));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6E96FF, 0, 0, 0);
      break;
    }
    if (g_serviceType == ServiceBrazil && std::strchr(name, 0x2323)) {
      g_windowMgr.Confirm(LookupMessage(MSI_BILLING_1), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    if (std::strlen(name) >= 24) {
      g_windowMgr.Confirm(LookupMessage(MSI_NAMELENGTH_TOO_LONG), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    if (g_modeMgr.GetGameMode()->scene->player->hasSp == 1) {
      std::sprintf(text, LookupMessage(MSI_JOINED_IN_CLAN));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6E96FF, 0, 0, 0);
      break;
    }
    PACKET_CZ_REQ_MAKE_GUILD packet;
    packet.packetType = ID_CZ_REQ_MAKE_GUILD;
    packet.gid = g_session.m_gid;
    std::strncpy(packet.name, name, 23);
    packet.name[23] = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_MAKE_GUILD), &packet);
    break;
  }
  case MM_JOIN_GUILD: {
    const PACKET_CZ_JOIN_GUILD packet{ID_CZ_JOIN_GUILD, static_cast<std::uint32_t>(argument1), static_cast<std::uint32_t>(argument2)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_JOIN_GUILD), &packet);
    break;
  }
  case MM_REQ_JOIN_GUILD: {
    CGameActor* actor = this->scene->GetGameActorByAID(argument1);
    if (actor == nullptr || actor->hasSp != 0) {
      break;
    }
    PACKET_CZ_REQ_JOIN_GUILD packet;
    packet.packetType = ID_CZ_REQ_JOIN_GUILD;
    packet.targetAid = static_cast<std::uint32_t>(argument1);
    packet.gid = g_session.m_gid;
    packet.aid = g_session.m_aid;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_JOIN_GUILD), &packet);
    break;
  }
  case MM_REQ_JOIN_GUILD2: {
    if (g_guildInfo.m_guildId == 0 || g_guildInfo.canInvite == 0) {
      break;
    }
    const char* name = reinterpret_cast<const char*>(argument1);
    PACKET_CZ_REQ_JOIN_GUILD2 packet;
    packet.packetType = ID_CZ_REQ_JOIN_GUILD2;
    if (std::strlen(name) >= 24) {
      g_windowMgr.Confirm(LookupMessage(MSI_NAMELENGTH_TOO_LONG), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    std::strncpy(packet.name, name, sizeof(packet.name));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_JOIN_GUILD2), &packet);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_REQ_JOIN_GUILD), name).c_str()), 0xFFFF00, 0, 0, 0);
    break;
  }
  case MM_TESTPACKET: {
    const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet{ID_CZ_MOVE_ITEM_FROM_BODY_TO_STORE, 2};
    GetRagConnection().Send(4, &packet);
    break;
  }
  case MM_REQ_GIVE_MANNER_POINT:
    if (g_serviceMode != ServerInstantEvent) {
      const PACKET_CZ_REQ_GIVE_MANNER_POINT packet{
        ID_CZ_REQ_GIVE_MANNER_POINT, static_cast<std::uint32_t>(argument1), static_cast<std::uint8_t>(argument2),
        static_cast<std::uint16_t>(std::min(std::max(argument3, 0), 30000))
      };
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_GIVE_MANNER_POINT), &packet);
    }
    break;
  case MM_GUILD_NOTICE: {
    PACKET_CZ_GUILD_NOTICE packet;
    packet.packetType = ID_CZ_GUILD_NOTICE;
    packet.guildId = static_cast<std::uint32_t>(argument1);
    if (g_inlineCharset != 0) {
      std::strcpy(packet.subject, g_serverLanguage->Prefix(false));
      std::strncpy(packet.subject + 3, reinterpret_cast<const char*>(argument2), 0x38);
      std::strcpy(packet.notice, g_serverLanguage->Prefix(false));
      std::strncpy(packet.notice + 3, reinterpret_cast<const char*>(argument3), 0x74);
    } else {
      std::strncpy(packet.subject, reinterpret_cast<const char*>(argument2), 0x3B);
      std::strncpy(packet.notice, reinterpret_cast<const char*>(argument3), 0x77);
    }
    packet.subject[0x3B] = 0;
    packet.notice[0x77] = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_GUILD_NOTICE), &packet);
    break;
  }
  case MM_REQ_ALLY_GUILD: {
    const PACKET_CZ_REQ_ALLY_GUILD packet{ID_CZ_REQ_ALLY_GUILD, static_cast<std::uint32_t>(argument1), g_session.m_aid, g_session.m_gid};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_ALLY_GUILD), &packet);
    break;
  }
  case MM_ALLY_GUILD: {
    const PACKET_CZ_ALLY_GUILD packet{ID_CZ_ALLY_GUILD, static_cast<std::uint32_t>(argument1), static_cast<std::uint32_t>(argument2)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_ALLY_GUILD), &packet);
    break;
  }
  case MM_REQ_ITEMIDENTIFY: {
    const PACKET_CZ_REQ_ITEMIDENTIFY packet{ID_CZ_REQ_ITEMIDENTIFY, static_cast<std::uint16_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_ITEMIDENTIFY), &packet);
    break;
  }
  case MM_PETEGG_SELECT_FROM_LIST: {
    const PACKET_CZ_SELECT_PETEGG packet{ID_CZ_SELECT_PETEGG, static_cast<std::uint16_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_SELECT_PETEGG), &packet);
    break;
  }
  case MM_REPAIRITEM_SELECT_FROM_LIST: {
    PACKET_CZ_REQ_ITEMREPAIR2 packet;
    packet.packetType = ID_CZ_REQ_ITEMREPAIR2;
    if (argument1 == -1) {
      std::memset(packet.item, 0xFF, 2);
    } else {
      std::memcpy(packet.item, reinterpret_cast<const void*>(argument1), sizeof(packet.item));
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_ITEMREPAIR2), &packet);
    break;
  }
  case MM_REFINEITEM_SELECT_FROM_LIST: {
    const PACKET_CZ_REQ_WEAPONREFINE packet{ID_CZ_REQ_WEAPONREFINE, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_WEAPONREFINE), &packet);
    break;
  }
  case MM_REQ_ITEMCOMPOSITION_LIST: {
    this->cardItemIndex = argument1;
    const PACKET_CZ_REQ_ITEMCOMPOSITION_LIST packet{ID_CZ_REQ_ITEMCOMPOSITION_LIST, static_cast<std::uint16_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_ITEMCOMPOSITION_LIST), &packet);
    break;
  }
  case MM_REQ_ITEMCOMPOSITION: {
    PACKET_CZ_REQ_ITEMCOMPOSITION packet;
    packet.packetType = ID_CZ_REQ_ITEMCOMPOSITION;
    packet.equipIndex = static_cast<std::uint16_t>(argument1);
    packet.cardIndex = static_cast<std::uint16_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_ITEMCOMPOSITION), &packet);
    break;
  }
  case MM_REQ_HOSTILE_GUILD: {
    const PACKET_CZ_REQ_HOSTILE_GUILD packet{ID_CZ_REQ_HOSTILE_GUILD, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_HOSTILE_GUILD), &packet);
    break;
  }
  case MM_REQ_DELETE_RELATED_GUILD: {
    const PACKET_CZ_REQ_DELETE_RELATED_GUILD packet{
      ID_CZ_REQ_DELETE_RELATED_GUILD, static_cast<std::uint32_t>(argument1), static_cast<std::uint32_t>(argument2)
    };
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_DELETE_RELATED_GUILD), &packet);
    break;
  }
  case MM_REQ_DISCONNECT: {
    const std::uint16_t packet[2] = {ID_CZ_REQ_DISCONNECT, 0};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_DISCONNECT), packet);
    break;
  }
  case MM_REQ_MAKING_ITEM: {
    PACKET_CZ_REQMAKINGITEM packet;
    packet.packetType = ID_CZ_REQMAKINGITEM;
    packet.itemId = static_cast<std::uint32_t>(argument1);
    if (argument1 == 0) {
      packet.material3 = 0;
      packet.material2 = 0;
      packet.material1 = 0;
    } else {
      const ITEM_INFO* materials = reinterpret_cast<const ITEM_INFO*>(argument2);
      packet.material1 = static_cast<std::uint32_t>(std::atoi(materials[0].itemId.c_str()));
      packet.material2 = static_cast<std::uint32_t>(std::atoi(materials[1].itemId.c_str()));
      packet.material3 = static_cast<std::uint32_t>(std::atoi(materials[2].itemId.c_str()));
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQMAKINGITEM), &packet);
    break;
  }
  case MM_BEGIN_DRAG_FROM_METALPROCESSWND: {
    const char* itemId = reinterpret_cast<const char*>(argument1);
    this->ClearDrag();
    this->drag.source = DRAG_METAL_PROCESS;
    this->drag.name = itemId;
    this->drag.resource = g_session.ItemDragResource(itemId, 1);
    break;
  }
  case MM_ITEMPICKUP: {
    const PACKET_CZ_ITEM_PICKUP2 packet{ID_CZ_ITEM_PICKUP2, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQUEST_ACT:
    if (this->scene->player->isRiding != 0 && (argument1 == REQUEST_ACTION_ATTACK_REPEAT || argument1 == REQUEST_ACTION_ATTACK)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_ATTACK_IN_RIDING_STATE)), 0xFF, 0, 0, 0);
    } else {
      PACKET_CZ_REQUEST_ACT2 packet;
      packet.packetType = ID_CZ_REQUEST_ACT2;
      packet.action = static_cast<std::uint8_t>(argument1);
      packet.targetId = static_cast<std::uint32_t>(argument2);
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  case MM_REQUEST_MOVE:
    if (this->IsMenuWindowOpen() != true) {
      const PACKET_CZ_REQUEST_MOVE2 packet{
        ID_CZ_REQUEST_MOVE2, static_cast<std::uint8_t>(argument1 >> 2), static_cast<std::uint8_t>(((argument2 >> 4) & 0x3F) | (argument1 << 6)),
        static_cast<std::uint8_t>(argument2 << 4)
      };
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  case MM_CHANGE_DIRECTION: {
    PACKET_CZ_CHANGE_DIRECTION2 packet;
    packet.packetType = ID_CZ_CHANGE_DIRECTION2;
    packet.direction = static_cast<std::uint8_t>(argument1);
    packet.headDirection = static_cast<std::uint16_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_GUILD_MEMBER_STATUS_CHANGE:
    if (g_serviceOptions.Get(TT_LOGINOUT_ON_OFF)) {
      const char* name = reinterpret_cast<const char*>(argument1);
      char message[128];
      switch (argument2) {
      case 1:
        std::sprintf(message, LookupMessage(MSI_GUILD_MEMBER_STATUS_ONLINE), name);
        break;
      case 0:
        std::sprintf(message, LookupMessage(MSI_GUILD_MEMBER_STATUS_OFFLINE), name);
        break;
      default:
        return 0;
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF00, 4, 0, 0);
    }
    break;
  case MM_QUIT_TO_IDENTRY:
    g_charServerAccountIdPending = 0;
    g_loginStartMode = LOGIN_STATE_LOGIN;
    g_modeMgr.Switch(0, "login.rsw");
    break;
  case MM_RESET_PARAMETER: {
    PACKET_CZ_RESET packet;
    packet.packetType = ID_CZ_RESET;
    switch (argument1) {
    case 1:
      packet.type = 1;
      g_session.m_skillBundle.ResetFirstLevelChange();
      break;
    default:
      packet.type = 0;
      break;
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_CHANGE_MAPTYPE: {
    const PACKET_CZ_CHANGE_MAPTYPE packet{
      ID_CZ_CHANGE_MAPTYPE, static_cast<std::uint16_t>(argument1), static_cast<std::uint16_t>(argument2), static_cast<std::uint16_t>(argument3 != 0)
    };
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_CHANGE_EFFECTSTATE: {
    const PACKET_CZ_CHANGE_EFFECTSTATE packet{ID_CZ_CHANGE_EFFECTSTATE, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_PET_RENAME: {
    PACKET_CZ_RENAME_PET packet;
    packet.packetType = ID_CZ_RENAME_PET;
    const char* text = reinterpret_cast<const char*>(argument1);
    const int length = static_cast<int>(std::strlen(text));
    if (length < 24) {
      std::memcpy(packet.name, text, length + 1);
    } else {
      std::memcpy(packet.name, text, 24);
      packet.name[23] = 0;
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_PETEGG_INFO: {
    const PACKET_CZ_PETEGG_INFO packet{ID_CZ_PETEGG_INFO, static_cast<std::uint16_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_PET_ACT: {
    if (argument1 == -1 || (argument1 % 10 < 2 && g_session.m_petFriendly / 10 < 90 && !g_session.IsAdminSubMode(ADMIN_SUBMODE_COMPANION_DEBUG))) {
      break;
    }
    const PACKET_CZ_PET_ACT packet{ID_CZ_PET_ACT, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_COMMAND_PET: {
    if (argument3 == 1) {
      const int foodId = g_session.GetPetFood(g_session.petJob);
      const int quantity = g_session.LookupClientItem(foodId, 0).quantity;
      if (quantity > 0) {
        const PACKET_CZ_COMMAND_PET packet{ID_CZ_COMMAND_PET, static_cast<std::uint8_t>(argument1)};
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      } else {
        ITEM_INFO item;
        item.SetItemId(foodId);
        char name[260]{};
        int capacity = sizeof(name);
        item.GetIdDisplayName(name, capacity, 0);
        std::string text = FormatOwnedString(LookupMessage(MSI_NOT_EXIST_PET_FOOD), name);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0x1E1EF5, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(text.c_str()), 0x1E1EF5, 0, 0, 0);
      }
    } else {
      const PACKET_CZ_COMMAND_PET packet{ID_CZ_COMMAND_PET, static_cast<std::uint8_t>(argument1)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  }
  case MM_PETDECEIVE_SHOOT: {
    const PACKET_CZ_TRYCAPTURE_MONSTER packet{ID_CZ_TRYCAPTURE_MONSTER, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_TRYCAPTURE_MONSTER), &packet);
    break;
  }
  case MM_REQ_GIVE_MANNER_POINT_PLUS:
    this->SendMsg(MM_REQ_GIVE_MANNER_POINT, this->menuTargetAid, MP_PLUS, argument1, 0);
    g_session.DeleteProhibitionLog(this->menuTargetAid, argument1);
    break;
  case MM_REQ_GIVE_MANNER_POINT_MINUS:
    this->SendMsg(MM_REQ_GIVE_MANNER_POINT, this->menuTargetAid, MP_MINUS, argument1, 0);
    g_session.AddProhibitionLog(this->menuTargetAid, argument1);
    break;
  case MM_ARROW_FROM_LIST: {
    const PACKET_CZ_REQ_MAKINGARROW packet{ID_CZ_REQ_MAKINGARROW, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_MAKINGARROW), &packet);
    break;
  }
  case MM_ITEM_FROM_LIST: {
    PACKET_CZ_REQ_MAKINGITEM packet;
    packet.packetType = ID_CZ_REQ_MAKINGITEM;
    packet.itemId = static_cast<std::uint32_t>(argument1);
    packet.type = static_cast<std::uint16_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_MAKINGITEM), &packet);
    break;
  }
  case MM_SELECT_CART:
    if (argument2 != 0) {
      PACKET_CZ_SELECTCART packet;
      packet.packetType = ID_CZ_SELECTCART;
      packet.type = static_cast<std::uint8_t>(argument1);
      packet.identity = static_cast<std::uint32_t>(argument2);
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_SELECTCART), &packet);
    } else {
      const PACKET_CZ_REQ_CHANGECART packet{ID_CZ_REQ_CHANGECART, static_cast<std::uint16_t>(argument1)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_CHANGECART), &packet);
    }
    break;
  case MM_ITEM_CREATE:
    if (argument1 != 0) {
      PACKET_CZ_ITEM_CREATE_EX packet;
      std::memset(packet.command, 0, sizeof(packet.command));
      packet.packetType = ID_CZ_ITEM_CREATE_EX;
      StringFormat(packet.command, sizeof(packet.command), static_cast<std::size_t>(-1), "%s", reinterpret_cast<const char*>(argument1));
      GetRagConnection().Send(0x66, &packet);
    }
    break;
  case MM_REMOVE_TO_AID: {
    const PACKET_CZ_REMOVE_AID_SSO packet{ID_CZ_REMOVE_AID_SSO, static_cast<std::uint32_t>(std::atoi(reinterpret_cast<const char*>(argument1)))};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REMOVE_AID_SSO), &packet);
    break;
  }
  case MM_SHIFT_TO_GID: {
    PACKET_CZ_SHIFT packet{ID_CZ_SHIFT, {}};
    std::strcpy(packet.name, reinterpret_cast<const char*>(argument1));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_SHIFT), &packet);
    break;
  }
  case MM_RECALL_AID: {
    const PACKET_CZ_RECALL_SSO packet{ID_CZ_RECALL_SSO, static_cast<std::uint32_t>(std::atoi(reinterpret_cast<const char*>(argument1)))};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_RECALL_SSO), &packet);
    break;
  }
  case MM_RECALL_GID: {
    PACKET_CZ_RECALL_GID packet{ID_CZ_RECALL_GID, {}};
    std::strcpy(packet.name, reinterpret_cast<const char*>(argument1));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_RECALL_GID), &packet);
    break;
  }
  case MM_CHECK_ID: {
    PACKET_CZ_REQ_STATUS_GM packet{ID_CZ_REQ_STATUS_GM, {}};
    std::memcpy(packet.name, reinterpret_cast<const void*>(argument1), sizeof(packet.name));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_STATUS_GM), &packet);
    char text[256];
    std::sprintf(text, "[ %s ]", packet.name);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6EFA9B, 0, 0, 0);
    break;
  }
  case MM_RC_ID: {
    PACKET_CZ_REQ_GIVE_MANNER_BYNAME packet{ID_CZ_REQ_GIVE_MANNER_BYNAME, {}};
    std::memcpy(packet.name, reinterpret_cast<const void*>(argument1), sizeof(packet.name));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_GIVE_MANNER_BYNAME), &packet);
    break;
  }
  case MM_BILLING_INFO: {
    const PACKET_CZ_REQ_REMAINTIME packet{ID_CZ_REQ_REMAINTIME};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_SELECT_SPELL: {
    const PACKET_CZ_SELECTAUTOSPELL packet{ID_CZ_SELECTAUTOSPELL, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_SKILL_SELECT_RESPONSE: {
    PACKET_CZ_SKILL_SELECT_RESPONSE packet;
    packet.packetType = ID_CZ_SKILL_SELECT_RESPONSE;
    packet.skillId = static_cast<std::uint16_t>(argument1);
    packet.why = static_cast<std::uint32_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_SONG_TALK: {
    CFile file;
    const char* path = nullptr;
    if (g_serviceType != ServiceGermany) {
      if (argument1 == 0) {
        path = "DC_scream.txt";
      } else if (argument1 == 1) {
        path = "BA_frostjoke.txt";
      }
    } else {
      if (argument1 == 0) {
        path = "english\\DC_scream.txt";
      } else if (argument1 == 1) {
        path = "english\\BA_frostjoke.txt";
      }
    }
    if (!file.Open(path, 0, true, false)) {
      break;
    }
    const int size = static_cast<int>(file.GetSize());
    char* data = new char[size + 1];
    file.Read(data, size);
    data[size] = 0;
    file.Close();
    std::string currentLine;
    currentLine = "";
    std::vector<std::string> lines;
    signed char line = 0;
    unsigned int length = 0;
    int selected;
    if (argument1 == 0) {
      selected = std::rand() % 114 + 1;
    } else if (argument1 == 1) {
      selected = std::rand() % 117 + 1;
    }
    char text[0x100];
    for (int index = 0; index < size; ++index) {
      const char value = data[index];
      if (value == '\r') {
        line = static_cast<signed char>(static_cast<unsigned char>(line) + 1);
      }
      if (line == selected) {
        if (value != '\r' && value != '\n' && value != '\t') {
          text[length++] = value;
          text[length] = 0;
        }
      } else if (line == selected + 1) {
        break;
      }
    }
    if (data != nullptr) {
      delete[] data;
    }
    char message[0x16A];
    std::sprintf(message, "%s : %s", g_session.DecodePlayerName(), DecodeMessageRot(text));
    message[0x169] = 0;
    const std::size_t messageLength = std::strlen(message);
    g_windowMgr.ClearChatInputText();
    unsigned char packet[0x400];
    const std::uint16_t header[2] = {ID_CZ_MOVE_ITEM_FROM_BODY_TO_STORE, static_cast<std::uint16_t>(messageLength + 5)};
    std::memcpy(packet, header, sizeof(header));
    std::memcpy(packet + 4, message, messageLength + 1);
    GetRagConnection().Send(static_cast<std::uint16_t>(messageLength + 5), packet);
    break;
  }
  case MM_JOIN_FRIEND: {
    if (argument3 != 0) {
      g_windowMgr.EnsureWindow(WID_MESSENGERGROUPWND)->SendMsg(nullptr, UM_COMMAND, ID_RADIOBTN, 1, 0, 0);
    }
    const PACKET_CZ_ACK_REQ_ADD_FRIENDS packet{
      ID_CZ_ACK_REQ_ADD_FRIENDS, static_cast<std::uint32_t>(argument1), static_cast<std::uint32_t>(argument2), static_cast<std::uint32_t>(argument3)
    };
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_DELETE_FRIEND: {
    const PACKET_CZ_DELETE_FRIENDS packet{ID_CZ_DELETE_FRIENDS, static_cast<std::uint32_t>(argument1), static_cast<std::uint32_t>(argument2)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_DELETE_FRIENDS), &packet);
    break;
  }
  case MM_COMMAND_HOMUN: {
    const PACKET_CZ_COMMAND_MER packet{ID_CZ_COMMAND_MER, 0, static_cast<std::uint8_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_MER_RENAME: {
    PACKET_CZ_RENAME_MER packet;
    packet.packetType = ID_CZ_RENAME_MER;
    const char* text = reinterpret_cast<const char*>(argument1);
    const int length = static_cast<int>(std::strlen(text));
    if (length < 24) {
      std::memcpy(packet.name, text, length + 1);
    } else {
      std::memcpy(packet.name, text, 24);
      packet.name[23] = 0;
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_COMMAND_MER: {
    const PACKET_CZ_MER_COMMAND packet{ID_CZ_MER_COMMAND, static_cast<std::uint8_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_GET_MAIL_LIST: {
    const PACKET_CZ_MAIL_GET_LIST packet{ID_CZ_MAIL_GET_LIST};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_SEND_MAIL: {
    const auto& request = *reinterpret_cast<const RodexSendMailRequest*>(argument1);
    if (g_forbiddenWords.Contains(request.title.c_str()) == true) {
      g_windowMgr.Confirm(LookupMessage(MSI_ERROR_INCLUDE_VALGARISM), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    if (g_forbiddenWords.Contains(request.body.c_str()) == true) {
      g_windowMgr.Confirm(LookupMessage(MSI_ERROR_INCLUDE_VALGARISM), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    g_session.RestoreSelectionItems();
    g_session.ClearItemQuantities();
    PACKET_CZ_REQ_SEND_RODEX2 header;
    header.packetType = ID_CZ_REQ_SEND_RODEX2;
    header.receiverId = request.recipientId;
    header.zeny = request.zeny;
    strcpy_s(header.receiverName, 24, request.recipient.c_str());
    strcpy_s(header.senderName, 24, g_session.DecodePlayerName());
    header.titleLength = static_cast<std::int16_t>(request.title.size() + 1);
    header.bodyLength = static_cast<std::int16_t>(request.body.size() + 1);
    std::vector<char> packet;
    packet.insert(packet.end(), reinterpret_cast<char*>(&header), reinterpret_cast<char*>(&header + 1));
    packet.insert(packet.end(), request.title.c_str(), request.title.c_str() + header.titleLength);
    packet.insert(packet.end(), request.body.c_str(), request.body.c_str() + header.bodyLength);
    PACKET_CZ_REQ_SEND_RODEX2* sent = reinterpret_cast<PACKET_CZ_REQ_SEND_RODEX2*>(packet.data());
    sent->packetLength = static_cast<std::int16_t>(packet.size());
    GetRagConnection().Send(sent->packetLength, packet.data());
    g_windowMgr.CloseWindow(WID_RODEXCOMPOSEWND);
    break;
  }
  case MM_CANCEL_WRITE_RODEX: {
    const PACKET_CZ_REQ_CANCEL_WRITE_RODEX packet{ID_CZ_REQ_CANCEL_WRITE_RODEX};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    g_session.RestoreSelectionItems();
    g_session.ClearItemQuantities();
    break;
  }
  case MM_RESET_MAIL_ITEM: {
    const PACKET_CZ_MAIL_RESET_ITEM packet{ID_CZ_MAIL_RESET_ITEM, static_cast<std::uint16_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_OPEN_MAIL: {
    const PACKET_CZ_REQ_READ_RODEX packet{ID_CZ_REQ_READ_RODEX, static_cast<std::uint8_t>(argument2), static_cast<std::int64_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_ADD_MAIL_ITEM: {
    if (g_modeMgr.GetGameMode()->IsMenuWindowOpen() == true) {
      break;
    }
    const PACKET_CZ_REQ_ADD_ITEM_RODEX packet{ID_CZ_REQ_ADD_ITEM_RODEX, static_cast<std::uint16_t>(argument1), static_cast<std::uint16_t>(argument2)};
    g_session.m_requestedCommandValue = static_cast<std::int16_t>(argument2);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REMOVE_RODEX_ITEM: {
    if (g_modeMgr.GetGameMode()->IsMenuWindowOpen() == true) {
      break;
    }
    const PACKET_CZ_REQ_REMOVE_RODEX_ITEM packet{ID_CZ_REQ_REMOVE_RODEX_ITEM, static_cast<std::uint16_t>(argument1), static_cast<std::uint16_t>(argument2)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_RETURN_MAIL: {
    PACKET_CZ_REQ_MAIL_RETURN packet;
    packet.packetType = ID_CZ_REQ_MAIL_RETURN;
    packet.mailId = static_cast<std::uint32_t>(argument1);
    std::memcpy(packet.receiveName, reinterpret_cast<const void*>(argument2), sizeof(packet.receiveName));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_DELETE_MAIL: {
    const PACKET_CZ_REQ_DELETE_RODEX packet{ID_CZ_REQ_DELETE_RODEX, static_cast<std::uint8_t>(argument2), static_cast<std::int64_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_GET_MAIL_ITEM: {
    const PACKET_CZ_MAIL_GET_ITEM packet{ID_CZ_MAIL_GET_ITEM, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_HUNTING: {
    const PACKET_CZ_HUNTINGLIST packet{ID_CZ_HUNTINGLIST};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_BUY_CASH_POINT: {
    if (g_session.GetNumPurchaseItems() == 0 || this->isPlayerDead != 0) {
      g_session.ClearTradeItems();
      break;
    }
    const int count = g_session.GetNumPurchaseItems();
    const std::uint32_t length = static_cast<std::uint32_t>(count) * 6U + 10U;
    if (length > 0x800) {
      break;
    }
    unsigned char packet[0x800];
    const std::uint16_t packetId = ID_CZ_PC_BUY_CASH_POINT_ITEM;
    const std::uint16_t packetLength = static_cast<std::uint16_t>(length);
    const int itemCount = static_cast<std::uint16_t>(count);
    std::memcpy(packet, &packetId, sizeof(packetId));
    std::memcpy(packet + 2, &packetLength, sizeof(packetLength));
    std::memcpy(packet + 4, &argument1, sizeof(argument1));
    std::memcpy(packet + 8, &itemCount, 2);
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(index);
      PACKET_CZ_PC_BUY_CASH_POINT_ITEM_sub entry;
      entry.count = static_cast<std::uint16_t>(item.quantity);
      entry.itemId = std::atoi(item.itemId.c_str());
      std::memcpy(packet + 10 + index * sizeof(entry), &entry, sizeof(entry));
    }
    if (count != 0 && this->isPlayerDead == 0) {
      GetRagConnection().Send(static_cast<std::int16_t>(packetLength), packet);
    }
    g_session.ClearTradeItems();
    break;
  }
  case MM_REBIRTH: {
    const PACKET_CZ_STANDING_RESURRECTION packet{ID_CZ_STANDING_RESURRECTION};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_SHORTCUT_KEY_CHANGE: {
    PACKET_CZ_SHORTCUT_KEY_CHANGE_V2 packet;
    packet.packetType = ID_CZ_SHORTCUT_KEY_CHANGE_V2;
    packet.bank = 0;
    if (argument1 >= 36) {
      const int index = argument1 - 36;
      if (static_cast<unsigned>(index) <= 1) {
        packet.slot = g_session.SkillHotkey(index);
      }
    } else if (argument2 == 0) {
      packet.slot = g_session.m_shortcutSlots[argument1];
    } else if (argument2 == 1) {
      packet.slot = g_session.m_secondaryShortcutSlots[argument1];
      packet.bank = 1;
    }
    packet.index = static_cast<std::uint16_t>(argument1);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_OPEN_EQUIPEDITEM_CHANGE: {
    const PACKET_CZ_CONFIG packet{ID_CZ_CONFIG, 0, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_GROUPINFO_CHANGE_V2: {
    const PACKET_CZ_GROUPINFO_CHANGE_V2 packet{
      ID_CZ_GROUPINFO_CHANGE_V2, static_cast<std::uint32_t>(argument1), static_cast<std::uint8_t>(argument2), static_cast<std::uint8_t>(argument3)
    };
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_GROUP_CHANGE_MASTER: {
    g_adventurerAgencyMgr->RequestStop();
    const PACKET_CZ_CHANGE_GROUP_MASTER packet{ID_CZ_CHANGE_GROUP_MASTER, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_OPEN_BUYING_STORE: {
    const int count = g_session.GetNumMerchantPurchaseSavedItems();
    unsigned char packet[0x800];
    const std::uint16_t header[] = {ID_CZ_REQ_OPEN_BUYING_STORE, static_cast<std::uint16_t>(0x59 + count * 10)};
    std::memcpy(packet, header, sizeof(header));
    if (argument2 == 1) {
      std::strncpy(reinterpret_cast<char*>(packet + 9), reinterpret_cast<const char*>(argument1), 0x4F);
      packet[0x58] = 0;
      std::memcpy(packet + 4, &argument3, 4);
      packet[8] = 1;
    } else {
      packet[8] = 0;
      packet[9] = 0;
      std::memset(packet + 4, 0, 4);
    }
    if (g_replayAnimationScaling == 0) {
      g_session.storeTitle = reinterpret_cast<const char*>(packet + 9);
    }
    BuyingStoreEntry* entry = reinterpret_cast<BuyingStoreEntry*>(packet + 0x59);
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetMerchantPurchaseSavedItemInfoBySequence(index);
      if (item.itemIndex > 0) {
        entry->itemId = std::atoi(item.itemId.c_str());
        entry->count = static_cast<std::uint16_t>(item.quantity);
        entry->price = item.realPrice;
        entry->count = static_cast<std::uint16_t>(item.quantity);
        ++entry;
      }
    }
    if (count == 0) {
      std::memset(packet + 8, 0, 1);
      GetRagConnection().Send(*reinterpret_cast<const std::int16_t*>(packet + 2), packet);
      break;
    }
    GetRagConnection().Send(*reinterpret_cast<const std::int16_t*>(packet + 2), packet);
    break;
  }
  case MM_REQ_CLOSE_BUYING_STORE: {
    const std::uint16_t packet[1] = {ID_CZ_REQ_CLOSE_BUYING_STORE};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_CLOSE_BUYING_STORE), packet);
    break;
  }
  case MM_REQ_CLICK_TO_BUYING_STORE: {
    if ((this->scene != nullptr && this->scene->player != nullptr && this->scene->player->render.state == ST_DEAD) ||
        static_cast<std::uint32_t>(argument1) == g_session.m_aid || g_windowMgr.buyingShopItemsWnd != nullptr) {
      break;
    }
    std::uint32_t& lastRequest = this->merchantShopRequestTick;
    if (timeGetTime() <= lastRequest + 1000U) {
      break;
    }
    lastRequest = timeGetTime();
    const PACKET_CZ_REQ_CLICK_TO_BUYING_STORE packet{ID_CZ_REQ_CLICK_TO_BUYING_STORE, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_CLICK_TO_BUYING_STORE), &packet);
    break;
  }
  case MM_REQ_TRADE_BUYING_STORE: {
    g_session.CopyItems1760To1770();
    const int count = g_session.GetNumMerchantHopeToSellItems();
    const std::uint32_t size = 12U + static_cast<std::uint32_t>(count) * 8U;
    const std::uint16_t length = static_cast<std::uint16_t>(size);
    if (size > 2048) {
      break;
    }
    unsigned char packet[0x800];
    const std::uint16_t packetId = ID_CZ_REQ_TRADE_BUYING_STORE;
    std::memcpy(packet, &packetId, 2);
    std::memcpy(packet + 2, &length, 2);
    std::memcpy(packet + 4, &argument1, 4);
    std::memcpy(packet + 8, &argument2, 4);
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetMerchantHopeToSellItemInfoBySequence(index);
      if (item.itemIndex != 0) {
        PACKET_CZ_REQ_TRADE_BUYING_STORE_sub entry;
        entry.index = static_cast<std::uint16_t>(item.itemIndex);
        entry.itemId = std::atoi(item.itemId.c_str());
        entry.count = static_cast<std::uint16_t>(item.quantity);
        std::memcpy(packet + 12 + index * sizeof(entry), &entry, sizeof(entry));
      }
    }
    if (count == 0) {
      break;
    }
    GetRagConnection().Send(static_cast<std::int16_t>(length), packet);
    break;
  }
  case MM_START_REPLAY_RECORDING: {
    Replay::Instance().ResetFile();
    SYSTEMTIME time;
    GetLocalTime(&time);
    std::uint32_t key0;
    std::uint32_t key1;
    *reinterpret_cast<std::uint16_t*>(&key0) = time.wYear;
    reinterpret_cast<std::uint8_t*>(&key0)[2] = static_cast<std::uint8_t>(time.wMonth);
    reinterpret_cast<std::uint8_t*>(&key0)[3] = static_cast<std::uint8_t>(time.wDay);
    reinterpret_cast<std::uint8_t*>(&key1)[1] = static_cast<std::uint8_t>(time.wHour);
    reinterpret_cast<std::uint8_t*>(&key1)[2] = static_cast<std::uint8_t>(time.wMinute);
    reinterpret_cast<std::uint8_t*>(&key1)[3] = static_cast<std::uint8_t>(time.wSecond);
    reinterpret_cast<std::uint8_t*>(&key1)[0] = 0;
    int column;
    int row;
    const float z = this->scene->player->placement.position.z;
    const float x = this->scene->player->placement.position.x;
    this->WorldCell(x, z, column, row);
    g_windowMgr.InitializeWindowPolicy();
    char characterName[64]{};
    std::sprintf(characterName, "%s", g_session.DecodePlayerName());
    Replay::Instance().SetHeaderInfo(
      key0, key1, characterName, g_session.m_navigationPlayerMap, g_session.mapPropertyId, column, row, g_session.m_playerDir, g_serviceType, g_serviceMode,
      g_session.GetCurrentSex()
    );
    ReplayFileList::Instance().SetReplay(&Replay::Instance());
    int windowIds[400];
    const int windowCount = g_windowMgr.GetRenderedWindowIds(windowIds);
    const int result = ReplayFileList::Instance().Open(REPLAY_FILE_WRITE, windowCount, reinterpret_cast<int>(windowIds));
    if (result == REPLAY_OPEN_SUCCESS) {
      Replay::Instance().SetState(REPLAY_STATE_IDLE);
      break;
    }
    if (result == REPLAY_OPEN_FILE_EXISTS) {
      Replay::Instance().SetState(REPLAY_STATE_IDLE);
      g_windowMgr.Confirm(LookupMessage(MSI_REPLAY_THESAMEFILEEXISTS), 0, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    char message[50]{};
    std::sprintf(message, LookupMessage(MSI_REPLAY_RECORDSTART));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0x62B0FF, 0, 0, 0);
    Replay::Instance().SetState(REPLAY_STATE_RECORDING);
    Replay::Instance().WriteSection(0x18, g_navigationManager.WriteReplayState(), 0xE);
    Replay::Instance().WriteSection(3, g_session.BuildCharacterReplayRecords(), 0xE);
    Replay::Instance().WriteSection(4, g_session.BuildStatsReplayRecords(), 0xE);
    Replay::Instance().WriteSection(6, g_session.BuildRenewQuestReplayRecords(), 0xE);
    Replay::Instance().WriteSection(7, g_session.BuildMessengerReplayRecords(), 0xE);
    Replay::Instance().WriteSection(8, g_session.BuildItemReplayRecords(), 0xE);
    Replay::Instance().WriteSection(9, g_session.BuildCompanionReplayRecords(), 0xE);
    Replay::Instance().WriteSection(0xA, g_session.BuildExtraReplayRecords(), 0xE);
    Replay::Instance().WriteSection(0xB, g_session.BuildReservedReplayRecords(), 0xE);
    Replay::Instance().WriteSection(0xC, g_session.BuildEntryQueueReplayRecords(), 0xE);
    Replay::Instance().WriteSection(0xD, g_session.BuildShortcutReplayRecords(), 0xE);
    Replay::Instance().WriteSection(0xE, g_session.BuildShopReplayRecords(), 0xE);
    Replay::Instance().WriteSection(0x16, this->SaveNameCardState(), 0xE);
    Replay::Instance().WriteSection(0x12, this->SaveActiveSkillEffects(), 0xE);
    Replay::Instance().WriteSection(0xF, this->SaveActorStates(), 0xE);
    Replay::Instance().WriteSection(0x10, this->SaveGroundItems(), 0xE);
    Replay::Instance().WriteSection(0x11, this->WriteReplaySkillState(), 0xE);
    Replay::Instance().WriteSection(0x17, this->SaveQuestState(), 0xE);
    Replay::Instance().WriteSection(0x14, g_windowMgr.SaveReplaySettings(), 0xE);
    Replay::Instance().WriteSection(0x13, g_windowMgr.SaveReplayWindows(), 0xE);
    Replay::Instance().WriteSection(0x15, g_windowMgr.SaveReplayReserved(), 0xE);
    Replay::Instance().WriteHeader(0xB);
    Replay::Instance().WriteFinalSection();
    Replay::Instance().RecordCachedPackets();
    Replay::Instance().RestartClock();
    break;
  }
  case MM_STOP_REPLAY_RECORDING: {
    if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
      Replay::Instance().SetState(REPLAY_STATE_IDLE);
      Replay::Instance().UpdateDuration();
      Replay::Instance().Duration();
      Replay::Instance().CloseFile();
    }
    char notice[0x104] = {};
    char directory[0x104] = {};
    GetCurrentDirectoryA(0x104, directory);
    std::string text(directory);
    text += ReplayFileList::Instance().path;
    text += LookupMessage(MSI_REPLAY_RECORDEND);
    std::sprintf(notice, "%s", text.c_str());
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(notice), 0x62B0FF, 0, 0, 0);
    break;
  }
  case MM_PAUSE_REPLAY:
    this->UpdateReplayPause(true);
    Replay::Instance().SetState(REPLAY_STATE_PLAYING);
    break;
  case MM_RESUME_REPLAY:
    this->UpdateReplayPause(false);
    Replay::Instance().SetState(REPLAY_STATE_PLAYBACK_PAUSED);
    break;
  case MM_RESTART_REPLAY:
    g_loginStartMode = LOGIN_STATE_OPEN_REPLAY;
    Replay::Instance().SetState(REPLAY_STATE_PLAYBACK_PAUSED);
    g_modeMgr.Switch(0, "login.rsw");
    break;
  case MM_INCREASE_REPLAY_SPEED:
    Replay::Instance().IncreaseSpeed();
    g_modeMgr.GetGameMode()->UpdateReplayActionSpeeds();
    break;
  case MM_DECREASE_REPLAY_SPEED:
    Replay::Instance().DecreaseSpeed();
    g_modeMgr.GetGameMode()->UpdateReplayActionSpeeds();
    break;
  case MM_EXIT_REPLAY:
    g_loginStartMode = LOGIN_STATE_REPLAY_SERVER_LIST;
    Replay::Instance().SetState(REPLAY_STATE_IDLE);
    g_modeMgr.Switch(0, "login.rsw");
    break;
  case MM_TRYCOLLECTION: {
    const PACKET_CZ_TRYCOLLECTION packet{ID_CZ_TRYCOLLECTION, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_TRYCOLLECTION), &packet);
    break;
  }
  case MM_CHAT_CLAN: {
    if (std::strlen(g_windowMgr.ChatInputText()) == 0 || !g_clanInfo->m_hasClan || g_session.IsBerserkActive() == 1) {
      break;
    }
    char text[0x16A];
    strcpy_s(text, sizeof(text), g_windowMgr.ChatInputText());
    if (g_forbiddenWords.Contains(text)) {
      g_forbiddenWords.Mask(text, &(std::string&)std::string(""));
      g_windowMgr.chatInputText.assign(text, std::strlen(text));
    }
    if (this->lastChat == text) {
      ++this->sameChatRepeatCount;
      if (this->ShowRestrictedNotice(this->sameChatRepeatCount)) {
        break;
      }
    } else {
      this->sameChatRepeatCount = 0;
    }
    this->lastChat.assign(text, std::strlen(text));
    const char* message = g_windowMgr.ChatInputText();
    const char* prefix = g_serverLanguage->Prefix(false);
    const char* playerName = g_session.DecodePlayerName();
    char formatted[0x16A];
    std::sprintf(formatted, "%s : %s%s", playerName, prefix, message);
    const std::size_t textLength = std::strlen(formatted);
    g_windowMgr.ClearChatInputText();
    if (textLength > 0xDC) {
      break;
    }
    const std::uint16_t header[2] = {ID_CZ_CLAN_CHAT, static_cast<std::uint16_t>(textLength + 5)};
    unsigned char packet[0x400];
    std::memset(packet + 4, 0, 0x3FC);
    std::memcpy(packet, header, sizeof(header));
    std::memcpy(packet + 4, formatted, textLength + 1);
    GetRagConnection().Send(static_cast<std::int16_t>(textLength + 5), packet);
    break;
  }
  case MM_OPEN_WRITE_RODEX: {
    PACKET_CZ_REQ_OPEN_WRITE_RODEX packet{ID_CZ_REQ_OPEN_WRITE_RODEX, {}};
    if (argument1 != 0) {
      const std::string text(reinterpret_cast<const char*>(argument1));
      if (text.size() >= 24) {
        g_windowMgr.Confirm(LookupMessage(MSI_NAMELENGTH_TOO_LONG), 0, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      memcpy_s(packet.receiveName, sizeof(packet.receiveName), text.c_str(), 24);
    }
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_OFFLINE_STORE_CREATE: {
    char buffer[0x800] = {};
    const int count = g_session.GetNumMerchantPurchaseSavedItems();
    AssistantVendingPacket* packet = reinterpret_cast<AssistantVendingPacket*>(buffer);
    packet->packetId = ID_CZ_REQ_CREATE_ASSISTANT_VENDING;
    packet->length = static_cast<std::int16_t>(0x58 + count * 8);
    std::strncpy(packet->title, reinterpret_cast<const char*>(argument1), 79);
    packet->title[79] = 0;
    if (g_windowMgr.merchantShopMakeWnd != nullptr) {
      const auto* shop = g_windowMgr.merchantShopMakeWnd;
      packet->column = shop->selectedColumn;
      packet->row = shop->selectedRow;
    }
    OpenStoreEntry* entry = packet->entries;
    for (int index = 0; index < count; ++index) {
      const ITEM_INFO item = g_session.GetMerchantPurchaseSavedItemInfoBySequence(index);
      if (item.itemIndex == 0) {
        continue;
      }
      entry->index = static_cast<std::uint16_t>(item.itemIndex);
      entry->amount = static_cast<std::uint16_t>(item.quantity);
      entry->price = item.realPrice;
      ++entry;
    }
    GetRagConnection().Send(packet->length, packet);
    break;
  }
  case MM_CANCEL_VENDING_MAKE: {
    const std::uint16_t packet[1] = {ID_CZ_CANCEL_UI_ASSISTANT_VENDING};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_CANCEL_UI_ASSISTANT_VENDING), packet);
    break;
  }
  case MM_OPEN_BUYING_STORE_EXTENDED: {
    char buffer[0x800]{};
    const int count = g_session.GetNumMerchantPurchaseSavedItems();
    AssistantBuyingPacket* packet = reinterpret_cast<AssistantBuyingPacket*>(buffer);
    packet->packetId = ID_CZ_REQ_CREATE_ASSISTANT_BUYING;
    packet->length = static_cast<std::int16_t>(96 + count * 10);
    packet->limitZeny = argument2;
    packet->reserved = 0;
    std::strncpy(packet->title, reinterpret_cast<const char*>(argument1), 79);
    packet->title[79] = 0;
    if (g_windowMgr.buyingShopMakeWnd) {
      const auto* window = g_windowMgr.buyingShopMakeWnd;
      packet->column = window->selectedColumn;
      packet->row = window->selectedRow;
    }
    if (!g_replayAnimationScaling) {
      g_session.storeTitle = packet->title;
    }
    BuyingStoreEntry* entry = packet->entries;
    for (int index = 0; index < count; ++index) {
      ITEM_INFO item = g_session.GetMerchantPurchaseSavedItemInfoBySequence(index);
      if (item.itemIndex <= 0) {
        continue;
      }
      entry->itemId = std::atoi(item.itemId.c_str());
      entry->count = static_cast<std::uint16_t>(item.quantity);
      entry->price = item.realPrice;
      ++entry;
    }
    GetRagConnection().Send(packet->length, packet);
    break;
  }
  case MM_CANCEL_BUYING_STORE_MAKE: {
    const std::uint16_t packet[1] = {ID_CZ_CANCEL_UI_ASSISTANT_BUYING};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_CANCEL_UI_ASSISTANT_BUYING), packet);
    break;
  }
  case MM_CLOSE_OFFLINE_STORE: {
    const PACKET_CZ_REQ_DESTROY_STORE_ASSISTANT packet{ID_CZ_REQ_DESTROY_STORE_ASSISTANT, static_cast<std::uint32_t>(argument1)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_DESTROY_STORE_ASSISTANT), &packet);
    break;
  }
  case MM_WEAR_SWAP_EQUIP: {
    if (this->IsMenuWindowOpen() == true) {
      break;
    }
    if (g_windowMgr.LookupWindow(WID_EXCHANGEUI) != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_DEAL)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->isPlayerDead != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_DEAD)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_windowMgr.merchantItemMyShopWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_windowMgr.merchantItemPurchaseWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_windowMgr.merchantShopMakeWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_modeMgr.GetGameMode()->scene->player->actorWindows[3] != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_CASTING)), 0xFF, 0, 0, 0);
    } else {
      if (g_windowMgr.sayDialogWnd != nullptr || g_windowMgr.choose3Wnd != nullptr) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_USE_NPC)), 0xFF, 0, 0, 0);
        break;
      }
      ITEM_INFO item = g_session.FindItemByIdentity(static_cast<std::uint32_t>(argument1), argument2);
      if (!item.identified || item.damaged != 0) {
        break;
      }
      const bool special = item.itemIndex > 0 && (item.itemType == 10 || item.itemType == 16 || item.itemType == 17 || item.itemType == 19);
      if (special) {
        if (static_cast<std::uint32_t>(argument1) == g_session.swapArrowIndex) {
          break;
        }
      } else {
        const EquipSlots slots = g_session.GetEquipSlots(argument2);
        const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};
        for (int index = 0; index < 3; ++index) {
          ITEM_INFO equipped;
          if (g_session.IsCostumeLocation(argument2)) {
            equipped = g_session.GetSwapEquippedItem(order[index]);
          } else {
            equipped = g_session.GetSwapCostumeItem(order[index]);
          }
          if (static_cast<std::uint32_t>(argument1) == equipped.itemIndex) {
            return 0;
          }
        }
      }
      this->waitingWearEquipAck = timeGetTime();
      const PACKET_CZ_REQ_ADD_SWAP_EQUIPITEM packet{ID_CZ_REQ_ADD_SWAP_EQUIPITEM, static_cast<std::uint16_t>(argument1), static_cast<std::uint32_t>(argument2)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  }
  case MM_TAKE_OFF_SWAP_EQUIP: {
    if (g_windowMgr.LookupWindow(WID_EXCHANGEUI) != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_DEAL)), 0xFF, 0, 0, 0);
      break;
    }
    if (this->isPlayerDead != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_DEAD)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_windowMgr.merchantItemMyShopWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_windowMgr.merchantItemPurchaseWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_windowMgr.merchantShopMakeWnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_modeMgr.GetGameMode()->scene->player->actorWindows[3] != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_CASTING)), 0xFF, 0, 0, 0);
      break;
    }
    if (g_windowMgr.sayDialogWnd != nullptr || g_windowMgr.choose3Wnd != nullptr) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_USE_NPC)), 0xFF, 0, 0, 0);
      break;
    }
    ITEM_INFO item(0);
    if (argument2) {
      item = g_session.GetSwapEquippedItem(argument1);
    } else {
      item = g_session.GetSwapCostumeItem(argument1);
    }
    if (!item.itemIndex) {
      break;
    }
    if (item.quantity <= 0) {
      break;
    }
    const PACKET_CZ_REQ_REMOVE_SWQP_EQUIPITEM packet{ID_CZ_REQ_REMOVE_SWQP_EQUIPITEM, static_cast<std::uint16_t>(item.itemIndex)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_SWAP_EQUIPMENT: {
    if (timeGetTime() - g_session.m_swapEquipmentTick < 10000U) {
        PushChatNotice(FormatOwnedString("%d%s", 10U - (timeGetTime() - g_session.m_swapEquipmentTick) / 1000U, LookupMessage(MSI_SWAP_EQUIPITEM_WAITING)).c_str(), 0xC8FF00, 7);
      break;
    }
    g_session.m_swapEquipmentTick = timeGetTime();
    const PACKET_CZ_REQ_DO_SWAP_EQUIPITEM packet{ID_CZ_REQ_DO_SWAP_EQUIPITEM};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_SWAP_EQUIPMENT_BY_INDEX: {
    if (timeGetTime() - g_session.m_swapEquipmentTick < 10000U) {
        PushChatNotice(FormatOwnedString("%d%s", 10U - (timeGetTime() - g_session.m_swapEquipmentTick) / 1000U, LookupMessage(MSI_SWAP_EQUIPITEM_WAITING)).c_str(), 0xC8FF00, 7);
      break;
    }
    const auto* request = reinterpret_cast<const std::uint16_t*>(argument1);
    const PACKET_CZ_REQ_SWAP_EQUIPITEM_1_ON_1 packet{ID_CZ_REQ_SWAP_EQUIPITEM_1_ON_1, request[2]};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_MEMORIALDUNGEON_COMMAND: {
    const PACKET_CZ_MEMORIALDUNGEON_COMMAND packet{ID_CZ_MEMORIALDUNGEON_COMMAND, 3};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_OPEN_MSGBOX_EXTEND_BODYITEM_SIZE: {
    const PACKET_CZ_REQ_OPEN_MSGBOX_EXTEND_BODYITEM_SIZE packet{ID_CZ_REQ_OPEN_MSGBOX_EXTEND_BODYITEM_SIZE};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_EXTEND_BODYITEM_SIZE: {
    const PACKET_CZ_REQ_EXTEND_BODYITEM_SIZE packet{ID_CZ_REQ_EXTEND_BODYITEM_SIZE};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_CLOSE_MSGBOX_EXTEND_BODYITEM_SIZE: {
    const PACKET_CZ_CLOSE_MSGBOX_EXTEND_BODYITEM_SIZE packet{ID_CZ_CLOSE_MSGBOX_EXTEND_BODYITEM_SIZE};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQ_MOVE_GUILD_AGIT:
    if (argument1 != 0) {
      const PACKET_CZ_REQ_MOVE_GUILD_AGIT packet{ID_CZ_REQ_MOVE_GUILD_AGIT, static_cast<std::uint8_t>(argument1)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  case MM_REQ_AGIT_INVESTMENT:
    if (argument1 != 0) {
      const PACKET_CZ_REQ_AGIT_INVESTMENT packet{ID_CZ_REQ_AGIT_INVESTMENT, static_cast<std::uint8_t>(argument1)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  case MM_PRISON_USER: {
    if (!IsAdminAccount(g_session.m_aid) && !IsMonsterJob(g_session.m_aid)) {
      break;
    }
    const char* name = reinterpret_cast<const char*>(argument1);
    const std::size_t length = strnlen(name, 24);
    if (length - 1 > 22) {
      break;
    }
    PACKET_CZ_PRISON packet;
    packet.packetType = ID_CZ_PRISON;
    SecureZeroMemory(packet.requesterName, sizeof(packet.requesterName));
    SecureZeroMemory(packet.targetName, sizeof(packet.targetName));
    std::strncpy(packet.requesterName, g_session.DecodePlayerName(), 24);
    std::strncpy(packet.targetName, name, 24);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_OPEN_ACCOUNT_LIMITED_TOOL: {
    const PACKET_CZ_OPEN_ACCOUNT_LIMTIED_SALE_TOOL packet{ID_CZ_OPEN_ACCOUNT_LIMTIED_SALE_TOOL};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_CLOSE_ACCOUNT_LIMITED_TOOL: {
    const PACKET_CZ_CLOSE_ACCOUNT_LIMTIED_SALE_TOOL packet{ID_CZ_CLOSE_ACCOUNT_LIMTIED_SALE_TOOL};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_GET_ACCOUNT_LIMITED_SALE_LIST: {
    auto& tick = g_session.m_limitedSaleRequestTick;
    if (timeGetTime() - tick < 5000U) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%d%s", 5U - (timeGetTime() - tick) / 1000U, LookupMessage(MSI_SWAP_EQUIPITEM_WAITING)).c_str()), 0xC8FF00, 0, 0, 0);
      break;
    }
    tick = timeGetTime();
    const PACKET_CZ_GET_ACCOUNT_LIMTIED_SALE_LIST packet{ID_CZ_GET_ACCOUNT_LIMTIED_SALE_LIST};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_REQUEST_CASH_SHOP:
    if (g_session.IsNavigationActive()) {
      int value = argument1;
      if (value < 0 || value >= 0xB) {
        value = 0;
      }
      const PACKET_CZ_SE_CASHSHOP_OPEN_V2 packet{ID_CZ_SE_CASHSHOP_OPEN_V2, static_cast<std::uint32_t>(value)};
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
    break;
  case MM_RESET_SKILL: {
    const PACKET_CZ_RESET_SKILL packet{ID_CZ_RESET_SKILL, static_cast<std::uint8_t>(argument1)};
    g_session.m_skillBundle.ResetFirstLevelChange();
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_CONFIG_CALL: {
    const PACKET_CZ_CONFIG packet{ID_CZ_CONFIG, 5, argument1 == 0 ? 0x3C00u : 0u};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  case MM_STOVE_AUTHENTICATION: {
    if (g_stoveMgr->m_pendingOperation != STOVE_OPERATION_NONE) {
      break;
    }
    g_stoveMgr->m_pendingOperation = argument1;
    PACKET_CZ_STOVE_AUTHENTICATION packet{};
    packet.packetType = ID_CZ_STOVE_AUTHENTICATION;
    const std::string memberNumber(g_stoveMgr->m_memberNumber);
    packet.memberNumber = std::stoull(memberNumber, nullptr, 10);
    StringFormat(packet.accessToken, sizeof(packet.accessToken), static_cast<std::size_t>(-1), g_stoveMgr->GetAccessToken());
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    break;
  }
  default:
    return CMode::SendMsg(event, argument1, argument2, argument3, 0);
  }
  return 0;
}

// OFFSET: 0x00CCD880
// FUNCTION: fn_21217
CGameMode::CGameMode()
    : scene(nullptr), skillUseType(SUT_NOSKILL), skillId(0), skillAttackRange(0), skillUseLevel(0), ignoreSkillInterval(0), bossMonsterX(0), bossMonsterY(0),
      broadcastBalloon(nullptr), noticeBalloon(nullptr), isInitializing(0), recordItemPickups(0) {
  this->camera = nullptr;
  this->mousePointer = nullptr;
  this->replayPauseTick = 0;
  this->isDragAllowed = 0;
  this->playerGaugeWindow = nullptr;
  this->sameMapMove = 0;
}

// OFFSET: 0x00CEFE70
// FUNCTION: fn_21408
void CGameMode::RemoveNotificationWindow(UIWindow* target) {
  for (std::list<UIWindow*>::iterator it = this->notificationWindows.begin(); it != this->notificationWindows.end(); ++it) {
    if (*it == target) {
      this->notificationWindows.erase(it);
      return;
    }
  }
}

// OFFSET: 0x00CEFB30
// FUNCTION: fn_21404
void CGameMode::AddNotificationWindow(UIWindow* window) {
  this->notificationWindows.push_back(window);
}

#pragma pack(push, 1)
struct AdminStatusRequestPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint32_t accountId;
  /* 0006 */ unsigned char requestType;
  /* 0007 */ std::uint16_t requestValue;
};
#pragma pack(pop)
static_assert(sizeof(AdminStatusRequestPacket) == 9);
// OFFSET: 0x00CEFCA0
// FUNCTION: fn_21405
void CGameMode::RequestAdminStatus() {
  if (IsAdminAccount(g_session.m_aid)) {
    return;
  }

  if (g_serviceMode == ServerInstantEvent) {
    return;
  }

  AdminStatusRequestPacket packet = {};
  packet.id = ID_CZ_REQ_GIVE_MANNER_POINT;
  packet.accountId = static_cast<std::uint32_t>(g_session.m_aid);
  packet.requestType = MP_SELF;
  packet.requestValue = 0xA;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(ID_CZ_REQ_GIVE_MANNER_POINT), &packet);
}

// OFFSET: 0x00CEFD20
// FUNCTION: fn_21406
void CGameMode::CompleteAutomaticSkill(int id) {
  const std::uint16_t skill = static_cast<std::uint16_t>(id);
  if (g_session.m_automaticSkills.Contains(skill)) {
    g_session.m_options.Values()[g_session.m_automaticSkills.CancelOption(skill)] = 0;
  }
}

// OFFSET: 0x00D06BD0
// FUNCTION: fn_21578
void SetPlayerName(std::uint32_t id, std::string name) {
  CPlayerNameDictionary* dictionary = g_playerNameDictionary;
  dictionary->Set(id, name);
  g_modeMgr.GetGameMode()->CompleteGuildMemberStatusLookup(id, name);
  GuildInfo* guildInfo = &g_guildInfo;
  guildInfo->UpdateCharacterName(id, name.c_str());
  g_session.ResolvePendingActorName(id, name.c_str());
  g_session.UpdateFriendName(id, name.c_str());
}

// OFFSET: 0x00CDD350
// FUNCTION: fn_21316
void CGameMode::PlaceWindowAtActor(UIWindow* window, CRenderObject* actor) {
  const int width = window->geometry.width;
  const int height = window->geometry.height;
  const auto placement = g_serviceOptions.Get(TT_NAME_ABOVE_HEAD_ON_OFF) ? NAME_BALLOON_TOP : NAME_BALLOON_BOTTOM;
  int offsetX = 0;
  int offsetY = 0;
  switch (actor->render.isCharacter ? placement : NAME_BALLOON_BOTTOM) {
  case NAME_BALLOON_BOTTOM:
    offsetX = -(width / 2);
    offsetY = static_cast<int>(static_cast<float>(ScaleByScreenHeight(20)) * actor->render.distanceScale);
    break;
  case NAME_BALLOON_LEFT:
    offsetX = static_cast<int>(static_cast<float>(UIWindowMgr::ScaleToViewportWidth(-30)) * actor->render.distanceScale - static_cast<float>(width / 2));
    offsetY = static_cast<int>(static_cast<float>(ScaleByScreenHeight(-25)) * actor->render.distanceScale - static_cast<float>(height / 2));
    break;
  case NAME_BALLOON_RIGHT:
    offsetX = static_cast<int>(static_cast<float>(UIWindowMgr::ScaleToViewportWidth(30)) * actor->render.distanceScale - static_cast<float>(width / 2));
    offsetY = static_cast<int>(static_cast<float>(ScaleByScreenHeight(-25)) * actor->render.distanceScale - static_cast<float>(height / 2));
    break;
  case NAME_BALLOON_TOP:
    offsetX = -(width / 2);
    offsetY = static_cast<int>(static_cast<float>(ScaleByScreenHeight(-100)) * actor->render.distanceScale);
    break;
  }

  int x = actor->render.screenX + offsetX;
  int y = actor->render.screenY + offsetY;
  x = std::max(x, -3);
  x = std::min(x, g_renderer->viewport.width - window->geometry.width + 3);
  y = std::max(y, -3);
  y = std::min(y, g_renderer->viewport.height - window->geometry.height + 3);
  window->Move(x, y);
}

// OFFSET: 0x00CDD790
// FUNCTION: fn_21318
void CGameMode::OnChangeState(int value) {
}

// OFFSET: 0x00CDFA00
// FUNCTION: fn_21324
std::uint64_t CGameMode::LaunchDummyEffect(const vector3d* position, int effectId, int lifeFrames, int value) {
  if (lifeFrames > 0) {
    CDummyEffectLauncher* launcher = new CDummyEffectLauncher;
    if (launcher != nullptr) {
      const int address = reinterpret_cast<int>(position);
      launcher->SendMsg(nullptr, AM_SETPOS, address, effectId, lifeFrames, value, 0, 0);
      this->scene->objects.push_back(launcher);
      return launcher->identity;
    }
  }
  return 0;
}

// OFFSET: 0x00CDFB00
// FUNCTION: fn_21326
void CGameMode::RequestPlayerAction(int target, int argument) {
  int value = this->skillId;
  if (value != TARGET_SELECTION_SKILL_CAPTURE) {
    const int maxWeight = g_session.m_maxWeight < 1 ? 1 : g_session.m_maxWeight;
    if (g_session.m_weight * 100 / maxWeight >= 90) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_ATTACK_OVERWEIGHT)), 0xFF, 0, 0, 0);
      value = this->skillId;
      if (value != TARGET_SELECTION_SKILL_COLLECTION) {
        return;
      }
    }
  }

  switch (this->skillUseType) {
  case SUT_NOSKILL:
    this->scene->player->SendMsg(nullptr, AM_PROCEEDATTACK, static_cast<std::uint32_t>(target), argument, 0, 0, 0, 0);
    break;
  case SUT_TO_CHARACTER:
  case SUT_TO_ALL:
    this->scene->player->SendMsg(nullptr, AM_PROCEEDSKILL, static_cast<std::uint32_t>(target), value, 0, 0, 0, 0);
    this->scene->player->SendMsg(nullptr, AM_SET_SKILL_USE_LEVEL, this->skillUseLevel, 0, 0, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00CE45B0
// FUNCTION: fn_21336
void CGameMode::UpdateLoopSounds() {
  for (std::vector<GameModeLoopSound>::iterator it = this->loopSounds.begin(); it != this->loopSounds.end(); ++it) {
    timeGetTime();
    if (timeGetTime() < it->nextTick) {
      continue;
    }

    if (it->npcId) {
      CRenderObject* actor = this->scene->GetGameActorByAID(it->npcId);
      if (actor) {
        CPlayer* player = this->scene->player;
        g_soundMgr->PlayWave(
          it->name.c_str(), player->placement.position.x - actor->placement.position.x, 0.0f, player->placement.position.z - actor->placement.position.z, 250,
          40, 1.0f, 0
        );
      }
    } else {
      g_soundMgr->PlayWave(it->name.c_str(), 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    it->nextTick = timeGetTime() + it->term;
  }
}

// OFFSET: 0x00CE81C0
// FUNCTION: fn_21340
void CGameMode::AddSceneObject(CGameObject* object) {
  if (this->scene && object) {
    this->scene->objects.push_back(object);
  }
}

// OFFSET: 0x00CED2E0
// FUNCTION: fn_21365
void CGameMode::SendMousePointerPosition(float x, float y, int value) {
  float position[2];
  position[0] = x;
  position[1] = y;
  const std::intptr_t address = reinterpret_cast<std::intptr_t>(position);
  this->mousePointer->SendMsg(nullptr, AM_SETPOSMOUSE, address, value, 0, 0, 0, 0);
}

// OFFSET: 0x00CED330
// FUNCTION: fn_21366
void ShowCurrentMapName() {
  if (g_serviceOptions.Get(TT_SHOW_MAP_NAME_ON_OFF)) {
    const std::string mapName = g_session.m_navigationPlayerMap + std::string(".rsw");
    CMapInfoMgr* mapInfoMgr = g_mapInfoMgr;
    mapInfoMgr->ShowMapName(mapName);
  }
}

// GLOBAL: gl_25129
char g_chatLogPath[256];

// OFFSET: 0x00CED760
// FUNCTION: fn_21369
void CGameMode::WriteChatLog(const char* text) {
  if (g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) == 0) {
    return;
  }

  ++this->chatLogLines;
  CFile previous;
  previous.Open(g_chatLogPath, 0, true, false);
  const std::uint32_t size = previous.GetSize();
  char* contents = new char[size];
  previous.Read(contents, size);
  previous.Close();
  g_whisperFile.Open(g_chatLogPath, 0x1001, true, false);
  g_whisperFile.Write(contents, size);
  g_whisperFile.Write(text, static_cast<std::uint32_t>(std::strlen(text) + 1));
  g_whisperFile.Write("\r\n", 2);
  g_whisperFile.Close();
  delete[] contents;
}

// OFFSET: 0x00CF08D0
// FUNCTION: fn_21417
bool CGameMode::IsEffectId990Group(int id) {
  bool result = false;
  switch (id) {
  case ITEMID_BLOODY_RED:
  case ITEMID_CRYSTAL_BLUE:
  case ITEMID_WIND_OF_VERDURE:
  case ITEMID_YELLOW_LIVE:
    result = true;
    break;
  }
  return result;
}

// OFFSET: 0x00CF0910
// FUNCTION: fn_21418
bool CGameMode::IsEffectId994Group(int id) {
  bool result = false;
  switch (id) {
  case ITEMID_FLAME_HEART:
  case ITEMID_MISTIC_FROZEN:
  case ITEMID_ROUGH_WIND:
  case ITEMID_GREAT_NATURE:
    result = true;
    break;
  }
  return result;
}

// OFFSET: 0x00CF0950
// FUNCTION: fn_21419
bool CGameMode::ConfirmDraggedItemUse() {
  if (g_session.equippedArrowIndex == this->drag.id) {
    ITEM_INFO item = g_session.LookupClientItemByIdentity(this->drag.id);
    if (item.itemIndex > 0) {
      if (g_replayAnimationScaling) {
        this->isDragAllowed = 0;
      }
      g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      g_windowMgr.Confirm(LookupMessage(MSI_UNEQUIP_ARROW), 0, true, false, 0, "메시지", 280, 120, 0);
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00CFE480
// FUNCTION: fn_21432
void CGameMode::RefreshStatusStateEffect(int actorId) {
  if (g_windowMgr.windowVisibilityState != WINDOW_VISIBILITY_HIDDEN && actorId == static_cast<int>(g_session.m_aid)) {
    this->scene->player->skillEffect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
  }
}

// OFFSET: 0x00CDBC30
// FUNCTION: fn_21312
void CGameMode::LaunchBulletSpriteEffect(const vector3d* position, int actorId, float scale, int job) {
  if (actorId == 0) {
    return;
  }

  EffectLists* effects = g_effectMgr;
  CSprArrowEffect* effect = static_cast<CSprArrowEffect*>(effects->Spawn(0, EF_SPR_ARROW, *position, actorId, -1, 0, 0));
  if (effect != nullptr) {
    effect->delayFrames = scale;
    effect->SetBulletSprite(job);
  }
}

// OFFSET: 0x00CE8F10
// FUNCTION: fn_21344
void CGameMode::RecordWhisper(const void* info, const unsigned char* data) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

  if (Replay::Instance().header.options.recordRestricted == 0) {
    return;
  }

  GameModeReplayPacket packet;
  packet.header = ReplayUiRecordHeader(REPLAY_UI_WHISPER);
  packet.length = 0xFE;
  std::memcpy(&packet.info, info, sizeof(packet.info));
  std::memcpy(packet.data, data, sizeof(packet.data));
  Replay::Instance().Record(packet.length, &packet, REPLAY_PACKET_TIME_CURRENT, 0);
}

// OFFSET: 0x00CDFAF0
// FUNCTION: fn_21325
void CGameMode::IgnorePacket() {
}

// OFFSET: 0x00CE8EC0
// FUNCTION: fn_21343
void CGameMode::RemovePendingItemPickup(int value) {
  for (std::list<int>::iterator it = this->pickupReqItemNaidList.begin(); it != this->pickupReqItemNaidList.end(); ++it) {
    if (*it == value) {
      this->pickupReqItemNaidList.erase(it);
      return;
    }
  }
}

#pragma pack(push, 1)
struct GameModeMessageRecord {
  /* 0000 */ std::uint32_t header;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ int message;
  /* 000A */ int value;
  /* 000E */ int first;
  /* 0012 */ int second;
};
#pragma pack(pop)

static_assert(sizeof(GameModeMessageRecord) == 0x16);
// OFFSET: 0x00CE8FC0
// FUNCTION: fn_21345
bool CGameMode::RecordReplayMessage(int message, int value, int first, int second) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING || message != 0x45 || value != TARGET_SELECTION_SKILL_CAPTURE) {
    return false;
  }

  GameModeMessageRecord record;
  record.header = ReplayUiRecordHeader(REPLAY_UI_MODE_MESSAGE);
  record.length = sizeof(GameModeMessageRecord);
  record.message = 0x45;
  record.value = TARGET_SELECTION_SKILL_CAPTURE;
  record.first = first;
  record.second = second;

  Replay::Instance().Record(record.length, &record, REPLAY_PACKET_TIME_CURRENT, 0);
  return true;
}

// OFFSET: 0x00CED260
// FUNCTION: fn_21364
void CGameMode::UpdateReplayActionSpeeds() {
  this->scene->player->SetActionSpeed(Replay::Instance().AnimationScale());
  for (CGameActor* actor : this->scene->actors) {
    const float speed = Replay::Instance().AnimationScale();
    actor->SetActionSpeed(speed);
  }
}

// OFFSET: 0x00CF1010
// FUNCTION: fn_45498
int ConfirmGameModeAction96() {
  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_PET_AUTO_FEEDING_BY_ITEMACTION)), 0xFF, 0, 0, 0);
    return 0;
  }
  g_modeMgr.currentMode->SendMsg(MM_COMMAND_PET, 1, 0, 0, 0);
  return 0;
}

// OFFSET: 0x00CF1060
// FUNCTION: fn_21425
std::uint32_t CGameMode::StopReplayRecording() {
  if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
    Replay::Instance().SetState(REPLAY_STATE_IDLE);
    Replay::Instance().UpdateDuration();
    const std::uint32_t duration = Replay::Instance().Duration();
    Replay::Instance().CloseFile();
    return duration;
  }

  return 0;
}

#pragma pack(push, 1)
struct GameModeStoredRecord00DA {
  /* 0000 */ std::uint16_t type;
  /* 0002 */ int aid;
  /* 0006 */ int job;
  /* 000A */ std::uint16_t cellX;
  /* 000C */ std::uint16_t cellY;
  /* 000E */ unsigned char sex;
  /* 000F */ std::uint16_t head;
  /* 0011 */ std::int64_t weapon;
  /* 0019 */ std::uint16_t accessory;
  /* 001B */ std::uint16_t accessory2;
  /* 001D */ std::uint16_t accessory3;
  /* 001F */ std::uint16_t headPalette;
  /* 0021 */ std::uint16_t bodyPalette;
  /* 0023 */ std::uint16_t robe;
  /* 0025 */ char text[0x18];
  /* 003D */ std::uint16_t bodyCostume;
};
#pragma pack(pop)

static_assert(offsetof(GameModeStoredRecord00DA, text) == 0x25);
static_assert(offsetof(GameModeStoredRecord00DA, bodyCostume) == 0x3D);
static_assert(sizeof(GameModeTextRecord) == 0x190);
static_assert(offsetof(GameModeTextRecord, buffer) == 0x1E);
// OFFSET: 0x00CFE4D0
// FUNCTION: fn_21433
void CGameMode::RefreshNotificationWindows(int value) {
  for (std::list<UIWindow*>::iterator it = this->notificationWindows.begin(); it != this->notificationWindows.end(); ++it) {
    (*it)->SendMsg(nullptr, UM_REFRESH, value, 0, 0, 0);
  }
}

// OFFSET: 0x00CEBF30
// FUNCTION: fn_21354
unsigned CGameMode::ReadReplayGroundItems(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return 0xFFFFFFFFu;
  }

  ReplayTaggedRecordHeader header;
  header.Clear();
  header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_GROUND_ITEMS_BEGIN != header.id) {
    offset = 0xFFFFFFFFu;
  } else {
    while (data.size() > offset) {
      header.Clear();
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data() + offset);
      offset += 6;

      switch (header.id) {
      case REPLAY_CHUNK_GROUND_ITEMS_FALL_ENTRY: {
        std::vector<unsigned char> record(0x13, 0);
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveItemFallEntry(record.data());
        break;
      }
      case REPLAY_CHUNK_GROUND_ITEMS_END:
        return offset;
      default:
        offset += header.bytes;
        break;
      }
    }
  }

  return offset;
}

// OFFSET: 0x00CEC100
// FUNCTION: fn_21355
unsigned CGameMode::ReadReplayActors(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return 0xFFFFFFFFu;
  }

  ReplayTaggedRecordHeader header;
  header.Clear();
  header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_ACTORS_BEGIN != header.id) {
    offset = 0xFFFFFFFFu;
  } else {
    std::vector<unsigned char> record;
    while (data.size() > offset) {
      header.Clear();
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data() + offset);
      offset += 6;

      if (static_cast<int>(header.bytes) > 0) {
        record.resize(header.bytes, 0);
      }

      switch (header.id) {
      case REPLAY_CHUNK_ACTORS_END:
        goto finished;
      case REPLAY_CHUNK_ACTORS_MOVE_ENTRY_NAMED:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorMoveEntryNamed(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_STATE_ENTRY_NAMED_OLD:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorStateEntryNamedOld(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_MOVE_ENTRY_LEGACY:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorMoveEntryLegacy(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_STATE_ENTRY_LEGACY:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorStateEntryLegacy(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_MOVE_ENTRY:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorMoveEntry(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_STATE_ENTRY_NAMED:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorStateEntryNamed(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_MOVE_ENTRY_BODY:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorMoveEntryBody(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_STATE_ENTRY_NAMED_BODY:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorStateEntryNamedBody(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_STANDING_PC: {
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        const auto* stored = reinterpret_cast<const GameModeStoredRecord00DA*>(record.data());
        this->SpawnStandingPc2(
          stored->aid, stored->job, stored->cellX, stored->cellY, stored->sex, stored->head, static_cast<int>(stored->weapon),
          static_cast<int>(stored->weapon >> 32), stored->accessory, stored->accessory2, stored->accessory3, stored->headPalette, stored->bodyPalette,
          stored->robe, stored->text, stored->bodyCostume
        );
        break;
      }
      case REPLAY_CHUNK_ACTORS_CHAT_ROOM:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorMessage32(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_STORE:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorTitle(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_PROGRESS:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceivePlayerMessage82(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_BUYING_STORE:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveActorText(record.data());
        break;
      case REPLAY_CHUNK_ACTORS_STATUS_CHANGE:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->ReceiveStatusChangeEntry(record.data());
        break;
      default:
        offset += header.bytes;
        break;
      }
    }
  finished:;
  }

  return offset;
}

// OFFSET: 0x00CCFD70
// FUNCTION: fn_21248
void CGameMode::UpdatePetFriendlyWindow(int previousFriendly) {
  if (!g_serviceOptions.Get(TT_PETINFO_ALERT_ONOFF)) {
    return;
  }

  if (g_session.GetPetFriendlyState(g_session.m_petFriendly) == 0 && g_session.m_petFriendly <= 100) {
    const std::uint32_t petId = g_session.petGid;
    if (!this->HasPetFriendlyNoticeId(petId)) {
      if (g_windowMgr.petInfoWnd == nullptr) {
        g_windowMgr.EnsureWindow(WID_PETINFOWND);
      }

      this->UpdatePetFriendlyNoticeIds(g_session.petGid, true);
    }
  }

  if (previousFriendly < g_session.m_petFriendly && g_session.m_petFriendly > 99) {
    this->petFriendlyNoticeIds.erase(g_session.petGid);
  }
}

struct EmblemFileRecord {
  /* 0000 */ int nameLength;
  /* 0004 */ char name[1];
};

// OFFSET: 0x00CECE30
// FUNCTION: fn_21362
bool CGameMode::SaveEmblemFile(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return false;
  }

  const int nameLength = reinterpret_cast<const EmblemFileRecord*>(data.data())->nameLength;
  std::string name(reinterpret_cast<const EmblemFileRecord*>(data.data())->name, nameLength);
  char path[260];
  std::memset(path, 0, sizeof(path));
  std::sprintf(path, "%s\\_tmpEmblem\\%s", g_applicationDirectory, name.c_str());
  CFile file;
  if (file.Open(path, 0, true, false)) {
    file.Close();
  } else {
    file.Close();
    std::FILE* output = std::fopen(path, "wb");
    if (output != nullptr) {
      std::fwrite(data.data() + offsetof(EmblemFileRecord, name) + nameLength, data.size() - nameLength - offsetof(EmblemFileRecord, name), 1, output);
      std::fclose(output);
    }
  }

  return true;
}

// OFFSET: 0x00CF0BA0
// FUNCTION: fn_21423
void WriteMyLog(const char* file, int line, const char* format, ...) {
  char message[0x801];
  std::memset(message, 0, sizeof(message));
  va_list arguments;
  va_start(arguments, format);
  _vsnprintf(message, 0x800, format, arguments);
  va_end(arguments);
  if (std::strrchr(file, '\\') != nullptr) {
    file = std::strrchr(file, '\\');
  }

  std::string path = FormatString("mylog(%s).txt", "Feb 11 2026");
  std::FILE* output = std::fopen(path.c_str(), "a");
  if (output != nullptr) {
    SYSTEMTIME time;
    GetLocalTime(&time);
    std::fprintf(
      output, "%-30s(%04d) %02d-%02d-%02d %02d:%02d:%02d.%03d %s\n", file, line, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond,
      time.wMilliseconds, message
    );
    std::fclose(output);
  }
}

// OFFSET: 0x00CF0090
// FUNCTION: fn_21411
std::string CGameMode::HuntTargetText(const RenewQuestOngoingInfo& quest, int index) {
  std::string text;
  if (std::strlen(quest.m_huntName[index]) == 0) {
    const int maxLevel = quest.m_huntMaxLevel[index];
    const int minLevel = quest.m_huntMinLevel[index];
    CRenewQuestMgr* manager = g_renewQuestMgr;
    text = static_cast<const std::string&>(manager->GetMonsterConditionText(quest.m_huntConditionFlags[index], minLevel, maxLevel));
  } else {
    text = static_cast<const std::string&>(FormatOwnedString("%s", quest.m_huntName[index]));
  }

  if (quest.m_huntKillCount[index] == quest.m_huntMaxCount[index]) {
    text = static_cast<const std::string&>(FormatOwnedString("%s [ %s ]", text.c_str(), LookupMessage(MSI_COMPLETE_HUNTING_QUEST)));
  } else {
    text = static_cast<const std::string&>(FormatOwnedString("%s [ %d / %d ]", text.c_str(), quest.m_huntKillCount[index], quest.m_huntMaxCount[index]));
  }

  return text;
}

#pragma pack(push, 1)
struct GameModeStoredSkillEffect {
  /* 0000 */ ReplayTaggedRecordHeader header;
  /* 0006 */ ActiveSkillEffect effect;
};
#pragma pack(pop)

static_assert(sizeof(GameModeStoredSkillEffect) == 0x22);
#pragma pack(push, 1)
struct GameModeStoredValue {
  /* 0000 */ ReplayTaggedRecordHeader header;
  /* 0006 */ int value;
};
#pragma pack(pop)

static_assert(sizeof(GameModeStoredValue) == 0xA);
// OFFSET: 0x00CE9050
// FUNCTION: fn_21346
std::vector<unsigned char> CGameMode::SaveActiveSkillEffects() {
  std::vector<unsigned char> data;

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_ACTIVE_SKILL_EFFECTS_BEGIN);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  for (auto it = g_activeSkillEffects.begin(), end = g_activeSkillEffects.end(); it != end; ++it) {
    ActiveSkillEffect effect = *it;
    if (effect.expiration != 0 && effect.expiration != 999999) {
      effect.expiration -= timeGetTime();
    }

    const std::vector<unsigned char> chunk = MakeFilledRecordChunk(REPLAY_CHUNK_ACTIVE_SKILL_EFFECTS_EFFECT, effect);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_ACTIVE_SKILL_EFFECTS_END);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  return data;
}

// OFFSET: 0x00CE9DB0
// FUNCTION: fn_21348
std::vector<unsigned char> CGameMode::SaveQuestState() {
  std::vector<unsigned char> data;

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_QUEST_STATE_BEGIN);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  {
    const std::vector<unsigned char> chunk = MakeFilledRecordChunk(REPLAY_CHUNK_QUEST_STATE_IS_ON_QUEST, this->isOnQuest);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_QUEST_STATE_END);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  return data;
}

// OFFSET: 0x00CF0E30
// FUNCTION: fn_21424
void CGameMode::SendNpcInputText(std::uint32_t npcId, const char* text, const char* replacement, int unused) {
  if (npcId != 0 && this->scene->GetGameActorByAID(npcId) == nullptr) {
    return;
  }

  char buffer[0x16A];
  std::memset(buffer, 0, sizeof(buffer));
  StringFormat(buffer, sizeof(buffer), static_cast<std::size_t>(-1), "%s", replacement != nullptr ? replacement : text);
  if (GetNavigationLinkParser()->HasUnownedItemLink(buffer) == true) {
    return;
  }

  const std::size_t length = std::strlen(buffer);
  const std::size_t size = length + offsetof(PACKET_CZ_INPUT_EDITDLGSTR, text);
  auto* packet = static_cast<PACKET_CZ_INPUT_EDITDLGSTR*>(_malloca(size));
  if (packet == nullptr) {
    return;
  }

  packet->npcId = npcId;
  packet->packetType = ID_CZ_INPUT_EDITDLGSTR;
  packet->length = static_cast<std::uint16_t>(size);
  memcpy_s(packet->text, length, buffer, length);
  GetRagConnection().Send(packet->length, packet);
  _freea(packet);
}

// GLOBAL: gl_25200
float g_cameraMinDistance = 230.0f;

// GLOBAL: gl_24576
float g_cameraBaseDistance = 300.0f;

// GLOBAL: gl_25201
float g_cameraPitch = -45.0f;

// GLOBAL: gl_25202
float g_indoorCameraPitch = -45.0f;

// GLOBAL: gl_25203
float g_indoorCameraDistance = 300.0f;

// GLOBAL: gl_25204
float g_outdoorCameraPitch = -45.0f;

// GLOBAL: gl_25205
float g_outdoorCameraDistance = 300.0f;

// OFFSET: 0x00CECB90
// FUNCTION: fn_21359
void CGameMode::InitializeCamera() {
  {
    const float z = this->scene->player->placement.position.z;
    const float y = this->scene->player->placement.position.y;
    const float x = this->scene->player->placement.position.x;
    CView* view = this->camera;
    view->camera.target.x = x;
    view->camera.target.y = y;
    view->camera.target.z = z;
  }
  {
    const float z = this->scene->player->placement.position.z;
    const float y = this->scene->player->placement.position.y;
    const float x = this->scene->player->placement.position.x;
    CView* view = this->camera;
    view->camera.desiredTarget.x = x;
    view->camera.desiredTarget.y = y;
    view->camera.desiredTarget.z = z;
  }
  this->hasViewParameters = 0;

  int found;
  const std::vector<std::string>* parameters = g_session.GetMapViewParameters(this->mapName, &found);
  if (found != 0) {
    this->hasViewParameters = 1;
    for (int index = 0; index < 9; ++index) {
      this->viewParameters[index] = static_cast<std::int16_t>(std::atof((*parameters)[index].c_str()));
    }
  }

  const bool indoor = g_session.IsIndoorMapName(this->mapName);
  this->canRotateView = !indoor;
  float pitchRange = 10.0f;
  float maxDistance = g_cameraBaseDistance;
  float pitch;
  float distance;
  if (!indoor) {
    pitchRange = 20.0f;
    maxDistance = g_serviceOptionJitterScale;
    pitch = g_outdoorCameraPitch;
    distance = g_outdoorCameraDistance;
  } else {
    this->fixedLongitude = 45.0f;
    this->camera->camera.yaw = 45.0f;
    this->camera->camera.desiredYaw = this->fixedLongitude;
    pitch = g_indoorCameraPitch;
    distance = g_indoorCameraDistance;
  }

  g_cameraDistance = distance;
  g_cameraPitch = pitch;
  if (-45.0f - pitchRange > pitch) {
    pitch = -45.0f - pitchRange;
    g_cameraPitch = pitch;
  }
  if (pitch > pitchRange - 45.0f) {
    pitch = pitchRange - 45.0f;
    g_cameraPitch = pitch;
  }
  if (g_cameraMinDistance > distance) {
    distance = g_cameraMinDistance;
    g_cameraDistance = distance;
  }
  if (distance > maxDistance) {
    g_cameraDistance = maxDistance;
  }

  if (this->hasViewParameters != 0) {
    g_cameraDistance = static_cast<float>(this->viewParameters[2]);
    this->camera->camera.yaw = static_cast<float>(this->viewParameters[5]);
    this->camera->camera.desiredYaw = static_cast<float>(this->viewParameters[5]);
    pitch = static_cast<float>(this->viewParameters[8]);
    g_cameraPitch = pitch;
  }

  this->camera->camera.pitch = pitch;
  this->camera->camera.desiredPitch = g_cameraPitch;
  this->camera->camera.distance = g_cameraDistance;
  this->camera->camera.desiredDistance = g_cameraDistance;
}

#include "Contents/Schedule/Schedule.h"
#include "UI/Text/UINameBalloonText.h"
#include "UI/Text/UITransBalloonText.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Actors/ActorPickNode.h"
#include "Client/Application/Registry.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Render/Textures/TextureCache.h"
#include "Security/ReassemblyPacketMgr.h"
#include "UI/Dialogs/UIWaitWnd.h"
#include <chrono>
#include <winsock2.h>
#include "UI/Dialogs/UIWordDisplayWnd.h"

class CPingLiveSchedule : public CSchedule {
public:
  // INLINED
  CPingLiveSchedule(const std::uint64_t& timestamp, const std::int64_t& interval)
      : CSchedule(timestamp, interval, SCHEDULE_FIXED_INTERVAL, ++g_schedulerSerial, 0) {
  }

  void Process(const std::uint64_t& now) override;
};

// OFFSET: 0x00CDEDF0
// FUNCTION: fn_21321
void CPingLiveSchedule::Process(const std::uint64_t& now) {
  this->timestamp = now;
  if (GetRagConnection().NativeSocket() == INVALID_SOCKET) {
    this->active = false;
    return;
  }

  const DWORD tick = timeGetTime();
  if (g_session.m_lastReceiveTick + 60000 < tick) {
    this->active = false;
    GetRagConnection().Close();
    g_windowMgr.EnsureWindow(WID_DISCONNECTEDSERVERMSGWND);
    return;
  }

  if (g_session.m_lastSendTick + 10000 < tick) {
    PACKET_CZ_PING_LIVE packet;
    packet.packetType = ID_CZ_PING_LIVE;
    GetRagConnection().Send(sizeof(packet), &packet);
  }
}

#include "Render/DeviceContext/DCSurface.h"
#include "Render/RenderSystemBase.h"
#include "Resource/ResourceMgr.h"
#include "Security/NProtectGameGuardMgr.h"
#include "Utility/Cipher/XorBytes.h"

// OFFSET: 0x00CDEF00
// FUNCTION: fn_21322
int CGameMode::Run() {
  while (this->running) {
    if (g_modalImmediate) {
      break;
    }

    if (!g_windowMgr.HasModalWindow()) {
      if (!g_windowMgr.persistentWindows.empty()) {
        if (g_windowMgr.retainedPersistentWindow) {
          for (UIWindow* window : g_windowMgr.persistentWindows) {
            g_windowMgr.Schedule(window);
          }
          g_windowMgr.retainedPersistentWindow = false;
        }
        g_windowMgr.persistentWindows.clear();
      }

      if (this->pendingCursorType != -1) {
        this->cursorType = this->pendingCursorType;
        this->cursorFrame = 0;
        this->pendingCursorType = -1;
        this->OnChangeState(this->cursorType);
      }
    }

    if (g_nProtectGameGuardMgr->HasError()) {
      GetRagConnection().Close();
      g_modeMgr.Quit();
      std::string message = g_nProtectGameGuardMgr->ErrorMessage();
      if (!message.empty()) {
        MessageBoxA(hWnd, message.c_str(), OBFUSCATE_TEXT("nProtect GameGuard", 0xADC51BF9C98B413DULL), 0);
      }
    }

    this->Update();
    Sleep(1);
  }

  this->FadeOutMode(0);
  return 1;
}

#include "Client/Input/Mouse.h"

// OFFSET: 0x00CDFC40
// FUNCTION: fn_21327
void CGameMode::TargetActorByAid(int aid) {
  if (this->isPlayerDead != 0) {
    return;
  }

  const unsigned char selfTargetOption = g_serviceOptions.Get(TT_NOSHIFT_ON_OFF);
  const unsigned char forceOption = g_serviceOptions.Get(TT_NOCTRL_ON_OFF);
  const int shiftHeld = HIBYTE(GetAsyncKeyState(VK_SHIFT));
  int force = shiftHeld;
  const std::intptr_t mode = this->skillUseType;
  const bool skillMode = mode == SUT_TO_CHARACTER || mode == SUT_TO_ALL;
  const bool isSelf = aid == static_cast<int>(g_session.m_aid);
  const bool allowed = (isSelf && mode == SUT_TO_ALL) || !isSelf;
  if (skillMode == true) {
    const bool support = IsSupportSkill(this->skillId);
    const bool optionalSelf = IsOptionalSelfTargetSkill(this->skillId);
    if (support == true) {
      force = 1;
    }
    if ((selfTargetOption != 0 || shiftHeld != 0) && optionalSelf == true) {
      force = 1;
    }

    CWorld* scene = this->scene;
    if (scene->isPKZone == 0 && scene->isEventPVPMode == 0) {
      if (scene->isSiegeMode != 0) {
        CGameActor* actor = scene->GetGameActorByAID(aid);
        if (actor != nullptr && !g_session.IsLocalPlayerAid(actor->GetGdid())) {
          GuildInfo* guildInfo = &g_guildInfo;
          if (!guildInfo->HasRelatedGuild(actor->GetGdid())) {
            force = 1;
          }
        }
      }
    } else if (!g_session.IsPartyMember(aid, true)) {
      force = 1;
    }
  }

  if (allowed && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && force != 0 && !HIBYTE(GetAsyncKeyState(VK_MENU))) {
    this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
    this->isAutoMoveClickOn = 0;
    if (g_session.GetSiegeMode() == 0 && (HIBYTE(GetAsyncKeyState(VK_CONTROL)) || forceOption != 0)) {
      this->RequestPlayerAction(aid, 0);
      this->forcedAttack = 1;
      return;
    }
    this->RequestPlayerAction(aid, 1);
    this->forcedAttack = 0;
  }
}

#include "Contents/Actors/Skill.h"

#pragma pack(push, 1)
struct SkillEntryPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t creatorAid;
  /* 000A */ std::int16_t x;
  /* 000C */ std::int16_t y;
  /* 000E */ unsigned char job;
  /* 000F */ unsigned char isVisible;
};
#pragma pack(pop)

static_assert(sizeof(SkillEntryPacket) == 16);
#pragma pack(push, 1)
struct GameModeStoredSkillEntry {
  /* 0000 */ ReplayTaggedRecordHeader header;
  /* 0006 */ SkillEntryPacket packet;
};
#pragma pack(pop)

static_assert(sizeof(GameModeStoredSkillEntry) == 0x16);
// OFFSET: 0x00CEB4C0
// FUNCTION: fn_21351
std::vector<unsigned char> CGameMode::WriteReplaySkillState() {
  std::vector<unsigned char> data;

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_GROUND_SKILLS_BEGIN);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  for (auto it = this->scene->skills.begin(); it != this->scene->skills.end(); ++it) {
    CSkill* const& skill = *it;
    SkillEntryPacket packet{};
    packet.packetType = ID_ZC_SKILL_ENTRY;
    packet.aid = skill->skillAid;
    packet.creatorAid = static_cast<std::uint32_t>(skill->sourceActorId);
    packet.job = static_cast<unsigned char>(skill->GetEffectiveJob(-1));
    packet.isVisible = 1;

    const C3dAttr* terrain = this->scene->terrain;
    const float positionX = skill->placement.position.x;
    const float positionZ = skill->placement.position.z;
    const int column = static_cast<int>(std::floor(static_cast<float>(terrain->width / 2) + positionX / static_cast<float>(terrain->cellSize)));
    const int row = static_cast<int>(std::floor(static_cast<float>(terrain->height / 2) + positionZ / static_cast<float>(terrain->cellSize)));
    packet.x = static_cast<std::int16_t>(column);
    packet.y = static_cast<std::int16_t>(row);
    const std::vector<unsigned char> chunk = MakeFilledRecordChunk(REPLAY_CHUNK_GROUND_SKILLS_ENTRY, packet);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  if (false) {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_GROUND_SKILLS_ENTRY2);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_GROUND_SKILLS_END);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  return data;
}

// OFFSET: 0x00CEBBB0
// FUNCTION: fn_21353
unsigned CGameMode::ReadReplayGuildInfo(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return 0xFFFFFFFFu;
  }

  ReplayTaggedRecordHeader header;
  std::vector<unsigned char> record;
  std::uint32_t guildId = 0;
  header.Clear();
  header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_NAME_CARD_BEGIN != header.id) {
    offset = 0xFFFFFFFFu;
  } else {
    while (data.size() > offset) {
      header.Clear();
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data() + offset);
      offset += 6;

      if (static_cast<int>(header.bytes) > 0) {
        record.resize(header.bytes, 0);
      }

      switch (header.id) {
      case REPLAY_CHUNK_NAME_CARD_END:
        goto finished;
      case REPLAY_CHUNK_NAME_CARD_GUILD_EMBLEM:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->SaveEmblemFile(record);
        break;
      case REPLAY_CHUNK_NAME_CARD_DATA:
        std::memcpy(record.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->nameCard.Load(record);
        break;
      case REPLAY_CHUNK_NAME_CARD_GUILD_ID:
        std::memcpy(&guildId, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case REPLAY_CHUNK_NAME_CARD_EMBLEM_VERSION: {
        int emblemVersion = 0;
        std::memcpy(&emblemVersion, data.data() + offset, header.bytes);
        offset += header.bytes;
        this->scene->player->SetGuildInfo(guildId, emblemVersion);
        g_guildInfo.m_guildId = guildId;
        break;
      }
      default:
        offset += header.bytes;
        break;
      }
    }
  }

finished:
  return offset;
}

#include "Contents/Actors/Item.h"

// INLINED
static int GetActorEmblemVersion(const CGuildMgr* guildMgr, CGameActor* actor) {
  return guildMgr->GetEmblemVersion(actor->GetGdid());
}

// OFFSET: 0x00CE93E0
// FUNCTION: fn_21347
std::vector<unsigned char> CGameMode::SaveNameCardState() {
  std::vector<unsigned char> data;

  AppendChunk(data, MakeEmptyChunk(REPLAY_CHUNK_NAME_CARD_BEGIN));
  std::vector<char> buffer;
  std::vector<std::string> names;
  const int saved = static_cast<int>(this->nameCard.Save(buffer));
  if (saved > 0) {
    AppendChunk(data, MakeDataChunk(REPLAY_CHUNK_NAME_CARD_DATA, buffer));
  }

  if (this->AppendGuildEmblem(buffer, names, this->scene->player->GetGdid(), GetActorEmblemVersion(g_guildMgr, this->scene->player))) {
    AppendChunk(data, MakeDataChunk(REPLAY_CHUNK_NAME_CARD_GUILD_EMBLEM, buffer));
  }

  AppendChunk(data, MakeFilledRecordChunk(REPLAY_CHUNK_NAME_CARD_GUILD_ID, this->scene->player->GetGdid()));
  AppendChunk(data, MakeFilledRecordChunk(REPLAY_CHUNK_NAME_CARD_EMBLEM_VERSION, GetActorEmblemVersion(g_guildMgr, this->scene->player)));
  for (std::list<CGameActor*>::iterator it = this->scene->actors.begin(); it != this->scene->actors.end(); ++it) {
    if (this->AppendGuildEmblem(buffer, names, (*it)->GetGdid(), GetActorEmblemVersion(g_guildMgr, *it))) {
      AppendChunk(data, MakeDataChunk(REPLAY_CHUNK_NAME_CARD_GUILD_EMBLEM, buffer));
    }
  }

  AppendChunk(data, MakeEmptyChunk(REPLAY_CHUNK_NAME_CARD_END));
  return data;
}

#include "UI/Chat/UIChatRoomTitle.h"
#include "UI/Shop/UIMerchantShopTitle.h"
#include "UI/Text/UIStaticText.h"

#pragma pack(push, 1)
struct ChatRoomEntryPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t packetLength;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ std::uint32_t roomId;
  /* 000C */ std::uint16_t maxCount;
  /* 000E */ std::uint16_t curCount;
  /* 0010 */ unsigned char type;
};

struct ShopEntryPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ char name[0x50];
};

struct ProgressPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t color;
  /* 0006 */ std::uint32_t seconds;
};

struct GameModeStoredRecord0191 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint16_t statusType;
  /* 0008 */ int duration;
  /* 000C */ int remainingTime;
  /* 0010 */ int value1;
  /* 0014 */ int value2;
  /* 0018 */ int value3;
};
#pragma pack(pop)

static_assert(sizeof(ChatRoomEntryPacket) == 0x11);
static_assert(sizeof(ShopEntryPacket) == 0x56);
static_assert(sizeof(ProgressPacket) == 0xA);
static_assert(sizeof(GameModeStoredRecord0191) == 0x1C);
static_assert(sizeof(GameModeStoredRecord00DA) == 0x3F);
// OFFSET: 0x00CEA510
// FUNCTION: fn_21350
std::vector<unsigned char> CGameMode::SaveActorStates() {
  std::vector<unsigned char> data;

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_ACTORS_BEGIN);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  std::vector<char> scratch;
  for (std::list<CGameActor*>::iterator it = this->scene->actors.begin(); it != this->scene->actors.end(); ++it) {
    if ((*it)->storedActorEntry == 0) {
      if ((*it)->render.state == ST_MOVE) {
        AppendChunk(data, MakeDataChunk(REPLAY_CHUNK_ACTORS_MOVE_ENTRY_BODY, this->BuildActorEntryPacket(*it, ID_ZC_NOTIFY_MOVEENTRY11)));
      } else {
        AppendChunk(data, MakeDataChunk(REPLAY_CHUNK_ACTORS_STATE_ENTRY_NAMED_BODY, this->BuildActorEntryPacket(*it, ID_ZC_NOTIFY_STANDENTRY11)));
      }
    }

    UIChatRoomTitle* room = static_cast<UIChatRoomTitle*>((*it)->actorWindows[1]);
    if (room != nullptr) {
      scratch.resize(sizeof(ChatRoomEntryPacket), 0);
      auto* packet = reinterpret_cast<ChatRoomEntryPacket*>(scratch.data());
      packet->type = ID_ZC_ROOM_NEWENTRY;
      packet->packetLength = static_cast<std::uint16_t>(room->info.title.size() + sizeof(ChatRoomEntryPacket));
      packet->aid = (*it)->render.accountId;
      packet->roomId = room->info.id;
      packet->maxCount = static_cast<std::uint16_t>(room->info.memberLimit);
      packet->curCount = static_cast<std::uint16_t>(room->info.memberCount);
      packet->type = static_cast<unsigned char>(room->info.type);
      scratch.insert(scratch.end(), room->info.title.begin(), room->info.title.end());
      const std::vector<unsigned char> chunk = MakeDataChunk(REPLAY_CHUNK_ACTORS_CHAT_ROOM, scratch);
      data.insert(data.end(), chunk.begin(), chunk.end());
    }

    CGameActor* actor = *it;
    if (actor->storedActorEntry == 1) {
      AppendChunk(data, MakeDataChunk(REPLAY_CHUNK_ACTORS_STANDING_PC, this->BuildStoredActorRecord(actor, 0)));
    }

    UIMerchantShopTitle* shop = static_cast<UIMerchantShopTitle*>((*it)->actorWindows[2]);
    if (shop != nullptr) {
      scratch.resize(sizeof(ShopEntryPacket), 0);
      auto* packet = reinterpret_cast<ShopEntryPacket*>(scratch.data());
      packet->packetType = ID_ZC_STORE_ENTRY;
      packet->aid = (*it)->render.accountId;
      std::memcpy(packet->name, shop->label->tooltip.c_str(), sizeof(packet->name));
      const std::vector<unsigned char> chunk = MakeDataChunk(REPLAY_CHUNK_ACTORS_STORE, scratch);
      data.insert(data.end(), chunk.begin(), chunk.end());
    }

    if ((*it)->actorWindows[3] != 0) {
      scratch.resize(sizeof(ProgressPacket), 0);
      auto* packet = reinterpret_cast<ProgressPacket*>(scratch.data());
      packet->color = 0;
      packet->packetType = ID_ZC_PROGRESS;
      packet->seconds = ((*it)->skillRechargeEndTick - (*it)->skillRechargeStartTick) / 1000;
      const std::vector<unsigned char> chunk = MakeDataChunk(REPLAY_CHUNK_ACTORS_PROGRESS, scratch);
      data.insert(data.end(), chunk.begin(), chunk.end());
    }

    UIMerchantShopTitle* buyingShop = static_cast<UIMerchantShopTitle*>((*it)->actorWindows[4]);
    if (buyingShop != nullptr) {
      scratch.resize(sizeof(ShopEntryPacket), 0);
      auto* packet = reinterpret_cast<ShopEntryPacket*>(scratch.data());
      packet->packetType = ID_ZC_BUYING_STORE_ENTRY;
      packet->aid = (*it)->render.accountId;
      std::memcpy(packet->name, buyingShop->label->tooltip.c_str(), sizeof(packet->name));
      const std::vector<unsigned char> chunk = MakeDataChunk(REPLAY_CHUNK_ACTORS_BUYING_STORE, scratch);
      data.insert(data.end(), chunk.begin(), chunk.end());
    }

    const int madogearType = (*it)->GetMadogearType();
    if (madogearType > MADOGEAR_TYPE_NONE) {
      GameModeStoredRecord0191 record;
      record.packetType = 0;
      record.aid = (*it)->render.accountId;
      record.statusType = EFST_MADOGEAR_TYPE;
      record.remainingTime = 9999;
      record.value1 = madogearType;
      record.value2 = 0;
      record.duration = 9999;
      record.value3 = 0;

      const std::vector<unsigned char> chunk = MakeFilledRecordChunk(REPLAY_CHUNK_ACTORS_STATUS_CHANGE, record);
      data.insert(data.end(), chunk.begin(), chunk.end());
    }
  }

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_ACTORS_END);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  return data;
}

#pragma pack(push, 1)
struct ItemEntryPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t itemId;
  /* 000A */ unsigned char identified;
  /* 000B */ std::int16_t x;
  /* 000D */ std::int16_t y;
  /* 000F */ std::int16_t count;
  /* 0011 */ unsigned char subX;
  /* 0012 */ unsigned char subY;
};

struct GameModeStoredItemEntry {
  /* 0000 */ ReplayTaggedRecordHeader header;
  /* 0006 */ ItemEntryPacket packet;
};
#pragma pack(pop)

static_assert(sizeof(ItemEntryPacket) == 0x13);
static_assert(sizeof(GameModeStoredItemEntry) == 0x19);
#include "Contents/Items/ItemNaming.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "Contents/Effects/Core/EffectActor.h"

#pragma pack(push, 1)
struct GameModeUiMessage {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ int values[6];
  /* 001E */ char text[1];
};

struct GameModeUiWhisperMessage {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ char target[0x19];
  /* 001F */ char text[1];
};

struct GameModeUiKindTextMessage {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ int kind;
  /* 000A */ int padding_000A;
  /* 000E */ char text[1];
};

struct GameModeUiNavigationMessage {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ char name[0x1E];
  /* 0024 */ int kind;
  /* 0028 */ unsigned char mode;
  /* 0029 */ bool flag;
  /* 002A */ int x;
  /* 002E */ int y;
  /* 0032 */ int id;
};

struct GameModeUiDestinationMessage {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ char mapName[0x1E];
  /* 0024 */ int x;
  /* 0028 */ int y;
};

struct GameModeUiDragMessage {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ int windowId;
  /* 000A */ int x;
  /* 000E */ int y;
  /* 0012 */ int source;
  /* 0016 */ std::uint32_t id;
  /* 001A */ std::uint32_t price;
  /* 001E */ std::uint32_t realPrice;
  /* 0022 */ int quantity;
  /* 0026 */ int slot;
  /* 002A */ int itemType;
  /* 002E */ std::uint32_t refine;
  /* 0032 */ unsigned char identified;
  /* 0033 */ char resource[100];
  /* 0097 */ char name[100];
  /* 00FB */ char skillName[100];
  /* 015F */ int skillLevel;
  /* 0163 */ std::uint32_t cards[4];
  /* 0173 */ unsigned char skill;
  /* 0174 */ int optionCount;
  /* 0178 */ unsigned char options[25];
};
#pragma pack(pop)

static_assert(offsetof(GameModeUiMessage, text) == 0x1E);
static_assert(offsetof(GameModeUiWhisperMessage, text) == 0x1F);
static_assert(offsetof(GameModeUiKindTextMessage, text) == 0x0E);
static_assert(offsetof(GameModeUiNavigationMessage, id) == 0x32);
static_assert(offsetof(GameModeUiDestinationMessage, y) == 0x28);
static_assert(offsetof(GameModeUiDragMessage, options) == 0x178);
// OFFSET: 0x00CE8990
// FUNCTION: fn_49023
void CGameMode::ReceiveUiEditTexts(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(values->values[0]));
  if (window != nullptr) {
    window->RestoreEditTexts(reinterpret_cast<const unsigned char*>(&values->values[1]));
  }
}

// OFFSET: 0x00CE89C0
// FUNCTION: fn_49024
void CGameMode::ReceiveUiExchangeItemCount(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  this->exchangeItemCnt = values->values[0];
}

// OFFSET: 0x00CE89E0
// FUNCTION: fn_49025
void CGameMode::ReceiveUiModeMessage(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  this->SendMsg(values->values[0], values->values[1], values->values[2], values->values[3], 0);
  this->SendMsg(MM_CANCEL_USE_SKILL, 0, 0, 0, 0);
}

// OFFSET: 0x00CE8A20
// FUNCTION: fn_49026
void CGameMode::ReceiveUiWhisper(const unsigned char* message) {
  const GameModeUiWhisperMessage* whisper = reinterpret_cast<const GameModeUiWhisperMessage*>(message);
  this->lastWhisperName.assign(whisper->target, std::strlen(whisper->target));
  this->lastWhisper.assign(whisper->text, std::strlen(whisper->text));
}

// OFFSET: 0x00CE8A70
// FUNCTION: fn_49027
void CGameMode::ReceiveUiStartNavigation(const unsigned char* message) {
  const GameModeUiNavigationMessage* navigation = reinterpret_cast<const GameModeUiNavigationMessage*>(message);
  g_navigationManager.StartNavigation(
    std::string(navigation->name), navigation->kind, navigation->mode, navigation->flag, navigation->x, navigation->y, navigation->id
  );
}

// OFFSET: 0x00CE8B10
// FUNCTION: fn_49028
void CGameMode::ReceiveUiNavigationStates(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  std::vector<char> states(values->length - 6, 0);
  std::memcpy(&states[0], values->values, states.size());
  g_windowMgr.CloseWindow(WID_COMBOBOXWND);
  g_navigationManager.LoadStates(states);
  if (g_windowMgr.navigationWnd != nullptr) {
    g_windowMgr.navigationWnd->FillRouteGroups();
  }
}

// OFFSET: 0x00CE8C30
// FUNCTION: fn_49029
void CGameMode::ReceiveUiNavigationDestination(const unsigned char* message) {
  const GameModeUiDestinationMessage* destination = reinterpret_cast<const GameModeUiDestinationMessage*>(message);
  g_navigationManager.SetDestinationMap(std::string(destination->mapName), destination->x, destination->y);
}

// OFFSET: 0x00CE8CC0
// FUNCTION: fn_49031
void CGameMode::ReceiveUiWindowValues(unsigned char* message) {
  GameModeUiMessage* values = reinterpret_cast<GameModeUiMessage*>(message);
  if (values->values[1] == ID_OK && values->values[0] == WID_MERCHANTSHOPMAKEWND) {
    values->values[1] = ID_CANCEL;
  }
  if (values->values[1] == ID_OK && values->values[0] == WID_MERCHANTSHOPMAKEWND_MODE_1) {
    return;
  }
  UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(values->values[0]));
  if (window != nullptr) {
    window->SendMsg(nullptr, values->values[5], values->values[1], values->values[2], values->values[3], values->values[4]);
  }
}

// OFFSET: 0x00CE8D20
// FUNCTION: fn_49033
void CGameMode::ReceiveUiNavigationMessage(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  if (values->values[0] == WID_NAVIGATIONV4WND && g_windowMgr.navigationWnd != nullptr) {
    g_windowMgr.navigationWnd->SendMsg(nullptr, values->values[1], values->values[2], reinterpret_cast<std::intptr_t>(&values->values[3]), 0, 0);
  }
}

// OFFSET: 0x00CE8D60
// FUNCTION: fn_49034
void CGameMode::ReceiveUiStoreTitle(const unsigned char* message) {
  const GameModeUiKindTextMessage* text = reinterpret_cast<const GameModeUiKindTextMessage*>(message);
  switch (text->kind) {
  case WID_MERCHANTSHOPMAKEWND_MODE_1:
    g_session.storeTitle.assign(text->text, std::strlen(text->text));
    break;
  case WID_MERCHANTSHOPMAKEWND:
    g_session.storeTitle.assign(text->text, std::strlen(text->text));
    break;
  }
}

// OFFSET: 0x00CE8DC0
// FUNCTION: fn_49035
void CGameMode::ReceiveUiOpenWindow(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  g_windowMgr.EnsureWindow(values->values[0]);
}

// OFFSET: 0x00CE8280
// FUNCTION: fn_51503
void CGameMode::ReceiveUiChatRoomSettings(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  char buffer[200];
  std::memset(buffer, 0, sizeof(buffer));
  std::memcpy(buffer, values->text, values->values[0]);
  this->chatRoom.title.assign(buffer, std::strlen(buffer));
  std::memset(buffer, 0, sizeof(buffer));
  std::memcpy(buffer, values->text + values->values[0], values->values[1]);
  this->chatRoom.password.assign(buffer, std::strlen(buffer));
  this->chatRoom.type = values->values[2];
  this->chatRoom.memberCount = values->values[3];
  this->chatRoom.memberLimit = values->values[4];
  this->chatRoom.id = values->values[5];
}

// OFFSET: 0x00CE83E0
// FUNCTION: fn_51504
void CGameMode::ReceiveUiCloseWindow(const unsigned char* message) {
  const GameModeUiMessage* values = reinterpret_cast<const GameModeUiMessage*>(message);
  g_windowMgr.CloseWindowExcept251(values->values[0]);
}

// OFFSET: 0x00CCF680
// FUNCTION: fn_21244
void CGameMode::ProcessUiMessage(unsigned char* message) {
  GameModeUiMessage* values = reinterpret_cast<GameModeUiMessage*>(message);
  switch (values->type) {
  case REPLAY_UI_RESPONSE: {
    if (values->values[1] == ID_OK && values->values[0] == WID_MERCHANTSHOPMAKEWND) {
      values->values[1] = ID_CANCEL;
    }
    if (values->values[1] == ID_OK && values->values[0] == WID_MERCHANTSHOPMAKEWND_MODE_1) {
      break;
    }
    UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(values->values[0]));
    if (window != nullptr) {
      window->SendMsg(nullptr, UM_COMMAND, values->values[1], values->values[2], values->values[3], values->values[4]);
    }
    break;
  }
  case REPLAY_UI_DROP:
    this->ReceiveUiDragMessage(message);
    break;
  case REPLAY_UI_EDIT_TEXTS:
    this->ReceiveUiEditTexts(message);
    break;
  case REPLAY_UI_EXCHANGE_ITEM_COUNT:
    this->ReceiveUiExchangeItemCount(message);
    break;
  case REPLAY_UI_CHATROOM_SETTINGS:
    this->ReceiveUiChatRoomSettings(message);
    break;
  case REPLAY_UI_MODE_MESSAGE:
    this->ReceiveUiModeMessage(message);
    break;
  case REPLAY_UI_WHISPER:
    this->ReceiveUiWhisper(message);
    break;
  case REPLAY_UI_STORE_TITLE:
    this->ReceiveUiStoreTitle(message);
    break;
  case REPLAY_UI_NAVIGATION_MESSAGE:
    this->ReceiveUiNavigationMessage(message);
    break;
  case REPLAY_UI_OPEN_WINDOW:
    this->ReceiveUiOpenWindow(message);
    break;
  case REPLAY_UI_START_NAVIGATION:
    this->ReceiveUiStartNavigation(message);
    break;
  case REPLAY_UI_NAVIGATION_STATES:
    this->ReceiveUiNavigationStates(message);
    break;
  case REPLAY_UI_NAVIGATION_DESTINATION:
    this->ReceiveUiNavigationDestination(message);
    break;
  case REPLAY_UI_WINDOW_VALUES:
    this->ReceiveUiWindowValues(message);
    break;
  case REPLAY_UI_CLOSE_WINDOW:
    this->ReceiveUiCloseWindow(message);
    break;
  }
}

// OFFSET: 0x00CE8400
// FUNCTION: fn_21341
void CGameMode::ReceiveUiDragMessage(const unsigned char* message) {
  const GameModeUiDragMessage* packet = reinterpret_cast<const GameModeUiDragMessage*>(message);
  ModeDragState drag;
  drag.source = packet->source;
  drag.id = packet->id;
  drag.itemValue = packet->price;
  drag.price = packet->realPrice;
  drag.quantity = packet->quantity;
  drag.slot = packet->slot;
  drag.type = packet->itemType;
  drag.refine = packet->refine;
  drag.identified = packet->identified;
  drag.resource = packet->resource;
  drag.name = packet->name;
  drag.skillName = packet->skillName;
  drag.skillLevel = packet->skillLevel;
  for (int index = 0; index < 4; ++index) {
    drag.cards[index] = packet->cards[index];
  }
  drag.skill = packet->skill;
  drag.optionCount = packet->optionCount;
  if (drag.optionCount > 5) {
    drag.optionCount = 0;
  }
  for (int index = 0; index < drag.optionCount; ++index) {
    std::memcpy(&drag.options[index], &packet->options[index * 5], sizeof(drag.options[index]));
  }

  UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(packet->windowId));
  this->drag = drag;

  if (this->drag.quantity != 1) {
    this->isDragAllowed = this->IsAllowedPair(packet->windowId, packet->source);
  } else {
    const int kind = packet->windowId;
    if (kind == WID_ITEMPURCHASEWND || kind == WID_MERCHANTITEMPURCHASEWND) {
      if (packet->itemType <= TYPE_EVENT || packet->itemType == TYPE_PETEGG) {
        this->isDragAllowed = this->IsAllowedPair(kind, packet->source);
      }
    } else if (kind == WID_ITEMSHOPWND) {
      if (packet->itemType <= TYPE_EVENT || packet->itemType == TYPE_PETEGG) {
        this->isDragAllowed = this->IsAllowedPair(WID_ITEMSHOPWND, packet->source);
      }
    }
  }

  if (window != nullptr) {
    window->DragAndDrop(packet->x, packet->y, reinterpret_cast<std::intptr_t>(&drag));
  }

  const int kind = packet->windowId;
  if (kind == WID_SHORTCUTWND || kind == WID_QUIKSLOTWND) {
    this->isDragAllowed = 0;
  } else if (this->isDragAllowed == 1 && g_windowMgr.itemDropCntWnd != nullptr) {
    if (drag.type != TYPE_CARD) {
      const ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(std::atoi(drag.name.c_str())));
      g_windowMgr.itemDropCntWnd->SendMsg(nullptr, UM_SETTEXT, 0, reinterpret_cast<std::intptr_t>(description.identifiedName), 0, 0);
    } else {
      const ItemCardName card = FindItemCardName(std::atoi(drag.name.c_str()));
      g_windowMgr.itemDropCntWnd->SendMsg(nullptr, UM_SETTEXT, 0, reinterpret_cast<std::intptr_t>(card.name), 0, 0);
    }
  }

  this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x00CEA0C0
// FUNCTION: fn_21349
std::vector<unsigned char> CGameMode::SaveGroundItems() {
  std::vector<unsigned char> data;

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_GROUND_ITEMS_BEGIN);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  for (auto it = this->scene->items.begin(); it != this->scene->items.end(); ++it) {
    CItem* item = *it;
    ItemEntryPacket packet;
    packet.packetType = ID_ZC_ITEM_ENTRY;
    packet.aid = item->itemAid;
    packet.itemId = item->itemId;
    packet.identified = item->identified;

    {
      int column;
      int row;
      int subColumn;
      int subRow;
      const float x = item->placement.position.x;
      const float z = item->placement.position.z;
      this->WorldSubcell(x, z, column, row, subColumn, subRow);
      packet.x = static_cast<std::int16_t>(column);
      packet.y = static_cast<std::int16_t>(row);
      packet.subX = static_cast<unsigned char>(subColumn);
      packet.subY = static_cast<unsigned char>(subRow);
    }

    const int length = static_cast<int>(item->name.size());
    std::size_t digits = 0;
    for (int index = length - 4; index >= 0; --index) {
      if ((*it)->name[index] == ' ') {
        break;
      }
      ++digits;
    }
    char text[6] = {};
    std::memcpy(text, (*it)->name.c_str() + (length - 3) - digits, digits);
    packet.count = static_cast<std::int16_t>(std::atoi(text));
    const std::vector<unsigned char> chunk = MakeFilledRecordChunk(REPLAY_CHUNK_GROUND_ITEMS_FALL_ENTRY, packet);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  {
    const std::vector<unsigned char> chunk = MakeEmptyChunk(REPLAY_CHUNK_GROUND_ITEMS_END);
    data.insert(data.end(), chunk.begin(), chunk.end());
  }

  return data;
}

// OFFSET: 0x00CEFFC0
// FUNCTION: fn_21409
UIBroadcastBalloon* CGameMode::EnsureBroadcastBalloon() {
  if (!this->broadcastBalloon) {
    this->broadcastBalloon = new UIBroadcastBalloon();
    this->broadcastBalloon->SetSize(g_renderer->viewport.width, 50);
    this->broadcastBalloon->Move(0, 51);
    g_windowMgr.AddRenderedFront(this->broadcastBalloon);
  }
  return this->broadcastBalloon;
}

// OFFSET: 0x00CDBB10
// FUNCTION: fn_21311
void CGameMode::EnsureNameBalloon(UINameBalloonText*& balloon) {
  if (balloon) {
    return;
  }

  switch (g_serviceOptions.Get(TT_NAME_ABOVE_HEAD_ON_OFF) != 0) {
  case NAME_BALLOON_BOTTOM:
    balloon = new UINameBalloonText();
    balloon->SetSize(8, 8);
    break;
  case NAME_BALLOON_TOP:
    balloon = new UINameBalloonText();
    balloon->SetSize(8, 8);
    break;
  case NAME_BALLOON_LEFT:
    balloon = new UIVerticalNameBalloonText();
    balloon->SetSize(8, 8);
    break;
  case NAME_BALLOON_RIGHT:
    balloon = new UIVerticalNameBalloonText();
    balloon->SetSize(8, 8);
    break;
  default:
    balloon = new UINameBalloonText();
    balloon->SetSize(8, 8);
    break;
  }

  g_windowMgr.AddRenderedFront(balloon);
}

// OFFSET: 0x00CDD240
// FUNCTION: fn_21315
void CGameMode::OpenWordDisplay(CGameActor* actor) {
  if (actor->actorTitleWindow || IsAdminAccount(actor->render.accountId)) {
    return;
  }

  if (!IsAdminAccount(g_session.m_aid)) {
    if (IsCloaking(actor->GetStateFlags()) || IsHiding(actor->GetStateFlags()) || IsInvisible(actor->GetStateFlags())) {
      return;
    }
  }

  UIWordDisplayWnd* window = new UIWordDisplayWnd();
  window->SendMsg(nullptr, AM_UPDATEGAGE, actor->render.accountId, 0, 0, 0);
  g_windowMgr.AddRendered(window);
  actor->actorTitleWindow = window;
}

// OFFSET: 0x00CF0250
// FUNCTION: fn_49238
__forceinline UIBroadcastBalloon* CGameMode::EnsureNoticeBalloon() {
  if (!this->noticeBalloon) {
    this->noticeBalloon = new UIBroadcastBalloon();
    this->noticeBalloon->SetSize(g_renderer->viewport.width, 50);
    this->noticeBalloon->Move(0, ScaleByScreenHeight(130));
    g_windowMgr.AddRenderedFront(this->noticeBalloon);
  }

  return this->noticeBalloon;
}

// OFFSET: 0x00CFF070
// FUNCTION: fn_21435
void CGameMode::ShowNoticeBalloon(const std::vector<std::string>* lines) {
  if (!lines || lines->empty()) {
    return;
  }

  UIBroadcastBalloon* balloon = this->EnsureNoticeBalloon();
  if (!balloon) {
    return;
  }

  BroadcastBalloonMessage message(20);
  for (const std::string& line : *lines) {
    message.lines.emplace_back(line, 0xFFFF, 0);
  }
  balloon->AddMessage(2, message);
}

// OFFSET: 0x00CDD7A0
// FUNCTION: fn_21319
void CGameMode::End() {
  CSchedule* schedule = g_timeScheduler->FindSchedule(g_session.m_pingLiveSchedule);
  if (schedule) {
    schedule->active = false;
  }
  g_timeScheduler->RemoveSchedulesByKey(4);
  this->StopReplayRecording();
  g_soundMgr->EndSamples();
  if (this->scene) {
    this->scene->OnExitFrame();
    delete this->scene;
  }

  if (this->camera) {
    this->camera->OnExitFrame();
    delete this->camera;
  }

  g_actorPickNode.Clear();
  ResourceMgr::Instance().ClearUnused("rsm");
  ResourceMgr::Instance().ClearUnused("rsw");
  ResourceMgr::Instance().ClearUnused("gat");
  ResourceMgr::Instance().ClearExpired();
  g_texMgr.ClearUnused();
  g_renderer->ClearFrame();
  g_renderer->atlas.Clear();
  g_windowMgr.SaveShortcutItems();
  this->SaveNameBalloonPosToReg();

  this->SaveCameraView();

  if (g_session.m_autoSaveChat != 0) {
    this->CloseWhisperRecord();
  }
  g_effectMgr->Clear();
  g_session.SaveMiniPartyInfo();
  g_session.SetPlayerSkillMode(0);
}

// OFFSET: 0x00CE8DE0
// FUNCTION: fn_21342
void CGameMode::ReloadScene() {
  this->scene->Clear();
  this->scene->CreatePlayer();
  this->scene->LoadMapEffects();
  g_weatherEffect.ResetEffect();
  this->mousePointer = new CMousePointer();
  this->scene->objects.push_back(this->mousePointer);
  const float z = this->scene->player->placement.position.z;
  const float y = this->scene->player->placement.position.y;
  const float x = this->scene->player->placement.position.x;
  CView* view = this->camera;
  view->camera.target.x = x;
  view->camera.target.y = y;
  view->camera.target.z = z;
}

// OFFSET: 0x00CDBEB0
// FUNCTION: fn_21314
void CGameMode::PlayItemUseEffect(int itemId, std::uint32_t aid) {
  ITEM_INFO item = g_session.LookupClientItem(itemId, 0);
  CRenderObject* actor;
  if (aid == g_session.m_aid) {
    CPlayer* player = this->scene->player;
    actor = player;
    if (actor == nullptr) {
      return;
    }

    if (itemId == ITEMID_BM75) {
      const int job = player->GetEffectiveJob(-1);
      char text[0x100];
      if (job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B) {
        strcpy_s(text, sizeof(text), LookupMessage(MSI_PLUSEXP50));
      } else {
        strcpy_s(text, sizeof(text), LookupMessage(MSI_PLUSEXP75));
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF00, 8, 0, 0);
    }
  } else {
    actor = this->scene->GetGameActorByAID(aid);
    if (actor == nullptr) {
      return;
    }
  }

  int effectId = -1;
  int secondEffectId = -1;
  switch (itemId) {
  case ITEMID_RED_POTION:
  case ITEMID_RED_HERB:
  case ITEMID_RED_SLIM_POTION:
  case ITEMID_NOVICE_POTION:
  case ITEMID_STRAWBERRY:
  case ITEMID_LIGHT_RED_POT:
  case ITEMID_NOVICE_POTION_B:
  case ITEMID_RED_SLIM_POTION_B:
  case ITEMID_RED_POTION_B:
  case ITEMID_TYR_S_BLESSING:
    effectId = EF_POTION1;
    break;
  case ITEMID_ORANGE_POTION:
  case ITEMID_DELICIOUS_FISH:
  case ITEMID_LIGHT_ORANGE_POT:
  case ITEMID_ORANGE_POTION_B:
  case ITEMID_MORA_BERRY:
    effectId = EF_POTION2;
    break;
  case ITEMID_YELLOW_POTION:
  case ITEMID_YELLOW_HERB:
  case ITEMID_YELLOW_SLIM_POTION:
  case ITEMID_LIGHT_YELLOW_POT:
  case ITEMID_YELLOW_POTION_B:
  case ITEMID_YELLOW_SLIM_POTION_B:
    effectId = EF_POTION3;
    break;
  case ITEMID_WHITE_POTION:
  case ITEMID_WHITE_HERB:
  case ITEMID_WHITE_SLIM_POTION:
  case ITEMID_RICE_CAKE:
  case ITEMID_LONG_RICE_CAKE:
  case ITEMID_HASH_RICE_CAKE:
  case ITEMID_LIGHT_WHITE_POT:
  case ITEMID_SIEGE_WHITE_POTION:
  case ITEMID_WOE_WHITE_POTION:
  case ITEMID_TE_WHITE_POTION:
  case ITEMID_TE_WHITE_SLIM_POTION:
  case ITEMID_WHITE_POTION_B:
  case ITEMID_WHITE_SLIM_POTION_B:
    effectId = EF_POTION4;
    break;
  case ITEMID_BLUE_POTION:
  case ITEMID_BLUE_HERB:
  case ITEMID_LIGHT_BLUE_POT:
  case ITEMID_SIEGE_BLUE_POTION:
  case ITEMID_WOE_BLUE_POTION:
  case ITEMID_BLUE_POTION_B:
    effectId = EF_POTION5;
    break;
  case ITEMID_GREEN_POTION:
  case ITEMID_GREEN_HERB:
  case ITEMID_GREEN_POTION_B:
    effectId = EF_POTION6;
    break;
  case ITEMID_APPLE:
  case ITEMID_BANANA:
  case ITEMID_CARROT:
  case ITEMID_SWEET_POTATO:
  case ITEMID_APPLE_JUICE:
  case ITEMID_BANANA_JUICE:
  case ITEMID_CARROT_JUICE:
  case ITEMID_PUMPKIN:
  case ITEMID_CHEESE:
  case ITEMID_NICE_SWEET_POTATO:
  case ITEMID_POPPED_RICE:
  case ITEMID_ORANGE:
  case ITEMID_REALGAR_WINE:
    effectId = EF_POTION7;
    break;
  case ITEMID_GRAPE:
  case ITEMID_GRAPE_JUICE:
  case ITEMID_LEMON:
  case ITEMID_YGGDRASILBERRY:
  case ITEMID_MAGICAL_CARNATION:
  case ITEMID_EXORCIZE_HERB:
  case ITEMID_ANCILLA:
  case ITEMID_MANUK_S_COURAGE:
  case ITEMID_LUCIOLA_S_HONEY_JAM:
  case ITEMID_TINY_WATERBOTTLE:
    effectId = EF_POTION8;
    break;
  case ITEMID_MEAT:
  case ITEMID_HONEY:
  case ITEMID_MILK:
  case ITEMID_LEAFLET_OF_HINAL:
  case ITEMID_LEAFLET_OF_ALOE:
  case ITEMID_ROYAL_JELLY:
  case ITEMID_MONSTER_S_FEED:
  case ITEMID_CANDY:
  case ITEMID_CANDY_STRIPER:
  case ITEMID_ICE_CREAM:
  case ITEMID_PET_FOOD:
  case ITEMID_WELL_BAKED_COOKIE:
  case ITEMID_PIECE_OF_CAKE:
  case ITEMID_FALCON_S_FEED:
  case ITEMID_PECOPECO_S_FEED:
  case ITEMID_FESTIVE_COOKIE:
  case ITEMID_FESTIVE_RAINBOW_CAKE:
  case ITEMID_FISH_SLICE:
  case ITEMID_SHUSI:
  case ITEMID_KETUPAT:
  case ITEMID_BUN:
  case ITEMID_PIZZA:
  case ITEMID_PIZZA_01:
  case ITEMID_RICE_BALL:
  case ITEMID_VITA500_BOTTLE:
  case ITEMID_TOMYUMKUNG:
  case ITEMID_PRAWN:
  case ITEMID_LUCKY_CANDY:
  case ITEMID_LUCKY_CANDY_CANE:
  case ITEMID_LUCKY_COOKIE:
  case ITEMID_PIECE_OF_CAKE_:
  case ITEMID_PRICKLY_FRUIT:
  case ITEMID_GRAIN:
  case ITEMID_BREAD:
  case ITEMID_MUSHROOM:
  case ITEMID_KETUPAT_:
  case ITEMID_FISH_BALL_SOUP:
  case ITEMID_WURST:
  case ITEMID_MOTHER_S_CAKE:
  case ITEMID_KOREA_RICE_CAKE:
  case ITEMID_WOE_VIOLET_POTION:
  case ITEMID_LUCKY_COOKIE_B:
  case ITEMID_LUCKY_CANDY_CANE_B:
  case ITEMID_RICE_BALL_B:
  case ITEMID_CANDY_STRIPER_B:
  case ITEMID_LUCKY_CANDY_B:
  case ITEMID_CANDY_B:
  case ITEMID_PIECE_OF_CAKE_B:
  case ITEMID_WELL_BAKED_COOKIE_B:
    effectId = EF_EXIT;
    break;
  case ITEMID_CHOCOLATE:
  case ITEMID_WHITE_CHOCOLATE:
  case ITEMID_WHITE_CHOCOLATE_B:
  case ITEMID_CHOCOLATE_B:
  case ITEMID_CHOCO_LUMP:
    effectId = EF_VALLENTINE2;
    break;
  case ITEMID_HANDMADE_CHOCOLATE:
  case ITEMID_HANDMADE_CHOCOLATE_:
  case ITEMID_HANDMADE_CHOCOLATE_B:
  case ITEMID_HANDMADE_CHOCOLATE_B_:
  case ITEMID_GIRL_BUNCH_OF_FLOWER:
    effectId = EF_VALLENTINE;
    break;
  case ITEMID_CENTER_POTION:
  case ITEMID_LIGHT_CENTER_POT:
  case ITEMID_CENTER_POTION_B:
    effectId = EF_POTION_CON;
    break;
  case ITEMID_AWAKENING_POTION:
  case ITEMID_LIGHT_AWAKENING_POT:
  case ITEMID_AWAKENING_POTION_B:
    effectId = EF_POTION_;
    break;
  case ITEMID_BERSERK_POTION:
  case ITEMID_LIGHT_BERSERK_POT:
  case ITEMID_BERSERK_POTION_B:
    effectId = EF_POTION_BERSERK;
    break;
  case ITEMID_MOJJI:
  case ITEMID_SESAME_PASTRY:
  case ITEMID_HONEY_PASTRY:
  case ITEMID_RAINBOW_CAKE:
  case ITEMID_PLAIN_RICE_CAKE:
  case ITEMID_HEARTY_RICE_CAKE:
  case ITEMID_SALTY_RICE_CAKE:
  case ITEMID_LUCKY_RICE_CAKE:
  case ITEMID_NEW_YEAR_RICE_CAKE_1:
  case ITEMID_NEW_YEAR_RICE_CAKE_2:
  case ITEMID_SESAME_PASTRY_B:
  case ITEMID_HONEY_PASTRY_B:
  case ITEMID_RAINBOW_CAKE_B:
    g_soundMgr->PlayWave("_heal_effect.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_MOCHI;
    break;
  case ITEMID_INSPECTOR_CERTIFICATE:
  case ITEMID_INSPECTOR_CERTIFICATE_:
    g_soundMgr->PlayWave("effect\\mapae.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_MAPAE;
    break;
  case ITEMID_DURIAN:
    effectId = EF_POTION_BERSERK;
    static_cast<EffectActor*>(actor)->LaunchEffect(EF_GUMGANG2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ITEMID_RAMADAN:
    effectId = EF_LAMADAN;
    break;
  case ITEMID_FRUIT_OF_MASTELA:
    g_soundMgr->PlayWave("_heal_effect.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case ITEMID_HOLY_WATER:
    g_soundMgr->PlayWave("effect\\EF_Blessing.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case ITEMID_SPEED_UP_POTION:
  case ITEMID_SPEED_UP_POTION_B:
    g_soundMgr->PlayWave("effect\\fast.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_ITEMFAST;
    break;
  case ITEMID_SLOW_DOWN_POTION:
  case ITEMID_SLOW_DOWN_POTION_B:
    effectId = EF_DECAGILITY;
    break;
  case ITEMID_FIRE_CRACKER:
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_ITEMPOKJUK;
    break;
  case ITEMID_CHOCOLATE_DRINK:
  case ITEMID_CUTE_STRAWBERRY_CHOCO:
  case ITEMID_LOVELY_CHOCO_TART:
  case ITEMID_CHOCOLATE_DRINK_B:
  case ITEMID_CACAO99:
    effectId = EF_05VAL;
    break;
  case ITEMID_GIFTBOX_CHINA:
    g_soundMgr->PlayWave("effect\\ro2effect.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_RO2YEAR;
    break;
  case ITEMID_GIGGLING_BOX:
  case ITEMID_HALLOWEEN_G_BOX:
    g_soundMgr->PlayWave("wraith_die.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case ITEMID_BOX_OF_THUNDER:
    effectId = EF_ITEM_THUNDER;
    break;
  case ITEMID_GLOOMY_BOX:
    effectId = EF_ITEM_CLOUD;
    break;
  case ITEMID_BOX_OF_GRUDGE:
    effectId = EF_ITEM_CURSE;
    break;
  case ITEMID_SLEEPY_BOX:
    effectId = EF_ITEM_ZZZ;
    break;
  case ITEMID_BOX_OF_STORM:
    effectId = EF_ITEM_RAIN;
    break;
  case ITEMID_PAINTING_BOX:
    g_soundMgr->PlayWave("ork_warrior_breath.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case ITEMID_BOX_OF_SUNLIGHT:
    effectId = EF_ITEM_LIGHT;
    break;
  case ITEMID_RESIST_FIRE:
    g_soundMgr->PlayWave("evil_cloud_hermit_attack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_FIREHIT2;
    break;
  case ITEMID_RESIST_WATER:
    g_soundMgr->PlayWave("evil_cloud_hermit_attack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_COLDHIT;
    break;
  case ITEMID_RESIST_EARTH:
    g_soundMgr->PlayWave("evil_cloud_hermit_attack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_EARTHHIT;
    break;
  case ITEMID_RESIST_WIND:
    g_soundMgr->PlayWave("evil_cloud_hermit_attack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_WINDHIT;
    break;
  case ITEMID_LUCKY_POTION:
    effectId = EF_HAPGYEOK;
    break;
  case ITEMID_STR_DISH10_M:
    effectId = EF_FOOD01;
    break;
  case ITEMID_AGI_DISH10_M:
    effectId = EF_FOOD04;
    break;
  case ITEMID_INT_DISH10_M:
    effectId = EF_FOOD02;
    break;
  case ITEMID_DEX_DISH10_M:
    effectId = EF_FOOD05;
    break;
  case ITEMID_LUK_DISH10_M:
    effectId = EF_FOOD06;
    break;
  case ITEMID_VIT_DISH10_M:
    effectId = EF_FOOD03;
    break;
  case ITEMID_ASSUMPTIO_5_SCROLL:
    static_cast<EffectActor*>(actor)->LaunchEffect(EF_ASSUMPTIO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    static_cast<EffectActor*>(actor)->LaunchEffect(EF_ASSUMPTIO2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ITEMID_SPRAY_OF_FLOWERS:
  case ITEMID_LARGE_SPRAY_OF_FLOWERS:
    effectId = EF_FLOWERLEAF;
    break;
  case ITEMID_GODDESS_BLESS:
    effectId = EF_ANGEL2;
    break;
  case ITEMID_ANGEL_BLESS:
    effectId = EF_ITEM316;
    break;
  case ITEMID_POWDER_SNOW:
    g_soundMgr->PlayWave("effect\\storm.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_ITEM317;
    break;
  case ITEMID_LITTLE_HEART:
    effectId = EF_ITEM318;
    break;
  case ITEMID_J_FIRECRACKER:
    g_soundMgr->PlayWave("effect\\pokjuk_jap.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_POK_JAP;
    break;
  case ITEMID_EGG:
  case ITEMID_MANUK_S_OPPORTUNITY:
  case ITEMID_PINGUICULA_S_FRUIT_JAM:
    effectId = EF_POTION7;
    break;
  case ITEMID_J_ASPERSIO_5_SCROLL:
    effectId = EF_ASPERSIO;
    break;
  case ITEMID_RWC_CELE_FIRE:
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_2011RWC;
    break;
  case ITEMID_RWC_CELE_FIRE2:
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_2011RWC2;
    break;
  case ITEMID_NO100_FIRECRACKER:
    g_soundMgr->PlayWave("effect\\itempokjuk.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effectId = EF_NO100_FIRECRACKER;
    break;
  case ITEMID_FIRE_CRACKER_LOVE:
    effectId = EF_POK_LOVE;
    break;
  case ITEMID_FIRE_CRACKER_WDAY:
    effectId = EF_POK_WHITE;
    break;
  case ITEMID_FIRE_CRACKER_VDAY:
    effectId = EF_POK_VALEN;
    break;
  case ITEMID_FIRE_CRACKER_BDAY:
    effectId = EF_POK_BIRTH;
    break;
  case ITEMID_FIRE_CRACKER_XMAS:
    effectId = EF_POK_CHRISTMAS;
    break;
  case ITEMID_BATH_FOAM_A:
  case ITEMID_BATH_FOAM_B:
  case ITEMID_BATH_FOAM_C:
    effectId = EF_NEW_BATHFOAM;
    secondEffectId = EF_NEW_BATHFOAM_BOTTOM;
    break;
  case ITEMID_AROMA_OIL:
    effectId = EF_NEW_AROMAOIL;
    secondEffectId = EF_NEW_AROMAOIL_BOTTOM;
    break;
  case ITEMID_NEW_YEAR_FIRE_C_TW:
    effectId = EF_UNK_2434;
    break;
  }

  if ((itemId >= ITEMID_STR_DISH01 && itemId <= ITEMID_STR_DISH05) || (itemId >= ITEMID_STR_DISH06 && itemId <= ITEMID_STR_DISH10) || itemId == ITEMID_STR_DISH10_) {
    effectId = EF_FOOD01;
  } else if ((itemId >= ITEMID_INT_DISH01 && itemId <= ITEMID_INT_DISH05) || (itemId >= ITEMID_INT_DISH06 && itemId <= ITEMID_INT_DISH10) || itemId == ITEMID_INT_DISH10_) {
    effectId = EF_FOOD02;
  } else if ((itemId >= ITEMID_VIT_DISH01 && itemId <= ITEMID_VIT_DISH05) || (itemId >= ITEMID_VIT_DISH06 && itemId <= ITEMID_VIT_DISH10) || itemId == ITEMID_VIT_DISH10_) {
    effectId = EF_FOOD03;
  } else if ((itemId >= ITEMID_AGI_DISH01 && itemId <= ITEMID_AGI_DISH05) || (itemId >= ITEMID_AGI_DISH06 && itemId <= ITEMID_AGI_DISH10) || itemId == ITEMID_AGI_DISH10_) {
    effectId = EF_FOOD04;
  } else if ((itemId >= ITEMID_DEX_DISH01 && itemId <= ITEMID_DEX_DISH05) || (itemId >= ITEMID_DEX_DISH06 && itemId <= ITEMID_DEX_DISH10) || itemId == ITEMID_DEX_DISH10_) {
    effectId = EF_FOOD05;
  } else if ((itemId >= ITEMID_LUK_DISH01 && itemId <= ITEMID_LUK_DISH05) || (itemId >= ITEMID_LUK_DISH06 && itemId <= ITEMID_LUK_DISH10) || itemId == ITEMID_LUK_DISH10_) {
    effectId = EF_FOOD06;
  }

  if (effectId > 0) {
    while (static_cast<EffectActor*>(actor)->HasId(effectId)) {
      actor->SendMsg(nullptr, AM_DELETE_EFFECT, effectId, 0, 0, 0, 0, 0);
    }
    if (g_effectMgr->HasAllocator(effectId)) {
      g_effectMgr->Spawn(actor->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    } else {
      static_cast<EffectActor*>(actor)->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
  }

  if (secondEffectId > 0) {
    while (static_cast<EffectActor*>(actor)->HasId(secondEffectId)) {
      actor->SendMsg(nullptr, AM_DELETE_EFFECT, secondEffectId, 0, 0, 0, 0, 0);
    }
    if (g_effectMgr->HasAllocator(secondEffectId)) {
      g_effectMgr->Spawn(actor->render.accountId, secondEffectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    } else {
      static_cast<EffectActor*>(actor)->LaunchEffect(secondEffectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
  }
}

#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/SignBoard/SignBoard.h"
#include "Contents/Sound/SoundMaker.h"
#include "Contents/Movement/TerrainPathSearch.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Network/Packets/GameTickPacket.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/CashShop/UIMileageWnd.h"
#include "UI/Window/UIWindowFactory.h"
#include <list>
#include <windows.h>

// GLOBAL: gl_24776
int g_visibleMinX;

// GLOBAL: gl_24777
int g_visibleMinY;

// GLOBAL: gl_24778
int g_visibleMaxX;

// GLOBAL: gl_24779
int g_visibleMaxY;

// GLOBAL: gl_25330
std::uint32_t g_gameTickInterval = 12000;

// GLOBAL: gl_25332
int g_window315Enabled = 1;

// OFFSET: 0x00CD5D10
// FUNCTION: fn_49018
void CGameMode::InitNameBalloonPosFromReg() {
  char subKey[512];
  std::strcpy(subKey, g_subKey);
  std::strcat(subKey, "\\NameBaloon");
  std::strcat(subKey, "\\");
  std::strcat(subKey, g_session.m_serverName.c_str());
  HKEY key;
  if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, subKey, 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
    RegCloseKey(key);
    HKEY valueKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, subKey, 0, KEY_ALL_ACCESS, &valueKey) == ERROR_SUCCESS) {
      DWORD position = 0;
      DWORD type = REG_DWORD;
      DWORD size = sizeof(position);
      RegQueryValueExA(valueKey, "POS", nullptr, &type, reinterpret_cast<BYTE*>(&position), &size);
      g_serviceOptions.Set(TT_NAME_ABOVE_HEAD_ON_OFF, position == 1);
      RegCloseKey(valueKey);
    }
  }
}

// OFFSET: 0x00CED920
// FUNCTION: fn_49019
void CGameMode::SaveNameBalloonPosToReg() {
  char subKey[512];
  std::strcpy(subKey, g_subKey);
  std::strcat(subKey, "\\NameBaloon");
  std::strcat(subKey, "\\");
  std::strcat(subKey, g_session.m_serverName.c_str());
  HKEY key;
  DWORD disposition = 0;
  if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, subKey, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
    DWORD value = g_serviceOptions.Get(TT_NAME_ABOVE_HEAD_ON_OFF) != 0;
    RegSetValueExA(key, "POS", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value), sizeof(value));
    RegCloseKey(key);
  }
}

// OFFSET: 0x00CEDA60
// FUNCTION: fn_52062
void SaveApplicationDirectory() {
  char subKey[512];
  std::strcpy(subKey, g_subKey);
  std::strcat(subKey, "\\");
  HKEY key;
  DWORD disposition = 0;
  if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, subKey, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
    RegSetValueExA(key, "RAGPATH", 0, REG_SZ, reinterpret_cast<const BYTE*>(g_applicationDirectory), std::strlen(g_applicationDirectory));
    RegCloseKey(key);
  }
}

// OFFSET: 0x00CD5E90
// FUNCTION: fn_21288
void CGameMode::InitializeState() {
  this->ClearTooltip();
  this->nameCard.Clear();
  this->actorPosList.clear();
  this->pickupReqItemNaidList.clear();
  this->actorMenuIds.clear();
  this->partyPosList.clear();
  this->compassPosList.clear();
  this->m_skillUnitIds.clear();
  this->spriteMirrorActorIds.clear();
  this->minimapMarkers.clear();
  if (g_windowMgr.miniMapWnd) {
    g_windowMgr.miniMapWnd->SendMsg(nullptr, UM_MINIMAP_CLEAR_QUEST_MARKS, 0, 0, 0, 0);
  }

  g_snapMgr.Clear();
  g_windowMgr.ClearMapWindows();
  this->broadcastBalloon = nullptr;
  this->noticeBalloon = nullptr;
  g_windowMgr.SetBackgroundSurface(nullptr);
  g_windowMgr.EnsureWindow(WID_BASICINFOWND);
  g_windowMgr.ShowWindowsWithId(WID_WHISPERWND, 1);
  g_windowMgr.EnsureWindow(WID_QUESTDISPLAY);
  const char* worldName = reinterpret_cast<const char*>(g_modeMgr.GetGameMode()->SendMsg(MM_QUERYRSWNAME, 0, 0, 0, 0));
  if (std::strcmp(worldName, "new_event.rsw") != 0) {
    g_windowMgr.EnsureWindow(WID_NCASH_CALLWND);
  }

  if (g_session.memorialWindowOpen) {
    g_windowMgr.EnsureWindow(WID_MEMORIALDUNWND);
  }

  if (!g_replayAnimationScaling && g_serviceOptions.Get(TT_QUICK_SLOT_ON_OFF)) {
    g_windowMgr.EnsureWindow(WID_QUIKSLOTWND);
  }

  if (g_session.m_partyBooking.seekWindowOpen) {
    g_windowMgr.EnsureWindow(WID_SEEKPARTYWND);
  }

  if (g_session.m_searchStoreInfoCreated) {
    g_windowMgr.EnsureWindow(WID_SEARCH_STORE_INFO);
  }

  if (g_session.showCameraInfo) {
    g_windowMgr.EnsureWindow(WID_VIEWCAMERAINFOWND);
  }

  this->running = 1;
  g_visibleMinX = 0;
  g_visibleMaxX = 0;
  g_visibleMinY = 0;
  g_visibleMaxY = 0;
  ActorPickBounds bounds;
  bounds.left = 0;
  bounds.top = 0;
  bounds.right = g_renderer->viewport.width;
  bounds.bottom = g_renderer->viewport.height;
  g_actorPickNode.MakeQuardTree(1, bounds);
  g_pathFinder.SetAttr(this->scene->terrain);
  g_navigationManager.UpdateGround();
  g_overrideColor = 0;

  this->fadeInRequested = 1;
  this->cursorOffsetX = 0.0f;
  this->cursorOffsetY = 0.0f;
  this->leftBtnClickTick = 0;
  this->oldMouseX = g_mouse.x;
  this->oldMouseY = g_mouse.y;
  this->rBtnClickX = g_mouse.x;
  this->rBtnClickY = g_mouse.y;
  this->noMove = 0;
  this->isOnQuest = 0;
  this->isPlayerDead = 0;
  this->nameBalloon = nullptr;
  this->itemNameBalloon = nullptr;
  this->skillBalloon = nullptr;
  this->skillHintBalloon = nullptr;
  this->isSkillBalloonPlaced = 0;
  this->playerGaugeWindow = nullptr;
  this->statusIconTooltip = nullptr;
  this->hoveredStatusIconId = -1;
  this->balloonActorId = 0;
  this->nameBalloonWidth = 0;
  this->nameBalloonHeight = 0;
  this->isNameBalloonPlaced = 1;
  this->isItemNameBalloonPlaced = 1;
  this->waitingUseItemAck = 0;
  this->waitingItemThrowAck = 0;
  this->waitingReqStatusAck = 0;
  this->ClearDrag();
  this->lastNaid = 0;
  this->menuTargetAid = 0;
  this->lastPcGid = 0;
  this->lastMonGid = 0;
  this->lastLockOnMonGid = 0;
  this->isAutoMoveClickOn = 1;
  this->isWaitingEnterRoom = 0;
  this->isWaitingAddExchangeItem = 0;
  this->waitingWearEquipAck = timeGetTime() - 2000;
  this->waitingTakeoffEquipAck = timeGetTime() - 2000;
  this->isReqUpgradeSkillLevel = 0;
  this->exchangeItemCnt = 0;
  this->isWaitingCancelExchangeItem = 0;
  this->sameChatRepeatCount = 0;
  this->serverTimeSyncCount = 0;
  this->lastChat = "";
  this->skillUseType = SUT_NOSKILL;
  this->skillId = SKILLID_NONE;
  g_pickInvert = 0;
  this->cardItemIndex = 0;
  this->miniMapIllustration.id = ILLUSTRATION_CLEAR;
  this->shownSkillId = -1;

  this->InitNameBalloonPosFromReg();
  g_mouse.Reset();
  this->syncAcknowledged = 1;
  this->isEmotionRequested = 0;
  this->syncRequestTick = timeGetTime();
  this->emotionRequestTick = timeGetTime();
  this->noMoveStartTick = timeGetTime();
  this->windowInvalidateTick = timeGetTime();
  this->broadcastBalloon = nullptr;
  this->chatRoomRequestTick = timeGetTime();
  this->merchantShopRequestTick = timeGetTime();
  this->inventoryChanged = 1;
  std::memset(this->pendingStatPoints, 0, sizeof(this->pendingStatPoints));
  this->mouseRollCount = 0;
  this->mouseRollMax = 0;
  g_soundMgr->SetListenerYaw(this->camera->camera.desiredYaw);
  this->SendMsg(MM_TOGGLE_PLAYERGAGE, 0, 0, 0, 0);
  if (g_isStopByLogin) {
    g_isStopByLogin = 0;
    g_guildInfo.Init();
    if (g_serviceType == ServiceKorea) {
      g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_EX_HELP, 0, 0, 0);
      this->SendMsg(MM_BILLING_INFO, 0, 0, 0, 0);
    }
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_LIST_COMMAND)), 0xFFE6E6, 0, 0, 0);
    inet_ntoa(*reinterpret_cast<const in_addr*>(&g_session.m_lastLoginIp));
    if (!g_accountLinkedUserDataMgr->m_loaded) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ACCOUNTLINKEDUSERDATA_LOAD_FAIL)), 255, 0, 0, 0);
    }
  }

  g_session.ResetStatBonuses();
  g_session.UpdateRandomStats();
  g_session.ClearCartItems();
  g_session.ClearTradeItems();
  g_session.ClearMerchantPurchaseSavedItems();
  g_session.ClearMerchantPurchaseItems();
  g_session.ClearMerchantMyShopItems();
  // GLOBAL: gl_25334
  static int s_window315Checked;
  if (!g_replayAnimationScaling && !s_window315Checked) {
    s_window315Checked = 1;
    if (g_window315Enabled) {
      g_windowMgr.EnsureWindow(WID_TIPBOXWND);
    }
  }

  this->SendActorInit();

  this->SendSyncRequest(true);
  g_weatherEffect.ResetEffect();
  g_weatherEffect.ApplyMapWeather(this->mapName);
  if (std::strcmp("xmas_fild01.rsw", this->mapName) == 0 || std::strcmp("xmas.rsw", this->mapName) == 0) {
    if (g_serviceOptions.Get(TT_EFFECT_ON_OFF)) {
      g_weatherEffect.Snow();
    } else {
      g_weatherEffect.ExtendEffect();
    }
  }

  GetMapSkyMgr()->Apply(this->mapName);
  if ((g_serviceType == ServiceMalaysia || g_serviceType == ServiceSingapore) && std::strcmp("comodo.rsw", this->mapName) == 0 && g_serviceOptions.Get(TT_EFFECT_ON_OFF)) {
    g_weatherEffect.Fireworks();
  }

  g_session.m_homunAid = INVALID_AID;
  g_session.homunAlive = 0;
  g_session.ClearHomunStatus();
  g_session.m_mercenaryAid = INVALID_AID;
  g_session.mercenaryAlive = 0;
  g_session.ResetMercenaryStats();
  g_windowMgr.FocusWindow01C8Edit();
  g_windowMgr.replayControlWnd = nullptr;
  const int replayState = Replay::Instance().state;
  if (g_replayAnimationScaling) {
    g_windowMgr.EnsureWindow(WID_REPLAYCONTROLWND);
    if (replayState == REPLAY_STATE_PLAYING_MAP_CHANGE) {
      g_windowMgr.replayControlWnd->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
  }

  if (replayState == REPLAY_STATE_RECORDING_MAP_CHANGE) {
    Replay::Instance().SetState(REPLAY_STATE_RECORDING);
    g_windowMgr.EnsureWindow(WID_REPLAYRECCONTROLWND);
    g_windowMgr.replayRecordControlWnd->Move(Replay::Instance().cipherState.recordingState, Replay::Instance().cipherState.playbackState);
    g_windowMgr.replayRecordControlWnd->SendMsg(nullptr, UM_REPLAY_FRAMED_DATA, 0, 0, 0, 0);
  } else if (replayState == REPLAY_STATE_PLAYING_MAP_CHANGE) {
    Replay::Instance().SetState(REPLAY_STATE_PLAYING);
  }

  g_navigationManager.ResumeRoute();
  if (g_session.m_mileageWndActive) {
    UIWindow* mileage = g_windowMgr.EnsureWindow(WID_MILEAGEWND);
    if (mileage) {
      mileage->SendMsg(nullptr, UM_SETINFO, g_session.m_mileageWndActive, g_session.m_mileageWndPoint, g_session.m_mileageWndElapsed, g_session.m_mileageWndBonus);
    }
  }

  this->achievementBalloon = nullptr;
  this->achievementBalloonTick = 0;
  s_signBoardMgr->Initialize();
  int& localMapMove = g_session.m_localMapMove;
  if (localMapMove == 1) {
    localMapMove = 0;
  }
  g_statusRefreshSuppressed = 0;

  g_guildInfo.ClearAgitIds();
  this->menuTargetName = "";
}

// OFFSET: 0x00CE46B0
// FUNCTION: fn_21337
void CGameMode::ProcessRightButtonDrag() {
  switch (g_mouse.buttons[1]) {
  case MOUSE_BUTTON_PRESSED: {
    if (g_windowMgr.menuWnd) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }

    this->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    this->SendMsg(MM_CANCEL_USE_SKILL, 0, 0, 0, 0);
    this->rBtnClickX = g_mouse.x;
    this->rBtnClickY = g_mouse.y;
    if (!g_serviceOptions.Get(TT_QUICKSPELL_ON_OFF)) {
      return;
    }

    UIShortCutWnd* shortcuts = g_windowMgr.shortCutWnd;
    if (!shortcuts) {
      return;
    }

    AutomaticSkills* automatic = &g_session.m_automaticSkills;
    if (shortcuts->m_slots[8]->enabled && automatic->Contains(static_cast<std::uint16_t>(shortcuts->m_slots[8]->itemId))) {
      const int option = automatic->CancelOption(static_cast<std::uint16_t>(shortcuts->m_slots[8]->itemId));
      g_session.SetOption(option, 1);
    } else {
      automatic->DisableAll();
    }

    shortcuts->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 0, 0, 0);
    return;
  }
  case MOUSE_BUTTON_HELD:
    if (!HIBYTE(GetAsyncKeyState(VK_MENU)) && !HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
      this->SetCursorAction(CURSOR_ACTION_ROTATE_CAMERA);
      if (this->hasViewParameters) {
        float yaw = static_cast<float>(g_mouse.x) + this->camera->camera.desiredYaw - static_cast<float>(this->oldMouseX);
        const float low = static_cast<float>(this->viewParameters[3]);
        const float high = static_cast<float>(this->viewParameters[4]);
        if (yaw < low) {
          yaw = low;
        }
        if (yaw > high) {
          yaw = high;
        }
        this->camera->camera.desiredYaw = yaw;
      } else if (this->canRotateView == 0 && g_session.IsAdminSubMode(ADMIN_SUBMODE_ROTATE_VIEW) == 0) {
        float yaw = static_cast<float>(g_mouse.x) + this->camera->camera.desiredYaw - static_cast<float>(this->oldMouseX);
        const float low = this->fixedLongitude - 20.0f;
        const float high = this->fixedLongitude + 20.0f;
        if (yaw < low) {
          yaw = low;
        }
        if (yaw > high) {
          yaw = high;
        }
        this->camera->camera.desiredYaw = yaw;
      } else {
        this->camera->AddYaw(static_cast<float>(g_mouse.x - this->oldMouseX));
      }

      g_soundMgr->SetListenerYaw(this->camera->camera.desiredYaw);
    }

    if (!HIBYTE(GetAsyncKeyState(VK_MENU)) && HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
      const int delta = (g_mouse.y - this->oldMouseY) / 2;
      float range = g_projectionDepthOffset;
      if (this->canRotateView) {
        range = 20.0f;
      }
      g_cameraPitch = this->camera->camera.desiredPitch - static_cast<float>(delta);
      if (this->hasViewParameters) {
        if (g_cameraPitch < static_cast<float>(this->viewParameters[7])) {
          g_cameraPitch = static_cast<float>(this->viewParameters[7]);
        }
        if (g_cameraPitch > static_cast<float>(this->viewParameters[6])) {
          g_cameraPitch = static_cast<float>(this->viewParameters[6]);
        }
      } else {
        if (g_cameraPitch < -45.0f - range) {
          g_cameraPitch = -45.0f - range;
        }

        float limit;
        if (HIBYTE(GetAsyncKeyState(VK_CONTROL)) && this->camera->camera.desiredDistance <= g_serviceOptionJitterScale) {
          limit = range - 45.0f;
        } else {
          limit = range - 70.0f;
        }
        if (g_cameraPitch > limit) {
          g_cameraPitch = limit;
        }
      }

      this->camera->camera.desiredPitch = g_cameraPitch;
    }

    if (HIBYTE(GetAsyncKeyState(VK_CONTROL))) {
      g_cameraDistance = this->camera->camera.desiredDistance - static_cast<float>((g_mouse.y - this->oldMouseY) / 2);
      float maxDistance = g_cameraBaseDistance;
      if (this->canRotateView) {
        maxDistance = g_serviceOptionJitterScale;
      }
      if (this->hasViewParameters) {
        if (g_cameraDistance < static_cast<float>(this->viewParameters[0])) {
          g_cameraDistance = static_cast<float>(this->viewParameters[0]);
        }
        maxDistance = static_cast<float>(this->viewParameters[1] + this->viewParameters[0]);
        if (g_cameraDistance > maxDistance) {
          g_cameraDistance = maxDistance;
        }
      } else if (g_session.IsAdminSubMode(ADMIN_SUBMODE_UNRESTRICTED_ZOOM) == 0) {
        if (g_cameraDistance < g_cameraMinDistance) {
          g_cameraDistance = g_cameraMinDistance;
        }
        if (g_cameraDistance > maxDistance) {
          g_cameraDistance = maxDistance;
        }
      }

      this->camera->camera.desiredDistance = g_cameraDistance;
    }
    return;
  case MOUSE_BUTTON_DOUBLE_CLICKED:
    if (this->hasViewParameters) {
      return;
    }

    if (HIBYTE(GetAsyncKeyState(VK_CONTROL))) {
      this->camera->camera.desiredDistance = g_cameraBaseDistance;
    }
    if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
      this->camera->camera.desiredPitch = -50.0f;
    }
    if (!g_serviceOptions.Get(TT_QUICKSPELL_ON_OFF) && this->canRotateView && !HIBYTE(GetAsyncKeyState(VK_SHIFT)) && !HIBYTE(GetAsyncKeyState(VK_CONTROL))) {
      this->camera->camera.desiredYaw = 0.0f;
    }
    return;
  }
}

// OFFSET: 0x00CE7CE0
// FUNCTION: fn_21339
void CGameMode::ProcessMouseWheel(int requireControl) {
  if (!this->ConsumeWheelDelay(15)) {
    return;
  }

  if (g_mouse.wheel == 0 || this->skillUseType != SUT_NOSKILL) {
    return;
  }

  CSkillInfo wheelSkill = g_session.m_skillBundle.Lookup(0x27F);
  if (wheelSkill.level > 0) {
    const int count = this->mouseRollCount;
    if (count > this->mouseRollMax) {
      this->mouseRollMax = count;
    }
    this->mouseRollCount = count + 4;
  }

  if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
    const float step = g_mouse.wheel > 0 ? -5.0f : 5.0f;
    float range = g_projectionDepthOffset;
    if (this->canRotateView) {
      range = 20.0f;
    }
    g_cameraPitch = this->camera->camera.desiredPitch - step;
    if (this->hasViewParameters) {
      if (g_cameraPitch < static_cast<float>(this->viewParameters[7])) {
        g_cameraPitch = static_cast<float>(this->viewParameters[7]);
      }
      if (g_cameraPitch > static_cast<float>(this->viewParameters[6])) {
        g_cameraPitch = static_cast<float>(this->viewParameters[6]);
      }
    } else {
      if (g_cameraPitch < -45.0f - range) {
        g_cameraPitch = -45.0f - range;
      }

      float limit;
      if (HIBYTE(GetAsyncKeyState(VK_CONTROL)) && this->camera->camera.desiredDistance <= g_serviceOptionJitterScale) {
        limit = range - 45.0f;
      } else {
        limit = range - 70.0f;
      }
      if (g_cameraPitch > limit) {
        g_cameraPitch = limit;
      }
    }

    this->camera->camera.desiredPitch = g_cameraPitch;
    return;
  }

  if (requireControl != MOUSE_INPUT_UNHANDLED && !HIBYTE(GetAsyncKeyState(VK_CONTROL))) {
    return;
  }

  if (g_serviceOptions.Get(TT_QUICKSPELL2_ON_OFF)) {
    UIShortCutWnd* shortcuts = g_windowMgr.shortCutWnd;
    g_session.m_mapTransitionFlag = 1;
    AutomaticSkills* automatic = &g_session.m_automaticSkills;
    if (g_mouse.wheel > 0) {
      if (!shortcuts) {
        return;
      }

      auto isEnabled = [&]() { return shortcuts->m_slots[7]->enabled; };
      if (isEnabled() && automatic->Contains(shortcuts->m_slots[7]->itemId)) {
        const int option = automatic->CancelOption(shortcuts->m_slots[7]->itemId);
        g_session.SetOption(option, 1);
      } else {
        automatic->DisableAll();
      }

      shortcuts->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 0, 0, 0);
    } else {
      if (!shortcuts) {
        return;
      }

      auto isEnabled = [&]() { return shortcuts->m_slots[6]->enabled; };
      if (isEnabled() && automatic->Contains(shortcuts->m_slots[6]->itemId)) {
        const int option = automatic->CancelOption(shortcuts->m_slots[6]->itemId);
        g_session.SetOption(option, 1);
      } else {
        automatic->DisableAll();
      }

      shortcuts->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 0, 0, 0);
    }
    return;
  }

  const float step = g_mouse.wheel > 0 ? -24.3f : 24.3f;
  g_cameraDistance = this->camera->camera.desiredDistance - step;
  float maxDistance = g_cameraBaseDistance;
  if (this->canRotateView) {
    maxDistance = g_serviceOptionJitterScale;
  }
  CSkillInfo zoomSkill = g_session.m_skillBundle.Lookup(0x1B9);
  if (this->hasViewParameters) {
    if (g_cameraDistance < static_cast<float>(this->viewParameters[0])) {
      g_cameraDistance = static_cast<float>(this->viewParameters[0]);
    }
    maxDistance = static_cast<float>(this->viewParameters[1] + this->viewParameters[0]);
    if (g_cameraDistance > maxDistance) {
      g_cameraDistance = maxDistance;
    }
  } else {
    bool extendedZoom = false;
    if (zoomSkill.level <= 0 && this->scene->player->render.state == ST_SIT && !this->scene->player->HasId(EF_BLIND)) {
      switch (g_session.m_job) {
      case JT_STAR:
      case JT_STAR_B:
      case JT_STAR_EMPEROR:
      case JT_STAR_EMPEROR_B:
      case JT_SKY_EMPEROR:
        extendedZoom = true;
        break;
      }
    }

    if (extendedZoom) {
      if (g_cameraDistance < g_cameraMinDistance) {
        g_cameraDistance = g_cameraMinDistance;
      }
      if (g_cameraDistance > maxDistance * 3.0f) {
        g_cameraDistance = maxDistance * 3.0f;
      }
      if (g_cameraDistance > maxDistance && this->camera->camera.desiredPitch > -50.0f) {
        this->camera->camera.desiredPitch = -50.0f;
      }
    } else {
      if (g_cameraDistance < g_cameraMinDistance) {
        g_cameraDistance = g_cameraMinDistance;
      }
      if (g_cameraDistance > maxDistance) {
        g_cameraDistance = maxDistance;
      }
    }
  }

  this->camera->camera.desiredDistance = g_cameraDistance;
}

#pragma pack(push, 1)
struct ContactNpcPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
  /* 0006 */ unsigned char type;
};
#pragma pack(pop)

struct CashItemSchedulePacket {
  /* 0000 */ std::int16_t packetType;
};

static_assert(sizeof(CashItemSchedulePacket) == 2);

// OFFSET: 0x00CEBE20
// FUNCTION: fn_51505
unsigned CGameMode::ReadReplayQuestState(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return 0xFFFFFFFFu;
  }

  ReplayTaggedRecordHeader header;
  header.Clear();
  header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_QUEST_STATE_BEGIN != header.id) {
    return 0xFFFFFFFFu;
  }

  while (data.size() > offset) {
    header.Clear();
    header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(&*(data.begin() + offset));
    offset += 6;

    switch (header.id) {
    case REPLAY_CHUNK_QUEST_STATE_END:
      return offset;
    case REPLAY_CHUNK_QUEST_STATE_IS_ON_QUEST:
      std::memcpy(&this->isOnQuest, &*(data.begin() + offset), header.bytes);
      offset += header.bytes;
      break;
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// INLINED
static std::string MapFileName(const char* name) {
  return std::string(name);
}

// OFFSET: 0x00CD6CC0
// FUNCTION: fn_49021
void CGameMode::StartSchedules() {
  std::uint64_t now = _Xtime_get_ticks();
  g_timeScheduler->AddSchedule(new CCheckGDISchedule(now, 60000, SCHEDULE_RANDOM_INTERVAL));
  CPingLiveSchedule* ping = new CPingLiveSchedule(now, 5000);
  g_session.m_pingLiveSchedule = ping->serial;
  g_timeScheduler->AddSchedule(ping);
}

// OFFSET: 0x00CDDA50
// FUNCTION: fn_21320
void CGameMode::Initialize(const char* name) {
  this->isInitializing = 1;
  this->recordChatCount = 0;
  this->nameCard.SetName(g_session.m_aid, g_session.DecodePlayerName());
  CPlayerNameDictionary* names = g_playerNameDictionary;
  names->Set(g_session.m_gid, g_session.DecodePlayerName());
  this->bossMonsterX = -1;
  this->bossMonsterY = -1;
  this->bossAlarmAndCopyNameFlags[0] = 0;
  this->bossAlarmAndCopyNameFlags[1] = 0;

  if (Replay::Instance().state == REPLAY_STATE_PLAYBACK_PAUSED) {
    this->ReadReplaySkillEffects(Replay::Instance().ReadSection(0x12));
  }

  g_session.ClearPairValues(1, 0, 0);
  this->scene = new CWorld();
  this->scene->gameMode = this;
  this->camera = new CView();
  this->camera->scene = this->scene;
  std::strcpy(this->mapName, name);
  std::string miniMap = "유저인터페이스\\map\\";
  miniMap.append(name, std::strlen(name));
  miniMap.resize(miniMap.size() - 4);
  miniMap.append(".bmp", 4);
  std::strcpy(reinterpret_cast<char*>(this->minimapBmpName), miniMap.c_str());
  g_renderer->ClearDepth(1);
  g_session.m_weight = 0;
  g_session.RefreshHpSpWindows();
  g_session.InvalidateWindowFrames();
  g_session.m_maxWeight = 0;
  g_session.RefreshHpSpWindows();
  g_session.InvalidateWindowFrames();
  g_windowMgr.SetBackgroundSurface(nullptr);
  g_windowMgr.ClearMapWindows();
  this->broadcastBalloon = nullptr;
  this->noticeBalloon = nullptr;
  g_windowMgr.HideChatWnd();
  g_windowMgr.ShowWindowsWithId(WID_WHISPERWND, 0);
  g_windowMgr.EnsureWindow(WID_LOADINGWND);
  g_windowMgr.SendNotice(UIM_LOADINGPERCENT, 0, 0, 0, 0, 0);
  g_windowMgr.DrawCenteredBackground();
  g_windowMgr.DrawWindows();
  if (g_renderer->Draw()) {
    g_renderer->Present(1);
  }

  this->camera->Reset();
  this->scene->InitWorld();
  this->checkGroundAlpha = 0;
  this->InitializeCamera();
  this->mousePointer = new CMousePointer();
  this->scene->objects.push_back(this->mousePointer);
  CSoundMgr* soundMgr = g_soundMgr;
  soundMgr->SetDefaultName(g_session.GetBgmFileName(MapFileName(this->mapName).c_str()));
  g_weatherEffect.enabled = g_serviceOptions.Get(TT_LIGHTMAP_ON_OFF) == 0;
  if (g_serviceOptions.Get(TT_FOG_ON_OFF)) {
    int found;
    const std::vector<std::string>* fog = g_session.GetFogParameters(this->mapName, &found);
    if (found) {
      g_depthStart = static_cast<float>(std::atof((*fog)[0].c_str()));
      g_depthEnd = static_cast<float>(std::atof((*fog)[1].c_str()));
      g_worldOverlayColor = ParseHexString((*fog)[2].c_str());
      g_fogDensity = static_cast<float>(std::atof((*fog)[3].c_str()));
      g_renderer->SetFog(1);
    } else {
      g_renderer->SetFog(0);
    }
  } else {
    g_renderer->SetFog(0);
  }

  Replay::Instance().ResetPlayback();
  g_session.RestoreSelectionItems();
  g_session.ClearItemQuantities();
  this->InitializeState();
  ShowCurrentMapName();
  ResetTimer();
  this->forcedAttack = 0;
  this->countdownStartTick = 0;
  this->chatLogLines = 0;
  this->strikeCount = 0;
  this->periodicTicks.resize(6);
  if (g_session.m_autoSaveChat && g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED)) {
    char message[256];
    std::sprintf(message, "Now Auto chat Save System is ENABLED.");
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, 0, 0, 0);
  }

  if (g_replayAnimationScaling == 0) {
    this->StartSchedules();
  }

  if (g_session.AreInventoryCategoriesEmpty()) {
    if (g_session.m_launchPassCommandLine) {
      this->SendMsg(MM_STOVE_AUTHENTICATION, STOVE_OPERATION_UNKNOWN_1, 0, 0, 0);
      g_stoveMgr->FetchAllProducts();
    } else {
      CashItemSchedulePacket packet;
      packet.packetType = ID_CZ_REQ_SCHEDULER_CASHITEM;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
    }
  }

  if (Replay::Instance().state == REPLAY_STATE_PLAYBACK_PAUSED) {
    Replay::Instance().speed = 1.0f;
    g_session.ReadReplayQuests(Replay::Instance().ReadSection(6));
    g_session.ReadReplayStats(Replay::Instance().ReadSection(4));
    g_session.ReadReplayItems(Replay::Instance().ReadSection(8));
    g_session.ReadReplayCompanions(Replay::Instance().ReadSection(9));
    g_session.ReadReplayMessenger(Replay::Instance().ReadSection(7));
    g_session.ReadReplayExtra(Replay::Instance().ReadSection(10));
    g_session.ReadReplayReserved(Replay::Instance().ReadSection(11));
    g_session.ReadReplayEntryQueue(Replay::Instance().ReadSection(12));
    g_session.ReadReplayShortcuts(Replay::Instance().ReadSection(13));
    g_session.ReadReplayShops(Replay::Instance().ReadSection(14));
    this->ReadReplayGuildInfo(Replay::Instance().ReadSection(0x16));
    this->ReadReplayActors(Replay::Instance().ReadSection(0xF));
    this->ReadReplayGroundItems(Replay::Instance().ReadSection(0x10));
    this->ReadReplayGroundSkills(Replay::Instance().ReadSection(0x11));
    this->ReadReplayQuestState(Replay::Instance().ReadSection(0x17));
    g_navigationManager.LoadReplayState(Replay::Instance().ReadSection(0x18));
    g_windowMgr.LoadReplaySettings(Replay::Instance().ReadSection(0x14));
    g_windowMgr.LoadReplayWindows(Replay::Instance().ReadSection(0x13));
    g_windowMgr.LoadReplayReserved(Replay::Instance().ReadSection(0x15));
    Replay::Instance().Rewind();
    this->replayPauseTick = 0;
    g_windowMgr.ShowWindowById(WID_CHATWND, Replay::Instance().header.options.recordRestricted);
  }

  if (g_screenShakeMode == SCREEN_SHAKE_ILLUSION) {
    if (g_screenShakeDuration <= 10000 && g_screenShakeDuration != 0) {
      this->scene->player->SendMsg(nullptr, AM_STATUS_CHANGE, EFST_ILLUSION, 1, 0, 0, 0, 0);
    } else {
      this->scene->player->SendMsg(nullptr, AM_STATUS_CHANGE, EFST_ILLUSION, 0, 0, 0, 0, 0);
    }
  }

  if (g_session.GetOption(SESSION_OPTION_MERCHANT_SHOP_NOTICE) > 0) {
    g_session.SetOption(SESSION_OPTION_MERCHANT_SHOP_NOTICE, 0);
    char message[256];
    std::memset(message, 0, sizeof(message));
    StringFormat(message, sizeof(message), static_cast<std::size_t>(-1), LookupMessage(MSI_SYSTEM_MSG_MERCHANTSHOP), g_serviceOptions.Get(TT_SHOW_MERCHANT_SHOP_ON_OFF) ? "ON" : "OFF");
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFF, 0, 0, 0);
  }

  if (g_equipmentPropertiesMgr == nullptr) {
    g_equipmentPropertiesMgr = new (std::nothrow) EquipmentProperties::CEquipmentPropertiesMgr;
  }
  g_equipmentPropertiesMgr->RefreshShop();
  if (g_session.GetOption(SESSION_OPTION_WHISPER_BLOCK_SYNC) == 1) {
    const std::set<std::string>& names = g_whisperBlockMgr->Names();
    std::for_each(names.begin(), names.end(), [this](std::string name) { this->ExecuteTalkType(TT_REQ_WHISPER_PC_EX, &name); });
    g_session.SetOption(SESSION_OPTION_WHISPER_BLOCK_SYNC, 0);
  }

  g_session.SetOption(SESSION_OPTION_ZONE_SERVER_CHANGE, 0);
  this->isInitializing = 0;
}

// OFFSET: 0x00D07250
// FUNCTION: fn_21581
void CGameMode::ReceiveSkillUpdate(
  std::uint16_t id, std::int16_t level, std::int16_t spCost, unsigned char upgradable, std::int16_t range, int type, std::int16_t learnedLevel
) {
  this->isReqUpgradeSkillLevel = 0;

  CSkillInfo skill = g_session.LookupSkill(id);
  skill.level = level;
  skill.spCost = spCost;
  skill.upgradable = upgradable;
  skill.range = range;
  skill.type = type;
  skill.id = id;
  skill.learnedLevel = learnedLevel;

  if (g_session.IsHomunculusSkill(id)) {
    g_session.UpdateHomunSkill(skill, 1);
  } else if (g_session.IsMercenarySkill(id)) {
    g_session.UpdateMercSkill(skill, 1);
  } else {
    g_session.UpdateSkill(skill, 1);
  }

  if (g_equipmentPropertiesMgr == nullptr) {
    g_equipmentPropertiesMgr = new (std::nothrow) EquipmentProperties::CEquipmentPropertiesMgr;
  }
  g_equipmentPropertiesMgr->RefreshPretend();
}

// OFFSET: 0x00CD0360
// FUNCTION: fn_46334
__forceinline bool CGameMode::HasDifferentBalloonActor(std::uint32_t id) const {
  return this->balloonActorId != id && this->balloonActorId != 0;
}

// OFFSET: 0x00CDB910
// FUNCTION: fn_21310
void CGameMode::ShowActorNameBalloon(std::uint32_t id) {
  if (!id) {
    return;
  }

  int& placed = this->isNameBalloonPlaced;
  std::uint32_t& actorId = this->balloonActorId;
  if (this->HasDifferentBalloonActor(id)) {
    this->balloonActorId = id;
    placed = 1;
    return;
  }

  actorId = id;
  CRenderObject* actor = this->scene->GetGameActorByAID(id);
  if (actor) {
    CGameActor* gameActor = static_cast<CGameActor*>(actor);
    if (gameActor->GetEffectiveJob(-1) == JT_WARPNPC) {
      return;
    }

    placed = 0;
    this->UpdateNameBalloon(gameActor);
    if (this->bossAlarmAndCopyNameFlags[1] && g_session.IsPlayerJobId(gameActor->GetEffectiveJob(-1)) && IsAdminAccount(g_session.m_aid)) {
      g_windowMgr.SelectWhisperName(this->ActorName(id).c_str());
    }
    return;
  }

  CWorld* scene = this->scene;
  if (id == g_session.m_aid) {
    placed = 0;
    this->UpdateNameBalloon(static_cast<CGameActor*>(scene->player));
    return;
  }

  CItem* item = scene->GetItemByAID(id);
  if (item) {
    std::string name(item->name.c_str());
    placed = 0;
    this->EnsureNameBalloon(this->nameBalloon);
    this->nameBalloon->AddNameLine(name.c_str());
    this->nameBalloon->SetIcon("", 0);
    UINameBalloonText* balloon = this->nameBalloon;
    balloon->m_textColor = 0x95EFFF;
    balloon->m_outlineColor = 0;
    this->nameBalloonWidth = this->nameBalloon->geometry.width;
    this->nameBalloonHeight = this->nameBalloon->geometry.height;
    this->PlaceWindowAtActor(this->nameBalloon, item);
  }
}

// OFFSET: 0x00CDD6B0
// FUNCTION: fn_21317
CGameActor* CGameMode::NewActor(int job) {
  CGameActor* actor;
  if (g_session.IsPlayerJob(job) == 1) {
    actor = new CCharacterNpc;
  } else {
    const char* jobName = g_session.GetJobName(job, -1);
    if (std::strstr(jobName, ".gr2") != nullptr) {
      actor = new C3dGrannyGameActor(jobName);
    } else {
      actor = new CNpc;
    }
  }
  return actor;
}

// GLOBAL: gl_25393
int g_hoverActorGid;

// INLINED
static std::string NameFromCard(CActorNameCardHolder& cards, std::uint32_t id) {
  return cards.Name(id);
}

// OFFSET: 0x00CD8170
// FUNCTION: fn_46324
__forceinline void CGameMode::ShowHoverActorName(CGameActor* actor) {
  if (!actor) {
    return;
  }

  this->EnsureNameBalloon(this->itemNameBalloon);
  CActorNameCard card = this->nameCard.Lookup(actor->render.accountId);
  if (card.received) {
    if (actor->hasHp == 1 && (this->scene->isPKZone == 1 || this->scene->isSiegeMode == 1)) {
      card.name = std::string_view("??????");
    } else {
      card.name = static_cast<const std::string&>(NameFromCard(this->nameCard, actor->render.accountId));
    }

    if (g_session.IsMonsterActor(actor) == 1) {
      this->itemNameBalloon->SetName(
        card, actor->IsPlayerClass(actor->GetEffectiveJob(-1)) == 0, actor->GetEffectiveJob(-1) == JT_GUILD_SKILL_FLAG ? 0 : actor->isBoss
      );
    } else {
      this->itemNameBalloon->SetName(card, actor->IsPlayerClass(actor->GetEffectiveJob(-1)) == 0, 0);
    }

    const unsigned char showEmblem = g_serviceOptions.Get(TT_SHOW_EMBLEM_ON_OFF);
    if ((g_session.IsNpcJob(actor->GetEffectiveJob(-1)) || g_session.IsMonsterActor(actor)) && card.groupIconId) {
      this->itemNameBalloon->SetIcon(FormatOwnedString("유저인터페이스\\group\\group_%d.bmp", card.groupIconId).c_str(), 0);
    } else if (g_session.IsAllyActor(actor->render.accountId, actor->GetEffectiveJob(-1)) && card.groupIconId) {
      this->nameBalloon->SetIcon(FormatOwnedString("유저인터페이스\\group\\group_%d.bmp", card.groupIconId).c_str(), 0);
    } else if (actor->GetGdid() && showEmblem) {
      CGuildMgr* guildMgr = g_guildMgr;
      std::string emblem = guildMgr->GetEmblemFilename(actor->GetGdid());
      const unsigned char framedEmblem = g_serviceOptions.Get(TT_EMBLEM_FRAME_ON_OFF);
      if (g_modeMgr.GetGameMode()->scene->isSiegeMode == 1 && framedEmblem) {
        this->itemNameBalloon->SetIcon(emblem.c_str(), 1);
      } else {
        this->itemNameBalloon->SetIcon(emblem.c_str(), 0);
      }
    } else {
      this->itemNameBalloon->SetIcon("", 0);
    }

    this->SetNameBalloonColor(this->itemNameBalloon, actor);
    this->PlaceWindowAtActor(this->itemNameBalloon, actor);
  }
}

// OFFSET: 0x00CEC9F0
// FUNCTION: fn_51877
void CGameMode::RotatePoint(float centerX, float centerY, float& x, float& y, int angle) {
  const float cosine = ClientCosine(angle);
  const float sine = ClientSine(angle);
  const float rotatedX = (x - centerX) * cosine - (y - centerY) * sine + centerX;
  const float rotatedY = (y - centerY) * cosine + (x - centerX) * sine + centerY;
  x = rotatedX;
  y = rotatedY;
}

// OFFSET: 0x00CECA60
// FUNCTION: fn_51879
void CGameMode::SaveCameraView() {
  if (this->canRotateView) {
    g_outdoorCameraPitch = g_cameraPitch;
    g_outdoorCameraDistance = g_cameraDistance;
  } else {
    g_indoorCameraPitch = g_cameraPitch;
    g_indoorCameraDistance = g_cameraDistance;
  }
}

// OFFSET: 0x00CECAB0
// FUNCTION: fn_50929
void CGameMode::SendActorInit() {
  if (g_replayAnimationScaling != 1) {
    PACKET_CZ_NOTIFY_ACTORINIT packet;
    packet.packetType = ID_CZ_NOTIFY_ACTORINIT;
    GetRagConnection().Send(2, &packet);
    GetRagConnection().ResetDeferred();
    g_session.SetOption(SESSION_OPTION_ACTORINIT_PENDING, 1);
  }
}

// OFFSET: 0x00CECB00
// FUNCTION: fn_52383
std::size_t CGameMode::LoadNameCards(const std::vector<unsigned char>& input) {
  return this->nameCard.Load(input);
}

// OFFSET: 0x00CECB10
// FUNCTION: fn_50930
void CGameMode::SetNameBalloonColor(UINameBalloonText* balloon, CGameActor* actor) {
  if (balloon && actor) {
    balloon->m_textColor = this->ActorNameColor(actor->GetEffectiveJob(-1), actor->render.accountId);
    balloon->m_outlineColor = 0;
  }
}

// OFFSET: 0x00CDFE10
// FUNCTION: fn_21328
int CGameMode::ProcessMousePick(int result, ActorPickInfo* pick) {
  if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && pick) {
    UIMacroReporterWnd* reporter = static_cast<UIMacroReporterWnd*>(g_windowMgr.LookupWindow(WID_MACROREPORTERWND));
    if (reporter && reporter->activeOnly == true && reporter->m_mode == MACRO_REPORT_MODE_CHARACTER) {
      reporter->AddPickedActor(pick);
      return -1;
    }
  }

  if (g_windowMgr.LookupWindow(WID_COLLECTIONSYSTEMWND) || this->skillUseType == SUT_TO_GROUND) {
    return result;
  }

  int& lockedPick = this->forcedAttack;
  int& pickTarget = this->lastPcGid;
  int& clickTarget = this->lastMonGid;

  if (this->lockOnMouse != 0) {
    this->SetCursorAction(CURSOR_ACTION_ATTACK);
    if (lockedPick != 0) {
      if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
        this->SendMsg(MM_SETLOCKONMOUSE, 0, 0, 0, 0);
      } else {
        this->SetCursorAction(CURSOR_ACTION_DEFAULT);
        if (!pick) {
          return result;
        }
        result = MOUSE_INPUT_UNHANDLED;
      }
    } else {
      if (g_mouse.buttons[0] == MOUSE_BUTTON_HELD) {
        return MOUSE_INPUT_HANDLED;
      }
      if (!pick && clickTarget == 0 && pickTarget == 0) {
        this->lockOnMouse = 0;
      }
    }
  } else if (!pick) {
    if (lockedPick != 0 || g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
      return result;
    }
    if (this->oldMouseX == g_mouse.x && this->oldMouseY == g_mouse.y) {
      return result;
    }
    pickTarget = 0;
    clickTarget = 0;
    return result;
  }

  if (lockedPick == 0) {
    if (clickTarget != 0) {
      if (pick) {
        if (pick->kind == ACTOR_PICK_PET) {
          this->SetCursorAction(CURSOR_ACTION_DEFAULT);
          return MOUSE_INPUT_UNHANDLED;
        }
        if (pick->kind == ACTOR_PICK_COMPANION) {
          this->SetCursorAction(CURSOR_ACTION_DEFAULT);
          this->ShowActorNameBalloon(pick->accountId);
          return this->HandleActorPick(pick, result);
        }
      }

      CGameActor* actor = this->scene->GetGameActorByAID(clickTarget);
      if (actor) {
        this->ProcessActorClick(result, pick, actor);
        return result;
      }
      clickTarget = 0;
      return result;
    }

    if (pickTarget != 0) {
      CGameActor* actor = this->scene->GetGameActorByAID(pickTarget);
      if (actor) {
        if (lockedPick != 0 && actor->render.state == ST_DEAD) {
          lockedPick = 0;
        }
        this->ProcessActorPick(result, pick, actor);
        return result;
      }
      pickTarget = 0;
      return result;
    }
  }

  if (pick && result == MOUSE_INPUT_UNHANDLED) {
    this->ShowActorNameBalloon(pick->accountId);
    result = this->HandleActorPick(pick, MOUSE_INPUT_UNHANDLED);
  }
  return result;
}

#include "Contents/World/WorldModelView.h"
#include "Contents/World/WorldTerrainPicking.h"

// INLINED
static __forceinline const TerrainHeightCell* GroundCellAt(C3dAttr* terrain, int column, int row) {
  return terrain->CellAt(column, row);
}

// OFFSET: 0x00CE0210
// FUNCTION: fn_21329
int CGameMode::ProcessGroundClick(int result) {
  UIMacroReporterWnd* reporter = static_cast<UIMacroReporterWnd*>(g_windowMgr.LookupWindow(WID_MACROREPORTERWND));
  if (reporter) {
    if (reporter->activeOnly == true && reporter->m_mode == MACRO_REPORT_MODE_CELL) {
      int column = -1;
      int row = -1;
      this->PickScreenTerrain(column, row);
      const int radius = reporter->radius;
      for (int dx = -radius; dx <= radius; ++dx) {
        for (int dy = -radius; dy <= radius; ++dy) {
          this->scene->ground->DrawGrid(this->camera->frame.view.values, column + dx, row + dy, 0x660000FF);
        }
      }

      if (g_mouse.buttons[1] == MOUSE_BUTTON_PRESSED) {
        reporter->SendMacroUserInfoPacket(static_cast<std::uint16_t>(column), static_cast<std::uint16_t>(row), static_cast<std::uint8_t>(radius));
        return -1;
      }
    }
  }

  UIMerchantShopMakeWnd* shop = g_windowMgr.merchantShopMakeWnd;
  if (!shop && g_windowMgr.buyingShopMakeWnd) {
    shop = g_windowMgr.buyingShopMakeWnd;
  }

  bool shopSuspended = false;
  if (shop) {
    if (shop->suspended == 1) {
      shopSuspended = true;
      int column = -1;
      int row = -1;
      this->PickScreenTerrain(column, row);
      const int pickedRow = row;
      this->scene->ground->DrawGrid(this->camera->frame.view.values, column, pickedRow, 0x66FF0000);
      if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
        shop->SetSuspended(0);
        shop->SetSelection(static_cast<short>(column), static_cast<short>(pickedRow));
        if (g_windowMgr.Confirm(LookupMessage(MSI_ASSISTANT_VENDING_POS), 2, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
          shop->SendShopRequest();
          return -1;
        }
        shop->SetSuspended(1);
      }
    } else if (shop->HasSelection() == true) {
      this->scene->ground->DrawGrid(this->camera->frame.view.values, shop->selectedColumn, shop->selectedRow, 0x66FF0000);
    }
  }

  const std::intptr_t mode = this->skillUseType;
  if (mode != SUT_TO_CHARACTER && mode != SUT_TO_ITEM && mode != SUT_TO_ALL) {
    int column = -1;
    int row = -1;
    if (this->PickScreenTerrain(column, row)) {
      const std::uint32_t& homunAid = g_session.m_homunAid;
      const std::uint32_t& mercenaryAid = g_session.m_mercenaryAid;
      if (g_session.homunAlive != 0 && HIBYTE(GetAsyncKeyState(VK_MENU)) && g_mouse.buttons[1] == MOUSE_BUTTON_PRESSED) {
        if (g_session.selectHomunEnemy == 0) {
          CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
          if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
            if (homun && homun->HasActiveHomunculusAI()) {
              AiMessage message = {};
              message.type = MOVE_CMD;
              message.x = column;
              message.y = row;
              homun->SetResMsg2AI(&message, 0);
            }
          } else {
            const int x = column;
            const int y = row;
            g_session.homunEnemyX = x;
            g_session.homunEnemyY = y;
            g_session.homunEnemyGid = 0;
            g_session.attackHomunEnemy = 0;
            if (homun && homun->HasActiveHomunculusAI()) {
              AiMessage message = {};
              message.type = MOVE_CMD;
              message.x = x;
              message.y = y;
              homun->SetMsg2AI(&message, 0);
            }
            g_session.moveHomunEnemy = 1;
          }
        } else {
          g_session.selectHomunEnemy = 0;
        }
      } else {
        if (g_session.homunAlive != 0 && g_mouse.buttons[1] == MOUSE_BUTTON_PRESSED) {
          g_session.ClearHomunStatus();
        }

        if (g_session.mercenaryAlive != 0 && HIBYTE(GetAsyncKeyState(VK_MENU)) && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
          if (g_session.selectMercenaryEnemy == 0) {
            CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
            if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
              if (mercenary && mercenary->HasActiveMercenaryAI()) {
                AiMessage message = {};
                message.type = MOVE_CMD;
                message.x = column;
                message.y = row;
                mercenary->SetResMsg2AI(&message, 1);
              }
            } else {
              const int x = column;
              const int y = row;
              g_session.mercenaryEnemyX = x;
              g_session.mercenaryEnemyY = y;
              g_session.mercenaryEnemyGid = 0;
              g_session.attackMercenaryEnemy = 0;
              if (mercenary && mercenary->HasActiveMercenaryAI()) {
                AiMessage message = {};
                message.type = MOVE_CMD;
                message.x = x;
                message.y = y;
                mercenary->SetMsg2AI(&message, 1);
              }
              g_session.moveMercenaryEnemy = 1;
            }
          } else {
            g_session.selectMercenaryEnemy = 0;
          }
        } else {
          if (g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
            g_session.ResetMercenaryStats();
            if (this->skillUseType == SUT_TO_GROUND && g_session.IsMercenarySkill(this->skillId)) {
              CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
              if (mercenary && mercenary->HasActiveMercenaryAI()) {
                const std::uint32_t state = mercenary->render.state;
                if (state == ST_MOVE || state == ST_STAND || state == ST_DAMAGE) {
                  AiMessage message;
                  message.level = this->skillUseLevel;
                  message.skill = this->skillId;
                  message.x = column;
                  message.y = row;
                  message.target = 0;
                  message.type = SKILL_AREA_CMD;
                  mercenary->SetMsg2AI(&message, 1);
                  return MOUSE_INPUT_HANDLED;
                }
              }
            }
          }

          int pickedColumn = column;
          if (this->skillUseType == SUT_TO_GROUND && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED &&
              (result == MOUSE_INPUT_UNHANDLED || result == MOUSE_INPUT_PASS_THROUGH)) {
            result = MOUSE_INPUT_HANDLED;
            if (g_session.IsHomunculusSkill(this->skillId) == 1 && g_session.homunAlive == 1) {
              CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
              if (homun && homun->HasActiveHomunculusAI() == true) {
                switch (homun->render.state) {
                case ST_STAND:
                case ST_MOVE:
                case ST_DAMAGE: {
                  AiMessage message;
                  message.level = this->skillUseLevel;
                  message.skill = this->skillId;
                  message.x = column;
                  message.y = row;
                  message.target = 0;
                  message.type = SKILL_AREA_CMD;
                  homun->SetMsg2AI(&message, 0);
                  return MOUSE_INPUT_HANDLED;
                }
                }
              }
            }

            if (this->scene->player) {
              const int skill = this->skillId;
              this->scene->player->SendMsg(nullptr, AM_PROCEEDGROUNDSKILL, skill, pickedColumn, row, 0, 0, 0);
              const int level = this->skillUseLevel;
              this->scene->player->SendMsg(nullptr, AM_SET_SKILL_USE_LEVEL, level, 0, 0, 0, 0, 0);
            }
          }

          if (HIBYTE(GetAsyncKeyState(VK_CONTROL))) {
            return result;
          }
          if (this->noMove != 0) {
            return result;
          }
          if (result != MOUSE_INPUT_UNHANDLED && result != MOUSE_INPUT_PASS_THROUGH) {
            return result;
          }
          if (this->drag.source != DRAG_NONE) {
            return result;
          }

          const int pickedRow = row;
          if (g_session.m_showEffects != 0) {
            int skip = 0;
            g_groundOverlayA = pickedColumn;
            g_groundOverlayB = pickedRow;
            g_groundOverlaySkip = skip;
            int color;
            const TerrainHeightCell* cell = GroundCellAt(this->scene->terrain, pickedColumn, pickedRow);
            if (!cell || cell->type == TERRAIN_CELL_BLOCKED) {
              color = 0xFEFF0000;
              skip = 1;
            } else if (cell->type == TERRAIN_CELL_CLIFF) {
              color = 0xFEFFFF00;
              skip = 1;
            } else {
              color = 0x6600FFAA;
            }
            g_groundOverlayC = color;
            g_groundOverlaySkip = shopSuspended == true ? 1 : skip;
          }

          std::uint32_t& clickTick = this->leftBtnClickTick;
          const bool clickExpired = timeGetTime() > clickTick + 600;
          if (this->scene->player->proceedType == PT_NONE && g_mouse.buttons[0] == MOUSE_BUTTON_HELD
                  ? !clickExpired || this->isAutoMoveClickOn == 0
                  : g_mouse.buttons[0] != MOUSE_BUTTON_PRESSED || g_mouse.buttons[1] == MOUSE_BUTTON_HELD) {
            return result;
          }

          g_windowMgr.UpdateNavigationList();
          clickTick = timeGetTime();
          if (HIBYTE(GetAsyncKeyState(VK_SHIFT)) || g_windowMgr.chatRoomWnd || this->scene->player->render.state == ST_SIT) {
            this->scene->player->SendMsg(nullptr, AM_REQ_CHANGE_DIR, pickedColumn, row, 0, 0, 0, 0);
            return result;
          }

          bool findClosest = true;
          const TerrainHeightCell* cell = GroundCellAt(this->scene->terrain, pickedColumn, pickedRow);
          const int destinationRow = row;
          if (cell && cell->type != TERRAIN_CELL_BLOCKED && cell->type != TERRAIN_CELL_CLIFF && (pickedColumn != this->scene->player->destCellX || destinationRow != this->scene->player->destCellZ)) {
            int startColumn;
            int startRow;
            int startSubColumn;
            int startSubRow;
            this->WorldSubcell(this->scene->player->placement.position.x, this->scene->player->placement.position.z, startColumn, startRow, startSubColumn, startSubRow);
            if (this->CanFindPath(startColumn, startRow, startSubColumn, startSubRow, pickedColumn, destinationRow) && !this->IsRegisterCell(pickedColumn, destinationRow)) {
              findClosest = false;
            }
          }

          if (findClosest) {
            if (!this->GetClosestValidCell(&column, &row)) {
              return result;
            }
            pickedColumn = column;
          }

          if (g_windowMgr.menuWnd) {
            g_windowMgr.CloseWindow(WID_MENUWND);
          }
          if (this->scene->player) {
            this->scene->player->SendMsg(nullptr, AM_REQ_MOVE, pickedColumn, row, 0, 0, 0, 0);
          }
        }
      }
    }
  }
  return result;
}

#include "UI/Dialogs/UIMenuWnd.h"
#include "UI/Window/InputFocus.h"

#include "Client/Application/ApplicationMessages.h"
#include "Client/Mode/ModeFade.h"
#include "Contents/Actors/ActorNameCard.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/Emblems/EmblemDataMgr.h"
#include "Client/Stove/StovePCSDK.h"
#include "Utility/Hash/GGHashMgr.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"

#pragma pack(push, 1)
struct StatusPointRequestPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t statusId;
  /* 0004 */ std::uint8_t amount;
};
#pragma pack(pop)

static_assert(sizeof(StatusPointRequestPacket) == 5);
// GLOBAL: gl_25463
std::uint32_t g_spriteAtlasClearTick;

// OFFSET: 0x00CD09A0
// FUNCTION: fn_46335
void CGameMode::DrawDragCursor() {
  if (this->drag.source != DRAG_NONE && (g_windowMgr.itemDropCntWnd == nullptr || g_windowMgr.itemDropCntWnd->geometry.visible == 0)) {
    if (this->drag.source == DRAG_MESSENGER_MEMBER) {
      if (g_windowMgr.Window4F250Ready() == 1) {
        g_windowMgr.MoveTransient(g_mouse.x, g_mouse.y);
      }
    } else if (this->drag.resource.empty()) {
      this->ClearDrag();
    } else {
      const std::string resource = this->drag.resource;
      this->DrawActionSprite(
        g_mouse.x, g_mouse.y, static_cast<CActRes*>(ResourceMgr::Instance().Load((resource + ".act").c_str())),
        static_cast<CSprRes*>(ResourceMgr::Instance().Load((resource + ".spr").c_str())), 0, 0, 1.0f, 0.0f, 0xFAFFFFFF, 0x201
      );
    }
  }
}

// OFFSET: 0x00CCF5A0
// FUNCTION: fn_48766
void CGameMode::SendPendingStatPoints() {
  for (int index = 0; index < 6; ++index) {
    if (this->pendingStatPoints[index] > 0) {
      StatusPointRequestPacket packet;
      packet.packetType = ID_CZ_STATUS_CHANGE;
      if (index == 0) {
        packet.statusId = SP_STR;
      } else if (index == 1) {
        packet.statusId = SP_AGI;
      } else if (index == 2) {
        packet.statusId = SP_LUK;
      } else if (index == 3) {
        packet.statusId = SP_INT;
      } else if (index == 4) {
        packet.statusId = SP_VIT;
      } else if (index == 5) {
        packet.statusId = SP_DEX;
      }
      packet.amount = 1;
      if (this->isPlayerDead == 0) {
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        --this->pendingStatPoints[index];
      }
    }
  }
}

// OFFSET: 0x00CDF1E0
// FUNCTION: fn_21323
void CGameMode::Update() {
  PumpApplicationMessages();
  this->ProcessIncomingPackets();
  if (Replay::Instance().AdvanceFrame() == 0) {
    g_windowMgr.replayControlWnd->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
  }

  if (this->running != 0) {
    g_timeScheduler->Process();
    g_playerNameDictionary->Update();
    this->nameCard.ProcessRequests();
    g_guildMgr->UpdateEmblemRequests();
    g_asyncWorkMgr->Update(1000);
    this->ProcessInput();
    this->FollowHoverActor();
    this->UpdateLoopSounds();
    g_soundMgr->Update();
    if (g_soundMgr->IsComplete() && g_soundMgr->secondaryEnabled != 0) {
      g_soundMgr->secondaryEnabled = 0;
      if (g_soundMgr->IsStopped()) {
        g_soundMgr->Pause(0);
      } else {
        CSoundMgr* soundMgr = g_soundMgr;
        std::string (CGameMode::* const mapName)() = &CGameMode::MapName;
        soundMgr->SetDefaultName(g_session.GetBgmFileName((this->*mapName)().c_str()));
      }
    }

    g_nProtectGameGuardMgr->Stop();
    g_ggHashMgr->VerifyPendingFiles();
    if (g_session.m_launchPassCommandLine) {
      g_stoveMgr->RunCallback();
    }

    if (g_updateTick > 0) {
      this->SendSyncRequest(false);
      if (timeGetTime() > g_spriteAtlasClearTick) {
        g_spriteAtlasClearTick = timeGetTime() + 15000;
        g_renderer->atlas.ClearExpired();
      }
    }

    int frames = GetSkipFrameCount();
    g_updateTick = frames;
    this->ProcessInput();
    ResourceMgr::Instance().UpdateTransient();
    if (frames > 0) {
      do {
        g_effectMgr->Update();
        this->scene->OnProcess();
        void (GroundGeometry::* const updateWater)() = &GroundGeometry::UpdateWater;
        (this->scene->ground->*updateWater)();
        this->camera->Update();
      } while (--frames != 0);
    } else if (frames == 0) {
      this->scene->OnProcess();
      this->camera->Update();
    }
  }

  if (g_restoreSurfaces != 0) {
    g_restoreSurfaces = 0;
    GetRenderSystemHolder()->TestDevice();
    g_windowMgr.InvalidateAll();
  }

  g_weatherEffect.Process();
  if (g_isAppActive == 0 && GetRenderSystemHolder()->IsWindowed()) {
    return;
  }

  if (ShouldRenderFrame()) {
    g_renderer->ClearWorld();
    g_actorPickNode.Clear();
    this->camera->Render();
    this->DrawMiniMap();
    g_windowMgr.DrawCenteredBackground();
    g_windowMgr.DrawWindows();
    g_mapInfoMgr->DrawMapName();
    if (this->scene->isPKZone != 0 || g_session.m_isPvpZone != 0) {
      this->DrawMiniMapCoordinates();
      this->DrawTimeAttackTimer();
    }
    if (g_session.m_timeAttackVisible != 0) {
      this->DrawTimeAttackCountdown(g_session.m_timeAttackCountdown, g_session.m_timeAttackMode);
    }

    this->DrawDragCursor();
    this->DrawCursor();
    this->DrawMiniMapNumber();
    this->DrawFadeIn();
    if (g_renderer->Draw()) {
      g_renderer->DrawOverlays();
    }
    g_renderer->Present(1);
  }

  this->TakeScreenshot();
  this->SendPendingStatPoints();
}

// OFFSET: 0x00CE0070
// FUNCTION: fn_48765
void CGameMode::FollowHoverActor() {
  if (g_hoverActorGid == 0) {
    return;
  }

  if (g_mouse.buttons[0] != MOUSE_BUTTON_IDLE) {
    g_hoverActorGid = 0;
    g_followLostTick = 0;
    g_followUpdateTick = 0;
    return;
  }

  CGameActor* actor = static_cast<CGameActor*>(this->scene->GetActorByGID(g_hoverActorGid));
  if (actor == nullptr) {
    if (g_followLostTick == 0) {
      g_followLostTick = timeGetTime();
    }
    if (timeGetTime() - g_followLostTick > 10000) {
      g_hoverActorGid = 0;
      g_followUpdateTick = 0;
      g_followLostTick = 0;
    }
    return;
  }

  g_followLostTick = 0;
  if (timeGetTime() - g_followUpdateTick > 1000) {
    g_followUpdateTick = timeGetTime();
    std::array<int, 2> cell;
    {
      cell[0] = actor->movementState[5];
      int closestX = cell[0];
      cell[1] = actor->destCellY;
      int closestY = cell[1];
      if (g_windowMgr.chatRoomWnd == nullptr && this->scene->player->render.state != ST_SIT) {
        if (!this->IsValidCell(cell[0], cell[1])) {
          if (!this->GetClosestValidCell(&closestX, &closestY)) {
            return;
          }
          cell[0] = closestX;
          cell[1] = closestY;
        }
        if (g_windowMgr.menuWnd != nullptr) {
          g_windowMgr.CloseWindow(WID_MENUWND);
        }
        this->scene->player->SendMsg(nullptr, AM_REQ_MOVE, cell[0], cell[1], 0, 0, 0, 0);
      } else {
        this->scene->player->SendMsg(nullptr, AM_REQ_CHANGE_DIR, cell[0], cell[1], 0, 0, 0, 0);
      }
    }
  }
}

// OFFSET: 0x00CE1E70
// FUNCTION: fn_49022
void CGameMode::UpdateCursorOffset(ActorPickInfo* pick, int handled) {
  this->cursorOffsetX = 0.0f;
  this->cursorOffsetY = 0.0f;
  if (handled == MOUSE_INPUT_UNHANDLED) {
    const std::intptr_t mode = this->skillUseType;
    g_session.UpdateMonsterInfoEnabled(mode == SUT_TO_CHARACTER || mode == SUT_TO_ALL);
    if (pick) {
      int eligible = 0;
      int offset;
      if (this->skillId == AM_POTIONPITCHER) {
        offset = g_session.IsCompanionJob(pick->job) && pick->kind == ACTOR_PICK_COMPANION;
      } else {
        if (g_session.monsterInfoEnabled && g_session.IsMonsterClass(pick->job)) {
          eligible = 1;
        } else if (g_serviceOptions.Get(TT_ITEM_SNAP_ON_OFF) && pick->kind == ACTOR_PICK_ITEM) {
          eligible = 1;
        }
        offset = 0;
        switch (pick->kind) {
        case ACTOR_PICK_PET:
        case ACTOR_PICK_COMPANION:
          break;
        default:
          offset = eligible;
          break;
        }
      }
      if (offset) {
        const float bottom = pick->corners[1].y;
        const float halfHeight = (pick->corners[0].y - bottom) * g_depthAverageHalf;
        this->cursorOffsetX = (pick->corners[0].x - pick->corners[1].x) * g_depthAverageHalf + pick->corners[1].x - static_cast<float>(g_mouse.x);
        this->cursorOffsetY = halfHeight + bottom - static_cast<float>(g_mouse.y);
      }
    }
  }
}

// OFFSET: 0x00CE0B80
// FUNCTION: fn_21330
void CGameMode::ProcessInput() {
  g_mouse.Update();
  int handled = g_windowMgr.ProcessMouse();
  g_windowMgr.UpdateFrameWindows();
  this->UpdateBalloons();
  this->ExpireTooltip();
  this->ProcessRightButtonDrag();
  this->ProcessMouseWheel(handled);
  this->PollInput();
  if (timeGetTime() > this->windowInvalidateTick + 1000) {
    g_windowMgr.InvalidateRegisteredWindows();
    this->windowInvalidateTick = timeGetTime();
  }

  if (handled == MOUSE_INPUT_PASS_THROUGH) {
    handled = MOUSE_INPUT_UNHANDLED;
  }

  if (this->skillUseType != SUT_NOSKILL) {
    if (g_session.m_mapTransitionFlag == 0) {
      if (g_mouse.wheel > 0) {
        this->SendMsg(MM_USESKILL_LEVEL_PLUS, 1, 0, 0, 0);
      } else if (g_mouse.wheel < 0) {
        this->SendMsg(MM_USESKILL_LEVEL_MINUS, 1, 0, 0, 0);
      }
    }
    g_session.m_mapTransitionFlag = 0;
  }

  if (g_mouse.buttons[0] == MOUSE_BUTTON_RELEASED) {
    if (this->scene->player) {
      this->scene->player->SendMsg(nullptr, AM_ATTACKCLICKUP, 0, 0, 0, 0, 0, 0);
    }
    this->SendMsg(MM_DROP, g_mouse.x, g_mouse.y, 0, 0);
    UIMenuWnd* menu = g_windowMgr.menuWnd;
    if (menu) {
      if (menu->m_menuFlags) {
        menu->m_menuFlags = 0;
      } else {
        g_windowMgr.CloseWindow(WID_MENUWND);
      }
    }
    this->isAutoMoveClickOn = 1;
  }

  g_pickModifierKey = HIBYTE(GetAsyncKeyState(VK_SHIFT));
  ActorPickInfo* pick = g_actorPickNode.Pick(vector2d(static_cast<float>(g_mouse.x), static_cast<float>(g_mouse.y)));
  UIWindow* blocker = g_windowMgr.LookupWindow(WID_EXCHANGEUI);
  if (!blocker) {
    this->OpenActorMenu(pick, handled);
  }

  this->UpdateCursorOffset(pick, handled);

  this->MarkWorldOcclusion();
  if (this->isPlayerDead == 0 && (this->isOnQuest == 0 || this->scene->player->actorWindows[3] != 0) && !blocker && g_windowMgr.itemStoreWnd == nullptr &&
      !g_windowMgr.LookupWindow(WID_RUNESYSTEMWND)) {
    handled = this->ProcessGroundClick(this->ProcessMousePick(handled, pick));
    this->UpdateHoverNameBalloon();
    if (handled != MOUSE_INPUT_HANDLED && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
      g_windowMgr.SetFocus(nullptr);
    }
  } else if (pick && handled == MOUSE_INPUT_UNHANDLED) {
    this->ShowActorNameBalloon(pick->accountId);
  }

  if ((handled == MOUSE_INPUT_HANDLED || g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
    g_moveRequestPending = false;
    this->SendMsg(MM_CANCEL_USE_SKILL, 0, 0, 0, 0);
    if (timeGetTime() > this->noMoveStartTick + 5000) {
      this->noMove = 0;
    }
    this->leftBtnClickTick = timeGetTime();
  }

  const bool statusIcons = g_serviceOptions.Get(TT_STATEINFO_ON_OFF);
  if (Replay::Instance().state != REPLAY_STATE_PLAYBACK_PAUSED && statusIcons) {
    this->ProcessStatusIconTooltip(g_mouse.x, g_mouse.y);
  }

  if (handled == MOUSE_INPUT_UNHANDLED) {
    if (this->skillUseType != SUT_NOSKILL) {
      this->SetCursorAction(CURSOR_ACTION_SKILL);
    } else if (g_mouse.buttons[1] != MOUSE_BUTTON_HELD) {
      int column = -1;
      int row = -1;
      this->PickScreenTerrain(column, row);
      const TerrainHeightCell* cell = this->scene->terrain->CellAt(column, row);
      if (cell && cell->type != TERRAIN_CELL_BLOCKED && cell->type != TERRAIN_CELL_CLIFF) {
        this->SetCursorAction(CURSOR_ACTION_DEFAULT);
      } else {
        this->SetCursorAction(CURSOR_ACTION_MOVE_BLOCKED);
      }
    }
  }

  this->oldMouseX = g_mouse.x;
  this->oldMouseY = g_mouse.y;
}

// OFFSET: 0x00CE1010
// FUNCTION: fn_21331
void CGameMode::UpdateHoverNameBalloon() {
  CGameActor* actor;
  if (g_hoverActorGid) {
    actor = static_cast<CGameActor*>(this->scene->GetActorByGID(g_hoverActorGid));
    if (!actor) {
      return;
    }

    if (actor->render.visible == 1 && actor->render.enabled == 1 && !IsCloaking(actor->GetStateFlags())) {
      this->ShowHoverActorName(actor);
    }
  } else {
    if (!this->lockOnMouse) {
      this->SendMsg(MM_HIDEMOUSEPOINTER, 0, 0, 0, 0);
      return;
    }

    actor = this->scene->GetGameActorByAID(this->lastLockOnMonGid);
    if (!actor) {
      return;
    }

    if (!actor->objectType && actor->render.visible == 1 && actor->render.enabled == 1 && !IsCloaking(actor->GetStateFlags())) {
      this->isItemNameBalloonPlaced = 0;
      this->ShowHoverActorName(actor);
    }
  }

  if (actor->GetEffectiveJob(-1) != JT_WARPNPC &&
      (actor->objectType || (actor->render.visible == 1 && actor->render.enabled == 1 && !IsCloaking(actor->GetStateFlags())))) {
    this->SendMsg(MM_SHOWMOUSEPOINTER, static_cast<int>(actor->placement.position.x), static_cast<int>(actor->placement.position.z), 0, 0);
    return;
  }

  this->SendMsg(MM_HIDEMOUSEPOINTER, 0, 0, 0, 0);
}

#include "Client/Browser/WebBrowser.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include <direct.h>
#include <format>
#include <io.h>

#pragma pack(push, 1)
struct TalkWhisperSettingPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[0x18];
  /* 001A */ unsigned char type;
};

struct TalkCommandPacket {
  /* 0000 */ std::int16_t id;
};

struct TalkConfigPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char value;
};

struct TalkIntPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int value;
};

struct TalkSelectPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char enabled;
  /* 0003 */ int value;
  /* 0007 */ unsigned char option;
};

struct TalkCameraView {
  /* 0000 */ float range;
  /* 0004 */ float rotation;
  /* 0008 */ float latitude;
};

struct TalkCameraPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char action;
  /* 0003 */ TalkCameraView view;
};

struct TalkNamePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[0x10];
};
#pragma pack(pop)

static_assert(sizeof(TalkWhisperSettingPacket) == 0x1B);
static_assert(sizeof(TalkCameraPacket) == 0xF);
static_assert(sizeof(TalkSelectPacket) == 8);
// INLINED
static __forceinline void PrepareChatLog(CGameMode* mode, char* directory) {
  mode->chatLogLines = 0;
  int index = 0;
  std::sprintf(directory, "%s\\Chat", g_applicationDirectory);
  if (_access(directory, 0) == 0 || _mkdir(directory) == 0) {
    std::sprintf(g_chatLogPath, "%s\\Chat\\Chat.txt", g_applicationDirectory);
    if (_access(g_chatLogPath, 0) == 0) {
      do {
        ++index;
        std::sprintf(g_chatLogPath, "%s\\Chat\\Chat%03d.txt", g_applicationDirectory, index);
      } while (_access(g_chatLogPath, 0) == 0);
    }
  }
}

// OFFSET: 0x00CD8650
// FUNCTION: fn_46325
void CGameMode::InitializeChatLog() {
  if (g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) != 0) {
    char directory[2048];
    PrepareChatLog(this, directory);
  }
}

// OFFSET: 0x00CE4B90
// FUNCTION: fn_21338
void CGameMode::ExecuteTalkType(int talkType, std::string* arguments) {
  std::string defaults[3];
  std::string* parts = arguments ? arguments : defaults;
  if (g_serviceType == ServiceTaiwan && talkType == TT_REQ_NUM_USER) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_COMMAND)), 0xFFFF, 0, 0, 0);
    return;
  }

  switch (talkType) {
  case TT_GUILD_CHAT:
    g_windowMgr.SetChatInputText(parts[0].c_str());
    this->SendMsg(MM_CHAT_GUILD, 0, 0, 0, 0);
    break;
  case TT_REQ_WHISPER_PC_EX: {
    this->refuseWhisperName = parts[0];
    if (this->refuseWhisperName.size() > 0x18) {
      break;
    }
    auto* blockMgr = g_whisperBlockMgr;
    blockMgr->Add(this->refuseWhisperName);
    TalkWhisperSettingPacket packet;
    packet.id = ID_CZ_SETTING_WHISPER_PC;
    StringFormat(packet.name, 0x18, static_cast<std::size_t>(-1), "%s", this->refuseWhisperName.c_str());
    packet.type = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_REQ_WHISPER_PC_IN: {
    this->refuseWhisperName = parts[0];
    if (this->refuseWhisperName.size() > 0x18) {
      break;
    }
    auto* blockMgr = g_whisperBlockMgr;
    blockMgr->Remove(this->refuseWhisperName);
    TalkWhisperSettingPacket packet;
    packet.id = ID_CZ_SETTING_WHISPER_PC;
    StringFormat(packet.name, 0x18, static_cast<std::size_t>(-1), "%s", this->refuseWhisperName.c_str());
    packet.type = 1;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_REQ_SAVE_CHAT_FROM_CHATROOM:
    g_windowMgr.SendNotice(UIM_SAVE_CHAT_TO_FILE_FROM_CHATROOM, 0, 0, 0, 0, 0);
    break;
  case TT_REQ_AUTO_SAVE_CHAT: {
    if (g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) == 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_COMMAND)), 0xFFFF, 0, 0, 0);
      break;
    }
    char text[128];
    g_session.m_autoSaveChat = 1 - g_session.m_autoSaveChat;
    if (g_session.m_autoSaveChat != 0) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      if (g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) != 0) {
        char directory[2048];
        PrepareChatLog(mode, directory);
      }
      std::sprintf(text, "Chatting Auto Save Start..");
    } else {
      std::sprintf(text, "Chatting Auto Save END");
      g_modeMgr.GetGameMode()->CloseWhisperRecord();
    }
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, 0, 0, 0);
    break;
  }
  case TT_UNKNOWN:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_COMMAND)), 0xFFFF, 0, 0, 0);
    break;
  case TT_NORMAL:
  case TT_NORMAL_FROM_CHATROOM: {
    char text[364];
    int party = 0;
    int alternate = 0;
    std::strcpy(text, g_windowMgr.ChatInputText());
    if (text[0] == '%') {
      if (std::strlen(text) <= 1) {
        break;
      }
      g_windowMgr.SetChatInputText(text + 1);
      party = 1;
    } else if (text[0] == '$') {
      if (std::strlen(text) <= 1) {
        break;
      }
      g_windowMgr.SetChatInputText(text + 1);
      alternate = 1;
    }
    if (HIBYTE(GetAsyncKeyState(VK_CONTROL))) {
      party = 1;
    }
    if (HIBYTE(GetAsyncKeyState(VK_MENU))) {
      alternate = 1;
    }
    bool clan = false;
    if (text[0] == '#') {
      if (std::strlen(text) <= 1) {
        break;
      }
      g_windowMgr.SetChatInputText(text + 1);
      clan = true;
    }
    if (HIBYTE(GetAsyncKeyState(VK_CAPITAL))) {
      clan = true;
    }
    if (talkType != TT_NORMAL_FROM_CHATROOM) {
      if (g_session.battleChat != 0) {
        this->SendMsg(MM_CHAT_BATTLEFIELD, 0, 0, 0, 0);
        break;
      }
      if (g_session.m_chatTarget == 2 && g_guildInfo.m_guildId != 0) {
        if (alternate != 0) {
          this->SendMsg(MM_CHATMSG, 0, 0, 0, 0);
        } else {
          this->SendMsg(MM_CHAT_GUILD, 0, 0, 0, 0);
        }
        break;
      }
      if (g_session.m_chatTarget == 1) {
        if (party == 0 && g_session.PartyCount() != 0) {
          this->SendMsg(MM_CHAT_PARTY, 0, 0, 0, 0);
          break;
        }
      } else {
        if (g_session.m_chatTarget == 3 && g_clanInfo->m_hasClan == 1) {
          this->SendMsg(MM_CHAT_CLAN, 0, 0, 0, 0);
        } else if (g_session.m_chatTarget == 4 && g_guildInfo.m_guildId != 0) {
          if (!clan) {
            this->SendMsg(MM_CHAT_ALLY, 0, 0, 0, 0);
          } else {
            this->SendMsg(MM_CHATMSG, 0, 0, 0, 0);
          }
        } else if (party != 0 && g_session.PartyCount() != 0) {
          this->SendMsg(MM_CHAT_PARTY, 0, 0, 0, 0);
        } else if (alternate != 0) {
          this->SendMsg(MM_CHAT_GUILD, 0, 0, 0, 0);
        } else if (clan) {
          this->SendMsg(MM_CHAT_ALLY, 0, 0, 0, 0);
        } else {
          this->SendMsg(MM_CHATMSG, 0, 0, 0, 0);
        }
        break;
      }
    }
    this->SendMsg(MM_CHATMSG, 0, 0, 0, 0);
    break;
  }
  case TT_BROADCAST:
    this->SendMsg(MM_BROADCASTMSG, BROADCAST_NAMED, 0, 0, 0);
    break;
  case TT_LOCALBROADCAST:
    this->SendMsg(MM_BROADCASTMSG, BROADCAST_NAMED_LOCAL, 0, 0, 0);
    break;
  case TT_NAMELESS_BROADCAST:
    this->SendMsg(MM_BROADCASTMSG, BROADCAST_NAMELESS, 0, 0, 0);
    break;
  case TT_NAMELESS_LOCALBROADCAST:
    this->SendMsg(MM_BROADCASTMSG, BROADCAST_NAMELESS_LOCAL, 0, 0, 0);
    break;
  case TT_NAMELESS_BLUEBROADCAST:
    this->SendMsg(MM_BROADCASTMSG, BROADCAST_NAMELESS_BLUE, 0, 0, 0);
    break;
  case TT_NAMELESS_BLUELOCALBROADCAST:
    this->SendMsg(MM_BROADCASTMSG, BROADCAST_NAMELESS_BLUE_LOCAL, 0, 0, 0);
    break;
  case TT_REQ_NUM_USER:
    this->SendMsg(MM_REQ_NUM_USER, 0, 0, 0, 0);
    break;
  case TT_HOMUN_WAIT:
    this->SendMsg(MM_HOMUN_WAIT, 0, 0, 0, 0);
    break;
  case TT_EX_HI: {
    char text[256];
    if (std::strcmp(parts[0].c_str(), "") == 0) {
      g_session.HiFriends(nullptr);
      std::sprintf(text, "[ To Friends ] : (Hi) *^_^*");
    } else {
      std::string copy;
      char* message = const_cast<char*>(g_windowMgr.ChatInputText());
      copy = message;
      g_session.HiFriends(message);
      if (g_serviceType == ServiceKorea) {
        std::sprintf(text, "[ To Friends ] : (Hi) %s", copy.c_str());
      } else {
        std::sprintf(text, "[ To Friends ] : (Hi) %s%s", g_serverLanguage->Prefix(false), copy.c_str());
      }
    }
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x1EFFFF, 0, 0, 0);
    break;
  }
  case TT_LEVEL:
    for (int count = 32; count != 0; --count) {
      this->SendMsg(MM_ITEM_CREATE, reinterpret_cast<int>("LEVEL"), 0, 0, 0);
    }
    break;
  case TT_SP:
    for (int count = 5; count != 0; --count) {
      this->SendMsg(MM_ITEM_CREATE, reinterpret_cast<int>("SPPOINT"), 0, 0, 0);
      this->SendMsg(MM_ITEM_CREATE, reinterpret_cast<int>("JOBLEVEL"), 0, 0, 0);
    }
    break;
  case TT_RANDOM_LOADING_SCREEN_ON_OFF: {
    const char* text;
    if (g_session.m_randomLoadingScreen) {
      g_session.m_randomLoadingScreen = false;
      text = "RANDOM LOADING SCREEN ON";
    } else {
      g_session.m_randomLoadingScreen = true;
      text = "RANDOM LOADING SCREEN OFF";
    }
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6E96FF, 0, 0, 0);
    break;
  }
  case TT_SET1_ON_OFF:
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_SKILLFAIL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_BOLD_NAME_TYPE_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_NOCTRL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_WINDOW_SNAP_ON_OFF, 0, 0, 0);
    break;
  case TT_SET2_ON_OFF:
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_SKILLFAIL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_BOLD_NAME_TYPE_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_NOCTRL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_QUICKSPELL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_QUICKSPELL2_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_WINDOW_SNAP_ON_OFF, 0, 0, 0);
    break;
  case TT_SET3_ON_OFF:
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_SKILLFAIL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_BOLD_NAME_TYPE_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_NOCTRL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_WINDOW_SNAP_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_LOGINOUT_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_BATTLE_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_SHOPPING_ON_OFF, 0, 0, 0);
    break;
  case TT_QUICKSPELL3_ON_OFF:
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_QUICKSPELL_ON_OFF, 0, 0, 0);
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_QUICKSPELL2_ON_OFF, 0, 0, 0);
    break;
  case TT_SKILLFAIL_ON_OFF:
    g_serviceOptions.Set(TT_SKILLFAIL_ON_OFF, !g_serviceOptions.Get(TT_SKILLFAIL_ON_OFF));
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(g_serviceOptions.Get(TT_SKILLFAIL_ON_OFF) ? MSI_SKILLFAIL_ON : MSI_SKILLFAIL_OFF)), 0x64FFFF, 0, 0, 0);
    break;
  case TT_LOGINOUT_ON_OFF:
    g_serviceOptions.Set(TT_LOGINOUT_ON_OFF, !g_serviceOptions.Get(TT_LOGINOUT_ON_OFF));
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(g_serviceOptions.Get(TT_LOGINOUT_ON_OFF) ? MSI_LOGINOUT_ON : MSI_LOGINOUT_OFF)), 0x64FFFF, 0, 0, 0);
    g_windowMgr.RefreshGameSettings();
    break;
  case TT_BATTLE_ON_OFF:
    g_windowMgr.chatModeChanged = g_windowMgr.chatModeChanged == 0;
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    if (g_windowMgr.chatModeChanged) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BATTLE_ON)), 0x64FFFF, 0, 0, 0);
    } else {
      if (!g_windowMgr.inputSuggestionsEnabled) {
        ChatWindow()->ToggleInput();
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BATTLE_OFF)), 0x64FFFF, 0, 0, 0);
    }
    break;
  case TT_BATTLECHAT_ON_OFF: {
    g_session.battleChat = 1 - g_session.battleChat;
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    const char* text = LookupMessage(g_session.battleChat ? MSI_BATTLECHAT_ON : MSI_BATTLECHAT_OFF);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x64FFFF, 0, 0, 0);
    break;
  }
  case TT_AUTO_MSG_ON_OFF:
    g_session.m_autoReplyEnabled = !g_session.m_autoReplyEnabled;
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    if (g_session.m_autoReplyEnabled) {
      g_windowMgr.EnsureWindow(WID_AUTOMESSAGEWND);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_AUTO_MSG_OFF)), 0x64FFFF, 0, 0, 0);
    }
    break;
  case TT_TRACEAI_ON_OFF:
    g_session.m_traceAi = g_session.m_traceAi == 0;
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    if (g_session.m_traceAi != 0) {
      char path[256];
      GetCurrentDirectoryA(sizeof(path), path);
      char* data = std::strstr(path, "\\data");
      if (data) {
        std::memcpy(path, path, data - path);
      }
      std::strcat(path, "\\TraceAI.txt");
      CFile file;
      file.Open(path, 0x1001, true, false);
      file.Write("", 0);
      file.Close();
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TRACE_AI_ON)), 0x64FFFF, 0, 0, 0);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TRACE_AI_OFF)), 0x64FFFF, 0, 0, 0);
    }
    break;
  case TT_VOLUME: {
    const int volume = std::atoi(parts[0].c_str());
    g_soundMgr->SetSampleVolume(volume);
    g_soundMgr->Set3DVolume(volume);
    char text[120];
    std::sprintf(text, "%s %d", LookupMessage(MSI_VOLUME_OF_SOUND), volume);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x64FFFF, 0, 0, 0);
    g_windowMgr.RefreshGameSettings();
    break;
  }
  case TT_BVOLUME: {
    const int volume = std::atoi(parts[0].c_str());
    g_soundMgr->SetVolume(volume);
    CSoundMgr* soundMgr = g_soundMgr;
    soundMgr->SetTargetVolume(soundMgr->Volume());
    char text[120];
    std::sprintf(text, "%s %d", LookupMessage(MSI_VOLUME_OF_BGM), volume);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x64FFFF, 0, 0, 0);
    g_windowMgr.RefreshGameSettings();
    break;
  }
  case TT_EFFECT_SOUND_ON_OFF:
    g_serviceOptions.Set(TT_EFFECT_SOUND_ON_OFF, !g_serviceOptions.Get(TT_EFFECT_SOUND_ON_OFF));
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(g_serviceOptions.Get(TT_EFFECT_SOUND_ON_OFF) ? MSI_SOUND_ON : MSI_SOUND_OFF)), 0x64FFFF, 0, 0, 0);
    if (g_serviceOptions.Get(TT_EFFECT_SOUND_ON_OFF)) {
      g_soundMgr->tingOnly = 0;
    }
    g_windowMgr.RefreshGameSettings();
    break;
  case TT_TINGONLY_ON_OFF: {
    g_soundMgr->tingOnly = g_soundMgr->tingOnly == 0;
    const char* text = LookupMessage(g_soundMgr->tingOnly ? MSI_TINGONLY_ON : MSI_TINGONLY_OFF);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x64FFFF, 0, 0, 0);
    break;
  }
  case TT_FRAMESKIP_ON_OFF: {
    g_frameskip = 1 - g_frameskip;
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    const char* text = LookupMessage(g_frameskip ? MSI_FRAME_SKIP_ON : MSI_FRAME_SKIP_OFF);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x64FFFF, 0, 0, 0);
    break;
  }
  case TT_MUSIC_ON_OFF:
    g_serviceOptions.Set(TT_MUSIC_ON_OFF, !g_serviceOptions.Get(TT_MUSIC_ON_OFF));
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(g_serviceOptions.Get(TT_MUSIC_ON_OFF) ? MSI_BGM_ON : MSI_BGM_OFF)), 0x64FFFF, 0, 0, 0);
    if (g_serviceOptions.Get(TT_MUSIC_ON_OFF)) {
      g_soundMgr->PlayStream(nullptr, 0, false);
    } else {
      g_soundMgr->StopStreams();
    }
    g_windowMgr.RefreshGameSettings();
    break;
  case TT_DISCONNECT_CHARACTER:
    this->SendMsg(MM_DISCONNECT_CHARACTER, 0, 0, 0, 0);
    break;
  case TT_DISCONNECT_ALL_CHARACTER:
    this->SendMsg(MM_DISCONNECT_ALL_CHARACTER, 0, 0, 0, 0);
    break;
  case TT_REQ_BREAK_GUILD:
    this->SendMsg(MM_REQ_DISORGANIZE_GUILD, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_MAKE_GUILD:
    this->SendMsg(MM_REQ_MAKE_GUILD, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_MAKE_GROUP:
    this->SendMsg(MM_MAKE_GROUP, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_SEEK_PARTY:
    this->SendMsg(MM_OPEN_SEEKPARTY_MEMBER, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_RECRUIT:
    this->SendMsg(MM_OPEN_SEEKPARTY_LIST, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_ITEM_CREATE:
    this->SendMsg(MM_ITEM_CREATE, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_MOVETO_MAP:
    this->SendMsg(MM_MOVETO_MAP, reinterpret_cast<int>(parts[0].c_str()), std::atoi(parts[1].c_str()), std::atoi(parts[2].c_str()), 0);
    break;
  case TT_REMOVE:
    this->SendMsg(MM_REMOVE_TO_AID, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_SHIFT:
    this->SendMsg(MM_SHIFT_TO_GID, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_RECALL_AID:
    this->SendMsg(MM_RECALL_AID, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_RECALL_GID:
    this->SendMsg(MM_RECALL_GID, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_CHECK_ID:
    this->SendMsg(MM_CHECK_ID, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_RC_ID:
    this->SendMsg(MM_RC_ID, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_BILLING_INFO:
    this->SendMsg(MM_BILLING_INFO, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_PK: {
    std::string value(parts[0].c_str());
    LowercaseText(value);
    if (value == "off" || value == "on") {
      const int enabled = value == "off" ? 0 : 1;
      this->SendMsg(MM_PKMODE_CHANGE, enabled, 0, 0, 0);
    }
    break;
  }
  case TT_REQ_EXPEL_GROUP_MEMBER:
    this->SendMsg(MM_REQ_EXPEL_GROUP_MEMBER, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_EXCHANGE_ITEM: {
    const std::uint32_t id = this->nameCard.FindId(parts[0].c_str());
    if (id != 0) {
      this->SendMsg(MM_REQ_EXCHANGE_ITEM, id, 0, 0, 0);
    }
    break;
  }
  case TT_OPEN_TIP:
    if (!g_windowMgr.CloseWindow(WID_TIPBOXWND)) {
      g_windowMgr.EnsureWindow(WID_TIPBOXWND);
    }
    break;
  case TT_REQ_EMOTION_SURPRISE:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SURPRISE"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_QUESTION:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_QUESTION"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_DELIGHT:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_DELIGHT"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_THROB:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_THROB"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SWEAT:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SWEAT"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_AHA:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_AHA"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_FRET:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_FRET"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ANGER:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ANGER"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_MONEY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_MONEY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_THINK:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_THINK"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SCISSOR:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SCISSOR"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ROCK:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ROCK"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_WRAP:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_WRAP"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_BIGTHROB:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_BIGTHROB"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_THANKS:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_THANKS"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_KEK:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_KEK"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SORRY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SORRY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SMILE:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SMILE"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_PROFUSELY_SWEAT:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_PROFUSELY_SWEAT"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SCRATCH:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SCRATCH"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_BEST:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_BEST"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_STARE_ABOUT:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_STARE_ABOUT"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_HUK:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_HUK"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_O:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_O"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_X:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_X"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_HELP:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_HELP"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_GO:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_GO"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_CRY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_CRY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_KIK:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_KIK"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_CHUP:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_CHUP"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_CHUPCHUP:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_CHUPCHUP"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_HNG:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_HNG"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_OK:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_OK"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_STARE:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_STARE"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_HUNGRY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_HUNGRY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_COOL:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_COOL"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_MERONG:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_MERONG"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SHY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SHY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_GOODBOY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_GOODBOY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SPTIME:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SPTIME"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SEXY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SEXY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_COMEON:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_COMEON"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SLEEPY:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SLEEPY"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_CONGRATULATION:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_CONGRATULATION"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_HPTIME:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_HPTIME"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SPARK:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SPARK"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_CONFUSE:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_CONFUSE"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_OHNO:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_OHNO"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_HUM:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_HUM"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_BLABLA:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_BLABLA"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_OTL:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_OTL"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_LUV:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_LUV"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_MOBILE:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_MOBILE"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_MAIL:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_MAIL"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ANTENNA0:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ANTENNA0"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ANTENNA1:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ANTENNA1"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ANTENNA2:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ANTENNA2"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ANTENNA3:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ANTENNA3"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_HUM2:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_HUM2"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ABS:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ABS"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_OOPS:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_OOPS"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_SPIT:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_SPIT"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_ENE:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_ENE"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_PANIC:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_PANIC"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_WHISP:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_WHISP"), 0, 0, 0);
    break;
  case TT_REQ_EMOTION_DICE:
    this->SendMsg(MM_CASH_EMOTION, reinterpret_cast<int>("ET_DICE1"), 0, 0, 0);
    break;
  case TT_SHOW_EMOTIONLIST: {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NEW_EMOTION_LIST)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_BIGTHROB)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_THANKS)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_KEK)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_SORRY)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_SMILE)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_PROFUSELY_SWEAT)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_SCRATCH)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_BEST)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_STARE_ABOUT)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_HUK)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_O)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_X)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_HELP)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_GO)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_CRY)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_KIK)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_CHUP)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_CHUPCHUP)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_HNG)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_OK)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_STARE)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_HUNGRY)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_COOL)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_MERONG)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_SHY)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_GOODBOY)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_SPTIME)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_SEXY)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_COMEON)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_SLEEPY)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_CONGRATULATION)), 0xFFFF64, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EMOTION_HPTIME)), 0xFFFF64, 0, 0, 0);
    break;
  }
  case TT_REQ_RESETSTATE:
    this->SendMsg(MM_RESET_PARAMETER, 0, 0, 0, 0);
    break;
  case TT_REQ_RESETSKILL:
    this->SendMsg(MM_RESET_SKILL, std::atoi(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_CHANGE_MAPTYPE:
    this->SendMsg(MM_REQ_CHANGE_MAPTYPE, std::atoi(parts[0].c_str()), std::atoi(parts[1].c_str()), std::atoi(parts[2].c_str()), 0);
    break;
  case TT_HIDE: {
    std::uint32_t flags = g_session.m_jobFlags;
    if (IsCloaking(flags)) {
      ClearMemberFlags(&flags);
    } else {
      SetMemberFlags(&flags);
    }
    this->SendMsg(MM_CHANGE_EFFECTSTATE, EFFECTSTATE_SPECIALHIDING, 0, 0, 0);
    break;
  }
  case TT_COPY_NAME:
    if (IsAdminAccount(g_session.m_aid)) {
      const unsigned char enabled = this->bossAlarmAndCopyNameFlags[1];
      this->bossAlarmAndCopyNameFlags[1] = enabled == 0;
      if (enabled == 0) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("Copy_Name_On!!"), 0x64FFFF, 0, 0, 0);
      } else {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("Copy_Name_Off!!"), 0x64FFFF, 0, 0, 0);
      }
    }
    break;
  case TT_REQ_ACCEPT_INVITE_PARTY:
  case TT_REQ_REFUSE_INVITE_PARTY: {
    TalkConfigPacket packet;
    packet.id = ID_CZ_PARTY_CONFIG;
    packet.value = talkType != TT_REQ_ACCEPT_INVITE_PARTY;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_REQ_INVITE_PARTY:
    this->SendMsg(MM_REQ_JOIN_GROUP, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_INVITE_GUILD:
    this->SendMsg(MM_REQ_JOIN_GUILD2, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_REQ_OPEN_EQUIPEDITEM_ONOFF:
    this->SendMsg(MM_OPEN_EQUIPEDITEM_CHANGE, g_session.m_allowEquipView == 0, 0, 0, 0);
    break;
  case TT_SHOW_WEB_ADDRESSBAR: {
    CWebBrowser* browser = g_windowMgr.activeBrowser;
    if (browser) {
      browser->ShowAuxiliary(browser->auxiliaryVisible == 0);
    }
    break;
  }
  case TT_WEB_BROWSER: {
    CWebBrowser* browser = g_windowMgr.EnsureSpecialBrowser(g_renderer->viewport.width, g_renderer->viewport.height);
    if (browser) {
      browser->Navigate(parts[0].c_str());
    }
    break;
  }
  case TT_NAVIGATION: {
    const NaviCell cell = g_navigationManager.ParseCell(parts[1].c_str());
    if (cell.x == -1 || cell.y == -1) {
      g_navigationManager.ShowRouteResult(-100, 1);
      break;
    }
    g_navigationManager.StartNavigation(parts[0], 0, 5, true, cell.x, cell.y, 0x3EA);
    break;
  }
  case TT_NAVIGATION2: {
    const NaviCell cell = g_navigationManager.ParseCell(parts[1].c_str());
    if (cell.x == -1 || cell.y == -1) {
      g_navigationManager.ShowRouteResult(-100, 1);
      break;
    }
    bool third = false;
    bool second = false;
    bool first = false;
    if (!g_navigationManager.ParseFlags(parts[2].c_str(), &first, &second, &third)) {
      g_navigationManager.ShowRouteResult(-100, 1);
      break;
    }
    unsigned char mode = 0;
    if (second) {
      mode = 1;
    }
    if (first) {
      mode += 2;
    }
    if (third) {
      mode += 4;
    }
    g_navigationManager.StartNavigation(parts[0], 0, mode, true, cell.x, cell.y, 0x3EA);
    break;
  }
  case TT_NAVIGATION3:
    g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
    break;
  case TT_SHOW_BUILD_INFO: {
    char text[1024];
    std::memset(text, 0, sizeof(text));
    sprintf_s(text, sizeof(text), "build : %s - %s", "Feb 11 2026", "10:22:12");
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, 0, 0, 0);
    sprintf_s(text, sizeof(text), "ver : %d.%d.%d", 14, 2, 3);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, 0, 0, 0);
    sprintf_s(text, sizeof(text), "s/n : %s", "XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX");
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, 0, 0, 0);
    _snprintf_s(text, _TRUNCATE, "verification : %s", "XXXXXXX");
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, 0, 0, 0);
    break;
  }
  case TT_CLAN_CHAT:
    g_windowMgr.SetChatInputText(parts[0].c_str());
    this->SendMsg(MM_CHAT_CLAN, 0, 0, 0, 0);
    break;
  case TT_SHOW_CASHSHOP_BTN_ON_OFF: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_NCASH_CALLWND);
    if (window) {
      g_serviceOptions.Set(TT_SHOW_CASHSHOP_BTN_ON_OFF, !g_serviceOptions.Get(TT_SHOW_CASHSHOP_BTN_ON_OFF));
      window->Show(g_serviceOptions.Get(TT_SHOW_CASHSHOP_BTN_ON_OFF));
    }
    break;
  }
  case TT_SHOW_GOLDPCCAFE_ON_OFF: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_MILEAGEWND);
    if (window) {
      g_serviceOptions.Set(TT_SHOW_GOLDPCCAFE_ON_OFF, !g_serviceOptions.Get(TT_SHOW_GOLDPCCAFE_ON_OFF));
      window->Show(g_serviceOptions.Get(TT_SHOW_GOLDPCCAFE_ON_OFF));
    }
    break;
  }
  case TT_SHOW_ROULETTE_BTN_ON_OFF: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_OPENROULLETTEWND);
    if (window) {
      g_serviceOptions.Set(TT_SHOW_ROULETTE_BTN_ON_OFF, !g_serviceOptions.Get(TT_SHOW_ROULETTE_BTN_ON_OFF));
      window->Show(g_serviceOptions.Get(TT_SHOW_ROULETTE_BTN_ON_OFF));
    }
    break;
  }
  case TT_MACRO_REGISTER: {
    TalkConfigPacket packet;
    packet.id = ID_CZ_UI_OPEN;
    packet.value = CZ_UI_OPEN_MACRO_REGISTER;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_MACRO_PREVIEW: {
    TalkIntPacket packet;
    packet.id = ID_CZ_REQ_PREVIEW_MACRO_DETECTOR;
    packet.value = std::atoi(parts[0].c_str());
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_MACRO_DETECTOR: {
    TalkConfigPacket packet;
    packet.id = ID_CZ_UI_OPEN;
    packet.value = CZ_UI_OPEN_MACRO_DETECTOR;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_VIEW_CAMERAINFO_ON_OFF: {
    TalkCameraPacket packet{};
    packet.id = ID_CZ_VIEW_CAMERAINFO;
    packet.action = 1;
    GetRagConnection().Send(sizeof(packet), &packet);
    break;
  }
  case TT_SET_CAMERA: {
    CView* camera = this->camera;
    if (camera == nullptr) {
      break;
    }
    TalkCameraPacket packet;
    packet.id = ID_CZ_VIEW_CAMERAINFO;
    packet.action = 0;
    packet.view.range = camera->camera.distance;
    packet.view.rotation = camera->camera.yaw;
    packet.view.latitude = camera->camera.pitch;
    if (parts[0].find("range", 0) != std::string::npos) {
      packet.view.range = static_cast<float>(std::atof(parts[1].c_str()));
    } else if (parts[0].find("rotation", 0) != std::string::npos) {
      packet.view.rotation = static_cast<float>(std::atof(parts[1].c_str()));
    } else if (parts[0].find("latitude", 0) != std::string::npos) {
      packet.view.latitude = static_cast<float>(std::atof(parts[1].c_str()));
    } else {
      packet.view.range = static_cast<float>(std::atof(parts[0].c_str()));
      packet.view.rotation = static_cast<float>(std::atof(parts[1].c_str()));
      packet.view.latitude = static_cast<float>(std::atof(parts[2].c_str()));
    }
    GetRagConnection().Send(sizeof(packet), &packet);
    break;
  }
  case TT_RESET_COOLTIME: {
    TalkCommandPacket packet;
    packet.id = ID_CZ_CMD_RESETCOOLTIME;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_EMBLEM_FRAME_ON_OFF:
    g_serviceOptions.Set(TT_EMBLEM_FRAME_ON_OFF, !g_serviceOptions.Get(TT_EMBLEM_FRAME_ON_OFF));
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(g_serviceOptions.Get(TT_EMBLEM_FRAME_ON_OFF) ? MSI_EMBLEM_FRAME_DRAW_ON : MSI_EMBLEM_FRAME_DRAW_OFF)), 0x64FFFF, 0, 0, 0);
    g_windowMgr.RefreshGameSettings();
    break;
  case TT_PRISON_USER:
    this->SendMsg(MM_PRISON_USER, reinterpret_cast<int>(parts[0].c_str()), 0, 0, 0);
    break;
  case TT_OPEN_ACCOUNT_LIMITED_TOOL:
    this->SendMsg(MM_OPEN_ACCOUNT_LIMITED_TOOL, 0, 0, 0, 0);
    break;
  case TT_ADVEN_PARTY_BOARD:
    if (!g_windowMgr.CloseWindow(WID_ADVENPARTYBOARDWND)) {
      g_windowMgr.EnsureWindow(WID_ADVENPARTYBOARDWND);
    }
    break;
  case TT_REMOVE_ON: {
    TalkSelectPacket packet;
    packet.id = ID_CZ_MACRO_CHECK_REMOVE_CHEAT;
    packet.enabled = 1;
    packet.value = std::atoi(parts[0].c_str());
    packet.option = static_cast<unsigned char>(std::atoi(parts[1].c_str()));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_REMOVE_OFF: {
    TalkSelectPacket packet;
    packet.id = ID_CZ_MACRO_CHECK_REMOVE_CHEAT;
    packet.enabled = 0;
    packet.value = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_MACRO_CHECKER_MAP: {
    TalkNamePacket packet;
    packet.id = ID_CZ_GM_CHECKER;
    strncpy_s(packet.name, sizeof(packet.name), parts[0].c_str(), _TRUNCATE);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case TT_PROBABILITY_TEST: {
    this->recordItemPickups = this->recordItemPickups == 0;
    const std::string server("Dev");
    if (g_serviceMode == ServerPrimary && server.compare(g_session.m_launchServerName) != 0) {
      break;
    }

    SYSTEMTIME time;
    GetLocalTime(&time);
    if (this->recordItemPickups == 1) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("확률 로그 시작"), 0x64FFFF, 0, 0, 0);
      std::string name(FormatString("ProbabilityLog(%02d-%02d-%02d).txt", time.wYear, time.wMonth, time.wDay));
      FILE* file = std::fopen(name.c_str(), "a");
      if (file) {
        std::fprintf(file, "시작 : %02d-%02d-%02d %02d:%02d:%02d \n", time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
      }
      std::fclose(file);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("확률 로그 끝"), 0x64FFFF, 0, 0, 0);
      std::string name(FormatString("ProbabilityLog(%02d-%02d-%02d).txt", time.wYear, time.wMonth, time.wDay));
      FILE* file = std::fopen(name.c_str(), "a");
      if (file) {
        for (std::pair<int, int> entry : this->itemPickupCounts) {
          ITEM_INFO item;
          item.SetItemId(entry.first);
          item.identified = 1;
          std::string line = std::format("ID : {}, {}, {}개 \n", entry.first, item.DisplayName(0).c_str(), entry.second);
          std::fprintf(file, line.c_str());
        }
        std::fprintf(file, "끝 : %02d-%02d-%02d %02d:%02d:%02d \n\n", time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
        std::fclose(file);
      }
      this->itemPickupCounts.clear();
    }
    break;
  }
  case TT_STAT:
  case TT_IS_REDCELL:
  case TT_SIYEON_STATUS:
  case TT_REQ_HUNTING:
  case TT_MINIGAME_ON_OFF:
  case TT_PROCESS_AFFINITY:
  case TT_GPK_DYNCODE_RELOAD:
    break;
  default:
    Singleton<CGameSettingsMgr>::GetInstance()->ToggleOption(talkType);
    break;
  }
}

// INLINED
static __forceinline void FormatArrowTooltip(std::string& extra, std::uint32_t& color) {
  ITEM_INFO item = g_session.LookupClientItemByIdentity(g_session.equippedArrowIndex);
  if (item.itemIndex > 0) {
    extra = static_cast<const std::string&>(FormatOwnedString("%s : %d", item.DisplayName(0).c_str(), item.quantity));
    color = 0xFABEBE;
  }
}

// INLINED
static __forceinline void FormatOverheatTooltip(std::string& extra) {
  if (timeGetTime() - g_session.overheatTick > 10000) {
    g_session.overheatLimitPoint = 0;
  } else if (g_session.overheatLimitPoint != 0) {
    extra = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_OVERHEAT_LIMIT_POINT), g_session.overheatLimitPoint));
  }
}

// OFFSET: 0x00CFE510
// FUNCTION: fn_21434
void CGameMode::ProcessStatusIconTooltip(int x, int y) {
  if (this->statusIconTooltip) {
    this->statusIconTooltip->Show(WINDOW_HIDDEN);
  }

  if (g_activeSkillEffects.begin() == g_activeSkillEffects.end()) {
    return;
  }

  const int count = static_cast<int>(g_activeSkillEffects.end() - g_activeSkillEffects.begin());
  const int rows = (g_renderer->viewport.height - 169) / 35;
  const int columns = count / rows + (count % rows != 0 ? 1 : 0);
  const int right = g_renderer->viewport.width - 18;
  if (right - columns * 45 + 15 > x || x > right || y < 168 || y > rows * 35 + 168) {
    this->hoveredStatusIconId = -1;
    return;
  }

  const int dx = right - x;
  const int column = dx / 45;
  const int columnEdge = (column + (dx != column * 45 ? 1 : 0)) * 45;
  if (columnEdge - 15 < dx && dx < columnEdge) {
    return;
  }

  const int dy = y - 168;
  const int row = dy / 35;
  const int rowEdge = (row + (dy != row * 35 ? 1 : 0)) * 35;
  if (rowEdge - 5 < dy && dy < rowEdge) {
    return;
  }

  const int slot = column * rows + row;
  if (slot >= count) {
    return;
  }

  const int id = g_session.m_statusIconIds[slot];
  if (id == -1) {
    this->hoveredStatusIconId = -1;
    if (this->statusIconTooltip) {
      this->statusIconTooltip->SetText(" ", 35);
    }
    return;
  }

  int hasLimit = 0;
  int limitLine = -1;
  g_session.m_hotkeyScript->Call("GetTimeLimitInfo", "d>dd", id, &hasLimit, &limitLine);
  std::string timeText;
  int activeId = id;
  if (hasLimit != 0) {
    timeText = this->GetActiveSkillEffectTimeText(id, &activeId);
  }

  if (this->hoveredStatusIconId == id && this->statusIconTooltip && id != EFST_OVERHEAT && id != EFST_CLIENT_ONLY_EQUIP_ARROW) {
    if (this->statusIconTooltip->GetLine(0).size() != 0) {
      this->statusIconTooltip->Show(WINDOW_VISIBLE);
    }
  } else {
    if (!this->statusIconTooltip) {
      this->statusIconTooltip = new UITransBalloonText();
      this->statusIconTooltip->SetSize(50, 50);
      g_windowMgr.AddRendered(this->statusIconTooltip);
      this->statusIconTooltip->SetFontHeight(11);
      this->statusIconTooltip->m_borderColor = 0xC0C0C0;
    } else {
      this->statusIconTooltip->SetText(" ", 35);
    }

    int line = 1;
    std::string extra;
    std::uint32_t color = 0;
    switch (id) {
    case EFST_CLIENT_ONLY_EQUIP_ARROW:
      FormatArrowTooltip(extra, color);
      if (extra.size() != 0) {
        this->statusIconTooltip->SetLine(extra.c_str(), color);
      }
      break;
    default:
      for (;;) {
        const char* text = nullptr;
        int red = 0;
        int green = 0;
        int blue = 0;
        if (!g_session.m_hotkeyScript->Call("GetStateIconDescript", "dd>sddd", activeId, line, &text, &red, &green, &blue)) {
          continue;
        }

        std::string description(text);
        if (description.size() == 0) {
          break;
        }

        if (line == limitLine) {
          description = static_cast<const std::string&>(FormatOwnedString(description.c_str(), timeText.c_str()));
        }

        const std::uint32_t lineColor = RGB(red, green, blue);
        if (line == 1 || this->statusIconTooltip->GetLine(0) == " ") {
          this->statusIconTooltip->SetLine(description.c_str(), lineColor);
        } else {
          this->statusIconTooltip->AddLine(description.c_str(), lineColor);
        }
        ++line;
      }

      if (id == EFST_OVERHEAT) {
        FormatOverheatTooltip(extra);
        if (extra.size() != 0) {
          this->statusIconTooltip->AddLine(extra.c_str(), 0);
        }
      }
      break;
    }

    if (this->statusIconTooltip->GetLine(0) != " ") {
      this->statusIconTooltip->Show(WINDOW_VISIBLE);
      const int left = right - 30 - (slot / rows) * 45 - this->statusIconTooltip->geometry.width;
      int top = (slot % rows) * 35 + 171;
      if (top + this->statusIconTooltip->geometry.height > g_renderer->viewport.height) {
        top = g_renderer->viewport.height - this->statusIconTooltip->geometry.height;
      }
      this->statusIconTooltip->Move(left, top);
    }

    this->hoveredStatusIconId = id;
  }

  if (hasLimit != 0 && timeText.size() != 0 && limitLine != -1 && this->statusIconTooltip) {
    const char* text = nullptr;
    if (g_session.m_hotkeyScript->Call("GetStateIconDescript", "dd>s", activeId, limitLine, &text)) {
      std::string description(text);
      description = static_cast<const std::string&>(FormatOwnedString(description.c_str(), timeText.c_str()));
      this->statusIconTooltip->ChangeText(description.c_str(), limitLine - 1);
    }
  }
}

// OFFSET: 0x00CD3E90
// FUNCTION: fn_51185
std::vector<char> CGameMode::BuildStoredActorRecord(CGameActor* actor, int unused) {
  CPc* pc = static_cast<CPc*>(actor);
  std::vector<char> record;
  record.resize(sizeof(GameModeStoredRecord00DA), 0);
  auto* stored = reinterpret_cast<GameModeStoredRecord00DA*>(record.data());
  stored->aid = actor->render.accountId;
  stored->job = actor->GetEffectiveJob(-1);
  stored->sex = static_cast<unsigned char>(actor->sex);
  stored->cellX = static_cast<std::uint16_t>(actor->movementState[5]);
  stored->cellY = static_cast<std::uint16_t>(actor->destCellY);
  stored->head = static_cast<std::uint16_t>(pc->head);
  stored->weapon = actor->GetWeapon();
  stored->accessory = static_cast<std::uint16_t>(pc->accessory);
  stored->accessory2 = static_cast<std::uint16_t>(pc->accessory2);
  stored->accessory3 = static_cast<std::uint16_t>(pc->accessory3);
  stored->headPalette = static_cast<std::uint16_t>(pc->headPalette);
  stored->bodyPalette = static_cast<std::uint16_t>(actor->render.bodyPalette);
  stored->robe = static_cast<std::uint16_t>(pc->robe);
  stored->bodyCostume = static_cast<std::uint16_t>(actor->GetBodyCostume());
  {
    std::string name = this->nameCard.Name(actor->render.accountId);
    std::memcpy(stored->text, name.c_str(), sizeof(stored->text));
  }
  return record;
}

// OFFSET: 0x00CEBA00
// FUNCTION: fn_51189
int CGameMode::ReadReplaySkillEffects(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return 0xFFFFFFFFu;
  }

  ReplayTaggedRecordHeader header;
  g_activeSkillEffects.erase(g_activeSkillEffects.begin(), g_activeSkillEffects.end());
  unsigned offset = 6;
  header.Clear();
  header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data());
  if (REPLAY_CHUNK_ACTIVE_SKILL_EFFECTS_BEGIN != header.id) {
    return 0xFFFFFFFFu;
  }

  while (data.size() > offset) {
    header.Clear();
    header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(&*(data.begin() + offset));
    offset += 6;

    switch (header.id) {
    case REPLAY_CHUNK_ACTIVE_SKILL_EFFECTS_END:
      g_statusRefreshSuppressed = 1;
      return offset;
    case REPLAY_CHUNK_ACTIVE_SKILL_EFFECTS_EFFECT: {
      ActiveSkillEffect effect;
      std::memcpy(&effect, &*(data.begin() + offset), header.bytes);
      offset += header.bytes;
      if (effect.expiration != 999999) {
        g_cooldownOwner->Register(effect.id, effect.totalDuration, effect.expiration - effect.remainingDuration, effect.totalDuration - effect.remainingDuration);
      }
      g_activeSkillEffects.push_back(effect);
      break;
    }
    default:
      offset += header.bytes;
      break;
    }
  }

  g_statusRefreshSuppressed = 1;
  return offset;
}

// OFFSET: 0x00CEFBE0
// FUNCTION: fn_51191
int CGameMode::CanDropItem() {
  if (this->isOnQuest == 0 && !g_windowMgr.LookupWindow(WID_EXCHANGEUI) && !g_windowMgr.equipWnd && !g_windowMgr.itemStoreWnd && !g_windowMgr.rodexComposeWnd &&
      !g_windowMgr.LookupWindow(WID_LAPINEBOXWND) && !g_windowMgr.LookupWindow(WID_LAPINEUPGRADEBOXWND) && !g_windowMgr.LookupWindow(WID_REFININGWND) &&
      !g_windowMgr.LookupWindow(WID_SWAPEQUIPMENTWND) && !g_windowMgr.LookupWindow(WID_BARTERMARKETWND) && !g_windowMgr.LookupWindow(WID_GRADEENCHANTWND)) {
    return 1;
  }

  return 0;
}

// OFFSET: 0x00CDEE90
// FUNCTION: fn_51187
void CGameMode::QuitOnConnectionLoss(int connected) {
  if (connected == 0 && this->connectionReady == 0 && !g_windowMgr.HasModalWindow()) {
    g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), 0, true, false, 0, "메시지", 280, 120, 0);
    this->SendMsg(MM_QUIT, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D07890
// FUNCTION: fn_51196
void CGameMode::ShowMonsterTalk(CGameActor* actor, int job, int event, int skill, std::uint32_t aid) {
  char text[256];
  g_session.GetMonsterTalkText(job, event, skill, text, aid);
  if (std::strcmp(text, "") != 0) {
    actor->SendMsg(nullptr, AM_CHAT, reinterpret_cast<int>(text), 0, 0, 0, 0, 0);
    if (!g_serviceOptions.Get(TT_NOTALKMSG_ON_OFF) && !g_serviceOptions.Get(TT_NOTALKMSG2_ON_OFF)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFAFAFA, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00CF0720
// FUNCTION: fn_51192
void PrintTimedChatTrace(const char* format, ...) {
  SYSTEMTIME time;
  GetLocalTime(&time);
  char stamp[1024] = {};
  StringFormat(stamp, sizeof(stamp), static_cast<std::size_t>(-1), "%02d:%04d %02d:%02d:%02d  %03d", 0, 0, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);
  char message[1024] = {};
  va_list arguments;
  va_start(arguments, format);
  _vsnprintf(message, sizeof(message), format, arguments);
  va_end(arguments);
  char text[1024] = {};
  StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), "%s %s", stamp, message);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
}

// OFFSET: 0x00CF0DB0
// FUNCTION: fn_51194
void PrintChatTrace(const char* format, ...) {
  char text[2049] = {};
  va_list arguments;
  va_start(arguments, format);
  _vsnprintf_s(text, _TRUNCATE, format, arguments);
  va_end(arguments);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x6E96FF, 0, 0, 0);
}

#pragma pack(push, 1)
struct WindowCommandPacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint32_t reserved;
  /* 0006 */ WindowId windowId;
  /* 000A */ int command;
  /* 000E */ int argument1;
  /* 0012 */ int argument2;
  /* 0016 */ int argument3;
};
#pragma pack(pop)

// OFFSET: 0x00CE8380
// FUNCTION: fn_51335
void CGameMode::ForwardWindowCommand(WindowCommandPacket* packet) {
  if (packet->command == ID_OK && packet->windowId == WID_MERCHANTSHOPMAKEWND) {
    packet->command = ID_CANCEL;
  }
  if (packet->command == ID_OK && packet->windowId == WID_MERCHANTSHOPMAKEWND_MODE_1) {
    return;
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(packet->windowId)) {
    window->SendMsg(nullptr, UM_COMMAND, packet->command, packet->argument1, packet->argument2, packet->argument3);
  }
}

// OFFSET: 0x00CDBC90
// FUNCTION: fn_51370
void CGameMode::LaunchNumberEffect(const vector3d& position, int value, std::uint32_t color, std::uint32_t masterGid) {
  if (value > 9999) {
    value = 9999;
  }
  if (value < 0) {
    value = 0;
  }

  int digitCount = 1;
  if (value > 999) {
    digitCount = 4;
  } else if (value > 99) {
    digitCount = 3;
  } else if (value > 9) {
    digitCount = 2;
  }

  int digits[4];
  digits[0] = value % 10;
  value /= 10;
  digits[1] = value % 10;
  value /= 10;
  digits[2] = value % 10;
  value /= 10;
  digits[3] = value;

  for (int i = 0; i < digitCount; ++i) {
    CNumEffect* effect = new CNumEffect;
    if (effect) {
      this->scene->objects.push_back(effect);
      effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), digits[i], (digitCount - 1) * 4 - i * 8, 0, 0, 0);
      effect->render.color = color;
      effect->SendMsg(nullptr, AM_SETMASTERGID, masterGid, 0, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00CED500
// FUNCTION: fn_51391
void CGameMode::DrawTimeAttack() {
  if (g_session.m_timeAttackVisible) {
    this->DrawTimeAttackCountdown(g_session.m_timeAttackCountdown, g_session.m_timeAttackMode);
  }
}

// OFFSET: 0x00CED6F0
// FUNCTION: fn_51392
void CGameMode::ClearExpiredSprites() {
  if (timeGetTime() > g_spriteAtlasClearTick) {
    g_spriteAtlasClearTick = timeGetTime() + 15000;
    g_renderer->atlas.ClearExpired();
  }
}

// OFFSET: 0x00CE4570
// FUNCTION: fn_51390
void CGameMode::RefreshRegisteredWindows() {
  if (timeGetTime() > this->windowInvalidateTick + 1000) {
    g_windowMgr.InvalidateRegisteredWindows();
    this->windowInvalidateTick = timeGetTime();
  }
}

// OFFSET: 0x00CED0D0
// FUNCTION: fn_52213
char* CGameMode::MakeTickText(char* output, int length) {
  if (length == 0) {
    length = 4;
  }

  char text[20] = {};
  unsigned int seed = timeGetTime() >> length;
  seed ^= timeGetTime();
  _ltoa(seed, text, 16);
  const int last = static_cast<int>(std::strlen(text)) - 1;
  int position = last;
  for (int index = 0; index < length; ++index) {
    output[index] = position >= 0 ? text[position] : text[last];
    --position;
  }

  output[length - 1] = '\0';
  return output;
}

// OFFSET: 0x00CD3450
// FUNCTION: fn_52214
void CGameMode::RefuseBlockedWhispers() {
  const std::set<std::string>& names = g_whisperBlockMgr->Names();
  std::for_each(names.begin(), names.end(), [this](std::string name) { this->ExecuteTalkType(TT_REQ_WHISPER_PC_EX, &name); });
}

// OFFSET: 0x00CFF300
// FUNCTION: fn_52384
void WriteEnterTraceLog(const char* file, int line, const char* format, ...) {
  char message[0x801];
  std::memset(message, 0, sizeof(message));
  va_list arguments;
  va_start(arguments, format);
  _vsnprintf(message, 0x800, format, arguments);
  va_end(arguments);
  if (std::strrchr(file, '\\') != nullptr) {
    file = std::strrchr(file, '\\');
  }

  std::string path = FormatString("EnterTraceLog(%s).txt", "Feb 11 2026");
  std::FILE* output = std::fopen(path.c_str(), "a");
  if (output != nullptr) {
    SYSTEMTIME time;
    GetLocalTime(&time);
    std::fprintf(
      output, "%-30s(%04d) %02d-%02d-%02d %02d:%02d:%02d.%03d %s\n", file, line, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond,
      time.wMilliseconds, message
    );
    std::fclose(output);
  }
}

// OFFSET: 0x00CFF510
// FUNCTION: fn_52215
void CGameMode::AppendTextFile(const char* name, const char* text, bool stamped) {
  SYSTEMTIME localTime;
  GetLocalTime(&localTime);
  std::uint32_t time = ((localTime.wHour << 8 | static_cast<short>(localTime.wMinute)) << 8) | static_cast<short>(localTime.wSecond);

  CFile file;
  char path[256];
  GetCurrentDirectoryA(sizeof(path), path);
  char* data = std::strstr(path, "\\data");
  int size = 0;
  if (data) {
    std::memcpy(path, path, data - path);
  }
  std::strcat(path, "\\");
  std::strcat(path, name);

  char* buffer;
  if (file.Open(path, 0, true, false)) {
    size = file.GetSize();
    buffer = new char[size];
    file.Read(buffer, size);
    file.Close();
  }

  file.Open(path, 0x1001, true, false);
  if (size) {
    file.Write(buffer, size);
  }

  std::string line = text;
  if (stamped) {
    char stamp[256];
    const int hour = (time >> 16) & 0xFF;
    const int minute = (time >> 8) & 0xFF;
    const int second = time & 0xFF;
    sprintf(stamp, " [%2d : %2d : %2d : %2d] ", hour, minute, second, localTime.wMilliseconds);
    line += stamp;
  }
  line += "\r\n";
  file.Write(line.c_str(), line.size());
  file.Close();
  if (size) {
    delete[] buffer;
  }
}

// OFFSET: 0x00CED720
// FUNCTION: fn_51506
bool CGameMode::ConsumeWheelDelay(std::uint32_t delay) {
  if (timeGetTime() - this->wheelTick > delay) {
    this->wheelTick = timeGetTime();
    return true;
  }
  return false;
}

// OFFSET: 0x00CEFEC0
// FUNCTION: fn_51507
void WriteLogFile(const char* path, const char* file, int line, const char* format, ...) {
  char message[0x801];
  std::memset(message, 0, sizeof(message));
  va_list arguments;
  va_start(arguments, format);
  _vsnprintf(message, 0x800, format, arguments);
  va_end(arguments);
  if (std::strrchr(file, '\\') != nullptr) {
    file = std::strrchr(file, '\\');
  }

  std::FILE* output = std::fopen(path, "a");
  if (output != nullptr) {
    SYSTEMTIME time;
    GetLocalTime(&time);
    std::fprintf(
      output, "%-30s(%04d) %02d-%02d-%02d %02d:%02d:%02d.%03d %s\n", file, line, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond,
      time.wMilliseconds, message
    );
    std::fclose(output);
  }
}

// OFFSET: 0x00CF0860
// FUNCTION: fn_51508
void CrashTestInvalidParameter() {
  char buffer[8];
  sprintf_s(buffer, "%d, %f, %s", 1234, 56.78f, "abcd");
}

// VTABLE: vt_01843
class CrashTestPureVirtualCallBase {
public:
  // INLINED
  CrashTestPureVirtualCallBase() {
    this->Invoke();
  }

  // INLINED
  void Invoke() {
    this->Run();
  }

  virtual void Run() = 0;
};

class CrashTestPureVirtualCallDerived : public CrashTestPureVirtualCallBase {
public:
  // INLINED
  void Run() override {
  }
};

// OFFSET: 0x00CF08B0
// FUNCTION: fn_51509
void CrashTestPureVirtualCall() {
  CrashTestPureVirtualCallDerived object;
}
