#include "Contents/Navigation/NavigationManager.h"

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
__declspec(noinline) CNaviInfo* CNaviData::GetInfo() {
  return this->info;
}

// OFFSET: 0x00B888F0
// FUNCTION: fn_19378
__declspec(noinline) std::pair<int, int> CNaviData::GetCell() {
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
