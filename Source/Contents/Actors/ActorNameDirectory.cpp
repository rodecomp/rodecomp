#include "Contents/Actors/ActorNameCard.h"
#include "Contents/Navigation/NavigationManager.h"

#include <algorithm>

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

// OFFSET: 0x005C0190
// FUNCTION: fn_03503
bool CActorNameCardHolder::Contains(std::uint32_t id) const {
  return this->cards.end() != this->cards.find(id);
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
