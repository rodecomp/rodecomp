#include "Contents/Rodex/RodexMailStore.h"

#include <new>

// GLOBAL: gl_24911
RodexMailStore* g_rodexMailStore;

struct RodexMailDtorShape {
  /* 0000 */ unsigned char isRead;
  /* 0001 */ unsigned char type;
  /* 0004 */ std::string sender;
  /* 001C */ int sentAt;
  /* 0020 */ int expiresAt;
  /* 0024 */ std::string title;
  /* 003C */ std::string body;

  ~RodexMailDtorShape();
};

// OFFSET: 0x007FE430
// FUNCTION: fn_46597
RodexMailDtorShape::~RodexMailDtorShape() {}

// OFFSET: 0x007FE5E0
// FUNCTION: fn_09985
bool RodexMailStore::Create() {
  if (g_rodexMailStore != nullptr) {
    return false;
  }

  g_rodexMailStore = new (std::nothrow) RodexMailStore();
  if (g_rodexMailStore == nullptr) {
    return false;
  }

  if (!g_rodexMailStore->m_isValid) {
    delete g_rodexMailStore;
    g_rodexMailStore = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x007FE7B0
// FUNCTION: fn_09986
void RodexMailStore::Destroy() {
  if (g_rodexMailStore != nullptr) {
    delete g_rodexMailStore;
    g_rodexMailStore = nullptr;
  }
}

// OFFSET: 0x007FE7D0
// FUNCTION: fn_09987
void RodexMailStore::Clear() {
  this->m_normalMails.clear();
  this->m_accountMails.clear();
  this->m_returnedMails.clear();
  this->currentMailIdLow = 0;
  this->currentMailIdHigh = 0;
  this->inboxType = MAIL_INBOX_NORMAL;
  this->unreadCount = 0;
}

// OFFSET: 0x007FE850
// FUNCTION: fn_09988
void RodexMailStore::PurgeFlagged() {
  for (auto mail = this->m_normalMails.begin(); mail != this->m_normalMails.end();) {
    if (mail->second.isReturned == 1) {
      mail = this->m_normalMails.erase(mail);
    } else {
      ++mail;
    }
  }

  for (auto mail = this->m_accountMails.begin(); mail != this->m_accountMails.end();) {
    if (mail->second.isReturned == 1) {
      mail = this->m_accountMails.erase(mail);
    } else {
      ++mail;
    }
  }

  for (auto mail = this->m_returnedMails.begin(); mail != this->m_returnedMails.end();) {
    if (mail->second.isReturned == 1) {
      mail = this->m_returnedMails.erase(mail);
    } else {
      ++mail;
    }
  }
}
