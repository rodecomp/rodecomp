#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_PROGRESSPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_PROGRESSPACKET_H

#include <cstdint>

#pragma pack(push, 1)
struct PACKET_ZC_PROGRESS {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t color;
  /* 0006 */ std::uint32_t time;
};

struct PACKET_CZ_PROGRESS {
  /* 0000 */ std::int16_t packetType;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_PROGRESS) == 0xA);

#endif
