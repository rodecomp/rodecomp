#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_CONTACTNPCPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_CONTACTNPCPACKET_H

#include <cstdint>

#pragma pack(push, 1)
struct PACKET_CZ_CONTACTNPC {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
  /* 0006 */ std::uint8_t type;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_CZ_CONTACTNPC) == 7);

#endif
