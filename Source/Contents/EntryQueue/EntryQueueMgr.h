#ifndef RAGNAROK_SOURCE_CONTENTS_ENTRYQUEUE_ENTRYQUEUEMGR_H
#define RAGNAROK_SOURCE_CONTENTS_ENTRYQUEUE_ENTRYQUEUEMGR_H

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>

struct EntryQueueName {
  /* 0000 */ char text[24];
};

struct EntryQueueInfo {
  EntryQueueInfo() {
    std::memset(this, 0, sizeof(EntryQueueInfo));
  }

  /* 0000 */ unsigned int id;
  /* 0004 */ char name[0x104];
  /* 0108 */ char displayName[0x104];
  /* 020C */ int minLevel;
  /* 0210 */ int maxLevel;
  /* 0214 */ unsigned char queueFlagA;
  /* 0215 */ unsigned char queueFlagB;
  /* 0216 */ unsigned char queueFlagC;
  /* 0217 */ unsigned char queueFlagD;
  /* 0218 */ unsigned char limitType;
  /* 021C */ int limitValue;
  /* 0220 */ int limitValueEnd;
  /* 0224 */ char description[0x104];
  /* 0328 */ char rulesText[0x104];
  /* 042C */ char rewardText[0x104];
  /* 0530 */ char extraText[0x104];
  /* 0634 */ char bitmapName[0x104];
};

enum EntryQueueLevelLimit : unsigned char {
  ENTRYQUEUE_LEVEL_LIMIT_MAX = 1,
  ENTRYQUEUE_LEVEL_LIMIT_MIN = 2,
  ENTRYQUEUE_LEVEL_LIMIT_RANGE = 3,
};

enum EntryQueueNoticeResult : std::uint8_t {
  ENTRYQUEUE_NOTICE_CANCELLED = 1,
  ENTRYQUEUE_NOTICE_WRONG_NAME = 3,
  ENTRYQUEUE_NOTICE_NOT_RANKED = 11,
  ENTRYQUEUE_NOTICE_FAIL_CHOICE = 14,
};

enum EntryQueueLobbyAdmissionResult : std::uint8_t {
  ENTRYQUEUE_LOBBY_ADMISSION_DECLINED = 0,
  ENTRYQUEUE_LOBBY_ADMISSION_ACCEPTED = 1,
};

enum EntryQueueLobbyAdmissionReply : std::uint8_t {
  ENTRYQUEUE_LOBBY_REPLY_ACCEPT = 1,
  ENTRYQUEUE_LOBBY_REPLY_DECLINE = 2,
};

struct EntryQueueNotice {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint8_t result;
};

#pragma pack(push, 1)
struct EntryQueueApplyResult {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint8_t result;
  /* 0003 */ char queueName[24];
};

struct EntryQueueStatus {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ char queueName[24];
  /* 001A */ int ranking;
};

struct EntryQueueReady {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ char queueName[24];
  /* 001A */ char characterName[24];
};
#pragma pack(pop)

class CEntryQueueMgr {
public:
  CEntryQueueMgr();
  virtual ~CEntryQueueMgr();

  void SendAdmissionReply(int result);
  void SendApply(std::uint16_t type, const char* name);
  void SendAdmissionReply(const char* name, std::uint8_t result);
  void SendCancel();
  void SendRankingRequest();
  void SetQueueName(const char* name);
  void SetCharacterName(const char* name);
  void DeleteEntries();
  void OnApplyResult(const EntryQueueApplyResult* packet);
  void OnCancelResult(const EntryQueueNotice* notice);
  void ResetCurrent(int unused);
  void IgnorePacket(const unsigned char* packet);
  void OnStatus(const EntryQueueStatus* packet);
  void OnReady(const EntryQueueReady* packet);
  void OnResultNotice(const EntryQueueNotice* notice);
  void OnNotify(const EntryQueueNotice* notice);

  /* 0004 */ EntryQueueName queueName;
  /* 001C */ EntryQueueName characterName;
  /* 0034 */ EntryQueueInfo* current;
  /* 0038 */ unsigned char ready;
};

extern CEntryQueueMgr* g_entryQueueMgr;
extern std::map<unsigned int, EntryQueueInfo*> g_entryQueueList;

bool CreateEntryQueueMgr();
void DestroyEntryQueueMgr();
void ReadEntryQueueList();

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(EntryQueueInfo) == 0x738);
static_assert(offsetof(EntryQueueStatus, ranking) == 0x1A);
static_assert(sizeof(EntryQueueReady) == 0x32);
static_assert(offsetof(EntryQueueInfo, minLevel) == 0x20C);
static_assert(offsetof(EntryQueueInfo, limitValue) == 0x21C);
static_assert(offsetof(EntryQueueInfo, bitmapName) == 0x634);
static_assert(offsetof(CEntryQueueMgr, characterName) == 0x1C);
static_assert(offsetof(CEntryQueueMgr, current) == 0x34);
static_assert(sizeof(CEntryQueueMgr) == 0x3C);
#endif

#endif
