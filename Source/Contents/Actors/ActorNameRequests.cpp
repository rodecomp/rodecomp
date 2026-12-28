#include "Contents/Actors/ActorNameCard.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"

#include <algorithm>
#include <cstdint>
#include <windows.h>
#include <timeapi.h>

#pragma pack(push, 1)
struct PACKET_CZ_REQNAME2 {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t gid;
};
#pragma pack(pop)

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(PACKET_CZ_REQNAME2) == 6);
#endif

// OFFSET: 0x005BFD10
// FUNCTION: fn_03500
const CActorNameCard& CActorNameCardHolder::Lookup(std::uint32_t id) {
  auto& cardsRef = this->cards;
  const auto found = std::as_const(cardsRef).find(id);
  if (found == cardsRef.end() || found->second.received != 1) {
    this->QueueRequest(id);

    // GLOBAL: gl_24526
    static CActorNameCard empty;
    return empty;
  }

  return found->second;
}

// OFFSET: 0x005BF810
// FUNCTION: fn_45909
void CActorNameCardHolder::ExpireRequests() {
  while (!this->requests.empty()) {
    const Request request = this->requests.front();
    if (timeGetTime() < request.tick + 10000) {
      break;
    }
    this->requests.pop_front();
  }
}

// OFFSET: 0x005BFF60
// FUNCTION: fn_45910
std::uint32_t CActorNameCardHolder::PopNextRequest() {
  while (!this->pending.empty()) {
    const std::uint32_t id = this->pending.front();
    const std::map<std::uint32_t, CActorNameCard>::const_iterator found = this->cards.find(id);
    if (found == this->cards.end() || found->second.received != 1) {
      const auto end = this->requests.end();
      const auto requested = std::find_if(this->requests.begin(), end, [id](const Request& request) { return id == request.id; });
      if (end == requested) {
        this->pending.pop_front();
        return id;
      }
    }

    this->pending.pop_front();
  }
  return 0;
}

// OFFSET: 0x005C0090
// FUNCTION: fn_45911
void CActorNameCardHolder::QueueRequest(std::uint32_t id) {
  if (this->pending.end() == std::find(this->pending.begin(), this->pending.end(), id)) {
    this->pending.push_back(id);
  }
}

// OFFSET: 0x005C01D0
// FUNCTION: fn_03504
void CActorNameCardHolder::ProcessRequests() {
  this->ExpireRequests();
  const std::uint32_t id = this->PopNextRequest();
  if (id != 0) {
    PACKET_CZ_REQNAME2 packet;
    packet.packetType = ID_CZ_REQNAME2;
    packet.gid = id;
    GetRagConnection().Send(sizeof(packet), &packet);
    this->requests.push_back({ id, timeGetTime() });
  }
}

// OFFSET: 0x005C0190
// FUNCTION: fn_03503
bool CActorNameCardHolder::Contains(std::uint32_t id) const {
  return this->cards.end() != this->cards.find(id);
}

#include <cstring>

#pragma pack(push, 1)
struct ActorNameCardRecord {
  /* 0000 */ std::uint32_t id;
  /* 0004 */ int nameLength;
};

struct ActorNameStringRecord {
  /* 0000 */ int length;
};
#pragma pack(pop)

// OFFSET: 0x005C05B0
// FUNCTION: fn_03506
std::size_t CActorNameCardHolder::Load(const std::vector<unsigned char>& input) {
  if (input.empty()) {
    return 0;
  }

  this->cards.clear();
  std::size_t offset = 4;
  int count;
  std::memcpy(&count, input.data(), sizeof(count));
  std::string text;
  for (int index = 0; index < count; ++index) {
    const int id = reinterpret_cast<const ActorNameCardRecord*>(input.data() + offset)->id;
    this->cards[id].Reset();

    int length = reinterpret_cast<const ActorNameCardRecord*>(input.data() + offset)->nameLength;
    offset += sizeof(ActorNameCardRecord);
    if (length > 0) {
      this->cards[id].name.assign(reinterpret_cast<const char*>(&input[offset]), length);
      offset += length;
    }

    std::memcpy(&length, input.data() + offset, sizeof(length));
    offset += sizeof(ActorNameStringRecord);
    if (length > 0) {
      this->cards[id].partyName.assign(reinterpret_cast<const char*>(&input[offset]), length);
      offset += length;
    }

    std::memcpy(&length, &*(input.begin() + offset), sizeof(length));
    offset += sizeof(ActorNameStringRecord);
    if (length > 0) {
      this->cards[id].guildName.assign(reinterpret_cast<const char*>(&input[offset]), length);
      offset += length;
    }

    std::memcpy(&length, input.data() + offset, sizeof(length));
    offset += sizeof(ActorNameStringRecord);
    if (length > 0) {
      this->cards[id].clanName.assign(reinterpret_cast<const char*>(&input[offset]), length);
      offset += length;
    }
  }

  return this->cards.size();
}
