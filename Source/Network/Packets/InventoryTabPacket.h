#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_INVENTORYTABPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_INVENTORYTABPACKET_H

#include <cstdint>

#pragma pack(push, 1)
struct PACKET_CZ_INVENTORY_TAB {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ std::uint8_t favorite;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_CZ_INVENTORY_TAB) == 5);

#endif
