#ifndef RAGNAROK_SOURCE_CONTENTS_CLAN_CLANINFO_H
#define RAGNAROK_SOURCE_CONTENTS_CLAN_CLANINFO_H

#include <cstddef>
#include <list>
#include <string>

struct ClanRelation {
  /* 0000 */ int kind;
  /* 0004 */ std::string name;
};

class CClanInfoMgr {
public:
  /* 0000 */ bool m_isInitialized;
  /* 0004 */ std::string m_clanName;
  /* 001C */ std::string m_masterName;
  /* 0034 */ int m_clanLevel;
  /* 0038 */ int m_connectedMembers;
  /* 003C */ int m_totalMembers;
  /* 0040 */ std::string m_mapName;
  /* 0058 */ int m_clanId;
  /* 005C */ bool m_hasClan;
  /* 0060 */ std::list<ClanRelation> m_relations;

  CClanInfoMgr();
  ~CClanInfoMgr();

  static bool Create();
  static void Destroy();
  void Clear();
};

extern CClanInfoMgr* g_clanInfo;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CClanInfoMgr) == 0x68);
static_assert(offsetof(CClanInfoMgr, m_clanName) == 0x04);
static_assert(offsetof(CClanInfoMgr, m_masterName) == 0x1C);
static_assert(offsetof(CClanInfoMgr, m_clanLevel) == 0x34);
static_assert(offsetof(CClanInfoMgr, m_mapName) == 0x40);
static_assert(offsetof(CClanInfoMgr, m_clanId) == 0x58);
static_assert(offsetof(CClanInfoMgr, m_hasClan) == 0x5C);
static_assert(offsetof(CClanInfoMgr, m_relations) == 0x60);
#endif

#endif
