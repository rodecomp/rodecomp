#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_ZONEENTERPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_ZONEENTERPACKET_H

#include <cstddef>
#include <cstdint>

#pragma pack(push, 1)
struct PACKET_CZ_ENTER2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t gid;
  /* 000A */ int authCode;
  /* 000E */ unsigned char padding_000E[4];
  /* 0012 */ std::uint32_t clientTime;
  /* 0016 */ unsigned char sex;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_CZ_ENTER2) == 0x17);
static_assert(offsetof(PACKET_CZ_ENTER2, clientTime) == 0x12);
static_assert(offsetof(PACKET_CZ_ENTER2, sex) == 0x16);

#endif
