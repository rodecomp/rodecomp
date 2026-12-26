#include "Client/Mode/CLoginMode.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/ModeResultEnums.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/ActorEnums.h"
#include "Client/Application/ApplicationMessages.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Application/Launcher.h"
#include "Archive/PakRegistry.h"
#include "Client/Input/Mouse.h"
#include "Client/Stove/StoveMgr.h"
#include "Client/Application/ErrorDialog.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Client/Replay/Replay.h"
#include "Client/Application/Timer.h"
#include "Client/Input/InputCharset.h"
#include "Client/Stove/StovePCSDK.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "Contents/Events/CheckAttendanceMgr.h"
#include "Contents/Tables/TipOfTheDay.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/PartialShutDownSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/Sound/SoundMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/ZoneEnterPacket.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/RenderSystemBase.h"
#include "Render/Renderer.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Xml/XmlNode.h"
#include "Resource/ResourcePreload.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Security/NProtectGameGuardMgr.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Shop/UIBartermarketWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Dialogs/UIWaitWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Login/UISelCharForUServerWnd.h"
#include "Utility/Async/NAsyncWorkMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Hash/GGHashMgr.h"
#include "Utility/Random/RandomBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/TextTokens.h"
#include "Client/Mode/CMode.h"
#include "Client/Application/Registry.h"
#include "Client/Session/SessionOptionId.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Emblems/EmblemDataMgr.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Contents/UserData/CharacterLinkedUserDataMgr.h"
#include "Network/Packets/ExecutableDigestPacket.h"
#include "Security/ReassemblyPacketMgr.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIListBox.h"
#include "UI/Replay/UIReplayListBox.h"
#include "UI/Replay/UISelectReplayDataWnd.h"
#include "UI/Login/UISelectServerWnd.h"
#include "Utility/Cipher/AES.h"
#include "Utility/Cipher/Rijndael.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Dialogs/UIMenuWnd.h"
#include "UI/Login/UISecondPasswordEditWnd.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <winsock2.h>
#include <windows.h>
#include <shellapi.h>
#include <iphlpapi.h>
#include <nb30.h>
#include <new>
#include <random>
#include <timeapi.h>

namespace {
  enum CharacterSlotBillingCode : std::uint32_t {
    SLOT_BILLING_MONTHLY_CARD = 100,
    SLOT_BILLING_TIME_CARD = 200,
    SLOT_BILLING_FREE = 300,
    SLOT_BILLING_FREE_PERIOD = 400,
    SLOT_BILLING_INTERNET_CAFE_CARD = 500,
    SLOT_BILLING_INTERNET_CAFE_FREE_PERIOD = 600,
    SLOT_BILLING_INTERNET_CAFE_FREE = 700,
    SLOT_BILLING_TIME_CARD_REGION = 800,
  };
}

#pragma pack(push, 1)
struct CharacterAuthCodePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ int authChallengeId;
  /* 0008 */ char code[10];
};

static_assert(sizeof(CharacterAuthCodePacket) == 0x12);
struct CharacterSlotsPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ unsigned char normalSlots;
  /* 0005 */ unsigned char premiumSlots;
  /* 0006 */ unsigned char billingSlots;
  /* 0007 */ unsigned char producibleSlots;
  /* 0008 */ unsigned char validSlots;
  /* 0009 */ char extension[20];
};

struct CharacterResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t result;
};

struct CharacterDeletePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ int result;
  /* 000A */ int remaining;
};

struct AcceptEnterPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ CharacterSlotExtension extension;
  /* 0018 */ unsigned char padding_0018[3];
  /* 001B */ CharacterInfo characters[1];
};

struct MapStateInfo {
  /* 0000 */ int state;
  /* 0004 */ MapStateData data;
};

struct MapStatePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ MapStateInfo states[1];
};

struct CharacterListPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ CharacterInfo characters[1];
};

struct LoginErrorPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ int error;
  /* 0008 */ char text[1];
};

struct LoginErrorDetailPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ int error;
  /* 0008 */ char detail[20];
  /* 001C */ char text[1];
};

struct CharacterPagePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t length;
  /* 0004 */ CharacterInfo characters[1];
};

struct RefuseLoginPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
  /* 0003 */ char blockDate[20];
};

struct AcceptLoginPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ int authCode;
  /* 0008 */ std::uint32_t aid;
  /* 000C */ int userLevel;
  /* 0010 */ std::uint32_t lastLoginIp;
  /* 0014 */ char lastLoginTime[26];
  /* 002E */ unsigned char sex;
  /* 002F */ unsigned char body[1];
};

struct ResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char result;
};

struct ShortResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t result;
};

struct IntValuePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int value;
};

struct PACKET_CH_CHARLIST_REQ {
  /* 0000 */ std::int16_t id;
};

struct LoginErrorCodePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int code;
  /* 0006 */ char text[20];
};

struct LoginErrorTimePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char code;
  /* 0003 */ int remaining;
};

struct SecondPasswordResultPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t result;
  /* 0004 */ std::uint32_t accountId;
};

struct SecondPasswordStatePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ std::int16_t result;
};

struct ShutdownNoticePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ __time32_t endTime;
  /* 0006 */ __time32_t startTime;
};

struct LoginMessagePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ char text[1];
};

struct BlockedCharacterPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ BlockedCharacter characters[1];
};

struct CharacterInfoPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ CharacterInfo info;
};

struct AcceptEnterNeoUnionPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ CharacterSlotExtension extension;
  /* 0018 */ CharacterInfo characters[1];
};

struct CharacterSlotCountsPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ unsigned char counts[6];
  /* 000A */ char extension[20];
};

struct GameRoomReplyPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char permission;
};

struct ChangeCharacterNamePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t gid;
};
#pragma pack(pop)

// GLOBAL: gl_25386
ConnectionEndpoint g_charServerEndpoint;

// GLOBAL: gl_25387
std::uint32_t g_charServerIp;

// GLOBAL: gl_25054
int g_charServerAccountIdPending;
// GLOBAL: gl_25147
int g_isStopByLogin;
// GLOBAL: gl_25146
int g_loginStartMode = LOGIN_STATE_LOGIN;
// GLOBAL: gl_25148
const char* g_loginWallpaperName = "";

// GLOBAL: gl_25252
unsigned char g_loginExitFlag;
// GLOBAL: gl_25221
CharacterInfo g_charInfo;
// GLOBAL: gl_25255
bool g_replayMode;
// GLOBAL: gl_25383
int g_restoreSurfaces;
// GLOBAL: gl_25384
int g_isAppActive = 1;

static_assert(sizeof(CharacterSlotsPacket) == 0x1D);
static_assert(offsetof(AcceptLoginPacket, body) == 0x2F);
static_assert(sizeof(AcceptEnterNeoUnionPacket) == 0x18 + sizeof(CharacterInfo));
static_assert(offsetof(CharacterSlotCountsPacket, extension) == 0xA);
static_assert(sizeof(BlockedCharacter) == 0x18);
static_assert(offsetof(AcceptEnterPacket, characters) == 0x1B);
struct CharacterInfo2SizeErrorFormat {
  __declspec(noinline) EncryptedName<75, 0xED15938D333D2DB9ULL>& operator()() const;
};

// OFFSET: 0x00D8CA50
// FUNCTION: fn_22261
EncryptedName<75, 0xED15938D333D2DB9ULL>& CharacterInfo2SizeErrorFormat::operator()() const {
  OBFUSCATE_ARRAY_BODY("CHARACTER_INFO2 size error!! character num : %d  CHARACTER_INFO2 size : %d", 0xED15938D333D2DB9ULL, char);
}

struct PasswordRetryExceededMessage {
  __declspec(noinline) EncryptedName<103, 0xBF2B4B31397FF5A7ULL>& operator()() const;
};

// OFFSET: 0x00D8CB50
// FUNCTION: fn_22262
EncryptedName<103, 0xBF2B4B31397FF5A7ULL>& PasswordRetryExceededMessage::operator()() const {
  OBFUSCATE_ARRAY_BODY("비밀번호를 3회 잘못입력하였습니다. 비밀번호를 확인해주세요.              클라이언트 실행을 종료합니다.", 0xBF2B4B31397FF5A7ULL, char);
}

// OFFSET: 0x00D8D110
// FUNCTION: fn_48734
void CLoginMode::ReceiveAskGameRoom(const unsigned char* packet) {
  if (g_windowMgr.Confirm(LookupMessage(MSI_ASK_PNGAMEROOM), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
    GameRoomReplyPacket reply;
    reply.id = ID_CA_REPLY_PNGAMEROOM;
    reply.permission = 1;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(reply.id), &reply);
  } else {
    GetRagConnection().Close();
    g_charServerAccountIdPending = 0;
    this->pendingCursorType = LOGIN_STATE_LOGIN;
  }
}

// OFFSET: 0x00D8D1B0
// FUNCTION: fn_48735
void CLoginMode::ReceiveEventResult(const unsigned char* packet) {
  g_windowMgr.Confirm(LookupMessage(MSI_EVENT_RESULT), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
}

// OFFSET: 0x00D8D1F0
// FUNCTION: fn_48736
void CLoginMode::ReceiveNotifyError(const LoginMessagePacket* packet) {
  std::string message;
  message.assign(packet->text, reinterpret_cast<const char*>(packet) + packet->length);
  g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0);
  g_charServerAccountIdPending = 0;
  this->pendingCursorType = LOGIN_STATE_LOGIN;
}

// OFFSET: 0x00D8D310
// FUNCTION: fn_51994
void CLoginMode::ReportLoginError(int argument, int code) {
  this->ShowLoginError(code, argument);
}

// OFFSET: 0x00D8D330
// FUNCTION: fn_48737
void CLoginMode::ReceiveShutdownNotify(const ShutdownNoticePacket* packet) {
  __time32_t endTime = packet->endTime;
  const __time32_t startTime = packet->startTime;
  const tm when = *_localtime32(&endTime);
  char text[0x400];
  memset(text, 0, sizeof(text));
  _snprintf(text, sizeof(text), LookupMessage(MSI_SHOUTDOWN_TIME), when.tm_year + 1900, when.tm_mon + 1, when.tm_mday, when.tm_hour, when.tm_min, when.tm_sec);
  g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0);
  CPartialShutDownSchedule* schedule =
    new CPartialShutDownSchedule(static_cast<std::uint64_t>(startTime) * 10000000, static_cast<std::int64_t>(3600000), SCHEDULE_FIXED_INTERVAL);
  schedule->SetPeriod(endTime, startTime);
  g_timeScheduler->AddSchedule(schedule);
}

// OFFSET: 0x00D8D4F0
// FUNCTION: fn_22265
void CLoginMode::SubD8D4F0(int) {
}

// OFFSET: 0x00D8D500
// FUNCTION: fn_22266
void CLoginMode::Hc_Ack_Change_CharName(const char* data) {
  const auto* packet = reinterpret_cast<const IntValuePacket*>(data);
  UIWindow* window = g_windowMgr.newSelectCharWnd;
  switch (packet->value) {
  case CHARACTER_RENAME_SUCCESS:
    g_windowMgr.Confirm(LookupMessage(MSI_CHANGE_NAME_SUCCESS), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME_SUCCESS, 0, 0, 0);
    }
    return;
  case CHARACTER_RENAME_ALREADY_CHANGED:
    if (g_windowMgr.Confirm(LookupMessage(MSI_ALREADY_CHANGED_NAME), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && g_windowMgr.changeNameWnd) {
      g_windowMgr.CloseWindow(WID_CHANGENAMEWND);
    }
    return;
  case CHARACTER_RENAME_USER_NOT_REGISTERED:
    if (g_windowMgr.Confirm(LookupMessage(MSI_NOTREGISTED_USER), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) != ID_OK) {
      return;
    }
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    }
    return;
  case CHARACTER_RENAME_FAILED:
    if (g_windowMgr.Confirm(LookupMessage(MSI_CHANGE_NAME_FAILURE), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && g_windowMgr.changeNameWnd) {
      g_windowMgr.CloseWindow(WID_CHANGENAMEWND);
    }
    return;
  case CHARACTER_RENAME_DUPLICATE_NAME:
    if (g_windowMgr.Confirm(LookupMessage(MSI_DUPLICATED_CHAR_NAME), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) != ID_OK) {
      return;
    }
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
    }
    return;
  case CHARACTER_RENAME_IN_GUILD:
    if (
      g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_BELONGS_TO_GUILD), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK &&
      g_windowMgr.changeNameWnd
    ) {
      g_windowMgr.CloseWindow(WID_CHANGENAMEWND);
    }
    return;
  case CHARACTER_RENAME_IN_PARTY:
    if (
      g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_BELONGS_TO_PARTY), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK &&
      g_windowMgr.changeNameWnd
    ) {
      g_windowMgr.CloseWindow(WID_CHANGENAMEWND);
    }
    return;
  case CHARACTER_RENAME_NAME_TOO_LONG:
    if (g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_OVER_LENGTH), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) != ID_OK) {
      return;
    }
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
    }
    return;
  case CHARACTER_RENAME_PREVENTED_NAME:
    if (g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_PREVENTNAM), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) != ID_OK) {
      return;
    }
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
    }
    return;
  case CHARACTER_RENAME_FORBIDDEN_NAME:
    if (g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_FORBIDDEN), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) != ID_OK) {
      return;
    }
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
    }
    return;
  case CHARACTER_RENAME_UNKNOWN_FAILURE:
    if (g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_UNKOWN), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && g_windowMgr.changeNameWnd) {
      g_windowMgr.CloseWindow(WID_CHANGENAMEWND);
    }
    return;
  default:
    return;
  }
}

// OFFSET: 0x00D8E3A0
// FUNCTION: fn_22271
std::string GetMacAddress() {
  ULONG size = 0;
  IP_ADAPTER_INFO* adapter = nullptr;
  if (GetAdaptersInfo(nullptr, &size) == ERROR_BUFFER_OVERFLOW) {
    adapter = reinterpret_cast<IP_ADAPTER_INFO*>(new (std::nothrow) char[size]);
    memset(adapter, 0, size);
    GetAdaptersInfo(adapter, &size);
  }

  if (adapter == nullptr) {
    return OBFUSCATE_KEY("11-22-33-44-55-66", 0xFBD599E117C547C1ULL).Text();
  }

  char text[100];
  memset(text, 0, sizeof(text));
  _snprintf(
    text, sizeof(text), OBFUSCATE_KEY("%02X-%02X-%02X-%02X-%02X-%02X", 0x0F41EBBDA32D1B17ULL).Text(), adapter->Address[0], adapter->Address[1],
    adapter->Address[2], adapter->Address[3], adapter->Address[4], adapter->Address[5]
  );
  delete[] reinterpret_cast<char*>(adapter);
  return text;
}

// OFFSET: 0x00D8E700
// FUNCTION: fn_22272
int CLoginMode::GetMaxCharacterSlot() {
  if (this == nullptr) {
    return 0;
  }

  int maxSlot = -1;
  for (long long i = 0; i < 68; ++i) {
    if (this->characters[i].gid == 0) {
      break;
    }

    maxSlot = maxSlot >= this->characters[i].slot ? maxSlot : this->characters[i].slot;
  }

  return maxSlot;
}

// OFFSET: 0x00D8E770
// FUNCTION: fn_22273
const char* GetUserCountText(unsigned short userCount) {
  if (userCount <= 1000) {
    return LookupMessage(MSI_LITTLEUSER);
  }

  if (userCount <= 3000) {
    return LookupMessage(MSI_ALITTLEUSER);
  }

  if (userCount <= 6000) {
    return LookupMessage(MSI_NORMLEUSER);
  }

  if (userCount <= 10000) {
    return LookupMessage(MSI_MANYUSER);
  }

  return LookupMessage(MSI_VERYMANYUSER);
}

// OFFSET: 0x00D8E7E0
// FUNCTION: fn_48738
void CLoginMode::ReceiveAcceptDeleteCharacter() {
  CharacterInfo* remaining = new CharacterInfo[this->characterCount];
  for (long long i = 0, kept = 0; i < this->characterCount; ++i) {
    if (this->characters[i].slot != g_charInfo.slot) {
      memcpy_s(&remaining[kept], sizeof(CharacterInfo), &this->characters[i], sizeof(CharacterInfo));
      ++kept;
    }
  }
  --this->characterCount;
  --g_session.characterSlotState;
  memcpy_s(this->characters, sizeof(this->characters), remaining, this->characterCount * sizeof(CharacterInfo));
  delete[] remaining;
  this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
}

// OFFSET: 0x00D8E990
// FUNCTION: fn_22274
void CLoginMode::ReceiveCharacterSlots(const CharacterSlotsPacket* packet) {
  g_session.m_normalSlotCount = packet->normalSlots;
  g_session.m_premiumSlotCount = packet->premiumSlots;
  g_session.m_billingSlotCount = packet->billingSlots;
  g_session.m_validSlotCount = packet->validSlots;
  g_session.m_producibleSlotCount = packet->producibleSlots;

  SecureZeroMemory(this->characters, sizeof(this->characters));
  g_session.characterSlotState = 0;
  this->receivedCharacterCount = 0;
  this->receivedCharacterPages = 0;

  memcpy(&this->slotExtension, packet->extension, sizeof(this->slotExtension));
  this->slotExtension.code = htonl(this->slotExtension.code);
  this->slotExtension.time1 = htonl(this->slotExtension.time1);
  this->slotExtension.time2 = htonl(this->slotExtension.time2);
}

// OFFSET: 0x00D8EA40
// FUNCTION: fn_48739
void CLoginMode::ReceiveCharacterSlotCounts(const CharacterSlotCountsPacket* packet) {
  g_session.restrictedCharacterSlots = packet->counts[1];
  CharacterSlotsPacket slots;
  char* extension = slots.extension;
  slots.id = ID_HC_ACCEPT_ENTER2;
  slots.length = sizeof(CharacterSlotsPacket);
  slots.normalSlots = static_cast<unsigned char>(g_session.restrictedCharacterSlots + packet->counts[0]);
  slots.billingSlots = packet->counts[3];
  slots.premiumSlots = packet->counts[2];
  slots.validSlots = packet->counts[5];
  slots.producibleSlots = packet->counts[4];
  memcpy(extension, packet->extension, sizeof(slots.extension));
  this->ReceiveCharacterSlots(&slots);
}

// OFFSET: 0x00D8EAC0
// FUNCTION: fn_22275
void CLoginMode::ReceiveAcceptEnter(const AcceptEnterPacket* packet) {
  this->slotExtension = packet->extension;
  this->slotExtension.code = htonl(this->slotExtension.code);
  this->slotExtension.time1 = htonl(this->slotExtension.time1);
  this->slotExtension.time2 = htonl(this->slotExtension.time2);
  this->characterCount = (packet->length - offsetof(AcceptEnterPacket, characters)) / sizeof(CharacterInfo);
  const int remainder = (packet->length - offsetof(AcceptEnterPacket, characters)) % sizeof(CharacterInfo);
  memcpy_s(this->characters, sizeof(this->characters), packet->characters, this->characterCount * sizeof(CharacterInfo));
  if (remainder > 0) {
    char text[256];
    memset(text, 0, sizeof(text));
    const int count = this->characterCount;
    StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), CharacterInfo2SizeErrorFormat{}().Text(), count, sizeof(CharacterInfo));
    g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0);
  }

  g_session.characterSlotState = this->characterCount;
  for (int i = 0; i < this->characterCount; ++i) {
    char* mapName = this->characters[i].mapName;
    strncpy(mapName, g_session.GatName2RswName(mapName), strlen(mapName));
  }
}

// OFFSET: 0x00D8ECD0
// FUNCTION: fn_48740
void CLoginMode::ReceiveAcceptMakeCharacter(const CharacterInfo* info) {
  memcpy_s(&g_charInfo, sizeof(CharacterInfo), info, sizeof(CharacterInfo));
  memcpy_s(&this->characters[this->characterCount], sizeof(CharacterInfo), info, sizeof(CharacterInfo));
  char* mapName = this->characters[this->characterCount].mapName;
  StringFormat(mapName, sizeof(this->characters[this->characterCount].mapName), static_cast<std::size_t>(-1), "%s", g_session.GatName2RswName(mapName));
  ++this->characterCount;
  ++g_session.characterSlotState;
  this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
}

// OFFSET: 0x00D8EDC0
// FUNCTION: fn_22276
void CLoginMode::SubD8EDC0(int) {
}

// OFFSET: 0x00D8EDD0
// FUNCTION: fn_22277
void CLoginMode::ReceiveCharacterResult(const CharacterResultPacket* packet) {
  UIWindow* window = g_windowMgr.newSelectCharWnd;
  switch (packet->result) {
  case CHARACTER_RENAME_SUCCESS:
    g_windowMgr.Confirm(LookupMessage(MSI_CHANGE_NAME_SUCCESS), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    if (window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME_SUCCESS, 0, 0, 0);
    }
    break;
  case CHARACTER_RENAME_ALREADY_CHANGED:
    if (g_windowMgr.Confirm(LookupMessage(MSI_ALREADY_CHANGED_NAME), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    }
    break;
  case CHARACTER_RENAME_USER_NOT_REGISTERED:
    if (g_windowMgr.Confirm(LookupMessage(MSI_NOTREGISTED_USER), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    }
    break;
  case CHARACTER_RENAME_FAILED:
    if (g_windowMgr.Confirm(LookupMessage(MSI_CHANGE_NAME_FAILURE), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
    }
    break;
  case CHARACTER_RENAME_DUPLICATE_NAME:
    if (g_windowMgr.Confirm(LookupMessage(MSI_DUPLICATED_CHAR_NAME), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
    }
    break;
  case CHARACTER_RENAME_IN_GUILD:
    if (g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_BELONGS_TO_GUILD), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    }
    break;
  case CHARACTER_RENAME_IN_PARTY:
    if (g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_BELONGS_TO_PARTY), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    }
    break;
  case CHARACTER_RENAME_UNKNOWN_FAILURE:
    if (g_windowMgr.Confirm(LookupMessage(MSI_FAILED_RENAME_UNKOWN), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK && window) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    }
    break;
  }
}

// OFFSET: 0x00D8EFC0
// FUNCTION: fn_48741
void CLoginMode::ReceiveChangeCharacterSlot(const SecondPasswordStatePacket* packet) {
  switch (packet->result) {
  case 1:
    g_windowMgr.Confirm(LookupMessage(MSI_CHANGE_CHARACTER_SLOT_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  }
}

// OFFSET: 0x00D8F000
// FUNCTION: fn_48742
void CLoginMode::ReceiveChangeCharacterSlot2(const SecondPasswordStatePacket* packet) {
  switch (packet->result) {
  case 1:
    g_windowMgr.Confirm(LookupMessage(MSI_CHANGE_CHARACTER_SLOT_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  }
}

// OFFSET: 0x00D8F040
// FUNCTION: fn_22278
void CLoginMode::ReceiveCharacterPage(const CharacterPagePacket* packet) {
  const unsigned int count = (packet->length - offsetof(CharacterPagePacket, characters)) / sizeof(CharacterInfo);
  if ((packet->length - offsetof(CharacterPagePacket, characters)) % sizeof(CharacterInfo) != 0) {
    char text[256];
    memset(text, 0, sizeof(text));
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_KEY("CHARACTER_INFO2 size error!! CHARACTER_INFO2 size : %d", 0x0399459DAF454F0FULL).Text(),
      sizeof(CharacterInfo)
    );
    g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0);
    return;
  }

  const unsigned int total = this->receivedCharacterCount + count;
  if (total > 68) {
    char text[256];
    memset(text, 0, sizeof(text));
    StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_KEY("CHARACTER_INFO2 Cnt Over %d / %d", 0xD5A78DB38D8DAFABULL).Text(), total, 68);
    g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0);
    return;
  }

  memcpy_s(
    &this->characters[this->receivedCharacterCount], sizeof(this->characters) - this->receivedCharacterCount * sizeof(CharacterInfo), packet->characters,
    count * sizeof(CharacterInfo)
  );
  __time32_t now;
  _time32(&now);
  for (int i = 0; i < static_cast<int>(count); ++i) {
    if (this->characters[this->receivedCharacterCount + i].sex == 99) {
      this->characters[this->receivedCharacterCount + i].sex = static_cast<unsigned char>(g_session.m_sex);
    }
    if (this->characters[this->receivedCharacterCount + i].deleteDate != 0) {
      this->characters[this->receivedCharacterCount + i].deleteDate += now;
    }
    CharacterInfo& character = this->characters[this->receivedCharacterCount + i];
    this->characters[this->receivedCharacterCount + i].bodyStyle =
      static_cast<std::int16_t>(g_session.GetBodyStyle(character.job, character.bodyStyle, character.bodyCostume));
  }

  this->receivedCharacterCount += count;
  if (count != 3) {
    this->characterCount = this->receivedCharacterCount;
    g_session.characterSlotState = this->receivedCharacterCount;
    this->receivedCharacterCount = 0;
    this->characterDeleted = false;
    for (long long i = 0; i < this->characterCount; ++i) {
      char* mapName = this->characters[i].mapName;
      StringFormat(mapName, sizeof(this->characters[i].mapName), static_cast<std::size_t>(-1), "%s", g_session.GatName2RswName(mapName));
    }
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
  }
}

// OFFSET: 0x00D8F560
// FUNCTION: fn_22279
void CLoginMode::SubD8F560(int) {
}

// OFFSET: 0x00D8F570
// FUNCTION: fn_48743
void CLoginMode::ReceiveValidCharacterName(const ShortResultPacket* packet) {
  if (packet->result != 0) {
    char text[300];
    sprintf(text, LookupMessage(MSI_CONFIRM_TO_CHANGE_NAME), g_session.m_renameName);
    if (g_windowMgr.Confirm(text, MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
      ChangeCharacterNamePacket request;
      request.id = ID_CH_REQ_CHANGE_CHARNAME;
      request.gid = g_session.m_renameGid;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(request.id), &request);
      return;
    }
  } else if (g_windowMgr.Confirm(LookupMessage(MSI_CHARACTER_NAME_ALREADY_EXISTS), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) != ID_OK) {
    return;
  }

  if (UIWindow* window = g_windowMgr.newSelectCharWnd) {
    window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
  }
}

// OFFSET: 0x00D8F6A0
// FUNCTION: fn_48744
void CLoginMode::ReceiveAvailableSecondPassword(const SecondPasswordResultPacket* packet) {
  switch (packet->result) {
  case SECOND_PASSWORD_TOGGLE_SUCCESS:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWDRD_AVAILABLE_SUCCESS), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    g_windowMgr.newSelectCharWnd->DisableButtonById(SELECTCHAR_BUTTON_CHECK_SECOND_PASSWORD);
    break;
  case SECOND_PASSWORD_TOGGLE_FAILED:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWDRD_AVAILABLE_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  }
}

// OFFSET: 0x00D8F760
// FUNCTION: fn_48745
void CLoginMode::ReceiveBlockedCharacters(const BlockedCharacterPacket* packet) {
  BlockedCharacter* blocked = g_session.m_blockedCharacters;
  g_session.blockedCharacterCount = (packet->length - offsetof(BlockedCharacterPacket, characters)) / sizeof(BlockedCharacter);
  memset(blocked, 0, g_session.blockedCharacterCount * sizeof(BlockedCharacter));
  memcpy(blocked, packet->characters, g_session.blockedCharacterCount * sizeof(BlockedCharacter));
}

// OFFSET: 0x00D8F7C0
// FUNCTION: fn_48746
void CLoginMode::ReceiveCharacterNotSelected(const AcceptEnterNeoUnionPacket* packet) {
  this->slotExtension = packet->extension;
  this->slotExtension.code = htonl(this->slotExtension.code);
  this->slotExtension.time1 = htonl(this->slotExtension.time1);
  this->slotExtension.time2 = htonl(this->slotExtension.time2);
  this->characterCount = (packet->length - offsetof(AcceptEnterNeoUnionPacket, characters)) / sizeof(CharacterInfo);
  g_session.characterCount = this->characterCount;
  memcpy_s(
    this->characters,
    sizeof(this->characters),
    reinterpret_cast<const unsigned char*>(packet->characters) +
      (packet->length - offsetof(AcceptEnterNeoUnionPacket, characters)) % sizeof(CharacterInfo),
    this->characterCount * sizeof(CharacterInfo));
  this->pendingCursorType = LOGIN_STATE_SELECT_UNION_CHARACTER;
}

// OFFSET: 0x00D8F8E0
// FUNCTION: fn_22280
void CLoginMode::ReceiveCharacterList(const CharacterListPacket* packet) {
  this->characterCount = (packet->length - offsetof(CharacterListPacket, characters)) / sizeof(CharacterInfo);
  g_session.characterSlotState = this->characterCount;
  memcpy_s(this->characters, sizeof(this->characters), packet->characters, this->characterCount * sizeof(CharacterInfo));
  this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
}

// OFFSET: 0x00D8F9B0
// FUNCTION: fn_48648
void CLoginMode::ReceiveCharlistNotify(const unsigned char* data) {
  for (int i = 1; i <= reinterpret_cast<const IntValuePacket*>(data)->value; ++i) {
    PACKET_CH_CHARLIST_REQ request;
    request.id = ID_CH_CHARLIST_REQ;
    GetRagConnection().Send(sizeof(request), &request);
  }
}

// OFFSET: 0x00D8FA00
// FUNCTION: fn_22281
void CLoginMode::ReceiveDeleteCharacter(const CharacterDeletePacket* packet) {
  std::string message;
  switch (packet->result) {
  case CHARACTER_DELETE_UNKNOWN_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  case CHARACTER_DELETE_SUCCESS:
    this->characterDeleted = true;
    break;
  case CHARACTER_DELETE_CONFIGURATION_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_CONFIGURATION);
    break;
  case CHARACTER_DELETE_DATABASE_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_DATABASE);
    break;
  case CHARACTER_DELETE_DATE_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_DATE);
    break;
  case CHARACTER_DELETE_BIRTHDATE_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_BIRTH);
    break;
  case CHARACTER_DELETE_NAME_FAILURE:
    message = LookupMessage(MSI_CHR_DELETE_RESERVED_FAIL_CHARNAME);
    break;
  case CHARACTER_DELETE_EMAIL_FAILURE:
    message = LookupMessage(MSI_CANNOT_DELETE_CHARACTER_EMAIL);
    break;
  case CHARACTER_DELETE_PERSONAL_NUMBER_FAILURE:
    message = LookupMessage(MSI_CHR_DELETE_FAIL_CHN_TAREN_PERSONALNUMBER);
    break;
  default:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  }

  if (!message.empty()) {
    g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  }
  if (this->characterDeleted != true) {
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
  }
}

// OFFSET: 0x00D8FC80
// FUNCTION: fn_22282
void CLoginMode::ReceiveDeleteCancel(const CharacterDeletePacket* packet) {
  std::string message;
  switch (packet->result) {
  case CHARACTER_DELETE_CANCEL_UNKNOWN_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  case CHARACTER_DELETE_CANCEL_SUCCESS:
    for (int i = 0; i < this->characterCount; ++i) {
      if (this->characters[i].gid == packet->gid) {
        this->characters[i].deleteDate = 0;
        break;
      }
    }
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case CHARACTER_DELETE_CANCEL_DATABASE_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_DATABASE);
    break;
  default:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  }

  if (!message.empty()) {
    g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  }
}

// OFFSET: 0x00D8FE40
// FUNCTION: fn_22283
void CLoginMode::ReceiveDeleteReservation(const CharacterDeletePacket* packet) {
  std::string message;
  switch (packet->result) {
  case CHARACTER_DELETE_RESERVE_UNKNOWN_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  case CHARACTER_DELETE_RESERVE_SUCCESS:
    for (int i = 0; i < this->characterCount; ++i) {
      if (this->characters[i].gid == packet->gid) {
        __time32_t now;
        _time32(&now);
        this->characters[i].deleteDate = packet->remaining + now;
        break;
      }
    }
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case CHARACTER_DELETE_RESERVE_PENDING:
    break;
  case CHARACTER_DELETE_RESERVE_DATABASE_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_DATABASE);
    break;
  case CHARACTER_DELETE_RESERVE_GUILD_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_GUILD);
    break;
  case CHARACTER_DELETE_RESERVE_PARTY_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_PARTY);
    break;
  case CHARACTER_DELETE_RESERVE_ASSISTANT_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_ASSISTANT);
    break;
  case CHARACTER_DELETE_RESERVE_ZENYLOTTO_FAILURE:
    message = LookupMessage(MSI_RESULT_FAIL_ZENYLOTTO);
    break;
  default:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  }

  if (!message.empty()) {
    g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  }
}

// OFFSET: 0x00D900C0
// FUNCTION: fn_48747
void CLoginMode::ReceiveDeleteSecondPassword(const SecondPasswordResultPacket* packet) {
  g_session.m_loginAccountId = packet->accountId;
  switch (packet->result) {
  case SECOND_PASSWORD_TOGGLE_SUCCESS:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDEDITWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_DEL_SUCCESS), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case SECOND_PASSWORD_TOGGLE_FAILED:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDEDITWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_DEL_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  }
}

// OFFSET: 0x00D90170
// FUNCTION: fn_48748
void CLoginMode::ReceiveEditSecondPassword(const SecondPasswordResultPacket* packet) {
  g_session.m_loginAccountId = packet->accountId;
  switch (packet->result) {
  case SECOND_PASSWORD_EDIT_SUCCESS:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_SUCCESS), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case SECOND_PASSWORD_EDIT_FAILED:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case SECOND_PASSWORD_EDIT_PERSONAL_NUMBER:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_PERSONALNUM_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case SECOND_PASSWORD_EDIT_RESTRICTED:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_RESTRICT_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  }
}

// OFFSET: 0x00D90290
// FUNCTION: fn_48749
void CLoginMode::ReceiveMakeSecondPassword(const SecondPasswordResultPacket* packet) {
  g_session.m_loginAccountId = packet->accountId;
  switch (packet->result) {
  case SECOND_PASSWORD_MAKE_SUCCESS:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDEDITWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_MAKE_SUCCESS), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case SECOND_PASSWORD_MAKE_DUPLICATE:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDEDITWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_MAKE_DUPLICATED_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case SECOND_PASSWORD_MAKE_RESTRICTED:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDEDITWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_RESTRICT_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case SECOND_PASSWORD_MAKE_PERSONAL_NUMBER:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDEDITWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_PERSONALNUM_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case SECOND_PASSWORD_MAKE_FAILED:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDEDITWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_MAKE_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  }
}

// OFFSET: 0x00D903E0
// FUNCTION: fn_48750
void CLoginMode::ReceiveNotAvailableSecondPassword(const SecondPasswordResultPacket* packet) {
  g_session.m_loginAccountId = packet->accountId;
  switch (packet->result) {
  case SECOND_PASSWORD_TOGGLE_SUCCESS:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWDRD_NOT_AVAILABLE_SUCCESS), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    g_windowMgr.newSelectCharWnd->EnableButtonById(SELECTCHAR_BUTTON_CHECK_SECOND_PASSWORD);
    g_session.m_passwordWndMode = PASSWORDWND_MODE_PASSED;
    break;
  case SECOND_PASSWORD_TOGGLE_FAILED:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWDRD_NOT_AVAILABLE_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  }
}

// OFFSET: 0x00D904B0
// FUNCTION: fn_22284
void CLoginMode::ReceiveMapStates(const MapStatePacket* packet) {
  const int count = (packet->length - offsetof(MapStatePacket, states)) / sizeof(MapStateInfo);
  if ((packet->length - offsetof(MapStatePacket, states)) % sizeof(MapStateInfo) != 0) {
    constexpr std::array<char, 34> source = OBFUSCATE_SOURCE("mismatch MapState size(size = %d)", 0x792FFD1325418FB5ULL);
    char text[256];
    sprintf(text, OBFUSCATE_DECRYPT(0x792FFD1325418FB5ULL, source), sizeof(MapStateInfo));
    g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    return;
  }

  this->mapStates.clear();
  MapStateEntry entry;
  entry.index = -1;
  const MapStateInfo* state = packet->states;
  for (int i = 0; i < count; ++state, ++i) {
    if (state->state == 0) {
      entry.index = i;
      entry.data = state->data;
      this->mapStates.push_back(entry);
    }
  }

  if (this->mapStates.size() == 0) {
    g_windowMgr.Confirm(LookupMessage(MSI_NOT_EXIST_ENTRYMAP), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    return;
  }

  this->pendingCursorType = LOGIN_STATE_SELECT_MAP;
}

// OFFSET: 0x00D908C0
// FUNCTION: fn_48751
void CLoginMode::ReceiveRefuseDeleteCharacter(const ResultPacket* packet) {
  const char* message;
  switch (packet->result) {
  case CHARACTER_DELETE_REFUSE_INVALID_IDENTITY:
    message = LookupMessage(g_serviceType == ServiceKorea ? MSI_CANNOT_DELETE_CHARACTER_PEOPLE_REG_NUMBER : MSI_CANNOT_DELETE_CHARACTER_EMAIL);
    break;
  case CHARACTER_DELETE_REFUSE_INVALID_SLOT:
    message = LookupMessage(MSI_FR_ERR_DELCHAR_INVALID_SLOT);
    break;
  case CHARACTER_DELETE_REFUSE_FAILED:
    message = LookupMessage(MSI_RESULT_FAIL_CHAR_DELETE);
    break;
  default:
    message = LookupMessage(MSI_CANNOT_DELETE_CHARACTER);
    break;
  }
  g_windowMgr.Confirm(message, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
}

// OFFSET: 0x00D90940
// FUNCTION: fn_48752
void CLoginMode::ReceiveRefuseEnter(const ResultPacket* packet) {
  GetRagConnection().Close();
  int replace;
  int messageId;
  switch (packet->result) {
  case REFUSE_ENTER_ID_MISMATCH:
    replace = 1;
    messageId = MSI_ID_MISMATCH;
    break;
  case REFUSE_ENTER_OVER_CONNECT_USER:
    messageId = MSI_OVER_CONNECT_USER;
    replace = 0;
    break;
  case REFUSE_ENTER_RESTRICTED_MAKE_CHAR:
    g_windowMgr.Confirm(LookupMessage(MSI_BAN_THAI_GGT_RESTRICTED_MAKE_CHAR), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_SERVER;
    return;
  case REFUSE_ENTER_LIMIT_USER:
    g_windowMgr.Confirm(LookupMessage(MSI_LIMIT_USER_MSG), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_SERVER;
    return;
  case REFUSE_ENTER_ACCESS_DENIED:
  default:
    messageId = MSI_ACCESS_DENIED;
    replace = 0;
    break;
  }
  const char* message = LookupMessage(messageId);
  g_windowMgr.Confirm(message, MESSAGE_BOX_OK, true, replace, 0, "메시지", 280, 120, 0);
  g_charServerAccountIdPending = 0;
  this->pendingCursorType = LOGIN_STATE_LOGIN;
}

// OFFSET: 0x00D90AB0
// FUNCTION: fn_48753
void CLoginMode::ReceiveRefuseMakeCharacter(const ResultPacket* packet) {
  const char* message;
  switch (packet->result) {
  case CHARACTER_CREATE_NAME_EXISTS:
    message = LookupMessage(MSI_CHARACTER_NAME_ALREADY_EXISTS);
    break;
  case CHARACTER_CREATE_AGE_LIMIT:
    message = LookupMessage(MSI_LIMIT_AGE);
    break;
  case CHARACTER_CREATE_DELETE_LIMIT:
    message = LookupMessage(MSI_LIMIT_CHAR_DELETE);
    break;
  case CHARACTER_CREATE_PREMIUM_REQUIRED:
    message = LookupMessage(MSI_NEED_PREMIUM_SERVICE);
    break;
  case CHARACTER_CREATE_INVALID_SLOT:
    message = LookupMessage(MSI_FR_ERR_MKCHAR_INVALID_SLOT);
    break;
  case CHARACTER_CREATE_INVALID_NAME:
    message = LookupMessage(MSI_CHARACTERNAME_ERROR);
    break;
  default:
    message = LookupMessage(MSI_CHARACTER_CREATION_DENIED);
    break;
  }
  g_windowMgr.Confirm(message, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
}

// OFFSET: 0x00D90B70
// FUNCTION: fn_48754
void CLoginMode::ReceiveRefuseSelectCharacter(const ResultPacket* packet) {
  switch (packet->result) {
  case CHARACTER_SELECT_INVALID_SLOT:
    g_windowMgr.Confirm(LookupMessage(MSI_FR_INVALID_SLOT), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case CHARACTER_SELECT_INVALID_BASE_LEVEL:
    g_windowMgr.Confirm(LookupMessage(MSI_FR_BASELVL), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case CHARACTER_SELECT_INVALID_JOB_LEVEL:
    g_windowMgr.Confirm(LookupMessage(MSI_FR_INVALID_JOBLV), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case CHARACTER_SELECT_INVALID_JOB:
    g_windowMgr.Confirm(LookupMessage(MSI_FR_JOB), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case CHARACTER_SELECT_INVALID_MAP:
    g_windowMgr.Confirm(LookupMessage(MSI_FR_MAP), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case CHARACTER_SELECT_INVALID_ZENY:
    g_windowMgr.Confirm(LookupMessage(MSI_FR_INVALID_MONEY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  }
  if (GetRagConnection().NativeSocket() != INVALID_SOCKET) {
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
  } else {
    this->pendingCursorType = LOGIN_STATE_LOGIN;
  }
}

// OFFSET: 0x00D91700
// FUNCTION: fn_48755
void CLoginMode::ReceiveUpdateCharacterInfo(const CharacterInfo* info) {
  const int slot = info->slot;
  CharacterInfo* character = reinterpret_cast<CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, slot, 0, 0, 0));
  const bool found = character != nullptr;
  if (!found) {
    return;
  }
  if (found && character->gid == g_session.m_renameGid) {
    *character = *info;
    StringFormat(character->mapName, sizeof(character->mapName), static_cast<std::size_t>(-1), "%s", g_session.GatName2RswName(character->mapName));
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
  }
}

// OFFSET: 0x00D91780
// FUNCTION: fn_22288
void CLoginMode::SubD91780(int) {
}

// OFFSET: 0x00D97180
// FUNCTION: fn_22298
void CLoginMode::End() {
  g_soundMgr->EndSamples();
  ResourceMgr::Instance().ClearUnused();
  g_renderer->atlas.Clear();
  this->keycryptErrorInfo.clear();
}

// OFFSET: 0x00D975C0
// FUNCTION: fn_22301
void CLoginMode::OnUpdateEx(int value) {
  if (value == 0) {
    if (this->running == 0 || g_modalImmediate != 0) {
      return;
    }
  } else {
    GetRagConnection().UpdateStatus();
  }

  PumpApplicationMessages();
  this->PollNetworkStatus();
  this->SendKeepalive();
  g_mouse.Update();
  g_windowMgr.ProcessMouse();
  this->PollInput();
  if (this->running != 0) {
    this->CheckConnectionTimeout(this->cursorType);
    this->ExpireTooltip();
  }

  if (g_restoreSurfaces != 0) {
    g_restoreSurfaces = 0;
    GetRenderSystemHolder()->TestDevice();
    g_windowMgr.InvalidateAll();
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str())));
    g_windowMgr.SetBackgroundSurface(bitmap);
  }

  if (g_isAppActive == 0 && GetRenderSystemHolder()->IsWindowed()) {
    return;
  }

  if (ShouldRenderFrame()) {
    g_renderer->ClearDepth(1);
    g_windowMgr.UpdateFrameWindows();
    if (g_serviceType == ServiceKorea || g_serviceType == ServiceTaiwan || g_serviceType == ServiceMalaysia || g_serviceType == ServiceSingapore ||
        g_serviceType == ServiceChina || g_serviceType == ServiceGermany || g_serviceType == ServiceAmerica || g_serviceType == ServiceIndia ||
        g_serviceType == ServiceBrazil || g_serviceType == ServiceThai || g_serviceType == ServicePhilippine || g_serviceType == ServiceRussia ||
        g_serviceType == ServiceEu) {
      g_windowMgr.DrawLoginOverlay();
      if (this->cursorType == LOGIN_STATE_WARNING) {
        g_windowMgr.DrawCenteredBackground();
      }
    } else {
      g_windowMgr.DrawCenteredBackground();
    }
    g_windowMgr.DrawWindows();
    this->DrawCursor();
    this->DrawFadeIn();
    if (g_renderer->Draw()) {
      g_renderer->Present(1);
    }
  }

  this->TakeScreenshot();
}

// OFFSET: 0x00D97780
// FUNCTION: fn_22302
void CLoginMode::CheckConnectionTimeout(int value) {
  const int timeout = g_serviceType == ServiceThai || g_serviceType == ServicePhilippine ? 0x1D4C0 : 0x3A98;

  switch (value) {
  case LOGIN_STATE_CONNECT_ACCOUNT_SERVER:
    if (static_cast<int>(timeGetTime()) > this->otpStarted + timeout) {
      this->SendMsg(LMM_DISCONNECT_ACSVR, 0, 0, 0, 0);
    }
    if (g_serviceType == ServiceThai || g_serviceType == ServicePhilippine) {
      if (static_cast<int>(timeGetTime()) > this->otpStarted + 0x3A98) {
        if (this->waitWnd == nullptr) {
          this->waitWnd = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
          if (this->waitWnd == nullptr) {
            break;
          }
        }
        this->waitWnd->SendMsg(nullptr, UM_ENABLE_CANCEL, 0, 0, 0, 0);
        this->waitWnd->Invalidate();
      }
    }
    break;
  case LOGIN_STATE_CONNECT_CHARACTER_SERVER:
    if (static_cast<int>(timeGetTime()) > this->otpStarted + 0x13880) {
      GetRagConnection().Close();
      if (
        g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0) !=
        ID_CONNECTION_FAILED_UNUSED_269
      ) {
        this->otpStarted = timeGetTime();
        g_charServerAccountIdPending = 0;
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
    }
    break;
  case LOGIN_STATE_CONNECT_ZONE_SERVER:
    if (static_cast<int>(timeGetTime()) > this->otpStarted + 0x3A98) {
      GetRagConnection().Close();
      if (
        g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0) !=
        ID_CONNECTION_FAILED_UNUSED_269
      ) {
        this->otpStarted = timeGetTime();
        g_charServerAccountIdPending = 0;
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
    }
    break;
  case LOGIN_STATE_SELECT_SERVER:
    if (static_cast<int>(timeGetTime()) > this->otpStarted + 0x3A98) {
      GetRagConnection().Close();
      if (
        g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0) !=
        ID_CONNECTION_FAILED_UNUSED_269
      ) {
        g_modeMgr.Quit();
      }
    }
    break;
  case LOGIN_STATE_CONNECT_AGENCY:
    if (this->otpPending == true) {
      if (static_cast<int>(timeGetTime()) >= this->otpStarted + 0xEA60) {
        GetRagConnection().Close();
        if (this->loginResponseReceived == true && this->otpPending == true) {
          this->otpTimedOut = true;
          if (g_windowMgr.HasModalWindow() != true) {
            if (g_windowMgr.Confirm(LookupMessage(MSI_INPUT_TIME_EXCEEDED_SIGN_IN_AGAIN), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0) == ID_OK) {
              this->otpPending = false;
              this->otpTimedOut = false;
              this->loginResponseReceived = false;
              this->otpStarted = timeGetTime();
              this->pendingCursorType = LOGIN_STATE_LOGIN;
            }
          }
        }
      }
    } else {
      if (static_cast<int>(timeGetTime()) > this->otpStarted + 0x13880) {
        GetRagConnection().Close();
        if (this->loginResponseReceived == false) {
          if (g_windowMgr.Confirm(LookupMessage(MSI_REFUSE_RETRY_CONNECT_TC), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0) == ID_OK) {
            this->loginResponseReceived = false;
            this->otpStarted = timeGetTime();
            this->pendingCursorType = LOGIN_STATE_LOGIN;
          }
        }
      }
    }
    break;
  default:
    break;
  }
}

// OFFSET: 0x00D97B20
// FUNCTION: fn_22303
void CLoginMode::SubD97B20(int) {
}

// OFFSET: 0x00D97D30
// FUNCTION: fn_22305
void CLoginMode::Update() {
  PumpApplicationMessages();
  this->PollNetworkStatus();
  this->SendKeepalive();
  g_mouse.Update();
  g_windowMgr.ProcessMouse();
  this->PollInput();
  if (this->running != 0) {
    this->CheckConnectionTimeout(this->cursorType);
    this->ExpireTooltip();
  }

  g_timeScheduler->Process();
  g_asyncWorkMgr->Update(1000);
  g_ggHashMgr->VerifyPendingFiles();
  if (g_session.m_launchPassCommandLine) {
    g_stoveMgr->RunCallback();
  }

  if (g_restoreSurfaces != 0) {
    g_restoreSurfaces = 0;
    GetRenderSystemHolder()->TestDevice();
    g_windowMgr.InvalidateAll();
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str())));
    g_windowMgr.SetBackgroundSurface(bitmap);
  }

  if (g_isAppActive == 0 && GetRenderSystemHolder()->IsWindowed()) {
    return;
  }

  if (ShouldRenderFrame()) {
    g_renderer->ClearDepth(1);
    g_windowMgr.UpdateFrameWindows();
    if (g_serviceType == ServiceKorea || g_serviceType == ServiceTaiwan || g_serviceType == ServiceMalaysia || g_serviceType == ServiceSingapore ||
        g_serviceType == ServiceChina || g_serviceType == ServiceGermany || g_serviceType == ServiceAmerica || g_serviceType == ServiceIndia ||
        g_serviceType == ServiceBrazil || g_serviceType == ServiceThai || g_serviceType == ServicePhilippine || g_serviceType == ServiceRussia ||
        g_serviceType == ServiceEu || g_serviceType == ServiceVietnam) {
      g_windowMgr.DrawLoginOverlay();
      if (this->cursorType == LOGIN_STATE_WARNING) {
        g_windowMgr.DrawCenteredBackground();
      }
    } else {
      g_windowMgr.DrawCenteredBackground();
    }
    g_windowMgr.DrawWindows();
    this->DrawCursor();
    this->DrawFadeIn();
    g_renderer->Draw();
    g_renderer->Present(1);
  }

  this->TakeScreenshot();
}

// OFFSET: 0x00D97EF0
// FUNCTION: fn_22306
void CLoginMode::SubD97EF0(int) {
}

// OFFSET: 0x00D97F00
// FUNCTION: fn_22307
void CLoginMode::SubD97F00(int) {
}

// OFFSET: 0x00D97F10
// FUNCTION: fn_22308
void CLoginMode::OpenAccountRegistration() {
  switch (g_serviceType) {
  case ServiceKorea:
    if (g_session.m_channelCopId == CHANNEL_COP_HANGAME) {
      const char* url = LookupMessage(MSI_SETTLE_WEB_URL_HANGAME);
      ShellExecuteA(hWnd, []() {
          constexpr auto crypted = OBFUSCATE_SOURCE("open", 0xCFF3899D95AF355FULL);
          constexpr std::array<char, sizeof(crypted.data)> source = crypted;
          thread_local EncryptedName<sizeof(source), 0xCFF3899D95AF355FULL> name(source);
          return name.Text();
      }(), url, nullptr, nullptr, SW_SHOWNORMAL);
    } else {
      const char* url = LookupMessage(MSI_SETTLE_WEB_URL);
      ShellExecuteA(hWnd, []() {
          constexpr auto crypted = OBFUSCATE_SOURCE("open", 0xE52DF30DCBAF7125ULL);
          constexpr std::array<char, sizeof(crypted.data)> source = crypted;
          thread_local EncryptedName<sizeof(source), 0xE52DF30DCBAF7125ULL> name(source);
          return name.Text();
      }(), url, nullptr, nullptr, SW_SHOWNORMAL);
    }
    break;
  case ServiceAmerica: {
    constexpr std::array<char, 61> urlSource = OBFUSCATE_SOURCE("https://iro.ragnarokonline.com/member/memberjoin1.asp?mNum=1", 0x13E33FA1A591AB67ULL);
    const char* file = OBFUSCATE_DECRYPT(0x13E33FA1A591AB67ULL, urlSource);
      ShellExecuteA(hWnd, []() {
        constexpr auto crypted = OBFUSCATE_SOURCE("open", 0x17A9E5BF39AD4737ULL);
        constexpr std::array<char, sizeof(crypted.data)> source = crypted;
        thread_local EncryptedName<sizeof(source), 0x17A9E5BF39AD4737ULL> name(source);
        return name.Text();
    }(), file, nullptr, nullptr, SW_SHOWNORMAL);
    break;
  }
  case ServiceJapan:
    break;
  case ServiceChina: {
    const char* file = OBFUSCATE_KEY("http://t.kunlun.com/?act=voucher.main&cid=1000&pid=61", 0x9949BFD527532943ULL).Text();
    ShellExecuteA(hWnd, OBFUSCATE_KEY("open", 0xCD8F077123FB7D6FULL).Text(), file, nullptr, nullptr, SW_SHOWNORMAL);
    break;
  }
  default: {
    const char* url = LookupMessage(MSI_SETTLE_WEB_URL);
    ShellExecuteA(hWnd, OBFUSCATE_KEY("open", 0xC517FB932D95BB6DULL).Text(), url, nullptr, nullptr, SW_SHOWNORMAL);
    break;
  }
  }
}

// OFFSET: 0x00D92D90
// FUNCTION: fn_22294
void __stdcall nullsub_486(int) {
}

// OFFSET: 0x00D92DA0
// FUNCTION: fn_22295
void CLoginMode::ReceiveRefuseLogin(const RefuseLoginPacket* packet) {
  char text[260];
  memset(text, 0, sizeof(text));
  StringFormat(
    text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0x891B232D09451965ULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x891B232D09451965ULL)),
    LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_UNKNOWN)
  );

  switch (packet->result) {
  case TAREN_LOGIN_ACCOUNT_NOT_FOUND:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0x758F1D0B4F7705B9ULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x758F1D0B4F7705B9ULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_ACCOUNT_NOTEXIST)
    );
    break;
  case TAREN_LOGIN_INVALID_PASSWORD:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0x35E5656B5DEDCD75ULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x35E5656B5DEDCD75ULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_PASSWORD)
    );
    break;
  case TAREN_LOGIN_INVALID_IP:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0x4941FD9F21BBB9FDULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x4941FD9F21BBB9FDULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_IP)
    );
    break;
  case TAREN_LOGIN_INVALID_PERSONAL_NUMBER:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0xE7978FB5A94DD7FDULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0xE7978FB5A94DD7FDULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_PERSONALNUMBER)
    );
    break;
  case TAREN_LOGIN_ACCOUNT_BLOCKED:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0xB7FD8F670FC7B96BULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0xB7FD8F670FC7B96BULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_ACCOUNT_BLOCK)
    );
    break;
  case TAREN_LOGIN_SYSTEM_FAILURE:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0x39FF7FB50DEB998FULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x39FF7FB50DEB998FULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM)
    );
    break;
  case TAREN_LOGIN_NOT_ACTIVATED:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0x2FE993D1DDE1F197ULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x2FE993D1DDE1F197ULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_NOTACTIVATED)
    );
    break;
  case TAREN_LOGIN_BLOCKED_UNTIL: {
    char blockDate[21] = "";
    memcpy_s(blockDate, 20, packet->blockDate, 20);
    StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), LookupMessage(MSI_LOGIN_REFUSE_BLOCKED_UNTIL), blockDate);
    break;
  }
  case TAREN_LOGIN_UNKNOWN_8:
  case TAREN_LOGIN_UNKNOWN_100:
  case TAREN_LOGIN_UNKNOWN_102:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0xAD075B8DB599F1CDULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0xAD075B8DB599F1CDULL)),
      LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_UNKNOWN)
    );
    break;
  case TAREN_LOGIN_TEENAGER_BLOCKED:
    StringFormat(
      text, sizeof(text), static_cast<std::size_t>(-1), OBFUSCATE_DECRYPT(0x2F8B0F37118D157FULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x2F8B0F37118D157FULL)),
      LookupMessage(MSI_BAN_TEENAGER)
    );
    break;
  default:
    break;
  }

  GetRagConnection().Close();
  const int result = packet->result;
  constexpr std::array<char, 7> source = OBFUSCATE_SOURCE("%s(%d)", 0x050505679903579BULL);
  g_windowMgr.Confirm(FormatString(OBFUSCATE_DECRYPT(0x050505679903579BULL, source), text, result), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  g_charServerAccountIdPending = 0;
  this->pendingCursorType = LOGIN_STATE_LOGIN;
}

// OFFSET: 0x00D93800
// FUNCTION: fn_48756
void CLoginMode::ReceiveTarenRefuseLogin(const ResultPacket* packet) {
  int message = 0xC82;
  switch (packet->result) {
  case TAREN_LOGIN_ACCOUNT_NOT_FOUND:
    message = MSI_TAREN_LOGINREFUSE_FAIL_ACCOUNT_NOTEXIST;
    break;
  case TAREN_LOGIN_INVALID_PASSWORD:
    message = MSI_TAREN_LOGINREFUSE_FAIL_PASSWORD;
    break;
  case TAREN_LOGIN_INVALID_IP:
    message = MSI_TAREN_LOGINREFUSE_FAIL_IP;
    break;
  case TAREN_LOGIN_INVALID_PERSONAL_NUMBER:
    message = MSI_TAREN_LOGINREFUSE_FAIL_PERSONALNUMBER;
    break;
  case TAREN_LOGIN_ACCOUNT_BLOCKED:
    message = MSI_TAREN_LOGINREFUSE_FAIL_ACCOUNT_BLOCK;
    break;
  case TAREN_LOGIN_SYSTEM_FAILURE:
    message = MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM;
    break;
  case TAREN_LOGIN_NOT_ACTIVATED:
    message = MSI_TAREN_LOGINREFUSE_FAIL_NOTACTIVATED;
    break;
  case TAREN_LOGIN_TEENAGER_BLOCKED:
    message = MSI_BAN_TEENAGER;
    break;
  }
  GetRagConnection().Close();
  const int code = packet->result;
  const char* text = LookupMessage(message);
  g_windowMgr.Confirm(FormatString(OBFUSCATE_KEY("%s(%d)", 0xDD3913D5D7F97BE1ULL).Text(), text, code), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  g_charServerAccountIdPending = 0;
  this->pendingCursorType = LOGIN_STATE_LOGIN;
}

// OFFSET: 0x00D939D0
// FUNCTION: fn_48757
void CLoginMode::ReceiveRefuseLogin3(const LoginErrorTimePacket* packet) {
  if (packet->code != REFUSE_WARNING) {
    GetRagConnection().Close();
  }
  this->remainingLoginSeconds = packet->remaining;
  this->ShowLoginError(packet->code, reinterpret_cast<int>(""));
}

// OFFSET: 0x00D93A10
// FUNCTION: fn_48758
void CLoginMode::ReceiveRefuseLoginEx(const LoginErrorCodePacket* packet) {
  const std::string text(packet->text, packet->text + sizeof(packet->text));
  this->ShowLoginError(packet->code, reinterpret_cast<int>(text.c_str()));
}

// OFFSET: 0x00D93B10
// FUNCTION: fn_22296
void __stdcall nullsub_487(int) {
}

// OFFSET: 0x00D9A230
// FUNCTION: fn_22310
void PreloadLoginSprites() {
  g_session.PreloadCommonSprites();
}

// OFFSET: 0x00D9A240
// FUNCTION: fn_48759
void CLoginMode::ReceiveAckEncryption(const unsigned char* packet) {
  ShowErrorDialog(
    [] {
      constexpr auto crypted = OBFUSCATE_SOURCE("No Packet Encryption !!!", 0xB195637DAFCB0D59ULL);
      constexpr std::array<char, sizeof(crypted.data)> source = crypted;
      constexpr std::array<char, sizeof(source)> text = source;
      thread_local EncryptedName<sizeof(text), 0xB195637DAFCB0D59ULL> name(text);
      return name.Text();
    }(),
    0
  );
}

// OFFSET: 0x00D9CDC0
// FUNCTION: fn_51837
void SendUdp(const char* host, unsigned short port, const char* data, int size) {
  const SOCKET udp = socket(AF_INET, SOCK_DGRAM, 0);
  if (udp != INVALID_SOCKET) {
    hostent* resolved = gethostbyname(host);
    if (resolved) {
      sockaddr_in address;
      address.sin_family = AF_INET;
      address.sin_addr = *reinterpret_cast<in_addr*>(resolved->h_addr_list[0]);
      address.sin_port = htons(port);
      sendto(udp, data, size, 0, reinterpret_cast<sockaddr*>(&address), sizeof(address));
    }

    closesocket(udp);
  }
}

// OFFSET: 0x00D9B6B0
// FUNCTION: fn_52311
int CLoginMode::SendKeycryptErrorInfo() {
  if (this->keycryptErrorInfo.empty() || g_session.m_aid == 0) {
    return 0;
  }

  char message[4096];
  char* end = message;
  _itoa(g_session.m_aid, end, 10);
  std::strcat(end, OBFUSCATE_TEXT("\n", 0x5DE7712FAB613F75ULL));
  end += std::strlen(end);
  std::memcpy(end, this->keycryptErrorInfo.c_str(), this->keycryptErrorInfo.size() + 1);
  end += this->keycryptErrorInfo.size() + 1;
  SendUdp(OBFUSCATE_TEXT("nplog.ragnarok.co.id", 0x81F58DED5D470D01ULL), 6001, message, end - message);
  return 1;
}

// OFFSET: 0x00D8DB90
// FUNCTION: fn_52312
void CLoginMode::ConnectAccountServer() {
  ConnectionEndpoint endpoint;
  std::strcpy(endpoint.address, g_serviceHost);
  endpoint.port = std::atoi(g_servicePort);
  StringFormat(endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1), "%s", g_serviceOverrideKey);
  if (g_serviceMode == ServerStage) {
    switch (g_serviceType) {
    case ServiceThai:
      SecureZeroMemory(&endpoint, sizeof(endpoint));
      if (g_session.GetOption(SESSION_OPTION_COMMANDLINE_1ROC1) == 1) {
        StringFormat(
          endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1),
          OBFUSCATE_TEXT("thro-zone01c.gnjoy.in.th:50001", 0xDB27CB557D038759ULL)
        );
      } else {
        StringFormat(
          endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1),
          OBFUSCATE_TEXT("thro-zone-t1.gnjoy.in.th:50001", 0x3FA3AFA7035DE3FFULL)
        );
      }
      break;
    case ServiceAmerica:
      SecureZeroMemory(&endpoint, sizeof(endpoint));
      if (g_session.GetOption(SESSION_OPTION_COMMANDLINE_1ROC1) == 1) {
        StringFormat(endpoint.address, sizeof(endpoint.address), static_cast<std::size_t>(-1), OBFUSCATE_TEXT("128.241.92.211", 0x87E3D1C50D572DEFULL));
        endpoint.port = 6800;
      } else {
        StringFormat(endpoint.address, sizeof(endpoint.address), static_cast<std::size_t>(-1), OBFUSCATE_TEXT("128.241.92.212", 0x51BB39B763BBBD8DULL));
        endpoint.port = 6800;
      }
      break;
    case ServiceIndonesia:
      SecureZeroMemory(&endpoint, sizeof(endpoint));
      StringFormat(endpoint.address, sizeof(endpoint.address), static_cast<std::size_t>(-1), OBFUSCATE_TEXT("202.93.25.104", 0xADC51BF9C98B413DULL));
      endpoint.port = 6900;
      break;
    }
  }

  this->connectionReady = GetRagConnection().Connect(endpoint);
}

// OFFSET: 0x00D9CE50
// FUNCTION: fn_51840
void CLoginMode::SetKeycryptErrorInfo(const char* text) {
  this->keycryptErrorInfo = text;
}

// OFFSET: 0x00D9CEF0
// FUNCTION: fn_51836
char* CLoginMode::MakeTickText(char* output, int length) {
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

// OFFSET: 0x00D9CFB0
// FUNCTION: fn_51402
bool CLoginMode::SetSessionFlag(int value) {
  g_session.SetFlag(value);
  return true;
}

// OFFSET: 0x00D9CFD0
// FUNCTION: fn_22315
void CLoginMode::ReceiveLoginErrorDetail(const LoginErrorDetailPacket* packet) {
  this->loginResponseReceived = true;
  std::string message("");
  switch (packet->error) {
  case LOGIN_ERROR_CONNECT_ACCOUNT_SERVER: {
    const std::size_t length = packet->length - offsetof(LoginErrorDetailPacket, text);
    SecureZeroMemory(g_session.m_loginToken, sizeof(g_session.m_loginToken));
    memcpy_s(g_session.m_loginToken, sizeof(g_session.m_loginToken), packet->text, std::min<std::size_t>(sizeof(g_session.m_loginToken), length));
    GetRagConnection().Close();
    g_modeMgr.currentMode->SendMsg(LMM_CONNECT_TO_ACSVR, 0, 0, 0, 0);
    break;
  }
  case LOGIN_ERROR_OTP_REQUIRED:
    if (g_windowMgr.LookupWindow(WID_LOGINOTPWND)) {
      g_windowMgr.CloseWindow(WID_LOGINOTPWND);
    }
    g_windowMgr.EnsureWindow(WID_LOGINOTPWND);
    this->otpPending = true;
    this->otpStarted = timeGetTime();
    break;
  case LOGIN_ERROR_OTP_FAILED:
    message = LookupMessage(MSI_OTP_FAILED);
    break;
  case LOGIN_ERROR_INCORRECT_PASSWORD:
    message = LookupMessage(MSI_INCORRECT_PASSWORD);
    break;
  case LOGIN_ERROR_SERVICE_CHECKING:
    message = LookupMessage(MSI_FAIL_SERVICE_CHECKING_ERROR);
    break;
  case LOGIN_ERROR_FORCED_WEB_LOGIN: {
    ShowErrorDialog(LookupMessage(MSI_FORCED_WEB_LOGIN), 0);
    const char* parametersText = OBFUSCATE_KEY("http://ro.gnjoy.com/", 0x8783C33941E15117ULL).Text();
    const char* fileText = OBFUSCATE_KEY("http://ro.gnjoy.com/", 0x1767DDE18D779D8BULL).Text();
    ShellExecuteA(nullptr, OBFUSCATE_KEY("OPEN", 0xC1BB8111EDD183E1ULL).Text(), fileText, parametersText, nullptr, SW_SHOW);
    g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
    return;
  }
  case LOGIN_ERROR_CANNOT_LOGIN:
    message = LookupMessage(MSI_RESULT_FAIL_CANNOT_LOGIN);
    break;
  default:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  }

  if (!message.empty()) {
    const int error = packet->error;
    message += FormatOwnedString(OBFUSCATE_KEY("(%d)", 0x271B45771F83DD9FULL).Text(), error);
    message += FormatOwnedString(OBFUSCATE_KEY(" [%s]", 0xC70319B5EB61598FULL).Text(), packet->detail);
    g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_RESTART_LINK, true, true, 0, "메시지", 280, 120, 0);
    if (this->otpTimedOut != true) {
      if (error == LOGIN_ERROR_OTP_FAILED) {
        this->otpStarted = timeGetTime();
        if (g_windowMgr.LookupWindow(WID_LOGINOTPWND)) {
          g_windowMgr.CloseWindow(WID_LOGINOTPWND);
        }
        g_windowMgr.EnsureWindow(WID_LOGINOTPWND);
      } else {
        if (g_windowMgr.LookupWindow(WID_LOGINOTPWND)) {
          g_windowMgr.CloseWindow(WID_LOGINOTPWND);
        }
        this->loginResponseReceived = false;
        this->otpPending = false;
        GetRagConnection().Close();
        this->otpStarted = timeGetTime();
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
    }
  }
}

// OFFSET: 0x00D9D730
// FUNCTION: fn_22316
void CLoginMode::ReceiveLoginError(const LoginErrorPacket* packet) {
  this->loginResponseReceived = true;
  std::string message("");
  switch (packet->error) {
  case LOGIN_ERROR_CONNECT_ACCOUNT_SERVER: {
    const std::size_t length = packet->length - offsetof(LoginErrorPacket, text);
    SecureZeroMemory(g_session.m_loginToken, sizeof(g_session.m_loginToken));
    memcpy_s(g_session.m_loginToken, sizeof(g_session.m_loginToken), packet->text, std::min<std::size_t>(sizeof(g_session.m_loginToken), length));
    GetRagConnection().Close();
    g_modeMgr.currentMode->SendMsg(LMM_CONNECT_TO_ACSVR, 0, 0, 0, 0);
    break;
  }
  case LOGIN_ERROR_OTP_REQUIRED:
    if (g_windowMgr.LookupWindow(WID_LOGINOTPWND)) {
      g_windowMgr.CloseWindow(WID_LOGINOTPWND);
    }
    g_windowMgr.EnsureWindow(WID_LOGINOTPWND);
    this->otpPending = true;
    this->otpStarted = timeGetTime();
    break;
  case LOGIN_ERROR_OTP_FAILED:
    message = LookupMessage(MSI_OTP_FAILED);
    break;
  case LOGIN_ERROR_INCORRECT_PASSWORD:
    message = LookupMessage(MSI_INCORRECT_PASSWORD);
    break;
  case LOGIN_ERROR_SERVICE_CHECKING:
    message = LookupMessage(MSI_FAIL_SERVICE_CHECKING_ERROR);
    break;
  case LOGIN_ERROR_RETRY_CONNECT:
    message = LookupMessage(MSI_REFUSE_RETRY_CONNECT_TC);
    break;
  default:
    message = LookupMessage(MSI_RESULT_FAIL_UNKNOWN);
    break;
  }

  if (!message.empty()) {
    const int error = packet->error;
    const char* caption;
    bool protect;
    if (error == LOGIN_ERROR_RETRY_CONNECT) {
      caption = OBFUSCATE_KEY("메세지", 0x75ADC57D87EFBD8FULL).Text();
      protect = true;
    } else {
      message += FormatOwnedString(OBFUSCATE_KEY("(%d)", 0xD1413DBB01CD8B51ULL).Text(), error);
      caption = "메시지";
      protect = false;
    }
    g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_RESTART_LINK, true, true, 0, caption, 280, 120, protect);
    if (this->otpTimedOut != true) {
      if (error == LOGIN_ERROR_OTP_FAILED) {
        this->otpStarted = timeGetTime();
        if (g_windowMgr.LookupWindow(WID_LOGINOTPWND)) {
          g_windowMgr.CloseWindow(WID_LOGINOTPWND);
        }
        g_windowMgr.EnsureWindow(WID_LOGINOTPWND);
      } else {
        if (g_windowMgr.LookupWindow(WID_LOGINOTPWND)) {
          g_windowMgr.CloseWindow(WID_LOGINOTPWND);
        }
        this->loginResponseReceived = false;
        this->otpPending = false;
        GetRagConnection().Close();
        this->otpStarted = timeGetTime();
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
    }
  }
}

// OFFSET: 0x00D9E170
// FUNCTION: fn_22319
void CLoginMode::SubD9E170(int) {
}

// GLOBAL: gl_24602
int g_modalImmediate;

// OFFSET: 0x00D9E180
// FUNCTION: fn_48760
void CLoginMode::ReceiveExtendInventorySize(const ShortResultPacket* packet) {
  if (100 >= packet->result) {
    g_session.extraInventorySlots = packet->result;
  }
}

// OFFSET: 0x00D9E1A0
// FUNCTION: fn_48761
void CLoginMode::ReceiveRecoverOverweightPenalty(const IntValuePacket* packet) {
  g_session.m_overweightThresholdPercent = packet->value > 0 ? packet->value : g_session.m_overweightThresholdPercent;
}

// OFFSET: 0x00D9E1C0
// FUNCTION: fn_48762
void CLoginMode::ReceiveRefuseZoneEnter(const unsigned char* packet) {
  g_windowMgr.Confirm(LookupMessage(MSI_ACCESS_DENIED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  GetRagConnection().Close();
  g_charServerAccountIdPending = 0;
  this->pendingCursorType = LOGIN_STATE_LOGIN;
}

// OFFSET: 0x00D97B30
// FUNCTION: fn_22304
int CLoginMode::Run() {
  while (this->running) {
    if (g_modalImmediate) {
      break;
    }

    if (!g_windowMgr.HasModalWindow()) {
      if (this->pendingCursorType != -1) {
        this->cursorType = this->pendingCursorType;
        this->cursorFrame = 0;
        this->pendingCursorType = -1;
        this->OnChangeState(this->cursorType);
      }
    }

    if (static_cast<unsigned char>(g_nProtectGameGuardMgr->HasError())) {
      GetRagConnection().Close();
      g_modeMgr.Quit();
      std::string message = g_nProtectGameGuardMgr->ErrorMessage();
      if (!message.empty()) {
        constexpr std::array<char, 19> source = OBFUSCATE_SOURCE("nProtect GameGuard", 0x2D51E3B7236175EDULL);
        MessageBoxA(hWnd, message.c_str(), OBFUSCATE_DECRYPT(0x2D51E3B7236175EDULL, source), 0);
      }
    }

    this->Update();
    ++this->cursorFrame;
  }

  this->FadeOutMode(0);
  return 1;
}

#pragma pack(push, 1)
struct NotifyZoneServerPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ unsigned char mapName[16];
  /* 0016 */ std::uint32_t ip;
  /* 001A */ std::int16_t port;
};

struct NotifyZoneServer2Packet {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ unsigned char mapName[16];
  /* 0016 */ std::uint32_t ip;
  /* 001A */ std::int16_t port;
  /* 001C */ char host[128];
};
#pragma pack(pop)

// GLOBAL: gl_25028
ConnectionEndpoint g_zoneServerEndpoint;

// OFFSET: 0x00D929A0
// FUNCTION: fn_22290
void CLoginMode::ConnectZoneServer(std::uint32_t gid, std::string mapName, std::uint32_t ip, int port, std::string host) {
  g_session.m_gid = gid;
  g_modeMgr.currentMode->SendMsg(LMM_SELECT_CHARACTER, g_charInfo.slot, 0, 0, 0);
  if (g_windowMgr.newSelectCharWnd) {
    g_windowMgr.Schedule(g_windowMgr.newSelectCharWnd);
  }

  std::string name = mapName;
  name.resize(name.size() - 4);
  g_session.SetNavigationPlayerMap(name.c_str());
  in_addr address;
  address.s_addr = ip;
  strcpy(g_zoneServerEndpoint.address, inet_ntoa(address));
  g_zoneServerEndpoint.port = port;
  memcpy_s(
    g_zoneServerEndpoint.overrideAddress, sizeof(g_zoneServerEndpoint.overrideAddress), host.c_str(),
    std::min<std::size_t>(sizeof(g_zoneServerEndpoint.overrideAddress), host.size() + 1)
  );

  GetRagConnection().Close();
  this->pendingCursorType = LOGIN_STATE_CONNECT_ZONE_SERVER;
}

// OFFSET: 0x00D90740
// FUNCTION: fn_22285
void CLoginMode::ReceiveNotifyZoneServer(const NotifyZoneServerPacket* packet) {
  this->ConnectZoneServer(packet->gid, std::string(packet->mapName, packet->mapName + sizeof(packet->mapName)).c_str(), packet->ip, packet->port, "");
}

// OFFSET: 0x00D971E0
// FUNCTION: fn_22299
void CLoginMode::ReceiveNotifyZoneServer2(const NotifyZoneServer2Packet* packet) {
  const int port = packet->port;
  const std::uint32_t ip = packet->ip;
  const std::uint32_t gid = packet->gid;
  this->ConnectZoneServer(
    gid, std::string(packet->mapName, packet->mapName + sizeof(packet->mapName)).c_str(), ip, port,
      std::string(std::begin(packet->host), std::end(packet->host)).c_str());
}

#pragma pack(push, 1)
struct PasswordModePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t accountId;
  /* 0006 */ std::int32_t value;
  /* 000A */ std::uint16_t mode;
  /* 000C */ unsigned char count;
};
#pragma pack(pop)

// OFFSET: 0x00D90C90
// FUNCTION: fn_22286
void CLoginMode::ReceiveSecondPasswordLogin2(const PasswordModePacket* packet) {
  g_session.m_loginAccountId = packet->accountId;
  switch (packet->mode) {
  case PINCODE_OK:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_session.m_passwordWndMode = PASSWORDWND_MODE_OK;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_PASSED:
    g_session.m_passwordWndMode = PASSWORDWND_MODE_PASSED;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_WRONG:
    if (packet->count <= 0) {
      g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
      g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_INFO_5), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      this->SendMsg(MM_QUIT, 0, 0, 0, 0);
    } else {
      g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
      this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
      g_windowMgr.Confirm(
        FormatOwnedString(LookupMessage(MSI_SECOND_PASSWORD_LOGIN_FAILED), packet->count).c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0
      );
    }
    break;
  case PINCODE_ILLEGAL:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_RESTRICT_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case PINCODE_KSSN:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_PERSONALNUM_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case PINCODE_NOTSET:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_NOTSET;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_EXPIRED:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_EXPIRED;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_NEW:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_NEW;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_ASK:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_ASK;
    this->passwordRetryCount = 0;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_UNKNOWN_9: {
    const char* text = LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM);
    constexpr std::array<char, 7> source = OBFUSCATE_SOURCE("%s(%d)", 0x0B8745519B1F95D7ULL);
    g_windowMgr.Confirm(
      FormatString(OBFUSCATE_DECRYPT(0x0B8745519B1F95D7ULL, source), text, PINCODE_UNKNOWN_9), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0
    );
    break;
  }
  case PINCODE_UNKNOWN_10: {
    const char* text = LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM);
    constexpr std::array<char, 7> source = OBFUSCATE_SOURCE("%s(%d)", 0xA597A7E7492B39D5ULL);
    g_windowMgr.Confirm(
      FormatString(OBFUSCATE_DECRYPT(0xA597A7E7492B39D5ULL, source), text, PINCODE_UNKNOWN_10), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0
    );
    break;
  }
  case PINCODE_UNKNOWN_11: {
    const char* text = LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM);
    constexpr std::array<char, 7> source = OBFUSCATE_SOURCE("%s(%d)", 0xFFABE3D5D1BBEF73ULL);
    g_windowMgr.Confirm(
      FormatString(OBFUSCATE_DECRYPT(0xFFABE3D5D1BBEF73ULL, source), text, PINCODE_UNKNOWN_11), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0
    );
    break;
  }
  }
}

// OFFSET: 0x00D911C0
// FUNCTION: fn_22287
void CLoginMode::ReceiveSecondPasswordLogin(const PasswordModePacket* packet) {
  g_session.m_loginAccountId = packet->accountId;
  switch (packet->mode) {
  case PINCODE_OK:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    g_session.m_passwordWndMode = PASSWORDWND_MODE_OK;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_PASSED:
    g_session.m_passwordWndMode = PASSWORDWND_MODE_PASSED;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_WRONG: {
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    ++this->passwordRetryCount;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    if (3 - this->passwordRetryCount <= 0) {
      g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_INFO_3), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      this->SendMsg(MM_QUIT, 0, 0, 0, 0);
    } else {
      g_windowMgr.Confirm(
        FormatOwnedString(LookupMessage(MSI_SECOND_PASSWORD_LOGIN_FAILED), 3 - this->passwordRetryCount).c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280,
        120, 0
      );
    }
    break;
  }
  case PINCODE_ILLEGAL:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_RESTRICT_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case PINCODE_KSSN:
    g_windowMgr.CloseWindow(WID_SECONDPASSWORDINPUTWND);
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    g_windowMgr.Confirm(LookupMessage(MSI_SECOND_PASSWORD_EDIT_PERSONALNUM_PW), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case PINCODE_NOTSET:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_NOTSET;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_EXPIRED:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_EXPIRED;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_NEW:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_NEW;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_ASK:
    g_session.m_passwordWndAccountId = packet->value;
    g_session.m_passwordWndMode = PASSWORDWND_MODE_ASK;
    this->passwordRetryCount = 0;
    this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    break;
  case PINCODE_UNKNOWN_9: {
    const char* text = LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM);
    constexpr std::array<char, 7> source = OBFUSCATE_SOURCE("%s(%d)", 0x49D33529F1556333ULL);
    g_windowMgr.Confirm(
      FormatString(OBFUSCATE_DECRYPT(0x49D33529F1556333ULL, source), text, PINCODE_UNKNOWN_9), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0
    );
    break;
  }
  case PINCODE_UNKNOWN_10: {
    const char* text = LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM);
    constexpr std::array<char, 7> source = OBFUSCATE_SOURCE("%s(%d)", 0x01CB4F1DF9D3F931ULL);
    g_windowMgr.Confirm(
      FormatString(OBFUSCATE_DECRYPT(0x01CB4F1DF9D3F931ULL, source), text, PINCODE_UNKNOWN_10), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0
    );
    break;
  }
  case PINCODE_UNKNOWN_11: {
    const char* text = LookupMessage(MSI_TAREN_LOGINREFUSE_FAIL_SYSTEM);
    constexpr std::array<char, 7> source = OBFUSCATE_SOURCE("%s(%d)", 0xC5B1BBCD9BC9C997ULL);
    g_windowMgr.Confirm(
      FormatString(OBFUSCATE_DECRYPT(0xC5B1BBCD9BC9C997ULL, source), text, PINCODE_UNKNOWN_11), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0
    );
    break;
  }
  }
}

// OFFSET: 0x00D97410
// FUNCTION: fn_22300
void CLoginMode::Initialize(const char* name) {
  g_soundMgr->StopStreams();
  auto& charParamsRef = this->charParams;
  for (int i = 0; i < 6; ++i) {
    charParamsRef[i] = 5;
  }
  this->charParams[6] = 0;
  this->charParams[7] = 1;
  this->makingCharNameFirstByte = false;
  this->wallpaperName = g_loginWallpaperName;
  this->running = 1;
  this->pendingCursorType = -1;
  std::memset(this->billingInfo, 0, sizeof(this->billingInfo));
  this->cursorType = g_loginStartMode;
  this->cursorFrame = 0;
  this->pendingCursorType = -1;
  this->OnChangeState(this->cursorType);
  g_loginStartMode = LOGIN_STATE_LOGIN;
  g_isStopByLogin = 1;
  g_session.ClearItemContainers();
  g_guildInfo.Init();
  g_session.PreloadCommonSprites();
  if (g_serviceOptions.Get(TT_MUSIC_ON_OFF)) {
    g_soundMgr->PlayStream("bgm\\01.mp3", 0, false);
  }
  this->slotExtension = CharacterSlotExtension();
  g_session.ClearAllInventoryCategories();
  g_entryQueueMgr->ready = 0;
  g_entryQueueMgr->current = nullptr;
  g_session.ClearShortcutSlots();
  g_session.ClearSecondaryShortcutSlots();
  g_session.dressUpState = 0;
  this->serverCount = 0;
  this->characterCount = 0;
  this->loginResponseReceived = false;
  this->otpPending = false;
  this->otpTimedOut = false;
  this->remainingLoginSeconds = 0;
  g_session.madogearType = MADOGEAR_TYPE_NONE;
  g_session.summonHp.clear();
  g_session.summonMaxHp.clear();
}

#pragma pack(push, 1)
struct AcceptEnterPositionPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t startTime;
  /* 0006 */ unsigned char posDir[3];
  /* 0009 */ unsigned char xSize;
  /* 000A */ unsigned char ySize;
  /* 000B */ unsigned char font;
};
#pragma pack(pop)

// GLOBAL: gl_25025
bool g_pingLogEnabled;

// GLOBAL: gl_25026
std::uint32_t g_pingLogFirstTick;

// OFFSET: 0x004CC7D0
// FUNCTION: fn_49096
// GLOBAL: gl_25027
std::list<std::uint32_t> g_pingLogTicks;

// OFFSET: 0x00D9DC50
// FUNCTION: fn_22317
void CLoginMode::Zc_Accept_Enter3(const AcceptEnterPositionPacket* packet) {
  g_session.m_startTimeTicks = std::chrono::system_clock::now().time_since_epoch().count();
  g_session.m_loginTimeTicks = std::chrono::system_clock::now().time_since_epoch().count();
  g_session.SetServerTime(packet->startTime);
  g_session.SetOption(SESSION_OPTION_WHISPER_BLOCK_SYNC, 1);
  const int x = (packet->posDir[0] << 2) | (packet->posDir[1] >> 6);
  const int y = ((packet->posDir[1] & 0x3F) << 4) | (packet->posDir[2] >> 4);
  const int dir = packet->posDir[2] & 0xF;
  g_session.SetPlayerPosition(x, y, dir);
  g_session.chatFont = packet->font;

  char mapName[36];
  sprintf(mapName, "%s.rsw", g_session.m_navigationPlayerMap);
  g_modeMgr.Switch(MT_GAME, mapName);
  UIWaitWnd* waitWnd = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
  waitWnd->SetMessage(LookupMessage(MSI_PLEASE_BE_PATIENT), 17, 1);
  GetRagConnection().SetBlock(0);
  g_session.SetOption(SESSION_OPTION_ZONE_ENTER_PENDING, 0);
  if (g_pingLogEnabled) {
    FILE* file = fopen("PingLog.txt", "at");
    if (file) {
      __time32_t now;
      _time32(&now);
      fprintf(file, "\n");
      fprintf(file, "server:%s\n", g_session.m_worldName.c_str());
      fprintf(file, "ip:%s\n", g_zoneServerEndpoint.address);
      fprintf(file, "map:%s.gat\n", g_session.m_navigationPlayerMap);
      fprintf(file, "time:%s\n\n", _ctime32(&now));
      fclose(file);
    }
    g_pingLogTicks.clear();
    g_pingLogFirstTick = 0;
  }

  g_session.SetReplayPacketMode(0);
  g_session.characterNames.clear();
  for (unsigned int i = 0; i < 68; ++i) {
    std::string name = this->characters[i].name;
    g_session.characterNames.push_back(name);
  }

  SecureZeroMemory(this->characters, sizeof(this->characters));
  g_renewQuestMgr->m_newQuests.clear();
  g_renewQuestMgr->m_statusRequests.clear();
}

// OFFSET: 0x00D9DFC0
// FUNCTION: fn_22318
void CLoginMode::Zc_Accept_Enter2(const AcceptEnterPositionPacket* packet) {
  g_session.SetServerTime(packet->startTime);
  g_session.SetPlayerPosition(
    (packet->posDir[0] << 2) | (packet->posDir[1] >> 6), ((packet->posDir[1] & 0x3F) << 4) | (packet->posDir[2] >> 4), packet->posDir[2] & 0xF
  );

  char mapName[36];
  sprintf(mapName, "%s.rsw", g_session.m_navigationPlayerMap);
  g_modeMgr.Switch(MT_GAME, mapName);
  UIWaitWnd* waitWnd = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
  waitWnd->SetMessage(LookupMessage(MSI_PLEASE_BE_PATIENT), 17, 1);
  GetRagConnection().SetBlock(0);
  if (g_pingLogEnabled) {
    FILE* file = fopen("PingLog.txt", "at");
    if (file) {
      __time32_t now;
      _time32(&now);
      fprintf(file, "\n");
      fprintf(file, "server:%s\n", g_session.m_worldName.c_str());
      fprintf(file, "ip:%s\n", g_zoneServerEndpoint.address);
      fprintf(file, "map:%s.gat\n", g_session.m_navigationPlayerMap);
      fprintf(file, "time:%s\n\n", _ctime32(&now));
      fclose(file);
    }
    g_pingLogTicks.clear();
    g_pingLogFirstTick = 0;
  }
}

// GLOBAL: gl_25155
char g_loginFailCount;

// OFFSET: 0x00D91790
// FUNCTION: fn_22289
void CLoginMode::ShowLoginError(int code, int argument) {
  std::string message("");
  if (code != REFUSE_WARNING) {
    GetRagConnection().Close();
  }

  switch (code) {
  case REFUSE_OTPUSER_ONLY:
    message = LookupMessage(MSI_OTPUSER_ONLY);
    break;
  case REFUSE_INVALID_ID:
    message = LookupMessage(MSI_INCORRECT_USERID);
    break;
  case REFUSE_INVALID_PASSWD:
    if (g_serviceType == ServiceKorea && ++g_loginFailCount >= 3) {
      message = std::string(PasswordRetryExceededMessage{}().Text());
      if (g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK) {
        if (g_session.m_channelCopId == CHANNEL_COP_HANGAME) {
          constexpr std::array<char, 23> urlSource = OBFUSCATE_SOURCE("http://www.hangame.com", 0xED796785D1DF137FULL);
          const char* file = OBFUSCATE_DECRYPT(0xED796785D1DF137FULL, urlSource);
          constexpr std::array<char, 5> source = OBFUSCATE_SOURCE("open", 0x83EFBFBB37EDBDBDULL);
          ShellExecuteA(hWnd, OBFUSCATE_DECRYPT(0x83EFBFBB37EDBDBDULL, source), file, nullptr, nullptr, SW_SHOWNORMAL);
        } else {
          constexpr std::array<char, 22> urlSource = OBFUSCATE_SOURCE("http://ragnarok.co.kr", 0xA5FD29D7AB6DC59FULL);
          const char* file = OBFUSCATE_DECRYPT(0xA5FD29D7AB6DC59FULL, urlSource);
          constexpr std::array<char, 5> source = OBFUSCATE_SOURCE("open", 0xD97D5DBDBB2F2709ULL);
          ShellExecuteA(hWnd, OBFUSCATE_DECRYPT(0xD97D5DBDBB2F2709ULL, source), file, nullptr, nullptr, SW_SHOWNORMAL);
        }
        g_modeMgr.Quit();
      }
      message = "";
    } else {
      message = LookupMessage(MSI_INCORRECT_LOGIN_PASSWORD);
    }
    break;
  case REFUSE_ID_EXPIRED:
    message = LookupMessage(MSI_ID_EXPIRED);
    break;
  case REFUSE_NOT_CONFIRMED:
    message = LookupMessage(MSI_ID_EMAIL_CONFIRM_NEEDED);
    break;
  case REFUSE_INVALID_VERSION:
    message = LookupMessage(MSI_INVALID_VERSION);
    break;
  case REFUSE_DELETED_ACCOUNT:
    message = LookupMessage(MSI_DELETED_ACCOUNT);
    break;
  case REFUSE_BLOCK_TEMPORARY: {
    message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_LOGIN_REFUSE_BLOCKED_UNTIL), argument));
    break;
  }
  case REFUSE_TEMP_BAN_HACKING_INVESTIGATION: {
    message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_HACKING_INVESTIGATION), argument));
    break;
  }
  case REFUSE_TEMP_BAN_BUG_INVESTIGATION:
    message = LookupMessage(MSI_BUG_INVESTIGATION);
    break;
  case REFUSE_TEMP_BAN_DELETING_CHAR:
    message = LookupMessage(MSI_DELETING_CHAR);
    break;
  case REFUSE_TEMP_BAN_DELETING_SPOUSE_CHAR:
    message = LookupMessage(MSI_DELETING_SPOUSE_CHAR);
    break;
  case REFUSE_BILLING_NOT_READY:
    message = LookupMessage(MSI_ACCOUNT_BUSY);
    break;
  case REFUSE_NONSAKRAY_ID_BLOCKED:
    message = LookupMessage(MSI_REFUSE_NONSAKRAY_ID_BLOCKED);
    break;
  case REFUSE_BAN_BY_DBA:
    message = LookupMessage(MSI_REFUSE_BAN_BY_DBA);
    break;
  case REFUSE_EMAIL_NOT_CONFIRMED:
    message = LookupMessage(MSI_REFUSE_EMAIL_NOT_CONFIRMED);
    break;
  case REFUSE_BAN_BY_GM:
    message = LookupMessage(MSI_REFUSE_BAN_BY_GM);
    break;
  case REFUSE_TEMP_BAN_FOR_DBWORK:
    message = LookupMessage(MSI_REFUSE_TEMP_BAN_FOR_DBWORK);
    break;
  case REFUSE_SELF_LOCK:
    message = LookupMessage(MSI_REFUSE_SELF_LOCK);
    break;
  case REFUSE_NOT_PERMITTED_GROUP:
    message = LookupMessage(MSI_REFUSE_NOT_PERMITTED_GROUP);
    break;
  case REFUSE_WAIT_FOR_SAKRAY_ACTIVE:
    message = LookupMessage(MSI_REFUSE_WAIT_FOR_SAKRAY_ACTIVE);
    break;
  case REFUSE_ALREADY_CONNECT: {
    message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_ALREADY_CONNECT), argument));
    break;
  }
  case REFUSE_NOT_CHANGED_PASSWD:
    if (g_serviceType == ServiceKorea) {
      constexpr std::array<char, 48> textSource = OBFUSCATE_SOURCE("비밀 번호 변경 후, 다시 접속 해주시기 바랍니다.", 0xF14F79170939C7F1ULL);
      message = std::string(OBFUSCATE_DECRYPT(0xF14F79170939C7F1ULL, textSource));
      if (g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK) {
        constexpr std::array<char, 65> urlSource = OBFUSCATE_SOURCE("http://www.ragnarok.co.kr/setNewPW/password_change_agreement.asp", 0x7F2DFFC1ABE91F2BULL);
        const char* file = OBFUSCATE_DECRYPT(0x7F2DFFC1ABE91F2BULL, urlSource);
        constexpr std::array<char, 5> source = OBFUSCATE_SOURCE("open", 0xFD69A9B3F311818DULL);
        ShellExecuteA(hWnd, OBFUSCATE_DECRYPT(0xFD69A9B3F311818DULL, source), file, nullptr, nullptr, SW_SHOWNORMAL);
        g_modeMgr.Quit();
      }
      message = "";
    }
    break;
  case ACCEPT_LOGIN_USER_PHONE_BLOCK:
    message = LookupMessage(MSI_PHONE_CONFIRM);
    break;
  case REFUSE_USER_PHONE_BLOCK:
    message = LookupMessage(MSI_PHONE_BLOCK);
    break;
  case REFUSE_BLOCK_INVALID: {
    message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_RE17), argument));
    if (g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_YES_NO, true, true, 0, "메시지", 280, 120, 0) == ID_YES) {
      g_modeMgr.Quit();
    }
    message = "";
    break;
  }
  case REFUSE_WARNING:
    message = LookupMessage(MSI_RE18);
    break;
  case REFUSE_DB_ERROR:
    message = LookupMessage(MSI_DB_ERROR);
    break;
  case REFUSE_OTP_FAILED:
    message = LookupMessage(MSI_OTP_FAILED);
    break;
  case REFUSE_MAIN_USER_FREE_SERVER:
    message = LookupMessage(MSI_MAIN_USER_CANONT_LOGIN_FREE_SERVER);
    break;
  case REFUSE_INVALID_ONETIMELIMIT:
    message = LookupMessage(MSI_INVALID_ONETIMELIMIT);
    break;
  case REFUSE_UNKNOWN_22:
  case REFUSE_UNKNOWN_23:
  case REFUSE_UNKNOWN_24:
  case REFUSE_UNKNOWN_25:
  case REFUSE_UNKNOWN_26:
  case REFUSE_UNKNOWN_27:
  case REFUSE_UNKNOWN_30:
    message = LookupMessage(MSI_REFUSE_RETRY_CONNECT_TC);
    break;
  case REFUSE_AUTHSERVER_CONNECTION:
    message = LookupMessage(MSI_ACCESS_DENIED_BY_AUTHSERVER_CONNECTION);
    break;
  case REFUSE_BILLSERVER_CONNECTION:
    message = LookupMessage(MSI_ACCESS_DENIED_BY_BILLSERVER_CONNECTION);
    break;
  case REFUSE_SSO_FAILED:
    message = LookupMessage(MSI_SSO_FAILED);
    break;
  case REFUSE_SSO_AUTH_INVALID_TOKEN:
    message = LookupMessage(MSI_REFUSE_SSO_AUTH_INVALID_TOKEN);
    break;
  case REFUSE_SSO_BLOCKED: {
    message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_BLOCKED), argument));
    break;
  }
  case REFUSE_UNKNOWN_5013:
  case REFUSE_UNKNOWN_5054:
    message = LookupMessage(MSI_WITHDREW_USERS);
    break;
  case REFUSE_SSO_AUTH_INVALID_USER:
    if (g_session.m_launchPassCommandLine) {
      std::string url;
      if (g_stoveMgr->m_environment == 1) {
        const char* loginUrl = "https://member.gate8.com/auth/login/by_game?redirect_url=https%3A%2F%2Fro.game.gate8.com%2Faccount%2Fingamepopup&access_token=";
        url = loginUrl;
      } else {
        url.assign("https://member.onstove.com/auth/login/by_game?redirect_url=https://ro.game.onstove.com/account/ingamepopup/&access_token=", 121);
      }
      url.append(g_stoveMgr->GetAccessToken());
      ShellExecuteA(nullptr, OBFUSCATE_KEY("OPEN", 0xD98F5345098D630DULL).Text(), url.c_str(), url.c_str(), nullptr, SW_SHOWNORMAL);
      message.assign("");
      g_modeMgr.Quit();
      return;
    }
    message = LookupMessage(MSI_REFUSE_SSO_AUTH_INVALID_USER);
    break;
  case REFUSE_SSO_AUTH_INVALID_AGE:
    message = LookupMessage(MSI_REFUSE_SSO_AUTH_INVALID_AGE);
    break;
  case REFUSE_SSO_FAILED_5018:
    message = LookupMessage(MSI_SSO_FAILED);
    break;
  case REFUSE_SSO_ACCOUNT_BLOCK:
    message = LookupMessage(MSI_ACCOUNT_BLOCK);
    break;
  case REFUSE_SSO_BUG_BLOCK:
    message = LookupMessage(MSI_BUG_BLOCK);
    break;
  case REFUSE_SSO_EMAIL_CONFIRM_NEEDED:
    message = LookupMessage(MSI_ID_EMAIL_CONFIRM_NEEDED);
    break;
  case REFUSE_UNKNOWN_5014:
  case REFUSE_UNKNOWN_5016:
  case REFUSE_UNKNOWN_5019:
  case REFUSE_UNKNOWN_5021:
  case REFUSE_UNKNOWN_5052:
  case REFUSE_UNKNOWN_5053:
  case REFUSE_UNKNOWN_5055:
  case REFUSE_UNKNOWN_5056:
  case REFUSE_UNKNOWN_5057:
  case REFUSE_UNKNOWN_5058:
  case REFUSE_UNKNOWN_5059:
  case REFUSE_UNKNOWN_5060:
  case REFUSE_UNKNOWN_5061:
    message = LookupMessage(MSI_SSO_ERROR_MSG);
    break;
  case REFUSE_SSO_NOT_PAY_USER:
    message = LookupMessage(MSI_REFUSE_SSO_NOT_PAY_USER);
    break;
  case REFUSE_DOUBLE_LOGIN_PROHIBITED:
    message = LookupMessage(MSI_DOUBLE_LOGIN_PROHIBITED);
    break;
  case REFUSE_LOGIN_AUTH:
    message = LookupMessage(MSI_REFUSE_LOGIN_AUTH);
    break;
  case REFUSE_LOGIN_ACCESSTICKET:
    message = LookupMessage(MSI_REFUSE_LOGIN_ACCESSTICKET);
    break;
  case REFUSE_CHANGE_PASSWD_FORCE:
    if (g_windowMgr.Confirm(LookupMessage(MSI_REFUSE_CHANGE_PASSWD_FORCE), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) == ID_OK) {
      const char* file = LookupMessage(MSI_REFUSE_CHANGE_PASSWD_SITE);
      constexpr std::array<char, 5> source = OBFUSCATE_SOURCE("open", 0x9B0F234DEFDF7593ULL);
      ShellExecuteA(hWnd, OBFUSCATE_DECRYPT(0x9B0F234DEFDF7593ULL, source), file, nullptr, nullptr, SW_SHOWNORMAL);
      g_modeMgr.Quit();
    }
    message = "";
    break;
  case REFUSE_CBT_ACTIVE_USER_CHECK:
    message = LookupMessage(MSI_CBT_ACTIVE_USER_CHECK);
    break;
  case REFUSE_RETRY_CONNECT_AC:
    message = LookupMessage(MSI_REFUSE_RETRY_CONNECT_AC);
    break;
  case REFUSE_SECOND_PASSWORD_BLOCK: {
    const std::div_t remaining = std::div(this->remainingLoginSeconds, 3600);
    const int minutes = static_cast<int>(std::ceil(static_cast<float>(remaining.rem) / 60.0f));
    message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_BAN_BLOCK_CHARCTER_SERVER_SECOND_PASSWORD), remaining.quot, minutes));
    break;
  }
  case REFUSE_VTC_AUTH_FAILED:
    message = LookupMessage(MSI_REFUSE_VTC_AUTH_FAILED);
    break;
  case REFUSE_SDK_AUTH_FAILED:
    message = LookupMessage(MSI_REFUSE_SDK_AUTH_FAILED);
    break;
  default: {
    message = LookupMessage(MSI_ACCESS_DENIED);
    constexpr std::array<char, 5> source = OBFUSCATE_SOURCE("(%d)", 0xC9712D676B5B3943ULL);
    message += FormatOwnedString(OBFUSCATE_DECRYPT(0xC9712D676B5B3943ULL, source), code);
    break;
  }
  }

  if (!message.empty()) {
    g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    if (code == REFUSE_INVALID_VERSION || code == REFUSE_DELETED_ACCOUNT) {
      this->SendMsg(MM_QUIT, 0, 0, 0, 0);
    }
  }

  if (g_session.m_loginModeFlag == true) {
    this->pendingCursorType = LOGIN_STATE_LOGIN;
  } else {
    g_modeMgr.Quit();
  }
}

// OFFSET: 0x00D8C6A0
// FUNCTION: fn_22258
CLoginMode::CLoginMode() : wallpaperName(), noticeCommands(), padding_6F2C(), accountInfo(), keycryptErrorInfo(), mapStates() {
  this->fadeInRequested = 1;
  this->nextKeepaliveTime = timeGetTime() + 12000;
  this->savedInlineCharset = g_inlineCharset;
  g_inlineCharset = 0;
  this->selectedAccount = -1;
  this->waitWnd = nullptr;
  this->passwordRetryCount = 0;
  SecureZeroMemory(this->characters, sizeof(this->characters));
  this->receivedCharacterCount = 0;
  this->receivedCharacterPages = 0;
  this->characterDeleted = false;
}

// OFFSET: 0x00D8C990
// FUNCTION: fn_45557
CLoginMode::~CLoginMode() {
  g_inlineCharset = this->savedInlineCharset;
}

// OFFSET: 0x00D92B80
// FUNCTION: fn_22293
bool CLoginMode::ShowNotice(int notice, bool append) {
  UIWindow* window;
  if (append) {
    window = g_windowMgr.menuWnd;
  } else {
    this->noticeCommands.erase(this->noticeCommands.begin(), this->noticeCommands.end());
    if (g_windowMgr.menuWnd) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    window = g_windowMgr.EnsureWindow(WID_MENUWND);
  }

  if (!window) {
    return false;
  }

  switch (notice) {
  case LOGIN_NOTICE_RESERVE_CHANGE_CHARACTER_SLOT:
    window->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RESERVE_CHANGE_CHARACTER_SLOT)), 0, 0, 0);
    window->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);
    this->noticeCommands.push_back(LOGIN_NOTICE_RESERVE_CHANGE_CHARACTER_SLOT);
    break;
  case LOGIN_NOTICE_CHARACTER_SLOT_CHANGE:
    window->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHARACTER_SLOT_CHANGE)), 0, 0, 0);
    window->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);
    this->noticeCommands.push_back(LOGIN_NOTICE_CHARACTER_SLOT_CHANGE);
    break;
  case LOGIN_NOTICE_CHANGE_CHARACTER_NAME:
    window->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CHANGE_CHARACTER_NAME)), 0, 0, 0);
    window->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);
    this->noticeCommands.push_back(LOGIN_NOTICE_CHANGE_CHARACTER_NAME);
    break;
  }

  if (this->noticeCommands.empty()) {
    return false;
  }

  if (UIWindow* notices = g_windowMgr.menuWnd) {
    int x = g_mouse.x + 1;
    int y = g_mouse.y + 1;
    if (x < 1) {
      x = 1;
    }
    const int maximumX = g_renderer->viewport.width - notices->geometry.width;
    x = x <= maximumX ? x : maximumX;
    if (y < 1) {
      y = 1;
    }
    const int maximumY = g_renderer->viewport.height - notices->geometry.height;
    y = y <= maximumY ? y : maximumY;
    notices->Move(x, y);
  }

  return true;
}

// OFFSET: 0x00D8CD60
// FUNCTION: fn_22264
void CLoginMode::ReceiveAcceptLogin(const AcceptLoginPacket* packet, int version) {
  g_session.m_loginAcceptTime = timeGetTime();
  g_session.autoReplyText = LookupMessage(MSI_AUTO_MSG);
  g_session.m_authCode = packet->authCode;
  g_session.m_userLevel = packet->userLevel;
  g_session.m_aid = packet->aid;

  {
    unsigned char digest[16] = {};
    ComputeLoginDigest(digest, std::span<const char>(reinterpret_cast<const char*>(packet), offsetof(AcceptLoginPacket, body)));
    g_pakRegistry.ApplyAuxiliary(std::span<const std::uint8_t>(digest));
    SecureZeroMemory(digest, sizeof(digest));
  }

  if (packet->sex >= 10) {
    g_session.SetFlag(packet->sex - 10);
    g_session.m_sex = packet->sex - 10;
  } else {
    if (g_loginExitFlag == 1) {
      exit(0);
    }
    g_session.SetFlag(packet->sex);
    g_session.m_sex = packet->sex;
  }

  switch (g_serviceType) {
  case ServiceIndonesia:
  case ServiceGermany:
  case ServiceBrazil:
    g_serviceOptions.Set(TT_BOLD_NAME_TYPE_ON_OFF, 0);
    break;
  }
  const unsigned char flags = g_serviceOptions.Get(TT_BOLD_NAME_TYPE_ON_OFF);
  g_session.SetServiceFlags(flags, flags);
  g_session.m_lastLoginIp = packet->lastLoginIp;
  memcpy_s(g_session.m_lastLoginTime, sizeof(packet->lastLoginTime), packet->lastLoginTime, sizeof(packet->lastLoginTime));
  g_session.m_lastLoginTime[26] = '\0';

  unsigned int count;
  switch (version) {
  case 2:
    count = (packet->length - (offsetof(AcceptLoginPacket, body) + 4)) / sizeof(ServerAddress);
    this->serverCount = count;
    memcpy(this->serverList, packet->body + 4, count * sizeof(ServerAddress));
    break;
  case 3:
    count = (packet->length - (offsetof(AcceptLoginPacket, body) + 17)) / sizeof(ServerAddress);
    this->serverCount = count;
    memcpy(this->serverList, packet->body + 17, count * sizeof(ServerAddress));
    memcpy(g_session.m_webAuthToken, packet->body, 16);
    break;
  case 4:
    count = (packet->length - offsetof(AcceptLoginPacket, body)) / sizeof(ServerAddress2);
    this->serverCount = count;
    memcpy(this->serverList, packet->body, count * sizeof(ServerAddress2));
    break;
  case 5:
    count = (packet->length - (offsetof(AcceptLoginPacket, body) + 17)) / sizeof(ServerAddress2);
    this->serverCount = count;
    memcpy(this->serverList, packet->body + 17, count * sizeof(ServerAddress2));
    memcpy(g_session.m_webAuthToken, packet->body, 16);
    break;
  case 6:
  case 7:
  case 8:
  case 9:
    break;
  default:
    count = (packet->length - offsetof(AcceptLoginPacket, body)) / sizeof(ServerAddress);
    this->serverCount = count;
    memcpy(this->serverList, packet->body, count * sizeof(ServerAddress));
    break;
  }

  CNProtectGameGuardMgr* gameGuard = g_nProtectGameGuardMgr;
  const std::uint32_t aid = packet->aid;
  constexpr std::array<std::uint8_t, 3> source = OBFUSCATE_SOURCE("%d", 0x637B959D55771F69ULL);
  gameGuard->Send(FormatString(OBFUSCATE_DECRYPT(0x637B959D55771F69ULL, source), aid));
  GetRagConnection().Close();
  g_loginFailCount = 0;
  this->pendingCursorType = LOGIN_STATE_SELECT_SERVER;
}

void IgnoreRemovedPacket(const unsigned char* packet);
// OFFSET: 0x00D8CD40
// FUNCTION: fn_48646
void CLoginMode::ReceiveMobileOtpRequest(const unsigned char* packet) {
  this->authChallengeId = reinterpret_cast<const IntValuePacket*>(packet)->value;
  this->pendingCursorType = LOGIN_STATE_MOBILE_OTP;
}

// OFFSET: 0x00D98470
// FUNCTION: fn_22309
void CLoginMode::PollNetworkStatus() {
  if (g_replayMode) {
    return;
  }

  memset(g_gameModePacketBuffer, 0, sizeof(g_gameModePacketBuffer));
  if (!GetRagConnection().Update()) {
    g_modeMgr.currentMode->SendMsg(MM_SOCKETERROR, 0, 0, 0, 0);
  }

  if (g_charServerAccountIdPending == 1) {
    int accountId;
    if (GetRagConnection().Read(&accountId, 4, 1)) {
      g_charServerAccountIdPending = 0;
    }
    return;
  }

  while (GetRagConnection().ReadPacket(g_gameModePacketBuffer, nullptr)) {
    switch (GetRagConnection().GetPacketType(reinterpret_cast<const char*>(g_gameModePacketBuffer))) {
    case ID_AC_ACCEPT_LOGIN:
    case ID_HC_ACCEPT_MAKECHAR:
    case ID_CZ_PING:
    case ID_ZC_AID:
    case ID_HC_UPDATE_CHARINFO:
    case ID_AC_SHUTDOWN_INFO:
    case ID_HC_ACK_CHARINFO_PER_PAGE:
    case ID_HC_SECRETSCAN_DATA:
    case ID_AC_ACCEPT_LOGIN3:
    case ID_AC_GOOGLE_OTP:
    case ID_AC_ACCEPT_LOGIN4:
    case ID_ZC_SEND_EAC_MESSAGE:
    case ID_AC_REFUSE_LOGIN_USA:
    case ID_UNKNOWN_0xC20:
      break;
    case ID_AC_REFUSE_LOGIN: {
      RefuseLoginPacket* packet = reinterpret_cast<RefuseLoginPacket*>(g_gameModePacketBuffer);
      packet->blockDate[19] = '\0';
      this->ShowLoginError(packet->result, reinterpret_cast<int>(packet->blockDate));
      break;
    }
    case ID_HC_ACCEPT_ENTER:
      this->ReceiveAcceptEnter(reinterpret_cast<const AcceptEnterPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_REFUSE_ENTER:
      this->ReceiveRefuseEnter(reinterpret_cast<const ResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_REFUSE_MAKECHAR:
      this->ReceiveRefuseMakeCharacter(reinterpret_cast<const ResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_ACCEPT_DELETECHAR:
      this->ReceiveAcceptDeleteCharacter();
      break;
    case ID_HC_REFUSE_DELETECHAR:
      this->ReceiveRefuseDeleteCharacter(reinterpret_cast<const ResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_NOTIFY_ZONESVR:
      this->ReceiveNotifyZoneServer(reinterpret_cast<const NotifyZoneServerPacket*>(g_gameModePacketBuffer));
      break;
    case ID_ZC_ACCEPT_ENTER:
      this->Zc_Accept_Enter2(reinterpret_cast<const AcceptEnterPositionPacket*>(g_gameModePacketBuffer));
      return;
    case ID_ZC_REFUSE_ENTER:
      this->ReceiveRefuseZoneEnter(g_gameModePacketBuffer);
      break;
    case ID_SC_NOTIFY_BAN:
      this->ReceiveNotifyBan(g_gameModePacketBuffer);
      break;
    case ID_AC_EVENT_RESULT:
      this->ReceiveEventResult(g_gameModePacketBuffer);
      break;
    case ID_HC_BLOCK_CHARACTER:
      this->ReceiveBlockedCharacters(reinterpret_cast<const BlockedCharacterPacket*>(g_gameModePacketBuffer));
      break;
    case ID_SC_BILLING_INFO:
      this->ReceiveBillingInfo(g_gameModePacketBuffer);
      break;
    case ID_AC_ASK_PNGAMEROOM:
      this->ReceiveAskGameRoom(g_gameModePacketBuffer);
      break;
    case ID_AC_REFUSE_LOGIN3:
      this->ReceiveRefuseLogin3(reinterpret_cast<const LoginErrorTimePacket*>(g_gameModePacketBuffer));
      break;
    case ID_AC_REQ_MOBILE_OTP:
      this->ReceiveMobileOtpRequest(g_gameModePacketBuffer);
      break;
    case ID_TC_RESULT:
      this->ReceiveLoginError(reinterpret_cast<const LoginErrorPacket*>(g_gameModePacketBuffer));
      break;
    case ID_AC_LOGIN_TAREN_ACCEPT:
      this->ReceiveAcceptLogin(reinterpret_cast<const AcceptLoginPacket*>(g_gameModePacketBuffer), 4);
      break;
    case ID_AC_LOGIN_TAREN_REFUSE2:
      this->ReceiveRefuseLogin(reinterpret_cast<const RefuseLoginPacket*>(g_gameModePacketBuffer));
      break;
    case ID_AC_LOGIN_TAREN_REFUSE:
      this->ReceiveTarenRefuseLogin(reinterpret_cast<const ResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_AC_REFUSE_LOGIN_EX:
      this->ReceiveRefuseLoginEx(reinterpret_cast<const LoginErrorCodePacket*>(g_gameModePacketBuffer));
      break;
    case ID_SC_ACK_ENCRYPTION:
      this->ReceiveAckEncryption(g_gameModePacketBuffer);
      break;
    case ID_AC_NOTIFY_ERROR:
      this->ReceiveNotifyError(reinterpret_cast<const LoginMessagePacket*>(g_gameModePacketBuffer));
      break;
    case ID_AC_SHUTDOWN_NOTIFY:
      this->ReceiveShutdownNotify(reinterpret_cast<const ShutdownNoticePacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_CHARNOTBEENSELECTED:
      this->ReceiveCharacterNotSelected(reinterpret_cast<const AcceptEnterNeoUnionPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_ACK_IS_VALID_CHARNAME:
      this->ReceiveValidCharacterName(reinterpret_cast<const ShortResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_ACK_CHANGE_CHARNAME:
      this->ReceiveCharacterResult(reinterpret_cast<const CharacterResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_REFUSE_SELECTCHAR:
      this->ReceiveRefuseSelectCharacter(reinterpret_cast<const ResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_ZC_ACCEPT_ENTER2:
      this->Zc_Accept_Enter3(reinterpret_cast<const AcceptEnterPositionPacket*>(g_gameModePacketBuffer));
      return;
    case ID_HC_CHARACTER_LIST:
      this->ReceiveCharacterList(reinterpret_cast<const CharacterListPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_DELETE_CHAR3_RESERVED:
      this->ReceiveDeleteReservation(reinterpret_cast<const CharacterDeletePacket*>(g_gameModePacketBuffer));
      break;
    case ID_AC_REFUSE_LOGIN_SSO: {
      LoginErrorCodePacket* packet = reinterpret_cast<LoginErrorCodePacket*>(g_gameModePacketBuffer);
      packet->text[19] = '\0';
      this->ShowLoginError(packet->code, reinterpret_cast<int>(packet->text));
      break;
    }
    case ID_HC_ACCEPT_ENTER2:
      this->ReceiveCharacterSlots(reinterpret_cast<const CharacterSlotsPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_NOTIFY_ACCESSIBLE_MAPNAME:
      this->ReceiveMapStates(reinterpret_cast<const MapStatePacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_DELETE_CHAR3:
      this->ReceiveDeleteCharacter(reinterpret_cast<const CharacterDeletePacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_DELETE_CHAR3_CANCEL:
      this->ReceiveDeleteCancel(reinterpret_cast<const CharacterDeletePacket*>(g_gameModePacketBuffer));
      break;
    case ID_ZC_GPK_DYNCODE:
      IgnoreRemovedPacket(g_gameModePacketBuffer);
      break;
    case ID_HC_SECOND_PASSWD_LOGIN:
      this->ReceiveSecondPasswordLogin(reinterpret_cast<const PasswordModePacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_MAKE_SECOND_PASSWD:
      this->ReceiveMakeSecondPassword(reinterpret_cast<const SecondPasswordResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_DELETE_SECOND_PASSWD:
      this->ReceiveDeleteSecondPassword(reinterpret_cast<const SecondPasswordResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_EDIT_SECOND_PASSWD:
      this->ReceiveEditSecondPassword(reinterpret_cast<const SecondPasswordResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_NOT_AVAILABLE_SECOND_PASSWD:
      this->ReceiveNotAvailableSecondPassword(reinterpret_cast<const SecondPasswordResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_AVAILABLE_SECOND_PASSWD:
      this->ReceiveAvailableSecondPassword(reinterpret_cast<const SecondPasswordResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_ACK_CHANGE_CHARACTER_SLOT:
      this->ReceiveChangeCharacterSlot(reinterpret_cast<const SecondPasswordStatePacket*>(g_gameModePacketBuffer));
      break;
    case ID_CH_ACK_CHANGE_CHARACTERNAME:
      this->Hc_Ack_Change_CharName(reinterpret_cast<const char*>(g_gameModePacketBuffer));
      break;
    case ID_HC_NOTIFY_ZONESVR_DOMAIN:
      this->ReceiveNotifyZoneServer2(reinterpret_cast<const NotifyZoneServer2Packet*>(g_gameModePacketBuffer));
      break;
    case ID_AC_ACCEPT_LOGIN_DOMAIN:
      this->ReceiveAcceptLogin(reinterpret_cast<const AcceptLoginPacket*>(g_gameModePacketBuffer), 5);
      break;
    case ID_AC_ACCEPT_LOGIN_VIETNAM:
      this->ReceiveAcceptLogin(reinterpret_cast<const AcceptLoginPacket*>(g_gameModePacketBuffer), 6);
      break;
    case ID_ZC_RECOVER_PENALTY_OVERWEIGHT:
      this->ReceiveRecoverOverweightPenalty(reinterpret_cast<const IntValuePacket*>(g_gameModePacketBuffer));
      break;
    case ID_TC_RESULT2:
      this->ReceiveLoginErrorDetail(reinterpret_cast<const LoginErrorDetailPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_SECOND_PASSWD_LOGIN2:
      this->ReceiveSecondPasswordLogin2(reinterpret_cast<const PasswordModePacket*>(g_gameModePacketBuffer));
      break;
    case ID_ZC_EXTEND_BODYITEM_SIZE:
      this->ReceiveExtendInventorySize(reinterpret_cast<const ShortResultPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_ACCEPT_MAKECHAR2:
      this->ReceiveAcceptMakeCharacter(&reinterpret_cast<const CharacterInfoPacket*>(g_gameModePacketBuffer)->info);
      break;
    case ID_UNKNOWN_0xC05:
      this->ReceiveCharacterSlotCounts(reinterpret_cast<const CharacterSlotCountsPacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_UPDATE_CHARINFO2:
      this->ReceiveUpdateCharacterInfo(&reinterpret_cast<const CharacterInfoPacket*>(g_gameModePacketBuffer)->info);
      break;
    case ID_HC_ACK_CHARINFO_PER_PAGE2:
      this->ReceiveCharacterPage(reinterpret_cast<const CharacterPagePacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_ACK_CHANGE_CHARACTER_SLOT2:
      this->ReceiveChangeCharacterSlot2(reinterpret_cast<const SecondPasswordStatePacket*>(g_gameModePacketBuffer));
      break;
    case ID_HC_CHARLIST_NOTIFY:
      this->ReceiveCharlistNotify(g_gameModePacketBuffer);
      break;
    default:
      GetRagConnection().ResetQueue();
      break;
    }
  }
}

template __forceinline void std::vector<LoginStringRecord>::_Destroy(LoginStringRecord*, LoginStringRecord*);

// OFFSET: 0x00D9B990
// FUNCTION: fn_22313
int CLoginMode::SendMsg(int event, int argument1, int argument2, int argument3, int argument4) {
  switch (event) {
  case MM_SOCKETERROR:
    GetRagConnection().Close();
    if (
      g_windowMgr.Confirm(LookupMessage(MSI_UNABLE_TO_CONNECT_SERVER), MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0) != ID_CONNECTION_FAILED_UNUSED_269
    ) {
      g_charServerAccountIdPending = 0;
      this->pendingCursorType = LOGIN_STATE_LOGIN;
    }
    break;
  case LMM_RESET_TO_LOGIN:
    g_charServerAccountIdPending = 0;
    this->pendingCursorType = LOGIN_STATE_LOGIN;
    break;
  case LMM_SEND_CHARACTER_AUTH_CODE: {
    unsigned char* buffer = static_cast<unsigned char*>(_malloca(0x14));
    if (buffer) {
      CharacterAuthCodePacket* packet = reinterpret_cast<CharacterAuthCodePacket*>(buffer);
      packet->id = ID_CA_ACK_MOBILE_OTP;
      packet->authChallengeId = this->authChallengeId;
      StringFormat(packet->code, 10, static_cast<std::size_t>(-1), this->m_authCode);
      packet->length = 14;
      GetRagConnection().Send(packet->length, buffer);
      this->waitWnd = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
      this->waitWnd->SetMessage(LookupMessage(MSI_WAITING_RESPONSE_FROM_SERVER), 16, 1);
      _freea(buffer);
    }
    break;
  }
  case MM_QUERYCHARICTORINFO:
    for (int i = 0; i < this->characterCount; ++i) {
      if (this->characters[i].slot == argument1) {
        return reinterpret_cast<int>(&this->characters[i]);
      }
    }
    break;
  case MM_COMMAND:
    switch (argument1) {
    case LMM_SELECTCHARACTER:
      this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
      break;
    case LMM_DELETE_CHARACTER:
      this->pendingCursorType = LOGIN_STATE_REQUEST_DELETE_CHARACTER;
      break;
    case LMM_MAKECHARACTER:
      this->pendingCursorType = LOGIN_STATE_CREATE_CHARACTER;
      break;
    case LMM_TRANSFERCHARACTER:
      this->pendingCursorType = LOGIN_STATE_REQUEST_SELECT_CHARACTER;
      break;
    case LMM_CANCEL:
      if (this->cursorType == LOGIN_STATE_SELECT_CHARACTER) {
        g_windowMgr.Shutdown();
        GetRagConnection().Close();
        this->pendingCursorType = LOGIN_STATE_SELECT_SERVER;
      }
      break;
    default:
      break;
    }
    break;
  case LMM_DISPATCH_CHARACTER_SLOT_ACTION:
    switch (this->noticeCommands[argument1]) {
    case LOGIN_NOTICE_RESERVE_CHANGE_CHARACTER_SLOT:
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_NEWSELECTCHARWND)) {
        window->SendMsg(nullptr, UM_COMMAND, SELECTCHAR_BUTTON_SLOT_MOVE_BEGIN, 0, 0, 0);
      }
      break;
    case LOGIN_NOTICE_CHARACTER_SLOT_CHANGE:
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_NEWSELECTCHARWND)) {
        window->SendMsg(nullptr, UM_COMMAND, SELECTCHAR_BUTTON_SLOT_MOVE_CONFIRM, 0, 0, 0);
      }
      break;
    case LOGIN_NOTICE_CHANGE_CHARACTER_NAME:
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_NEWSELECTCHARWND)) {
        window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_NAME, 0, 0, 0);
      }
      break;
    default:
      break;
    }
    break;
  case LMM_QUERY_LAST_CHARACTER_INFO:
    if (this->characterCount == 0) {
      break;
    }
    return reinterpret_cast<int>(&this->characters[this->characterCount - 1]);
  case LMM_SEND_LOGIN_AUTH_CODE: {
    struct PacketAD0 {
      /* 0000 */ std::int16_t id;
      /* 0002 */ char code[9];
    };
    PacketAD0 packet;
    packet.id = ID_CT_MOTP;
    memcpy_s(packet.code, sizeof(packet.code), this->m_authCode, sizeof(packet.code));
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    this->waitWnd = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
    this->waitWnd->SetMessage(LookupMessage(MSI_WAITING_RESPONSE_FROM_SERVER), 16, 1);
    break;
  }
  case LMM_CONNECT_TO_ACSVR:
    this->pendingCursorType = LOGIN_STATE_CONNECT_ACCOUNT_SERVER;
    break;
  case LMM_SET_STATE_GET_EMAIL_ADDRESS:
    this->pendingCursorType = argument1;
  case LMM_GET_EMAIL_ADDRESS:
    return reinterpret_cast<int>(this->billingInfo);
  case LMM_SET_EMAIL_ADDRESS:
    g_windowMgr.InvalidateAll();
    strcpy(this->billingInfo, reinterpret_cast<const char*>(argument1));
    break;
  case LMM_GET_MAKING_CHAR_NAME:
    return reinterpret_cast<int>(&this->makingCharNameFirstByte);
  case LMM_SET_MAKING_CHAR_NAME:
    strcpy(reinterpret_cast<char*>(&this->makingCharNameFirstByte), reinterpret_cast<const char*>(argument1));
    break;
  case LMM_GET_CHAR_PARAM:
    return reinterpret_cast<int>(this->charParams);
  case LMM_SET_CHAR_PARAM: {
    for (int i = 0; i < 8; ++i) {
      this->charParams[i] = reinterpret_cast<const int*>(argument1)[i];
    }
    break;
  }
  case LMM_PASSWORD:
    strcpy(this->m_password, reinterpret_cast<const char*>(argument1));
    break;
  case LMM_ID:
    strcpy(this->m_accountId, reinterpret_cast<const char*>(argument1));
    strcpy(g_session.m_selectedAccountText, reinterpret_cast<const char*>(argument1));
    break;
  case LMM_SET_AUTH_CODE:
    strcpy(this->m_authCode, reinterpret_cast<const char*>(argument1));
    break;
  case LMM_SELECT_CHARACTER: {
    g_session.selectedCharacterSlot = g_charInfo.slot;
    g_windowMgr.LoadShortcutItems();
    for (int i = 0; i < this->characterCount; ++i) {
      if (g_charInfo.slot == this->characters[i].slot) {
        g_session.m_charSlot = this->characters[i].slot;
        g_session.SetJob(this->characters[i].job);
        g_session.m_gid = this->characters[i].gid;
        g_session.m_moveSpeed = this->characters[i].speed;
        g_session.InvalidateWindowFrames();
        g_session.m_level = this->characters[i].level;
        g_session.InvalidateWindowFrames();
        g_session.m_skillPoint = this->characters[i].skillPoint;
        g_session.InvalidateWindowFrames();
        g_session.m_statusPoint = this->characters[i].jobPoint;
        g_session.InvalidateWindowFrames();
        g_session.m_standardStats[0] = this->characters[i].stats[0];
        g_session.InvalidateWindowFrames();
        g_session.m_standardStats[1] = this->characters[i].stats[1];
        g_session.InvalidateWindowFrames();
        g_session.m_standardStats[2] = this->characters[i].stats[2];
        g_session.InvalidateWindowFrames();
        g_session.m_standardStats[3] = this->characters[i].stats[3];
        g_session.InvalidateWindowFrames();
        g_session.m_standardStats[4] = this->characters[i].stats[4];
        g_session.InvalidateWindowFrames();
        g_session.m_standardStats[5] = this->characters[i].stats[5];
        g_session.InvalidateWindowFrames();
        g_session.m_exp = this->characters[i].exp;
        g_session.InvalidateWindowFrames();
        const int hp = static_cast<int>(this->characters[i].hp);
        if (g_session.hp != hp) {
          g_session.hp = hp;
          g_session.RefreshHpSpWindows();
        }
        const int maxHp = static_cast<int>(this->characters[i].maxHp);
        if (g_session.maxHp != maxHp) {
          g_session.maxHp = maxHp;
          g_session.RefreshHpSpWindows();
        }
        const int sp = static_cast<int>(this->characters[i].sp);
        if (g_session.m_sp != sp) {
          g_session.m_sp = sp;
          g_session.RefreshHpSpWindows();
        }
        const int maxSp = static_cast<int>(this->characters[i].maxSp);
        if (g_session.m_maxSp != maxSp) {
          g_session.m_maxSp = maxSp;
          g_session.RefreshHpSpWindows();
        }
        g_session.m_zeny = this->characters[i].zeny;
        g_session.RefreshHpSpWindows();
        g_session.InvalidateWindowFrames();
        g_session.m_jobExp = this->characters[i].jobExp;
        g_session.InvalidateWindowFrames();
        g_session.m_karma = this->characters[i].karma;
        g_session.InvalidateWindowFrames();
        g_session.m_manner = this->characters[i].manner;
        g_session.InvalidateWindowFrames();
        g_session.m_jobLevel = this->characters[i].jobLevel;
        g_session.InvalidateWindowFrames();
        g_session.m_characterFlags = this->characters[i].characterFlags;
        g_session.m_head = this->characters[i].head;
        g_session.m_weaponLook = 0;
        g_session.m_accessory = this->characters[i].accessory;
        g_session.m_shield = this->characters[i].shield;
        g_session.UpdateBodyStyle(this->characters[i].job, this->characters[i].bodyStyle, this->characters[i].bodyCostume);
        g_session.m_headPalette = this->characters[i].headPalette;
        g_session.m_accessory2 = this->characters[i].accessory2;
        g_session.m_accessory3 = this->characters[i].accessory3;
        g_session.m_robe = this->characters[i].robe;
        g_session.m_bodyCostume = this->characters[i].bodyCostume;
        g_session.m_bodyState = this->characters[i].bodyState;
        g_session.m_healthState = this->characters[i].healthState;
        g_session.m_jobFlags = this->characters[i].jobFlags;
        return 0;
      }
    }
    break;
  }
  case LMM_GOTOSELECTACCOUNT:
    if (argument2 == 201) {
      g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
      return 0;
    }
    this->pendingCursorType = LOGIN_STATE_SELECT_ACCOUNT;
    break;
  case LMM_SELECTACCOUNT:
    this->selectedAccount = argument1;
    g_session.m_selectedAccount = argument1;
    TraceSelection(argument1);
    if (g_serviceType == ServiceUae) {
      std::string suffix;
      if (argument1 == 1) {
        g_windowMgr.tipOfTheDayEnglish = true;
        g_serverLanguage->alternateLanguage = static_cast<std::uint16_t>(argument1);
        g_serverLanguage->SetServicePrefix(OBFUSCATE_KEY("uae\\", 0x23BBD58F8B5FF5C9ULL).Text());
        suffix = OBFUSCATE_KEY("uae\\", 0x0B7109397F6B1387ULL).Text();
      } else {
        g_windowMgr.tipOfTheDayEnglish = false;
        g_serverLanguage->alternateLanguage = 9;
        g_serverLanguage->SetServicePrefix(OBFUSCATE_KEY("english\\", 0x03772763F96D9DA5ULL).Text());
        suffix = OBFUSCATE_KEY("english\\", 0xEDC74F6D13DF71EFULL).Text();
      }
      g_session.ReloadLanguageTables();
      g_session.IgnoreText(suffix);
    }
    this->pendingCursorType = (g_serviceType == ServiceThai || g_serviceType == ServicePhilippine) ? LOGIN_STATE_RESET_LOGIN : LOGIN_STATE_LOGIN;
    break;
  case LMM_SELECTACCOUNT2:
    this->selectedSecondaryAccount = argument1;
    this->accountInfo.clear();
    TraceSelectionRange(this->selectedAccount, this->selectedSecondaryAccount);
    this->pendingCursorType = LOGIN_STATE_LOGIN;
    break;
  case LMM_GOTO_LOGIN:
    GetRagConnection().Close();
    g_charServerAccountIdPending = 0;
    this->pendingCursorType = LOGIN_STATE_LOGIN;
    break;
  case LMM_SET_LOGIN_EXTRA:
    strcpy(this->loginExtra, reinterpret_cast<const char*>(argument1));
    break;
  case LMM_DISCONNECT_ACSVR:
    GetRagConnection().Close();
    if (
      g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0) != ID_CONNECTION_FAILED_UNUSED_269
    ) {
      this->otpStarted = timeGetTime();
      g_charServerAccountIdPending = 0;
      this->pendingCursorType = LOGIN_STATE_LOGIN;
    }
    break;
  case LMM_SELECTSVR: {
    this->selectedServer = argument1;
    if (argument1 == -1) {
      break;
    }

    ServerAddress2* servers = this->serverList;
    if (servers[argument1].address.state != SERVER_ACCESS_PAY) {
      g_session.m_worldName.assign(servers[argument1].address.name, std::strlen(servers[argument1].address.name));
      ConnectionEndpoint endpoint;
      wsprintfA(
        endpoint.address, OBFUSCATE_KEY("%d.%d.%d.%d", 0xF161095D0DE18F95ULL).Text(), servers[this->selectedServer].address.ip & 0xFF,
        (servers[this->selectedServer].address.ip >> 8) & 0xFF, (servers[this->selectedServer].address.ip >> 16) & 0xFF,
        servers[this->selectedServer].address.ip >> 24
      );
      endpoint.port = servers[this->selectedServer].address.port;
      StringFormat(
        endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1), OBFUSCATE_KEY("%s", 0x2BAD156DE3E1F9D9ULL).Text(),
        servers[this->selectedServer].domain
      );
      g_charServerEndpoint = endpoint;
      g_charServerIp = servers[this->selectedServer].address.ip;
      g_session.m_serverName = servers[this->selectedServer].address.name;
      CCheckAttendanceMgr* attendanceMgr = g_checkAttendanceMgr;
      attendanceMgr->LoadLocal(g_session.m_serverName);
      this->pendingCursorType = LOGIN_STATE_CONNECT_CHARACTER_SERVER;
      return 0;
    }

    g_windowMgr.Confirm(LookupMessage(MSI_CANT_CONNECT_TO_PAY_SERVER), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->pendingCursorType = LOGIN_STATE_SELECT_SERVER;
    break;
  }
  case LMM_SENDCHARINFO:
    this->pendingCursorType = LOGIN_STATE_REQUEST_CREATE_CHARACTER;
    break;
  case LMM_CANCEL:
    if (this->cursorType == LOGIN_STATE_SELECT_SERVER || this->cursorType == LOGIN_STATE_SELECT_REPLAY) {
      GetRagConnection().Close();
      g_charServerAccountIdPending = 0;
      this->pendingCursorType = LOGIN_STATE_LOGIN;
    } else if (this->cursorType == LOGIN_STATE_SELECT_MAP) {
      this->pendingCursorType = LOGIN_STATE_SELECT_CHARACTER;
    }
    break;
  case LMM_GET_BILLING_INFO: {
    char* output = reinterpret_cast<char*>(argument1);
    std::uint32_t time;
    switch (this->slotExtension.code) {
    case SLOT_BILLING_MONTHLY_CARD:
      time = this->slotExtension.time1;
      std::sprintf(output, LookupMessage(MSI_BILLING_100), time / 60);
      break;
    case SLOT_BILLING_TIME_CARD:
      time = this->slotExtension.time1;
      std::sprintf(output, LookupMessage(MSI_BILLING_200), time / 3600, (time / 60) % 60, time % 60);
      break;
    case SLOT_BILLING_FREE:
      std::sprintf(output, LookupMessage(MSI_BILLING_300));
      break;
    case SLOT_BILLING_FREE_PERIOD:
      time = this->slotExtension.time2 - this->slotExtension.time1;
      std::sprintf(output, LookupMessage(MSI_BILLING_400), time / 3600, (time / 60) % 60, time % 60);
      break;
    case SLOT_BILLING_INTERNET_CAFE_CARD:
      if (this->slotExtension.time1) {
        time = this->slotExtension.time1;
        std::sprintf(output, LookupMessage(MSI_BILLING_500), time / 3600, (time / 60) % 60, time % 60);
      } else {
        time = this->slotExtension.time2;
        std::sprintf(output, LookupMessage(MSI_BILLING_501), time / 3600, (time / 60) % 60, time % 60);
      }
      break;
    case SLOT_BILLING_INTERNET_CAFE_FREE_PERIOD:
      std::sprintf(output, LookupMessage(MSI_BILLING_600));
      break;
    case SLOT_BILLING_INTERNET_CAFE_FREE:
      std::sprintf(output, LookupMessage(MSI_BILLING_700));
      break;
    case SLOT_BILLING_TIME_CARD_REGION:
      std::sprintf(output, LookupMessage(MSI_BILLING_800));
      break;
    default:
      std::sprintf(output, LookupMessage(MSI_CHARACTER_INFO));
      break;
    }
    break;
  }
  case LMM_SELECT_REPLAY_DATA:
    GetRagConnection().m_replayMode = 1;
    this->pendingCursorType = LOGIN_STATE_SELECT_REPLAY;
    break;
  case LMM_START_REPLAY:
    g_session.SetFlag(Replay::Instance().header.sessionSyncValue);
    this->pendingCursorType = LOGIN_STATE_PLAY_REPLAY;
    break;
  case LMM_REPLAY_SELECT_SERVER:
    GetRagConnection().m_replayMode = 0;
    g_session.m_aid = ReplayFileList::Instance().aid;
    g_session.SetFlag(ReplayFileList::Instance().sex);
    this->pendingCursorType = LOGIN_STATE_SELECT_SERVER;
    break;
  case LMM_SELECT_MAP:
    if (argument1 != -1) {
      MapStateEntry entry;
      entry.index = this->mapStates[argument1].index;
      this->mapStates.clear();
      this->mapStates.push_back(entry);
      this->pendingCursorType = LOGIN_STATE_REQUEST_SELECT_MAP;
    }
    break;
  default:
    return CMode::SendMsg(event, argument1, argument2, argument3, 0);
  }
  return 0;
}

#pragma pack(push, 1)
struct ZoneLoginPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char code[4];
  /* 0006 */ char name[25];
  /* 001F */ char password[32];
  /* 003F */ char extra[5];
};

struct AccountLoginPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t version;
  /* 0006 */ char name[24];
  /* 001E */ char password[24];
  /* 0036 */ unsigned char clientType;
};

struct SsoLoginPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t length;
  /* 0004 */ std::uint32_t version;
  /* 0008 */ unsigned char clientType;
  /* 0009 */ char name[51];
  /* 003C */ char mac[17];
  /* 004D */ char ip[15];
  /* 005C */ char token[0];
};

constexpr std::int16_t kStoveLoginPacketId = 0xC0E;

struct StoveLoginPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t version;
  /* 0006 */ unsigned char clientType;
  /* 0007 */ char ip[16];
  /* 0017 */ char mac[18];
  /* 0029 */ char memberNumber[24];
  /* 0041 */ char gameUserId[24];
  /* 0059 */ char accessToken[600];
};

struct CharServerEnterPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int authCode;
  /* 000A */ int userLevel;
  /* 000E */ std::uint16_t clientType;
  /* 0010 */ unsigned char sex;
};

struct SelectCharacterPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char slot;
};

struct MakeCharacterPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[24];
  /* 001A */ unsigned char slot;
  /* 001B */ std::int16_t headPalette;
  /* 001D */ std::int16_t head;
  /* 001F */ int job;
  /* 0023 */ unsigned char sex;
};

struct DeleteCharacterPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ char code[6];
};

struct DeleteCharacterEmailPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t gid;
  /* 0006 */ char code[50];
};

struct SelectMapPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char slot;
  /* 0003 */ unsigned char map;
};
#pragma pack(pop)

static_assert(sizeof(ZoneLoginPacket) == 0x44);
static_assert(sizeof(AccountLoginPacket) == 0x37);
static_assert(sizeof(CharServerEnterPacket) == 0x11);
static_assert(sizeof(MakeCharacterPacket) == 0x24);
static_assert(sizeof(DeleteCharacterEmailPacket) == 0x38);
namespace {
  struct RandomKeySource {
    /* 0000 */ std::mt19937 m_engine;
    /* 1388 */ std::uniform_int_distribution<int> m_distribution;

    // INLINED
    explicit RandomKeySource(unsigned int seed) : m_engine(seed), m_distribution(0, 61) {
    }

    // INLINED
    int Next() {
      return this->m_distribution(this->m_engine);
    }
  };
}

// OFFSET: 0x00D8C020
// FUNCTION: fn_22254
std::string GenerateRandomKey(unsigned int length, unsigned int seed) {
  // STRING: st_16858
  static const char characters[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
  RandomKeySource source(seed);
  std::string key;
  key.reserve(length);
  for (unsigned int index = 0; index < length; ++index) {
    key.push_back(characters[source.Next()]);
  }
  return key;
}

// OFFSET: 0x00D93B20
// FUNCTION: fn_22297
void CLoginMode::OnChangeState(int value) {
  this->otpStarted = timeGetTime();
  g_windowMgr.Shutdown();
  this->tooltip = nullptr;
  g_session.quitBlocked = 0;
  this->connectionReady = 1;

  switch (value) {
  case LOGIN_STATE_WARNING: {
    if (g_serviceType == ServiceKorea) {
      constexpr std::array<char, 44> source = OBFUSCATE_SOURCE("유저인터페이스\\login_interface\\warning2.bmp", 0xF3CB6F7711A71B6DULL);
      this->wallpaperName = std::string(OBFUSCATE_DECRYPT(0xF3CB6F7711A71B6DULL, source));
    } else {
      this->wallpaperName = std::string(OBFUSCATE_TEXT("유저인터페이스\\login_interface\\warning.bmp", 0x839B27DF8F5967B3ULL));
    }
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    if (g_replayMode) {
      ReplayFileList::Instance().SetReplay(&Replay::Instance());
      g_windowMgr.EnsureWindow(WID_NOTICECONFIRMWND)->SendMsg(nullptr, UM_SET_TARGET, LMM_SELECT_REPLAY_DATA, 0, 0, 0);
    } else {
      g_windowMgr.EnsureWindow(WID_NOTICECONFIRMWND)->SendMsg(nullptr, UM_SET_TARGET, LMM_GOTOSELECTACCOUNT, 0, 0, 0);
    }
    break;
  }
  case LOGIN_STATE_LICENSE: {
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    this->wallpaperName = g_loginWallpaperName;
    UIWindow* window = g_windowMgr.EnsureWindow(WID_SAYDIALOGWND);
    window->Resize(400, 300);
    window->Move(UIWindowMgr::CenterOnViewportX(120), UIWindowMgr::CenterOnViewportY(90));
    constexpr std::array<char, 13> disagreeSource = OBFUSCATE_SOURCE("btn_disagree", 0x9FED7DA189490D5DULL);
    window->SendMsg(nullptr, UM_ADD_BUTTON, ID_CLOSE, reinterpret_cast<std::intptr_t>(OBFUSCATE_DECRYPT(0x9FED7DA189490D5DULL, disagreeSource)), 0, 0);
    window->SendMsg(
      nullptr, UM_ADD_BUTTON, ID_NEXT, reinterpret_cast<std::intptr_t>([] {
        constexpr auto crypted = OBFUSCATE_SOURCE("btn_agree", 0x452FEF0D7FC95565ULL);
        constexpr std::array<char, sizeof(crypted.data)> source0 = crypted;
        constexpr std::array<char, sizeof(crypted.data)> source1 = source0;
        thread_local EncryptedName<sizeof(source1), 0x452FEF0D7FC95565ULL> name(source1);
        return name.Text();
      }()),
      0, 0
    );
    if (g_serviceType == ServiceIndonesia) {
      window->SendMsg(nullptr, UM_SETSAYDIALOG, reinterpret_cast<std::intptr_t>(GetLicenceText()), 0, 53, 0);
    } else {
      window->SendMsg(nullptr, UM_SETSAYDIALOG, reinterpret_cast<std::intptr_t>(GetLicenceText()), 0, 58, 0);
    }
    window->SendMsg(nullptr, UM_SET_TARGET, LMM_GOTOSELECTACCOUNT, 0, 0, 0);
    break;
  }
  case LOGIN_STATE_SELECT_ACCOUNT:
  case LOGIN_STATE_RESET_LOGIN:
    this->SendMsg(LMM_RESET_TO_LOGIN, 0, 0, 0, 0);
    if (false) {
      { CAccountLinkedUserDataMgr d; d.Reset(); (void)&d; }
      { CAccountLinkedUserDataMgr d; d.Reset(); (void)&d; }
      { CAccountLinkedUserDataMgr d; d.Reset(); (void)&d; }
      { CAccountLinkedUserDataMgr d; d.Reset(); (void)&d; }
      { CAccountLinkedUserDataMgr d; d.Reset(); (void)&d; }
      CRijndael* deadCipher = reinterpret_cast<CRijndael*>(this);
      volatile int deadSink = 0;
#define DEAD_INLINE_STEP_1() deadSink = deadCipher->GetKeyLength();
#define DEAD_INLINE_STEP_8() \
  DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1() \
  DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1()
#define DEAD_INLINE_STEP_64() \
  DEAD_INLINE_STEP_8() DEAD_INLINE_STEP_8() DEAD_INLINE_STEP_8() DEAD_INLINE_STEP_8() \
  DEAD_INLINE_STEP_8() DEAD_INLINE_STEP_8() DEAD_INLINE_STEP_8() DEAD_INLINE_STEP_8()
      DEAD_INLINE_STEP_64() DEAD_INLINE_STEP_64() DEAD_INLINE_STEP_64() DEAD_INLINE_STEP_64()
      DEAD_INLINE_STEP_8() DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1()
      DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1() DEAD_INLINE_STEP_1()
#undef DEAD_INLINE_STEP_64
#undef DEAD_INLINE_STEP_8
#undef DEAD_INLINE_STEP_1
    }
    break;
  case LOGIN_STATE_CONNECT_AGENCY: {
    ConnectionEndpoint endpoint{};
    if (!std::strstr(g_session.m_launchServerName, "Dev")) {
      const int port = rand() % 3 + 6951;
      const char* hostText = OBFUSCATE_DECRYPT(0x7941D76335CFA14FULL, OBFUSCATE_SOURCE_ARRAY_CHAR("kro-agency.ragnarok.co.kr", 0x7941D76335CFA14FULL));
      StringFormat(
        endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1), OBFUSCATE_TEXT("%s:%d", 0x7321C3814F8799E1ULL), hostText, port
      );
    } else {
      const char* hostText = [] {
        constexpr auto crypted = OBFUSCATE_SOURCE("kro-qm-agency.ragnarok.co.kr:6951", 0x7115D9F973F913C9ULL);
        constexpr std::array<char, sizeof(crypted.data)> source0 = crypted;
        constexpr std::array<char, sizeof(crypted.data)> source1 = source0;
        thread_local EncryptedName<sizeof(source1), 0x7115D9F973F913C9ULL> name(source1);
        return name.Text();
      }();
      StringFormat(
        endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1), OBFUSCATE_BYTES_TEXT("%s", 0xCB1D253B7FE1F563ULL), hostText
      );
    }

    this->connectionReady = GetRagConnection().Connect(endpoint);
    if (this->connectionReady) {
      ZoneLoginPacket packet{};
      packet.id = ID_CT_AUTH;
      const std::array<std::uint8_t, 5> codeSource = OBFUSCATE_SOURCE_BYTES(5, "0011", 0x793F370985ED674FULL);
      thread_local EncryptedName<sizeof(codeSource), 0x793F370985ED674FULL> code(codeSource);
      std::memcpy(packet.code, code.Text(), sizeof(packet.code));
      StringFormat(packet.name, sizeof(packet.name), static_cast<std::size_t>(-1), OBFUSCATE_BYTES_TEXT("%s", 0x234977DDB54BC71DULL), this->m_accountId);
      char password[33] = {};
      StringFormat(password, sizeof(password), static_cast<std::size_t>(-1), OBFUSCATE_ARRAY("%s", 0xEF6D1D893F2B2DC5ULL, char).Text(), this->m_password);
      DecryptRijndael256(password, packet.password);
      StringFormat(
        packet.extra, sizeof(packet.extra), static_cast<std::size_t>(-1),
        [] {
          constexpr auto crypted = OBFUSCATE_SOURCE("%s", 0x39A39F87DD5F535BULL);
          constexpr std::array<char, sizeof(crypted.data)> source0 = crypted;
          thread_local EncryptedName<sizeof(source0), 0x39A39F87DD5F535BULL> name(source0);
          return name.Text();
        }(),
        this->loginExtra
      );
      GetRagConnection().Send(sizeof(packet), &packet);
      this->otpStarted = timeGetTime();
      this->waitWnd = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
      this->waitWnd->SetMessage(LookupMessage(MSI_WAITING_RESPONSE_FROM_SERVER), 16, 1);
    } else {
      GetRagConnection().Close();
      if (g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), 1, true, true, 0, "메시지", 280, 120, 0) != ID_CONNECTION_FAILED_UNUSED_269) {
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
    }
    break;
  }
  case LOGIN_STATE_LOGIN:
    g_accountLinkedUserDataMgr->Reset();
    g_characterLinkedUserDataMgr->Reset();
    g_session.m_storeInfoBackup.Reset();
    g_guildMgr->m_guilds.clear();
    g_emblemDataMgr->RefreshUrls();
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    if (!g_session.m_launchPassCommandLine) {
      if (g_session.m_loginModeFlag == true) {
        this->otpStarted = timeGetTime();
        g_charServerAccountIdPending = 0;
        this->loginResponseReceived = false;
        this->otpPending = false;
        SecureZeroMemory(g_session.m_loginToken, sizeof(g_session.m_loginToken));
      }

      if (std::strcmp(g_session.m_loginToken, "") == 0) {
        g_session.m_loginModeFlag = true;
        if (!g_windowMgr.LookupWindow(WID_LOGINWND)) {
          g_windowMgr.EnsureWindow(WID_LOGINWND);
        }
        break;
      }

      if (g_session.m_launchAccountEnabled == true) {
        g_session.m_launchAccountEnabled = false;
      } else {
        g_modeMgr.Quit();
        break;
      }
    }
    this->pendingCursorType = LOGIN_STATE_CONNECT_ACCOUNT_SERVER;
    break;
  case LOGIN_STATE_SELECT_SERVER: {
    Replay::Instance().SetState(REPLAY_STATE_IDLE);
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    UISelectServerWnd* window = static_cast<UISelectServerWnd*>(g_windowMgr.EnsureWindow(WID_SELECTSERVERWND));
    window->SendMsg(
      nullptr, UM_SET_TARGET, LMM_SELECTSVR, reinterpret_cast<std::intptr_t>(OBFUSCATE_ARRAY("NUMSERVER", 0x6FE153231D879777ULL, char).Text()), 0, 0
    );
    for (int i = 0; i < this->serverCount; ++i) {
      const ServerAddress2& server = this->serverList[i];
      char text[64];
      std::memset(text, 0, sizeof(text));
      if (server.address.property == 1) {
        std::sprintf(text, LookupMessage(MSI_SERVER_PROPERTY_NEW));
      }
      std::sprintf(text + std::strlen(text), server.address.name);
      {
        std::string status;
        std::string green("^00B509");
        std::string orange("^FF7800");
        std::string red("^FF0000", 7);
        std::string purple("^BA00FF", 7);
        switch (server.address.userCount) {
        case SERVER_LOAD_NICE:
          status = static_cast<const std::string&>(FormatOwnedString("%s%s  ^000000%s", green.c_str(), LookupMessage(MSI_SERVER_USERCOUNT_STATE_NICE), text));
          break;
        case SERVER_LOAD_NORMAL:
          status =
            static_cast<const std::string&>(FormatOwnedString("%s%s  ^000000%s", orange.c_str(), LookupMessage(MSI_SERVER_USERCOUNT_STATE_NORMAL), text));
          break;
        case SERVER_LOAD_BUSY:
          status = static_cast<const std::string&>(FormatOwnedString("%s%s  ^000000%s", red.c_str(), LookupMessage(MSI_SERVER_USERCOUNT_STATE_BUSY), text));
          break;
        case SERVER_LOAD_VERY_BUSY:
          status =
            static_cast<const std::string&>(FormatOwnedString("%s%s  ^000000%s", purple.c_str(), LookupMessage(MSI_SERVER_USERCOUNT_STATE_VERY_BUSY), text));
          break;
        }

        switch (server.address.state) {
        case SERVER_ACCESS_ADULT:
          status.append(LookupMessage(MSI_SERVER_PROPERTY_ADULT_NO_COUNT));
          break;
        case SERVER_ACCESS_PAY:
          status.append(LookupMessage(MSI_SERVER_PROPERTY_PAY_NO_COUNT));
          break;
        case SERVER_ACCESS_FREE:
          status.append(LookupMessage(MSI_SERVER_PROPERTY_FREE_NO_COUNT));
          break;
        }

        if (!status.empty()) {
          strcpy_s(text, sizeof(text), status.c_str());
        }
      }
      window->m_serverList->AddLine(text);
    }

    window->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
    break;
  }
  case LOGIN_STATE_SELECT_CHARACTER:
    g_screenShakeDuration = 0;
    g_statusRefreshSuppressed = 0;
    g_skillTooltipActive = 0;
    g_session.cartCount = 0;
    g_session.cartWeight = 0;
    g_session.petJob = -1;
    g_session.SetEquippedArrowIndex(0);
    g_session.guildLeader = 0;
    g_renewQuestMgr->m_ongoingQuests.clear();
    g_session.ClearAchievements();
    g_nProtectGameGuardMgr->IncrementCounter();
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    g_rodexMailStore->Clear();
    if (UINewSelectCharWnd* window = dynamic_cast<UINewSelectCharWnd*>(static_cast<UIFrameWnd*>(g_windowMgr.EnsureWindow(WID_NEWSELECTCHARWND)))) {
      window->m_gameStartPending = false;
    }
    g_session.ClearStoreSearchResults();
    g_session.ClearPairValues(1, 1, 1);
    g_windowMgr.CloseWindow(WID_REPLAYRECCONTROLWND);
    g_windowMgr.CloseWindow(WID_ROULLETTEWND);
    g_session.RestoreSelectionItems();
    g_session.ClearItemQuantities();
    g_session.ClearInventory();
    g_session.ResetEquipment();
    g_session.ResetCostumeItems();
    g_session.ClearMerchantShopItems();
    g_session.ResetSwapCostumeItems();
    g_session.ResetSwapEquippedItems();
    switch (g_session.m_passwordWndMode) {
    case PASSWORDWND_MODE_ASK:
      g_session.m_passwordInputAlternate = false;
      g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
      g_windowMgr.EnsureWindow(WID_SECONDPASSWORDINPUTWND);
      break;
    case PASSWORDWND_MODE_NOTSET:
      g_session.m_passwordInputAlternate = true;
      g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
      g_windowMgr.EnsureWindow(WID_SECONDPASSWORDEDITWND);
      g_windowMgr.secondPasswordEditWnd->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_STORE_PASSWORD, 0, 0, 0);
      g_windowMgr.secondPasswordEditWnd->SendMsg(nullptr, UM_COMMAND, ID_OK, 1, 0, 0);
      break;
    case PASSWORDWND_MODE_NEW:
      g_session.m_passwordInputAlternate = true;
      g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
      g_windowMgr.EnsureWindow(WID_SECONDPASSWORDEDITWND);
      break;
    case PASSWORDWND_MODE_EXPIRED:
      g_session.m_passwordInputAlternate = false;
      g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
      g_windowMgr.EnsureWindow(WID_SECONDPASSWORDINPUTWND);
      g_windowMgr.secondPasswordInputWnd->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_STORE_PASSWORD, 0, 0, 0);
      break;
    }
    break;
  case LOGIN_STATE_CREATE_CHARACTER:
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    g_windowMgr.EnsureWindow(WID_NEWMAKECHARWND);
    break;
  case LOGIN_STATE_CONNECT_ACCOUNT_SERVER: {
    g_playerNameDictionary->Clear();
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    ConnectionEndpoint endpoint;
    if (!std::strstr(g_session.m_launchServerName, "Dev")) {
      StringFormat(
        endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1), OBFUSCATE_BYTES_TEXT("%s", 0x33133B977BCD03CDULL), [] {
          constexpr auto crypted = OBFUSCATE_SOURCE("kro-acc1.ragnarok.co.kr:6900", 0x2FEB8739E5975BD1ULL);
          constexpr std::array<char, sizeof(crypted.data)> source0 = crypted;
          constexpr std::array<char, sizeof(crypted.data)> source1 = source0;
          constexpr std::array<char, sizeof(crypted.data)> source2 = source1;
          constexpr std::array<char, sizeof(crypted.data)> source3 = source2;
          thread_local EncryptedName<sizeof(source3), 0x2FEB8739E5975BD1ULL> name(source3);
          return name.Text();
        }()
      );
    } else {
      StringFormat(
        endpoint.overrideAddress, sizeof(endpoint.overrideAddress), static_cast<std::size_t>(-1),
        OBFUSCATE_DECRYPT(0x6BA1C1132F033B75ULL, OBFUSCATE_SOURCE_ARRAY_CHAR("%s", 0x6BA1C1132F033B75ULL)),
        OBFUSCATE_ARRAY_TEXT("kro-qm-1a.ragnarok.co.kr:6900", 0xA12DAB392545D72FULL, char)
      );
    }

    this->connectionReady = GetRagConnection().Connect(endpoint);
    if (this->connectionReady) {
      g_packetReassembler->Notify(2);
      this->SendExecutableDigest();
      if (g_serviceType != ServiceKorea && g_serviceType != ServiceFrance && g_serviceType != ServiceBrazil) {
        AccountLoginPacket packet;
        packet.id = ID_CA_LOGIN;
        std::memcpy(packet.name, this->m_accountId, sizeof(packet.name));
        packet.version = g_serviceFlag07;
        if (g_serviceType == ServicePhilippine) {
          char password[24];
          DecryptAES(this->m_password, password, sizeof(password));
          std::memcpy(packet.password, password, sizeof(packet.password));
        } else if (g_serviceType == ServiceTaiwan) {
          DecryptRijndael192(this->m_password, packet.password);
        } else {
          std::memcpy(packet.password, this->m_password, sizeof(packet.password));
        }
        packet.clientType = static_cast<unsigned char>(GetClientType());
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      } else if (g_session.m_launchPassCommandLine) {
        StoveLoginPacket packet;
        std::memset(packet.ip, 0, sizeof(packet) - offsetof(StoveLoginPacket, ip));
        packet.id = kStoveLoginPacketId;
        packet.version = g_serviceFlag07;
        packet.clientType = static_cast<unsigned char>(GetClientType());
        char hostName[100];
        gethostname(hostName, sizeof(hostName));
        const char* ip;
        hostent* resolved = gethostbyname(hostName);
        if (resolved == nullptr) {
          ip = OBFUSCATE_ARRAY("111.111.111.111", 0x4F637DC51307B759ULL, char).Text();
        } else {
          ip = inet_ntoa(*reinterpret_cast<in_addr*>(resolved->h_addr_list[0]));
        }
        StringFormat(packet.ip, sizeof(packet.ip), static_cast<std::size_t>(-1), ip);
        StringFormat(packet.mac, sizeof(packet.mac), static_cast<std::size_t>(-1), GetMacAddress().c_str());
        StringFormat(packet.memberNumber, sizeof(packet.memberNumber), static_cast<std::size_t>(-1), g_stoveMgr->m_memberNumber);
        StringFormat(packet.gameUserId, sizeof(packet.gameUserId), static_cast<std::size_t>(-1), g_stoveMgr->m_gameUserId);
        StringFormat(packet.accessToken, sizeof(packet.accessToken), static_cast<std::size_t>(-1), g_stoveMgr->GetAccessToken());
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      } else {
        SsoLoginPacket packet;
        packet.id = ID_CA_SSO_LOGIN_REQ;
        packet.version = g_serviceFlag07;
        packet.clientType = static_cast<unsigned char>(GetClientType());
        std::strncpy(packet.mac, GetMacAddress().c_str(), sizeof(packet.mac));
        std::strncpy(packet.name, g_session.m_launchAccountPassword, std::strlen(g_session.m_launchAccountPassword));
        packet.name[std::strlen(g_session.m_launchAccountPassword)] = '\0';
        char hostName[100];
        gethostname(hostName, sizeof(hostName));
        hostent* resolved = gethostbyname(hostName);
        if (resolved == nullptr) {
          std::strcpy(packet.ip, OBFUSCATE_ARRAY_TEXT("111.111.111.111", 0x2DCB7567394DC1ABULL, char));
        } else {
          std::strcpy(packet.ip, inet_ntoa(*reinterpret_cast<in_addr*>(resolved->h_addr_list[0])));
        }
        const std::size_t tokenLength = std::strlen(g_session.m_loginToken);
        packet.length = static_cast<std::uint16_t>(tokenLength + offsetof(SsoLoginPacket, token));
        char buffer[592];
        std::memcpy(&buffer, &packet, offsetof(SsoLoginPacket, token));
        std::memcpy(buffer + offsetof(SsoLoginPacket, token), g_session.m_loginToken, tokenLength);
        GetRagConnection().Send(packet.length, &buffer);
      }
      UIWaitWnd* waitWindow = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
      waitWindow->SetMessage(LookupMessage(MSI_WAITING_RESPONSE_FROM_SERVER), 16, 1);
    } else {
      GetRagConnection().Close();
      if (g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), 1, true, true, 0, "메시지", 280, 120, 0) != ID_CONNECTION_FAILED_UNUSED_269) {
        g_charServerAccountIdPending = 0;
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
    }
    break;
  }
  case LOGIN_STATE_MOBILE_OTP:
    g_windowMgr.EnsureWindow(WID_LOGINOTPWND);
    break;
  case LOGIN_STATE_CONNECT_CHARACTER_SERVER: {
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    g_session.m_partyBooking.Reset();
    GetRagConnection().Close();
    this->connectionReady = GetRagConnection().Connect(g_charServerEndpoint);
    if (!this->connectionReady) {
      GetRagConnection().Close();
      if (g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), 1, true, true, 0, "메시지", 280, 120, 0) != ID_CONNECTION_FAILED_UNUSED_269) {
        g_charServerAccountIdPending = 0;
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
      break;
    }

    g_packetReassembler->Notify(2);
    g_charServerAccountIdPending = 1;
    CharServerEnterPacket packet;
    packet.id = ID_CH_ENTER;
    packet.clientType = 0;
    packet.aid = g_session.m_aid;
    packet.authCode = g_session.m_authCode;
    packet.userLevel = g_session.m_userLevel;
    packet.sex = static_cast<unsigned char>(g_session.m_sex);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    UIWaitWnd* waitWindow = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
    waitWindow->SetMessage(LookupMessage(MSI_WAITING_RESPONSE_FROM_SERVER), 16, 1);
    CAccountLinkedUserDataMgr* userDataMgr = g_accountLinkedUserDataMgr;
    userDataMgr->Load(g_session.m_aid, g_session.m_worldName);
    break;
  }
  case LOGIN_STATE_REQUEST_CREATE_CHARACTER: {
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    MakeCharacterPacket packet;
    packet.id = ID_CH_MAKE_CHAR_TRIBE;
    std::memcpy(packet.name, g_charInfo.name, sizeof(packet.name));
    packet.headPalette = g_charInfo.headPalette;
    packet.head = g_charInfo.head;
    packet.slot = g_charInfo.slot;
    packet.job = g_charInfo.job;
    packet.sex = g_charInfo.sex;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    if (UIWaitWnd* wait = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND))) {
      wait->SetMessage(LookupMessage(MSI_MAKING_CHARACTER), 17, 1);
    }
    break;
  }
  case LOGIN_STATE_REQUEST_DELETE_CHARACTER: {
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    DeleteCharacterPacket packet;
    packet.id = ID_CH_DELETE_CHAR3;
    std::strncpy(packet.code, this->billingInfo, sizeof(packet.code));
    const CharacterInfo* character = reinterpret_cast<const CharacterInfo*>(this->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0));
    packet.gid = character->gid;
    if (g_serviceType == ServiceKorea) {
      if (this->billingInfo[5] == '\0') {
        packet.code[0] = '\0';
      }
    }
    if (g_serviceType == ServiceGermany || g_serviceType == ServiceBrazil || g_serviceType == ServiceAmerica) {
      DeleteCharacterEmailPacket email;
      email.gid = character->gid;
      email.id = ID_CH_DELETE_CHAR2;
      std::strncpy(email.code, this->billingInfo, sizeof(email.code));
      email.code[49] = '\0';
      GetRagConnection().Send(GetRagConnection().GetPacketSize(email.id), &email);
    } else {
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    }
    UIWaitWnd* waitWindow = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
    waitWindow->SetMessage(LookupMessage(MSI_DELETING_CHARACTER), 17, 1);
    break;
  }
  case LOGIN_STATE_REQUEST_SELECT_CHARACTER: {
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    SelectCharacterPacket packet;
    packet.id = ID_CH_SELECT_CHAR;
    packet.slot = g_charInfo.slot;
    g_cashEmotionMgr->ClearOwnedPacks();
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    UIWaitWnd* waitWindow = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
    waitWindow->SetMessage(LookupMessage(MSI_WAITING_RESPONSE_FROM_SERVER), 16, 1);
    break;
  }
  case LOGIN_STATE_CONNECT_ZONE_SERVER: {
    CCharacterLinkedUserDataMgr* userDataMgr = g_characterLinkedUserDataMgr;
    userDataMgr->Load(g_session.m_aid, g_session.m_gid, g_session.m_worldName);
    g_runeSystemMgr->Reset();
    g_session.memorialWindowOpen = 0;
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    this->connectionReady = GetRagConnection().Connect(g_zoneServerEndpoint);
    if (this->connectionReady) {
      g_nProtectGameGuardMgr->IncrementCounter();
      g_packetReassembler->Notify(1);
      char keyName[512];
      std::strcpy(keyName, g_subKey);
      std::strcat(keyName, OBFUSCATE_BYTES_TEXT("\\NeoCash", 0xB39FA7917BCFBB8DULL));
      DWORD category = 0;
      DWORD disposition = 0;
      HKEY key;
      if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, keyName, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
        RegSetValueExA(
          key,
          [] {
            constexpr auto crypted = OBFUSCATE_SOURCE("CASH_CATEGORY", 0x8D1D0FF1AF2B13F7ULL);
            constexpr std::array<char, sizeof(crypted.data)> source0 = crypted;
            constexpr std::array<char, sizeof(crypted.data)> source1 = source0;
            thread_local EncryptedName<sizeof(source1), 0x8D1D0FF1AF2B13F7ULL> name(source1);
            return name.Text();
          }(),
          0, REG_DWORD, reinterpret_cast<const BYTE*>(&category), sizeof(category)
        );
        RegCloseKey(key);
      }

      PACKET_CZ_ENTER2 packet;
      packet.packetType = ID_CZ_ENTER2;
      packet.clientTime = timeGetTime();
      packet.aid = g_session.m_aid;
      packet.gid = g_session.m_gid;
      packet.authCode = g_session.m_authCode;
      packet.sex = static_cast<unsigned char>(g_session.GetCurrentSex());
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      g_session.SetOption(SESSION_OPTION_ZONE_ENTER_PENDING, 1);
      GetRagConnection().SetBlock(1);
      UIWaitWnd* waitWindow = static_cast<UIWaitWnd*>(g_windowMgr.EnsureWindow(WID_WAITWND));
      waitWindow->SetMessage(LookupMessage(MSI_WAITING_RESPONSE_FROM_SERVER), 16, 1);
    } else {
      GetRagConnection().Close();
      if (g_windowMgr.Confirm(LookupMessage(MSI_SERVER_CONNECTION_FAILED), 1, true, true, 0, "메시지", 280, 120, 0) != ID_CONNECTION_FAILED_UNUSED_269) {
        g_charServerAccountIdPending = 0;
        this->pendingCursorType = LOGIN_STATE_LOGIN;
      }
    }
    break;
  }
  case LOGIN_STATE_SELECT_UNION_CHARACTER:
    g_screenShakeDuration = 0;
    g_statusRefreshSuppressed = 0;
    g_skillTooltipActive = 0;
    g_session.petJob = -1;
    g_session.SetEquippedArrowIndex(0);
    this->wallpaperName = g_loginWallpaperName;
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    g_windowMgr.EnsureWindow(WID_SELCHARFORUSERVERWND);
    break;
  case LOGIN_STATE_REPLAY_WARNING: {
    switch (g_serviceType) {
    case ServiceIndonesia:
    case ServiceGermany:
    case ServiceBrazil:
      g_serviceOptions.Set(TT_BOLD_NAME_TYPE_ON_OFF, 0);
      break;
    }
    const unsigned char flags = g_serviceOptions.Get(TT_BOLD_NAME_TYPE_ON_OFF);
    g_session.SetServiceFlags(flags, flags);
    ReplayFileList::Instance().SetReplay(&Replay::Instance());
    this->wallpaperName = std::string([] {
      constexpr auto crypted = OBFUSCATE_SOURCE("유저인터페이스\\login_interface\\warning2.bmp", 0x4F99DF03C3EF31B7ULL);
      constexpr std::array<char, sizeof(crypted.data)> source0 = crypted;
      constexpr std::array<char, sizeof(crypted.data)> source1 = source0;
      thread_local EncryptedName<sizeof(source1), 0x4F99DF03C3EF31B7ULL> name(source1);
      return name.Text();
    }());
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    g_windowMgr.EnsureWindow(WID_NOTICECONFIRMWND)->SendMsg(nullptr, UM_SET_TARGET, LMM_SELECT_REPLAY_DATA, 0, 0, 0);
    break;
  }
  case LOGIN_STATE_OPEN_REPLAY:
    if (ReplayFileList::Instance().Open(REPLAY_FILE_READ, 0, 0) == 1) {
      this->pendingCursorType = LOGIN_STATE_PLAY_REPLAY;
    } else {
      g_windowMgr.Confirm(LookupMessage(MSI_NOT_FOUND_REPLAY_FILE), MESSAGE_BOX_CANCEL, true, true, 0, "메시지", 280, 120, 0);
      this->pendingCursorType = LOGIN_STATE_REPLAY_SERVER_LIST;
    }
    break;
  case LOGIN_STATE_REPLAY_SERVER_LIST:
    this->serverCount = ReplayFileList::Instance().serverCount;
    if (this->serverCount > 100) {
      this->serverCount = 0;
      ReplayFileList::Instance().serverCount = 0;
    }
    for (int i = 0; i < this->serverCount; ++i) {
      std::memcpy(&this->serverList[i], &reinterpret_cast<const ServerAddress2*>(ReplayFileList::Instance().buffer)[i], sizeof(ServerAddress2));
    }
    this->SendMsg(LMM_SELECT_REPLAY_DATA, 0, 0, 0, 0);
  case LOGIN_STATE_SELECT_REPLAY: {
    this->wallpaperName.assign(g_loginWallpaperName);
    g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->wallpaperName.c_str()))));
    UISelectReplayDataWnd* window = static_cast<UISelectReplayDataWnd*>(g_windowMgr.EnsureWindow(WID_SELECTREPLAYDATAWND));
    ReplayFileList::Instance().Refresh();
    const int count = static_cast<int>(ReplayFileList::Instance().files.size());
    for (int i = 0; i < count; ++i) {
      window->m_list->AddLine(ReplayFileList::Instance().FileName(i));
    }
    window->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
    ReplayFileList::Instance().serverCount = this->serverCount;
    if (this->serverCount > 100) {
      this->serverCount = 0;
      ReplayFileList::Instance().serverCount = 0;
    }
    for (int i = 0; i < this->serverCount; ++i) {
      const ServerAddress2 server = this->serverList[i];
      reinterpret_cast<ServerAddress2*>(ReplayFileList::Instance().buffer)[i] = server;
    }
    break;
  }
  case LOGIN_STATE_PLAY_REPLAY: {
    std::string key = GenerateRandomKey(47, std::random_device{}());
    unsigned char digest[16] = {};
    ComputeLoginDigest(digest, key);
    g_pakRegistry.ApplyAuxiliary(std::span<const std::uint8_t>(digest));
    SecureZeroMemory(digest, sizeof(digest));
    g_windowMgr.CloseWindow(WID_ROULLETTEWND);
    g_session.RestoreSelectionItems();
    g_session.ClearItemQuantities();
    g_session.ClearInventory();
    g_session.ResetEquipment();
    g_session.ResetCostumeItems();
    g_session.ClearMerchantShopItems();
    g_session.ResetSwapCostumeItems();
    g_session.ResetSwapEquippedItems();
    Replay::Instance().SetState(REPLAY_STATE_PLAYBACK_PAUSED);
    alignas(8) ReplayHeader header = Replay::Instance().header;
    g_session.SetPlayerNameKey(reinterpret_cast<const unsigned char*>(header.characterName));
    g_session.SetNavigationPlayerMap(header.mapName);
    g_session.mapPropertyId = header.accountId;
    g_session.m_playerX = header.cellX;
    g_session.m_playerY = header.cellY;
    g_session.m_playerDir = header.playerDirection;
    g_windowMgr.ApplyReplayOptions(header.options);
    g_session.ResetCharacterSlotState();
    g_session.ReadReplayCharacter(Replay::Instance().ReadSection(3));
    char mapName[35];
    std::sprintf(mapName, "%s.rsw", g_session.m_navigationPlayerMap);
    g_modeMgr.Switch(MT_GAME, mapName);
    break;
  }
  case LOGIN_STATE_SELECT_MAP: {
    UISelectServerWnd* window = static_cast<UISelectServerWnd*>(g_windowMgr.EnsureWindow(WID_SELECTSERVERWND));
    window->SendMsg(nullptr, UM_SET_TARGET, LMM_SELECT_MAP, reinterpret_cast<std::intptr_t>(OBFUSCATE_STRING("NUMZONE", 0x9171997D6963C9F7ULL).Text()), 0, 0);
    for (unsigned int i = 0; i < this->mapStates.size(); ++i) {
      char mapName[16];
      std::strncpy(mapName, g_session.GatName2RswName(reinterpret_cast<const char*>(&this->mapStates[i].data)), sizeof(mapName));
      window->m_serverList->AddLine(g_session.GetMapDisplayName(mapName));
    }
    window->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
    break;
  }
  case LOGIN_STATE_REQUEST_SELECT_MAP: {
    SelectMapPacket packet;
    packet.id = ID_CH_SELECT_ACCESSIBLE_MAPNAME;
    packet.slot = g_charInfo.slot;
    packet.map = static_cast<unsigned char>(this->mapStates.front().index);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  default:
    break;
  }
}

#pragma pack(push, 1)
struct PcBangLoginPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t version;
  /* 0006 */ char name[24];
  /* 001E */ char password[24];
  /* 0036 */ unsigned char clientType;
  /* 0037 */ char ip[16];
  /* 0047 */ char mac[13];
};
#pragma pack(pop)

struct AdapterStatusBuffer {
  /* 0000 */ ADAPTER_STATUS status;
  /* 003C */ NAME_BUFFER names[30];
};

// GLOBAL: gl_30424
AdapterStatusBuffer g_adapterStatus;

// OFFSET: 0x00D9B210
// FUNCTION: fn_51832
void CLoginMode::SendPcBangLogin() {
  PcBangLoginPacket packet;
  packet.id = ID_CA_LOGIN_PCBANG;
  packet.version = g_serviceFlag07;
  std::memcpy(packet.name, this->m_accountId, sizeof(packet.name));
  std::memcpy(packet.password, this->m_password, sizeof(packet.password));
  packet.clientType = static_cast<unsigned char>(GetClientType());

  NCB ncb;
  std::memset(&ncb, 0, sizeof(ncb));
  ncb.ncb_command = NCBRESET;
  ncb.ncb_lana_num = 0;
  Netbios(&ncb);
  std::memset(&ncb, 0, sizeof(ncb));
  ncb.ncb_command = NCBASTAT;
  ncb.ncb_lana_num = 0;
  std::strcpy(reinterpret_cast<char*>(ncb.ncb_callname), "*               ");
  ncb.ncb_buffer = reinterpret_cast<unsigned char*>(&g_adapterStatus);
  ncb.ncb_length = sizeof(g_adapterStatus);
  if (Netbios(&ncb) == NRC_GOODRET) {
    sprintf(packet.mac, OBFUSCATE_TEXT("%02x%02x%02x%02x%02x%02x\n", 0x454D31872BB3EDCBULL), g_adapterStatus.status.adapter_address[0],
            g_adapterStatus.status.adapter_address[1], g_adapterStatus.status.adapter_address[2], g_adapterStatus.status.adapter_address[3],
            g_adapterStatus.status.adapter_address[4], g_adapterStatus.status.adapter_address[5]);
  } else {
    std::strcpy(packet.mac, OBFUSCATE_TEXT("111111111111", 0xE33F2FF779878559ULL));
  }

  char hostName[100];
  gethostname(hostName, sizeof(hostName));
  hostent* resolved = gethostbyname(hostName);
  if (resolved == nullptr) {
    std::strcpy(packet.ip, OBFUSCATE_TEXT("111.111.111.111", 0xF15F8785CDE369BFULL));
  } else {
    std::strcpy(packet.ip, inet_ntoa(*reinterpret_cast<in_addr*>(resolved->h_addr_list[0])));
  }

  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}
