#ifndef RAGNAROK_SOURCE_CONTENTS_RODEX_RODEXMAILSTORE_H
#define RAGNAROK_SOURCE_CONTENTS_RODEX_RODEXMAILSTORE_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>

#include "Contents/Items/ItemInfo.h"
#include "Network/Packets/NoticeEnums.h"

enum RodexMailTypeFlags : unsigned char {
  MAIL_TYPE_TEXT = 0x0,
  MAIL_TYPE_ZENY = 0x2,
  MAIL_TYPE_ITEM = 0x4,
  MAIL_TYPE_NPC = 0x8,
};

#pragma pack(push, 1)
struct RodexMailItem {
  /* 0000 */ std::uint16_t quantity;
  /* 0002 */ int itemId;
  /* 0006 */ unsigned char identified;
  /* 0007 */ unsigned char damaged;
  /* 0008 */ std::uint32_t cards[4];
  /* 0018 */ std::uint32_t location;
  /* 001C */ unsigned char type;
  /* 001D */ std::uint16_t viewSprite;
  /* 001F */ std::uint16_t wearState;
  /* 0021 */ ItemOptionRecord options[5];
  /* 003A */ unsigned char refine;
  /* 003B */ unsigned char grade;
};
#pragma pack(pop)

static_assert(sizeof(RodexMailItem) == 0x3C);

// OFFSET: 0x007FE430
// FUNCTION: fn_46597
struct RodexMail {
  /* 0000 */ unsigned char isRead;
  /* 0001 */ unsigned char type;
  /* 0004 */ std::string sender;
  /* 001C */ int sentAt;
  /* 0020 */ int expiresAt;
  /* 0024 */ std::string title;
  /* 003C */ std::string body;
  /* 0054 */ unsigned char hasItem;
  /* 0055 */ struct RodexMailAttachments {
    /* 0000 */ RodexMailItem items[5];
  } attachments;
  /* 0188 */ std::int64_t zeny;
  /* 0190 */ std::uint8_t isReturned = 0;
  /* 0194 */ int isKnownSender = -1;
};

typedef std::map<std::int64_t, RodexMail, std::greater<std::int64_t>> RodexMailMap;

class CRodexSystemMgr {
public:
  // OFFSET: 0x007FE360
  // FUNCTION: fn_48634
  ~CRodexSystemMgr() = default;
  // OFFSET: 0x007FE130
  // FUNCTION: fn_47499
  CRodexSystemMgr() {
    this->m_isValid = false;
    this->m_normalMails.clear();
    this->m_accountMails.clear();
    this->m_returnedMails.clear();
    this->currentMailIdLow = 0;
    this->currentMailIdHigh = 0;
    this->inboxType = MAIL_INBOX_NORMAL;
    this->dailySendCount = 0;
    this->unreadCount = 0;
    this->isPageComplete = false;
    this->m_isValid = true;
  }

  static bool Create();
  static void Destroy();

  void Clear();
  void PurgeFlagged();

  /* 0000 */ bool m_isValid;
  /* 0004 */ int padding_0004;
  union {
    struct {
      /* 0008 */ int currentMailIdLow;
      /* 000C */ int currentMailIdHigh;
    };
    /* 0008 */ std::int64_t currentMailId;
  };
  /* 0010 */ unsigned char inboxType;
  /* 0014 */ int dailySendCount;
  /* 0018 */ int unreadCount;
  /* 001C */ bool isPageComplete;
  /* 0020 */ RodexMailMap m_normalMails;
  /* 0028 */ RodexMailMap m_accountMails;
  /* 0030 */ RodexMailMap m_returnedMails;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RodexMail) == 0x198);
static_assert(offsetof(RodexMail, title) == 0x24);
static_assert(offsetof(RodexMail, zeny) == 0x188);
static_assert(offsetof(RodexMail, isReturned) == 0x190);
static_assert(offsetof(RodexMail, isKnownSender) == 0x194);
static_assert(sizeof(CRodexSystemMgr) == 0x38);
static_assert(offsetof(CRodexSystemMgr, m_normalMails) == 0x20);
#endif

extern CRodexSystemMgr* g_rodexMailStore;

#endif
