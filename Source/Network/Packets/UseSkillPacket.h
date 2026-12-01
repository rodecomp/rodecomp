#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_USESKILLPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_USESKILLPACKET_H

#include <cstddef>
#include <cstdint>

#pragma pack(push, 1)
struct PACKET_CZ_USE_SKILL2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t level;
  /* 0004 */ std::uint16_t skillId;
  /* 0006 */ std::uint32_t targetId;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_CZ_USE_SKILL2) == 0xA);
static_assert(offsetof(PACKET_CZ_USE_SKILL2, targetId) == 0x6);

#endif
