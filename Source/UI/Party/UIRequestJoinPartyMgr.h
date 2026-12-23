#ifndef RAGNAROK_SOURCE_UI_PARTY_UIREQUESTJOINPARTYMGR_H
#define RAGNAROK_SOURCE_UI_PARTY_UIREQUESTJOINPARTYMGR_H

#include <cstddef>
#include <cstdint>
#include <list>

struct PartyJoinRequest {
  /* 0000 */ char name[24];
  /* 0018 */ std::uint32_t characterId;
  /* 001C */ std::uint32_t accountId;
  /* 0020 */ std::int16_t job;
  /* 0022 */ std::int16_t level;
};
static_assert(sizeof(PartyJoinRequest) == 36);

class UIRequestJoinPartyMgr {
public:
  UIRequestJoinPartyMgr();
  virtual ~UIRequestJoinPartyMgr();
  static bool Initialize();
  static void Shutdown();
  void Add(std::uint32_t accountId, std::uint32_t characterId, const char* name, std::int16_t level, std::int16_t job);
  void Advance();
  void Block(std::uint32_t accountId);
  bool IsBlocked(std::uint32_t accountId);

private:
  /* 0004 */ bool m_enabled;
  /* 0008 */ std::list<PartyJoinRequest> m_pending;
  /* 0010 */ std::list<std::uint32_t> m_blocked;
};

extern UIRequestJoinPartyMgr* g_requestJoinPartyMgr;

// OFFSET: 0x007BB9D0
// FUNCTION: fn_46604
inline void UIRequestJoinPartyMgr::Block(std::uint32_t accountId) {
  this->m_blocked.push_back(accountId);
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(PartyJoinRequest, characterId) == 0x18);
static_assert(offsetof(PartyJoinRequest, accountId) == 0x1C);
static_assert(offsetof(PartyJoinRequest, job) == 0x20);
static_assert(offsetof(PartyJoinRequest, level) == 0x22);
static_assert(sizeof(UIRequestJoinPartyMgr) == 0x18);
#endif

#endif
