#include "Contents/Navigation/NavigationManager.h"

#include "Contents/Tables/MessageTable.h"
#include "Resource/MSGSTRINGID.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>

namespace {
  enum NavigationQueryKind : int {
    NAVIGATION_QUERY_INVALID = 0,
    NAVIGATION_QUERY_KEYWORDS = 1,
    NAVIGATION_QUERY_ALL = 2,
    NAVIGATION_QUERY_MOB_LEVEL = 3,
    NAVIGATION_QUERY_MOB_TITLE = 4,
  };
}

// OFFSET: 0x00B88090
// FUNCTION: fn_19362
NaviDataEntry::NaviDataEntry(int previous, CNavi_Link* link, int cost) : previous(previous), link(link), cost(cost) {
}

// OFFSET: 0x00B880B0
// FUNCTION: fn_19363
NaviDataEntry::NaviDataEntry() : previous(-1), link(nullptr), cost(0) {
}

// OFFSET: 0x00B880D0
// FUNCTION: fn_19364
CNaviData::CNaviData() {
  this->info = nullptr;
  this->cellX = 0;
  this->cellY = 0;
  this->range = 50000;
}

// OFFSET: 0x00B88530
// FUNCTION: fn_19371
CNaviData::~CNaviData() {
  this->info = nullptr;
  this->cellX = 0;
  this->cellY = 0;
  this->range = 50000;
  this->startLinks.clear();
  this->endLinks.clear();
  this->entries.clear();

  for (std::vector<CNavi_Link*>::iterator it = this->objects.begin(); it != this->objects.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->objects.clear();
  auto& destinations = this->destinations;

  for (std::vector<CNaviInfo*>::iterator it = destinations.begin(); it != destinations.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  destinations.clear();
}

// OFFSET: 0x00B886A0
// FUNCTION: fn_19372
bool CNaviData::AddDestination(CNaviInfo* info) {
  CNaviInfo* entry = info;
  if (!entry) {
    return false;
  }
  this->destinations.push_back(entry);
  return true;
}

// OFFSET: 0x00B886E0
// FUNCTION: fn_19373
bool CNaviData::AddObject(CNavi_Link* link) {
  std::vector<CNavi_Link*>& objects = this->objects;
  CNavi_Link* entry = link;
  if (!entry) {
    return false;
  }
  objects.push_back(entry);
  return true;
}

// OFFSET: 0x00B89940
// FUNCTION: fn_19387
bool CNaviData::SetDestination(CNaviInfo* info, int cellX, int cellY) {
  if (info == nullptr) {
    return false;
  }
  this->info = info;
  this->cellX = cellX;
  this->cellY = cellY;
  return true;
}

// OFFSET: 0x00B887D0
// FUNCTION: fn_51515
CNaviInfo* CNaviData::GetDestination(unsigned int index) const {
  if (this->destinations.empty()) {
    return nullptr;
  }
  return index >= this->destinations.size() ? nullptr : this->destinations[index];
}

// OFFSET: 0x00B88800
// FUNCTION: fn_19376
CNaviInfo* CNavigationManager::FindObject(const char* name) const {
  for (auto it = this->data.destinations.begin(); it != this->data.destinations.end(); ++it) {
    if ((*it)->HasName(name)) {
      return *it;
    }
  }
  return nullptr;
}

// INLINED
template <typename T>
static T* FindNaviObjectWithId(std::vector<T*>& objects, unsigned int id) {
  for (auto it = objects.begin(); it != objects.end(); ++it) {
    if ((*it)->HasId(id)) {
      return *it;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B888B0
// FUNCTION: fn_51433
CNavi_Link* CNaviData::FindLinkByName(const char* name) {
  for (std::vector<CNavi_Link*>::iterator it = this->objects.begin(); it != this->objects.end(); ++it) {
    if ((*it)->IsNamed(name)) {
      return *it;
    }
  }

  return nullptr;
}

// OFFSET: 0x00B88720
// FUNCTION: fn_51745
CNavi_Object* CNaviData::FindObject(int id, unsigned short kinds) {
  if (id < 10000) {
    return nullptr;
  }

  const std::vector<CNaviInfo*>::iterator end = this->destinations.end();
  for (std::vector<CNaviInfo*>::iterator it = this->destinations.begin(); it != end; ++it) {
    if (0 < (kinds & 0x1)) {
      CNavi_Object* npc = (*it)->FindNpc(id, true);
      if (npc != nullptr) {
        return npc;
      }
    }
    if (0 < (kinds & 0x10)) {
      CNavi_Object* mob = (*it)->FindMob(id, true);
      if (mob != nullptr) {
        return mob;
      }
    }
    if (0 < (kinds & 0x100)) {
      CNavi_Link* link = (*it)->FindLink(id, true);
      if (link != nullptr) {
        return reinterpret_cast<CNavi_Object*>(link);
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00B88840
// FUNCTION: fn_19377
CNavi_Link* CNaviData::FindLink(unsigned int key, bool byId) {
  if (byId) {
    return FindNaviObjectWithId(this->objects, key);
  }
  if (this->objects.empty()) {
    return nullptr;
  }
  return key >= this->objects.size() ? nullptr : this->objects[key];
}

// OFFSET: 0x00B88910
// FUNCTION: fn_19379
int NaviCell::GetY() const {
  return this->y;
}

// OFFSET: 0x00B88930
// FUNCTION: fn_19381
void CNaviData::ClearAll() {
  this->Clear();

  for (auto it = this->objects.begin(); it != this->objects.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->objects.clear();

  for (auto it = this->destinations.begin(); it != this->destinations.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->destinations.clear();
}

// OFFSET: 0x00B88A00
// FUNCTION: fn_45449
void CNaviData::Clear() {
  this->startLinks.clear();
  this->info = nullptr;
  this->cellX = 0;
  this->cellY = 0;
  this->range = 50000;
  this->endLinks.clear();

  this->entries.clear();
}

// OFFSET: 0x00B887B0
// FUNCTION: fn_19374
int NaviDataEntry::GetPrevious() const {
  return this->previous;
}

// OFFSET: 0x00B887C0
// FUNCTION: fn_19375
int NaviDataEntry::GetCost() const {
  return this->cost;
}

// OFFSET: 0x00B890E0
// FUNCTION: fn_19384
bool CNaviData::CollectLinksTo(CNaviInfo* target, std::vector<CNavi_Link*>* out) {
  out->clear();
  for (auto info = this->destinations.begin(); info != this->destinations.end(); ++info) {
    std::vector<CNavi_Link*>::iterator link;
    for (link = (*info)->LinksBegin(); link != (*info)->LinksEnd(); ++link) {
      if (target == (*link)->GetLinkedInfo()) {
        out->push_back(*link);
      }
    }
  }
  for (auto& link : this->objects) {
    if (target == link->GetLinkedInfo()) {
      out->push_back(link);
    }
  }
  return out->size() != 0;
}

// OFFSET: 0x00B89970
// FUNCTION: fn_19388
int CNaviData::DestinationCount() const {
  return static_cast<int>(this->destinations.size());
}

// OFFSET: 0x00B89980
// FUNCTION: fn_19389
int CNaviData::ObjectCount() const {
  return static_cast<int>(this->objects.size());
}

// OFFSET: 0x00B88A60
// FUNCTION: fn_19382
void NaviDataEntry::Init() {
  this->previous = -1;
  this->link = nullptr;
  this->cost = 0;
}

// OFFSET: 0x00B88A80
// FUNCTION: fn_51516
void CNaviData::ClearVisited() {
  for (CNaviInfo* destination : this->destinations) {
    destination->SetVisited(false);
  }
}

// OFFSET: 0x00B88AB0
// FUNCTION: fn_19383
bool CNaviData::Search(std::string query, int type, std::vector<NavigationTarget>& out) {
  if (query.empty()) {
    return false;
  }
  std::vector<std::string> tokens;
  std::vector<char> text(query.begin(), query.end());
  bool result = false;
  text.push_back(0);
  std::vector<int> spaces;
  spaces.push_back(-1);
  for (int i = 0; i < text.size(); ++i) {
    if (text[i] == ' ') {
      spaces.push_back(i);
    }
  }
  spaces.push_back(static_cast<int>(text.size()) - 1);
  for (auto it = spaces.begin(); it != spaces.end() - 1;) {
    int start = *it + 1;
    ++it;
    if (start < *it) {
      std::string token(&text[0] + start, &text[0] + *it);
      tokens.push_back(token);
    }
  }
  if (tokens.empty()) {
    result = false;
  } else {
    int kind = this->ParseSearchKind(tokens);
    out.clear();
    const auto end = this->destinations.end();
    for (auto infoIt = this->destinations.begin(); infoIt != end; ++infoIt) {
      auto& info = *infoIt;
      if (kind == NAVIGATION_QUERY_ALL) {
        info->CollectTargets(type, out);
      } else if (kind == NAVIGATION_QUERY_MOB_LEVEL) {
        info->CollectMobsInRange(std::atoi(tokens[0].c_str()), std::atoi(tokens[1].c_str()), out);
      } else if (kind == NAVIGATION_QUERY_MOB_TITLE) {
        if (tokens.size() == 2) {
          info->CollectMobsByTitle(tokens[1].c_str(), out);
        }
      } else {
        info->Search(type, tokens, out);
      }
    }
    result = true;
  }
  return result;
}

// OFFSET: 0x00B891C0
// FUNCTION: fn_19385
int CNaviData::ParseSearchKind(std::vector<std::string>& tokens) {
  if (std::strncmp(tokens[0].c_str(), LookupMessage(MSI_NAVIGATION_ZZ), std::strlen(LookupMessage(MSI_NAVIGATION_ZZ))) == 0) {
    std::size_t prefixLength = std::strlen(LookupMessage(MSI_NAVIGATION_ZZLV));
    if (prefixLength < tokens[0].size() && std::strncmp(tokens[0].c_str(), LookupMessage(MSI_NAVIGATION_ZZLV), prefixLength) == 0) {
      std::string token(tokens[0]);
      const char* separator = std::strstr(token.c_str(), LookupMessage(MSI_NAVIGATION_ZZLIMIT));
      std::string minimum;
      std::string maximum;
      if (separator == nullptr) {
        minimum.assign(token.c_str() + prefixLength, token.c_str() + token.size());
        maximum = minimum;
      } else {
        minimum.assign(token.c_str() + prefixLength, separator);
        maximum.assign(separator + std::strlen(LookupMessage(MSI_NAVIGATION_ZZLIMIT)), token.c_str() + token.size());
        if (maximum.size() == 0) {
          const char* defaultMaximum = "500";
          maximum.assign(defaultMaximum, 3);
        }
      }
      int low = std::atoi(minimum.c_str());
      int high = std::atoi(maximum.c_str());
      int kind;
      if (low < 1 || high < 1 || low > high) {
        kind = NAVIGATION_QUERY_INVALID;
      } else {
        tokens.clear();
        tokens.push_back(minimum);
        tokens.push_back(maximum);
        kind = NAVIGATION_QUERY_MOB_LEVEL;
      }
      return kind;
    }
    if (std::strncmp(tokens[0].c_str(), LookupMessage(MSI_NAVIGATION_ZZALL), std::strlen(LookupMessage(MSI_NAVIGATION_ZZALL))) == 0) {
      return NAVIGATION_QUERY_ALL;
    }
    return std::strncmp(tokens[0].c_str(), "$$DB", 4) == 0 ? NAVIGATION_QUERY_MOB_TITLE : NAVIGATION_QUERY_INVALID;
  }
  return NAVIGATION_QUERY_KEYWORDS;
}

// OFFSET: 0x00B896E0
// FUNCTION: fn_19386
CNavi_Object* CNaviData::FindMobByTitle(std::string title) {
  std::vector<NavigationTarget> targets;
  const auto end = this->destinations.end();
  for (auto it = this->destinations.begin(); it != end; ++it) {
    (*it)->CollectMobsByTitle(title, targets);
    if (targets.begin() != targets.end()) {
      return static_cast<CNavi_Object*>(targets.front().object);
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8A790
// FUNCTION: fn_48807
bool CNaviData::IsLinkBlocked(CNavi_Link* link, bool allowGates, bool allowWarps, int side) {
  const int type = link->GetType();
  if (type == NAVIGATION_OBJECT_SERVICE_WARP && !allowGates) {
    return true;
  }
  if (type == NAVIGATION_OBJECT_AIRSHIP && !allowWarps) {
    return true;
  }
  if (type != NAVIGATION_OBJECT_UNKNOWN_202 && type != NAVIGATION_OBJECT_UNKNOWN_203) {
    if (link->GetLinkedInfo()->IsVisited()) {
      return true;
    }
  } else {
    if (allowGates != true) {
      return true;
    }
    if (type == NAVIGATION_OBJECT_UNKNOWN_202) {
      if (side == NAVIGATION_ROUTE_SIDE_UNKNOWN_2) {
        return false;
      }
    } else if (type == NAVIGATION_OBJECT_UNKNOWN_203) {
      if (side == NAVIGATION_ROUTE_SIDE_UNKNOWN_1) {
        return false;
      }
    }
    return true;
  }
  return false;
}

// OFFSET: 0x00B8A810
// FUNCTION: fn_48809
bool CNaviData::SelectFinalEntry(int index, int* best, bool direct) {
  NaviDataEntry& entry = this->entries[index];
  if (this->info != entry.link->GetLinkedInfo()) {
    return false;
  }

  if (direct) {
    if (this->range > entry.cost) {
      this->range = entry.cost;
      *best = index;
    }
    return true;
  }
  for (std::vector<NaviLink>::iterator it = this->endLinks.begin(); it != this->endLinks.end(); ++it) {
    if (entry.link == it->link) {
      if (this->range > entry.cost + it->cost) {
        this->range = entry.cost + it->cost;
        *best = index;
      }
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00B8A890
// FUNCTION: fn_50937
int CNaviData::AddObjectEntries() {
  for (std::vector<CNavi_Link*>::iterator it = this->objects.begin(); it != this->objects.end(); ++it) {
    (*it)->SetDepth(0);
    NaviDataEntry entry(-1, *it, 1);
    this->entries.push_back(entry);
  }
  return static_cast<int>(this->entries.size());
}

// OFFSET: 0x00B89990
// FUNCTION: fn_19390
int CNaviData::FindRoute(std::vector<CNavi_Link*>* route, bool direct, bool allowGates, bool includeObjects, bool allowWarps, int side) {
  this->entries.clear();

  for (CNaviInfo* destination : this->destinations) {
    destination->SetVisited(false);
  }

  if (includeObjects) {
    for (std::vector<CNavi_Link*>::iterator it = this->objects.begin(); it != this->objects.end(); ++it) {
      (*it)->SetDepth(0);
      NaviDataEntry entry(-1, *it, 1);
      this->entries.push_back(entry);
    }
  }

  for (std::vector<NaviLink>::iterator it = this->startLinks.begin(); it != this->startLinks.end(); ++it) {
    CNavi_Link* link = it->link;
    if (IsLinkBlocked(link, allowGates, allowWarps, side)) {
      continue;
    }
    it->link->SetDepth(0);
    NaviDataEntry entry(-1, it->link, it->cost);
    this->entries.push_back(entry);
  }

  int first = 0;
  int depth = 1;
  int count = static_cast<int>(this->entries.size());
  int best = -1;
  bool found = false;

  for (; depth < 100; ++depth) {
    for (int i = first; i < count; ++i) {
      if (this->SelectFinalEntry(i, &best, direct)) {
        found = true;
        break;
      }
    }

    if (found) {
      break;
    }

    for (int i = first; i < count; ++i) {
      CNavi_Link* current = this->entries[i].link;
      for (std::vector<NaviLink>::iterator it = current->LinkedBegin(); it != current->LinkedEnd(); ++it) {
        CNavi_Link* next = it->link;
        if (next == nullptr) {
          continue;
        }

        if (depth == next->GetDepth()) {
          const int cost = it->cost + this->entries[i].cost;
          for (std::size_t j = count; j < this->entries.size(); ++j) {
            if (next == this->entries[j].link) {
              if (this->entries[j].cost > cost) {
                this->entries[j] = NaviDataEntry(i, next, cost);
              }
              break;
            }
          }
          continue;
        }

        if (depth < next->GetDepth() || next->GetDepth() != -1) {
          continue;
        }

        if (IsLinkBlocked(next, allowGates, allowWarps, side)) {
          continue;
        }
        next->SetDepth(depth);
        this->entries.push_back(static_cast<const NaviDataEntry&>(NaviDataEntry(i, next, this->entries[i].cost + it->cost)));
      }
    }

    first = count;
    count = static_cast<int>(this->entries.size());
    if (first == count) {
      break;
    }
  }

  int result = 0;
  if (found) {
    result = this->range;
    std::vector<CNavi_Link*> path;
    for (int index = best; index != -1; index = this->entries[index].previous) {
      CNavi_Link* link = this->entries[index].link;
      path.push_back(link);
    }
    route->clear();
    for (int index = static_cast<int>(path.size()) - 1; index >= 0; --index) {
      route->push_back(path[index]);
    }
  }

  this->range = 50000;
  this->entries.clear();
  this->ResetLinkDepths();
  return result;
}

// OFFSET: 0x00B8A000
// FUNCTION: fn_52259
int CNaviData::FindMapRoute(std::vector<CNavi_Link*>* route, bool direct, bool allowGates, bool includeObjects, bool allowWarps, int side) {
  this->entries.clear();

  for (std::vector<CNaviInfo*>::iterator destination = this->destinations.begin(), last = this->destinations.end(); destination != last; ++destination) {
    (*destination)->SetVisited(false);
  }
  this->startLinks[0].link->GetInfo()->SetVisited(true);

  if (includeObjects) {
    for (std::vector<CNavi_Link*>::iterator it = this->objects.begin(); it != this->objects.end(); ++it) {
      (*it)->SetDepth(1);
      NaviDataEntry entry(-1, *it, 1);
      this->entries.push_back(entry);
    }
  }

  for (std::vector<NaviLink>::iterator it = this->startLinks.begin(); it != this->startLinks.end(); ++it) {
    CNavi_Link* link = it->link;
    if (IsLinkBlocked(link, allowGates, allowWarps, side)) {
      continue;
    }
    it->link->GetLinkedInfo()->SetVisited(true);
    it->link->SetDepth(1);
    NaviDataEntry entry(-1, it->link, it->cost);
    this->entries.push_back(entry);
  }

  int best = -1;
  int first = 0;
  int count = static_cast<int>(this->entries.size());
  bool found = false;

  for (int depth = 1; depth < 100 && !found; ++depth) {
    for (int i = first; i < count; ++i) {
      if (this->SelectFinalEntry(i, &best, direct)) {
        found = true;
      }

      if (found) {
        continue;
      }

      CNavi_Link* current = this->entries[i].link;
      const std::vector<NaviLink>::iterator end = current->LinkedEnd();
      for (std::vector<NaviLink>::iterator it = current->LinkedBegin(); it != end; ++it) {
        CNavi_Link* next = it->link;
        if (next == nullptr || IsLinkBlocked(next, allowGates, allowWarps, side) || next->GetDepth() != 0) {
          continue;
        }

        next->GetLinkedInfo()->SetVisited(true);
        next->SetDepth(depth + 1);
        this->entries.push_back(static_cast<const NaviDataEntry&>(NaviDataEntry(i, next, this->entries[i].cost + it->cost)));
      }
    }

    first = count;
    count = static_cast<int>(this->entries.size());
    if (first == count) {
      break;
    }
  }

  int result = 0;
  if (found) {
    result = this->range;
    std::vector<CNavi_Link*> path;
    for (int index = best; index != -1; index = this->entries[index].previous) {
      CNavi_Link* link = this->entries[index].link;
      path.push_back(link);
    }
    route->clear();
    for (int index = static_cast<int>(path.size()) - 1; index >= 0; --index) {
      route->push_back(path[index]);
    }
  }

  this->range = 50000;
  this->entries.clear();
  this->ResetLinkDepths();
  return result;
}

// OFFSET: 0x00B88920
// FUNCTION: fn_19380
CNaviInfo* CNaviData::GetInfo() {
  return this->info;
}

// OFFSET: 0x00B888F0
// FUNCTION: fn_19378
std::pair<int, int> CNaviData::GetCell() {
  return std::make_pair(this->cellX, this->cellY);
}

// OFFSET: 0x00B8A720
// FUNCTION: fn_19394
void CNaviData::ResetLinkDepths() {
  for (std::vector<CNaviInfo*>::iterator destination = this->destinations.begin(), last = this->destinations.end(); destination != last; ++destination) {
    std::vector<CNavi_Link*>::const_iterator end = (*destination)->LinksEnd();
    for (std::vector<CNavi_Link*>::const_iterator it = (*destination)->LinksBegin(); it != end; ++it) {
      (*it)->SetDepth(-1);
    }
  }
}

// OFFSET: 0x00B94890
// FUNCTION: fn_19568
std::vector<char> CNavigationManager::WriteTarget(NavigationTarget target) {
  std::vector<char> buffer;
  if (target.object == nullptr) {
    return buffer;
  }

  buffer.resize(sizeof(int), '\0');
  reinterpret_cast<NaviTargetRecord*>(buffer.data())->type = target.type;

  if (target.type == NAVIGATION_TARGET_MAP || target.type == NAVIGATION_TARGET_CELL) {
    std::string name = static_cast<CNaviInfo*>(target.object)->GetName();
    buffer.insert(buffer.end(), name.begin(), name.end());
  } else if (target.type == NAVIGATION_TARGET_MOB) {
    std::vector<char> object = this->WriteObject(static_cast<CNavi_Object*>(target.object));
    buffer.insert(buffer.end(), object.begin(), object.end());
  } else if (target.type == NAVIGATION_TARGET_NPC) {
    std::vector<char> object = this->WriteObject(static_cast<CNavi_Object*>(target.object));
    buffer.insert(buffer.end(), object.begin(), object.end());
  }

  return buffer;
}
