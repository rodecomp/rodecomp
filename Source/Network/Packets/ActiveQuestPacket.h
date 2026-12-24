#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_ACTIVEQUESTPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_ACTIVEQUESTPACKET_H

#include <cstdint>

#pragma pack(push, 1)
struct PACKET_CZ_ACTIVE_QUEST {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t questId;
  /* 0006 */ bool active;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_CZ_ACTIVE_QUEST) == 7);

#endif
