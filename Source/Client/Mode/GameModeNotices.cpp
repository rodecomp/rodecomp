#include <atlbase.h>
#include "UI/Chat/UIChatRoomWnd.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Configuration/ServiceEnums.h"
#include <statreg.h>
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/GameModeResultEnums.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Contents/Actors/Skill.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Menu/UIMenuIconWnd.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Stove/StoveMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Item.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/ClientState.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/Events/RouletteMgr.h"
#include "Contents/Schedule/CaptchaUploadSchedule.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "File/ShortcutFilename.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/NoticeEnums.h"
#include "Render/Renderer.h"
#include "Resource/World/TerrainResource.h"
#include "UI/Dialogs/AccountLimitedOperation.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"
#include "UI/CashShop/UICashShopWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Guild/UIGuild_Storage_Log.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Text/UITagTextViewer.h"
#include "UI/Macro/UICaptchaPreviewWnd.h"
#include "UI/Macro/UICaptchaRegisterWnd.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Items/UILapineUpgradeBoxWnd.h"
#include "UI/Macro/UIMacroBlackListCheckWnd.h"
#include "UI/Macro/UIMacroDetectorWnd.h"
#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Status/UIStatusWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Rodex/UIRodexContentsWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Math/AffineMatrix.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/UITextViewer.h"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <xtimec.h>
#include "Resource/MSGSTRINGID.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Shop/UInCash_CallWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Models/ModelAnimation.h"
#include "Utility/Math/ClientAngles.h"
#include "Contents/Camera/Camera.h"

// OFFSET: 0x004CCFF0
// FUNCTION: fn_49190
// GLOBAL: gl_25441
static const std::string g_whisperItemLinkTag = "<ITEML>";

#include "UI/Rodex/UIRodexInboxWnd.h"
#include "Network/Packets/PacketId.h"

#pragma pack(push, 1)
struct ActorPairFreezePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t firstAid;
  /* 0006 */ std::uint32_t secondAid;
  /* 000A */ int frozen;
};

struct ActorEffectPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int effectId;
};

struct ActorPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
};

struct ShortValuePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t value;
};

struct ActorPointPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::int16_t x;
  /* 0008 */ std::int16_t y;
};

struct VariablePacketHeader {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
};

struct RodexMailDeletedPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char type;
  /* 0003 */ std::int64_t mailId;
};

struct RouletteResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ std::uint16_t stage;
  /* 0005 */ std::uint16_t index;
  /* 0007 */ int additionItemId;
  /* 000B */ int goldPoint;
  /* 000F */ int silverPoint;
  /* 0013 */ int bronzePoint;
};

struct ByteValuePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char value;
};

struct StatusPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t statusPoint;
  /* 0004 */ unsigned char stats[12];
  /* 0010 */ std::int16_t values[14];
};

struct StatusChangePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ unsigned char value;
};

struct StatusChangeAckPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ unsigned char result;
  /* 0005 */ unsigned char value;
};

struct StatusChangeEffectPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::int16_t type;
  /* 0008 */ std::uint32_t remaining;
  /* 000C */ int value1;
  /* 0010 */ int value2;
  /* 0014 */ int value3;
};

using ItemSlotOption = ItemOptionRecord;

struct ItemSlotAddOptionsPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ int quantity;
  /* 000B */ unsigned char identified;
  /* 000C */ unsigned char damaged;
  /* 000D */ unsigned char refine;
  /* 000E */ std::uint32_t cards[4];
  /* 001E */ ItemSlotOption options[5];
  /* 0037 */ std::uint32_t location;
  /* 003B */ std::uint16_t viewSprite;
};

struct ItemSlotAddGradePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ int quantity;
  /* 000B */ unsigned char identified;
  /* 000C */ unsigned char damaged;
  /* 000D */ std::uint32_t cards[4];
  /* 001D */ ItemSlotOption options[5];
  /* 0036 */ std::uint32_t location;
  /* 003A */ std::uint16_t viewSprite;
  /* 003C */ unsigned char refine;
  /* 003D */ unsigned char grade;
};

struct ItemOptionsRefreshPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint16_t refine;
  /* 0006 */ ItemSlotOption options[5];
};

struct PacketIdOnly {
  /* 0000 */ std::int16_t id;
};

struct AccountRequestPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
};

struct Window227ResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint16_t quantity;
  /* 0006 */ unsigned char result;
};

struct RouletteOpenPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ int serial;
  /* 0007 */ unsigned char stage;
  /* 0008 */ unsigned char index;
  /* 0009 */ int additionItemId;
  /* 000D */ int goldPoint;
  /* 0011 */ int silverPoint;
  /* 0015 */ int bronzePoint;
};

struct RodexOpenPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char recipient[24];
  /* 001A */ unsigned char result;
};

struct StackedItemReturnPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ std::int16_t index;
  /* 0005 */ std::uint16_t count;
  /* 0007 */ std::uint16_t weight;
};

struct RouletteInfoSlot {
  /* 0000 */ std::int16_t row;
  /* 0002 */ std::int16_t column;
  /* 0004 */ int itemId;
  /* 0008 */ std::int16_t count;
  /* 000A */ std::int16_t padding_000A;
};

struct RouletteInfoPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ int serial;
  /* 0008 */ RouletteInfoSlot slots[42];
};
#pragma pack(pop)

// INLINED
static int CountItemSlotOptions(const ItemSlotOption* options) {
  int count = 0;
  for (int index = 0; index < 5; ++index) {
    if (0 != options[index].id) {
      ++count;
    }
  }
  return count;
}

// OFFSET: 0x00D45740
// FUNCTION: fn_21839
void CGameMode::ReceiveStatus(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const StatusPacket*>(data);
  g_session.m_standardStats[0] = packet->stats[0];
  g_session.InvalidateWindowFrames();
  g_session.m_standardStats[1] = packet->stats[2];
  g_session.InvalidateWindowFrames();
  g_session.m_standardStats[2] = packet->stats[4];
  g_session.InvalidateWindowFrames();
  g_session.m_standardStats[3] = packet->stats[6];
  g_session.InvalidateWindowFrames();
  g_session.m_standardStats[4] = packet->stats[8];
  g_session.InvalidateWindowFrames();
  g_session.m_standardStats[5] = packet->stats[10];
  g_session.InvalidateWindowFrames();
  g_session.m_statusPointCost[0] = packet->stats[1];
  g_session.InvalidateWindowFrames();
  g_session.m_statusPointCost[1] = packet->stats[3];
  g_session.InvalidateWindowFrames();
  g_session.m_statusPointCost[2] = packet->stats[5];
  g_session.InvalidateWindowFrames();
  g_session.m_statusPointCost[3] = packet->stats[7];
  g_session.InvalidateWindowFrames();
  g_session.m_statusPointCost[4] = packet->stats[9];
  g_session.InvalidateWindowFrames();
  g_session.m_statusPointCost[5] = packet->stats[11];
  g_session.InvalidateWindowFrames();
  g_session.m_statusPoint = packet->statusPoint;
  g_session.InvalidateWindowFrames();
  g_session.m_atk1 = packet->values[0];
  g_session.InvalidateWindowFrames();
  g_session.m_atk2 = packet->values[1];
  g_session.InvalidateWindowFrames();
  g_session.m_matk1 = packet->values[2];
  g_session.InvalidateWindowFrames();
  g_session.m_matk2 = packet->values[3];
  g_session.InvalidateWindowFrames();
  g_session.m_def1 = packet->values[4];
  g_session.InvalidateWindowFrames();
  g_session.m_def2 = packet->values[5];
  g_session.InvalidateWindowFrames();
  g_session.m_mdef1 = packet->values[6];
  g_session.InvalidateWindowFrames();
  g_session.m_mdef2 = packet->values[7];
  g_session.InvalidateWindowFrames();
  g_session.m_hit = packet->values[8];
  g_session.InvalidateWindowFrames();
  g_session.m_flee1 = packet->values[9];
  g_session.InvalidateWindowFrames();
  g_session.m_flee2 = packet->values[10];
  g_session.InvalidateWindowFrames();
  g_session.m_critical = packet->values[11];
  g_session.InvalidateWindowFrames();
  g_session.m_aspd = packet->values[12];
  g_session.InvalidateWindowFrames();
  g_session.m_plusAspd = packet->values[13];
  g_session.InvalidateWindowFrames();
  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.statusWnd)) {
    window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D45970
// FUNCTION: fn_21840
void CGameMode::ReceiveStatusChange(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const StatusChangePacket*>(data);
  switch (packet->type) {
  case SP_USTR:
    g_session.m_statusPointCost[0] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UAGI:
    g_session.m_statusPointCost[1] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UVIT:
    g_session.m_statusPointCost[2] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UINT:
    g_session.m_statusPointCost[3] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UDEX:
    g_session.m_statusPointCost[4] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_ULUK:
    g_session.m_statusPointCost[5] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UPOW:
    g_session.m_traitPoints[0] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_USTA:
    g_session.m_traitPoints[1] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UWIS:
    g_session.m_traitPoints[2] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_USPL:
    g_session.m_traitPoints[3] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UCON:
    g_session.m_traitPoints[4] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_UCRT:
    g_session.m_traitPoints[5] = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  }

  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.statusWnd)) {
    window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D6EB40
// FUNCTION: fn_22115
void CGameMode::ReceiveStatusChangeEffect(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const StatusChangeEffectPacket*>(data);
  this->ApplyStatusChange(packet->aid, 1, packet->type, packet->remaining, packet->value1, packet->value2, packet->value3, 1, 0);
}

// OFFSET: 0x00D45B90
// FUNCTION: fn_21841
void CGameMode::ReceiveStatusChangeAck(const unsigned char* data) {
  this->waitingReqStatusAck = 0;
  UIWindow* window = static_cast<UIWindow*>(g_windowMgr.statusWnd);
  const auto* packet = reinterpret_cast<const StatusChangeAckPacket*>(data);
  if (!packet->result) {
    return;
  }

  switch (packet->type) {
  case SP_STR:
    g_session.m_standardStats[0] = packet->value;
    g_session.InvalidateWindowFrames();
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
    break;
  case SP_AGI:
    g_session.m_standardStats[1] = packet->value;
    g_session.InvalidateWindowFrames();
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
    break;
  case SP_VIT:
    g_session.m_standardStats[2] = packet->value;
    g_session.InvalidateWindowFrames();
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
    break;
  case SP_INT:
    g_session.m_standardStats[3] = packet->value;
    g_session.InvalidateWindowFrames();
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
    break;
  case SP_DEX:
    g_session.m_standardStats[4] = packet->value;
    g_session.InvalidateWindowFrames();
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
    break;
  case SP_LUK:
    g_session.m_standardStats[5] = packet->value;
    g_session.InvalidateWindowFrames();
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
    break;
  case SP_ATK1:
    g_session.m_atk1 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_ATK2:
    g_session.m_atk2 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_MATK1:
    g_session.m_matk1 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_MATK2:
    g_session.m_matk2 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_DEF1:
    g_session.m_def1 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_DEF2:
    g_session.m_def2 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_MDEF1:
    g_session.m_mdef1 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_MDEF2:
    g_session.m_mdef2 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_HIT:
    g_session.m_hit = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_FLEE1:
    g_session.m_flee1 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_FLEE2:
    g_session.m_flee2 = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_CRITICAL:
    g_session.m_critical = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_ASPD:
    g_session.m_aspd = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_36:
    g_session.m_plusAspd = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_JOBLEVEL:
    g_session.m_jobLevel = packet->value;
    g_session.InvalidateWindowFrames();
    g_windowMgr.EnsureWindow(WID_NOTIFYJOBLEVELUPWND);
    break;
  }
}

// OFFSET: 0x00D45E30
// FUNCTION: fn_21842
void CGameMode::StopActorMove(std::uint32_t aid, std::int16_t x, std::int16_t y, unsigned char flag) {
  if (aid == g_session.m_aid) {
    this->scene->player->SendMsg(nullptr, AM_STOPMOVE, x, y, 0, flag, 0, 0);
  } else if (CGameActor* actor = this->scene->GetGameActorByAID(aid)) {
    actor->SendMsg(nullptr, AM_STOPMOVE, x, y, 0, flag, 0, 0);
  }
}

// OFFSET: 0x00D69140
// FUNCTION: fn_22044
void CGameMode::NotifyCaptchaRegistrationResult(int result) {
  switch (result) {
  case CAPTCHA_REGISTRATION_SEND_CAPTCHA:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_SEND_MACRO)), 0xFF, 0, 0, 0);
    break;
  case CAPTCHA_REGISTRATION_REGISTER_DATA:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_REGISTER_DATA)), 0xFF, 0, 0, 0);
    break;
  case CAPTCHA_REGISTRATION_ALREADY_DETECTING:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_ALREADY_DETECTING)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D69700
// FUNCTION: fn_22051
void CGameMode::ReceiveRodexMailDeleted(const unsigned char* packet) {
  const auto* deleted = reinterpret_cast<const RodexMailDeletedPacket*>(packet);
  switch (deleted->type) {
  case MAIL_INBOX_NORMAL: {
    RodexMailMap::iterator mail = g_rodexMailStore->m_normalMails.find(deleted->mailId);
    if (mail != g_rodexMailStore->m_normalMails.end()) {
      mail->second.isReturned = 1;
      if (!mail->second.isRead) {
        --g_rodexMailStore->unreadCount;
        if (g_rodexMailStore->unreadCount == 0) {
          UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND);
          if (window) {
            window->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, MENUICON_MAIL, 0, 0);
          }
        }
      }
    }
    break;
  }
  case MAIL_INBOX_ACCOUNT: {
    RodexMailMap::iterator mail = g_rodexMailStore->m_accountMails.find(deleted->mailId);
    if (mail != g_rodexMailStore->m_accountMails.end()) {
      mail->second.isReturned = 1;
      if (!mail->second.isRead) {
        --g_rodexMailStore->unreadCount;
        if (g_rodexMailStore->unreadCount == 0) {
          UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND);
          if (window) {
            window->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, MENUICON_MAIL, 0, 0);
          }
        }
      }
    }
    break;
  }
  case MAIL_INBOX_RETURNED: {
    RodexMailMap::iterator mail = g_rodexMailStore->m_returnedMails.find(deleted->mailId);
    if (mail != g_rodexMailStore->m_returnedMails.end()) {
      mail->second.isReturned = 1;
      if (!mail->second.isRead) {
        --g_rodexMailStore->unreadCount;
        if (g_rodexMailStore->unreadCount == 0) {
          UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND);
          if (window) {
            window->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, MENUICON_MAIL, 0, 0);
          }
        }
      }
    }
    break;
  }
  }

  if (g_windowMgr.rodexInboxWnd) {
    static_cast<UIWindow*>(g_windowMgr.rodexInboxWnd)->Invalidate();
  }
}

// OFFSET: 0x00D69850
// FUNCTION: fn_22052
void CGameMode::NotifyInventoryExpansionResult(const unsigned char* packet) {
  switch (reinterpret_cast<const ByteValuePacket*>(packet)->value) {
  case INVENTORY_EXPANSION_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_SUCCESS)), 0xFFFF00, 0, 0, 0);
    break;
  case INVENTORY_EXPANSION_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED)), 0xFF, 0, 0, 0);
    break;
  case INVENTORY_EXPANSION_BUSY:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED_ANOTHER_WORK)), 0xFF, 0, 0, 0);
    break;
  case INVENTORY_EXPANSION_NO_ITEM:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED_NO_ITEM)), 0xFF, 0, 0, 0);
    break;
  case INVENTORY_EXPANSION_MAXIMUM_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED_MAX_OVER)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D698F0
// FUNCTION: fn_22053
void CGameMode::IgnoreRemovedPacket6() {
}

// OFFSET: 0x00D69900
// FUNCTION: fn_22054
void CGameMode::ReceiveRouletteResult(const unsigned char* packet) {
  const auto* result = reinterpret_cast<const RouletteResultPacket*>(packet);
  switch (result->result) {
  case GENERATE_ROULETTE_SUCCESS: {
    g_rouletteMgr->m_stage = result->stage;
    g_rouletteMgr->SetAdditionItem(result->additionItemId);
    RouletteMgr* manager = g_rouletteMgr;
    manager->SetPoints(result->goldPoint, result->silverPoint, result->bronzePoint);
    g_rouletteMgr->SetResult(result->index, 0, 0);
    g_rouletteMgr->StartSpin(
      461, 341 - result->stage * 40, static_cast<int>(g_renderer->viewport.width * 0.5 - 320.0), static_cast<int>(g_renderer->viewport.height * 0.5 - 240.0)
    );
    break;
  }
  case GENERATE_ROULETTE_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_GENERATE_ROULLETTE)), 0x64FFFF, 0, 0, 0);
    if (g_windowMgr.roulletteWnd) {
      g_windowMgr.EnableRouletteWnd();
    }
    break;
  case GENERATE_ROULETTE_NO_ENOUGH_POINT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_ENOUGH_ROULLETTE_POINT)), 0x64FFFF, 0, 0, 0);
    if (g_windowMgr.roulletteWnd) {
      g_windowMgr.EnableRouletteWnd();
    }
    break;
  case GENERATE_ROULETTE_LOSING: {
    g_rouletteMgr->m_stage = result->stage;
    g_rouletteMgr->SetAdditionItem(result->additionItemId);
    RouletteMgr* manager = g_rouletteMgr;
    manager->SetPoints(result->goldPoint, result->silverPoint, result->bronzePoint);
    g_rouletteMgr->SetResult(result->index, 0, 1);
    g_rouletteMgr->StartSpin(
      461, 341 - result->stage * 40, static_cast<int>(g_renderer->viewport.width * 0.5 - 320.0), static_cast<int>(g_renderer->viewport.height * 0.5 - 240.0)
    );
    break;
  }
  case GENERATE_ROULETTE_NO_ENOUGH_INVENTORY_SPACE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_ENOUGH_SPACE_IN_ITEM_BODY)), 0x64FFFF, 0, 0, 0);
    if (g_windowMgr.roulletteWnd) {
      g_windowMgr.EnableRouletteWnd();
    }
    break;
  case GENERATE_ROULETTE_ALREADY_LOSING:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RESULT_ALREADY_LOSING_IDX)), 0x64FFFF, 0, 0, 0);
    if (g_windowMgr.roulletteWnd) {
      g_windowMgr.EnableRouletteWnd();
    }
    break;
  }
}

// OFFSET: 0x00D69FC0
// FUNCTION: fn_22057
void CGameMode::NotifyMacroBlacklistCheckResult(unsigned char result, unsigned short value) {
  char text[256];

  switch (result) {
  case MACRO_BLACKLIST_CHECK_SUCCESS:
    std::memset(text, 0, sizeof(text));
    StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), LookupMessage(MSI_MACRO_BLACKLIST_USER_CHCEK_RESULT_SUCCESS), value);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF00, 0, 0, 0);
    break;
  case MACRO_BLACKLIST_CHECK_COOLDOWN:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_BLACKLIST_USER_CHCEK_RESULT_FAIL_COOLTIME)), 0xFF, 0, 0, 0);
    break;
  case MACRO_BLACKLIST_CHECK_INVALID_MAP:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_BLACKLIST_USER_CHCEK_RESULT_FAIL_MAPNAME)), 0xFF, 0, 0, 0);
    break;
  case MACRO_BLACKLIST_CHECK_INVALID_PARAMETER:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_BLACKLIST_USER_CHCEK_RESULT_FAIL_PARAM)), 0xFF, 0, 0, 0);
    break;
  case MACRO_BLACKLIST_CHECK_INVALID_QUESTION:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_BLACKLIST_USER_CHCEK_RESULT_FAIL_QUESTION)), 0xFF, 0, 0, 0);
    break;
  case MACRO_BLACKLIST_CHECK_MAP_COUNT_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_BLACKLIST_USER_CHCEK_RESULT_FAIL_MAPNAME_COUNT)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6AE70
// FUNCTION: fn_22065
void CGameMode::NotifyPrivateAirplaneResult(int result) {
  UIWindow* window = g_windowMgr.privateAirplaneWnd;
  if (!window) {
    return;
  }

  switch (result) {
  case PRIVATEAIRSHIP_OK:
    if (g_windowMgr.HasModalWindow()) {
      g_windowMgr.modalResponse = ID_NO;
    }
    break;
  case PRIVATEAIRSHIP_RETRY:
    window->SendMsg(nullptr, UM_PUSH_TEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAIL_UNKNOWN)), 0, 0, 0);
    break;
  case PRIVATEAIRSHIP_ITEM_NOT_ENOUGH:
    window->SendMsg(nullptr, UM_PUSH_TEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_NOT_ENOUGH_ITEM)), 0, 0, 0);
    break;
  case PRIVATEAIRSHIP_DESTINATION_MAP_INVALID:
    window->SendMsg(nullptr, UM_PUSH_TEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_ISNOT_ENDABLE_MAP)), 0, 0, 0);
    break;
  case PRIVATEAIRSHIP_SOURCE_MAP_INVALID:
    window->SendMsg(nullptr, UM_PUSH_TEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_ISNOT_STARTABLE_MAP)), 0, 0, 0);
    break;
  case PRIVATEAIRSHIP_ITEM_UNAVAILABLE:
    window->SendMsg(nullptr, UM_PUSH_TEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_USE_ITEM)), 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUSY)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6B950
// FUNCTION: fn_22071
void CGameMode::ReceiveNamedResult(std::uint32_t, std::string name, int result) {
  switch (result) {
  case MACRO_REPORT_COUNT_LIMIT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_USER_REPORT_COUNTLIMIT)), 0x64FFFF, 0, 0, 0);
    break;
  case MACRO_REPORT_SUCCESS: {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_MACRO_USER_REPORT_SUCCESS), name.c_str()).c_str()), 0x64FFFF, 0, 0, 0);

    CWorld* scene = g_modeMgr.GetGameMode()->scene;
    if (scene) {
      scene->player->LaunchEffect(EF_ANGELUS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }
  case MACRO_REPORT_COOLDOWN:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_USER_REPORT_COOLTIME)), 0x64FFFF, 0, 0, 0);
    break;
  case MACRO_REPORT_STATUS_ACTIVE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_USER_REPORT_EFST_ACTIVATED)), 0x64FFFF, 0, 0, 0);
    break;
  case MACRO_REPORT_PENALTY_LIMIT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_USER_REPORT_PENALTY_COUNTMAX)), 0x64FFFF, 0, 0, 0);
    break;
  case MACRO_REPORT_ALREADY_REPORTED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_USER_REPORT_REPORTED)), 0x64FFFF, 0, 0, 0);
    break;
  case MACRO_REPORT_UNAVAILABLE_AREA:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_USER_REPORT_NOT_USE_AREA)), 0x64FFFF, 0, 0, 0);
    break;
  case MACRO_REPORT_INVALID_AID:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECK_REMOVE_INVALID_AID)), 0x64FFFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6BBC0
// FUNCTION: fn_22073
void CGameMode::ReceiveBasicInfoResult(unsigned char result) {
  switch (result) {
  case TAKEOFF_EQUIP_ALL_FAILED:
  case TAKEOFF_EQUIP_ALL_UNKNOWN_2:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_BUSY)), 0xFF, 0, 0, 0);
    if (auto* window = g_windowMgr.equipWnd) {
      window->SendMsg(nullptr, UM_SET_DISABLE, ID_TAKEOFF_ALL, 0, 0, 0);
    }
    break;
  }

  if (auto* window = g_windowMgr.equipWnd) {
    window->SendMsg(nullptr, UM_SET_DISABLE, ID_TAKEOFF_ALL, 0, 0, 0);
  }
}

// OFFSET: 0x00D6BD40
// FUNCTION: fn_22075
void CGameMode::ReceiveRodexComposeResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ByteValuePacket*>(data);
  switch (packet->value) {
  case MAIL_COMPOSE_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MAIL_SENT)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_COMPOSE_FAILED:
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_WRITE_RODEX, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_SEND_MAIL)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_COMPOSE_COUNT_LIMIT:
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_WRITE_RODEX, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_MAIL_LIMIT_CNT)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_COMPOSE_INVALID_ITEM:
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_WRITE_RODEX, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_SEND_MAIL_ITEM)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_COMPOSE_INVALID_RECIPIENT:
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_WRITE_RODEX, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAIELD_SEND_MAIL_TO)), 0x64FFFF, 0, 0, 0);
    break;
  }

  if (g_windowMgr.rodexInboxWnd) {
    static_cast<UIWindow*>(g_windowMgr.rodexInboxWnd)->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D6BFA0
// FUNCTION: fn_22077
void CGameMode::ReceiveWindow154Result(std::int16_t value) {
  switch (value) {
  case ACCOUNT_LIMITED_APPLY_SUCCESS: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_ACCOUNTLIMITEDTOOLWND);
    if (window) {
      window->SendMsg(nullptr, UM_PARAM, ACCOUNT_LIMITED_APPLY, ACCOUNT_LIMITED_APPLY_SUCCESS, 0, 0);
    }
    break;
  }
  case ACCOUNT_LIMITED_APPLY_UNKNOWN_1: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_ACCOUNTLIMITEDTOOLWND);
    if (window) {
      window->SendMsg(nullptr, UM_PARAM, ACCOUNT_LIMITED_APPLY, ACCOUNT_LIMITED_APPLY_UNKNOWN_1, 0, 0);
    }
    break;
  }
  case ACCOUNT_LIMITED_APPLY_UNKNOWN_3: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_ACCOUNTLIMITEDTOOLWND);
    if (window) {
      window->SendMsg(nullptr, UM_PARAM, ACCOUNT_LIMITED_APPLY, ACCOUNT_LIMITED_APPLY_UNKNOWN_3, 0, 0);
    }
    break;
  }
  case ACCOUNT_LIMITED_APPLY_ALREADY_REGISTERED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BARGAINSALE_TOOLWND_ALREADY_REGISTERED_MSG)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6D200
// FUNCTION: fn_22087
void CGameMode::ReceiveResultNotice(int result) {
  switch (result) {
  case SELLING_SLOT_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SELLINGSLOT_SUCCESS)), 0xFF, 0, 0, 0);
    break;
  case SELLING_SLOT_SYSTEM_ERROR:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SELLINGSLOT_ERROR_SYSTEM)), 0xFF, 0, 0, 0);
    break;
  case SELLING_SLOT_MAXIMUM_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SELLINGSLOT_ERROR_MAXSLOT)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6D260
// FUNCTION: fn_22088
void CGameMode::ReceiveActorPairFreeze(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ActorPairFreezePacket*>(data);
  if (packet->frozen) {
    CRenderObject* first = packet->firstAid == g_session.m_aid ? this->scene->player : this->scene->GetGameActorByAID(packet->firstAid);
    CRenderObject* second = packet->secondAid == g_session.m_aid ? this->scene->player : this->scene->GetGameActorByAID(packet->secondAid);
    if (first && second) {
      first->SetFrameSequence(96, 4, 4, 96, 4, 1, 99999999, 0);
      first->render.colorLocked = 1;
      first->SetColor(-1, 64, 64, 64);
      first->instant.Set(3, 1);
      second->instant.Set(3, 1);
      second->render.isMotionFreezed = true;
      second->render.colorLocked = 1;
      second->SetColor(-1, 64, 64, 64);
    }
  } else {
    CRenderObject* first = packet->firstAid == g_session.m_aid ? this->scene->player : this->scene->GetGameActorByAID(packet->firstAid);
    CRenderObject* second = packet->secondAid == g_session.m_aid ? this->scene->player : this->scene->GetGameActorByAID(packet->secondAid);
    if (first) {
      first->SetFrameSequence(96, 4, 4, 96, 4, 1, 1, 0);
      first->render.colorLocked = 0;
      first->SetColor(-1, 255, 255, 255);
      first->instant.Set(3, 0);
    }

    if (second) {
      second->render.isMotionFreezed = false;
      second->render.colorLocked = 0;
      second->SetColor(-1, 255, 255, 255);
      second->instant.Set(3, 0);
    }
  }
}

// OFFSET: 0x00D6E100
// FUNCTION: fn_22096
void CGameMode::RefreshWindow16(const unsigned char*) {
  UIWindow* window = g_windowMgr.LookupWindow(WID_SAYDIALOGWND);
  if (window) {
    window->SendMsg(nullptr, UM_CLEAR_ITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D6E130
// FUNCTION: fn_22097
void CGameMode::ReceiveEffectRemove(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ActorEffectPacket*>(data);
  CRenderObject* actor = this->scene->GetGameActorByAidIncludeMe(packet->aid);
  if (actor) {
    while (static_cast<EffectActor*>(actor)->HasId(packet->effectId)) {
      const std::int64_t effectId = packet->effectId;
      actor->SendMsg(nullptr, AM_DELETE_EFFECT, effectId, 0, 0, 0, 0, 0);
    }
  }

  while (g_effectMgr->Find(packet->aid, packet->effectId)) {
    g_effectMgr->Retire(packet->aid, packet->effectId);
  }
}

// OFFSET: 0x00D6E930
// FUNCTION: fn_22107
void CGameMode::ReceiveToggle128(int enabled) {
  g_session.SetPetInfoAlert(enabled != 0);
}

// OFFSET: 0x00D6E950
// FUNCTION: fn_22108
void CGameMode::ReceiveCongratulation(const unsigned char* data) {
  if (g_serviceOptions.Get(TT_EFFECT_ON_OFF)) {
    const auto* packet = reinterpret_cast<const ActorPacket*>(data);
    CRenderObject* actor = packet->aid == g_session.m_aid ? this->scene->player : this->scene->GetGameActorByAID(packet->aid);
    if (actor && packet->aid) {
      static_cast<EffectActor*>(actor)->LaunchEffect(EF_COLORPAPER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_COUPLENAME {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_COUPLENAME) == 0x1A);

// OFFSET: 0x00D6E9D0
// FUNCTION: fn_22109
void CGameMode::ReceiveCoupleName(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_COUPLENAME*>(data);
  std::sprintf(this->coupleName, packet->name);
}

// OFFSET: 0x00D6E9F0
// FUNCTION: fn_22110
void CGameMode::ReceiveWindow154Close(std::int16_t value) {
  if (value == 0) {
    UIWindow* window = g_windowMgr.LookupWindow(WID_ACCOUNTLIMITEDTOOLWND);
    if (window) {
      window->SendMsg(nullptr, UM_PARAM, ACCOUNT_LIMITED_DELETE, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D6EA30
// FUNCTION: fn_22111
void CGameMode::SetWindow16Align(unsigned char align) {
  UISayDialogWnd* window = static_cast<UISayDialogWnd*>(g_windowMgr.LookupWindow(WID_SAYDIALOGWND));
  if (window) {
    static_cast<UITagTextViewer*>(window->m_viewer)->SetAlign(align);
  }
}

// OFFSET: 0x00D6EA60
// FUNCTION: fn_22112
void CGameMode::PlaceWindow16(unsigned int xPercent, unsigned int yPercent) {
  UIWindow* window = g_windowMgr.LookupWindow(WID_SAYDIALOGWND);
  if (window) {
    window->Move(
      static_cast<int>((g_renderer->viewport.width - window->geometry.width) * (xPercent * 0.01)),
      static_cast<int>((g_renderer->viewport.height - window->geometry.height) * (yPercent * 0.01)));
  }
}

// OFFSET: 0x00D6EB00
// FUNCTION: fn_22113
void CGameMode::MoveWindow16(int x, int y) {
  UIWindow* window = g_windowMgr.LookupWindow(WID_SAYDIALOGWND);
  if (window) {
    window->Move(x, y);
  }
}

// OFFSET: 0x00D6EB20
// FUNCTION: fn_22114
void CGameMode::ResizeWindow16(int width, int height) {
  UIWindow* window = g_windowMgr.LookupWindow(WID_SAYDIALOGWND);
  if (window) {
    window->Resize(width, height);
  }
}

// OFFSET: 0x00D6EBD0
// FUNCTION: fn_22117
void CGameMode::ReceiveExtraInventorySlots(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ShortValuePacket*>(data);
  if (100 >= packet->value) {
    g_session.extraInventorySlots = packet->value;
    if (g_windowMgr.itemWnd) {
      static_cast<UIWindow*>(g_windowMgr.itemWnd)->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D6EC10
// FUNCTION: fn_22118
void CGameMode::ReceiveZoneItemRetrievalFailure(const unsigned char*) {
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_GET_ITEM_FROM_ZONEDA)), 0xFF, 0, 0, 0);
}

// OFFSET: 0x00D6EC40
// FUNCTION: fn_22119
void CGameMode::ReceiveFastMove(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ActorPointPacket*>(data);
  CRenderObject* actor;
  if (packet->aid == g_session.m_aid) {
    actor = g_modeMgr.GetGameMode()->scene->player;
  } else {
    actor = g_session.FindGameActor(packet->aid);
  }

  if (actor) {
    const std::int64_t y = packet->y;
    const std::int64_t x = packet->x;
    actor->SendMsg(nullptr, AM_FASTMOVE, x, y, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D6EF60
// FUNCTION: fn_22121
void CGameMode::NotifyGmCheckerResult(int result) {
  switch (result) {
  case MACROCHECKER_NOGM:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECKER_MAP_NOT_GM)), 0xFF, 0, 0, 0);
    break;
  case MACROCHECKER_MAPFLAG:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECKER_MAP_BANNED_MAP)), 0xFF, 0, 0, 0);
    break;
  case MACROCHECKER_COOLDOWN:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECKER_MAP_IS_COOLTIME)), 0xFF, 0, 0, 0);
    break;
  case MACROCHECKER_UNKNOWN_MAP:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECKER_MAP_NOT_PROPER_MAP)), 0xFF, 0, 0, 0);
    break;
  case MACROCHECKER_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECKER_MAP_SUCCESS)), 0xFF, 0, 0, 0);
    break;
  }
}

#pragma pack(push, 1)
struct GradeEnchantInfoPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::int16_t index;
  /* 0006 */ int successRate;
  /* 000A */ GradeEnchantInfo info;
  /* 001A */ int enchantOption;
  /* 001E */ int enchantOptionCount;
};

struct PartyItemPickupPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int itemId;
  /* 000A */ unsigned char identified;
  /* 000B */ unsigned char damaged;
  /* 000C */ std::uint32_t cards[4];
  /* 001C */ std::uint16_t location;
  /* 001E */ unsigned char type;
  /* 001F */ unsigned char refine;
  /* 0020 */ unsigned char grade;
};

struct MillenniumShieldPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::int16_t value;
  /* 0008 */ std::uint16_t state;
};
#pragma pack(pop)

// OFFSET: 0x00D6F870
// FUNCTION: fn_22123
void CGameMode::ReceiveGradeEnchantInfo(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GradeEnchantInfoPacket*>(data);
  const int count = static_cast<unsigned int>(packet->length - sizeof(GradeEnchantInfoPacket)) / sizeof(GradeEnchantMaterial);
  if (-1 == packet->index) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_GRADE_ENCHANT_ITEM)), 0x62B0FF, 0, 0, 0);
    return;
  }

  auto* window = static_cast<UIGradeEnchantWnd*>(g_windowMgr.LookupWindow(WID_GRADEENCHANTWND));
  if (window) {
    window->SetEnchantInfo(
      packet->index, packet->successRate, count, packet->info, packet->enchantOption, packet->enchantOptionCount,
      reinterpret_cast<const GradeEnchantMaterial*>(data + sizeof(GradeEnchantInfoPacket)));
  }
}

// OFFSET: 0x00D6FCD0
// FUNCTION: fn_22127
void CGameMode::ReceivePartyItemPickup(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PartyItemPickupPacket*>(data);
  MessengerMember member = g_session.PartyByAccount(packet->aid);
  if (packet->aid != g_session.m_aid && member.valid) {
    ITEM_INFO item;
    item.itemType = packet->type;
    item.location = packet->location;
    item.itemIndex = packet->itemId;
    item.wearLocation = 0;
    item.SetItemId(packet->itemId);
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = packet->cards[card];
    }
    item.identified = packet->identified;
    item.damaged = packet->damaged;
    item.refiningLevel = packet->refine;
    item.grade = packet->grade;

    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_ITEM_PICKUP_PARTY), member.name.c_str(), item.DisplayName(0).c_str()).c_str()), 0xFFFF00, CHAT_MESSAGE_PARTY_ITEM_PICKUP, 0, 0);
  }
}

// OFFSET: 0x00D71660
// FUNCTION: fn_22135
void CGameMode::NotifyMacroCheckRemovalResult(unsigned char result) {
  switch (result) {
  case MACRO_CHECK_REMOVAL_RUNNING:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECK_REMOVE_RUNNING)), 0xFFFF, 0, 0, 0);
    break;
  case MACRO_CHECK_REMOVAL_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECK_REMOVE_SUCCESS)), 0xFFFF, 0, 0, 0);
    break;
  case MACRO_CHECK_REMOVAL_NOT_FOUND:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECK_REMOVE_NOT_EXISTS)), 0xFFFF, 0, 0, 0);
    break;
  case MACRO_CHECK_REMOVAL_DISABLED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECK_REMOVE_OFF_SUCCESS)), 0xFFFF, 0, 0, 0);
    break;
  case MACRO_CHECK_REMOVAL_TIME_EXPIRED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECK_REMOVE_TIMESUP)), 0xFFFF, 0, 0, 0);
    break;
  case MACRO_CHECK_REMOVAL_INVALID_AID:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_CHECK_REMOVE_INVALID_AID)), 0xFFFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D718D0
// FUNCTION: fn_22138
void CGameMode::ReceiveMillenniumShield(const unsigned char* data) {
  if (!g_serviceOptions.Get(TT_EFFECT_ON_OFF)) {
    return;
  }

  const auto* packet = reinterpret_cast<const MillenniumShieldPacket*>(data);
  CRenderObject* actor = this->scene->GetGameActorByAID(packet->aid);
  if (g_session.m_aid == packet->aid) {
    actor = this->scene->player;
  }

  if (!actor) {
    return;
  }

  auto* gameActor = static_cast<CGameActor*>(actor);
  if (IsHiding(gameActor->GetStateFlags()) == true || IsCloaking(gameActor->GetStateFlags()) == true) {
    actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI, 0, 0, 0, 0, 0);
  }

  if (0 == packet->state) {
    actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI, 0, 0, 0, 0, 0);
  } else if (1 != packet->state || static_cast<EffectActor*>(actor)->HasId(EF_CHOOKGI)) {
    return;
  }

  CRagEffect* effect = static_cast<EffectActor*>(actor)->LaunchEffect(EF_CHOOKGI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  if (effect) {
    vector3d position{static_cast<float>(packet->value), 0.0f, 0.0f};
    effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
  }
}

// OFFSET: 0x00D6FAC0
// FUNCTION: fn_22125
void CGameMode::ReceiveGuildAgitList(const unsigned char* packet) {
  const auto* header = reinterpret_cast<const VariablePacketHeader*>(packet);
  GuildInfo* guildInfo = &g_guildInfo;

  guildInfo->ClearAgitIds();
  const int count = header->length - sizeof(VariablePacketHeader);
  for (int i = 0; i < count; ++i) {
    unsigned char value[1];
    memcpy_s(value, sizeof(value), packet + sizeof(VariablePacketHeader) + i, sizeof(value));
    guildInfo->AddAgitId(value[0]);
  }
}

namespace {
  enum QuestStatusListState : unsigned char {
    QUEST_STATUS_LIST_COMPLETED = 1,
    QUEST_STATUS_LIST_UNKNOWN_2 = 2,
  };
}

#pragma pack(push, 1)
struct ShortcutPagePayload {
  /* 0000 */ NormalItemSlot slots[36];
  /* 00FC */ NormalItemSlot quickSlot;
  /* 0103 */ NormalItemSlot alternateQuickSlot;
};

struct QuestStateEntry {
  /* 0000 */ unsigned int questId;
  /* 0004 */ unsigned char state;
};

struct MessageBoxPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t captionId;
  /* 0004 */ int captionArgument;
  /* 0008 */ std::uint16_t textId;
  /* 000A */ int textArgument;
};

struct Item1784Entry {
  /* 0000 */ int itemId;
  /* 0004 */ int quantity;
  /* 0008 */ std::uint32_t purchaseCount;
  /* 000C */ std::uint32_t price;
  /* 0010 */ std::uint32_t startTime;
  /* 0014 */ std::uint32_t endTime;
};

struct Item1784ListPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::int16_t flag;
  /* 0006 */ Item1784Entry entries[1];
};

struct ShortcutPagePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char position;
  /* 0003 */ std::uint16_t bank;
  /* 0005 */ ShortcutPagePayload payload;
};

struct CardCompositionPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t equipIndex;
  /* 0004 */ std::int16_t cardIndex;
  /* 0006 */ unsigned char result;
};

struct RefineResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t result;
  /* 0004 */ std::int16_t index;
  /* 0006 */ std::int16_t refine;
};

struct ItemEffectResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t type;
  /* 0004 */ int itemId;
};
#pragma pack(pop)

struct AchievementStatePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t type;
};

// OFFSET: 0x00D18BD0
// FUNCTION: fn_21601
__declspec(noinline) void ReceiveShortcutPage(int position, const ShortcutPagePayload* payload, std::int16_t bank) {
  int base = 0;
  if (0 == bank) {
    g_session.ClearShortcutSlots();
    memcpy_s(g_session.m_shortcutSlots, sizeof(g_session.m_shortcutSlots), payload, sizeof(payload->slots));
    g_session.ClearQuickSlots();
    g_session.quickSlot = payload->quickSlot;
    g_session.alternateQuickSlot = payload->alternateQuickSlot;
    base = g_session.mainShortcutRow;
  } else if (1 == bank) {
    g_session.ClearSecondaryShortcutSlots();
    memcpy_s(g_session.m_secondaryShortcutSlots, sizeof(g_session.m_secondaryShortcutSlots), payload, sizeof(payload->slots));
    base = g_session.alternateShortcutRow;
  }

  if (g_windowMgr.shortCutWnd) {
    g_windowMgr.shortCutWnd->SendMsg(nullptr, UM_ROTATE_SHORTCUT_ROWS, position - base + 4, bank, 0, 0);
  }
}

// OFFSET: 0x00D18F60
// FUNCTION: fn_21603
void CGameMode::ResendMinimapMarkers() {
  if (g_windowMgr.miniMapWnd) {
    for (auto it = this->minimapMarkers.begin(); it != this->minimapMarkers.end(); ++it) {
      if (0 == it->second.questIconId) {
        continue;
      }

      g_windowMgr.miniMapWnd->SendMsg(nullptr, UM_MINIMAP_ADD_QUEST_MARK, it->second.effectType, it->second.questIconId, it->second.x, it->second.y);
    }
  }
}

// OFFSET: 0x00D69260
// FUNCTION: fn_22046
void CGameMode::ReceiveJobTitle(unsigned char result, int job) {
  if (result != 0) {
    return;
  }

  g_session.jobTitle = job;
  std::string title = g_session.GetJobTitleString(job);
  CActorNameCard card = this->LookupNameCard(g_session.m_aid);
  this->nameCard.SetValue4(g_session.m_aid, title);
  UIWindow* window = g_windowMgr.LookupWindow(WID_EQUIPWND);
  if (window) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D694C0
// FUNCTION: fn_22049
void CGameMode::ReceiveQuestStates(int count, const unsigned char* data) {
  for (int i = 0; i < count; ++i) {
    const auto* entry = reinterpret_cast<const QuestStateEntry*>(data) + i;
    const unsigned int questId = entry->questId;
    if (entry->state == QUEST_STATUS_LIST_COMPLETED) {
      g_renewQuestMgr->AddNewQuest(questId);
      UIWindow* window = g_windowMgr.LookupWindow(WID_ADVENTUREGUIDE);
      if (window) {
        static_cast<CUIAdventureGuide*>(window)->MarkQuest(questId);
      }
    } else if (entry->state == QUEST_STATUS_LIST_UNKNOWN_2) {
      g_renewQuestMgr->RemoveStatusRequest(questId);
    }
  }
}

// OFFSET: 0x00D6E1E0
// FUNCTION: fn_22098
void CGameMode::ReceiveMessageBox(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const MessageBoxPacket*>(data);
  std::string caption = LookupMessage(packet->captionId);
  if (packet->captionArgument) {
    caption = static_cast<const std::string&>(FormatOwnedString(caption.c_str(), packet->captionArgument));
  }

  std::string text = LookupMessage(packet->textId);
  if (packet->textArgument) {
    text = static_cast<const std::string&>(FormatOwnedString(text.c_str(), packet->textArgument));
  }

  g_windowMgr.Confirm(text.c_str(), 0, true, false, 0, caption.c_str(), 280, 120, 0);
}

// OFFSET: 0x00D6E5F0
// FUNCTION: fn_22102
void CGameMode::NotifyCaptchaRegistered() {
  UIWindow* window = g_windowMgr.LookupWindow(WID_CAPTCHAREGISTERWND);
  if (window) {
    static_cast<UICaptchaRegisterWnd*>(window)->SetRegisterDisabled(0);
    g_windowMgr.Confirm(LookupMessage(MSI_MACRO_COMPLETE_REGISTER_CAPTCHA), 0, true, false, 0, "메시지", 280, 120, 0);
  }
}

// OFFSET: 0x00D6ECB0
// FUNCTION: fn_22120
void CGameMode::ReceiveItem1784List(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const Item1784ListPacket*>(data);
  if (g_session.m_launchPassCommandLine || packet->flag != 0) {
    return;
  }

  const unsigned int count = (packet->length - offsetof(Item1784ListPacket, entries)) / sizeof(Item1784Entry);
  g_session.ClearInventoryCategoryItems(9);
  char name[256];
  std::memset(name, 0, sizeof(name));
  int capacity = sizeof(name);
  for (unsigned int i = 0; i < count; ++i) {
    Item1784Entry entry;
    memcpy_s(&entry, sizeof(entry), &packet->entries[i], sizeof(entry));
    ITEM_INFO item;
    item.itemIndex = -1;
    item.SetItemId(entry.itemId);
    item.purchaseCount = entry.purchaseCount;
    item.quantity = entry.quantity;
    item.price = entry.price;
    item.startTime = entry.startTime;
    item.endTime = entry.endTime;
    item.bindOnEquip = 8;
    item.identified = 1;
    item.GetIdDisplayName(name, capacity, 0);
    item.SetName(name);
    g_session.inventoryCategories[9].push_back(item);
  }

  UIWindow* window = g_windowMgr.LookupWindow(WID_CASHSHOP_WND);
  if (window) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 1, 0, 0, 0);
  }
}

// OFFSET: 0x00D48800
// FUNCTION: fn_21854
void CGameMode::ReceiveShortcutPagePacket(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ShortcutPagePacket*>(data);
  ReceiveShortcutPage(packet->position, &packet->payload, packet->bank);
}

// OFFSET: 0x00D496D0
// FUNCTION: fn_21858
void CGameMode::ReceiveCardCompositionResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const CardCompositionPacket*>(data);
  switch (packet->result) {
  case ITEMCOMPOSITON_SUCCESS: {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_COMPOUNDING_SUCCEESS)), 0xFFFF00, 0, 0, 0);
    ITEM_INFO card = g_session.LookupClientItemByIdentity(packet->cardIndex);
    ITEM_INFO equip = g_session.LookupClientItemByIdentity(packet->equipIndex);
    if (equip.itemIndex <= 0 || card.itemIndex <= 0) {
      break;
    }

    std::uint32_t* cards = equip.cards;
    for (int i = 0; i < 4; ++i) {
      if (cards[i] == 0) {
        cards[i] = std::atoi(card.itemId.c_str());
        break;
      }
    }

    g_session.RemoveInventoryItem(packet->cardIndex, 1);
    g_session.UpdateInventoryItem(equip, 1);
    break;
  }
  case ITEMCOMPOSITION_FAILURE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_COMPOUNDING_FAIL)), 0xFF, 0, 0, 0);
    break;
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_ITEMIDENTIFY {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D498A0
// FUNCTION: fn_51034
void CGameMode::ReceiveItemIdentifyAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_ITEMIDENTIFY*>(data);
  switch (packet->result) {
  case ITEMIDENTIFY_SUCCESS: {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_IDENTIFY_SUCCEESS)), 0xFFFF00, 0, 0, 0);
    ITEM_INFO item = g_session.LookupClientItemByIdentity(static_cast<std::int16_t>(packet->index));
    item.identified = 1;
    g_session.UpdateInventoryItem(item, 1);
    break;
  }
  case ITEMIDENTIFY_FAIL:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_IDENTIFY_FAIL)), 0xFF, 0, 0, 0);
    return;
  }
}

// OFFSET: 0x00D499B0
// FUNCTION: fn_21859
void CGameMode::ReceiveRefineResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RefineResultPacket*>(data);
  ITEM_INFO item = g_session.LookupClientItemByIdentity(packet->index);
  if (item.itemIndex > 0) {
    item.refiningLevel = packet->refine;
    g_session.UpdateInventoryItem(item, 1);
  }

  UIRefiningWnd* window = static_cast<UIRefiningWnd*>(g_windowMgr.LookupWindow(WID_REFININGWND));
  if (window) {
    switch (packet->result) {
    case ITEMREFINING_SUCCESS:
      window->SetState(REFINING_STATE_PROCESS, REFINING_STATE_SUCCESS);
      break;
    case ITEMREFINING_FAILURE:
      window->SetState(REFINING_STATE_PROCESS, REFINING_STATE_FAIL);
      break;
    case ITEMREFINING_DOWNGRADE:
      window->SetState(REFINING_STATE_PROCESS, REFINING_STATE_DOWNGRADE);
      break;
    case ITEMREFINING_FAILURE2:
      window->SetState(REFINING_STATE_PROCESS, REFINING_STATE_FAIL2);
      break;
    }
    return;
  }

  switch (packet->result) {
  case ITEMREFINING_SUCCESS:
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_REFINEOK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_REFINING_SUCCEESS)), 0xFFFF00, 0, 0, 0);
    break;
  case ITEMREFINING_FAILURE:
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_REFINEFAIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_REFINING_FAIL)), 0xFFFF00, 0, 0, 0);
    break;
  case ITEMREFINING_DOWNGRADE:
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_REFINEFAIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_REFINING_DOWNGRADE)), 0xFFFF00, 0, 0, 0);
    break;
  }

  ITEM_INFO refined = g_session.LookupClientItemByIdentity(packet->index);
  refined.refiningLevel = packet->refine;
  g_session.UpdateInventoryItem(refined, 1);
}

// OFFSET: 0x00D4A650
// FUNCTION: fn_21862
void CGameMode::ReceiveItemEffectResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemEffectResultPacket*>(data);
  ITEM_INFO item;
  item.SetItemId(packet->itemId);
  item.identified = 1;
  std::string text;

  switch (packet->type) {
  case ITEM_CREATION_FORGE_SUCCESS:
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_REFINEOK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_SUCCEESS_MSG), item.DisplayName(0).c_str()));
    break;
  case ITEM_CREATION_FORGE_FAILED:
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_REFINEFAIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_FAIL_MSG), item.DisplayName(0).c_str()));
    break;
  case ITEM_CREATION_PHARMACY_SUCCESS:
    if (g_modeMgr.GetGameMode()->scene->player->HasId(EF_PHARMACY_OK)) {
      g_modeMgr.GetGameMode()->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PHARMACY_OK, 0, 0, 0, 0, 0);
    }
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_PHARMACY_OK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_SUCCEESS_MSG), item.DisplayName(0).c_str()).c_str();
    break;
  case ITEM_CREATION_PHARMACY_FAILED:
    if (g_modeMgr.GetGameMode()->scene->player->HasId(EF_PHARMACY_FAIL)) {
      g_modeMgr.GetGameMode()->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PHARMACY_FAIL, 0, 0, 0, 0, 0);
    }
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_PHARMACY_FAIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_FAIL_MSG), item.DisplayName(0).c_str()).c_str();
    break;
  case ITEM_CREATION_RUNE_SUCCESS:
    if (g_modeMgr.GetGameMode()->scene->player->HasId(EF_RUN_MAKE_OK)) {
      g_modeMgr.GetGameMode()->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_RUN_MAKE_OK, 0, 0, 0, 0, 0);
    }
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_RUN_MAKE_OK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_SUCCEESS_MSG), item.DisplayName(0).c_str()).c_str();
    break;
  case ITEM_CREATION_RUNE_FAILED:
    if (g_modeMgr.GetGameMode()->scene->player->HasId(EF_RUN_MAKE_FAILURE)) {
      g_modeMgr.GetGameMode()->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_RUN_MAKE_FAILURE, 0, 0, 0, 0, 0);
    }
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_RUN_MAKE_FAILURE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_FAIL_MSG), item.DisplayName(0).c_str()).c_str();
    break;
  case ITEM_CREATION_CHANGE_MATERIAL_SUCCESS: {
    if (g_modeMgr.GetGameMode()->scene->player->HasId(EF_MIRESULT_MAKE_OK)) {
      g_modeMgr.GetGameMode()->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MIRESULT_MAKE_OK, 0, 0, 0, 0, 0);
    }
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_MIRESULT_MAKE_OK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_FAIL_MSG), item.DisplayName(0).c_str()).c_str();
    UIWindow* window = g_windowMgr.LookupWindow(WID_CHANGEMATERIALWND);
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_REFRESH, 0, 0, 0);
    }
    break;
  }
  case ITEM_CREATION_CHANGE_MATERIAL_FAILED: {
    if (g_modeMgr.GetGameMode()->scene->player->HasId(EF_MIRESULT_MAKE_FAIL)) {
      g_modeMgr.GetGameMode()->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MIRESULT_MAKE_FAIL, 0, 0, 0, 0, 0);
    }
    g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_MIRESULT_MAKE_FAIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    text = FormatOwnedString(LookupMessage(MSI_MAKE_TARGET_FAIL_MSG), item.DisplayName(0).c_str()).c_str();
    UIWindow* window = g_windowMgr.LookupWindow(WID_CHANGEMATERIALWND);
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_REFRESH, 0, 0, 0);
    }
    break;
  }
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_REQ_JOIN_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char answer;
};
#pragma pack(pop)

// OFFSET: 0x00D4AFA0
// FUNCTION: fn_51129
void CGameMode::ReceiveGuildJoinAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_REQ_JOIN_GUILD*>(data);
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  switch (packet->answer) {
  case REQJOINGUILD_ALREADY_OTHERGUILDM:
    {
      const char* text = LookupMessage(MSI_CHARACTER_IS_ALREADY_IN_GUILD);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    }
    break;
  case REQJOINGUILD_REJECT:
    {
      const char* text = LookupMessage(MSI_CHARACTER_REJECT_JOIN_GUILD);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    }
    break;
  case REQJOINGUILD_ACCEPT:
    {
      const char* text = LookupMessage(MSI_CHARACTER_ACCEPT_JOIN_GUILD);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF00, CHAT_MESSAGE_GUILD, 0, 0);
    }
    break;
  case REQJOINGUILD_OVERSIZE:
    {
      const char* text = LookupMessage(MSI_TOO_MANY_PEOPLE_IN_GUILD);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    }
    break;
  case REQJOINGUILD_NOTEXIST_USER:
    {
      const char* text = LookupMessage(MSI_JOINGUILD_NOTEXIST_USER);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    }
    break;
  }
}

// OFFSET: 0x00D691A0
// FUNCTION: fn_22045
void CGameMode::ReceiveCharacterRenameResult(const unsigned char* packet) {
  switch (reinterpret_cast<const ByteValuePacket*>(packet)->value) {
  case STYLING_SHOP_BUY_SUCCESS: {
    PacketIdOnly request;
    request.id = ID_CZ_CLOSE_UI_STYLINGSHOP;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(request.id), &request);
    g_windowMgr.Confirm(LookupMessage(MSI_STYLING_SHOP_SUCCESS), 0, true, false, 0, "메시지", 280, 120, 0);
    g_windowMgr.CloseWindow(WID_STYLINGSHOPWND);
    break;
  }
  case STYLING_SHOP_BUY_FAILED:
  case STYLING_SHOP_BUY_UNKNOWN_2:
    g_windowMgr.Confirm(LookupMessage(MSI_SKILL_FAIL), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  }
}

// OFFSET: 0x00D6B010
// FUNCTION: fn_22066
void CGameMode::ReceiveLapineUpgradeResult(std::int16_t result) {
  if (0 != result) {
    UIWindow* window = g_windowMgr.LookupWindow(WID_LAPINEBOXWND);
    if (window) {
      static_cast<UILapineUpgradeBoxWnd*>(window)->SetWaiting(0);
    }
  } else if (g_windowMgr.LookupWindow(WID_LAPINEUPGRADEBOXWND)) {
    g_windowMgr.CloseWindow(WID_LAPINEUPGRADEBOXWND);
  }
}

// OFFSET: 0x00D6B070
// FUNCTION: fn_22067
void CGameMode::ReceiveLapineBoxResult(std::uint16_t result) {
  if (0 != result) {
    UIWindow* window = g_windowMgr.LookupWindow(WID_LAPINEBOXWND);
    if (window) {
      static_cast<UILapineBoxWnd*>(window)->SetWaiting(0);
    }
  }

  switch (result) {
  case LAPHINE_SYNTHESIS_SUCCESS:
    if (g_windowMgr.LookupWindow(WID_LAPINEBOXWND)) {
      g_windowMgr.CloseWindow(WID_LAPINEBOXWND);
    }
    break;
  case LAPHINE_SYNTHESIS_AMOUNT:
  case LAPHINE_SYNTHESIS_ITEM: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_LAPINEBOXWND);
    if (window) {
      window->SendMsg(nullptr, UM_RECEIVE_MSG, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_LAPINE_FAIL_NOT_ENOUGH_ITEM)), 0, 0, 0);
    }
    break;
  }
  }
}

// OFFSET: 0x00D6BB10
// FUNCTION: fn_22072
void CGameMode::ReceiveRouletteInfo(const unsigned char* packet) {
  const auto* info = reinterpret_cast<const RouletteInfoPacket*>(packet);
  const RouletteInfoSlot* s = info->slots;
  for (int i = 0; i < 42; ++i, ++s) {
    RouletteSlot slot;
    slot.row = s->row;
    slot.column = s->column;
    slot.itemId = s->itemId;
    slot.count = s->count;
    g_rouletteMgr->AddItem(slot);
  }

  g_rouletteMgr->SetAdditionItem(g_rouletteMgr->m_additionItemId);
  if (g_rouletteMgr->m_resultShown == 1) {
    g_rouletteMgr->SetResult(static_cast<unsigned short>(g_rouletteMgr->m_index), 1, 0);
  }

  if (!g_windowMgr.roulletteWnd) {
    g_windowMgr.EnsureWindow(WID_ROULLETTEWND);
  }
}

// OFFSET: 0x00D6D080
// FUNCTION: fn_22084
void CGameMode::BeginCaptchaImage(unsigned short size, const char* key) {
  if (g_windowMgr.LookupWindow(WID_MACRODETECTORWND)) {
    return;
  }

  UIMacroDetectorWnd* window = static_cast<UIMacroDetectorWnd*>(g_windowMgr.EnsureWindow(WID_MACRODETECTORWND));
  if (window) {
    if (std::strncmp(window->m_captchaKey, key, 4) != 0) {
      window->ClearImageData();
    }
    window->Show(WINDOW_HIDDEN);
    memcpy_s(window->m_captchaKey, 4, key, 4);
    window->InitImageData(size);
  }
}

// OFFSET: 0x00D6D130
// FUNCTION: fn_22085
void CGameMode::ReceiveCaptchaImageData(const char* key, const void* data, unsigned short size) {
  UIMacroDetectorWnd* window = static_cast<UIMacroDetectorWnd*>(g_windowMgr.LookupWindow(WID_MACRODETECTORWND));
  if (window && std::strncmp(window->m_captchaKey, key, 4) == 0) {
    window->AddImageData(data, size);
  }
}

// OFFSET: 0x00D6D180
// FUNCTION: fn_22086
void CGameMode::ReceiveWindow99Values(int count, const int* values) {
  if (count <= 0 || !values) {
    return;
  }

  char positive = 0;
  for (int i = 0; i < count; ++i) {
    if (values[i] > 0) {
      ++positive;
    }
  }

  if (positive > 0) {
    UIWindow* window = g_windowMgr.EnsureWindow(WID_SPELLLISTWND);
    if (window) {
      for (int i = 0; i < count; ++i) {
        if (values[i] > 0) {
          window->SendMsg(nullptr, UM_ADDITEM, values[i], 0, 0, 0);
        }
      }
    }
  }
}

// OFFSET: 0x00D6E440
// FUNCTION: fn_22099
void CGameMode::CloseAccountLimitedTool() {
  g_windowMgr.CloseWindow(WID_ACCOUNTLIMITEDTOOLWND);
}

// OFFSET: 0x00D6E450
// FUNCTION: fn_22100
void CGameMode::ReceiveMacroBlackListResult(int result) {
  switch (result) {
  case MCD_TIMEOUT:
    g_windowMgr.Confirm(LookupMessage(MSI_MACRO_DETECTOR_TIME_OVER), 0, true, false, 0, "메시지", 280, 120, 0);
    GetRagConnection().Close();
    g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
    break;
  case MCD_INCORRECT:
    g_windowMgr.Confirm(LookupMessage(MSI_MACRO_DETECTOR_WRONG_ANSWER), 0, true, false, 0, "메시지", 280, 120, 0);
    GetRagConnection().Close();
    g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
    break;
  case MCD_GOOD:
    g_windowMgr.CloseWindow(WID_MACROBLACKLISTCHECKWND);
    g_windowMgr.Confirm(LookupMessage(MSI_MACRO_DETECTOR_CORRECT_ANSWER), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  }
}

// OFFSET: 0x00D6E520
// FUNCTION: fn_22101
void CGameMode::ReceiveMacroDetectorResult(int result) {
  switch (result) {
  case MCD_TIMEOUT:
    g_windowMgr.Confirm(LookupMessage(MSI_MACRO_DETECTOR_TIME_OVER), 0, true, false, 0, "메시지", 280, 120, 0);
    GetRagConnection().Close();
    g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
    break;
  case MCD_INCORRECT:
    g_windowMgr.Confirm(LookupMessage(MSI_MACRO_DETECTOR_WRONG_ANSWER), 0, true, false, 0, "메시지", 280, 120, 0);
    GetRagConnection().Close();
    g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
    break;
  case MCD_GOOD:
    g_windowMgr.CloseWindow(WID_MACRODETECTORWND);
    g_windowMgr.Confirm(LookupMessage(MSI_MACRO_DETECTOR_CORRECT_ANSWER), 0, true, false, 0, "메시지", 280, 120, 0);
    break;
  }
}

// OFFSET: 0x00D71600
// FUNCTION: fn_22134
void CGameMode::ReceiveMacroBlackListCode(unsigned char state, const char* code) {
  UIMacroBlackListCheckWnd* window = static_cast<UIMacroBlackListCheckWnd*>(g_windowMgr.EnsureWindow(WID_MACROBLACKLISTCHECKWND));
  if (window) {
    window->SetCode(state, code);
    PacketIdOnly request;
    request.id = ID_CZ_START_MACROBLUSER_HUMAN_CHECK;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(request.id), &request);
  }
}

// OFFSET: 0x00D1BC20
// FUNCTION: fn_21621
void __stdcall nullsub_467(int) {
}

#pragma pack(push, 1)
struct PACKET_ZC_CASH_EMOTION_ACQUIRE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t packId;
  /* 0004 */ unsigned char hasExpireTime;
  /* 0005 */ std::uint32_t expireTime;
};

struct PACKET_ZC_CASH_EMOTION {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint16_t packId;
  /* 0008 */ std::uint16_t emotionId;
};
#pragma pack(pop)

// OFFSET: 0x00D1BC30
// FUNCTION: fn_51025
void CGameMode::ReceiveCashEmotionAcquire(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_CASH_EMOTION_ACQUIRE*>(data);
  if (packet->hasExpireTime == 0) {
    g_cashEmotionMgr->AcquirePack(packet->packId, 0);
  } else {
    g_cashEmotionMgr->AcquirePack(packet->packId, packet->expireTime);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_BUY_SUCCESS")), 0xFFFF, 0, 0, 0);
  this->RefreshEmotionPurchaseSchedule();
}

// OFFSET: 0x00D1BC90
// FUNCTION: fn_51026
void CGameMode::ReceiveCashEmotion(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_CASH_EMOTION*>(data);
  CRenderObject *actor;
  if (g_session.m_aid == packet->aid) {
    actor = this->scene->player;
  } else {
    actor = this->scene->GetGameActorByAID(packet->aid);
    if (!actor) {
      this->isEmotionRequested = 0;
      return;
    }
  }
  const int first = packet->packId;
  const int second = packet->emotionId;
  actor->SendMsg(nullptr, AM_CASH_EMOTION, first, second, 0, 0, 0, 0);
}

#pragma pack(push, 1)
struct PACKET_ZC_CASH_EMOTION_PURCHASE_RESULT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t packId;
  /* 0004 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D1BD00
// FUNCTION: fn_51120
void CGameMode::ReceiveCashEmotionPurchaseResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_CASH_EMOTION_PURCHASE_RESULT*>(data);
  switch (packet->result) {
  case CASH_EMOTION_PURCHASE_INSUFFICIENT_NYANGVINE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_NOT_ENOUGH_NYANGVINE")), 0xFF, 0, 0, 0);
    break;
  case CASH_EMOTION_PURCHASE_SALE_EXPIRED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_FAIL_DATE")), 0xFF, 0, 0, 0);
    this->RefreshEmotionSaleSchedule();
    break;
  case CASH_EMOTION_PURCHASE_ALREADY_PURCHASED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_FAIL_ALREADY_BUY")), 0xFF, 0, 0, 0);
    break;
  case CASH_EMOTION_PURCHASE_OTHER_SALE_PURCHASED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_FAIL_ANOTHER_SALE_BUY")), 0xFF, 0, 0, 0);
    break;
  case CASH_EMOTION_PURCHASE_BASIC_SKILL_LEVEL_TOO_LOW:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_NOT_ENOUGH_BASICSKILL_LEVEL")), 0xFF, 0,
                           0, 0);
    break;
  case CASH_EMOTION_PURCHASE_SALE_NOT_STARTED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_NOT_YET_SALE_START_TIME")), 0xFF, 0, 0, 0);
    this->RefreshEmotionSaleSchedule();
    break;
  default:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_FAIL_UNKNOWN")), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D1BE00
// FUNCTION: fn_21622
void __stdcall nullsub_468(int) {
}

// OFFSET: 0x00D6AD60
// FUNCTION: fn_22063
void CGameMode::ReceiveMacroReporterList(int count, const int* aids) {
  if (count <= 0) {
    return;
  }

  UIMacroReporterWnd* window = static_cast<UIMacroReporterWnd*>(g_windowMgr.LookupWindow(WID_MACROREPORTERWND));
  if (!window) {
    return;
  }

  for (int i = 0; i < count; ++i) {
    window->AddActorByAID(aids[i]);
  }
}

// OFFSET: 0x00D1C050
// FUNCTION: fn_21624
void CGameMode::ReceiveStorageClose(const AchievementStatePacket* packet) {
  if (2 == packet->type) {
    g_windowMgr.Confirm(LookupMessage(MSI_GUILD_STORAGE_CLOSE_TIMEOUT), 0, true, true, 0, "메시지", 280, 120, 0);
    g_windowMgr.LookupWindow(WID_ITEMSTOREWND)->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_ITEMSTOREWND);
  } else if (UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMSTOREWND)) {
    window->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_ITEMSTOREWND);
  }

  g_session.ClearCartItems();
  g_session.m_buyingStoreMode = 0;
  g_session.m_buyingStoreDbNumber = 0;
  g_session.m_buyingStoreNoPermission = 0;
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_CREATE_CHATROOM {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D1C100
// FUNCTION: fn_51027
void CGameMode::ReceiveChatRoomCreateAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_CREATE_CHATROOM*>(data);
  this->isWaitingEnterRoom = 0;
  switch (packet->result) {
  case ENTERROOM_FULL: {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ROOM_IS_MADE)), 0xFFFF00, 0, 0, 0);
    UIWindow *window = g_windowMgr.EnsureWindow(WID_CHATROOMWND);
    this->chatRoom.memberCount = 1;
    window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->chatRoom.title), 0, 0, 0);
    window->SendMsg(nullptr, UM_CLEARMEMBER, 0, 0, 0, 0);
    window->SendMsg(nullptr, UM_ADDMEMBER, reinterpret_cast<std::intptr_t>(g_session.DecodePlayerName()), CHAT_ROOM_ROLE_OWNER, 0, 0);
    break;
  }
  case ENTERROOM_WRONG_PASSWORD:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TOO_MANY_ROOM)), 0xFF, 0, 0, 0);
    return;
  case ENTERROOM_KICKED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SAME_ROOM_TITLE)), 0xFF, 0, 0, 0);
    return;
  }
}

// OFFSET: 0x00D6C460
// FUNCTION: fn_22081
void CGameMode::ReceiveAchievementList(int count, int score, short achievementLevel, int completed, int total, const AchievementRecordPacket* packets) {
  g_session.achievementScore = score;
  g_session.achievementLevel = achievementLevel;
  g_session.achievementCompleted = completed;
  g_session.achievementTotal = total;

  for (int i = 0; i < count; ++i) {
    g_session.UpdateAchievementRecord(packets[i]);
    if (packets[i].rewarded == 1) {
      g_session.AddAchievementJobTitle(packets[i].id);
    }
  }

  UIWindow* window = g_windowMgr.LookupWindow(WID_ACHIEVEMENTWND);
  if (window != nullptr) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D1A0A0
// FUNCTION: fn_21615
void CGameMode::OpenServiceWindow(unsigned char type) {
  switch (type) {
  case SERVICE_WINDOW_BANK:
    if (!g_windowMgr.LookupWindow(WID_BANKWND)) {
      AccountRequestPacket request;
      request.id = ID_CZ_REQ_BANKING_CHECK;
      request.aid = g_session.m_aid;
      GetRagConnection().Send(sizeof(request), &request);
    }
    break;
  case SERVICE_WINDOW_STYLING:
    if (g_windowMgr.LookupWindow(WID_SAYDIALOGWND)) {
      this->SendMsg(MM_CLOSE_DIALOG, 0, 0, 0, 0);
    }
    if (!g_windowMgr.LookupWindow(WID_STYLINGSHOPWND)) {
      g_windowMgr.EnsureWindow(WID_STYLINGSHOPWND);
    }
    break;
  case SERVICE_WINDOW_CAPTCHA_REGISTRATION:
    g_windowMgr.EnsureWindow(WID_CAPTCHAREGISTERWND);
    break;
  case SERVICE_WINDOW_MACRO_REPORT:
    g_windowMgr.EnsureWindow(WID_MACROREPORTERWND);
    break;
  case SERVICE_WINDOW_CHANGE_MATERIAL:
    g_windowMgr.EnsureWindow(WID_CHANGEMATERIALWND);
    break;
  }
}

// OFFSET: 0x00D693E0
// FUNCTION: fn_22047
void CGameMode::ReceiveWindow328Result(int result, int value) {
  if (result == ATTENDANCE_CHECK_SUCCESS) {
    UIWindow* window = g_windowMgr.LookupWindow(WID_CHECKATTENDANCEWND);
    if (window) {
      window->SendMsg(nullptr, UM_SETINFO, value * 10 + 1, 0, 0, 0);
    }
  } else if (result == ATTENDANCE_CHECK_FAIL_RESTART) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHECK_ATTENDANCE_FAIL_RESTART)), 0xFF, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_CHECKATTENDANCEWND);
  }
}

// OFFSET: 0x00D69460
// FUNCTION: fn_22048
void CGameMode::ReceiveRouletteClose(const unsigned char* packet) {
  switch (reinterpret_cast<const ByteValuePacket*>(packet)->value) {
  case CLOSE_ROULETTE_SUCCESS:
    g_rouletteMgr->Reset();
    if (g_windowMgr.roulletteWnd) {
      g_windowMgr.CloseWindow(WID_ROULLETTEWND);
    }
    break;
  case CLOSE_ROULETTE_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_CLOSE_ROULLETTE)), 0x6464FF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6A920
// FUNCTION: fn_22059
void CGameMode::ReceiveWindow227Result(const unsigned char* packet) {
  const auto* result = reinterpret_cast<const Window227ResultPacket*>(packet);
  const int index = result->index;
  const int quantity = result->quantity;

  switch (result->result) {
  case MERGE_ITEM_SUCCESS: {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MERGE_ITEM_SUCCESS)), 0x64FFFF, 0, 0, 0);
    UIWindow* window = g_windowMgr.LookupWindow(WID_MERGEITEMWND);
    if (window) {
      window->SendMsg(nullptr, UM_REFRESH, index, quantity, 0, 0);
    }
    break;
  }
  case MERGE_ITEM_FAILED_NOT_MERGE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MERGE_ITEM_FAILED_NOT_MERGE)), 0xFF, 0, 0, 0);
    break;
  case MERGE_ITEM_FAILED_MAX_COUNT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MERGE_ITEM_FAILED_MAX_COUNT)), 0xFF, 0, 0, 0);
    break;
  }

  g_windowMgr.CloseWindow(WID_MERGEITEMWND);
}

// OFFSET: 0x00D6AB60
// FUNCTION: fn_22061
void CGameMode::ReceiveRouletteOpen(const unsigned char* packet) {
  const auto* open = reinterpret_cast<const RouletteOpenPacket*>(packet);
  switch (open->result) {
  case OPEN_ROULETTE_SUCCESS: {
    g_rouletteMgr->m_serial = open->serial;
    g_rouletteMgr->m_stage = open->stage;
    g_rouletteMgr->SetAdditionItem(open->additionItemId);
    RouletteMgr* manager = g_rouletteMgr;
    manager->SetPoints(open->goldPoint, open->silverPoint, open->bronzePoint);
    const unsigned char index = open->index;
    g_rouletteMgr->SetResult(index, index != 0xFF, 0);
    if (index != 0xFF) {
      g_rouletteMgr->SetQuad(
        (open->index + open->stage) * 36 + 173, 341 - open->stage * 40, static_cast<int>(g_renderer->viewport.width * 0.5 - 320.0),
      static_cast<int>(g_renderer->viewport.height * 0.5 - 240.0));
    }

    if (g_rouletteMgr->m_items.size() == 0) {
      PacketIdOnly request;
      request.id = ID_CZ_REQ_ROULETTE_INFO;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(request.id), &request);
    } else if (!g_windowMgr.roulletteWnd) {
      g_windowMgr.EnsureWindow(WID_ROULLETTEWND);
    }
    break;
  }
  case OPEN_ROULETTE_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_OPEN_ROULLETTE)), 0x6464FF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6ACE0
// FUNCTION: fn_22062
void CGameMode::ReceiveRodexOpen(const unsigned char* packet) {
  const auto* open = reinterpret_cast<const RodexOpenPacket*>(packet);
  if (open->result == 1) {
    if (!g_windowMgr.rodexComposeWnd) {
      g_session.RestoreSelectionItems();
      g_session.ClearItemQuantities();
      g_windowMgr.EnsureWindow(WID_RODEXCOMPOSEWND);
      const char* recipient = open->recipient;
      if (recipient) {
        static_cast<UIRodexContentsWnd*>(static_cast<UIWindow*>(g_windowMgr.rodexComposeWnd))->SetContentsText(recipient);
      }
    }
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_TO_WRITE_MAIL)), 0x64FFFF, 0, 0, 0);
  }
}

// OFFSET: 0x00D6ADA0
// FUNCTION: fn_22064
void CGameMode::ReceiveCaptchaPreview(int result, unsigned short size, const char* key) {
  switch (result) {
  case CAPTCHA_PREVIEW_SUCCESS: {
    UICaptchaPreviewWnd* window = static_cast<UICaptchaPreviewWnd*>(g_windowMgr.LookupWindow(WID_CAPTCHAPREVIEWWND));
    if (!window) {
      window = static_cast<UICaptchaPreviewWnd*>(g_windowMgr.EnsureWindow(WID_CAPTCHAPREVIEWWND));
      if (!window) {
        return;
      }
    }

    if (std::strncmp(window->m_captchaKey, key, 4) != 0) {
      window->ClearImageData();
    }
    window->Show(WINDOW_HIDDEN);
    memcpy_s(window->m_captchaKey, 4, key, 4);
    window->InitImageData(size);
    break;
  }
  case CAPTCHA_PREVIEW_INVALID_ID:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("wrong captcha ID."), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6B8F0
// FUNCTION: fn_22070
void CGameMode::ReceiveStackedItemReturn(const unsigned char* packet) {
  const auto* result = reinterpret_cast<const StackedItemReturnPacket*>(packet);
  if (result->result == 1) {
    g_session.ReturnStackedItem(result->index, result->count);
    g_session.rodexAttachedWeight = result->weight;
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_WND_OVERFULL)), 0x64FFFF, 0, 0, 0);
  }
}

// OFFSET: 0x00D6E0B0
// FUNCTION: fn_22095
void CGameMode::ReceiveRodexRecipient(int id, unsigned short job, unsigned short level, const char* name) {
  if (id) {
    if (g_windowMgr.rodexComposeWnd) {
      g_windowMgr.rodexComposeWnd->SetRecipient(id, job, level, name);
    }
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILE_MAIL_RECIEVER_INFO)), 0x64FFFF, 0, 0, 0);
  }
}

struct BuyingStoreResultPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::int16_t result;
  /* 0004 */ std::int16_t permission;
};

// OFFSET: 0x00D1D460
// FUNCTION: fn_21629
void CGameMode::ReceiveBuyingStoreResult(const BuyingStoreResultPacket* packet) {
  char text[250];
  const std::int16_t result = packet->result;
  if (GUILD_STORAGE_OPEN_ERROR == result) {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_GUILD_STORAGE_OPEN_ERROR));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else if (GUILD_STORAGE_OPEN_NO_GUILD == result) {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_GUILD_STORAGE_OPEN_NO_JOIN_GUILD));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else if (GUILD_STORAGE_OPEN_IN_USE == result) {
    g_session.m_buyingStoreNoPermission = 1;
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_GUILD_STORAGE_WARNING_USING_ANOTHER_MEMBER));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else if (GUILD_STORAGE_OPEN_SUCCESS == result) {
    g_session.m_buyingStoreMode = 1;
    const std::int16_t permission = packet->permission;
    g_session.m_buyingStoreDbNumber = permission;
    if (permission == 0) {
      std::memset(text, 0, 250);
      std::sprintf(text, LookupMessage(MSI_GUILD_STORAGE_PERMISSON_WARNING_MSG));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
    }
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_REMEMBER_WARPPOINT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D1D570
// FUNCTION: fn_51121
void CGameMode::ReceiveWarpPointRememberAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_REMEMBER_WARPPOINT*>(data);
  switch (packet->result) {
  case WARPPOINT_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_WARPPOINTSTORED)), 0xFFFF00, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_WARPPOINTSTORED)), 0xFFFF00, 0, 0, 0);
    break;
  case WARPPOINT_LOW_LEVEL:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOTENOUGHSKILLLEVEL)), 0xFF, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOTENOUGHSKILLLEVEL)), 0xFF, 0, 0, 0);
    break;
  case WARPPOINT_NOT_LEARNED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOWARPSKILL)), 0xFF, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOWARPSKILL)), 0xFF, 0, 0, 0);
    break;
  case WARPPOINT_NOT_LEARNED_LV2:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOWARPSKILL2)), 0xFF, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOWARPSKILL2)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D18BA0
// FUNCTION: fn_21600
void CGameMode::SetActorGroupMemberVisible(std::uint32_t aid, int value) {
  CGameActor* actor = this->scene->GetGameActorByAID(aid);
  if (actor) {
    actor->SetGroupMemberVisible(value);
  }
}

// OFFSET: 0x00D197D0
// FUNCTION: fn_21608
void CGameMode::IgnoreRemovedPacket13(const unsigned char*) {
}

// OFFSET: 0x00D197E0
// FUNCTION: fn_21609
void CGameMode::IgnoreRemovedPacket14(const unsigned char*) {
}

// OFFSET: 0x00D198E0
// FUNCTION: fn_21611
void CGameMode::IgnoreRemovedPacket15(const unsigned char*) {
}

// OFFSET: 0x00D19EE0
// FUNCTION: fn_21614
void CGameMode::IgnoreRemovedPacket16(const unsigned char*) {
}

#pragma pack(push, 1)
struct PACKET_ZC_PROGRESSBAR_UNIT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t color;
  /* 000A */ int time;
};
#pragma pack(pop)

// OFFSET: 0x00D19EF0
// FUNCTION: fn_50856
void CGameMode::ReceiveActorProgress(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_PROGRESSBAR_UNIT*>(data);
  if (CRenderObject *actor = this->scene->GetGameActorByAID(packet->aid)) {
    actor->SendMsg(nullptr, AM_MAKE_SKILL_RECHARGEGAGE, static_cast<std::uint32_t>(packet->time * 1000), 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D6C080
// FUNCTION: fn_22078
void CGameMode::ReceiveItemSlotAddOptions(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemSlotAddOptionsPacket*>(data);
  if (packet->quantity < 0) {
    g_modeMgr.currentMode->SendMsg(MM_CANCEL_EXCHANGE_ITEM, 0, 0, 0, 0);
  }

  if (packet->itemId == ITEMID_NONE) {
    g_session.SetOtherExchangeMoney(packet->quantity);
    return;
  }

  ITEM_INFO item;
  item.itemType = packet->type;
  item.SetItemId(packet->itemId);
  item.quantity = packet->quantity;
  item.damaged = packet->damaged;
  item.identified = packet->identified;
  item.refiningLevel = packet->refine;
  for (int card = 0; card < 4; ++card) {
    item.cards[card] = packet->cards[card];
  }
  item.itemIndex = 0xFFFFFFFF;
  item.optionCount = CountItemSlotOptions(packet->options);
  for (int index = 0; index < item.optionCount; ++index) {
    item.options[index] = packet->options[index];
  }
  item.location = packet->location;
  item.sprite = packet->viewSprite;
  g_session.AddItemSlot(item);
}

// OFFSET: 0x00D6C240
// FUNCTION: fn_22079
void CGameMode::ReceiveItemSlotAddGrade(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemSlotAddGradePacket*>(data);
  if (packet->quantity < 0) {
    g_modeMgr.currentMode->SendMsg(MM_CANCEL_EXCHANGE_ITEM, 0, 0, 0, 0);
  }

  if (packet->itemId == ITEMID_NONE) {
    g_session.SetOtherExchangeMoney(packet->quantity);
    return;
  }

  ITEM_INFO item;
  item.itemType = packet->type;
  item.SetItemId(packet->itemId);
  item.quantity = packet->quantity;
  item.damaged = packet->damaged;
  item.identified = packet->identified;
  item.refiningLevel = packet->refine;
  for (int card = 0; card < 4; ++card) {
    item.cards[card] = packet->cards[card];
  }
  item.itemIndex = 0xFFFFFFFF;
  item.optionCount = CountItemSlotOptions(packet->options);
  for (int index = 0; index < item.optionCount; ++index) {
    item.options[index] = packet->options[index];
  }
  item.location = packet->location;
  item.sprite = packet->viewSprite;
  item.grade = packet->grade;
  g_session.AddItemSlot(item);
}

// OFFSET: 0x00D6D7E0
// FUNCTION: fn_22090
void CGameMode::ReceiveGuildAgitOwnershipChange(unsigned char value, std::uint32_t removeAid, std::uint32_t addAid) {
  GuildInfo* guildInfo = &g_guildInfo;
  if (g_session.IsLocalPlayerAid(removeAid) == 1) {
    guildInfo->RemoveAgitId(value);
  } else if (g_session.IsLocalPlayerAid(addAid) == 0) {
    guildInfo->AddAgitId(value);
  }

  if (g_windowMgr.guildInfoManageWnd) {
    g_windowMgr.guildInfoManageWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D6DDD0
// FUNCTION: fn_22093
void CGameMode::ReceiveItemOptionsRefresh(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemOptionsRefreshPacket*>(data);
  if (!packet) {
    return;
  }

  ITEM_INFO item = g_session.LookupClientItemByIdentity(packet->index);
  if (item.itemIndex > 0) {
    item.refiningLevel = packet->refine;
    item.optionCount = CountItemSlotOptions(packet->options);
    for (int index = 0; index < item.optionCount; ++index) {
      item.options[index] = packet->options[index];
    }
    g_session.UpdateInventoryItem(item, 1);
  }
}

// OFFSET: 0x00D06410
// FUNCTION: fn_21575
int GetBaseJob(int job) {
  switch (job) {
  case JT_NOVICE:
  case JT_NOVICE_H:
  case JT_NOVICE_B:
    return JT_NOVICE;
  case JT_SWORDMAN:
  case JT_SWORDMAN_H:
  case JT_SWORDMAN_B:
    return JT_SWORDMAN;
  case JT_MAGICIAN:
  case JT_MAGICIAN_H:
  case JT_MAGICIAN_B:
    return JT_MAGICIAN;
  case JT_ARCHER:
  case JT_ARCHER_H:
  case JT_ARCHER_B:
    return JT_ARCHER;
  case JT_ACOLYTE:
  case JT_ACOLYTE_H:
  case JT_ACOLYTE_B:
    return JT_ACOLYTE;
  case JT_MERCHANT:
  case JT_MERCHANT_H:
  case JT_MERCHANT_B:
    return JT_MERCHANT;
  case JT_THIEF:
  case JT_THIEF_H:
  case JT_THIEF_B:
    return JT_THIEF;
  case JT_KNIGHT:
  case JT_KNIGHT_H:
  case JT_KNIGHT_B:
  case JT_RUNE_KNIGHT:
  case JT_RUNE_KNIGHT_H:
  case JT_RUNE_KNIGHT_B:
  case JT_DRAGON_KNIGHT:
    return JT_KNIGHT;
  case JT_PRIEST:
  case JT_PRIEST_H:
  case JT_PRIEST_B:
  case JT_ARCHBISHOP:
  case JT_ARCHBISHOP_H:
  case JT_ARCHBISHOP_B:
  case JT_CARDINAL:
    return JT_PRIEST;
  case JT_WIZARD:
  case JT_WIZARD_H:
  case JT_WIZARD_B:
  case JT_WARLOCK:
  case JT_WARLOCK_H:
  case JT_WARLOCK_B:
  case JT_ARCH_MAGE:
    return JT_WIZARD;
  case JT_BLACKSMITH:
  case JT_BLACKSMITH_H:
  case JT_BLACKSMITH_B:
  case JT_MECHANIC:
  case JT_MECHANIC_H:
  case JT_MECHANIC_B:
  case JT_MEISTER:
    return JT_BLACKSMITH;
  case JT_HUNTER:
  case JT_HUNTER_H:
  case JT_HUNTER_B:
  case JT_RANGER:
  case JT_RANGER_H:
  case JT_RANGER_B:
  case JT_WINDHAWK:
    return JT_HUNTER;
  case JT_ASSASSIN:
  case JT_ASSASSIN_H:
  case JT_ASSASSIN_B:
  case JT_GUILLOTINE_CROSS:
  case JT_GUILLOTINE_CROSS_H:
  case JT_GUILLOTINE_CROSS_B:
  case JT_SHADOW_CROSS:
    return JT_ASSASSIN;
  case JT_CRUSADER:
  case JT_CRUSADER_H:
  case JT_CRUSADER_B:
  case JT_ROYAL_GUARD:
  case JT_ROYAL_GUARD_H:
  case JT_ROYAL_GUARD_B:
  case JT_IMPERIAL_GUARD:
    return JT_CRUSADER;
  case JT_MONK:
  case JT_MONK_H:
  case JT_MONK_B:
  case JT_SURA:
  case JT_SURA_H:
  case JT_SURA_B:
  case JT_INQUISITOR:
    return JT_MONK;
  case JT_SAGE:
  case JT_SAGE_H:
  case JT_SAGE_B:
  case JT_SORCERER:
  case JT_SORCERER_H:
  case JT_SORCERER_B:
  case JT_ELEMENTAL_MASTER:
    return JT_SAGE;
  case JT_ROGUE:
  case JT_ROGUE_H:
  case JT_ROGUE_B:
  case JT_SHADOW_CHASER:
  case JT_SHADOW_CHASER_H:
  case JT_SHADOW_CHASER_B:
  case JT_ABYSS_CHASER:
    return JT_ROGUE;
  case JT_ALCHEMIST:
  case JT_ALCHEMIST_H:
  case JT_ALCHEMIST_B:
  case JT_GENETIC:
  case JT_GENETIC_H:
  case JT_GENETIC_B:
  case JT_BIOLO:
    return JT_ALCHEMIST;
  case JT_BARD:
  case JT_BARD_H:
  case JT_BARD_B:
  case JT_MINSTREL:
  case JT_MINSTREL_H:
  case JT_MINSTREL_B:
  case JT_TROUBADOUR:
    return JT_BARD;
  case JT_DANCER:
  case JT_DANCER_H:
  case JT_DANCER_B:
  case JT_WANDERER:
  case JT_WANDERER_H:
  case JT_WANDERER_B:
  case JT_TROUVERE:
    return JT_DANCER;
  case JT_SUPERNOVICE:
  case JT_SUPERNOVICE_B:
  case JT_SUPERNOVICE2:
  case JT_SUPERNOVICE2_B:
  case JT_HYPER_NOVICE:
    return JT_SUPERNOVICE;
  case JT_NINJA:
  case JT_KAGEROU:
  case JT_OBORO:
  case JT_NINJA_B:
  case JT_KAGEROU_B:
  case JT_OBORO_B:
  case JT_SHINKIRO:
  case JT_SHIRANUI:
    return JT_NINJA;
  case JT_GUNSLINGER:
  case JT_REBELLION:
  case JT_GUNSLINGER_B:
  case JT_REBELLION_B:
  case JT_NIGHT_WATCH:
    return JT_GUNSLINGER;
  case JT_TAEKWON:
  case JT_TAEKWON_B:
    return JT_TAEKWON;
  case JT_STAR:
  case JT_STAR_B:
  case JT_STAR_EMPEROR:
  case JT_STAR_EMPEROR_B:
  case JT_SKY_EMPEROR:
    return JT_STAR;
  case JT_LINKER:
  case JT_LINKER_B:
  case JT_SOUL_REAPER:
  case JT_SOUL_REAPER_B:
  case JT_SOUL_ASCETIC:
    return JT_LINKER;
  case JT_DO_SUMMONER:
  case JT_DO_SUMMONER_B:
  case JT_SPIRIT_HANDLER:
    return JT_DO_SUMMONER;
  case JT_DRUID:
  case JT_DRUID_B:
  case JT_KARNOS:
  case JT_KARNOS_B:
  case JT_ALITEA:
    return JT_DRUID;
  }
  return job;
}

#pragma pack(push, 1)
struct TypedNoticePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t type;
  /* 0004 */ int first;
  /* 0008 */ int second;
};

struct RodexMailReturnPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int64_t mailId;
  /* 000A */ unsigned char type;
  /* 000B */ unsigned char result;
};

struct ActorStatusValuePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int status;
  /* 000A */ int value;
};

struct PartyMemberEffectPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int type;
};

struct ExtraInventoryResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ int itemId;
};
#pragma pack(pop)

// OFFSET: 0x00D1A1C0
// FUNCTION: fn_21616
void CGameMode::ReceiveTypedNotice(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const TypedNoticePacket*>(data);
  switch (packet->type) {
  case RANKING_POINT_BLACKSMITH:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_BLACKSMITH_POINT), packet->first, packet->second).c_str()), 0xCDCDCD, 0, 0, 0);
    break;
  case RANKING_POINT_ALCHEMIST:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_ALCHEMIST_POINT), packet->first, packet->second).c_str()), 0xCDFFCD, 0, 0, 0);
    break;
  case RANKING_POINT_TAEKWON:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_TAEKWON_POINT), packet->first, packet->second).c_str()), 0xFFCDCD, 0, 0, 0);
    break;
  case RANKING_POINT_KILLER:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_KILLER_POINT), packet->first, packet->second).c_str()), 0xCDCDCD, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6BE80
// FUNCTION: fn_22076
void CGameMode::ReceiveRodexMailReturn(const unsigned char* data) {
  if (g_windowMgr.rodexContentsWnd) {
    g_windowMgr.rodexContentsWnd->SetZenyButtonDisabled(0);
  }

  const auto* packet = reinterpret_cast<const RodexMailReturnPacket*>(data);
  switch (packet->result) {
  case MAIL_ZENY_CLAIM_SUCCESS: {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GET_ZENY_FROM_MAIL_SUCCEED)), 0x64FFFF, 0, 0, 0);
    switch (packet->type) {
    case MAIL_INBOX_NORMAL: {
      RodexMailMap::iterator mail = g_rodexMailStore->m_normalMails.find(packet->mailId);
      if (mail != g_rodexMailStore->m_normalMails.end()) {
        mail->second.type -= 2;
      }
      break;
    }
    case MAIL_INBOX_ACCOUNT: {
      RodexMailMap::iterator mail = g_rodexMailStore->m_accountMails.find(packet->mailId);
      if (mail != g_rodexMailStore->m_accountMails.end()) {
        mail->second.type -= 2;
      }
      break;
    }
    case MAIL_INBOX_RETURNED: {
      RodexMailMap::iterator mail = g_rodexMailStore->m_returnedMails.find(packet->mailId);
      if (mail != g_rodexMailStore->m_returnedMails.end()) {
        mail->second.type -= 2;
      }
      break;
    }
    }

    if (g_windowMgr.rodexContentsWnd) {
      g_windowMgr.rodexContentsWnd->DisableZenyButton();
    }
    break;
  }
  case MAIL_ZENY_CLAIM_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GET_ZENY_FROM_MAIL_FAILED)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ZENY_CLAIM_ZENY_LIMIT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GET_ZENY_FROM_MAIL_OVERAMOUNT)), 0x64FFFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D73E00
// FUNCTION: fn_22144
void CGameMode::ReceiveActorStatusValuePacket(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ActorStatusValuePacket*>(data);
  this->ReceiveActorStatusValue(packet->aid, packet->status, packet->value);
}

// OFFSET: 0x00D73E20
// FUNCTION: fn_22145
void CGameMode::ReceivePartyMemberEffect(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PartyMemberEffectPacket*>(data);
  auto* actor = static_cast<EffectActor*>(this->scene->GetGameActorByAID(packet->aid));
  if (!actor) {
    return;
  }

  switch (packet->type) {
  case LEVELUP_EFFECT:
    actor->LaunchEffect(EF_ANGEL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case JOBLEVELUP_EFFECT:
    actor->LaunchEffect(EF_JOBLVUP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case LEVELUP_EFFECT2:
    actor->LaunchEffect(EF_ANGEL2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case LEVELUP_EFFECT3:
    actor->LaunchEffect(EF_ANGEL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case JOBLEVELUP_EFFECT2:
    actor->LaunchEffect(EF_JOBLVUP50, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case REFINING_FAIL_EFFECT:
    actor->LaunchEffect(EF_REFINEFAIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case REFINING_SUCCESS_EFFECT:
    actor->LaunchEffect(EF_REFINEOK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case MAKEITEM_AM_SUCCESS_EFFECT:
    actor->LaunchEffect(EF_PHARMACY_OK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case MAKEITEM_AM_FAIL_EFFECT:
    actor->LaunchEffect(EF_PHARMACY_FAIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case GAME_OVER_EFFECT:
    g_session.m_whisperOption0 = 1;
    break;
  }
}

// OFFSET: 0x00D79FD0
// FUNCTION: fn_22185
__declspec(noinline) void CGameMode::SetClairvoyance(unsigned char enable) {
  if (enable == 1) {
    ActiveSkillEffect effect;
    effect.id = 184;
    effect.expiration = 999999;
    effect.totalDuration = 9999;
    effect.remainingDuration = 9999;
    effect.value1 = 0;
    g_activeSkillEffects.push_back(effect);
    return;
  }

  std::vector<ActiveSkillEffect>::iterator it = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& effect) {
    return effect.id == EFST_CLAIRVOYANCE;
  });
  if (g_activeSkillEffects.end() != it) {
    g_activeSkillEffects.erase(it);
  }
}

// OFFSET: 0x00D73960
// FUNCTION: fn_22141
void CGameMode::ShowFormattedNotice(unsigned short messageId, std::uint32_t color, int argument) {
  std::string text = FormatOwnedString(LookupMessage(messageId), argument);
  if (!text.empty()) {
    if (2962 == messageId) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), color, CHAT_MESSAGE_CALL_NOTIFY, 0, 0);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), color, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D6BC40
// FUNCTION: fn_22074
void CGameMode::ReceiveCaptchaUploadRequest(const std::uint32_t* sessionId, int result) {
  switch (result) {
  case CAPTCHA_UPLOAD_FAILED_ANSWER:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_FAILED_REGISTER_ANSWER)), 0xFF, 0, 0, 0);
    break;
  case CAPTCHA_UPLOAD_SUCCESS: {
    auto* window = static_cast<UICaptchaRegisterWnd*>(g_windowMgr.LookupWindow(WID_CAPTCHAREGISTERWND));
    if (!window) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MACRO_FAILED_REGISTER_CAPTCHA)), 0xFF, 0, 0, 0);
    } else {
      g_timeScheduler->AddSchedule(new CCaptchaUploadSchedule(_Xtime_get_ticks(), sessionId, window->m_decompressedSize, window->m_decompressedData));
    }
    break;
  }
  }
}

// OFFSET: 0x00D6A9F0
// FUNCTION: fn_22060
void CGameMode::ReceiveExtraInventoryResult(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ExtraInventoryResultPacket*>(data);
  switch (packet->result) {
  case INVENTORY_EXPANSION_SUCCESS: {
    const int nextSlots = g_session.extraInventorySlots + 110;
    const int slots = g_session.extraInventorySlots + 100;
    const char* name = FindItemDescription(packet->itemId).identifiedName;
    const char* format = LookupMessage(MSI_INVENTORY_EXTEND);
    const int answer = g_windowMgr.Confirm(FormatOwnedString(format, name, slots, nextSlots).c_str(), 2, false, false, 0, "메시지", 280, 120, 0);
    if (answer != 187) {
      this->SendMsg(MM_CLOSE_MSGBOX_EXTEND_BODYITEM_SIZE, 0, 0, 0, 0);
      break;
    }
    this->SendMsg(MM_REQ_EXTEND_BODYITEM_SIZE, 0, 0, 0, 0);
    break;
  }
  case INVENTORY_EXPANSION_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED)), 0xFF, 0, 0, 0);
    break;
  case INVENTORY_EXPANSION_BUSY:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED_ANOTHER_WORK)), 0xFF, 0, 0, 0);
    break;
  case INVENTORY_EXPANSION_NO_ITEM:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED_NO_ITEM)), 0xFF, 0, 0, 0);
    break;
  case INVENTORY_EXPANSION_MAXIMUM_EXCEEDED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVENTORY_EXTEND_FAILED_MAX_OVER)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D6FEA0
// FUNCTION: fn_22128
void CGameMode::ReceiveWindow348Result(unsigned char result, std::int16_t index) {
  switch (result) {
  case ITEM_REFORM_SUCCESS: {
    g_windowMgr.CloseWindow(WID_ITEMREFORMWND);
    g_effectMgr->Spawn(g_session.m_aid, EF_GRADE_ENCHANT_SUCCESS, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    ITEM_INFO item = g_session.LookupClientItemByIdentity(index);
    if (item.itemIndex <= 0) {
      return;
    }
    UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
    if (window) {
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 1, 0, 0);
    }
    break;
  }
  case ITEM_REFORM_NOT_ENOUGH_MATERIAL: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMREFORMWND);
    if (window) {
      window->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_REFORM_WARNNING_NOT_ENOUGH_MATERIAL)), 0, 0, 0);
    }
    break;
  }
  }
}

// OFFSET: 0x00D69E60
// FUNCTION: fn_22056
void CGameMode::ReceiveRodexItemReturn(const unsigned char* data) {
  if (g_windowMgr.rodexContentsWnd) {
    g_windowMgr.rodexContentsWnd->SetItemButtonDisabled(0);
  }

  const auto* packet = reinterpret_cast<const RodexMailReturnPacket*>(data);
  switch (packet->result) {
  case MAIL_ITEM_CLAIM_SUCCESS: {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GET_ITEMS_FROM_MAIL_SUCCEED)), 0x64FFFF, 0, 0, 0);
      g_session.ClearItemQuantities();
    switch (packet->type) {
    case MAIL_INBOX_NORMAL: {
      RodexMailMap::iterator mail = g_rodexMailStore->m_normalMails.find(packet->mailId);
      if (mail != g_rodexMailStore->m_normalMails.end()) {
        mail->second.type -= 4;
      }
      break;
    }
    case MAIL_INBOX_ACCOUNT: {
      RodexMailMap::iterator mail = g_rodexMailStore->m_accountMails.find(packet->mailId);
      if (mail != g_rodexMailStore->m_accountMails.end()) {
        mail->second.type -= 4;
      }
      break;
    }
    case MAIL_INBOX_RETURNED: {
      RodexMailMap::iterator mail = g_rodexMailStore->m_returnedMails.find(packet->mailId);
      if (mail != g_rodexMailStore->m_returnedMails.end()) {
        mail->second.type -= 4;
      }
      break;
    }
    }

    if (g_windowMgr.rodexContentsWnd) {
      g_windowMgr.rodexContentsWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      g_windowMgr.rodexContentsWnd->DisableItemButton();
    }
    if (g_windowMgr.rodexInboxWnd) {
      static_cast<UIWindow*>(g_windowMgr.rodexInboxWnd)->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    }
    break;
  }
  case MAIL_ITEM_CLAIM_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GET_ITEMS_FROM_MAIL_FAILED)), 0x64FFFF, 0, 0, 0);
    break;
  case MAIL_ITEM_CLAIM_OVERWEIGHT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GET_ITEMS_FROM_MAIL_OVERWEIGHT)), 0x64FFFF, 0, 0, 0);
    break;
  }
}

#pragma pack(push, 1)
struct ExpGainNoticePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::int64_t amount;
  /* 000E */ std::uint16_t type;
  /* 0010 */ std::int16_t quest;
};
#pragma pack(pop)

// OFFSET: 0x00D74080
// FUNCTION: fn_22146
void CGameMode::ReceiveExpGainNotice(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ExpGainNoticePacket*>(data);
  std::string text;
  if (g_session.m_aid != packet->aid) {
    return;
  }

  const std::uint32_t color = packet->quest != 1 ? 0xFFFF : 0xBE58BE;
  if (0 == packet->amount) {
    return;
  }

  char buffer[256];
  if (packet->type == SP_BASEEXP) {
    std::sprintf(buffer, LookupMessage(MSI_NOTIFY_EXP_INT64), packet->amount);
    text += buffer;
  } else if (packet->type == SP_JOBEXP) {
    std::sprintf(buffer, LookupMessage(MSI_NOTIFY_JOBEXP_INT64), packet->amount);
    text += buffer;
  }

  if (packet->amount >= 0) {
    text += LookupMessage(MSI_GET);
  } else {
    text += LookupMessage(MSI_LOSS);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), color, CHAT_MESSAGE_EXP_GAIN, 0, 0);
}

#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "Contents/Effects/Particles/EmitterEffect.h"

#pragma pack(push, 1)
struct BankDepositAckPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t reason;
  /* 0004 */ std::int64_t money;
  /* 000C */ int zeny;
};

struct BankCheckPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int64_t money;
  /* 000A */ std::int16_t reason;
};

struct ExchangeItemAddAckPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t index;
  /* 0004 */ unsigned char result;
};

struct ExchangeRequestAckPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ std::uint32_t charId;
  /* 0007 */ std::int16_t level;
};

struct SearchStoreOpenPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t openType;
  /* 0004 */ unsigned char count;
};

struct StorageListHeader {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
};

struct NamedStorageListHeader {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ char title[24];
};

struct StorageEquipRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ unsigned char identified;
  /* 0008 */ std::uint16_t location;
  /* 000A */ std::uint16_t wearState;
  /* 000C */ unsigned char damaged;
  /* 000D */ unsigned char refine;
  /* 000E */ std::uint32_t card0;
  /* 0012 */ std::uint32_t card1;
  /* 0016 */ std::uint32_t card2;
  /* 001A */ std::uint32_t card3;
  /* 001E */ int expireTime;
};

struct StorageEquipRecord2 {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ unsigned char identified;
  /* 0008 */ std::uint16_t location;
  /* 000A */ std::uint16_t wearState;
  /* 000C */ unsigned char damaged;
  /* 000D */ unsigned char refine;
  /* 000E */ std::uint32_t card0;
  /* 0012 */ std::uint32_t card1;
  /* 0016 */ std::uint32_t card2;
  /* 001A */ std::uint32_t card3;
  /* 001E */ int expireTime;
  /* 0022 */ std::uint16_t bindOnEquip;
  /* 0024 */ std::uint16_t sprite;
};

struct StorageEquipRecord3 {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ std::uint16_t location;
  /* 0009 */ std::uint16_t wearState;
  /* 000B */ unsigned char refine;
  /* 000C */ std::uint32_t cards[4];
  /* 001C */ int expireTime;
  /* 0020 */ std::uint16_t bindOnEquip;
  /* 0022 */ std::uint16_t sprite;
  /* 0024 */ unsigned char identified : 1;
  /* 0024 */ unsigned char damaged : 1;
  /* 0024 */ unsigned char etcTab : 1;
};

struct StorageEquipRecord4 {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ int location;
  /* 000B */ int wearState;
  /* 000F */ unsigned char refine;
  /* 0010 */ std::uint32_t cards[4];
  /* 0020 */ int expireTime;
  /* 0024 */ std::uint16_t bindOnEquip;
  /* 0026 */ std::uint16_t sprite;
  /* 0028 */ unsigned char flags;
};

struct ItemSlotOptions {
  /* 0000 */ ItemSlotOption options[5];
};

struct StorageEquipRecord5 {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ int location;
  /* 000B */ int wearState;
  /* 000F */ unsigned char refine;
  /* 0010 */ std::uint32_t cards[4];
  /* 0020 */ int expireTime;
  /* 0024 */ std::uint16_t bindOnEquip;
  /* 0026 */ std::uint16_t sprite;
  /* 0028 */ unsigned char optionCount;
  /* 0029 */ ItemSlotOptions options;
  /* 0042 */ unsigned char flags;
};

struct StorageNormalRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ std::int16_t amount;
  /* 0009 */ std::uint16_t wearState;
  /* 000B */ std::uint32_t cards[4];
  /* 001B */ int expireTime;
  /* 001F */ unsigned char identified : 1;
  /* 001F */ unsigned char placeEtcTab : 1;
};

struct StorageNormalRecord2 {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ std::int16_t amount;
  /* 0009 */ int wearState;
  /* 000D */ std::uint32_t cards[4];
  /* 001D */ int expireTime;
  /* 0021 */ unsigned char identified : 1;
  /* 0021 */ unsigned char placeEtcTab : 1;
};

struct ItemCardSlots {
  /* 0000 */ std::uint32_t cards[4];
};

struct LongParChangePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t type;
  /* 0004 */ std::int64_t value;
};

#pragma pack(pop)

// OFFSET: 0x00D195D0
// FUNCTION: fn_21606
void CGameMode::ReceiveBankDepositAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const BankDepositAckPacket*>(data);
  if (0 == packet->reason) {
    g_session.m_bankBalance = packet->money;
    g_session.m_zeny = packet->zeny;
    g_session.RefreshHpSpWindows();
    g_session.InvalidateWindowFrames();
    return;
  }

  char text[250];
  if (2 == packet->reason) {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_DEPOSIT_NO_MONEY));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else if (3 == packet->reason) {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_WARNING));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else if (4 == packet->reason) {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_PROHIBIT));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_SYSTEM_ERROR));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  }
}

// OFFSET: 0x00D196E0
// FUNCTION: fn_21607
void CGameMode::ReceiveBankWithdrawAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const BankDepositAckPacket*>(data);
  if (0 == packet->reason) {
    g_session.m_bankBalance = packet->money;
    g_session.m_zeny = packet->zeny;
    g_session.RefreshHpSpWindows();
    g_session.InvalidateWindowFrames();
    return;
  }

  char text[250];
  if (1 == packet->reason) {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_WITHDRAW_NO_MONEY));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else if (3 == packet->reason) {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_PROHIBIT));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  } else {
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_SYSTEM_ERROR));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  }
}

// OFFSET: 0x00D197F0
// FUNCTION: fn_21610
void CGameMode::ReceiveBankCheck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const BankCheckPacket*>(data);
  if (0 == packet->reason) {
    g_session.m_bankBalance = packet->money;
    if (!g_windowMgr.CloseWindow(WID_BANK_NEWWND)) {
      g_windowMgr.EnsureWindow(WID_BANK_NEWWND);
    }
    return;
  }

  if (2 == packet->reason) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BANK_SYSTEM_BUSY)), 0xFF, 0, 0, 0);
  } else {
    char text[250];
    std::memset(text, 0, 250);
    std::sprintf(text, LookupMessage(MSI_BANK_SYSTEM_ERROR));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
  }
}

// OFFSET: 0x00D1BE10
// FUNCTION: fn_21623
void CGameMode::ReceiveExchangeItemAddAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ExchangeItemAddAckPacket*>(data);
  int& exchangeAmount = this->exchangeItemCnt;
  this->isWaitingAddExchangeItem = 0;
  this->inventoryChanged = 1;
  switch (packet->result) {
  case EXITEM_ADD_SUCCEED:
    if (packet->index != 0) {
      ITEM_INFO item = g_session.LookupClientItemByIdentity(packet->index);
      item.quantity = exchangeAmount;
      g_session.AddExchangeItem(item);
    } else {
      g_session.m_zeny -= exchangeAmount;
      g_session.RefreshHpSpWindows();
      g_session.InvalidateWindowFrames();
      g_session.SetExchangeMoney(g_session.exchangeMoney + exchangeAmount);
    }
    break;
  case EXITEM_ADD_FAILED_OVERWEIGHT:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    break;
  case EXITEM_ADD_FAILED_OVERCOUNT:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_OVER_COUNT)), 0xFF, 0, 0, 0);
    break;
  case EXITEM_ADD_FAILED_EACHITEM_OVERCOUNT:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_EACHITEM_OVER_COUNT)), 0xFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D1C2B0
// FUNCTION: fn_21625
void CGameMode::ReceiveExchangeRequestAck2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ExchangeRequestAckPacket*>(data);
  switch (packet->result) {
  case TRADE_ACK_ACCEPT: {
    this->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
    this->isWaitingCancelExchangeItem = 1;
    g_session.ResetSlots();
    g_session.ClearItemSlotQuantities();
    g_windowMgr.CloseWindow(WID_EXCHANGEUI);
    UIWindow* window = g_windowMgr.EnsureWindow(WID_EXCHANGEUI);
    if (window) {
      window->SendMsg(nullptr, UM_SET_EXCHANGE_CHAR_NAME, reinterpret_cast<std::intptr_t>(this->exchangeName.c_str()), packet->charId, packet->level, 0);
    }
    break;
  }
  case TRADE_ACK_CANCEL:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_REJECT_DEAL)), 0xFF, 0, 0, 0);
    break;
  case TRADE_ACK_TOOFAR:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TOO_FAR_TO_DEAL)), 0xFF, 0, 0, 0);
    break;
  case TRADE_ACK_CHARNOTEXIST:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_NOT_EXIST)), 0xFF, 0, 0, 0);
    break;
  case TRADE_ACK_FAILED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_DEALING)), 0xFF, 0, 0, 0);
    break;
  case TRADE_ACK_BUSY: {
    std::string text = FormatOwnedString(LookupMessage(MSI_CHARACTER_IS_BUSY), this->exchangeName.c_str());
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0xFF, 0, 0, 0);
    break;
  }
  }
}

// OFFSET: 0x00D1C4E0
// FUNCTION: fn_21626
void CGameMode::ReceiveExchangeRequestAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ExchangeRequestAckPacket*>(data);
  switch (packet->result) {
  case TRADE_ACK_ACCEPT: {
    this->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
    this->isWaitingCancelExchangeItem = 1;
    g_session.ResetSlots();
    g_session.ClearItemSlotQuantities();
    g_windowMgr.CloseWindow(WID_EXCHANGEUI);
    UIWindow* window = g_windowMgr.EnsureWindow(WID_EXCHANGEUI);
    if (window) {
      const std::string& exchangeName = this->exchangeName;
      window->SendMsg(nullptr, UM_SET_EXCHANGE_CHAR_NAME, reinterpret_cast<std::intptr_t>(exchangeName.c_str()), 0, 0, 0);
    }
    break;
  }
  case TRADE_ACK_CANCEL:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_REJECT_DEAL)), 0xFF, 0, 0, 0);
    break;
  case TRADE_ACK_TOOFAR:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TOO_FAR_TO_DEAL)), 0xFF, 0, 0, 0);
    break;
  case TRADE_ACK_CHARNOTEXIST:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_NOT_EXIST)), 0xFF, 0, 0, 0);
    break;
  case TRADE_ACK_FAILED:
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_IS_DEALING)), 0xFF, 0, 0, 0);
    break;
  }
}

#pragma pack(push, 1)
struct GuildStorageLogPacketEntry {
  /* 0000 */ int logId;
  /* 0004 */ int itemId;
  /* 0008 */ int quantity;
  /* 000C */ unsigned char operation;
  /* 000D */ int refine;
  /* 0011 */ unsigned char uniqueId[8];
  /* 0019 */ unsigned char identified;
  /* 001A */ std::int16_t type;
  /* 001C */ std::uint32_t card0;
  /* 0020 */ std::uint32_t card1;
  /* 0024 */ std::uint32_t card2;
  /* 0028 */ std::uint32_t card3;
  /* 002C */ char name[24];
  /* 0044 */ char date[24];
  /* 005C */ unsigned char highlighted;
};

struct GuildStorageLogPacket {
  /* 0000 */ std::uint16_t opcode;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ std::int16_t result;
  /* 0006 */ std::int16_t count;
  /* 0008 */ GuildStorageLogPacketEntry entries[1];
};
#pragma pack(pop)

// OFFSET: 0x00D1C640
// FUNCTION: fn_21627
void CGameMode::ReceiveGuildStorageLog(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GuildStorageLogPacket*>(data);
  const GuildStorageLogPacketEntry* entries = packet->entries;
  if (0 == packet->result) {
    for (int i = 0; i < packet->count; ++i) {
      const GuildStorageLogPacketEntry& record = entries[i];
      ITEM_INFO item;
      item.recordLogId = record.logId;
      item.recordQuantity = record.quantity;
      item.recordType = record.operation;
      std::strcpy(reinterpret_cast<char*>(item.recordName), record.name);
      std::strcpy(reinterpret_cast<char*>(item.recordDate), record.date);
      char number[16] = {};
      item.itemId = _itoa(record.itemId, number, 10);
      item.identified = record.identified;
      item.itemType = record.type;
      item.refiningLevel = record.refine;
      item.cards[0] = record.card0;
      item.cards[1] = record.card1;
      item.cards[2] = record.card2;
      item.cards[3] = record.card3;
      GuildStorageLogEntry entry;
      entry.logId = item.recordLogId;
      entry.quantity = item.recordQuantity;
      entry.operation = item.recordType;
      std::strcpy(entry.characterName, reinterpret_cast<const char*>(item.recordName));
      std::strcpy(entry.timestamp, reinterpret_cast<const char*>(item.recordDate));
      entry.itemName = item.DisplayName(0);
      entry.identified = item.identified;
      entry.itemType = item.itemType;
      entry.refineLevel = item.refiningLevel;
      std::memcpy(entry.cards, item.cards, sizeof(entry.cards));
      entry.category = record.highlighted;
      g_session.guildStorageAllLogs.push_back(entry);
    }
  } else if (1 == packet->result) {
    for (int i = 0; i < packet->count; ++i) {
      const GuildStorageLogPacketEntry& record = entries[i];
      ITEM_INFO item;
      item.recordLogId = record.logId;
      item.recordQuantity = record.quantity;
      item.recordType = record.operation;
      std::strcpy(reinterpret_cast<char*>(item.recordName), record.name);
      std::strcpy(reinterpret_cast<char*>(item.recordDate), record.date);
      char number[16] = {};
      item.itemId = _itoa(record.itemId, number, 10);
      item.identified = record.identified;
      item.itemType = record.type;
      item.refiningLevel = record.refine;
      item.cards[0] = record.card0;
      item.cards[1] = record.card1;
      item.cards[2] = record.card2;
      item.cards[3] = record.card3;
      GuildStorageLogEntry entry;
      entry.logId = item.recordLogId;
      entry.quantity = item.recordQuantity;
      entry.operation = item.recordType;
      std::strcpy(entry.characterName, reinterpret_cast<const char*>(item.recordName));
      std::strcpy(entry.timestamp, reinterpret_cast<const char*>(item.recordDate));
      entry.itemName = item.DisplayName(0);
      entry.identified = item.identified;
      entry.itemType = item.itemType;
      entry.refineLevel = item.refiningLevel;
      std::memcpy(entry.cards, item.cards, sizeof(entry.cards));
      entry.category = record.highlighted;
      g_session.guildStorageAllLogs.push_back(entry);
    }
    std::sort(g_session.guildStorageAllLogs.begin(), g_session.guildStorageAllLogs.end(), GuildStorageLogEntry());
    for (auto it = g_session.guildStorageAllLogs.begin(); it != g_session.guildStorageAllLogs.end(); ++it) {
      if (it->operation != 1) {
        g_session.guildStorageWithdrawLogs.push_back(*it);
      } else {
        g_session.guildStorageDepositLogs.push_back(*it);
      }
    }
    g_windowMgr.EnsureWindow(WID_GUILD_STORAGE_LOG);
  } else if (2 == packet->result) {
    char text[250];
    std::memset(text, 0, sizeof(text));
    std::sprintf(text, LookupMessage(MSI_GUILD_STORAGE_LOG_FINISH));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
    g_session.guildStorageAllLogs.clear();
    g_session.guildStorageDepositLogs.clear();
    g_session.guildStorageWithdrawLogs.clear();
  } else {
    char text[250];
    std::memset(text, 0, sizeof(text));
    std::sprintf(text, LookupMessage(MSI_RESULT_FAIL_UNKNOWN));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, 0, 0, 0);
    g_session.guildStorageAllLogs.clear();
    g_session.guildStorageDepositLogs.clear();
    g_session.guildStorageWithdrawLogs.clear();
  }
}

// OFFSET: 0x00D45E90
// FUNCTION: fn_21843
void CGameMode::ReceiveStorageEquipList(const unsigned char* data) {
  const auto* header = reinterpret_cast<const StorageListHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (header->length - sizeof(StorageListHeader)) / sizeof(StorageEquipRecord);
  const auto* records = reinterpret_cast<const StorageEquipRecord*>(data + sizeof(StorageListHeader));
  for (int i = 0; i < count; ++i) {
    const StorageEquipRecord* record = &records[i];
    ITEM_INFO item;
    item.itemType = record->type;
    item.location = record->location;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.quantity = 1;
    item.cards[0] = record->card0;
    item.cards[1] = record->card1;
    item.cards[2] = record->card2;
    item.cards[3] = record->card3;
    item.SetItemId(record->itemId);
    item.identified = record->identified;
    item.damaged = record->damaged;
    item.refiningLevel = record->refine;
    item.expireTime = record->expireTime;
    g_session.AddCartItem(item, 0);
  }

  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D46000
// FUNCTION: fn_21844
void CGameMode::ReceiveStorageEquipList2(const unsigned char* data) {
  const auto* header = reinterpret_cast<const StorageListHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (header->length - sizeof(StorageListHeader)) / sizeof(StorageEquipRecord2);
  const auto* records = reinterpret_cast<const StorageEquipRecord2*>(data + sizeof(StorageListHeader));
  for (int i = 0; i < count; ++i) {
    const StorageEquipRecord2* record = &records[i];
    ITEM_INFO item;
    item.itemType = record->type;
    item.location = record->location;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.quantity = 1;
    item.cards[0] = record->card0;
    item.cards[1] = record->card1;
    item.cards[2] = record->card2;
    item.cards[3] = record->card3;
    item.SetItemId(record->itemId);
    item.identified = record->identified;
    item.damaged = record->damaged;
    item.refiningLevel = record->refine;
    item.expireTime = record->expireTime;
    item.bindOnEquip = record->bindOnEquip;
    item.sprite = record->sprite;
    g_session.AddCartItem(item, 0);
  }

  g_session.RefreshItem1738Window();
}

// INLINED
static __forceinline void SetItemStoreTitle(UIItemStoreWnd* window, std::string title) {
  window->title->SetTextFitted(title.c_str());
}

// OFFSET: 0x00D46460
// FUNCTION: fn_21845
void CGameMode::ReceiveStorageEquipList3(const unsigned char* data) {
  const auto* header = reinterpret_cast<const NamedStorageListHeader*>(data);
  UIItemStoreWnd* window = static_cast<UIItemStoreWnd*>(g_windowMgr.EnsureWindow(WID_ITEMSTOREWND));
  if (header->title[0] != '\0') {
    SetItemStoreTitle(window, header->title);
  }

  const int count = (header->length - sizeof(NamedStorageListHeader)) / sizeof(StorageEquipRecord3);
  const auto* records = reinterpret_cast<const StorageEquipRecord3*>(data + sizeof(NamedStorageListHeader));
  for (int i = 0; i < count; ++i) {
    const StorageEquipRecord3* record = &records[i];
    ITEM_INFO item;
    item.itemType = record->type;
    item.location = record->location;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.quantity = 1;
    std::memcpy(item.cards, record->cards, sizeof(record->cards));
    item.SetItemId(record->itemId);
    item.identified = record->identified;
    item.damaged = record->damaged;
    item.refiningLevel = record->refine;
    item.expireTime = record->expireTime;
    item.bindOnEquip = record->bindOnEquip;
    item.sprite = record->sprite;
    item.placeEtcTab = record->etcTab;
    g_session.AddCartItem(item, 0);
  }

  g_session.RefreshItem1738Window();
}

// INLINED
static __forceinline void AddStorageEquipItem(
  unsigned char type, int location, std::int16_t index, int wearState, std::uint32_t card0, std::uint32_t card1, std::uint32_t card2,
  std::uint32_t card3, int itemId, unsigned char identified, unsigned char damaged, unsigned char refine, int expireTime,
  std::uint16_t bindOnEquip, std::uint16_t sprite, unsigned char etcTab, ItemSlotOptions options
) {
  if (location == EQP_AMMO) {
    return;
  }

  ITEM_INFO item;
  item.itemType = type;
  item.location = location;
  item.itemIndex = index;
  item.wearLocation = wearState;
  item.quantity = 1;
  std::uint32_t* cards = item.cards;
  cards[0] = card0;
  cards[1] = card1;
  cards[2] = card2;
  cards[3] = card3;
  item.SetItemId(itemId);
  item.identified = identified;
  item.damaged = damaged;
  item.refiningLevel = refine;
  item.expireTime = expireTime;
  item.bindOnEquip = bindOnEquip;
  item.sprite = sprite;
  item.placeEtcTab = etcTab;
  item.optionCount = CountItemSlotOptions(options.options);
  item.grade = 0;
  for (int i = 0; i < item.optionCount; ++i) {
    item.options[i] = options.options[i];
  }
  g_session.AddCartItem(item, 0);
}

// OFFSET: 0x00D46680
// FUNCTION: fn_21846
void CGameMode::ReceiveStorageEquipList4(const unsigned char* data) {
  const auto* header = reinterpret_cast<const NamedStorageListHeader*>(data);
  UIItemStoreWnd* window = static_cast<UIItemStoreWnd*>(g_windowMgr.EnsureWindow(WID_ITEMSTOREWND));
  if (header->title[0] != '\0') {
    SetItemStoreTitle(window, header->title);
  }

  const int count = (header->length - sizeof(NamedStorageListHeader)) / sizeof(StorageEquipRecord4);
  ItemSlotOptions options = {};
  const auto* entries = reinterpret_cast<const StorageEquipRecord4*>(data + sizeof(NamedStorageListHeader));
  for (int i = 0; i < count; ++i) {
    const StorageEquipRecord4* entry = &entries[i];
    AddStorageEquipItem(
      entry->type, entry->location, entry->index, entry->wearState, entry->cards[0], entry->cards[1], entry->cards[2], entry->cards[3], entry->itemId,
      entry->flags & 1, (entry->flags >> 1) & 1, entry->refine, entry->expireTime, entry->bindOnEquip, entry->sprite, (entry->flags >> 2) & 1, options
    );
  }

  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D46A20
// FUNCTION: fn_21847
void CGameMode::ReceiveStorageEquipList5(const unsigned char* data) {
  const auto* header = reinterpret_cast<const NamedStorageListHeader*>(data);
  UIItemStoreWnd* window = static_cast<UIItemStoreWnd*>(g_windowMgr.EnsureWindow(WID_ITEMSTOREWND));
  if (header->title[0] != '\0') {
    SetItemStoreTitle(window, header->title);
  }

  const int count = (static_cast<std::uint16_t>(header->length) - sizeof(NamedStorageListHeader)) / sizeof(StorageEquipRecord5);
  const auto* records = reinterpret_cast<const StorageEquipRecord5*>(data + sizeof(NamedStorageListHeader));
  for (int i = 0; i < count; ++i) {
    const StorageEquipRecord5* record = &records[i];
    AddStorageEquipItem(
      record->type, record->location, record->index, record->wearState, record->cards[0], record->cards[1], record->cards[2], record->cards[3], record->itemId,
      record->flags & 1, (record->flags >> 1) & 1, record->refine, record->expireTime, record->bindOnEquip, record->sprite, (record->flags >> 2) & 1,
      record->options
    );
  }

  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D46EE0
// FUNCTION: fn_21848
void CGameMode::ReceiveStorageNormalList(const unsigned char* data) {
  const auto* header = reinterpret_cast<const NamedStorageListHeader*>(data);
  UIItemStoreWnd* window = static_cast<UIItemStoreWnd*>(g_windowMgr.EnsureWindow(WID_ITEMSTOREWND));
  if (header->title[0] != '\0') {
    SetItemStoreTitle(window, header->title);
  }

  const unsigned int count = (header->length - sizeof(NamedStorageListHeader)) / sizeof(StorageNormalRecord);
  const auto* records = reinterpret_cast<const StorageNormalRecord*>(data + sizeof(NamedStorageListHeader));
  for (unsigned int i = 0; i < count; ++i) {
    const StorageNormalRecord* record = &records[i];
    ITEM_INFO item;
    item.itemType = record->type;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.location = 0;
    item.quantity = record->amount;
    std::memcpy(item.cards, record->cards, sizeof(record->cards));
    item.SetItemId(record->itemId);
    item.damaged = 0;
    item.identified = record->identified;
    item.placeEtcTab = record->placeEtcTab;
    item.expireTime = record->expireTime;
    item.refiningLevel = 0;
    g_session.AddCartItem(item, 0);
  }

  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D470E0
// FUNCTION: fn_21849
void CGameMode::ReceiveStorageNormalList2(const unsigned char* data) {
  const auto* header = reinterpret_cast<const NamedStorageListHeader*>(data);
  UIItemStoreWnd* window = static_cast<UIItemStoreWnd*>(g_windowMgr.EnsureWindow(WID_ITEMSTOREWND));
  if (header->title[0] != '\0') {
    SetItemStoreTitle(window, header->title);
  }

  const int count = (header->length - sizeof(NamedStorageListHeader)) / sizeof(StorageNormalRecord2);
  const auto* records = reinterpret_cast<const StorageNormalRecord2*>(data + sizeof(NamedStorageListHeader));
  for (int i = 0; i < count; ++i) {
    const StorageNormalRecord2* record = &records[i];
    ITEM_INFO item;
    item.itemType = record->type;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.location = 0;
    item.quantity = record->amount;
    std::memcpy(item.cards, record->cards, sizeof(record->cards));
    item.SetItemId(record->itemId);
    item.damaged = 0;
    item.identified = record->identified;
    item.placeEtcTab = record->placeEtcTab;
    item.expireTime = record->expireTime;
    item.refiningLevel = 0;
    g_session.AddCartItem(item, 0);
  }

  g_session.RefreshItem1738Window();
}

#pragma pack(push, 1)
struct NormalItemRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ unsigned char identified;
  /* 0008 */ std::int16_t amount;
  /* 000A */ std::uint16_t wearState;
};

struct PacketLengthHeader {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::int16_t length;
};
#pragma pack(pop)

// OFFSET: 0x00D475A0
// FUNCTION: fn_51030
void CGameMode::ReceiveStorageNormalListOld(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (packet->length - sizeof(PacketLengthHeader)) / sizeof(NormalItemRecord);
  const NormalItemRecord *records = reinterpret_cast<const NormalItemRecord*>(packet + 1);
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item;
    item.itemType = records[i].type;
    item.location = 0;
    item.itemIndex = records[i].index;
    item.wearLocation = records[i].wearState;
    item.quantity = records[i].amount;
    std::memset(item.cards, 0, sizeof(item.cards));
    item.SetItemId(records[i].itemId);
    item.identified = records[i].identified;
    item.damaged = 0;
    item.refiningLevel = 0;
    g_session.AddCartItem(item, 0);
  }
  g_session.RefreshItem1738Window();
}

#pragma pack(push, 1)
struct EquipItemRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ unsigned char identified;
  /* 0008 */ std::uint16_t location;
  /* 000A */ std::uint16_t wearState;
  /* 000C */ unsigned char damaged;
  /* 000D */ unsigned char refine;
  /* 000E */ int cards[4];
};

struct StorageEquipItemRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ std::uint16_t location;
  /* 0009 */ std::uint16_t wearState;
  /* 000B */ unsigned char refine;
  /* 000C */ int cards[4];
  /* 001C */ std::uint32_t expireTime;
  /* 0020 */ std::uint16_t bindOnEquip;
  /* 0022 */ std::uint16_t look;
  /* 0024 */ unsigned char identified : 1;
  /* 0024 */ unsigned char damaged : 1;
  /* 0024 */ unsigned char placeEtcTab : 1;
};

struct StorageNormalItemRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ std::int16_t amount;
  /* 0009 */ std::uint16_t wearState;
  /* 000B */ int cards[4];
  /* 001B */ std::uint32_t expireTime;
  /* 001F */ unsigned char identified : 1;
  /* 001F */ unsigned char placeEtcTab : 1;
};

struct CardItemRecord {
  /* 0000 */ std::int16_t index;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char type;
  /* 0007 */ unsigned char identified;
  /* 0008 */ std::int16_t amount;
  /* 000A */ std::uint16_t wearState;
  /* 000C */ int cards[4];
};

struct CardItemExpiryRecord {
  /* 0000 */ CardItemRecord base;
  /* 001C */ std::uint32_t expireTime;
};
#pragma pack(pop)

// OFFSET: 0x00D46180
// FUNCTION: fn_51122
void CGameMode::ReceiveStorageEquipListOld(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (packet->length - sizeof(PacketLengthHeader)) / sizeof(EquipItemRecord);
  const EquipItemRecord *records = reinterpret_cast<const EquipItemRecord*>(packet + 1);
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item;
    item.itemType = records[i].type;
    item.location = records[i].location;
    item.itemIndex = records[i].index;
    item.wearLocation = records[i].wearState;
    item.quantity = 1;
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = records[i].cards[card];
    }
    item.SetItemId(records[i].itemId);
    item.identified = records[i].identified;
    item.damaged = records[i].damaged;
    item.refiningLevel = records[i].refine;
    g_session.AddCartItem(item, 0);
  }
  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D462E0
// FUNCTION: fn_51123
void CGameMode::ReceiveStorageItemListEquip(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (packet->length - sizeof(PacketLengthHeader)) / sizeof(StorageEquipItemRecord);
  for (int i = 0; i < count; ++i) {
    const StorageEquipItemRecord *record = reinterpret_cast<const StorageEquipItemRecord*>(packet + 1) + i;
    ITEM_INFO item;
    item.itemType = record->type;
    item.location = record->location;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.quantity = 1;
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = record->cards[card];
    }
    item.SetItemId(record->itemId);
    item.identified = record->identified;
    item.damaged = record->damaged;
    item.refiningLevel = record->refine;
    item.expireTime = record->expireTime;
    item.bindOnEquip = record->bindOnEquip;
    item.sprite = record->look;
    item.placeEtcTab = record->placeEtcTab;
    g_session.AddCartItem(item, 0);
  }
  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D46D90
// FUNCTION: fn_51124
void CGameMode::ReceiveStorageItemListNormal(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (packet->length - sizeof(PacketLengthHeader)) / sizeof(StorageNormalItemRecord);
  for (int i = 0; i < count; ++i) {
    const StorageNormalItemRecord *record = reinterpret_cast<const StorageNormalItemRecord*>(packet + 1) + i;
    ITEM_INFO item;
    item.itemType = record->type;
    item.location = 0;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.quantity = record->amount;
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = record->cards[card];
    }
    item.SetItemId(record->itemId);
    item.identified = record->identified;
    item.damaged = 0;
    item.refiningLevel = 0;
    item.expireTime = record->expireTime;
    item.placeEtcTab = record->placeEtcTab;
    g_session.AddCartItem(item, 0);
  }
  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D472E0
// FUNCTION: fn_51125
void CGameMode::ReceiveStorageNormalListOld2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (packet->length - sizeof(PacketLengthHeader)) / sizeof(CardItemRecord);
  const CardItemRecord *records = reinterpret_cast<const CardItemRecord*>(packet + 1);
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item;
    item.itemType = records[i].type;
    item.location = 0;
    item.itemIndex = records[i].index;
    item.wearLocation = records[i].wearState;
    item.quantity = records[i].amount;
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = records[i].cards[card];
    }
    item.SetItemId(records[i].itemId);
    item.identified = records[i].identified;
    item.damaged = 0;
    item.refiningLevel = 0;
    g_session.AddCartItem(item, 0);
  }
  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D47440
// FUNCTION: fn_51126
void CGameMode::ReceiveStorageNormalListOld3(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  g_windowMgr.EnsureWindow(WID_ITEMSTOREWND);
  const int count = (packet->length - sizeof(PacketLengthHeader)) / sizeof(CardItemExpiryRecord);
  const CardItemExpiryRecord *entries = reinterpret_cast<const CardItemExpiryRecord*>(packet + 1);
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item;
    item.itemType = entries[i].base.type;
    item.location = 0;
    item.itemIndex = entries[i].base.index;
    item.wearLocation = entries[i].base.wearState;
    item.quantity = entries[i].base.amount;
    for (int card = 0; card < 4; ++card) {
      item.cards[card] = entries[i].base.cards[card];
    }
    item.SetItemId(entries[i].base.itemId);
    item.identified = entries[i].base.identified;
    item.damaged = 0;
    item.refiningLevel = 0;
    item.expireTime = entries[i].expireTime;
    g_session.AddCartItem(item, 0);
  }
  g_session.RefreshItem1738Window();
}

// OFFSET: 0x00D476E0
// FUNCTION: fn_51127
void CGameMode::ReceiveMvpItemThrown(const unsigned char* data) {
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_YOU_THROW_MVPITEM)), 0xFF, 0, 0, 0);
}

// OFFSET: 0x00D6DEF0
// FUNCTION: fn_22094
void CGameMode::ReceiveItemUpgrade(std::uint16_t index, std::uint16_t refine, ItemCardSlots cards, ItemSlotOptions options) {
  ITEM_INFO item = g_session.LookupClientItemByIdentity(index);
  item.refiningLevel = refine;
  for (int i = 0; i < 4; ++i) {
    item.cards[i] = cards.cards[i];
  }
  item.optionCount = CountItemSlotOptions(options.options);
  for (int i = 0; i < item.optionCount; ++i) {
    item.options[i] = options.options[i];
  }
  g_session.UpdateInventoryItem(item, 1);
  if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 1, 0, 0);
  }
}

// OFFSET: 0x00D6E640
// FUNCTION: fn_22103
void CGameMode::ReceiveFeedConfig(bool state, bool option) {
  g_session.m_allowEquipView = state;
  if (state) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_ACCEPT)), 0x64FFFF, 0, 0, 0);
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_REFUSE)), 0x64FFFF, 0, 0, 0);
  }
  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  g_serviceOptions.Set(TT_BLOCK_CALL_ON_OFF, option);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(option + MSI_BLOCK_CALL_PERMIT)), 0x64FFFF, 0, 0, 0);
  g_windowMgr.RefreshGameSettingOption(TT_BLOCK_CALL_ON_OFF);
}

// OFFSET: 0x00D6E6F0
// FUNCTION: fn_22104
void CGameMode::ReceiveFeedConfig2(bool state, bool option, bool petAutoFeed) {
  g_session.m_allowEquipView = state;
  if (state) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_ACCEPT)), 0x64FFFF, 0, 0, 0);
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_REFUSE)), 0x64FFFF, 0, 0, 0);
  }
  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  g_serviceOptions.Set(TT_BLOCK_CALL_ON_OFF, option);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(option + MSI_BLOCK_CALL_PERMIT)), 0x64FFFF, 0, 0, 0);
  g_windowMgr.RefreshGameSettingOption(TT_BLOCK_CALL_ON_OFF);
  g_session.SetPetAutoFeed(petAutoFeed);
}

// OFFSET: 0x00D6E7A0
// FUNCTION: fn_22105
void CGameMode::ReceiveFeedConfig3(bool state, bool option, bool petAutoFeed, bool homunculusAutoFeed) {
  g_session.m_allowEquipView = state;
  if (state) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_ACCEPT)), 0x64FFFF, 0, 0, 0);
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_REFUSE)), 0x64FFFF, 0, 0, 0);
  }
  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  g_serviceOptions.Set(TT_BLOCK_CALL_ON_OFF, option);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(option + MSI_BLOCK_CALL_PERMIT)), 0x64FFFF, 0, 0, 0);
  g_windowMgr.RefreshGameSettingOption(TT_BLOCK_CALL_ON_OFF);
  g_session.SetPetAutoFeed(petAutoFeed);
  g_session.SetHomunculusAutoFeed(homunculusAutoFeed);
}

// OFFSET: 0x00D6E860
// FUNCTION: fn_22106
void CGameMode::ReceiveFeedConfig4(bool state, bool option, bool petAutoFeed, bool homunculusAutoFeed, int value) {
  g_session.m_allowEquipView = state;
  if (state) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_ACCEPT)), 0x64FFFF, 0, 0, 0);
  } else {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OPEN_EQUIPEDITEM_REFUSE)), 0x64FFFF, 0, 0, 0);
  }
  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  g_serviceOptions.Set(TT_BLOCK_CALL_ON_OFF, option);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(option + MSI_BLOCK_CALL_PERMIT)), 0x64FFFF, 0, 0, 0);
  g_windowMgr.RefreshGameSettingOption(TT_BLOCK_CALL_ON_OFF);
  g_session.SetPetAutoFeed(petAutoFeed);
  g_session.SetHomunculusAutoFeed(homunculusAutoFeed);
  g_session.m_hideCostumes = value;
}

// OFFSET: 0x00D713E0
// FUNCTION: fn_22133
void CGameMode::ReceiveLongParChange(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const LongParChangePacket*>(data);
  switch (packet->type) {
  case SP_BASEEXP:
    if (g_session.IsAdminSubMode(ADMIN_SUBMODE_EXP_DEBUG)) {
      const int gained = static_cast<int>(packet->value - g_session.m_exp);
      const std::int64_t value = packet->value;
      if (value != 0 && gained != 0) {
        char text[256];
        StringFormat(
          text, sizeof(text), static_cast<std::size_t>(-1), "%lld : %lld/%lld More : %d", value - g_session.m_exp, value, g_session.m_nextExp,
          static_cast<int>((g_session.m_nextExp - g_session.m_exp) / gained)
        );
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xF51EF5, 0, 0, 0);
      }
    }
    g_session.m_exp = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_JOBEXP:
    g_session.m_jobExp = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_ZENY:
    if (this->isWaitingCancelExchangeItem) {
      this->isWaitingCancelExchangeItem = 0;
      g_session.ResetSlots();
    }
    g_session.m_zeny = static_cast<int>(packet->value);
    g_session.RefreshHpSpWindows();
    g_session.InvalidateWindowFrames();
    break;
  case SP_NEXTBASEEXP:
    g_session.m_nextExp = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  case SP_NEXTJOBEXP:
    g_session.m_nextJobExp = packet->value;
    g_session.InvalidateWindowFrames();
    break;
  }

  static_cast<UIINT64BarGraph*>(g_windowMgr.basicInfoWnd->baseExpBar)->SetValues(g_session.m_exp, g_session.m_nextExp);
  static_cast<UIINT64BarGraph*>(g_windowMgr.basicInfoWnd->jobExpBar)->SetValues(g_session.m_jobExp, g_session.m_nextJobExp);
}

#pragma pack(push, 1)
struct PACKET_ZC_NAVIGATION_ACTIVE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char type;
  /* 0003 */ unsigned char flag;
  /* 0004 */ bool hideWindow;
  /* 0005 */ char mapName[16];
  /* 0015 */ std::int16_t x;
  /* 0017 */ std::int16_t y;
  /* 0019 */ std::int16_t mobId;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_NAVIGATION_ACTIVE) == 0x1B);

// OFFSET: 0x00D73A10
// FUNCTION: fn_22142
void CGameMode::ReceiveNavigation(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_NAVIGATION_ACTIVE*>(data);
  int code = packet->flag;
  unsigned char group = 0;
  if (code >= 100) {
    group = 1;
    code -= 100;
  }
  if (code >= 10) {
    group += 2;
    code -= 10;
  }

  const unsigned char mode = code >= 1 ? group + 4 : group;
  g_navigationManager.StartNavigation(std::string(packet->mapName), packet->type, mode, packet->hideWindow, packet->x, packet->y, packet->mobId);
}

// OFFSET: 0x00D73AF0
// FUNCTION: fn_22143
void CGameMode::ReceiveNotifyEffect(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ActorEffectPacket*>(data);
  CRenderObject* actor = this->scene->GetGameActorByAidIncludeMe(packet->aid);
  if (!actor) {
    return;
  }

  int effectId = packet->effectId;
  if (effectId == EF_DUSTSTORM) {
    EffectLists* effects = g_effectMgr;
    CEmitterEffect* emitter = static_cast<CEmitterEffect*>(effects->Spawn(0, EF_EMITTER, actor->placement.position, 0, -1, 0, 0));
    emitter->velocityMin.x = -2.0f;
    emitter->velocityMin.y = 2.0f;
    emitter->velocityMin.z = -2.0f;
    emitter->velocityMax.x = 0.0f;
    emitter->velocityMax.y = -1.0f;
    emitter->velocityMax.z = 0.0f;
    emitter->acceleration.x = 0.0f;
    emitter->acceleration.y = -7.5f;
    emitter->acceleration.z = 0.0f;
    emitter->spread.x = -1.0f;
    emitter->spread.y = 2.0f;
    emitter->spread.z = -1.0f;
    emitter->red = 255;
    emitter->green = 255;
    emitter->blue = 100;
    emitter->alpha = 100;
    emitter->rateMin = 20.0f;
    emitter->rateMax = 100.0f;
    emitter->scaleMin = 30.0f;
    emitter->scaleMax = 30.0f;
    emitter->lifeMin = 5.0f;
    emitter->lifeMax = 10.0f;
    emitter->sourceBlend = 5;
    emitter->destinationBlend = 2;
    emitter->SetParticleSpeed(3.0f);
    emitter->SetCount(30);
    emitter->SetTexture("smoke2.bmp");
    emitter->duration = 1250;
    effectId = packet->effectId;
  }

  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
    switch (packet->effectId) {
    case EF_LORD:
      effectId = EF_LORD_OF_VERMILLION_VISUAL;
      break;
    case EF_METEORSTORM:
      effectId = EF_METEOR_STORM_VISUAL;
      break;
    case EF_QUAGMIRE:
      effectId = EF_QUAGMIRE_VISUAL;
      break;
    }
  }

  CGameActor* gameActor = static_cast<CGameActor*>(actor);
  EffectLists* effects = g_effectMgr;
  if (!effects->Spawn(actor->render.accountId, effectId, actor->placement.position, 0, -1, 0, 0)) {
    gameActor->LaunchEffect(packet->effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  }

  if (g_session.IsMercenaryJob(gameActor->GetEffectiveJob(-1)) && packet->effectId == EF_HO_UP) {
    ++gameActor->characterLevel;
    gameActor->ResetJobEffects();
    gameActor->UpdateMaxLevelAura();
  }
}

#include "Client/Application/Launcher.h"

#pragma pack(push, 1)
struct TypedItemEntry {
  /* 0000 */ int itemId;
  /* 0004 */ std::uint32_t price;
};

struct TypedItemListPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::int16_t count;
  /* 0006 */ std::int16_t type;
  /* 0008 */ TypedItemEntry entries[1];
};
#pragma pack(pop)

// OFFSET: 0x00D1B690
// FUNCTION: fn_21619
void CGameMode::ReceiveTypedItemList(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const TypedItemListPacket*>(data);
  if (g_session.m_launchPassCommandLine) {
    return;
  }

  const TypedItemEntry* entries = packet->entries;
  for (int i = 0; i < packet->count; ++i) {
    const TypedItemEntry entry = entries[i];
    char name[256];
    ITEM_INFO item;
    item.itemIndex = -1;
    item.price = entry.price;
    item.realPrice = entry.price;
    item.itemType = TYPE_ARMOR;
    item.identified = 1;
    item.damaged = 0;
    item.refiningLevel = 0;
    item.bindOnEquip = NCASH_BUTTON_TAB_BARGAIN == packet->type ? 0xFFFF : packet->type;
    item.SetItemId(entry.itemId);
    int capacity = sizeof(name);
    item.GetIdDisplayName(name, capacity, 0);
    item.SetName(name);
    const int type = packet->type;
    if (static_cast<unsigned int>(type) <= 10) {
      g_session.inventoryCategories[type].push_back(item);
    }
  }
}

#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"

#pragma pack(push, 1)
struct VendingItemRecord {
  /* 0000 */ int price;
  /* 0004 */ std::int16_t amount;
  /* 0006 */ unsigned char type;
  /* 0007 */ int itemId;
};
#pragma pack(pop)

// OFFSET: 0x00D70010
// FUNCTION: fn_22129
void CGameMode::ReceiveVendingItemList(
  int aid, int storeId, char own, int count, std::uint32_t duration, const unsigned char* data, int value, int
) {
  const auto* records = reinterpret_cast<const VendingItemRecord*>(data);
  if (own == 1) {
    g_session.ClearMerchantPurchaseItems();
    for (int i = 0; i < count; ++i) {
      const VendingItemRecord record = records[i];
      ITEM_INFO item;
      item.price = record.price;
      item.realPrice = record.price;
      item.quantity = record.amount;
      item.itemType = record.type;
      item.itemIndex = i + 1;
      item.identified = 1;
      item.SetItemId(record.itemId);
      g_session.AddMerchantPurchaseItem(item);
    }

    UIMerchantItemMyShopWnd* window = dynamic_cast<UIMerchantItemMyShopWnd*>(static_cast<UIFrameWnd*>(g_windowMgr.EnsureWindow(WID_MERCHANTITEMMYSHOPWND_MODE_1)));
    if (window) {
      window->OpenShop();
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      window->SendMsg(nullptr, UM_SET_BUYING_SHOP_ZENY, value, 0, 0, 0);
      window->SendMsg(nullptr, UM_SETNAID, aid, 0, 0, 0);
      window->SetDuration(duration);
    }
  } else {
    g_session.ClearMerchantMirrorItems();
    g_session.ClearMerchantHopeToSellItems();
    for (int i = 0; i < count; ++i) {
      const VendingItemRecord record = records[i];
      ITEM_INFO item;
      item.price = record.price;
      item.realPrice = record.price;
      item.quantity = record.amount;
      item.itemType = record.type;
      item.itemIndex = i + 1;
      item.identified = 1;
      item.SetItemId(record.itemId);
      g_session.AddMerchantMirrorItem(item);
    }

    UIMerchantItemShopWnd* shop = static_cast<UIMerchantItemShopWnd*>(g_windowMgr.EnsureWindow(WID_MERCHANTITEMSHOPWND_MODE_1));
    shop->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    shop->SendMsg(nullptr, UM_SETNAID, aid, 0, 0, 0);
    shop->SendMsg(nullptr, UM_SET_BUYING_SHOP_ZENY, value, 0, 0, 0);
    shop->StartTimer(duration);
    UIWindow* window = g_windowMgr.EnsureWindow(WID_MERCHANTITEMPURCHASEWND_MODE_1);
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    window->SendMsg(nullptr, UM_SETNAID, aid, storeId, 0, 0);
    UIWindow* list = g_windowMgr.purchaseMirrorItemWnd;
    if (!list) {
      list = g_windowMgr.EnsureWindow(WID_MERCHANTMIRRORITEMWND_MODE_2);
    } else {
      g_session.RefreshMerchantMyShopItems();
    }
    if (list) {
      list->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
  }

  this->isOnQuest = 1;
}

#pragma pack(push, 1)
struct VendingItemRecord2 {
  /* 0000 */ int price;
  /* 0004 */ std::int16_t amount;
  /* 0006 */ std::int16_t index;
  /* 0008 */ unsigned char type;
  /* 0009 */ int itemId;
  /* 000D */ unsigned char identified;
  /* 000E */ unsigned char damaged;
  /* 000F */ unsigned char refine;
  /* 0010 */ std::uint32_t cards[4];
  /* 0020 */ ItemSlotOption options[5];
  /* 0039 */ int location;
  /* 003D */ std::uint16_t sprite;
};
#pragma pack(pop)

// INLINED
static __forceinline void FillVendingItem(ITEM_INFO& item, const VendingItemRecord2& record) {
  item.itemIndex = record.index;
  item.price = record.price;
  item.realPrice = record.price;
  item.itemType = record.type;
  item.quantity = record.amount;
  item.identified = record.identified;
  item.damaged = record.damaged;
  item.refiningLevel = record.refine;
  item.SetItemId(record.itemId);
  std::memcpy(item.cards, record.cards, sizeof(record.cards));
  item.optionCount = CountItemSlotOptions(record.options);
  for (int index = 0; index < item.optionCount; ++index) {
    item.options[index] = record.options[index];
  }
  item.location = record.location;
  item.sprite = record.sprite;
}

#pragma pack(push, 1)
struct PACKET_ZC_UPDATE_ITEM_FROM_BUYING_STORE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int itemId;
  /* 0006 */ std::int16_t amount;
  /* 0008 */ int zeny;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_UPDATE_ITEM_FROM_BUYING_STORE) == 0xC);

// OFFSET: 0x00D47720
// FUNCTION: fn_21850
void CGameMode::ReceiveVendingItemSoldNow(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_UPDATE_ITEM_FROM_BUYING_STORE*>(data);
  this->ProcessBuyingStorePurchase(static_cast<int>(_time32(nullptr)), packet->itemId, packet->amount, packet->zeny, 0, 0);
}

// OFFSET: 0x00D6C410
// FUNCTION: fn_22080
void CGameMode::ReceiveTraitStatusChangeAck(unsigned char result, unsigned short statusId, unsigned char value) {
  this->waitingReqStatusAck = 0;
  if (result == 1) {
    std::map<int, int>& traitStats = g_session.m_traitStats;
    traitStats[statusId] = value;
    if (UIStatusWnd* window = g_windowMgr.statusWnd) {
      window->ValidatePlacement();
    }
  }
}

// OFFSET: 0x00D70790
// FUNCTION: fn_22131
void CGameMode::ReceiveVendingItemList2(int aid, int storeId, char own, int count, std::uint32_t duration, const unsigned char* data) {
  const auto* records = reinterpret_cast<const VendingItemRecord2*>(data);
  if (own == 1) {
    g_session.ClearMerchantPurchaseItems();
    for (int i = 0; i < count; ++i) {
      const VendingItemRecord2 record = records[i];
      ITEM_INFO item;
      FillVendingItem(item, record);
      g_session.AddMerchantPurchaseItem(item);
    }

    UIMerchantItemMyShopWnd* window = dynamic_cast<UIMerchantItemMyShopWnd*>(static_cast<UIFrameWnd*>(g_windowMgr.EnsureWindow(WID_MERCHANTITEMMYSHOPWND)));
    if (window) {
      window->OpenShop();
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      window->SendMsg(nullptr, UM_SETNAID, aid, 0, 0, 0);
      window->SetDuration(duration);
    }
    this->isOnQuest = 1;
  } else {
    g_session.ClearMerchantMirrorItems();
    g_session.ClearMerchantHopeToSellItems();
    for (int i = 0; i < count; ++i) {
      const VendingItemRecord2 record = records[i];
      ITEM_INFO item;
      FillVendingItem(item, record);
      g_session.AddMerchantMirrorItem(item);
    }

    UIMerchantItemShopWnd* shop = static_cast<UIMerchantItemShopWnd*>(g_windowMgr.EnsureWindow(WID_MERCHANTITEMSHOPWND));
    shop->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    shop->SendMsg(nullptr, UM_SETNAID, aid, 0, 0, 0);
    shop->StartTimer(duration);
    UIWindow* window = g_windowMgr.EnsureWindow(WID_MERCHANTITEMPURCHASEWND);
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    window->SendMsg(nullptr, UM_SETNAID, aid, storeId, 0, 0);
    this->isOnQuest = 1;
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_GROUNDSKILL {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t skillId;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ std::int16_t level;
  /* 000A */ std::int16_t x;
  /* 000C */ std::int16_t y;
  /* 000E */ std::uint32_t startTime;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_NOTIFY_GROUNDSKILL) == 0x12);

// OFFSET: 0x00D742B0
// FUNCTION: fn_22147
void CGameMode::ReceiveNotifyGroundSkill(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_NOTIFY_GROUNDSKILL*>(data);
  struct GroundSkillMessage {
    /* 0000 */ int skillId;
    /* 0004 */ int startTime;
    /* 0008 */ int x;
    /* 000C */ int y;
    /* 0010 */ int level;
  };

  GroundSkillMessage message;
  message.skillId = packet->skillId;
  message.startTime = packet->startTime;
  message.x = packet->x;
  message.y = packet->y;
  message.level = packet->level;
  CGameActor* actor = nullptr;
  int job = -1;

  if (packet->aid == g_session.m_aid) {
    const std::int64_t value = reinterpret_cast<std::intptr_t>(&message);
    this->scene->player->SendMsg(nullptr, AM_GROUNDSKILL, value, 0, 0, 0, 0, 0);
    actor = this->scene->player;
  } else {
    CGameActor* gameActor = this->scene->GetGameActorByAID(packet->aid);
    if (gameActor != nullptr) {
      const std::int64_t value = reinterpret_cast<std::intptr_t>(&message);
      gameActor->SendMsg(nullptr, AM_GROUNDSKILL, value, 0, 0, 0, 0, 0);
      actor = gameActor;
    }
  }
  if (actor != nullptr) {
    job = actor->GetEffectiveJob(-1);
  }

  if (!g_session.IsMonsterActor(actor)) {
    this->SendMsg(MM_MAKE_SKILL_USED_MSG, packet->skillId, reinterpret_cast<std::intptr_t>(actor), packet->level, 0);

    switch (packet->skillId) {
    case PA_GOSPEL:
      g_soundMgr->PlayWave("effect\\가스펠.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case HP_BASILICA:
      g_soundMgr->PlayWave("effect\\바실리카.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case AC_SHOWER: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      if (actor == nullptr) {
        return;
      }
      vector3d* source = &actor->placement.position;
      mode->SpawnArrowEffectToPosition(source, source, 18.0f);
      const int cellX = packet->x;
      const int cellY = packet->y;
      const int offsets[8][2] = {{1, 0}, {1, 1}, {1, -1}, {-1, 0}, {-1, 1}, {-1, -1}, {0, 1}, {0, -1}};
      for (int i = 0; i < 8; ++i) {
        float x;
        float z;
        mode->CellCenter(offsets[i][0] + cellX, offsets[i][1] + cellY, x, z);
        const float y = mode->scene->terrain->Height(x, z);
        vector3d target = {x, y, z};
        mode->SpawnArrowEffectToPosition(source, &target, 18.0f);
      }
      break;
    }
    case NJ_RAIGEKISAI: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      float x;
      float z;
      mode->CellCenter(packet->x, packet->y, x, z);
      const float y = mode->scene->terrain->Height(x, z);
      vector3d position;
      position.x = x;
      position.z = z;
      position.y = y;
      this->LaunchDummyEffect(&position, EF_THUNDERSTORM2, 200, 0);
      break;
    }
    case NPC_PSYCHIC_WAVE:
    case SO_PSYCHIC_WAVE: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      g_soundMgr->PlayWave("effect\\S사이킥웨이브.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      actor->LaunchEffect(EF_GUMGANG5, ZeroVector3d(), 0.0f);
      float x;
      float z;
      mode->CellCenter(packet->x, packet->y, x, z);
      const float y = mode->scene->terrain->Height(x, z);
      vector3d position;
      position.x = x;
      position.z = z;
      position.y = y;
      int count = message.level + 2;
      if (count > 7) {
        count = 7;
      } else if (count <= 0) {
        return;
      }
      for (int index = 0; index < count; ++index) {
        if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_MINEFFECT_PSYCHICWAVE, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_MINEFFECT_PSYCHICWAVE_BOTTOM, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
        } else {
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_NEW_PSYCHICWAVE, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_NEW_PSYCHICWAVE_BOTTOM, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
        }
      }
      break;
    }
    case NPC_CLOUD_KILL:
    case SO_CLOUD_KILL:
      actor->LaunchEffect(EF_GUMGANG5, ZeroVector3d(), 0.0f);
      g_soundMgr->PlayWave("effect\\S클라우드킬.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case WL_FROSTMISTY: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      float x;
      float z;
      mode->CellCenter(packet->x, packet->y, x, z);
      const float y = mode->scene->terrain->Height(x, z);
      vector3d position;
      position.x = x;
      position.z = z;
      position.y = y;
      this->LaunchDummyEffect(&position, EF_FROSTMYSTY, EffectLifetime(EF_FROSTMYSTY) + 10, 0);
      break;
    }
    case SO_EARTHGRAVE: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      g_soundMgr->PlayWave("effect\\G가시나무덫.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      actor->LaunchEffect(EF_GUMGANG5, ZeroVector3d(), 0.0f);
      float x;
      float z;
      mode->CellCenter(packet->x, packet->y, x, z);
      const float y = mode->scene->terrain->Height(x, z);
      const vector3d center = {x, y, z};
      int delay = 0;
      for (int degrees = 0; degrees < 1080; degrees += 72) {
        const int spread = std::rand() % 20;
        const float radius = static_cast<float>(spread >= 0 ? spread : 0) + g_fireflyModeFive;
        matrix rotation;
        rotation.MakeYRotation(static_cast<float>(degrees) / g_angleDivisor * 3.141592f);
        vector3d position;
        position.x = rotation.values[0] * radius + rotation.values[3] * 0.0f + rotation.values[6] * 0.0f + rotation.values[9] + center.x;
        position.y = rotation.values[1] * radius + rotation.values[4] * 0.0f + rotation.values[7] * 0.0f + rotation.values[10] + center.y;
        position.z = rotation.values[2] * radius + rotation.values[5] * 0.0f + rotation.values[8] * 0.0f + rotation.values[11] + center.z;
        CEffect* effect = g_effectMgr->Spawn(0, EF_NEW_EARTHGRAVE_VISUAL, position, 0, -1, 0, 0);
        if (effect) {
          effect->SetScale(0.5f);
          effect->SetDelay(delay);
        }
        effect = g_effectMgr->Spawn(0, EF_NEW_EARTHGRAVE_BOTTOM, position, 0, -1, 0, 0);
        if (effect) {
          effect->SetScale(0.5f);
          effect->SetDelay(delay);
        }
        delay += 70;
      }
      break;
    }
    case GN_CRAZYWEED: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      g_soundMgr->PlayWave("effect\\G가시나무덫.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      float x;
      float z;
      mode->CellCenter(packet->x, packet->y, x, z);
      const float y = mode->scene->terrain->Height(x, z);
      vector3d position;
      position.x = x;
      position.z = z;
      position.y = y;
      this->LaunchDummyEffect(&position, EF_SPR_PLANT9, 150, 0);
      break;
    }
    case LG_OVERBRAND: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      if (actor == nullptr) {
        return;
      }
      float angle = mode->CameraDesiredYaw() + actor->render.angle;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
      int effectId = 0;
      if (angle >= 0.0f && angle < 23.0f) {
        effectId = EF_NEW_OVERBRAND_06;
      } else if (angle >= 23.0f && angle < 67.0f) {
        effectId = EF_NEW_OVERBRAND_05;
      } else if (angle >= 67.0f && angle < 112.0f) {
        effectId = EF_NEW_OVERBRAND_03;
      } else if (angle >= 112.0f && angle < 157.0f) {
        effectId = EF_NEW_OVERBRAND_01;
      } else if (angle >= 157.0f && angle < 202.0f) {
        effectId = EF_NEW_OVERBRAND_12;
      } else if (angle >= 202.0f && angle < 247.0f) {
        effectId = EF_NEW_OVERBRAND_11;
      } else if (angle >= 247.0f && angle < 292.0f) {
        effectId = EF_NEW_OVERBRAND_09;
      } else if (angle >= 292.0f && angle < 337.0f) {
        effectId = EF_NEW_OVERBRAND_07;
      } else if (angle >= 337.0f && angle <= 360.0f) {
        effectId = EF_NEW_OVERBRAND_06;
      }
      g_effectMgr->Spawn(actor->render.accountId, effectId, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      g_soundMgr->PlayWave("effect\\LG_OVERBRAND.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    }
    case SR_RIDEINLIGHTNING: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      actor->LaunchEffect(EF_GUMGANG5, ZeroVector3d(), 0.0f);
      float x;
      float z;
      mode->CellCenter(packet->x, packet->y, x, z);
      const float y = mode->scene->terrain->Height(x, z);
      vector3d position;
      position.x = x;
      position.z = z;
      position.y = y;
      this->LaunchDummyEffect(&position, EF_GUMGANG5, 300, 0);
      this->LaunchDummyEffect(&position, EF_BASH3D6, 200, 0);
      this->LaunchDummyEffect(&position, EF_BLUELINE, 999, 0);
      g_soundMgr->PlayWave("effect\\SR_RIDEINLIGHTNING.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    }
    case WM_LULLABY_DEEPSLEEP: {
      g_soundMgr->PlayWave("effect\\안식의자장가.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      CRagEffect* effect = actor->LaunchEffect(EF_CHEMICAL_V2, ZeroVector3d(), 0.0f);
      if (effect != nullptr) {
        CGameMode* mode = g_modeMgr.GetGameMode();
        float x;
        float z;
        mode->CellCenter(packet->x, packet->y, x, z);
        const float y = mode->scene->terrain->Height(x, z);
        vector3d position;
        position.x = x;
        position.z = z;
        position.y = y;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        break;
      } else {
        return;
      }
    }
    case WM_DOMINION_IMPULSE: {
      CRagEffect* effect = actor->LaunchEffect(EF_CHEMICAL_V3, ZeroVector3d(), 0.0f);
      if (effect != nullptr) {
        CGameMode* mode = g_modeMgr.GetGameMode();
        float x;
        float z;
        mode->CellCenter(packet->x, packet->y, x, z);
        const float y = mode->scene->terrain->Height(x, z);
        vector3d position;
        position.x = x;
        position.z = z;
        position.y = y;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
        g_soundMgr->PlayWave("effect\\invisibility.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
        break;
      } else {
        return;
      }
    }
    case SC_CHAOSPANIC:
      g_soundMgr->PlayWave("effect\\chaospanic.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SC_MAELSTROM:
      g_soundMgr->PlayWave("effect\\maelstrom.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SC_BLOODYLUST:
      g_soundMgr->PlayWave("effect\\bloodylust.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SJ_BOOKOFCREATINGSTAR:
      if (actor == nullptr) {
        return;
      }
      g_effectMgr->Spawn(actor->render.accountId, EF_BOOK_OF_CREATINGSTAR, vector3d(actor->placement.position), 0, -1, 0, 0);
      break;
    case EM_DIAMOND_STORM: {
      vector3d position = {0.0f, 0.0f, 0.0f};
      this->CellCenter(packet->x, packet->y, position.x, position.z);
      position.y = this->scene->terrain->Height(position.x, position.z);
      g_effectMgr->Spawn(0, EF_DIAMOND_STORM_BOTTOM, vector3d(position), 0, -1, 0, 0);
      g_effectMgr->Spawn(0, EF_DIAMOND_STORM, vector3d(position), 0, -1, 0, 0);
      break;
    }
    case EM_TERRA_DRIVE: {
      vector3d position = {0.0f, 0.0f, 0.0f};
      this->CellCenter(packet->x, packet->y, position.x, position.z);
      position.y = this->scene->terrain->Height(position.x, position.z);
      g_effectMgr->Spawn(0, EF_TERRA_DRIVE_BOTTOM, vector3d(position), 0, -1, 0, 0);
      g_effectMgr->Spawn(0, EF_TERRA_DRIVE, vector3d(position), 0, -1, 0, 0);
      break;
    }
    default: {
      CSkillActionMgr* mgr = CSkillActionMgr::GetInstance();
      GroundSkillMessage args{};
      args.level = packet->level;
      args.y = packet->y;
      args.x = packet->x;
      args.skillId = packet->skillId;
      mgr->OnGroundSkillEffect(args.skillId, args.x, args.y, args.level, reinterpret_cast<int>(actor));
      break;
    }
    }
  } else {
    int action;
    int loopType;
    g_session.GetMonsterSkillInfo(g_session.GetJobName(job, -1), packet->skillId, &action, &loopType);
    if (packet->skillId == NPC_PULSESTRIKE2) {
      actor->LaunchEffect(EF_SOULBREAKER2, ZeroVector3d(), 0.0f);
    }
    if (packet->skillId == NPC_PSYCHIC_WAVE) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      g_soundMgr->PlayWave("effect\\S사이킥웨이브.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      actor->LaunchEffect(EF_GUMGANG5, ZeroVector3d(), 0.0f);
      float x;
      float z;
      mode->CellCenter(packet->x, packet->y, x, z);
      const float y = mode->scene->terrain->Height(x, z);
      vector3d position;
      position.x = x;
      position.z = z;
      position.y = y;
      int count = message.level + 2;
      if (count > 7) {
        count = 7;
      } else if (count <= 0) {
        return;
      }
      for (int index = 0; index < count; ++index) {
        if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_MINEFFECT_PSYCHICWAVE, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_MINEFFECT_PSYCHICWAVE_BOTTOM, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
        } else {
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_NEW_PSYCHICWAVE, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
          if (CEffect* effect = g_effectMgr->Spawn(0, EF_NEW_PSYCHICWAVE_BOTTOM, position, 0, -1, 0, 0)) {
            effect->SetDelay(index * 500);
          }
        }
      }
    }
  }
}

#pragma pack(push, 1)
struct GameAcceptEnterPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t startTime;
  /* 0006 */ unsigned char posDir[3];
  /* 0009 */ unsigned char xSize;
  /* 000A */ unsigned char ySize;
  /* 000B */ unsigned char font;
};
#pragma pack(pop)

// OFFSET: 0x00D1B890
// FUNCTION: fn_21620
void CGameMode::ReceiveAcceptEnter(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GameAcceptEnterPacket*>(data);
  if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
    Replay::Instance().SetState(REPLAY_STATE_RECORDING_MAP_CHANGE);
    g_windowMgr.replayRecordControlWnd->SendMsg(nullptr, UM_SETPOS, 0, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_REPLAYRECCONTROLWND);
  } else if (Replay::Instance().state == REPLAY_STATE_PLAYING) {
    Replay::Instance().SetState(REPLAY_STATE_PLAYING_MAP_CHANGE);
  }

  g_session.SetServerTime(packet->startTime);
  g_session.SetPlayerPosition(
    (packet->posDir[0] << 2) | (packet->posDir[1] >> 6), ((packet->posDir[1] & 0x3F) << 4) | (packet->posDir[2] >> 4), packet->posDir[2] & 0xF
  );
  g_session.chatFont = packet->font;

  char mapName[36];
  sprintf(mapName, "%s.rsw", g_session.m_navigationPlayerMap);
  g_modeMgr.Switch(1, mapName);
  g_session.SetOption(17, 0);
  GetRagConnection().SetBlock(0);
  if (g_pingLogEnabled) {
    FILE* file = fopen("PingLog.txt", "at");
    if (file) {
      __time32_t now;
      _time32(&now);
      fprintf(file, "\n");
      fprintf(file, "server:%s\n", g_session.m_accountName.c_str());
      fprintf(file, "ip:%s\n", g_zoneServerEndpoint.address);
      fprintf(file, "map:%s.gat\n", g_session.m_navigationPlayerMap);
      fprintf(file, "time:%s\n\n", _ctime32(&now));
      fclose(file);
    }
    g_pingLogTicks.clear();
    g_pingLogFirstTick = 0;
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_ACCEPT_ENTER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t startTime;
  /* 0006 */ unsigned char posDir[3];
  /* 0009 */ unsigned char xSize;
  /* 000A */ unsigned char ySize;
};
#pragma pack(pop)

// OFFSET: 0x00D1BA90
// FUNCTION: fn_50911
void CGameMode::ReceiveAcceptEnterPosition(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACCEPT_ENTER*>(data);
  g_session.SetServerTime(packet->startTime);
  const unsigned char *posDir = packet->posDir;
  g_session.SetPlayerPosition((posDir[0] << 2) | (posDir[1] >> 6), ((posDir[1] & 0x3F) << 4) | (posDir[2] >> 4), posDir[2] & 0xF);

  char mapName[36];
  sprintf(mapName, "%s.rsw", g_session.m_navigationPlayerMap);
  g_modeMgr.Switch(1, mapName);
  GetRagConnection().SetBlock(0);

  if (g_pingLogEnabled) {
    FILE *file = fopen("PingLog.txt", "at");
    if (file) {
      __time32_t now;
      _time32(&now);
      fprintf(file, "\n");
      fprintf(file, "server:%s\n", g_session.m_accountName.c_str());
      fprintf(file, "ip:%s\n", g_zoneServerEndpoint.address);
      fprintf(file, "map:%s.gat\n", g_session.m_navigationPlayerMap);
      fprintf(file, "time:%s\n\n", _ctime32(&now));
      fclose(file);
    }
    g_pingLogTicks.clear();
    g_pingLogFirstTick = 0;
  }
}

#pragma pack(push, 1)
struct RodexMailListEntry {
  /* 0000 */ std::uint8_t openType;
  /* 0001 */ std::int64_t mailId;
  /* 0009 */ std::uint8_t isRead;
  /* 000A */ std::uint8_t type;
  /* 000B */ char sender[24];
  /* 0023 */ int expireTime;
  /* 0027 */ std::int16_t titleLength;
  /* 0029 */ char title[1];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct RodexMailListHeader {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint8_t pageComplete;
};
#pragma pack(pop)

// OFFSET: 0x00D68730
// FUNCTION: fn_22043
void CGameMode::ReceiveRodexMailList(const unsigned char* packet) {
  const RodexMailListHeader* header = reinterpret_cast<const RodexMailListHeader*>(packet);
  int offset = sizeof(RodexMailListHeader);
  while (header->length > offset) {
    const RodexMailListEntry* entry = reinterpret_cast<const RodexMailListEntry*>(packet + offset);
    RodexMailMap* mails = nullptr;
    switch (entry->openType) {
    case MAIL_INBOX_NORMAL:
      mails = &g_rodexMailStore->m_normalMails;
      break;
    case MAIL_INBOX_ACCOUNT:
      mails = &g_rodexMailStore->m_accountMails;
      break;
    case MAIL_INBOX_RETURNED:
      mails = &g_rodexMailStore->m_returnedMails;
      break;
    }

    if (mails) {
      RodexMail mail;
      mail.isRead = entry->isRead;
      mail.type = entry->type;
      mail.title.assign(entry->title, entry->titleLength);
      mail.sender.assign(entry->sender, (std::min)(static_cast<std::size_t>(24), std::strlen(entry->sender)));
      const __time32_t now = _time32(nullptr);
      mail.expiresAt = entry->expireTime + now;
      if (entry->openType == MAIL_INBOX_NORMAL && !(mail.type & MAIL_TYPE_NPC)) {
        if (g_session.HasCharacterName(mail.sender)) {
          mail.isKnownSender = 1;
        } else {
          mail.isKnownSender = g_session.IsKnownName(mail.sender);
        }
      } else {
        mail.isKnownSender = 1;
      }

      if (mails->find(entry->mailId) == mails->end() && !mail.isRead) {
        ++g_rodexMailStore->unreadCount;
      }
      mails->insert(std::make_pair(entry->mailId, mail));
    }

    offset += entry->titleLength + offsetof(RodexMailListEntry, title);
  }

  if (packet[4] == 1) {
    g_rodexMailStore->isPageComplete = true;
    UIWindow* window = g_windowMgr.LookupWindow(WID_RODEXINBOXWND);
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
  }
}

#pragma pack(push, 1)
struct StatusChangeListPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ unsigned char on;
  /* 0009 */ std::uint16_t values[1];
};

struct StatusChangeExtendedPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t type;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ unsigned char on;
  /* 0009 */ std::uint32_t remaining;
  /* 000D */ int value1;
  /* 0011 */ int value2;
  /* 0015 */ int value3;
};

struct Window227EntriesPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint16_t entries[1];
};
#pragma pack(pop)

// OFFSET: 0x00D6EB70
// FUNCTION: fn_22116
void CGameMode::ReceiveStatusChangeList(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const StatusChangeListPacket*>(data);
  const int count = (packet->length - offsetof(StatusChangeListPacket, values)) / sizeof(std::uint16_t);
  const std::uint16_t* values = packet->values;
  for (int index = 0; index < count; ++index) {
    this->ApplyStatusChange(packet->aid, packet->on, 0x37F, 0, values[index], 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D71A30
// FUNCTION: fn_22139
void CGameMode::ReceiveStatusChangeExtended(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const StatusChangeExtendedPacket*>(data);
  switch (packet->type) {
  case EFST_WHISTLE:
  case EFST_ASSASSINCROSS:
  case EFST_POEMBRAGI:
  case EFST_APPLEIDUN:
  case EFST_HUMMING:
  case EFST_DONTFORGETME:
  case EFST_FORTUNEKISS:
  case EFST_SERVICEFORYOU:
  case EFST_RICHMANKIM:
  case EFST_ETERNALCHAOS:
  case EFST_DRUMBATTLEFIELD:
  case EFST_RINGNIBELUNGEN:
  case EFST_ROKISWEIL:
  case EFST_INTOABYSS:
  case EFST_SIEGFRIED:
  case EFST_UNLIMITED_HUMMING_VOICE:
  case EFST_MUSICAL_INTERLUDE:
  case EFST_JAWAII_SERENADE:
  case EFST_PRON_MARCH:
    return;
  }

  this->ApplyStatusChange(packet->aid, packet->on, packet->type, packet->remaining, packet->value1, packet->value2, packet->value3, 0, 0);
}

// OFFSET: 0x00D71790
// FUNCTION: fn_22137
void CGameMode::ReceiveWindow227Entries(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const Window227EntriesPacket*>(data);
  const unsigned int count = (packet->length - offsetof(Window227EntriesPacket, entries)) / sizeof(std::uint16_t);
  if (count == 0) {
    PacketIdOnly request;
    request.id = ID_CZ_CANCEL_MERGE_ITEM;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(request.id), &request);
    return;
  }

  std::vector<char> entries;
  const char* first = reinterpret_cast<const char*>(packet->entries);
  entries.insert(entries.end(), first, first + count * sizeof(std::uint16_t));
  UIWindow* window = g_windowMgr.EnsureWindow(WID_MERGEITEMWND);
  if (window) {
    window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(entries.data()), count, 0, 0);
  }
}

#pragma pack(push, 1)
struct ItemDropPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int itemId;
  /* 000A */ std::uint16_t type;
  /* 000C */ unsigned char identified;
  /* 000D */ std::int16_t column;
  /* 000F */ std::int16_t row;
  /* 0011 */ unsigned char subColumn;
  /* 0012 */ unsigned char subRow;
  /* 0013 */ std::int16_t count;
  /* 0015 */ unsigned char showEffect;
  /* 0016 */ std::uint16_t grade;
};
#pragma pack(pop)

struct ItemFallEntry {
  /* 0000 */ char itemId[0x20];
  /* 0020 */ std::uint32_t aid;
  /* 0024 */ int column;
  /* 0028 */ int row;
  /* 002C */ int subColumn;
  /* 0030 */ int subRow;
  /* 0034 */ int falling;
  /* 0038 */ int count;
  /* 003C */ unsigned char identified;
  /* 003E */ std::uint16_t type;
  /* 0040 */ unsigned char showEffect;
  /* 0042 */ std::uint16_t grade;
};

// OFFSET: 0x00D6FB20
// FUNCTION: fn_22126
void CGameMode::ReceiveItemDropEntry(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemDropPacket*>(data);
  ItemFallEntry entry = {};
  _itoa(packet->itemId, entry.itemId, 10);
  entry.column = packet->column;
  entry.aid = packet->aid;
  entry.row = packet->row;
  entry.subColumn = packet->subColumn;
  entry.subRow = packet->subRow;
  entry.count = packet->count;
  entry.identified = packet->identified;
  entry.type = packet->type;
  entry.showEffect = packet->showEffect;
  entry.falling = 1;
  entry.grade = packet->grade;

  CItem* item = this->scene->GetItemByAID(packet->aid);
  if (!item) {
    item = new CItem;
    this->scene->objects.push_back(item);
    this->scene->items.emplace_back(item);
  }

  const std::int64_t entryAddress = reinterpret_cast<int>(&entry);
  item->SendMsg(nullptr, AM_INITSTANDENTRY, entryAddress, 0, 0, 0, 0, 0);
}
#pragma pack(push, 1)
struct SpriteChangePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ unsigned char type;
  /* 0007 */ unsigned char value;
};

struct SpriteChange2Packet {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ unsigned char type;
  union {
    /* 0007 */ std::int64_t value;
    struct {
      /* 0007 */ std::int32_t valueLow;
      /* 000B */ std::int32_t valueHigh;
    };
  };
};
#pragma pack(pop)

// OFFSET: 0x00D44C90
// FUNCTION: fn_21837
void CGameMode::ReceiveSpriteChange(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const SpriteChangePacket*>(data);
  CGameActor* actor;
  if (packet->aid == g_session.m_aid) {
    actor = this->scene->player;
    switch (packet->type) {
    case LOOK_BASE:
      g_session.UpdateBodyStyle(g_session.GetDisplayJob(), g_session.m_bodyStyle, g_session.m_bodyCostume);
      g_session.SetJob(packet->value);
      break;
    case LOOK_HAIR:
      g_session.m_head = packet->value;
      break;
    case LOOK_WEAPON:
      g_session.m_weaponLook = packet->value;
      break;
    case LOOK_HEAD_BOTTOM:
      g_session.m_accessory = packet->value;
      break;
    case LOOK_HAIR_COLOR:
      g_session.m_headPalette = packet->value;
      break;
    case LOOK_CLOTHES_COLOR:
      g_session.UpdateBodyStyle(g_session.GetDisplayJob(), packet->value, g_session.m_bodyCostume);
      break;
    case LOOK_HEAD_TOP:
      g_session.m_accessory2 = packet->value;
      break;
    case LOOK_HEAD_MID:
      g_session.m_accessory3 = packet->value;
      break;
    case LOOK_SHIELD:
      g_session.m_shield = packet->value;
      break;
    }
    if (!actor) {
      return;
    }
  } else {
    actor = this->scene->GetGameActorByAID(packet->aid);
  }

  if (actor) {
    switch (packet->type) {
    case LOOK_BASE:
      actor->SetActorJob(packet->value);
      actor->SetImfFileName();
      actor->SetHeadPaletteName();
      actor->SetBodyPaletteName();
      break;
    case LOOK_HAIR:
      actor->SetSprHead(packet->value);
      actor->SetImfFileName();
      actor->SetHeadPaletteName();
      actor->RefreshAccessory3();
      break;
    case LOOK_WEAPON: {
      actor->SetSprWeapon(packet->value);
      break;
    }
    case LOOK_HEAD_BOTTOM:
      actor->SetSprAccessory(packet->value);
      break;
    case LOOK_HAIR_COLOR:
      actor->SetHeadPalette(packet->value);
      break;
    case LOOK_CLOTHES_COLOR:
      actor->SetBodyPalette(packet->value);
      break;
    case LOOK_HEAD_TOP:
      actor->SetSprAccessory2(packet->value);
      break;
    case LOOK_HEAD_MID:
      actor->SetSprAccessory3(packet->value);
      break;
    case LOOK_SHIELD:
      actor->SetSprShield(packet->value);
      break;
    }
  } else {
    CSkill* skill = this->scene->GetSkillByAID(packet->aid);
    if (skill && packet->type == LOOK_BASE) {
      skill->SendMsg(nullptr, AM_SETJOB, packet->value, 0, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D44760
// FUNCTION: fn_21836
void CGameMode::ReceiveSpriteChange2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const SpriteChange2Packet*>(data);
  CGameActor* actor;
  if (packet->aid == g_session.m_aid) {
    actor = this->scene->player;
    switch (packet->type) {
    case LOOK_BASE:
      g_session.UpdateBodyStyle(g_session.GetDisplayJob(), g_session.m_bodyStyle, g_session.m_bodyCostume);
      if (g_session.m_job != packet->value) {
        g_session.SetJob(packet->valueLow);
      }
      break;
    case LOOK_HAIR:
      g_session.m_head = packet->valueLow;
      break;
    case LOOK_WEAPON: {
      g_session.m_weaponLook = packet->value;
      const int shield = packet->valueHigh;
      const int weapon = packet->valueLow;
      const int view = g_session.GetWeaponViewValue(shield);
      if (weapon != 0 && view == -1) {
        g_session.m_shield = shield;
      }
      break;
    }
    case LOOK_HEAD_BOTTOM:
      g_session.m_accessory = packet->valueLow;
      break;
    case LOOK_HAIR_COLOR:
      g_session.m_headPalette = packet->valueLow;
      break;
    case LOOK_CLOTHES_COLOR:
      g_session.UpdateBodyStyle(g_session.GetDisplayJob(), packet->valueLow, g_session.m_bodyCostume);
      break;
    case LOOK_HEAD_TOP:
      g_session.m_accessory2 = packet->valueLow;
      break;
    case LOOK_HEAD_MID:
      g_session.m_accessory3 = packet->valueLow;
      break;
    case LOOK_RESET_COSTUMES:
      g_session.m_accessory = 0;
      g_session.m_accessory2 = 0;
      g_session.m_accessory3 = 0;
      g_session.m_robe = 0;
      break;
    case LOOK_ROBE:
      g_session.m_robe = packet->valueLow;
      break;
    case LOOK_BODY2:
      g_session.m_bodyCostume = packet->valueLow;
      break;
    case LOOK_SEX:
      g_session.SetFlag(packet->valueLow);
      actor->SetSex(packet->valueLow);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GENDER_CHANGE_MESSAGE_COMPLETE)), 0, 0, 0, 0);
      break;
    }
    if (!actor) {
      return;
    }
  } else {
    actor = this->scene->GetGameActorByAID(packet->aid);
  }

  if (actor) {
    switch (packet->type) {
    case LOOK_BASE:
      actor->SetActorJob(packet->valueLow);
      if (packet->aid == g_session.m_aid) {
        actor->SetBodyPalette(g_session.m_bodyStyle);
      }
      actor->SetImfFileName();
      actor->SetHeadPaletteName();
      actor->SetBodyPaletteName();
      break;
    case LOOK_HAIR:
      actor->SetSprHead(packet->valueLow);
      actor->SetImfFileName();
      actor->SetHeadPaletteName();
      actor->RefreshAccessory3();
      break;
    case LOOK_WEAPON: {
      const int weapon = packet->valueLow;
      const int shield = packet->valueHigh;
      const int view = g_session.GetWeaponViewValue(shield);
      switch (actor->GetEffectiveJob(-1)) {
      case JT_ASSASSIN:
      case JT_ASSASSIN_H:
      case JT_ASSASSIN_B:
      case JT_GUILLOTINE_CROSS:
      case JT_GUILLOTINE_CROSS_H:
      case JT_GUILLOTINE_CROSS_B:
      case JT_SHADOW_CROSS:
        actor->SetSprWeapon2(packet->value);
        break;
      default:
        actor->SetSprWeapon2(weapon);
        break;
      }
      if (view == -1 || shield == 0) {
        actor->SetSprShield(shield);
      }
      break;
    }
    case LOOK_HEAD_BOTTOM:
      actor->SetSprAccessory(packet->valueLow);
      break;
    case LOOK_HAIR_COLOR:
      actor->SetHeadPalette(packet->valueLow);
      break;
    case LOOK_CLOTHES_COLOR:
      actor->SetBodyPalette(packet->valueLow);
      break;
    case LOOK_HEAD_TOP:
      actor->SetSprAccessory2(packet->valueLow);
      break;
    case LOOK_HEAD_MID:
      actor->SetSprAccessory3(packet->valueLow);
      break;
    case LOOK_SHOES:
      actor->SetSprShoe(packet->valueLow);
      break;
    case LOOK_RESET_COSTUMES:
      actor->SetSprAccessory(0);
      actor->SetSprAccessory2(0);
      actor->SetSprAccessory3(0);
      actor->SetSprRobe(0, 0);
      break;
    case LOOK_ROBE:
      actor->SetSprRobe(packet->valueLow, 0);
      break;
    case LOOK_BODY2:
      actor->SetBodyCostume(packet->valueLow, 1);
      if (HasFalcon(actor->GetStateFlags())) {
        actor->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
        actor->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(actor->GetStateFlags())) {
        actor->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
        actor->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      break;
    case LOOK_SEX:
      actor->SetSex(packet->valueLow);
      break;
    }
  } else {
    CSkill* skill = this->scene->GetSkillByAID(packet->aid);
    if (skill && packet->type == LOOK_BASE) {
      skill->SendMsg(nullptr, AM_SETJOB, packet->value, 0, 0, 0, 0, 0);
    }
  }
}

#pragma pack(push, 1)
struct MapPropertyPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t mapPropertyId;
  /* 0004 */ std::uint32_t flags;
};
#pragma pack(pop)

// OFFSET: 0x00D19B30
// FUNCTION: fn_21613
void CGameMode::ReceiveMapProperty(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const MapPropertyPacket*>(data);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 7, packet->flags & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 8, (packet->flags >> 1) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 9, (packet->flags >> 2) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 15, (packet->flags >> 3) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 16, (packet->flags >> 4) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 17, (packet->flags >> 5) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 18, (packet->flags >> 6) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 19, (packet->flags >> 7) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 20, (packet->flags >> 8) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 40, (packet->flags >> 9) & 1);
  g_mapPropertyMgr->SetValue(packet->mapPropertyId, 41, (packet->flags >> 10) & 1);
  g_session.mapPropertyId = packet->mapPropertyId;

  g_serviceOptions.Set(TT_MIN_EFFECT_ON_OFF, g_session.m_serviceOption229 != 0);
  g_session.m_isSiegeZone = 0;
  g_session.m_isPvpZone = 0;
  g_session.partyBlocked = 0;
  if (g_session.GetMapProperty0F()) {
    g_serviceOptions.Set(TT_MIN_EFFECT_ON_OFF, 1);
  }
  if (g_session.GetMapProperty10()) {
    g_session.m_isSiegeZone = 1;
  }
  if (g_session.GetMapProperty11()) {
    g_session.m_isPvpZone = 1;
  }
  if (g_session.GetMapProperty12()) {
    g_session.partyBlocked = 1;
  }
  if (g_session.GetMapProperty09()) {
    this->scene->isSiegeMode = 1;
  }
  if (g_session.GetMapProperty13()) {
    this->scene->isBattleFieldMode = 1;
  }

  if (GetBaseJob(g_session.GetDisplayJob()) == JT_STAR && !g_mapPropertyMgr->GetValue(g_session.mapPropertyId, 41)) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BLOCK_SUNMOONSTAR_MIRACLE)), 0xFFFF64, 0, 0, 0);
  }
  if (GetBaseJob(g_session.GetDisplayJob()) == JT_STAR_B && !g_mapPropertyMgr->GetValue(g_session.mapPropertyId, 41)) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BLOCK_SUNMOONSTAR_MIRACLE)), 0xFFFF64, 0, 0, 0);
  }
  if ((g_session.GetDisplayJob() == JT_STAR_EMPEROR || g_session.GetDisplayJob() == JT_STAR_EMPEROR_B || g_session.GetDisplayJob() == JT_SKY_EMPEROR) &&
      !g_mapPropertyMgr->GetValue(g_session.mapPropertyId, 41)) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BLOCK_SUNMOONSTAR_MIRACLE)), 0xFFFF64, 0, 0, 0);
  }
  if (g_mapPropertyMgr->GetValue(packet->mapPropertyId, 20)) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DISABLE_COSTUMEITEM_MAP)), 0xFFFF64, 0, 0, 0);
  }

  PacketIdOnly request;
  request.id = ID_CZ_BLOCKING_PLAY_CANCEL;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(request.id), &request);
}

#pragma pack(push, 1)
struct StovePurchaseResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int result;
  /* 0006 */ int itemId;
  /* 000A */ int count;
};
#pragma pack(pop)

// OFFSET: 0x00D6B5C0
// FUNCTION: fn_22069
void CGameMode::ReceiveStovePurchaseResult(const unsigned char* data) {
  if (!g_session.m_launchPassCommandLine) {
    return;
  }

  const auto* packet = reinterpret_cast<const StovePurchaseResultPacket*>(data);
  std::string message;
  switch (packet->result) {
  case STOVE_PURCHASE_SUCCESS: {
    char name[256];
    std::memset(name, 0, sizeof(name));
    int capacity = sizeof(name);
    ITEM_INFO item;
    item.SetItemId(packet->itemId);
    item.GetIdDisplayName(name, capacity, 0);
    message = static_cast<const std::string&>(FormatOwnedString("%s아이템 %d개 지급 완료", name, packet->count));
  }
  case STOVE_PURCHASE_RESUME_PENDING_OPERATION:
    switch (g_stoveMgr->m_pendingOperation) {
    case STOVE_OPERATION_TERMS_AGREEMENT:
      g_stoveMgr->FetchStoveTermsAgreement();
      break;
    case STOVE_OPERATION_PURCHASE: {
      g_stoveMgr->m_pendingOperation = STOVE_OPERATION_NONE;
      UICashShopWnd* window = static_cast<UICashShopWnd*>(g_windowMgr.LookupWindow(WID_CASHSHOP_WND));
      g_stoveMgr->StartPurchase(window->m_cart->m_cartItems);
      break;
    }
    }
    break;
  case STOVE_PURCHASE_NOT_STOVE_USER:
    message = static_cast<const std::string&>(FormatOwnedString("Stove 유저가 아닙니다."));
    break;
  case STOVE_PURCHASE_UNKNOWN_5:
  case STOVE_PURCHASE_UNKNOWN_6:
  case STOVE_PURCHASE_UNKNOWN_7:
    message = static_cast<const std::string&>(FormatOwnedString("아이템 수령 실패"));
    break;
  case STOVE_PURCHASE_UNKNOWN_3:
  case STOVE_PURCHASE_UNKNOWN_4:
    message = LookupMessage(MSI_PICKUP_FAILED_ITEMCREATE);
    break;
  default:
    message = static_cast<const std::string&>(FormatOwnedString("Unknown Error (Stove:%d)", packet->result));
    break;
  }

  g_stoveMgr->m_pendingOperation = STOVE_OPERATION_NONE;
  if (message.size() != 0) {
    g_windowMgr.Confirm(message.c_str(), 0, true, false, 0, "메시지", 280, 120, 0);
  }
}

#pragma pack(push, 1)
struct OngoingQuestListPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ int count;
};

struct OngoingQuestEntry {
  /* 0000 */ unsigned int questId;
  /* 0004 */ bool state;
  /* 0005 */ int startTime;
  /* 0009 */ int endTime;
  /* 000D */ std::int16_t huntCount;
};

struct OngoingQuestHunt {
  /* 0000 */ int huntId;
  /* 0004 */ int conditionFlags;
  /* 0008 */ int mobId;
  /* 000C */ std::int16_t minLevel;
  /* 000E */ std::int16_t maxLevel;
  /* 0010 */ std::int16_t count;
  /* 0012 */ std::int16_t maxCount;
  /* 0014 */ char name[24];
};

struct OngoingQuestHunt2 {
  /* 0000 */ std::int64_t huntId;
  /* 0008 */ int conditionFlags;
  /* 000C */ int mobId;
  /* 0010 */ std::int16_t minLevel;
  /* 0012 */ std::int16_t maxLevel;
  /* 0014 */ std::int16_t count;
  /* 0016 */ std::int16_t maxCount;
  /* 0018 */ char name[24];
};
#pragma pack(pop)

// INLINED
static bool QuestState(const OngoingQuestEntry* entry) {
  return entry->state;
}

// OFFSET: 0x00D59F90
// FUNCTION: fn_51881
std::tm ToLocalTime(__time32_t value) {
  const __time32_t time = std::max<__time32_t>(0, value);
  return *_localtime32(&time);
}

// OFFSET: 0x00D6C510
// FUNCTION: fn_22082
void CGameMode::ReceiveOngoingQuestList(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const OngoingQuestListPacket*>(data);
  const unsigned char* cursor = data + sizeof(OngoingQuestListPacket);
  for (int index = 0; index < packet->count; ++index) {
    const auto* entry = reinterpret_cast<const OngoingQuestEntry*>(cursor);
    cursor += sizeof(OngoingQuestEntry);
    if (g_renewQuestMgr->SetOngoingQuestState(entry->questId, QuestState(entry))) {
      cursor += entry->huntCount * sizeof(OngoingQuestHunt);
      continue;
    } else {
      RenewQuestOngoingInfo info;
      info.m_state = entry->state;
      __time32_t endTime = std::max<__time32_t>(0, entry->endTime);
      const tm time = *_localtime32(&endTime);
      const int rawEndTime = entry->endTime;
      info.m_year = time.tm_year + 1900;
      info.m_month = time.tm_mon + 1;
      info.m_day = time.tm_mday;
      info.m_hour = rawEndTime != 0 ? time.tm_hour : 0;
      info.m_minute = rawEndTime != 0 ? time.tm_min : 0;
      info.m_huntCount = static_cast<char>(entry->huntCount);
      for (int i = 0; i < entry->huntCount; ++i) {
        const auto* hunt = reinterpret_cast<const OngoingQuestHunt*>(cursor);
        cursor += sizeof(OngoingQuestHunt);
        info.m_huntId[i] = hunt->huntId;
        info.m_huntConditionFlags[i] = hunt->conditionFlags;
        const int mobId = hunt->mobId;
        info.m_huntMobId[i] = mobId;
        info.m_huntKillCount[i] = hunt->count;
        info.m_huntMaxCount[i] = hunt->maxCount;
        info.m_huntMinLevel[i] = hunt->minLevel;
        info.m_huntMaxLevel[i] = hunt->maxLevel;
        if ((mobId > JT_MON_BEGIN && mobId < JT_MONSTER_LAST) || static_cast<unsigned int>(mobId - JT_EXTENDED_JOB_NAME_START) <= QUEST_HUNT_CONDITIONAL_MONSTER - JT_EXTENDED_JOB_NAME_START) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", hunt->name);
        } else if (mobId == QUEST_HUNT_DEATH) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_DEAD));
        } else if (mobId == QUEST_HUNT_PVP) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_PVP));
        } else if (mobId == QUEST_HUNT_MAP_VISIT) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", g_session.GetMapDisplayName(FormatOwnedString("%s.rsw", hunt->name).c_str()));
        } else {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", g_session.GetJobName(mobId, 99));
        }
      }

      g_renewQuestMgr->AddOngoingQuest(entry->questId, info);
    }
  }

  g_renewQuestMgr->UpdateQuestWindows();
}

// OFFSET: 0x00D6CAD0
// FUNCTION: fn_22083
void CGameMode::ReceiveOngoingQuestList2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const OngoingQuestListPacket*>(data);
  const unsigned char* cursor = data + sizeof(OngoingQuestListPacket);
  for (int index = 0; index < packet->count; ++index) {
    const auto* entry = reinterpret_cast<const OngoingQuestEntry*>(cursor);
    cursor += sizeof(OngoingQuestEntry);
    if (g_renewQuestMgr->SetOngoingQuestState(entry->questId, QuestState(entry))) {
      cursor += entry->huntCount * sizeof(OngoingQuestHunt2);
      continue;
    } else {
      RenewQuestOngoingInfo info;
      info.m_state = entry->state;
      __time32_t endTime = std::max<__time32_t>(0, entry->endTime);
      const tm time = *_localtime32(&endTime);
      const int rawEndTime = entry->endTime;
      info.m_year = time.tm_year + 1900;
      info.m_month = time.tm_mon + 1;
      info.m_day = time.tm_mday;
      info.m_hour = rawEndTime != 0 ? time.tm_hour : 0;
      info.m_minute = rawEndTime != 0 ? time.tm_min : 0;
      info.m_huntCount = static_cast<char>(entry->huntCount);
      for (int i = 0; i < entry->huntCount; ++i) {
        const auto* hunt = reinterpret_cast<const OngoingQuestHunt2*>(cursor);
        cursor += sizeof(OngoingQuestHunt2);
        info.m_huntId[i] = hunt->huntId;
        info.m_huntConditionFlags[i] = hunt->conditionFlags;
        const int mobId = hunt->mobId;
        info.m_huntMobId[i] = mobId;
        info.m_huntKillCount[i] = hunt->count;
        info.m_huntMaxCount[i] = hunt->maxCount;
        info.m_huntMinLevel[i] = hunt->minLevel;
        info.m_huntMaxLevel[i] = hunt->maxLevel;
        if ((mobId > JT_MON_BEGIN && mobId < JT_MONSTER_LAST) || static_cast<unsigned int>(mobId - JT_EXTENDED_JOB_NAME_START) <= QUEST_HUNT_CONDITIONAL_MONSTER - JT_EXTENDED_JOB_NAME_START) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", hunt->name);
        } else if (mobId == QUEST_HUNT_DEATH) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_DEAD));
        } else if (mobId == QUEST_HUNT_PVP) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_PVP));
        } else if (mobId == QUEST_HUNT_MAP_VISIT) {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", g_session.GetMapDisplayName(FormatOwnedString("%s.rsw", hunt->name).c_str()));
        } else {
          StringFormat(info.m_huntName[i], 0x33, static_cast<std::size_t>(-1), "%s", g_session.GetJobName(mobId, 99));
        }
      }

      g_renewQuestMgr->AddOngoingQuest(entry->questId, info);
    }
  }

  g_renewQuestMgr->UpdateQuestWindows();
}

#pragma pack(push, 1)
struct ShopItemListEntry {
  /* 0000 */ int price;
  /* 0004 */ std::int16_t amount;
  /* 0006 */ std::int16_t index;
  /* 0008 */ unsigned char type;
  /* 0009 */ int itemId;
  /* 000D */ unsigned char identified;
  /* 000E */ unsigned char damaged;
  /* 000F */ std::uint32_t card0;
  /* 0013 */ std::uint32_t card1;
  /* 0017 */ std::uint32_t card2;
  /* 001B */ std::uint32_t card3;
  /* 001F */ ItemSlotOption options[5];
  /* 0038 */ std::uint32_t location;
  /* 003C */ std::uint16_t sprite;
  /* 003E */ unsigned char refine;
  /* 003F */ unsigned char grade;
};

struct ShopItemListHeader {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint32_t ownerAid;
  /* 0008 */ std::uint32_t storeId;
  /* 000C */ bool myShop;
  /* 000D */ std::uint32_t duration;

  // INLINED
  bool MyShop() const {
    return this->myShop;
  }
};
#pragma pack(pop)

// OFFSET: 0x00D703A0
// FUNCTION: fn_22130
void CGameMode::ReceiveShopItemListPacket(const unsigned char* data) {
  const auto* header = reinterpret_cast<const ShopItemListHeader*>(data);
  const auto* entries = reinterpret_cast<const ShopItemListEntry*>(data + sizeof(ShopItemListHeader));
  const long long count = static_cast<int>((header->length - sizeof(ShopItemListHeader)) / sizeof(ShopItemListEntry));
  std::vector<ITEM_INFO> items;
  items.reserve(count);
  for (long long i = 0; i < count; ++i) {
    ITEM_INFO item;
    item.itemIndex = entries[i].index;
    item.price = entries[i].price;
    item.realPrice = entries[i].price;
    item.itemType = entries[i].type;
    item.quantity = entries[i].amount;
    item.identified = entries[i].identified;
    item.damaged = entries[i].damaged;
    item.refiningLevel = entries[i].refine;
    item.SetItemId(entries[i].itemId);
    item.cards[0] = entries[i].card0;
    item.cards[1] = entries[i].card1;
    item.cards[2] = entries[i].card2;
    item.cards[3] = entries[i].card3;
    item.optionCount = CountItemSlotOptions(entries[i].options);
    for (long long option = 0; option < item.optionCount; ++option) {
      item.options[option] = entries[i].options[option];
    }
    item.location = entries[i].location;
    item.sprite = entries[i].sprite;
    item.grade = entries[i].grade;
    items.push_back(item);
  }

  this->ReceiveShopItemList(items, header->ownerAid, header->storeId, header->duration, header->MyShop());
}

// OFFSET: 0x00D71720
// FUNCTION: fn_22136
void CGameMode::RequestLocalMapMove(const char* mapName, std::uint16_t x, std::uint16_t y) {
  struct MapMovePacket {
    /* 0000 */ std::uint16_t id;
    /* 0002 */ char mapName[16];
    /* 0012 */ std::uint16_t x;
    /* 0014 */ std::uint16_t y;
  } packet;

  g_session.m_localMapMove = 1;
  packet.id = ID_ZC_NPCACK_MAPMOVE;
  strcpy_s(packet.mapName, sizeof(packet.mapName), mapName);
  packet.x = x;
  packet.y = y;
  this->ReceiveMapMove(reinterpret_cast<const unsigned char*>(&packet));
}

#pragma pack(push, 1)
struct GradeEnchantBroadcastPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[24];
  /* 001A */ int itemId;
  /* 001E */ std::int16_t grade;
  /* 0020 */ unsigned char success;
};
#pragma pack(pop)

// OFFSET: 0x00D6D400
// FUNCTION: fn_22089
void CGameMode::ReceiveRefineStatus(const char* playerName, int itemId, unsigned char refine, bool success) {
  std::string name;
  name.assign(playerName, 24);
  std::string itemName;
  ITEM_INFO item;
  item.SetItemId(itemId);
  item.identified = 1;
  {
    itemName = item.DisplayName(0);
  }

  int messageId = MSI_BROADCASTING_REFINING_FAIL_LEVEL_9;
  if (success) {
    messageId = MSI_BROADCASTING_REFINING_SUCCESS_LEVEL_9;
  }
  std::string text = FormatOwnedString(LookupMessage(messageId), name.c_str(), refine, itemName.c_str());
  if (UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon()) {
    BroadcastBalloonMessage message;
    message.lines.emplace_back(text, 0x62B0FFu, 0u);
    balloon->AddMessage(0, message);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0x62B0FF, 0, 0, 0);
}

// OFFSET: 0x00D6F000
// FUNCTION: fn_22122
void CGameMode::ReceiveGradeEnchantBroadcast(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GradeEnchantBroadcastPacket*>(data);
  std::string name;
  name.assign(packet->name, 24);
  std::string itemName;
  ITEM_INFO item;
  item.SetItemId(packet->itemId);
  item.identified = 1;
    itemName = item.DisplayName(0);
  std::string grade;
  if (1 == packet->grade) {
    grade = "D";
  } else if (2 == packet->grade) {
    grade = "C";
  } else if (3 == packet->grade) {
    grade = "B";
  } else if (4 == packet->grade) {
    grade = "A";
  } else if (5 == packet->grade) {
    grade = "R";
  } else if (6 == packet->grade) {
    grade = "S";
  } else if (7 == packet->grade) {
    grade = "SS";
  }

  std::string text;
  if (packet->success == 1) {
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_BROADCASTING_GRADE_ENCHANT_SUCCESS), name.c_str(), grade.c_str(), itemName.c_str()));
  } else {
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_BROADCASTING_GRADE_ENCHANT_FAIL), name.c_str(), grade.c_str(), itemName.c_str()));
  }

  if (UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon()) {
    BroadcastBalloonMessage message;
    message.lines.emplace_back(text, 0x62B0FF, 0);
    balloon->AddMessage(0, message);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0x62B0FF, 0, 0, 0);
}

#pragma pack(push, 1)
struct RodexReadMailPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ unsigned char type;
  /* 0005 */ std::int64_t mailId;
  /* 000D */ std::int16_t textLength;
  /* 000F */ std::int64_t zeny;
  /* 0017 */ unsigned char itemCount;
  /* 0018 */ char text[1];
};
#pragma pack(pop)

// OFFSET: 0x00D5A960
// FUNCTION: fn_51973
__forceinline void CGameMode::ReadRodexMail(bool* found, RodexMailMap::iterator* mail, const char* text, unsigned char itemCount, unsigned char type, std::int16_t textLength, std::int64_t mailId, std::int64_t zeny) {
  if (*found == false) {
    RodexMailMap::iterator& mailIt = *mail;
    g_rodexMailStore->currentMailId = mailId;
    g_rodexMailStore->inboxType = type;
    switch (type) {
    case MAIL_INBOX_NORMAL:
mailIt = g_rodexMailStore->m_normalMails.find(mailId); if (mailIt != g_rodexMailStore->m_normalMails.end()) *found = true; break;
    case MAIL_INBOX_ACCOUNT:
mailIt = g_rodexMailStore->m_accountMails.find(mailId); if (mailIt != g_rodexMailStore->m_accountMails.end()) *found = true; break;
    case MAIL_INBOX_RETURNED:
mailIt = g_rodexMailStore->m_returnedMails.find(mailId); if (mailIt != g_rodexMailStore->m_returnedMails.end()) *found = true; break;
    }
    if (true == *found) {
      if (!mailIt->second.isRead) {
        --g_rodexMailStore->unreadCount;
        if (g_rodexMailStore->unreadCount == 0) {
          if (UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
            window->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, MENUICON_MAIL, 0, 0);
          }
        }
      }

      mailIt->second.body.insert(mailIt->second.body.end(), text, text + textLength);
      mailIt->second.hasItem = itemCount;
      mailIt->second.zeny = zeny;
      mailIt->second.isRead = 1;
    }
  } else {
    if (!g_windowMgr.CloseWindow(WID_RODEXCONTENTSWND)) {
      g_windowMgr.EnsureWindow(WID_RODEXCONTENTSWND);
      g_windowMgr.rodexContentsWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D6B120
// FUNCTION: fn_22068
void CGameMode::ReceiveRodexReadMail(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RodexReadMailPacket*>(data);
  g_session.ClearItemQuantities();
  const char* text = packet->text;
  bool found = false;
  RodexMailMap::iterator mail;
  this->ReadRodexMail(&found, &mail, text, packet->itemCount, packet->type, packet->textLength, packet->mailId, packet->zeny);
  if (found == true) {
    for (long long i = 0; i < packet->itemCount; ++i) {
      memcpy_s(&mail->second.attachments.items[i], sizeof(RodexMailItem), &reinterpret_cast<const RodexMailItem*>(packet->text + packet->textLength)[i], sizeof(RodexMailItem));

      ITEM_INFO item;
      item.itemType = mail->second.attachments.items[i].type;
      item.location = mail->second.attachments.items[i].location;
      item.quantity = mail->second.attachments.items[i].quantity;
      for (int index = 0; index < 4; ++index) {
        item.cards[index] = mail->second.attachments.items[i].cards[index];
      }
      item.SetItemId(mail->second.attachments.items[i].itemId);
      item.identified = mail->second.attachments.items[i].identified;
      item.damaged = mail->second.attachments.items[i].damaged;
      item.refiningLevel = mail->second.attachments.items[i].refine;
      item.bindOnEquip = mail->second.attachments.items[i].wearState;
      item.sprite = mail->second.attachments.items[i].viewSprite;
      item.optionCount = CountItemSlotOptions(mail->second.attachments.items[i].options);
      for (long long option = 0; option < item.optionCount; ++option) {
        item.options[option] = mail->second.attachments.items[i].options[option];
      }
      item.grade = mail->second.attachments.items[i].grade;
      g_session.AddItemToFreeSlot(item);
    }

    this->ReadRodexMail(&found, nullptr, nullptr, 0, 0, 0, 0, 0);
  }
}

#pragma pack(push, 1)
struct RodexMailPageEntry {
  /* 0000 */ std::int64_t mailId;
  /* 0008 */ unsigned char isRead;
  /* 0009 */ unsigned char type;
  /* 000A */ char sender[24];
  /* 0022 */ int sentAt;
  /* 0026 */ int expireTime;
  /* 002A */ std::int16_t titleLength;
  /* 002C */ char title[1];
};

struct RodexMailPagePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ unsigned char type;
  /* 0005 */ unsigned char count;
  /* 0006 */ bool isEnd;
  /* 0007 */ RodexMailPageEntry entries[1];
};
#pragma pack(pop)

// OFFSET: 0x00D70BF0
// FUNCTION: fn_22132
void CGameMode::ReceiveRodexMailListRefresh(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RodexMailPagePacket*>(data);
  const RodexMailPageEntry* entry = packet->entries;
  g_rodexMailStore->inboxType = packet->type;
  g_rodexMailStore->isPageComplete = packet->isEnd;

  RodexMailMap* mails;
  if (g_rodexMailStore->inboxType == MAIL_INBOX_NORMAL) {
    mails = &g_rodexMailStore->m_normalMails;
  } else if (g_rodexMailStore->inboxType == MAIL_INBOX_ACCOUNT) {
    mails = &g_rodexMailStore->m_accountMails;
  } else if (g_rodexMailStore->inboxType == MAIL_INBOX_RETURNED) {
    mails = &g_rodexMailStore->m_returnedMails;
  }
  mails->clear();
  for (int i = 0; i < packet->count; ++i) {
    RodexMail mail;
    mail.isRead = entry->isRead;
    mail.type = entry->type;
    const __time32_t now = _time32(nullptr);
    mail.expiresAt = entry->expireTime + now;
    mail.sender.assign(entry->sender, (std::min)(static_cast<std::size_t>(24), std::strlen(entry->sender)));
    mail.title.assign(entry->title, entry->titleLength);
    if (mails->find(entry->mailId) == mails->end()) {
      mails->insert(std::make_pair(entry->mailId, mail));
    }
    entry = reinterpret_cast<const RodexMailPageEntry*>(entry->title + entry->titleLength);
  }

  if (g_windowMgr.rodexInboxWnd) {
    g_windowMgr.rodexInboxWnd->InitializeMailActions();
    g_windowMgr.rodexInboxWnd->SetButtonsDisabled(0);
  }
}

// OFFSET: 0x00D19000
// FUNCTION: fn_21604
void CRenewQuestMgr::SetOngoingQuest(unsigned int id, const RenewQuestOngoingInfo& info) {
  this->m_ongoingQuests[id] = info;
}

namespace {
  enum StarSkillNoticeType : unsigned char {
    STAR_SKILL_PLACE_REGISTERED = 0,
    STAR_SKILL_PLACE_ALREADY_REGISTERED = 1,
    STAR_SKILL_MONSTER_REGISTERED = 10,
    STAR_SKILL_MONSTER_ALREADY_REGISTERED = 11,
    STAR_SKILL_TAEKWON_MISSION = 20,
    STAR_SKILL_TAMING_MISSION = 21,
    STAR_SKILL_COLLECTOR_MISSION = 22,
    STAR_SKILL_FEEL_HATE_RESET = 30,
    STAR_SKILL_TARGET_HP = 40,
  };
}

#pragma pack(push, 1)
struct SpecialBroadcastPacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ char name[24];
  /* 001A */ int value;
  /* 001E */ unsigned char index;
  /* 001F */ unsigned char type;
};
#pragma pack(pop)

// OFFSET: 0x00D44F50
// FUNCTION: fn_21838
void CGameMode::ReceiveSpecialBroadcast(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const SpecialBroadcastPacket*>(data);
  CPlayer* player = this->scene->player;
  UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon();
  if (!balloon) {
    return;
  }

  std::string text;
  switch (packet->type) {
  case STAR_SKILL_PLACE_REGISTERED: {
    const int messageId = packet->index + 837;
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(messageId), g_session.DecodePlayerName(), packet->name));
  } break;
  case STAR_SKILL_PLACE_ALREADY_REGISTERED: {
    const int messageId = packet->index + 840;
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(messageId), g_session.DecodePlayerName(), packet->name));
  }
    player->LaunchEffect(EF_HATED, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\T_피링.wav", 0.0f, -250.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case STAR_SKILL_MONSTER_REGISTERED: {
    const int messageId = packet->index + 843;
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(messageId), g_session.DecodePlayerName(), g_session.GetJobName(packet->value, -1)));
  } break;
  case STAR_SKILL_MONSTER_ALREADY_REGISTERED: {
    const int messageId = packet->index + 846;
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(messageId), g_session.DecodePlayerName(), g_session.GetJobName(packet->value, -1)));
  }
    player->LaunchEffect(EF_HATED, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\T_피링.wav", 0.0f, -250.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case STAR_SKILL_TAEKWON_MISSION:
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_TAEKWON_MISSION), packet->name, packet->index));
    player->LaunchEffect(EF_HATED, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case STAR_SKILL_TAMING_MISSION:
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_GANGSI_MISSION), packet->name));
    player->LaunchEffect(EF_HATED, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case STAR_SKILL_COLLECTOR_MISSION: {
    ITEM_INFO item;
    item.SetItemId(packet->value);
    char itemName[256];
    int capacity = sizeof(itemName);
    item.GetIdDisplayName(itemName, capacity, 0);
    text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_COLLECTOR_MISSION), itemName));
    player->LaunchEffect(EF_HATED, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  }
  case STAR_SKILL_FEEL_HATE_RESET:
    text = LookupMessage(MSI_STAR_ANGEL);
    player->LaunchEffect(EF_ELECTRIC, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case STAR_SKILL_TARGET_HP:
    text = std::format("Target HP : {}", packet->value);
    break;
  }

  BroadcastBalloonMessage message;
  message.fontHeight = 14;
  std::uint32_t color = 0xFFC8C8;
  message.lines.emplace_back(text, color);
  balloon->AddMessage(0, message);
}

#pragma pack(push, 1)
struct PACKET_ZC_STATE_CHANGE3 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::int16_t bodyState;
  /* 0008 */ std::int16_t healthState;
  /* 000A */ int effectState;
  /* 000E */ unsigned char isPkModeOn;
};

struct PACKET_ZC_STATE_CHANGE {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::int16_t bodyState;
  /* 0008 */ std::int16_t healthState;
  /* 000A */ std::int16_t effectState;
  /* 000C */ unsigned char isPkModeOn;
};
#pragma pack(pop)

// OFFSET: 0x00D45560
// FUNCTION: fn_51028
void CGameMode::ReceiveActorStateChange3(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_STATE_CHANGE3*>(data);
  int state[4];
  state[0] = packet->bodyState;
  state[1] = packet->effectState;
  state[2] = packet->healthState;
  state[3] = packet->isPkModeOn;
  CRenderObject *actor;
  if (packet->aid == g_session.m_aid) {
    actor = this->scene->player;
    this->ApplyStatusIcons(state[0], state[2]);
    g_session.m_bodyState = state[0];
    g_session.m_effectState = state[2];
    g_session.m_jobFlags = state[1];
    if (g_windowMgr.equipWnd) {
      g_windowMgr.equipWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    }
    if (g_session.cartType <= 0) {
      g_session.ClearMerchantShopItems();
      g_windowMgr.CloseWindow(WID_MERCHANTITEMWND);
    }
  } else {
    actor = this->scene->GetGameActorByAID(packet->aid);
  }
  if (actor) {
    const int stateAddress = reinterpret_cast<int>(state);
    actor->SendMsg(nullptr, AM_ATTR_STATE_CHANGE, stateAddress, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D45660
// FUNCTION: fn_51029
void CGameMode::ReceiveActorStateChange(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_STATE_CHANGE*>(data);
  int state[4];
  state[0] = packet->bodyState;
  state[1] = packet->effectState;
  state[2] = packet->healthState;
  state[3] = packet->isPkModeOn;
  const std::uint32_t aid = packet->aid;
  CRenderObject *actor;
  if (aid == g_session.m_aid) {
    actor = this->scene->player;
    g_session.m_bodyState = state[0];
    g_session.m_effectState = state[2];
    g_session.m_jobFlags = state[1];
    if (g_windowMgr.equipWnd) {
      g_windowMgr.equipWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    }
    if (g_session.cartType <= 0) {
      g_session.ClearMerchantShopItems();
      g_windowMgr.CloseWindow(WID_MERCHANTITEMWND);
    }
  } else {
    actor = this->scene->GetGameActorByAID(aid);
  }
  if (actor) {
    const int stateAddress = reinterpret_cast<int>(state);
    actor->SendMsg(nullptr, AM_ATTR_STATE_CHANGE, stateAddress, 0, 0, 0, 0, 0);
  }
}

#pragma pack(push, 1)
struct QuestHuntUpdateEntry {
  /* 0000 */ unsigned int questId;
  /* 0004 */ __int64 huntId;
  /* 000C */ short maxCount;
  /* 000E */ short count;
};

struct QuestHuntUpdatePacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::int16_t count;
  /* 0006 */ QuestHuntUpdateEntry entries[1];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct QuestHuntUpdateEntry2 {
  /* 0000 */ unsigned int questId;
  /* 0004 */ unsigned int huntId;
  /* 0008 */ short maxCount;
  /* 000A */ short count;
};

struct QuestHuntUpdatePacket2 {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::int16_t count;
  /* 0006 */ QuestHuntUpdateEntry2 entries[1];
};
#pragma pack(pop)

// OFFSET: 0x00D47760
// FUNCTION: fn_21851
void CGameMode::ReceiveQuestHuntUpdate(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const QuestHuntUpdatePacket*>(data);
  const int count = (packet->length - offsetof(QuestHuntUpdatePacket, entries)) / sizeof(QuestHuntUpdateEntry);
  std::vector<std::string> notices;
  for (int i = 0; i < count; ++i) {
    const QuestHuntUpdateEntry& entry = packet->entries[i];
    CRenewQuestMgr* manager = g_renewQuestMgr;
    const RenewQuestOngoingInfo& quest = manager->GetOngoingQuest(entry.questId);
    if (quest.m_title.empty()) {
      continue;
    }

    RenewQuestOngoingInfo info = quest;
    for (int index = 0; index < 3; ++index) {
      if (entry.huntId != info.m_huntId[index]) {
        continue;
      }

      info.m_huntKillCount[index] = entry.count;
      info.m_huntMaxCount[index] = entry.maxCount;
      notices.push_back(this->HuntTargetText(info, index));
      std::string name;
      if (info.m_huntMobId[index] == QUEST_HUNT_CONDITIONAL_MONSTER) {
        const int maxLevel = info.m_huntMaxLevel[index];
        const int minLevel = info.m_huntMinLevel[index];
        CRenewQuestMgr* manager = g_renewQuestMgr;
        name = static_cast<const std::string&>(manager->GetMonsterConditionText(info.m_huntConditionFlags[index], minLevel, maxLevel));
      } else {
        name.assign(info.m_huntName[index]);
      }
      name = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_CLEAR_QUEST_MONSTER), info.m_title.c_str(), name.c_str(), info.m_huntKillCount[index], entry.maxCount));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(name.c_str()), 0xFFFF, CHAT_MESSAGE_QUEST_INFO, 0, 0);
      g_renewQuestMgr->SetOngoingQuest(entry.questId, info);
      break;
    }
  }

  if (!notices.empty()) {
    this->ShowNoticeBalloon(&notices);
  }
  if (g_windowMgr.questDisplayWnd != nullptr) {
    g_windowMgr.questDisplayWnd->Invalidate();
  }
  g_renewQuestMgr->UpdateOngoingQuestInfo();
}

// OFFSET: 0x00D47C20
// FUNCTION: fn_21852
void CGameMode::ReceiveQuestHuntUpdate2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const QuestHuntUpdatePacket2*>(data);
  const int count = (packet->length - offsetof(QuestHuntUpdatePacket2, entries)) / sizeof(QuestHuntUpdateEntry2);
  std::vector<std::string> notices;
  for (int i = 0; i < count; ++i) {
    const QuestHuntUpdateEntry2& entry = packet->entries[i];
    CRenewQuestMgr* manager = g_renewQuestMgr;
    const RenewQuestOngoingInfo& quest = manager->GetOngoingQuest(entry.questId);
    if (quest.m_title.empty()) {
      continue;
    }

    RenewQuestOngoingInfo info = quest;
    for (int index = 0; index < 3; ++index) {
      if (entry.huntId != info.m_huntId[index]) {
        continue;
      }

      info.m_huntKillCount[index] = entry.count;
      info.m_huntMaxCount[index] = entry.maxCount;
      notices.push_back(this->HuntTargetText(info, index));
      std::string name;
      if (info.m_huntMobId[index] == QUEST_HUNT_CONDITIONAL_MONSTER) {
        const int maxLevel = info.m_huntMaxLevel[index];
        const int minLevel = info.m_huntMinLevel[index];
        CRenewQuestMgr* manager = g_renewQuestMgr;
        name = static_cast<const std::string&>(manager->GetMonsterConditionText(info.m_huntConditionFlags[index], minLevel, maxLevel));
      } else {
        name.assign(info.m_huntName[index]);
      }
      name = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_CLEAR_QUEST_MONSTER), info.m_title.c_str(), name.c_str(), info.m_huntKillCount[index], entry.maxCount));
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(name.c_str()), 0xFFFF, CHAT_MESSAGE_QUEST_INFO, 0, 0);
      g_renewQuestMgr->SetOngoingQuest(entry.questId, info);
      break;
    }
  }

  if (!notices.empty()) {
    this->ShowNoticeBalloon(&notices);
  }
  if (g_windowMgr.questDisplayWnd != nullptr) {
    g_windowMgr.questDisplayWnd->Invalidate();
  }
  g_renewQuestMgr->UpdateOngoingQuestInfo();
}

#pragma pack(push, 1)
struct PACKET_ZC_USE_ITEM_ACK2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ int itemId;
  /* 0008 */ std::uint32_t aid;
  /* 000C */ std::int16_t amount;
  /* 000E */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D480E0
// FUNCTION: fn_51128
void CGameMode::ReceiveUseItemAck2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_USE_ITEM_ACK2*>(data);
  if (packet->aid == g_session.m_aid) {
    this->waitingUseItemAck = 0;
    if (packet->result) {
      ITEM_INFO item = g_session.LookupClientItemByIdentity(packet->index);
      if (item.itemIndex > 0) {
        g_session.RemoveInventoryItem(packet->index,
                                 item.quantity - packet->amount);
        if (atoi(item.itemId.c_str()) == ITEMID_YGGDRASILBERRY) {
          this->yggdrasilUsePending = 0;
        }
      }
    } else if (packet->itemId == ITEMID_CHANGE_GENDER_CARD) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_USE_ITEM_FAILED)), 0xFF, 0, 0, 0);
    }
  }
  if (packet->result) {
    this->PlayItemUseEffect(packet->itemId,
                            packet->aid);
  }
}

#pragma pack(push, 1)
struct ItemUseAckPacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::int16_t amount;
  /* 0006 */ unsigned char result;
};

struct ValuePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int value;
};
#pragma pack(pop)

// OFFSET: 0x00D48230
// FUNCTION: fn_50903
void CGameMode::ReceiveUseItemAck(const unsigned char* data) {
  const ItemUseAckPacket *packet = reinterpret_cast<const ItemUseAckPacket *>(data);
  if (packet->result) {
    ITEM_INFO item = g_session.LookupClientItemByIdentity(packet->index);
    if (item.itemIndex > 0) {
      g_session.RemoveInventoryItem(packet->index, item.quantity - packet->amount);
      if (item.IsAboveItemId600()) {
        this->scene->player->SendMsg(nullptr, AM_USEITEM_EFFECT, 0, 0, 0, 0, 0, 0);
      }
    }
  }
  this->waitingUseItemAck = 0;
}

// OFFSET: 0x00D48340
// FUNCTION: fn_50897
void CGameMode::ReceiveUserCount(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ValuePacket*>(data);
  char text[128];
  if (g_serviceType == ServiceChina && !IsAdminAccount(g_session.m_aid)) {
    strcpy(text, GetUserCountText(static_cast<std::uint16_t>(packet->value)));
  } else {
    sprintf(text, LookupMessage(MSI_NUMPEOPLE), packet->value);
  }
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, 0, 0, 0);
}

// OFFSET: 0x00D48400
// FUNCTION: fn_50855
void CGameMode::ReceiveWaitDialog2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ValuePacket*>(data);
  this->isOnQuest = 1;
  this->lastNaid = packet->value;
  g_windowMgr.EnsureWindow(WID_SAYDIALOGWND_OVERLAY)->SendMsg(nullptr, UM_ENABLENEXTBUTTON, 0, 0, 0, 0);
}

// OFFSET: 0x00D48450
// FUNCTION: fn_50854
void CGameMode::ReceiveWaitDialog(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ValuePacket*>(data);
  this->isOnQuest = 1;
  this->lastNaid = packet->value;
  g_windowMgr.EnsureWindow(WID_SAYDIALOGWND)->SendMsg(nullptr, UM_ENABLENEXTBUTTON, 0, 0, 0, 0);
}

#pragma pack(push, 1)
struct PACKET_ZC_WARPLIST {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t skillId;
  /* 0004 */ char mapNames[64];
};
#pragma pack(pop)

// OFFSET: 0x00D48490
// FUNCTION: fn_51031
void CGameMode::ReceiveWarpList(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_WARPLIST*>(data);
  g_windowMgr.CloseWindow(WID_CHOOSEWARPWND);
  UIWindow *window = g_windowMgr.EnsureWindow(WID_CHOOSEWARPWND);
  window->SendMsg(nullptr, UM_SETSKID, packet->skillId, 0, 0, 0);
  for (unsigned int i = 0; i < 4; ++i) {
    const char *name = &packet->mapNames[i * 16];
    if (strlen(name)) {
      window->SendMsg(nullptr, UM_SETCHOOSE, reinterpret_cast<std::intptr_t>(name), 0, 0, 0);
    }
  }
  window->SendMsg(nullptr, UM_SETCHOOSE, reinterpret_cast<std::intptr_t>("cancel"), 0, 0, 0);
}

// OFFSET: 0x00D6A0D0
// FUNCTION: fn_22058
void CGameMode::ReceiveRodexMailListAppend(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RodexMailPagePacket*>(data);
  const RodexMailPageEntry* entry = packet->entries;
  g_rodexMailStore->inboxType = packet->type;
  g_rodexMailStore->isPageComplete = packet->isEnd;

  if (packet->count != 0) {
    for (int i = 1; i < packet->count + 1; ++i) {
      RodexMail mail;
      mail.isRead = entry->isRead;
      mail.type = entry->type;
      const __time32_t now = _time32(nullptr);
      mail.expiresAt = entry->expireTime + now;
      mail.sender.assign(entry->sender, (std::min)(static_cast<std::size_t>(24), std::strlen(entry->sender)));
      if (packet->type == MAIL_INBOX_NORMAL && !(mail.type & MAIL_TYPE_NPC) && !g_session.HasCharacterName(mail.sender)) {
        mail.isKnownSender = g_session.IsKnownName(mail.sender);
      } else {
        mail.isKnownSender = 1;
      }
      const char* title = entry->title;
      mail.title.insert(mail.title.end(), title, title + entry->titleLength);
      switch (packet->type) {
      case MAIL_INBOX_NORMAL:
        if (g_rodexMailStore->m_normalMails.find(entry->mailId) == g_rodexMailStore->m_normalMails.end()) {
          g_rodexMailStore->m_normalMails.insert(std::make_pair(entry->mailId, mail));
        }
        break;
      case MAIL_INBOX_ACCOUNT:
        if (g_rodexMailStore->m_accountMails.find(entry->mailId) == g_rodexMailStore->m_accountMails.end()) {
          g_rodexMailStore->m_accountMails.insert(std::make_pair(entry->mailId, mail));
        }
        break;
      case MAIL_INBOX_RETURNED:
        if (g_rodexMailStore->m_returnedMails.find(entry->mailId) == g_rodexMailStore->m_returnedMails.end()) {
          g_rodexMailStore->m_returnedMails.insert(std::make_pair(entry->mailId, mail));
        }
        break;
      }
      entry = reinterpret_cast<const RodexMailPageEntry*>(entry->title + entry->titleLength);
    }
  }

  if (g_windowMgr.rodexInboxWnd) {
    g_windowMgr.rodexInboxWnd->RefreshMailLists();
    g_windowMgr.rodexInboxWnd->SetButtonsDisabled(0);
    g_windowMgr.rodexInboxWnd->ClearChecks();
  }
}

#include "Contents/Skills/ClientSkills.h"

#pragma pack(push, 1)
struct StatusChangeNoticePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t type;
  /* 0004 */ std::uint32_t aid;
  /* 0008 */ unsigned char state;
};
#pragma pack(pop)

// OFFSET: 0x00D71AB0
// FUNCTION: fn_22140
void CGameMode::ReceiveStatusChangeNotice(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const StatusChangeNoticePacket*>(data);
  if (packet->aid != g_session.m_aid) {
    if (CRenderObject* actor = this->scene->GetGameActorByAID(packet->aid)) {
      actor->SendMsg(nullptr, AM_STATUS_CHANGE, packet->type, packet->state, 0, 0, 0, 0);
    }
  }

  MessengerMember member = g_session.PartyByAccount(packet->aid);
  if (packet->aid != g_session.m_aid && (!member.valid || member.offline)) {
    return;
  }

  char name[256];
  std::sprintf(name, "");
  if (packet->aid != g_session.m_aid) {
    std::sprintf(name, LookupMessage(MSI_CHARACTER_NAME), member.name.c_str());
  }

  char message[256];
  std::memset(message, 0, sizeof(message));
  std::uint32_t color;
  bool colorSet = false;
  if (packet->state != 0) {
    if (packet->aid == g_session.m_aid) {
      ActiveSkillEffect effect;
      effect.id = packet->type;
      effect.expiration = 999999;
      if (!this->IsExcludedSkillEffectId(packet->type)) {
        for (std::vector<ActiveSkillEffect>::iterator it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end();) {
          if (it->id == packet->type) {
            g_activeSkillEffects.erase(it);
            it = g_activeSkillEffects.begin();
          } else {
            ++it;
          }
        }
      }
      g_activeSkillEffects.push_back(effect);
    }

    switch (packet->type) {
    case EFST_TWOHANDQUICKEN:
    case EFST_ATTHASTE_POTION1:
    case EFST_ATTHASTE_POTION2:
    case EFST_ATTHASTE_POTION3:
    case EFST_ATTHASTE_INFINITY:
    case EFST_SPEARQUICKEN:
    case EFST_ONEHANDQUICKEN:
      std::sprintf(message, LookupMessage(MSI_INCATTACKSPEED));
      break;
    case EFST_SV_ROOTTWIST:
    case EFST_BITESCAR:
    case EFST_TUNAPARTY:
    case EFST_SPRITEMABLE:
    case EFST_SOULATTACK:
      break;
    case EFST_IMPOSITIO:
      std::sprintf(message, LookupMessage(MSI_INC_ATTACKDAMAGE_ABILITYPOWER));
      break;
    case EFST_SUFFRAGIUM:
      std::sprintf(message, LookupMessage(MSI_FASTPREDELAY));
      break;
    case EFST_ENCHANTPOISON:
      std::sprintf(message, LookupMessage(MSI_WEAPONPROPERTYPOISON));
      break;
    case EFST_ASPERSIO:
    case EFST_WEAPONPROPERTY:
      std::sprintf(message, LookupMessage(MSI_WEAPONPROPERTYSAINT));
      break;
    case EFST_BENEDICTIO:
      std::sprintf(message, LookupMessage(MSI_ARMORPROPERTYSAINT));
      break;
    case EFST_KYRIE:
      std::sprintf(message, LookupMessage(MSI_BARRIOR));
      break;
    case EFST_WEAPONPERFECT:
      std::sprintf(message, LookupMessage(MSI_PERFECTDAMAGE));
      break;
    case EFST_OVERTHRUST:
    case EFST_OVERTHRUSTMAX:
      std::sprintf(message, LookupMessage(MSI_INCWEAPONATTACK));
      break;
    case EFST_MAXIMIZE:
      std::sprintf(message, LookupMessage(MSI_MAXIMIZE));
      break;
    case EFST_INC_AGI:
    case EFST_MOVHASTE_POTION:
    case EFST_MOVHASTE_INFINITY:
      std::sprintf(message, LookupMessage(MSI_SPEEDUP));
      break;
    case EFST_DEC_AGI:
      std::sprintf(message, LookupMessage(MSI_SPEEDDOWN));
      break;
    case EFST_POISONREACT:
      std::sprintf(message, LookupMessage(MSI_ENST_POISONREACT));
      break;
    case EFST_QUAGMIRE:
      std::sprintf(message, LookupMessage(MSI_ENST_QUAGMIRE));
      break;
    case EFST_ANGELUS:
      std::sprintf(message, LookupMessage(MSI_ENST_ANGELUS2));
      break;
    case EFST_BLESSING:
      std::sprintf(message, LookupMessage(MSI_ENST_BLESSING2));
      break;
    case EFST_SLOWPOISON:
      std::sprintf(message, LookupMessage(MSI_ENST_SLOWPOISON));
      break;
    case EFST_MAGNIFICAT:
      std::sprintf(message, LookupMessage(MSI_ENST_MAGNIFICAT));
      break;
    case EFST_GLORIA:
      std::sprintf(message, LookupMessage(MSI_ENST_GLORIA));
      break;
    case EFST_LEXAETERNA:
      std::sprintf(message, LookupMessage(MSI_ENST_LEXAETERNA));
      break;
    case EFST_ADRENALINE:
    case EFST_ADRENALINE2:
      std::sprintf(message, LookupMessage(MSI_ENST_ADRENALINE));
      break;
    case EFST_TRICKDEAD:
      std::sprintf(message, "");
      if (packet->aid == g_session.m_aid) {
        this->scene->player->SetAction(SPRITE_ACTION_DEAD, 4, MT_ONETIME);
        this->scene->player->render.isMotionFreezed = true;
      }
      break;
    case EFST_SHOUT:
      std::sprintf(message, LookupMessage(MSI_ENST_SHOUT2));
      break;
    case EFST_ENERGYCOAT:
      std::sprintf(message, LookupMessage(MSI_ENST_ENERGYCOAT));
      break;
    case EFST_BROKENARMOR:
      std::sprintf(message, LookupMessage(MSI_ENST_BROKENAMOR));
      break;
    case EFST_BROKENWEAPON:
      std::sprintf(message, LookupMessage(MSI_ENST_BROKENWEAPON));
      break;
    case EFST_CHASEWALK2:
      if (packet->aid == g_session.m_aid) {
        g_soundMgr->PlayWave("lava_golem_move.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      }
      std::sprintf(message, "");
      break;
    case EFST_PROVOKE:
    case EFST_ENDURE:
    case EFST_CONCENTRATION:
    case EFST_HIDING:
    case EFST_CLOAKING:
    case EFST_CRUCIS:
    case EFST_RIDING:
    case EFST_FALCON:
    case EFST_ILLUSION:
    case EFST_PROTECTWEAPON:
    case EFST_PROTECTSHIELD:
    case EFST_PROTECTARMOR:
    case EFST_PROTECTHELM:
    case EFST_PROVIDENCE:
    case EFST_EXPLOSIONSPIRITS:
    case EFST_STEELBODY:
    case EFST_STOP:
    case EFST_PROPERTYUNDEAD:
    case EFST_POWERUP:
    case EFST_AURABLADE:
    case EFST_PARRYING:
    case EFST_LKCONCENTRATION:
    case EFST_BERSERK:
    case EFST_ASSUMPTIO:
    case EFST_GROUNDMAGIC:
    case EFST_MAGICPOWER:
    case EFST_EDP:
    case EFST_TRUESIGHT:
    case EFST_WINDWALK:
    case EFST_MELTDOWN:
    case EFST_CARTBOOST:
    case EFST_SWORDREJECT:
    case EFST_MARIONETTE_MASTER:
    case EFST_MARIONETTE:
    case EFST_MOON:
    case EFST_BLOODING:
    case EFST_JOINTBEAT:
    case EFST_PROTECTEXP:
    case EFST_AUTOBERSERK:
    case EFST_RUN:
    case EFST_TING:
    case EFST_STORMKICK_ON:
    case EFST_DOWNKICK_ON:
    case EFST_TURNKICK_ON:
    case EFST_COUNTER_ON:
    case EFST_DODGE_ON:
    case EFST_STRUP:
    case EFST_SOULLINK:
    case EFST_DEVIL1:
    case EFST_KAITE:
    case EFST_KAIZEL:
    case EFST_KAAHI:
    case EFST_KAUPE:
    case EFST_SMA_READY:
    case EFST_SKE:
    case EFST_SG_SUN_WARM:
    case EFST_SG_MOON_WARM:
    case EFST_SG_STAR_WARM:
    case EFST_SUN_COMFORT:
    case EFST_MOON_COMFORT:
    case EFST_STAR_COMFORT:
    case EFST_PRESERVE:
    case EFST_CLAIRVOYANCE:
    case EFST_DOUBLECASTING:
    case EFST_TAROTCARD:
    case EFST_CR_SHRINK:
    case EFST_WZ_SIGHTBLASTER:
    case EFST_DC_WINKCHARM:
    case EFST_RG_CCONFINE_M:
    case EFST_RG_CCONFINE_S:
    case EFST_GS_MADNESSCANCEL:
    case EFST_GS_GATLINGFEVER:
    case EFST_EARTHSCROLL:
    case EFST_NJ_UTSUSEMI:
    case EFST_NJ_BUNSINJYUTSU:
    case EFST_NJ_NEN:
    case EFST_GS_ADJUSTMENT:
    case EFST_GS_ACCURACY:
    case EFST_NJ_SUITON:
    case EFST_PET:
    case EFST_MENTAL:
    case EFST_EXPMEMORY:
    case EFST_PERFORMANCE:
    case EFST_GAIN:
    case EFST_GRIFFON:
    case EFST_DRIFT:
    case EFST_WALLSHIFT:
    case EFST_REINCARNATION:
    case EFST_PATTACK:
    case EFST_PSPEED:
    case EFST_PDEFENSE:
    case EFST_PCRITICAL:
    case EFST_RANKING:
    case EFST_PTRIPLE:
    case EFST_DENERGY:
    case EFST_WAVE1:
    case EFST_WAVE2:
    case EFST_WAVE3:
    case EFST_WAVE4:
    case EFST_DAURA:
    case EFST_DFREEZER:
    case EFST_DPUNISH:
    case EFST_DBARRIER:
    case EFST_DWARNING:
    case EFST_DGAUGE:
    case EFST_DACCEL:
    case EFST_DBLOCK:
    case EFST_CASH_PLUSEXP:
    case EFST_DA_ENERGY:
    case EFST_DA_FIRSTSLOT:
    case EFST_DA_HEADDEF:
    case EFST_DA_SPACE:
    case EFST_DA_TRANSFORM:
    case EFST_DA_ITEMREBUILD:
    case EFST_DA_DARKPOWER:
    case EFST_DA_EARPLUG:
    case EFST_DA_CONTRACT:
    case EFST_DA_BLACK:
    case EFST_DA_MAGICCART:
    case EFST_CRYSTAL:
    case EFST_DA_REBUILD:
    case EFST_DA_EDARKNESS:
    case EFST_DA_EGUARDIAN:
    case EFST_DA_TIMEOUT:
    case EFST_SLOWCAST:
    case EFST_CRITICALWOUND:
    case EFST_MOVHASTE_HORSE:
    case EFST_PROTECT_DEF:
    case EFST_PROTECT_MDEF:
    case EFST_HEALPLUS:
    case EFST_S_LIFEPOTION:
    case EFST_L_LIFEPOTION:
    case EFST_CRITICALPERCENT:
    case EFST_PLUSAVOIDVALUE:
    case EFST_TARGET_ASPD:
    case EFST_ATKER_BLOOD:
    case EFST_TARGET_BLOOD:
    case EFST_ARMOR_PROPERTY:
    case EFST_PARTYFLEE:
    case EFST_ANGEL_PROTECT:
    case EFST_ENCHANTBLADE:
    case EFST_REFRESH:
    case EFST_GIANTGROWTH:
    case EFST_STONEHARDSKIN:
    case EFST_VITALITYACTIVATION:
    case EFST_FIGHTINGSPIRIT:
    case EFST_ABUNDANCE:
    case EFST_VENOMIMPRESS:
    case EFST_ORATIO:
    case EFST_CLOAKINGEXCEED:
    case EFST_HALLUCINATIONWALK:
    case EFST_RENOVATIO:
    case EFST_WEAPONBLOCKING:
    case EFST_ROLLINGCUTTER:
    case EFST_POISONINGWEAPON:
    case EFST_TOXIN:
    case EFST_PARALYSE:
    case EFST_VENOMBLEED:
    case EFST_MAGICMUSHROOM:
    case EFST_DEATHHURT:
    case EFST_PYREXIA:
    case EFST_OBLIVIONCURSE:
    case EFST_LEECHESEND:
    case EFST_DUPLELIGHT:
    case EFST_FROSTMISTY:
    case EFST_FEARBREEZE:
    case EFST_ELECTRICSHOCKER:
    case EFST_MARSHOFABYSS:
    case EFST_RECOGNIZEDSPELL:
    case EFST_WUGRIDER:
    case EFST_CAMOUFLAGE:
    case EFST_ACCELERATION:
    case EFST_HOVERING:
    case EFST_SUMMON1:
    case EFST_SUMMON2:
    case EFST_SUMMON3:
    case EFST_SUMMON4:
    case EFST_SUMMON5:
    case EFST_OVERHEAT:
    case EFST_SHAPESHIFT:
    case EFST_INFRAREDSCAN:
    case EFST_NEUTRALBARRIER:
    case EFST_STEALTHFIELD:
    case EFST_MANU_ATK:
    case EFST_MANU_DEF:
    case EFST_SPL_ATK:
    case EFST_SPL_DEF:
    case EFST_REPRODUCE:
    case EFST_MANU_MATK:
    case EFST_SPL_MATK:
    case EFST_STR_SCROLL:
    case EFST_INT_SCROLL:
    case EFST_LG_REFLECTDAMAGE:
    case EFST_AUTOSHADOWSPELL:
    case EFST_SHADOWFORM:
    case EFST_SHIELDSPELL_DEF:
    case EFST_SHIELDSPELL_MDEF:
    case EFST_SHIELDSPELL_REF:
    case EFST_BODYPAINT:
    case EFST_ADORAMUS:
    case EFST_PRESTIGE:
    case EFST_INVISIBILITY:
    case EFST_DEADLYINFECT:
    case EFST_BANDING:
    case EFST_INSPIRATION:
    case EFST_ENERVATION:
    case EFST_GROOMY:
    case EFST_RAISINGDRAGON:
    case EFST_IGNORANCE:
    case EFST_LAZINESS:
    case EFST_LIGHTNINGWALK:
    case EFST_ACARAJE:
    case EFST_UNLUCKY:
    case EFST_CURSEDCIRCLE_ATKER:
    case EFST_CURSEDCIRCLE_TARGET:
    case EFST_WEAKNESS:
    case EFST_CRESCENTELBOW:
    case EFST_STRIPACCESSARY:
    case EFST_MANHOLE:
    case EFST_POPECOOKIE:
    case EFST_GENTLETOUCH_ENERGYGAIN:
    case EFST_GENTLETOUCH_CHANGE:
    case EFST_GENTLETOUCH_REVITALIZE:
    case EFST_SWING:
    case EFST_SYMPHONY_LOVE:
    case EFST_NETHERWORLD:
    case EFST_SIREN:
    case EFST_DEEP_SLEEP:
    case EFST_SIRCLEOFNATURE:
    case EFST_COLD:
    case EFST_GLOOMYDAY:
    case EFST_SONG_OF_MANA:
    case EFST_CLOUD_KILL:
    case EFST_DANCE_WITH_WUG:
    case EFST_RUSH_WINDMILL:
    case EFST_ECHOSONG:
    case EFST_HARMONIZE:
    case EFST_STRIKING:
    case EFST_WARMER:
    case EFST_MOONLIT_SERENADE:
    case EFST_SATURDAY_NIGHT_FEVER:
    case EFST_ANALYZE:
    case EFST_LERADS_DEW:
    case EFST_MELODYOFSINK:
    case EFST_BEYOND_OF_WARCRY:
    case EFST_UNLIMITED_HUMMING_VOICE:
    case EFST_GN_CARTBOOST:
    case EFST_THORNS_TRAP:
    case EFST_BLOOD_SUCKER:
    case EFST_AB_SECRAMENT:
    case EFST_ASSUMPTIO2:
    case EFST_STOMACHACHE:
    case EFST_SAVAGE_STEAK:
    case EFST_COCKTAIL_WARG_BLOOD:
    case EFST_MINOR_BBQ:
    case EFST_SIROMA_ICE_TEA:
    case EFST_DROCERA_HERB_STEAMED:
    case EFST_PUTTI_TAILS_NOODLES:
    case EFST_EQUIPED_FLOOR:
    case EFST_PAIN_KILLER:
    case EFST_LIGHT_OF_REGENE:
    case EFST_OVERED_BOOST:
    case EFST_STYLE_CHANGE:
    case EFST_MAGMA_FLOW:
    case EFST_GRANITIC_ARMOR:
    case EFST_PYROCLASTIC:
    case EFST_VOLCANIC_ASH:
    case EFST_MAGIC_CANDY:
    case EFST_EQUIPPED_DIVINE_ARMOR:
    case EFST_EQUIPPED_HOLY_ARMOR:
    case EFST_M_LIFEPOTION:
    case EFST_NPC_HALLUCINATIONWALK:
    case EFST_SOULSHADOW:
    case EFST_SOULFAIRY:
    case EFST_SOULFALCON:
    case EFST_SOULGOLEM:
    case EFST_ASSUMPTIO_BUFF:
      std::sprintf(message, "");
      break;
    case EFST_DA_ILLUSION:
      g_session.guildLeader = packet->aid == g_session.m_aid ? 1 : g_session.guildLeader;
      std::sprintf(message, "");
      break;
    case EFST_FOOD_STR:
    case EFST_FOOD_STR_CASH:
      std::sprintf(message, LookupMessage(MSI_ENST_STR));
      break;
    case EFST_FOOD_AGI:
    case EFST_FOOD_AGI_CASH:
      std::sprintf(message, LookupMessage(MSI_ENST_AGI));
      break;
    case EFST_FOOD_VIT:
    case EFST_FOOD_VIT_CASH:
      std::sprintf(message, LookupMessage(MSI_ENST_VIT));
      break;
    case EFST_FOOD_DEX:
    case EFST_FOOD_DEX_CASH:
      std::sprintf(message, LookupMessage(MSI_ENST_DEX));
      break;
    case EFST_FOOD_INT:
    case EFST_FOOD_INT_CASH:
      std::sprintf(message, LookupMessage(MSI_ENST_INT));
      break;
    case EFST_FOOD_LUK:
    case EFST_FOOD_LUK_CASH:
      std::sprintf(message, LookupMessage(MSI_ENST_LUK));
      break;
    case EFST_FOOD_BASICAVOIDANCE:
      std::sprintf(message, LookupMessage(MSI_ENST_AVOIDANCE));
      break;
    case EFST_FOOD_BASICHIT:
      std::sprintf(message, LookupMessage(MSI_ENST_HIT));
      break;
    case EFST_FOOD_CRITICALSUCCESSVALUE:
      std::sprintf(message, LookupMessage(MSI_ENST_CRITICALSUCCESSVALUE));
      break;
    case EFST_CASH_DEATHPENALTY:
      std::sprintf(message, LookupMessage(MSI_DDEATHPENALTY));
      break;
    case EFST_CASH_RECEIVEITEM:
      std::sprintf(message, LookupMessage(MSI_RECEIVEITEM));
      break;
    case EFST_CASH_BOSS_ALARM:
      if (packet->aid == g_session.m_aid) {
        this->bossAlarmAndCopyNameFlags[0] = 1;
      }
      std::sprintf(message, LookupMessage(MSI_BOSS_ALARM));
      break;
    case EFST_CASH_PLUSONLYJOBEXP:
      std::sprintf(message, LookupMessage(MSI_PLUSONLYJOBEXP));
      break;
    case EFST_SUHIDE:
      if (packet->aid == g_session.m_aid) {
        this->scene->player->SetState(ST_SU_HIDE, 1);
        this->scene->player->render.isMotionFreezed = true;
      }
      break;
    case EFST_SU_STOOP:
      if (packet->aid == g_session.m_aid) {
        this->scene->GetGameActorByAID(packet->aid);
        this->scene->player->SetState(ST_SU_STOOP, 1);
      }
      break;
    case EFST_ALL_STAT_DOWN:
      color = 0xFF;
      colorSet = true;
      std::sprintf(message, LookupMessage(MSI_NPC_ALL_STAT_DOWN));
      break;
    default:
      this->RefreshStatusStateEffect(packet->aid);
      return;
    }
    if (!colorSet) {
      color = 0xFFFF00;
    }
  } else {
    if (packet->aid == g_session.m_aid) {
      for (std::vector<ActiveSkillEffect>::iterator it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end();) {
        if (it->id == packet->type) {
          g_activeSkillEffects.erase(it);
          it = g_activeSkillEffects.begin();
        } else {
          ++it;
        }
      }
    }

    switch (packet->type) {
    case EFST_TWOHANDQUICKEN:
    case EFST_ATTHASTE_POTION1:
    case EFST_ATTHASTE_POTION2:
    case EFST_ATTHASTE_POTION3:
    case EFST_SPEARQUICKEN:
    case EFST_ONEHANDQUICKEN:
      std::sprintf(message, LookupMessage(MSI_DECATTACKSPEED));
      break;
    case EFST_IMPOSITIO:
      std::sprintf(message, LookupMessage(MSI_DEC_ATTACKDAMAGE_ABILITYPOWER));
      break;
    case EFST_SUFFRAGIUM:
      std::sprintf(message, LookupMessage(MSI_NORMALPREDELAY));
      break;
    case EFST_WEAPONPROPERTY:
      if (packet->aid == g_session.m_aid) {
        for (std::vector<ActiveSkillEffect>::iterator it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end();) {
          if (it->id - 897U <= 9) {
            g_activeSkillEffects.erase(it);
            it = g_activeSkillEffects.begin();
          } else {
            ++it;
          }
        }
      }
      std::sprintf(message, LookupMessage(MSI_WEAPONPROPERTYORIGINAL));
      break;
    case EFST_ENCHANTPOISON:
    case EFST_ASPERSIO:
      std::sprintf(message, LookupMessage(MSI_WEAPONPROPERTYORIGINAL));
      break;
    case EFST_BENEDICTIO:
      std::sprintf(message, LookupMessage(MSI_ARMORPROPERTYORIGINAL));
      break;
    case EFST_KYRIE:
      std::sprintf(message, LookupMessage(MSI_DISAPPEARBARRIOR));
      break;
    case EFST_WEAPONPERFECT:
      std::sprintf(message, LookupMessage(MSI_DISAPPEARPERFECTDAMAGE));
      break;
    case EFST_OVERTHRUST:
    case EFST_OVERTHRUSTMAX:
      std::sprintf(message, LookupMessage(MSI_DECWEAPONATTACK));
      break;
    case EFST_MAXIMIZE:
      std::sprintf(message, LookupMessage(MSI_DISAPPEARMAXIMIZE));
      break;
    case EFST_DEC_AGI:
      std::sprintf(message, LookupMessage(MSI_SPEEDUP));
      break;
    case EFST_POISONREACT:
      std::sprintf(message, LookupMessage(MSI_DSST_POISONREACT));
      break;
    case EFST_QUAGMIRE:
      std::sprintf(message, LookupMessage(MSI_DSST_QUAGMIRE));
      break;
    case EFST_ANGELUS:
      std::sprintf(message, LookupMessage(MSI_DSST_ANGELUS));
      break;
    case EFST_BLESSING:
      std::sprintf(message, LookupMessage(MSI_DSST_BLESSING));
      break;
    case EFST_SLOWPOISON:
      std::sprintf(message, LookupMessage(MSI_DSST_SLOWPOISON));
      break;
    case EFST_MAGNIFICAT:
      std::sprintf(message, LookupMessage(MSI_DSST_MAGNIFICAT));
      break;
    case EFST_GLORIA:
      std::sprintf(message, LookupMessage(MSI_DSST_GLORIA));
      break;
    case EFST_LEXAETERNA:
      std::sprintf(message, LookupMessage(MSI_DSST_LEXAETERNA));
      break;
    case EFST_ADRENALINE:
    case EFST_ADRENALINE2:
      std::sprintf(message, LookupMessage(MSI_DSST_ADRENALINE));
      break;
    case EFST_TRICKDEAD:
      std::sprintf(message, "");
      if (packet->aid == g_session.m_aid) {
        this->scene->player->SetState(ST_STAND, 1);
        this->scene->player->render.isMotionFreezed = false;
      }
      break;
    case EFST_WHISTLE:
    case EFST_ASSASSINCROSS:
    case EFST_POEMBRAGI:
    case EFST_APPLEIDUN:
    case EFST_HUMMING:
    case EFST_DONTFORGETME:
    case EFST_FORTUNEKISS:
    case EFST_SERVICEFORYOU:
    case EFST_RICHMANKIM:
    case EFST_ETERNALCHAOS:
    case EFST_DRUMBATTLEFIELD:
    case EFST_RINGNIBELUNGEN:
    case EFST_ROKISWEIL:
    case EFST_INTOABYSS:
    case EFST_SIEGFRIED:
    case EFST_MONSTER_TRANSFORM:
    case EFST_KO_JYUMONJIKIRI:
    case EFST_MEIKYOUSISUI:
    case EFST_KYOUGAKU:
    case EFST_KYOMU:
    case EFST_KAGEMUSYA:
    case EFST_ZANGETSU:
    case EFST_GENSOU:
    case EFST_AKAITSUKI:
    case EFST_ACTIVE_MONSTER_TRANSFORM:
    case EFST_HAT_EFFECT:
    case EFST_OFFERTORIUM:
    case EFST_TELEKINESIS_INTENSE:
    case EFST_MOONSTAR:
    case EFST_STRANGELIGHTS:
    case EFST_FULL_THROTTLE:
    case EFST_REBOUND:
    case EFST_SUPER_STAR:
    case EFST_ILLUSIONDOPING:
    case EFST_WIDEWEB:
    case EFST_CHILL:
    case EFST_BURNT:
    case EFST_ANTI_M_BLAST:
    case EFST_DECORATION_OF_MUSIC:
    case EFST_FLOWERSMOKE:
    case EFST_FSTONE:
    case EFST_QSCARABA:
    case EFST_LJOSALFAR:
    case EFST_HAPPINESS_STAR:
    case EFST_DRESS_UP:
    case EFST_MAPLE_FALLS:
    case EFST_MARKING_USE_CHANGEMONSTER:
    case EFST_MERMAID_LONGING:
    case EFST_MAGICAL_FEATHER:
    case EFST_TIME_ACCESSORY:
    case EFST_HEAD_EQUIPMENT_EFFECT:
    case EFST_SV_ROOTTWIST:
    case EFST_BITESCAR:
    case EFST_TUNAPARTY:
    case EFST_SPRITEMABLE:
    case EFST_SOULATTACK:
    case EFST_IMMUNE_PROPERTY_NOTHING:
    case EFST_IMMUNE_PROPERTY_WATER:
    case EFST_IMMUNE_PROPERTY_GROUND:
    case EFST_IMMUNE_PROPERTY_FIRE:
    case EFST_IMMUNE_PROPERTY_WIND:
    case EFST_IMMUNE_PROPERTY_POISON:
    case EFST_IMMUNE_PROPERTY_SAINT:
    case EFST_IMMUNE_PROPERTY_DARKNESS:
    case EFST_IMMUNE_PROPERTY_TELEKINESIS:
    case EFST_IMMUNE_PROPERTY_UNDEAD:
    case EFST_LUNARSTANCE:
    case EFST_UNIVERSESTANCE:
    case EFST_SUNSTANCE:
    case EFST_FLASHKICK:
    case EFST_STARSTANCE:
    case EFST_GRAVITYCONTROL:
    case EFST_SOULUNITY:
    case EFST_EARTHSHAKER:
    case EFST_MISTY_FROST:
    case EFST_MAGIC_POISON:
    case EFST_PRISON:
    case EFST_DEADLY_DEFEASANCE:
    case EFST_CLIMAX_CRYIMP:
    case EFST_HOLY_OIL:
    case EFST_E_SLASH_COUNT:
    case EFST_MEDIALE:
    case EFST_HANDICAPSTATE_DEEPBLIND:
    case EFST_HANDICAPSTATE_DEEPSILENCE:
    case EFST_HANDICAPSTATE_LASSITUDE:
    case EFST_HANDICAPSTATE_FROSTBITE:
    case EFST_HANDICAPSTATE_SWOONING:
    case EFST_HANDICAPSTATE_LIGHTNINGSTRIKE:
    case EFST_HANDICAPSTATE_CRYSTALLIZATION:
    case EFST_HANDICAPSTATE_CONFLAGRATION:
    case EFST_HANDICAPSTATE_MISFORTUNE:
    case EFST_HANDICAPSTATE_DEADLYPOISON:
    case EFST_HANDICAPSTATE_DEPRESSION:
    case EFST_HANDICAPSTATE_HOLYFLAME:
    case EFST_FIRST_BRAND:
    case EFST_SECOND_BRAND:
    case EFST_SECOND_JUDGE:
    case EFST_THIRD_EXOR_FLAME:
    case EFST_FIRST_FAITH_POWER:
    case EFST_WINDSIGN:
    case EFST_SOUNDBLEND:
    case EFST_CLOUD_POISON:
    case EFST_SPORE_EXPLOSION_DEBUFF:
    case EFST_CURSE_R_CUBE:
    case EFST_CURSE_B_CUBE:
    case EFST_KILLING_AURA:
    case EFST_BLOCK:
      break;
    case EFST_SHOUT:
      std::sprintf(message, LookupMessage(MSI_DSST_SHOUT));
      break;
    case EFST_ENERGYCOAT:
      std::sprintf(message, LookupMessage(MSI_DSST_ENERGYCOAT));
      break;
    case EFST_ATTHASTE_INFINITY:
      if (packet->aid == g_session.m_aid) {
        for (std::vector<ActiveSkillEffect>::iterator it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end();) {
          if (it->id == packet->type) {
            g_activeSkillEffects.erase(it);
            it = g_activeSkillEffects.begin();
          } else {
            ++it;
          }
        }
      }
      std::sprintf(message, LookupMessage(MSI_SPEEDDOWN));
      break;
    case EFST_MOVHASTE_POTION:
      std::sprintf(message, LookupMessage(MSI_SPEEDDOWN));
      break;
    case EFST_INC_AGI:
    case EFST_MOVHASTE_INFINITY:
      if (packet->aid == g_session.m_aid) {
        for (std::vector<ActiveSkillEffect>::iterator it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end();) {
          if (it->id == packet->type) {
            g_activeSkillEffects.erase(it);
            it = g_activeSkillEffects.begin();
          } else {
            ++it;
          }
        }
      }
      std::sprintf(message, LookupMessage(MSI_SPEEDDOWN));
      break;
    case EFST_ROLLINGCUTTER:
      if (packet->aid == g_session.m_aid) {
        CPlayer* player = this->scene->player;
        for (int i = 0; i < 10; ++i) {
          g_effectMgr->Retire(player->render.accountId, EF_NEW_ROLLINGCUTTER_COUNT_01 + i);
          g_effectMgr->Retire(player->render.accountId, EF_MINEFFECT_ROLLINGCUTTER_01 + i);
        }
      }
      std::sprintf(message, "");
      break;
    case EFST_PROVOKE:
    case EFST_ENDURE:
    case EFST_CONCENTRATION:
    case EFST_HIDING:
    case EFST_CLOAKING:
    case EFST_CRUCIS:
    case EFST_RIDING:
    case EFST_FALCON:
    case EFST_BROKENARMOR:
    case EFST_BROKENWEAPON:
    case EFST_ILLUSION:
    case EFST_PROTECTWEAPON:
    case EFST_PROTECTSHIELD:
    case EFST_PROTECTARMOR:
    case EFST_PROTECTHELM:
    case EFST_EXPLOSIONSPIRITS:
    case EFST_STEELBODY:
    case EFST_STOP:
    case EFST_PROPERTYUNDEAD:
    case EFST_POWERUP:
    case EFST_AURABLADE:
    case EFST_PARRYING:
    case EFST_LKCONCENTRATION:
    case EFST_BERSERK:
    case EFST_ASSUMPTIO:
    case EFST_GROUNDMAGIC:
    case EFST_MAGICPOWER:
    case EFST_EDP:
    case EFST_TRUESIGHT:
    case EFST_WINDWALK:
    case EFST_MELTDOWN:
    case EFST_CARTBOOST:
    case EFST_SWORDREJECT:
    case EFST_MARIONETTE_MASTER:
    case EFST_MARIONETTE:
    case EFST_MOON:
    case EFST_BLOODING:
    case EFST_JOINTBEAT:
    case EFST_PROTECTEXP:
    case EFST_AUTOBERSERK:
    case EFST_RUN:
    case EFST_TING:
    case EFST_STORMKICK_ON:
    case EFST_DOWNKICK_ON:
    case EFST_TURNKICK_ON:
    case EFST_COUNTER_ON:
    case EFST_DODGE_ON:
    case EFST_STRUP:
    case EFST_SOULLINK:
    case EFST_PLUSATTACKPOWER:
    case EFST_PLUSMAGICPOWER:
    case EFST_DEVIL1:
    case EFST_KAITE:
    case EFST_KAIZEL:
    case EFST_KAAHI:
    case EFST_KAUPE:
    case EFST_SMA_READY:
    case EFST_SKE:
    case EFST_SG_SUN_WARM:
    case EFST_SG_MOON_WARM:
    case EFST_SG_STAR_WARM:
    case EFST_SUN_COMFORT:
    case EFST_MOON_COMFORT:
    case EFST_STAR_COMFORT:
    case EFST_PRESERVE:
    case EFST_CHASEWALK2:
    case EFST_CLAIRVOYANCE:
    case EFST_DOUBLECASTING:
    case EFST_TAROTCARD:
    case EFST_CR_SHRINK:
    case EFST_WZ_SIGHTBLASTER:
    case EFST_DC_WINKCHARM:
    case EFST_RG_CCONFINE_M:
    case EFST_RG_CCONFINE_S:
    case EFST_GS_MADNESSCANCEL:
    case EFST_GS_GATLINGFEVER:
    case EFST_EARTHSCROLL:
    case EFST_NJ_UTSUSEMI:
    case EFST_NJ_BUNSINJYUTSU:
    case EFST_NJ_NEN:
    case EFST_GS_ADJUSTMENT:
    case EFST_GS_ACCURACY:
    case EFST_NJ_SUITON:
    case EFST_PET:
    case EFST_MENTAL:
    case EFST_EXPMEMORY:
    case EFST_PERFORMANCE:
    case EFST_GAIN:
    case EFST_GRIFFON:
    case EFST_DRIFT:
    case EFST_WALLSHIFT:
    case EFST_REINCARNATION:
    case EFST_PATTACK:
    case EFST_PSPEED:
    case EFST_PDEFENSE:
    case EFST_PCRITICAL:
    case EFST_RANKING:
    case EFST_PTRIPLE:
    case EFST_DENERGY:
    case EFST_WAVE1:
    case EFST_WAVE2:
    case EFST_WAVE3:
    case EFST_WAVE4:
    case EFST_DAURA:
    case EFST_DFREEZER:
    case EFST_DPUNISH:
    case EFST_DBARRIER:
    case EFST_DWARNING:
    case EFST_DGAUGE:
    case EFST_DACCEL:
    case EFST_DBLOCK:
    case EFST_CASH_PLUSEXP:
    case EFST_CASH_DEATHPENALTY:
    case EFST_CASH_RECEIVEITEM:
    case EFST_DA_ENERGY:
    case EFST_DA_FIRSTSLOT:
    case EFST_DA_HEADDEF:
    case EFST_DA_SPACE:
    case EFST_DA_TRANSFORM:
    case EFST_DA_ITEMREBUILD:
    case EFST_DA_DARKPOWER:
    case EFST_DA_EARPLUG:
    case EFST_DA_CONTRACT:
    case EFST_DA_BLACK:
    case EFST_DA_MAGICCART:
    case EFST_CRYSTAL:
    case EFST_DA_REBUILD:
    case EFST_DA_EDARKNESS:
    case EFST_DA_EGUARDIAN:
    case EFST_DA_TIMEOUT:
    case EFST_SLOWCAST:
    case EFST_CRITICALWOUND:
    case EFST_MOVHASTE_HORSE:
    case EFST_PROTECT_DEF:
    case EFST_PROTECT_MDEF:
    case EFST_HEALPLUS:
    case EFST_S_LIFEPOTION:
    case EFST_L_LIFEPOTION:
    case EFST_CRITICALPERCENT:
    case EFST_PLUSAVOIDVALUE:
    case EFST_ATKER_ASPD:
    case EFST_TARGET_ASPD:
    case EFST_ATKER_MOVESPEED:
    case EFST_ATKER_BLOOD:
    case EFST_TARGET_BLOOD:
    case EFST_ARMOR_PROPERTY:
    case EFST_CASH_PLUSONLYJOBEXP:
    case EFST_PARTYFLEE:
    case EFST_ANGEL_PROTECT:
    case EFST_ENCHANTBLADE:
    case EFST_REFRESH:
    case EFST_GIANTGROWTH:
    case EFST_STONEHARDSKIN:
    case EFST_VITALITYACTIVATION:
    case EFST_FIGHTINGSPIRIT:
    case EFST_ABUNDANCE:
    case EFST_VENOMIMPRESS:
    case EFST_ORATIO:
    case EFST_CLOAKINGEXCEED:
    case EFST_HALLUCINATIONWALK:
    case EFST_RENOVATIO:
    case EFST_WEAPONBLOCKING:
    case EFST_POISONINGWEAPON:
    case EFST_TOXIN:
    case EFST_PARALYSE:
    case EFST_VENOMBLEED:
    case EFST_MAGICMUSHROOM:
    case EFST_DEATHHURT:
    case EFST_PYREXIA:
    case EFST_OBLIVIONCURSE:
    case EFST_LEECHESEND:
    case EFST_DUPLELIGHT:
    case EFST_FROSTMISTY:
    case EFST_FEARBREEZE:
    case EFST_ELECTRICSHOCKER:
    case EFST_MARSHOFABYSS:
    case EFST_RECOGNIZEDSPELL:
    case EFST_WUGRIDER:
    case EFST_CAMOUFLAGE:
    case EFST_ACCELERATION:
    case EFST_HOVERING:
    case EFST_SUMMON1:
    case EFST_SUMMON2:
    case EFST_SUMMON3:
    case EFST_SUMMON4:
    case EFST_SUMMON5:
    case EFST_OVERHEAT:
    case EFST_SHAPESHIFT:
    case EFST_INFRAREDSCAN:
    case EFST_NEUTRALBARRIER:
    case EFST_STEALTHFIELD:
    case EFST_MANU_ATK:
    case EFST_MANU_DEF:
    case EFST_SPL_ATK:
    case EFST_SPL_DEF:
    case EFST_REPRODUCE:
    case EFST_MANU_MATK:
    case EFST_SPL_MATK:
    case EFST_STR_SCROLL:
    case EFST_INT_SCROLL:
    case EFST_LG_REFLECTDAMAGE:
    case EFST_AUTOSHADOWSPELL:
    case EFST_SHADOWFORM:
    case EFST_SHIELDSPELL_DEF:
    case EFST_SHIELDSPELL_MDEF:
    case EFST_SHIELDSPELL_REF:
    case EFST_BODYPAINT:
    case EFST_ADORAMUS:
    case EFST_PRESTIGE:
    case EFST_INVISIBILITY:
    case EFST_DEADLYINFECT:
    case EFST_BANDING:
    case EFST_INSPIRATION:
    case EFST_ENERVATION:
    case EFST_GROOMY:
    case EFST_RAISINGDRAGON:
    case EFST_IGNORANCE:
    case EFST_LAZINESS:
    case EFST_LIGHTNINGWALK:
    case EFST_ACARAJE:
    case EFST_UNLUCKY:
    case EFST_CURSEDCIRCLE_ATKER:
    case EFST_CURSEDCIRCLE_TARGET:
    case EFST_WEAKNESS:
    case EFST_CRESCENTELBOW:
    case EFST_STRIPACCESSARY:
    case EFST_MANHOLE:
    case EFST_POPECOOKIE:
    case EFST_GENTLETOUCH_ENERGYGAIN:
    case EFST_GENTLETOUCH_CHANGE:
    case EFST_GENTLETOUCH_REVITALIZE:
    case EFST_SWING:
    case EFST_SYMPHONY_LOVE:
    case EFST_SIRCLEOFNATURE:
    case EFST_COLD:
    case EFST_GLOOMYDAY:
    case EFST_SONG_OF_MANA:
    case EFST_CLOUD_KILL:
    case EFST_DANCE_WITH_WUG:
    case EFST_RUSH_WINDMILL:
    case EFST_ECHOSONG:
    case EFST_HARMONIZE:
    case EFST_STRIKING:
    case EFST_WARMER:
    case EFST_MOONLIT_SERENADE:
    case EFST_SATURDAY_NIGHT_FEVER:
    case EFST_ANALYZE:
    case EFST_LERADS_DEW:
    case EFST_MELODYOFSINK:
    case EFST_BEYOND_OF_WARCRY:
    case EFST_UNLIMITED_HUMMING_VOICE:
    case EFST_GN_CARTBOOST:
    case EFST_THORNS_TRAP:
    case EFST_BLOOD_SUCKER:
    case EFST_AB_SECRAMENT:
    case EFST_ASSUMPTIO2:
    case EFST_STOMACHACHE:
    case EFST_SAVAGE_STEAK:
    case EFST_COCKTAIL_WARG_BLOOD:
    case EFST_MINOR_BBQ:
    case EFST_SIROMA_ICE_TEA:
    case EFST_DROCERA_HERB_STEAMED:
    case EFST_PUTTI_TAILS_NOODLES:
    case EFST_EQUIPED_FLOOR:
    case EFST_PAIN_KILLER:
    case EFST_LIGHT_OF_REGENE:
    case EFST_OVERED_BOOST:
    case EFST_STYLE_CHANGE:
    case EFST_MAGMA_FLOW:
    case EFST_GRANITIC_ARMOR:
    case EFST_PYROCLASTIC:
    case EFST_VOLCANIC_ASH:
    case EFST_MAGIC_CANDY:
    case EFST_ALL_RIDING:
    case EFST_OVERLAPEXPUP:
    case EFST_REWARD_PLUSONLYJOBEXP:
    case EFST_EQUIPPED_DIVINE_ARMOR:
    case EFST_EQUIPPED_HOLY_ARMOR:
    case EFST_M_LIFEPOTION:
    case EFST_NPC_HALLUCINATIONWALK:
    case EFST_SOULSHADOW:
    case EFST_SOULFAIRY:
    case EFST_SOULFALCON:
    case EFST_SOULGOLEM:
    case EFST_ASSUMPTIO_BUFF:
      std::sprintf(message, "");
      break;
    case EFST_SIREN:
      if (packet->aid == g_session.m_aid) {
        this->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_HEARTASURA, 0, 0, 0, 0, 0);
        std::sprintf(message, "");
      } else {
        std::sprintf(message, "");
      }
      break;
    case EFST_DEEP_SLEEP:
      if (packet->aid == g_session.m_aid) {
        this->scene->player->SendMsg(nullptr, AM_DELETE_SLEEP_EFFECT, 0, 0, 0, 0, 0, 0);
        std::sprintf(message, "");
      } else {
        std::sprintf(message, "");
      }
      break;
    case EFST_NETHERWORLD:
      if (packet->aid == g_session.m_aid) {
        this->scene->player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NPC_STOP, 0, 0, 0, 0, 0);
        std::sprintf(message, "");
      } else {
        std::sprintf(message, "");
      }
      break;
    case EFST_WUGDASH:
      if (packet->aid == g_session.m_aid) {
        CPlayer* player = this->scene->player;
        while (player->HasId(EF_BUNSINJYUTSU2)) {
          player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BUNSINJYUTSU2, 0, 0, 0, 0, 0);
        }
        std::sprintf(message, "");
      } else {
        std::sprintf(message, "");
      }
      break;
    case EFST_DA_ILLUSION:
      g_session.guildLeader = packet->aid == g_session.m_aid ? 0 : g_session.guildLeader;
      std::sprintf(message, "");
      break;
    case EFST_FOOD_STR:
    case EFST_FOOD_STR_CASH:
      std::sprintf(message, LookupMessage(MSI_DSST_STR));
      break;
    case EFST_FOOD_AGI:
    case EFST_FOOD_AGI_CASH:
      std::sprintf(message, LookupMessage(MSI_DSST_AGI));
      break;
    case EFST_FOOD_VIT:
    case EFST_FOOD_VIT_CASH:
      std::sprintf(message, LookupMessage(MSI_DSST_VIT));
      break;
    case EFST_FOOD_DEX:
    case EFST_FOOD_DEX_CASH:
      std::sprintf(message, LookupMessage(MSI_DSST_DEX));
      break;
    case EFST_FOOD_INT:
    case EFST_FOOD_INT_CASH:
      std::sprintf(message, LookupMessage(MSI_DSST_INT));
      break;
    case EFST_FOOD_LUK:
    case EFST_FOOD_LUK_CASH:
      std::sprintf(message, LookupMessage(MSI_DSST_LUK));
      break;
    case EFST_FOOD_BASICAVOIDANCE:
      std::sprintf(message, LookupMessage(MSI_DSST_AVOIDANCE));
      break;
    case EFST_FOOD_BASICHIT:
      std::sprintf(message, LookupMessage(MSI_DSST_HIT));
      break;
    case EFST_FOOD_CRITICALSUCCESSVALUE:
      std::sprintf(message, LookupMessage(MSI_DSST_CRITICALSUCCESSVALUE));
      break;
    case EFST_CASH_BOSS_ALARM:
      if (packet->aid == g_session.m_aid) {
        color = 0xFF;
        colorSet = true;
        this->bossAlarmAndCopyNameFlags[0] = 0;
        break;
      }
      color = 0xFF;
      colorSet = true;
      break;
    case EFST_ON_PUSH_CART:
      if (packet->aid == g_session.m_aid) {
        g_session.SetReplayPacketMode(0);
      }
      break;
    case EFST_HANDICAPSTATE_ICEEXPLO:
      if (packet->aid == g_session.m_aid && this->scene->player) {
        this->scene->player->SendMsg(nullptr, AM_RETURN_COLOR, 0, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_DARKCROW:
      if (packet->aid == g_session.m_aid) {
        CPlayer* player = this->scene->player;
        while (player->HasId(EF_GC_DARKCROW)) {
          player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GC_DARKCROW, 0, 0, 0, 0, 0);
        }
      }
      break;
    case EFST_C_MARKER:
      if (packet->aid == g_session.m_aid) {
        CPlayer* player = this->scene->player;
        while (player->HasId(EF_C_MAKER)) {
          player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_C_MAKER, 0, 0, 0, 0, 0);
        }
      }
      break;
    case EFST_SUHIDE:
      if (packet->aid == g_session.m_aid) {
        this->scene->player->SetState(ST_STAND, 1);
        this->scene->player->render.isMotionFreezed = false;
      }
      break;
    case EFST_SU_STOOP:
      if (packet->aid == g_session.m_aid && !this->scene->player->render.specialMotionLocked) {
        this->scene->player->SetState(ST_STAND, 1);
      }
      break;
    case EFST_ALL_STAT_DOWN:
      color = 0xFFFF00;
      colorSet = true;
      std::sprintf(message, LookupMessage(MSI_NPC_ALL_STAT_DOWN_RESET));
      break;
    case EFST_SOULCURSE:
      if (CEffect* effect = g_effectMgr->Find(packet->aid, EF_QSCARABA_VISUAL)) {
        g_effectMgr->Retire(effect, 1);
      }
      break;
    case EFST_MADOGEAR_TYPE: {
      CGameActor* actor;
      if (packet->aid == g_session.m_aid) {
        actor = this->scene->player;
      } else {
        actor = this->scene->GetGameActorByAID(packet->aid);
        if (!actor) {
          break;
        }
      }
      if (!actor) {
        break;
      }
      actor->SetMadogearType(MADOGEAR_TYPE_NONE);
      if (packet->aid == g_session.m_aid) {
        g_session.madogearType = MADOGEAR_TYPE_NONE;
      }
      actor->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
      break;
    }
    case EFST_RELIEVE_DAMAGE:
      if (CEffect* effect = g_effectMgr->Find(packet->aid, EF_TETRA_VORTEX_CORE_REUSE)) {
        g_effectMgr->Retire(effect, 1);
      }
      break;
    case EFST_LOCKON_LASER: {
      CRenderObject* actor;
      if (packet->aid == g_session.m_aid) {
        actor = this->scene->player;
      } else {
        actor = this->scene->GetGameActorByAID(packet->aid);
        if (!actor) {
          break;
        }
      }
      if (actor) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAGIC_CIRCLE_1, 0, 0, 0, 0, 0);
      }
      break;
    }
    case EFST_HELLS_PLANT_ARMOR: {
      CRenderObject* actor;
      if (packet->aid == g_session.m_aid) {
        actor = this->scene->player;
      } else {
        actor = this->scene->GetGameActorByAID(packet->aid);
        if (!actor) {
          break;
        }
      }
      if (actor) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_POK_MAGIC, 0, 0, 0, 0, 0);
      }
      break;
    }
    case EFST_DRAGONIC_AURA:
      if (CEffect* effect = g_effectMgr->Find(packet->aid, EF_DRAGONIC_AURA_BUFF)) {
        g_effectMgr->Retire(effect, 1);
      }
      if (CEffect* effect = g_effectMgr->Find(packet->aid, EF_DRAGONIC_AURA_BUFF_BOTTOM)) {
        g_effectMgr->Retire(effect, 1);
      }
      break;
    case EFST_ABYSS_SLAYER:
      color = 0xFF;
      colorSet = true;
      StringFormat(message, 256, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_ABC_ABYSS_SLAYER_OFF));
      break;
    case EFST_ULTIMATE_S:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_IG_ULTIMATE_SACRIFICE_OFF));
      break;
    case EFST_POWERFUL_FAITH:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_IQ_POWERFUL_FAITH_OFF));
      break;
    case EFST_FIRM_FAITH:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_IQ_FIRM_FAITH_OFF));
      break;
    case EFST_SINCERE_FAITH:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_IQ_SINCERE_FAITH_OFF));
      break;
    case EFST_BENEDICTUM:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_CD_BENEDICTUM_OFF));
      break;
    case EFST_RELIGIO:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_CD_RELIGIO_OFF));
      break;
    case EFST_COMPETENTIA:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_CD_COMPETENTIA_OFF));
      break;
    case EFST_PRE_ACIES:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_CD_PRESENS_ACIES_OFF));
      break;
    case EFST_A_TELUM:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_CD_ARGUTUS_TELUM_OFF));
      break;
    case EFST_A_VITA:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_CD_ARGUTUS_VITA_OFF));
      break;
    case EFST_CLIMAX:
      if (CEffect* effect = g_effectMgr->Find(packet->aid, EF_CLIMAX)) {
        g_effectMgr->Retire(effect, 1);
      }
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_AG_CLIMAX_OFF));
      break;
    case EFST_POTENT_VENOM:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_SHC_POTENT_VENOM_OFF));
      break;
    case EFST_PROTECTSHADOWEQUIP:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_BO_ADVANCE_PROTECTION_OFF));
      break;
    case EFST_RESEARCHREPORT:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_BO_RESEARCHREPORT_OFF));
      break;
    case EFST_BO_HELL_DUSTY:
      color = 0xFF;
      colorSet = true;
      _snprintf_s(message, 256, LookupMessage(MSI_BO_HELLTREE_OFF));
      break;
    case EFST_D_MACHINE:
      if (CEffect* effect = g_effectMgr->Find(packet->aid, EF_NEW_D_MACHINE)) {
        g_effectMgr->Retire(effect, 1);
        g_effectMgr->Spawn(packet->aid, EF_NEW_D_MACHINE_END, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      color = 0xFF;
      colorSet = true;
      StringFormat(message, 256, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_MT_D_MACHINE_OFF));
      break;
    case EFST_A_MACHINE:
      color = 0xFF;
      colorSet = true;
      StringFormat(message, 256, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_MT_A_MACHINE_OFF));
      break;
    case EFST_MUSICAL_INTERLUDE:
      color = 0xFF;
      colorSet = true;
      StringFormat(message, 256, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_TR_MUSICAL_INTERLUDE_OFF));
      break;
    case EFST_SPELL_ENCHANTING:
      color = 0xFF;
      colorSet = true;
      StringFormat(message, 256, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_EM_SPELL_ENCHANTING_OFF));
      break;
    case EFST_ABYSSFORCEWEAPON:
      color = 0xFF;
      colorSet = true;
      StringFormat(message, 256, static_cast<std::size_t>(-1), "%s", LookupMessage(MSI_ABC_FROM_THE_ABYSS_OFF));
      break;
    default:
      if (CSkillActionMgr::GetInstance()->HasEfstAction(packet->type) == true) {
        const EfstActionMessage action = CSkillActionMgr::GetInstance()->GetEfstEndMessage(packet->type);
        if (action.text) {
          color = action.color;
          colorSet = true;
          StringFormat(message, 256, static_cast<std::size_t>(-1), "%s", action.text);
        }
        break;
      }
      this->RefreshStatusStateEffect(packet->aid);
      return;
    }
    if (!colorSet) {
      color = 0xFF;
    }
  }

  this->RefreshStatusStateEffect(packet->aid);
  if (std::strlen(message) > 1) {
    char text[512];
    std::sprintf(text, "%s%s", name, message);
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    if (std::strlen(name) > 1) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), color, CHAT_MESSAGE_PARTY_STATUS_CHANGE, 0, 0);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), color, CHAT_MESSAGE_STATUS_CHANGE, 0, 0);
    }
  }

  if (packet->aid == g_session.m_aid) {
    [this] { return this->scene->player; }()->SendMsg(nullptr, AM_STATUS_CHANGE, packet->type, packet->state, 0, 0, 0, 0);
  }
}

#pragma pack(push, 1)
struct GuildMemberRemovedPacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ char name[24];
  /* 001A */ char reason[40];
};
#pragma pack(pop)

// OFFSET: 0x00D48820
// FUNCTION: fn_21855
void CGameMode::ReceiveGuildMemberExpelled(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GuildMemberRemovedPacket*>(data);
  GuildInfo* guildInfo = &g_guildInfo;
  char reason[41];
  std::memcpy(reason, packet->reason, sizeof(packet->reason));
  reason[40] = '\0';
  char name[25];
  std::memcpy(name, packet->name, sizeof(packet->name));
  name[24] = '\0';

  if (std::string(name) == g_session.DecodePlayerName()) {
    g_guildInfo.m_guildId = 0;
    g_windowMgr.CloseWindow(WID_GUILDWND);
    const char* text = LookupMessage(MSI_BAN_FROM_GUILD);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    this->SendMsg(MM_DELETEGUILDPOSALL, 0, 0, 0, 0);
    return;
  }

  if (guildInfo->membersRequested) {
    guildInfo->DeleteMember(name);
  }

  char message[1024];
  std::memset(message, 0, sizeof(message));
  std::sprintf(message, LookupMessage(MSI_BAN_GUILD), name);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  std::memset(message, 0, sizeof(message));
  sprintf_s(message, sizeof(message), LookupMessage(MSI_REASON_BAN_GUILD), reason);
  if (g_forbiddenWords.Contains(message) == true) {
    std::string masked("");
    g_forbiddenWords.Mask(message, &masked);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  GuildInfo::Unknown00ECEntry entry;
  entry.name = name;
  entry.reason = reason;
  guildInfo->AddBannedMember(entry);
}

#pragma pack(push, 1)
struct GuildPositionUpdateEntry {
  /* 0000 */ int positionId;
  /* 0004 */ unsigned int mode;
  /* 0008 */ int ranking;
  /* 000C */ int payRate;
  /* 0010 */ char name[24];
};

struct GuildPositionUpdatePacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::int16_t length;
  /* 0004 */ GuildPositionUpdateEntry entries[1];
};
#pragma pack(pop)

// OFFSET: 0x00D49020
// FUNCTION: fn_21857
void CGameMode::ReceiveGuildPositionUpdate(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GuildPositionUpdatePacket*>(data);
  GuildInfo* guildInfo = &g_guildInfo;
  if (!guildInfo->positionsRequested) {
    return;
  }

  const int count = (packet->length - offsetof(GuildPositionUpdatePacket, entries)) / sizeof(GuildPositionUpdateEntry);
  for (int i = 0; i < count; ++i) {
    GuildPositionUpdateEntry position = packet->entries[i];
    char name[25];
    std::memcpy(name, position.name, sizeof(position.name));
    name[24] = '\0';
    if (g_forbiddenWords.Contains(name)) {
      std::string masked("");
      g_forbiddenWords.Mask(name, &masked);
    }

    guildInfo->m_positions[position.positionId] = name;

    GuildPositionEntry entry;
    entry.positionId = position.positionId;
    entry.name = guildInfo->m_positions[position.positionId];
    entry.id = position.ranking;
    entry.tax = position.payRate;
    entry.canInvite = position.mode & 1;
    entry.canExpel = (position.mode >> 4) & 1;
    entry.canStorage = (position.mode >> 8) & 1;
    guildInfo->UpdatePosition(entry);
  }

  g_windowMgr.RefreshGuildWindows();
}

// OFFSET: 0x00D49640
// FUNCTION: fn_51033
void CGameMode::ReceiveMannerPointAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ValuePacket*>(data);
  switch (packet->value) {
  case MP_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SEND_MANNER_POINT)), 0xFFFF00, 0, 0, 0);
    break;
  case MP_SUCCESS_BY_ADMIN:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GM_BAD_MANNER_START)), 0xFFFF, 0, 0, 0);
    break;
  case MP_BYSELF:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_AUTO_BAD_MANNER_START)), 0xFFFF, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00D49CC0
// FUNCTION: fn_21860
void CGameMode::ReceiveGuildMemberLeft(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GuildMemberRemovedPacket*>(data);
  GuildInfo* guildInfo = &g_guildInfo;
  char reason[41];
  std::memcpy(reason, packet->reason, sizeof(packet->reason));
  reason[40] = '\0';
  char name[25];
  std::memcpy(name, packet->name, sizeof(packet->name));
  name[24] = '\0';

  if (std::string(name) == g_session.DecodePlayerName()) {
    guildInfo->Init();
    g_windowMgr.CloseWindow(WID_GUILDWND);
    const char* text = LookupMessage(MSI_LEFT_GUILD);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    this->scene->player->SetGuildInfo(0, 0);
    this->SendMsg(MM_DELETEGUILDPOSALL, 0, 0, 0, 0);
    return;
  }

  if (guildInfo->membersRequested) {
    guildInfo->DeleteMember(name);
  }

  char message[1024];
  std::sprintf(message, LookupMessage(MSI_USER_LEFT_GUILD), name);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  sprintf_s(message, sizeof(message), LookupMessage(MSI_REASON_LEAVE_GUILD), reason);
  if (g_forbiddenWords.Contains(message) == true) {
    std::string masked("");
    g_forbiddenWords.Mask(message, &masked);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
}

#pragma pack(push, 1)
struct GuildPacketText {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ char text[1];
};

struct GuildMemberKickedPacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ char reason[40];
  /* 002A */ std::uint32_t characterId;
};

struct GuildMemberLeftPacket2 {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint32_t characterId;
  /* 0006 */ char reason[40];
};
#pragma pack(pop)

// INLINED
void ClearGuildShortcutSkills() {
  g_session.ClearAdditionalShortcutSkills();
}

// OFFSET: 0x00D48C60
// FUNCTION: fn_21856
void CGameMode::ReceiveGuildExpulsion2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GuildMemberKickedPacket*>(data);
  GuildInfo* guildInfo = &g_guildInfo;
  char reason[41];
  std::memcpy(reason, packet->reason, sizeof(packet->reason));
  reason[40] = '\0';

  if (packet->characterId == g_session.m_gid) {
    ClearGuildShortcutSkills();
    g_guildInfo.m_guildId = 0;
    g_windowMgr.CloseWindow(WID_GUILDWND);
    const char* text = LookupMessage(MSI_BAN_FROM_GUILD);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    this->SendMsg(MM_DELETEGUILDPOSALL, 0, 0, 0, 0);
    if (this->scene != nullptr && this->scene->player != nullptr) {
      this->scene->player->SetGdid(0);
    }
    guildInfo->ClearAgitIds();
    return;
  }

  if (guildInfo->membersRequested) {
    guildInfo->DeleteMemberByCharacterId(static_cast<int>(packet->characterId));
  }

  std::string name = LookupPlayerName(packet->characterId);
  if (name.empty()) {
    name = LookupMessage(MSI_NAMELESS_USER) + g_gameModeNamelessTag;
  }

  char message[1024];
  std::memset(message, 0, sizeof(message));
  std::sprintf(message, LookupMessage(MSI_BAN_GUILD), name.c_str());
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  std::memset(message, 0, sizeof(message));
  sprintf_s(message, sizeof(message), LookupMessage(MSI_REASON_BAN_GUILD), reason);
  if (g_forbiddenWords.Contains(message) == true) {
    std::string masked("");
    g_forbiddenWords.Mask(message, &masked);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  GuildInfo::Unknown00ECEntry entry;
  entry.name = name.c_str();
  entry.reason = reason;
  guildInfo->AddBannedMember(entry);
}

// OFFSET: 0x00D4A060
// FUNCTION: fn_21861
void CGameMode::ReceiveGuildLeave2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GuildMemberLeftPacket2*>(data);
  GuildInfo* guildInfo = &g_guildInfo;
  char reason[41];
  strcpy_s(reason, 40, packet->reason);
  reason[40] = '\0';

  if (packet->characterId == g_session.m_gid) {
    ClearGuildShortcutSkills();
    guildInfo->Init();
    g_windowMgr.CloseWindow(WID_GUILDWND);
    const char* text = LookupMessage(MSI_LEFT_GUILD);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    this->scene->player->SetGuildInfo(0, 0);
    this->SendMsg(MM_DELETEGUILDPOSALL, 0, 0, 0, 0);
    return;
  }

  if (guildInfo->membersRequested) {
    guildInfo->DeleteMemberByCharacterId(static_cast<int>(packet->characterId));
  }

  std::string name;
  if (packet->characterId == g_session.m_gid) {
    name = g_session.DecodePlayerName();
  } else {
    name = LookupPlayerName(packet->characterId);
  }
  if (name.empty()) {
    name = LookupMessage(MSI_NAMELESS_USER) + g_gameModeNamelessTag;
  }

  char message[1024];
  std::sprintf(message, LookupMessage(MSI_USER_LEFT_GUILD), name.c_str());
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  sprintf_s(message, sizeof(message), LookupMessage(MSI_REASON_LEAVE_GUILD), reason);
  if (g_forbiddenWords.Contains(message) == true) {
    std::string masked("");
    g_forbiddenWords.Mask(message, &masked);
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  if (CRenderObject* actor = this->scene->GetGameActorByAID(packet->characterId)) {
    static_cast<CGameActor*>(actor)->SetGuildInfo(0, 0);
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_REQ_DISCONNECT {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t result;
};
#pragma pack(pop)

// OFFSET: 0x00D4A560
// FUNCTION: fn_50858
void CGameMode::ReceiveDisconnectAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_REQ_DISCONNECT*>(data);
  switch (packet->result) {
  case DISCONNECTABLE_STATE:
    GetRagConnection().Close();
    this->SendMsg(MM_QUIT, 0, 0, 0, 0);
    break;
  case NOTDISCONNECTABLE_STATE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_EXIT_NOW)), 0xFF, 0, 0, 0);
    break;
  }
}

#pragma pack(push, 1)
struct PartyRosterRecord50 {
  /* 0000 */ std::uint32_t accountId;
  /* 0004 */ char name[24];
  /* 001C */ char mapName[16];
  /* 002C */ unsigned char leader;
  /* 002D */ unsigned char offline;
  /* 002E */ std::int16_t job;
  /* 0030 */ std::int16_t level;
};
#pragma pack(pop)

struct PartyRosterListPacket {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::int16_t length;
  /* 0004 */ char partyName[24];
  /* 001C */ PartyRosterRecord50 entries[1];
};

#pragma pack(push, 1)
struct PACKET_ZC_GROUP_LIST3 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ char partyName[24];
  /* 001C */ PartyRosterEntry members[1];
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_GROUP_LIST3) == 0x52);

// OFFSET: 0x00D59FD0
// FUNCTION: fn_21960
void CGameMode::SetPartyMemberList(const char* value, std::vector<PartyRosterEntry>* members) {
  g_session.ClearPartyMembers();
  char partyName[25] = "";
  std::memcpy(partyName, value, 24);
  partyName[24] = '\0';
  if (g_forbiddenWords.Contains(partyName)) {
    std::string masked("");
    g_forbiddenWords.Mask(partyName, &masked);
  }
  g_session.partyName = partyName;

  for (auto iter = members->begin(); iter != members->end(); ++iter) {
    const PartyRosterEntry& entry = *iter;
    char name[25] = "";
    char map[17] = "";
    std::memcpy(name, entry.name, sizeof(entry.name));
    name[24] = '\0';
    std::memcpy(map, entry.mapName, sizeof(entry.mapName));
    map[16] = '\0';
    MessengerMember member;
    member.accountId = entry.accountId;
    member.characterId = entry.characterId;
    member.name = name;
    member.map = map;
    member.leader = entry.leader;
    member.offline = entry.offline;
    member.job = static_cast<std::uint16_t>(entry.job);
    member.level = static_cast<std::uint16_t>(entry.level);
    member.color = member.offline == 0 ? 0x493A37 : 0xA38A86;
    if (member.accountId == g_session.m_aid && member.leader == 0) {
      member.color = 0x6F3007;
      g_session.partyLeader = 1;
    }
    g_session.AddPartyMember(member);
  }

  g_session.LoadMiniPartyInfo();
  g_windowMgr.RestoreMiniPartyWindows();
  RefreshPartyWindows(&g_session);
}

// OFFSET: 0x00D66230
// FUNCTION: fn_22010
void CGameMode::ReceivePartyRoster(const unsigned char* packet) {
  const auto* value = reinterpret_cast<const PACKET_ZC_GROUP_LIST3*>(packet);
  std::vector<PartyRosterEntry> members;
  int remaining = (value->packetLength - offsetof(PACKET_ZC_GROUP_LIST3, members)) / sizeof(PartyRosterEntry);
  const PartyRosterEntry* entries = value->members;
  if (remaining >= 1) {
    do {
      members.push_back(*entries);
      ++entries;
    } while (--remaining != 0);
  }
  this->SetPartyMemberList(value->partyName, &members);
}

// OFFSET: 0x00D6F900
// FUNCTION: fn_22124
void CGameMode::ReceivePartyInfo2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PartyRosterListPacket*>(data);
  int remaining = (packet->length - offsetof(PartyRosterListPacket, entries)) / sizeof(PartyRosterRecord50);
  std::vector<PartyRosterEntry> members;
  const PartyRosterRecord50* entries = packet->entries;
  if (remaining >= 1) {
    do {
      PartyRosterEntry entry;
      SecureZeroMemory(&entry, sizeof(entry));
      entry.accountId = entries->accountId;
      std::memcpy(entry.name, entries->name, sizeof(entry.name));
      std::memcpy(entry.mapName, entries->mapName, sizeof(entry.mapName));
      entry.leader = entries->leader;
      entry.offline = entries->offline;
      entry.job = entries->job;
      entry.level = entries->level;
      members.push_back(entry);
      ++entries;
    } while (--remaining != 0);
  }
  this->SetPartyMemberList(packet->partyName, &members);
}

#pragma pack(push, 1)
struct EquipItemUpdatePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t itemIndex;
  /* 0004 */ unsigned char damaged;
  /* 0005 */ std::uint32_t cards[4];
  /* 0015 */ ItemSlotOption options[5];
  /* 002E */ unsigned char refine;
  /* 002F */ unsigned char grade;
};
#pragma pack(pop)

// OFFSET: 0x00D5AB00
// FUNCTION: fn_49137
void CGameMode::CommitRefreshedItem(ITEM_INFO& item, long long location, long long position) {
  if (0 == location) {
    g_session.UpdateInventoryItem(item, 1);
  } else if (location == 1) {
    g_session.SetEquippedItem(static_cast<unsigned int>(position), item);
  } else if (location == 2) {
    g_session.SetCostumeItem(static_cast<unsigned int>(position), item);
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMCOLLECTIONWND)) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 1, 0, 0);
  }
}

// OFFSET: 0x00D6D850
// FUNCTION: fn_22091
void CGameMode::RefreshInventoryOrEquipItem(
  std::uint16_t itemIndex, unsigned char damaged, std::uint16_t refine, ItemCardSlots cards, ItemSlotOptions options
) {
  ITEM_INFO item = g_session.LookupClientItemByIdentity(itemIndex);
  int lookup = 0;
  int slot = 0;
  if (item.itemIndex == 0) {
    item = g_session.FindEquippedItem(itemIndex, &slot);
    lookup = 1;
    if (item.itemIndex == 0) {
      item = g_session.FindCostumeItem(itemIndex, &slot);
      lookup = 2;
    }
  }

  item.damaged = damaged;
  item.refiningLevel = refine;
  for (int i = 0; i < 4; ++i) {
    item.cards[i] = cards.cards[i];
  }
  item.optionCount = CountItemSlotOptions(options.options);
  for (int index = 0; index < item.optionCount; ++index) {
    item.options[index] = options.options[index];
  }

  if (lookup == 0) {
    g_session.UpdateInventoryItem(item, 1);
  } else if (lookup == 1) {
    g_session.SetEquippedItem(slot, item);
  } else if (lookup == 2) {
    g_session.SetCostumeItem(slot, item);
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMCOLLECTIONWND)) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 1, 0, 0);
  }
}

// OFFSET: 0x00D6DAE0
// FUNCTION: fn_22092
void CGameMode::RefreshInventoryOrEquipItem2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const EquipItemUpdatePacket*>(data);
  ITEM_INFO item = g_session.LookupClientItemByIdentity(packet->itemIndex);
  long long lookup = 0;
  int slot = 0;
  if (item.itemIndex == 0) {
    item = g_session.FindEquippedItem(packet->itemIndex, &slot);
    lookup = 1;
    if (item.itemIndex == 0) {
      item = g_session.FindCostumeItem(packet->itemIndex, &slot);
      lookup = 2;
    }
  }

  item.damaged = packet->damaged;
  item.refiningLevel = packet->refine;
  for (long long index = 0; index < 4; ++index) {
    item.cards[index] = packet->cards[index];
  }
  item.optionCount = CountItemSlotOptions(packet->options);
  for (long long index = 0; index < item.optionCount; ++index) {
    item.options[index] = packet->options[index];
  }
  item.grade = packet->grade;

  this->CommitRefreshedItem(item, lookup, slot);
}

#pragma pack(push, 1)
struct PACKET_ZC_WHISPER {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ char sender[24];
  /* 001C */ int isAdmin;
  /* 0020 */ char message[1];
};

struct PACKET_ZC_WHISPER02 {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ std::uint32_t senderGid;
  /* 0008 */ char sender[24];
  /* 0020 */ bool isAdmin;
  /* 0021 */ char message[1];
};
#pragma pack(pop)

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(PACKET_ZC_WHISPER, isAdmin) == 0x1C);
static_assert(offsetof(PACKET_ZC_WHISPER, message) == 0x20);
static_assert(offsetof(PACKET_ZC_WHISPER02, isAdmin) == 0x20);
static_assert(offsetof(PACKET_ZC_WHISPER02, message) == 0x21);
#endif

// OFFSET: 0x00D48530
// FUNCTION: fn_21853
void CGameMode::ReceiveWhisper(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_WHISPER*>(data);
  char nameBuffer[24] = {};
  StringFormat(nameBuffer, sizeof(nameBuffer), static_cast<std::size_t>(-1), "%s", packet->sender);
  std::string text(packet->message, reinterpret_cast<const char*>(data) + packet->length);
  this->ProcessWhisper(0, std::string(nameBuffer), text, packet->isAdmin != 0);
}

struct WhisperBlockListEntry {
  /* 0000 */ char name[24];
};

static_assert(sizeof(WhisperBlockListEntry) == 24);

// OFFSET: 0x00D48720
// FUNCTION: fn_51032
void CGameMode::ReceiveWhisperBlockList(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  constexpr int headerSize = sizeof(PacketLengthHeader);
  constexpr int entrySize = sizeof(WhisperBlockListEntry);
  const int count = (packet->length - headerSize) / entrySize;
  char name[25];
  name[24] = '\0';
  const char* text = LookupMessage(count != 0 ? MSI_BLOCK_LIST : MSI_NO_BLOCK_LIST);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF00, 0, 0, 0);
  for (int i = 0; i < count; ++i) {
    if (i * entrySize + headerSize > packet->length) {
      break;
    }
    const auto* entry = reinterpret_cast<const WhisperBlockListEntry*>(packet + 1) + i;
    std::memcpy(name, entry->name, sizeof(entry->name));
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(name), 0xFFFF00, 0, 0, 0);
  }
}

// OFFSET: 0x00D1A330
// FUNCTION: fn_21617
void CGameMode::ReceiveWhisper2(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_WHISPER02*>(data);
  char nameBuffer[24];
  std::memset(nameBuffer, 0, sizeof(nameBuffer));
  StringFormat(nameBuffer, sizeof(nameBuffer), static_cast<std::size_t>(-1), "%s", packet->sender);
  std::string text(packet->message, reinterpret_cast<const char*>(data) + packet->length);
  this->ProcessWhisper(static_cast<int>(packet->senderGid), std::string(nameBuffer), text, packet->isAdmin);
}

typedef std::pair<const char*, std::uint32_t> RankNoticeTitle;
typedef std::pair<RankNoticeTitle, std::uint32_t> RankNoticeStyle;

// OFFSET: 0x00D06760
// FUNCTION: fn_21576
static std::map<int, RankNoticeStyle> RankNoticeStyles() {
  std::map<int, RankNoticeStyle> styles;
  styles.insert({0, {{"========== BLACKSMITH RANK ============", 0x9B9B9B}, 0xCDCDCD}});
  styles.insert({1, {{"=========== ALCHEMIST RANK =============", 0x9BCD9B}, 0xCDFFCD}});
  styles.insert({2, {{"============ TAEKWON RANK =============", 0xCD9B9B}, 0xFFCDCD}});
  styles.insert({3, {{"=========== KILLER RANK ==============", 0x9B9B9B}, 0xCDCDCD}});
  return styles;
}

#pragma pack(push, 1)
struct RankingListPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t type;
  /* 0004 */ char names[10][24];
  /* 00F4 */ int points[10];
  /* 011C */ int myPoint;
};
#pragma pack(pop)

// OFFSET: 0x00D19390
// FUNCTION: fn_21605
void CGameMode::ReceiveRankingList(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const RankingListPacket*>(data);
  const int kind = packet->type;
  // GLOBAL: gl_25258
  static const std::map<int, RankNoticeStyle> styles = RankNoticeStyles();
  const char* title;
  std::uint32_t color;
  std::uint32_t background;
  auto style = styles.find(kind);
  if (style != styles.end()) {
    title = style->second.first.first;
    background = style->second.second;
    color = style->second.first.second;
  } else {
    title = "===========================================";
    background = 0;
    color = 0;
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(title), color, 0, 0, 0);
  for (int index = 0; index < 10; ++index) {
    g_windowMgr.SendNotice(
      UIM_PUSHINTOCHATHISTORY,
      reinterpret_cast<std::intptr_t>(FormatOwnedString("[ %2d ] %-18s  :  %4d POINT", index + 1, packet->names[index], packet->points[index]).c_str()),
      background, 0, 0, 0
    );
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("==========================================="), color, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("MY POINT    :  %4d POINT ", packet->myPoint).c_str()), background, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("==========================================="), color, 0, 0, 0);
}

// INLINED
template <typename T1, typename T2>
static inline GuildStorageLogItem MakeGuildStorageLogItem(T1&& item, T2&& highlighted) {
  return GuildStorageLogItem(std::forward<T1>(item), std::forward<T2>(highlighted));
}

#pragma pack(push, 1)
struct GuildStorageLogItemRecord {
  /* 0000 */ std::uint32_t logId;
  /* 0004 */ std::uint32_t itemId;
  /* 0008 */ std::uint32_t quantity;
  /* 000C */ unsigned char operation;
  /* 000D */ unsigned char uniqueId[8];
  /* 0015 */ unsigned char identified;
  /* 0016 */ std::int16_t type;
  /* 0018 */ std::uint32_t card0;
  /* 001C */ std::uint32_t card1;
  /* 0020 */ std::uint32_t card2;
  /* 0024 */ std::uint32_t card3;
  /* 0028 */ char name[24];
  /* 0040 */ char date[24];
  /* 0058 */ unsigned char highlighted;
  /* 0059 */ unsigned char refine;
  /* 005A */ unsigned char grade;
};

struct GuildStorageLogItemsPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ std::uint16_t result;
  /* 0006 */ std::int16_t count;
  /* 0008 */ GuildStorageLogItemRecord records[1];
};
#pragma pack(pop)

// OFFSET: 0x00D69A90
// FUNCTION: fn_22055
void CGameMode::ReceiveGuildStorageLogItems(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const GuildStorageLogItemsPacket*>(data);
  const GuildStorageLogItemRecord* records = packet->records;
  std::vector<GuildStorageLogItem> items;
  items.reserve(packet->count);
  if (0 == packet->result || 1 == packet->result) {
    for (long long index = 0; index < packet->count; ++index) {
      const GuildStorageLogItemRecord& record = records[index];
      ITEM_INFO item;
      item.recordLogId = record.logId;
      item.recordQuantity = record.quantity;
      item.recordType = record.operation;
      strncpy_s(reinterpret_cast<char*>(item.recordName), sizeof(item.recordName), record.name, _TRUNCATE);
      strncpy_s(reinterpret_cast<char*>(item.recordDate), sizeof(item.recordDate), record.date, _TRUNCATE);
      char number[16] = {};
      item.itemId = _itoa(record.itemId, number, 10);
      item.identified = record.identified;
      item.itemType = record.type;
      item.refiningLevel = record.refine;
      item.cards[0] = record.card0;
      item.cards[1] = record.card1;
      item.cards[2] = record.card2;
      item.cards[3] = record.card3;
      item.grade = record.grade;
      items.push_back(MakeGuildStorageLogItem(item, record.highlighted));
    }
  }

  this->ApplyGuildStorageLog(packet->result, items);
}

// OFFSET: 0x00D05F40
// FUNCTION: fn_21574
static std::map<int, int> BuildStatusFlagEffects() {
  std::map<int, int> effects;
  effects[0x1] = EFST_HEALTHSTATE_POISON;
  effects[0x2] = EFST_HEALTHSTATE_CURSE;
  effects[0x4] = EFST_HEALTHSTATE_SILENCE;
  effects[0x8] = EFST_HEALTHSTATE_CONFUSION;
  effects[0x10] = EFST_HEALTHSTATE_BLIND;
  effects[0x20] = EFST_HEALTHSTATE_ANGELUS;
  effects[0x40] = EFST_HEALTHSTATE_BLOODING;
  effects[0x80] = EFST_HEALTHSTATE_HEAVYPOISON;
  effects[0x100] = EFST_HEALTHSTATE_FEAR;
  return effects;
}

// OFFSET: 0x00D05A70
// FUNCTION: fn_21573
static std::map<int, int> BuildStatusLevelEffects() {
  std::map<int, int> effects;
  effects[0] = 0;
  effects[1] = EFST_BODYSTATE_STONECURSE;
  effects[2] = EFST_BODYSTATE_FREEZING;
  effects[3] = EFST_BODYSTATE_STUN;
  effects[4] = EFST_BODYSTATE_SLEEP;
  effects[5] = 0;
  effects[6] = EFST_BODYSTATE_STONECURSE_ING;
  effects[7] = EFST_BODYSTATE_BURNNING;
  effects[8] = EFST_BODYSTATE_IMPRISON;
  return effects;
}

// OFFSET: 0x00D18D10
// FUNCTION: fn_21602
void CGameMode::ApplyStatusIcons(int level, unsigned int flags) {
  // GLOBAL: gl_25274
  static const std::map<int, int> statusFlagEffects = BuildStatusFlagEffects();
  // GLOBAL: gl_25275
  static const std::map<int, int> statusLevelEffects = BuildStatusLevelEffects();
  const std::uint32_t aid = g_session.m_aid;
  for (auto effect = statusFlagEffects.begin(); effect != statusFlagEffects.end(); ++effect) {
    switch (effect->second) {
    case EFST_HEALTHSTATE_BLIND:
    case EFST_HEALTHSTATE_ANGELUS:
    case EFST_HEALTHSTATE_BLOODING:
      break;
    default:
      this->ApplyStatusChange(aid, (effect->first & flags) != 0, effect->second, 9999, 0, 0, 0, 0, 9999);
      break;
    }
  }

  auto previous = statusLevelEffects.find(g_session.m_bodyState);
  if (previous != statusLevelEffects.end()) {
    this->ApplyStatusChange(aid, 0, previous->second, 9999, 0, 0, 0, 0, 9999);
  }

  if (level != 0) {
    auto next = statusLevelEffects.find(level);
    if (next != statusLevelEffects.end()) {
      this->ApplyStatusChange(aid, 1, next->second, 9999, 0, 0, 0, 0, 9999);
    }
  }
}

// OFFSET: 0x00D1A520
// FUNCTION: fn_21618
void CGameMode::ProcessWhisper(int shortcutId, std::string name, std::string text, bool flag) {
  const std::string sender(name);
  std::vector<char> message(text.begin(), text.end());
  message.push_back('\0');
  std::string line(name);
  line.append(" : ");
  line.append(message.data());
  if (g_windowMgr.ShowWhisperFrom(name.c_str(), line.c_str(), 0x222222, static_cast<std::uint32_t>(shortcutId)) != 0) {
    if (g_session.m_autoReplyEnabled != 0) {
      char notice[24];
      std::sprintf(notice, LookupMessage(MSI_AUTO_MSG2));
      const char length = static_cast<char>(std::strlen(notice));
      char head[24];
      std::memcpy(head, message.data(), length);
      head[length] = '\0';
      if (std::strcmp(head, notice) != 0) {
        std::string reply(LookupMessage(MSI_AUTO_MSG2));
        reply.append(g_session.autoReplyText.c_str());
        const char* replyText = reply.c_str();
        g_windowMgr.SetChatInputText(replyText);
        g_modeMgr.currentMode->SendMsg(MM_WHISPERMSG, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
      }
    }

    if (flag) {
      if (UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon()) {
        std::string header;
        header = "[ ";
        header.append(sender);
        std::string body(message.data());
        NavigationLinkParser* parser = g_navigationLinkParser;
        body = parser->DisplayNavigationLink(body);
        if (std::strstr(message.data(), g_whisperItemLinkTag.c_str()) != nullptr) {
          body = g_windowMgr.chatWnd->ConvertChat(body);
          header = header + " ] : " + body;
        } else {
          header = header + " ] : " + message.data();
        }

        BroadcastBalloonMessage balloonMessage;
        std::uint32_t color = 0xFFFF;
        balloonMessage.lines.emplace_back(header, color);
        balloon->AddMessage(1, balloonMessage);
      }
    }
    return;
  }

  std::string prefix;
  if (g_windowMgr.IsFriend(name.c_str())) {
    prefix = "[ Friend ";
    prefix.append(sender);
    if (shortcutId != 0) {
      prefix.append(" (" + g_session.ShortcutFilename(static_cast<std::uint32_t>(shortcutId)) + ")");
    }
    prefix = prefix + " ] : " + message.data();
  } else if (flag) {
    prefix = "[ ";
    prefix.append(sender);
    if (shortcutId != 0) {
      prefix.append(" (" + g_session.ShortcutFilename(static_cast<std::uint32_t>(shortcutId)) + ")");
    }
    prefix = prefix + " ] : " + message.data();
  } else if (g_session.IsGuildMemberName(name.c_str())) {
    prefix = "[ Member ";
    prefix.append(sender);
    if (shortcutId != 0) {
      prefix.append(" (" + g_session.ShortcutFilename(static_cast<std::uint32_t>(shortcutId)) + ")");
    }
    prefix = prefix + " ] : " + message.data();
  } else {
    if (g_session.IsFriendNameDifferent(name.c_str())) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ID_WARNING)), 0xFFFF, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ID_WARNING)), 0xFFFF, 0, 0, 0);
    } else if (g_session.IsGuildMemberNameDifferent(name.c_str())) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ID_WARNING_GUILD)), 0xFFFF, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ID_WARNING_GUILD)), 0xFFFF, 0, 0, 0);
    }
    prefix = "( From ";
    prefix.append(sender);
    if (shortcutId != 0) {
      prefix.append(" [" + g_session.ShortcutFilename(static_cast<std::uint32_t>(shortcutId)) + "]");
    }
    prefix = prefix + " ) : " + message.data();
  }

  if (std::strcmp(name.c_str(), g_session.DecodePlayerName()) != 0) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    if (flag) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(prefix.c_str()), 0xFFFF, CHAT_MESSAGE_ALL_TABS, reinterpret_cast<std::intptr_t>(sender.c_str()), 0);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(prefix.c_str()), 0xFFFF, CHAT_MESSAGE_WHISPER, reinterpret_cast<std::intptr_t>(sender.c_str()), 0);
    }
    g_windowMgr.AddWhisperName(name.c_str());
    if (flag) {
      if (UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon()) {
        if (prefix.find(g_whisperItemLinkTag) != std::string::npos) {
          prefix = g_windowMgr.chatWnd->ConvertChat(prefix);
        }
        NavigationLinkParser* parser = g_navigationLinkParser;
        prefix = parser->DisplayNavigationLink(prefix);
        BroadcastBalloonMessage balloonMessage;
        balloonMessage.lines.emplace_back(prefix.c_str(), 0xFFFF);
        balloon->AddMessage(1, balloonMessage);
      }
    }
    if (g_session.m_autoSaveChat != 0) {
      this->WriteChatLog(prefix.c_str());
    }
  }

  if (g_session.m_autoReplyEnabled != 0) {
    char notice[24];
    std::sprintf(notice, LookupMessage(MSI_AUTO_MSG2));
    const char length = static_cast<char>(std::strlen(notice));
    char head[24];
    std::memcpy(head, message.data(), length);
    head[length] = '\0';
    if (std::strcmp(head, notice) != 0) {
      std::string reply(LookupMessage(MSI_AUTO_MSG2));
      reply += g_session.autoReplyText.c_str();
      g_windowMgr.SetChatInputText(reply.c_str());
      g_modeMgr.currentMode->SendMsg(MM_WHISPERMSG, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
    }
  }
}

// OFFSET: 0x00D69530
// FUNCTION: fn_22050
void CGameMode::ReceiveStoreResult(unsigned char kind, unsigned char result) {
  if (kind == STORE_ASSISTANT_VENDING) {
    switch (result) {
    case STORE_ASSISTANT_SUCCESS:
      g_windowMgr.CloseWindow(WID_MERCHANTSHOPMAKEWND);
      g_session.ClearMerchantPurchaseSavedItems();
      break;
    case STORE_ASSISTANT_UNKNOWN_1:
    case STORE_ASSISTANT_INVALID_POSITION:
    case STORE_ASSISTANT_NPC_AROUND: {
      UIWindow* window = g_windowMgr.LookupWindow(WID_MERCHANTSHOPMAKEWND);
      if (window) {
        static_cast<UIMerchantShopMakeWnd*>(window)->SetSuspended(0);
      }
      break;
    }
    case STORE_ASSISTANT_UNKNOWN_4:
    case STORE_ASSISTANT_UNKNOWN_6:
    case STORE_ASSISTANT_UNKNOWN_7:
      g_session.ClearMerchantPurchaseSavedItems();
      g_windowMgr.CloseWindow(WID_MERCHANTSHOPMAKEWND);
      break;
    }
  } else if (kind == STORE_ASSISTANT_BUYING) {
    switch (result) {
    case STORE_ASSISTANT_SUCCESS:
      g_windowMgr.CloseWindow(WID_MERCHANTSHOPMAKEWND_MODE_1);
      g_session.ClearMerchantPurchaseSavedItems();
      break;
    case STORE_ASSISTANT_UNKNOWN_1:
    case STORE_ASSISTANT_INVALID_POSITION:
    case STORE_ASSISTANT_NPC_AROUND: {
      UIWindow* window = g_windowMgr.LookupWindow(WID_MERCHANTSHOPMAKEWND_MODE_1);
      if (window) {
        static_cast<UIMerchantShopMakeWnd*>(window)->SetSuspended(0);
      }
      break;
    }
    case STORE_ASSISTANT_UNKNOWN_4:
    case STORE_ASSISTANT_UNKNOWN_6:
    case STORE_ASSISTANT_UNKNOWN_7:
    case STORE_ASSISTANT_OVERWEIGHT:
      g_session.ClearMerchantPurchaseSavedItems();
      g_windowMgr.CloseWindow(WID_MERCHANTSHOPMAKEWND_MODE_1);
      g_windowMgr.CloseWindow(WID_MERCHANTMIRRORITEMWND_MODE_1);
      break;
    }
  }

  switch (result) {
  case STORE_ASSISTANT_INVALID_POSITION:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RESULT_FAILED_ASSISTANT_POS)), 0xFF, 0, 0, 0);
    break;
  case STORE_ASSISTANT_NPC_AROUND:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_USESKILL_FAIL_THERE_ARE_NPC_AROUND)), 0xFF, 0, 0, 0);
    break;
  case STORE_ASSISTANT_OVERWEIGHT:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OVER_WEIGHT)), 0xFF, 0, 0, 0);
    break;
  }

  if (result == STORE_ASSISTANT_DB_SAVING) {
    g_session.ClearMerchantPurchaseSavedItems();
    g_windowMgr.CloseWindow(WID_MERCHANTSHOPMAKEWND);
    g_windowMgr.CloseWindow(WID_MERCHANTSHOPMAKEWND_MODE_1);
    g_windowMgr.CloseWindow(WID_ITEMWND);
    g_windowMgr.ShowWaitDBSaveWindow();
    return;
  }

  g_windowMgr.CloseWaitDBSaveWindow();
}

enum DisconnectCharacterResult : unsigned char {
  DISCONNECT_CHARACTER_FAILED = 0,
  DISCONNECT_CHARACTER_SUCCESS = 1,
};

#pragma pack(push, 1)
struct PACKET_ZC_ACK_DISCONNECT_CHARACTER {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D1C230
// FUNCTION: fn_51410
void CGameMode::ReceiveDisconnectCharacterAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_DISCONNECT_CHARACTER*>(data);
  char text[80];
  sprintf(text, LookupMessage(packet->result == DISCONNECT_CHARACTER_FAILED ? MSI_FAIL_DISCONNECT_CHARACTER : MSI_SUCCESS_DISCONNECT_CHARACTER));
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0x32FF, 0, 0, 0);
}

// OFFSET: 0x00D496B0
// FUNCTION: fn_51427
void CGameMode::ReceiveGuildMenuInterfaceAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ValuePacket*>(data);
  g_guildInfo.guildTabBitmask = packet->value;
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_REQ_ALLY_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char answer;
};
#pragma pack(pop)

// OFFSET: 0x00D4A430
// FUNCTION: fn_51428
void CGameMode::ReceiveGuildAllyAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_REQ_ALLY_GUILD*>(data);
  switch (packet->answer) {
  case REQALLYGUILD_ALREADY_ALLIED: {
    const char* text = LookupMessage(MSI_REQALLYGUILD_ALREADY_ALLIED);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case REQALLYGUILD_REJECT: {
    const char* text = LookupMessage(MSI_REQALLYGUILD_REJECT);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case REQALLYGUILD_ACCEPT: {
    const char* text = LookupMessage(MSI_REQALLYGUILD_ACCEPT);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF00, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case REQALLYGUILD_OVERSIZE: {
    const char* text = LookupMessage(MSI_REQALLYGUILD_OVERSIZE);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case REQMYGUILD_OVERSIZE: {
    const char* text = LookupMessage(MSI_REQALLYMYGUILD_OVERSIZE);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case REQALLYGUILD_DISABLE: {
    const char* text = LookupMessage(MSI_GUILD_ALLY_REQUEST_DISABLE);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  }
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_REQ_CHANGE_MEMBERS_sub {
  /* 0000 */ int aid;
  /* 0004 */ int gid;
  /* 0008 */ int position;
};
#pragma pack(pop)

// OFFSET: 0x00D4A4D0
// FUNCTION: fn_51429
void CGameMode::ReceiveGuildMemberPositionChangeAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PacketLengthHeader*>(data);
  const int count = (packet->length - sizeof(PacketLengthHeader)) / sizeof(PACKET_ZC_ACK_REQ_CHANGE_MEMBERS_sub);
  for (int i = 0; i < count; ++i) {
    const PACKET_ZC_ACK_REQ_CHANGE_MEMBERS_sub* record = reinterpret_cast<const PACKET_ZC_ACK_REQ_CHANGE_MEMBERS_sub*>(packet + 1) + i;
    g_guildInfo.ChangeMemberPosition(record->aid, record->gid, record->position);
    if (record->position == 0) {
      g_guildInfo.SetMasterCharacterId(record->gid);
    }
  }
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_GUILDMEMBERMANAGEWND)) {
    window->SendMsg(nullptr, UM_SET_DISABLE, 0, 0, 0, 0);
  }
  g_windowMgr.RefreshGuildWindows();
}

#pragma pack(push, 1)
struct PACKET_ZC_ACK_REQ_HOSTILE_GUILD {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ unsigned char result;
};
#pragma pack(pop)

// OFFSET: 0x00D4A5C0
// FUNCTION: fn_51430
void CGameMode::ReceiveGuildHostileAck(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_ACK_REQ_HOSTILE_GUILD*>(data);
  switch (packet->result) {
  case RESULT_HOSTILE_SUCCESS: {
    const char* text = LookupMessage(MSI_HOSTILE_GUILD_SUCCEESS);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF00, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case RESULT_HOSTILE_OVERSIZE: {
    const char* text = LookupMessage(MSI_TOO_MANY_HOSTILE_GUILD);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case RESULT_HOSTILE_ALREADY_HOSTILE: {
    const char* text = LookupMessage(MSI_ALREADY_REGISTERED_HOSTILE_GUILD);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  case RESULT_HOSTILE_DISABLE: {
    const char* text = LookupMessage(MSI_GUILD_HOSTILE_REQUEST_DISABLE);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFF, CHAT_MESSAGE_GUILD, 0, 0);
    break;
  }
  }
}

// OFFSET: 0x00D07370
// FUNCTION: fn_52316
void CGameMode::ShowBroadcast(std::string text, int fontHeight, std::uint32_t color) {
  std::string message = text;
  const std::size_t hashPosition = text.find("#");
  if (hashPosition != std::string::npos) {
    message = text.substr(0, hashPosition);
    const std::size_t colonPosition = text.find(":", hashPosition);
    if (colonPosition != std::string::npos) {
      message += text.substr(colonPosition);
    }
  }

  const int textColor = ((color & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) | ((color >> 16) & 0xFF);
  if (UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon()) {
    BroadcastBalloonMessage balloonMessage;
    balloonMessage.fontHeight = fontHeight;
    balloonMessage.lines.emplace_back(message, textColor);
    balloon->AddMessage(0, balloonMessage);
  }

  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message.c_str()), textColor, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(message.c_str()), textColor, 0, 0, 0);
}

namespace {
#pragma pack(push, 1)
  struct PACKET_ZC_BROADCAST2 {
    /* 0000 */ std::uint16_t packetType;
    /* 0002 */ std::uint16_t packetLength;
    /* 0004 */ unsigned char fontColor[4];
    /* 0008 */ std::int16_t fontType;
    /* 000A */ std::int16_t fontSize;
    /* 000C */ std::int16_t fontAlign;
    /* 000E */ std::int16_t fontY;
  };
#pragma pack(pop)

#if defined(_WIN32) && !defined(_WIN64)
  static_assert(sizeof(PACKET_ZC_BROADCAST2) == 0x10);
#endif
}

// OFFSET: 0x00D21EB0
// FUNCTION: fn_21658
void CGameMode::ReceiveColorBroadcast(const unsigned char* data) {
  const auto* p = reinterpret_cast<const PACKET_ZC_BROADCAST2*>(data);
  char text[256];
  std::memcpy(text, p + 1, p->packetLength - sizeof(PACKET_ZC_BROADCAST2));
  const int length = static_cast<int>(std::strlen(text));
  if (g_forbiddenWords.Contains(text)) {
    std::string masked("");
    g_forbiddenWords.Mask(text, &masked);
  }

  std::string message(text);
  const int hashPosition = static_cast<int>(message.find('#'));
  const int colonPosition = static_cast<int>(message.find(':'));
  if (hashPosition > 0 && hashPosition < length) {
    char part[256];
    std::memcpy(part, text, hashPosition);
    part[hashPosition] = '\0';
    message = part;
    if (colonPosition > 0 && colonPosition < length) {
      std::memcpy(part, text + colonPosition, length - colonPosition + 1);
      message += part;
    }
  }

  if (UIBroadcastBalloon* balloon = this->EnsureBroadcastBalloon()) {
    const int color = (p->fontColor[0] << 16) | (p->fontColor[1] << 8) | p->fontColor[2];
    BroadcastBalloonMessage balloonMessage;
    balloonMessage.fontHeight = p->fontSize;
    message = g_windowMgr.chatWnd->ConvertChat(message);
    balloonMessage.lines.emplace_back(message, color);
    balloon->AddMessage(0, balloonMessage);
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message.c_str()), color, CHAT_MESSAGE_ALL_TABS, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(message.c_str()), color, CHAT_MESSAGE_ALL_TABS, 0, 0);
  }
}
