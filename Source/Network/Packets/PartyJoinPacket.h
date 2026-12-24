#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_PARTYJOINPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_PARTYJOINPACKET_H

#include <cstddef>
#include <cstdint>

#pragma pack(push, 1)
struct PACKET_ZC_PARTY_REQ_MASTER_TO_JOIN {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t characterId;
  /* 0006 */ std::uint32_t accountId;
  /* 000A */ char name[24];
  /* 0022 */ std::int16_t level;
  /* 0024 */ std::int16_t job;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZC_PARTY_REQ_MASTER_TO_JOIN) == 0x26);
static_assert(offsetof(PACKET_ZC_PARTY_REQ_MASTER_TO_JOIN, name) == 0x0A);
static_assert(offsetof(PACKET_ZC_PARTY_REQ_MASTER_TO_JOIN, job) == 0x24);

#endif
