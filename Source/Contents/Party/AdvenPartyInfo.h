#ifndef RAGNAROK_SOURCE_CONTENTS_PARTY_ADVENPARTYINFO_H
#define RAGNAROK_SOURCE_CONTENTS_PARTY_ADVENPARTYINFO_H

#include <cstdint>
#include <string>

namespace Json {
  class Value;
}

class CAdvenPartyInfo {
public:
  struct Default {
  };

  CAdvenPartyInfo();
  // INLINED
  __forceinline explicit CAdvenPartyInfo(Default)
      : tanker(false), healer(false), dealer(false), assist(false), minimumLevel(0), maximumLevel(999), type(0), accountId(0), characterId(0) {
  }
  // OFFSET: 0x005CA5B0
  // FUNCTION: fn_03646
  CAdvenPartyInfo(const CAdvenPartyInfo& other) = default;
  // OFFSET: 0x005739D0
  // FUNCTION: fn_02494
  virtual ~CAdvenPartyInfo() {}

  /* 0004 */ bool tanker;
  /* 0005 */ bool healer;
  /* 0006 */ bool dealer;
  /* 0007 */ bool assist;
  /* 0008 */ int minimumLevel;
  /* 000C */ int maximumLevel;
  /* 0010 */ int type;
  /* 0014 */ std::string memo;
  /* 002C */ std::uint32_t accountId;
  /* 0030 */ std::uint32_t characterId;
  /* 0034 */ std::string characterName;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CAdvenPartyInfo) == 76);
#endif

#endif
