#include "Contents/Actors/ActorNameCard.h"

#include <cstddef>
#include <algorithm>
#include "Contents/Navigation/NavigationManager.h"
#include <cstring>

#pragma pack(push, 1)
struct ActorNameCacheHeader {
  /* 0000 */ std::size_t count;
};

struct ActorNameCardRecord {
  /* 0000 */ std::uint32_t id;
  /* 0004 */ int nameLength;
};

struct ActorNameStringRecord {
  /* 0000 */ int length;
};
#pragma pack(pop)

static_assert(sizeof(ActorNameCacheHeader) == 4);
static_assert(sizeof(ActorNameCardRecord) == 8);
static_assert(sizeof(ActorNameStringRecord) == 4);

// OFFSET: 0x005BFA60
// FUNCTION: fn_03499
std::size_t CActorNameCardHolder::Save(std::vector<char>& output) {
  if (this->cards.size() == 0) {
    return 0;
  }

  std::vector<char> buffer(0x400, 0);
  std::size_t offset = 4;
  reinterpret_cast<ActorNameCacheHeader*>(buffer.data())->count = this->cards.size();

  for (auto it = this->cards.begin(); it != this->cards.end(); ++it) {
    const CActorNameCard& card = it->second;
    const std::size_t needed = card.name.size() + card.partyName.size() + card.guildName.size() + card.clanName.size() + 0x14 + offset;
    if (buffer.size() < needed) {
      const std::size_t size = needed + 1;
      buffer.resize(size, 0);
    }

    reinterpret_cast<ActorNameCardRecord*>(&buffer[offset])->id = it->first;

    int length = static_cast<int>(card.name.size());
    reinterpret_cast<ActorNameCardRecord*>(&buffer[offset])->nameLength = length;
    offset += 8;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.name.c_str(), length);
      offset += length;
    }

    length = static_cast<int>(card.partyName.size());
    reinterpret_cast<ActorNameStringRecord*>(&buffer[offset])->length = length;
    offset += 4;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.partyName.c_str(), length);
      offset += length;
    }

    length = static_cast<int>(card.guildName.size());
    reinterpret_cast<ActorNameStringRecord*>(&buffer[offset])->length = length;
    offset += 4;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.guildName.c_str(), length);
      offset += length;
    }

    length = static_cast<int>(card.clanName.size());
    reinterpret_cast<ActorNameStringRecord*>(&buffer[offset])->length = length;
    offset += 4;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.clanName.c_str(), length);
      offset += length;
    }
  }

  output.assign(buffer.begin(), buffer.begin() + offset);
  return this->cards.size();
}



// OFFSET: 0x005BF870
// FUNCTION: fn_03497
std::size_t CActorNameCardHolder::Erase(std::uint32_t id) {
  return this->cards.erase(id);
}

// OFFSET: 0x005BF890
// FUNCTION: fn_03498
std::uint32_t CActorNameCardHolder::FindId(std::string name) {
  auto it = std::find_if(this->cards.begin(), this->cards.end(), [name](const std::pair<const std::uint32_t, CActorNameCard>& item) {
    const std::pair<const std::uint32_t, CActorNameCard> entry = item;
    return entry.second.name == name;
  });

  return it != this->cards.end() ? it->first : 0;
}


// OFFSET: 0x00B8C0B0
// FUNCTION: fn_19420
CNavi_Object* FindNaviObjectByName(const char* name, const std::vector<CNavi_Object*>& objects) {
  for (std::vector<CNavi_Object*>::const_iterator it = objects.begin(); it != objects.end(); ++it) {
    const CNavi_Object* object = *it;
    if (name) {
      if (object->name == std::string(name)) {
        return *it;
      }
    }
  }
  return nullptr;
}
// OFFSET: 0x00B8E4A0
// FUNCTION: fn_48962
CNavi_Object* CNaviInfo::FindMobByTitle(std::string title) {
  for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != this->mobs.end(); ++it) {
    if (title == std::string((*it)->GetTitle())) {
      return *it;
    }
  }
  return nullptr;
}
// OFFSET: 0x00B8D0D0
// FUNCTION: fn_19433
bool CNavi_Object::IsNamed(const char* name) const {
  if (name == nullptr) {
    return false;
  }
  return this->name == std::string(name);
}
// OFFSET: 0x00B8D1F0
// FUNCTION: fn_51746
bool CNaviInfo::HasName(const std::string& name) const {
  return this->name == name;
}
// OFFSET: 0x00B8D230
// FUNCTION: fn_51747
bool CNaviInfo::IsSameMap(const CNaviInfo& other) const {
  return this->name == other.name;
}
// OFFSET: 0x00B8D390
// FUNCTION: fn_48943
bool CNavi_Object::IsNamed2(const char* name) const {
  if (name == nullptr) {
    return false;
  }
  return this->name == std::string(name);
}
