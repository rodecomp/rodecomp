#include "UI/Window/WindowId.h"
#include "Contents/Jobs/JobId.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Party/PartyBookingMgr.h"

#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Sound/SoundMgr.h"
#include "Script/LuaScript.h"
#include "UI/Party/UISeekPartyListWnd.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Chat/UINewChatWnd.h"
#include <cstdio>
#include <cstring>
#include <ctime>

template <>
// OFFSET: 0x00912770
// FUNCTION: fn_49452
constexpr std::_Alloc_construct_ptr<std::allocator<std::_Tree_node<std::pair<const int, std::vector<PartyBookingMapInfo>>, void*>>>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}

// OFFSET: 0x00912F90
// FUNCTION: fn_49453
template <>
inline std::_Tree_temp_node<std::allocator<std::_Tree_node<std::pair<const int, std::vector<PartyBookingMapInfo>>, void*>>>::~_Tree_temp_node() {
  if (this->_Ptr) {
    std::_Destroy_in_place(this->_Ptr->_Left);
    std::_Destroy_in_place(this->_Ptr->_Parent);
    std::_Destroy_in_place(this->_Ptr->_Right);
    _Alnode_traits::destroy(this->_Al, std::addressof(this->_Ptr->_Myval));
  }
}

// OFFSET: 0x00910B20
// FUNCTION: fn_12508
PartyBookingEntry::PartyBookingEntry(const PartyBookingEntry& other) = default;

// OFFSET: 0x00B15C80
// FUNCTION: fn_18432
PartyBookingMgr::PartyBookingMgr() : seekWindowOpen(0) {
  this->m_lastPage = true;
  this->m_lastIndex = -1;
  this->m_regionNames.clear();
  this->m_maps.clear();
  this->m_entries.clear();
  this->m_pending.clear();
  this->m_filterLevel = -1;
  this->m_filterMap = -1;
  this->m_filterJob = -1;
  this->m_alarm = false;
  this->m_filterEnabled = false;
}

// OFFSET: 0x00B16810
// FUNCTION: fn_18442
bool PartyBookingMgr::FlushPending() {
  if (this->m_pending.size() == 0) {
    return false;
  }

  int count = 0;
  for (auto it = this->m_pending.begin(), end = this->m_pending.end(); it != end; ++it, ++count) {
    this->m_entries.insert(std::pair<const int, PartyBookingEntry>(it->first, it->second));

    if (this->m_pending.size() == 1) {
      this->m_pending.clear();
      return false;
    }

    this->m_pending.erase(it);

    if (count >= 10) {
      break;
    }
  }

  return true;
}

// OFFSET: 0x00B16A80
// FUNCTION: fn_18443
void PartyBookingMgr::Clear() {
  this->m_entries.clear();
  this->m_pending.clear();
}

// OFFSET: 0x00B16AD0
// FUNCTION: fn_18444
void PartyBookingMgr::Remove(int index) {
  auto entry = this->m_entries.find(index);
  if (entry != this->m_entries.end()) {
    this->m_entries.erase(entry);
  }

  auto pending = this->m_pending.find(index);
  if (pending != this->m_pending.end()) {
    this->m_pending.erase(pending);
  }
}

// OFFSET: 0x00B16CD0
// FUNCTION: fn_18446
void PartyBookingMgr::EraseEntry(int index) {
  this->m_entries.erase(index);
}

// OFFSET: 0x00B16CF0
// FUNCTION: fn_18447
std::pair<bool, PartyBookingEntry> PartyBookingMgr::MakeEntry(PARTY_BOOKING_AD_INFO info) {
  char buffer[255];
  std::memset(buffer, 0, sizeof(buffer));

  int mapId = info.detail.mapId;
  int region = mapId >> 8;
  int mapIndex = static_cast<unsigned char>(mapId);

  PartyBookingEntry entry;
  std::string regionName;

  if (region != 0) {
    regionName = this->m_regionNames.at(region - 1);
  } else {
    regionName = this->m_regionNames.at(0);
  }

  auto found = this->m_maps.find(region + 1);
  if (found == this->m_maps.end()) {
    return std::make_pair(false, entry);
  }

  std::vector<PartyBookingMapInfo> maps = found->second;
  if (maps.size() < static_cast<unsigned int>(mapIndex)) {
    return std::make_pair(false, entry);
  }

  PartyBookingMapInfo map = maps.at(mapIndex);

  tm* expire = _localtime32(&info.expireTime);
  sprintf(buffer, " %02d : %02d ", expire->tm_hour, expire->tm_min);
  entry.time = buffer;
  entry.leaderName = entry.charName = info.charName;

  int maxLevel = info.detail.level + 15;
  if (maxLevel > g_session.m_maxLevel) {
    sprintf(buffer, "%02d~%02d", info.detail.level, g_session.m_maxLevel);
  } else {
    sprintf(buffer, "%02d~%02d", info.detail.level, maxLevel);
  }
  entry.level = buffer;

  entry.location = regionName + " " + map.name;

  std::memset(buffer, 0, sizeof(buffer));
  for (int i = 0; i < 6; ++i) {
    short job = info.detail.job[i];
    if (static_cast<unsigned short>(job) <= 4) {
      std::strcat(buffer, LookupMessage(job - 1 + static_cast<int>(MSI_JOB_ATTACKER)));
      std::strcat(buffer, ",");
    } else if (job >= JT_NOVICE) {
      std::strcat(buffer, LookupMessage(job - 5 + static_cast<int>(MSI_JOB_SWORDMAN)));
      std::strcat(buffer, ",");
    }
  }

  if (std::strlen(buffer) > 2) {
    buffer[std::strlen(buffer) - 1] = '\0';
  }

  entry.jobs = buffer;
  entry.isEnd = false;
  return std::make_pair(true, entry);
}

// OFFSET: 0x00B17BA0
// FUNCTION: fn_46727
bool PartyBookingMgr::MatchesFilter(PARTY_BOOKING_AD_INFO info) {
  if (this->m_filterLevel > 0 && (this->m_filterLevel > info.detail.level || this->m_filterLevel + 15 < info.detail.level)) {
    return false;
  }

  if (this->m_filterMap > 0 && this->m_filterMap != info.detail.mapId) {
    return false;
  }

  if (this->m_filterJob > 0) {
    for (int i = 0; i < 6; ++i) {
      if (this->m_filterJob == info.detail.job[i]) {
        return true;
      }
    }
    return false;
  }

  return true;
}

// OFFSET: 0x00B175B0
// FUNCTION: fn_18448
void PartyBookingMgr::OnAdvertisement(PARTY_BOOKING_AD_INFO info) {
  UISeekPartyListWnd* window = static_cast<UISeekPartyListWnd*>(g_windowMgr.LookupWindow(WID_SEEKPARTYLISTWND));
  if (window == nullptr) {
    if (this->m_filterEnabled && !this->MatchesFilter(info)) {
      return;
    }

    if (this->m_alarm) {
      g_soundMgr->PlayWave("party_alarm.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      const char* message = LookupMessage(MSI_PARTY_BOOKING_NOTIFY);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF00, CHAT_MESSAGE_SEEK_PARTY, 0, 0);
    }
    return;
  }

  if (window->MatchesFilter(info)) {
    if (this->m_lastPage) {
      std::pair<bool, PartyBookingEntry> result = this->MakeEntry(info);
      if (result.first) {
        this->m_pending.insert(std::pair<const int, PartyBookingEntry>(info.index, result.second));
      }
      window->NotifyNewAd();
    } else {
      this->AddEntries(&info, 1, false);
      window->NotifyNewAd();
    }
  }
}

// OFFSET: 0x00B17820
// FUNCTION: fn_18449
void PartyBookingMgr::AddEntries(const PARTY_BOOKING_AD_INFO* infos, int count, bool more) {
  this->m_lastPage = more;

  for (int i = 0; i < count; ++i) {
    std::pair<bool, PartyBookingEntry> result = this->MakeEntry(infos[i]);
    if (result.first) {
      this->m_entries.insert(std::pair<const int, PartyBookingEntry>(infos[i].index, result.second));
      this->m_lastIndex = infos[i].index;
      if (!more) {
        more = this->FlushPending();
      }
    }
  }

  if (more == true) {
    PartyBookingEntry last;
    last.isEnd = true;
    this->m_entries.insert(std::pair<const int, PartyBookingEntry>(this->m_lastIndex + 1, last));
  }
}

// OFFSET: 0x00B17C40
// FUNCTION: fn_18450
void PartyBookingMgr::Reset() {
  this->m_lastPage = true;
  this->m_lastIndex = -1;
  this->seekWindowOpen = 0;
  this->m_entries.clear();
  this->m_pending.clear();
}

// OFFSET: 0x00B17CA0
// FUNCTION: fn_48539
void PartyBookingMgr::LoadMapList() {
  struct RegionInfo {
    int id;
    const char* name;
  };
  struct MapInfo {
    int x;
    int y;
    const char* name;
    int red;
    int green;
    int blue;
  };

  g_session.m_hotkeyScript->HasTable("map_list");
  std::string regionName;

  int region = 2;
  for (;; ++region) {
    RegionInfo info = {};
    if (g_session.m_hotkeyScript->Call("queryRegionInfo", "d>ds", region, &info.id, &info.name)) {
      if (!info.name) {
        break;
      }

      this->m_regionNames.push_back(std::string(info.name));
    }
  }

  g_session.m_hotkeyScript->HasTable("map_list");
  for (int current = 2; current < region; ++current) {
    MapInfo info = {};
    std::vector<PartyBookingMapInfo> maps;
    for (int index = 1;; ++index) {
      if (g_session.m_hotkeyScript->Call("queryMapInfo", "dd>ddsddd", current, index, &info.x, &info.y, &info.name, &info.red, &info.green, &info.blue)) {
        if (!info.name) {
          break;
        }

        PartyBookingMapInfo entry;
        entry.name = info.name;
        entry.id = (static_cast<unsigned char>(info.blue) << 16) | (static_cast<unsigned char>(info.green) << 8) | static_cast<unsigned char>(info.red);
        maps.push_back(PartyBookingMapInfo(entry));
      }
    }

    this->m_maps.insert(std::pair<const int, std::vector<PartyBookingMapInfo>>(current, maps));
  }
}

// OFFSET: 0x00B18210
// FUNCTION: fn_18451
void PartyBookingMgr::SetFilter(int level, int mapId, int job) {
  this->m_filterLevel = level;
  this->m_filterMap = mapId;
  this->m_filterJob = job;
}

// OFFSET: 0x00B18230
// FUNCTION: fn_18452
void PartyBookingMgr::SetJobs(int index, const short* jobs) {
  auto found = this->m_entries.find(index);
  if (found == this->m_entries.end()) {
    found = this->m_pending.find(index);
    if (found == this->m_pending.end()) {
      return;
    }
  }

  char buffer[255];
  std::memset(buffer, 0, sizeof(buffer));
  for (int i = 0; i < 6; ++i) {
    short job = jobs[i];
    if (static_cast<unsigned short>(job) <= 4) {
      std::strcat(buffer, LookupMessage(job - 1 + static_cast<int>(MSI_JOB_ATTACKER)));
      std::strcat(buffer, ",");
    } else if (job >= JT_NOVICE) {
      std::strcat(buffer, LookupMessage(job - 5 + static_cast<int>(MSI_JOB_SWORDMAN)));
      std::strcat(buffer, ",");
    }
  }

  if (std::strlen(buffer) > 2) {
    buffer[std::strlen(buffer) - 1] = '\0';
  }

  found->second.jobs = buffer;
}
