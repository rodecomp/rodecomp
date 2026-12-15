#include "Contents/Navigation/NavigationManager.h"

// INLINED
static bool IsLinkBlocked(CNavi_Link* link, bool allowGates, bool allowWarps, int side) {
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
  int result;

  for (; depth < 100; ++depth) {
    for (int i = first; i < count; ++i) {
      NaviDataEntry& entry = this->entries[i];
      if (this->info != entry.link->GetLinkedInfo()) {
        continue;
      }

      if (direct) {
        const int cost = entry.cost;
        if (this->range > cost) {
          best = i;
          this->range = cost;
        }
        result = this->range;
        goto found;
      }
      for (NaviLink& end : this->endLinks) {
        if (entry.link == end.link) {
          const int cost = entry.cost + end.cost;
          if (this->range > cost) {
            best = i;
            this->range = cost;
          }
          result = this->range;
          goto found;
        }
      }
      continue;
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

  result = 0;
  goto cleanup;

found:
  {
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

cleanup:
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
__declspec(noinline) NaviCell* CNaviData::GetCell(NaviCell* out) {
  *out = NaviCell{this->cellX, this->cellY};
  return out;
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
