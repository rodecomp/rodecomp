#include "UI/Layout/SnapObject.h"
#include "UI/Window/UIWindow.h"

namespace {
  constexpr int snapEdgeCount = 4;
  static_assert(snapEdgeCount == sizeof(SnapObject::edges) / sizeof(SnapObject::edges[0]));
}

// OFFSET: 0x007E2240
// FUNCTION: fn_09695
SnapObject::SnapObject() : window(nullptr), visited(0) {
}

// OFFSET: 0x007E24C0
// FUNCTION: fn_47509
SnapObject::~SnapObject() = default;

// OFFSET: 0x007E2960
// FUNCTION: fn_09704
void SnapObject::Remove(SnapObject* object) {
  if (!object) {
    return;
  }

  for (int side = 0; side < snapEdgeCount; ++side) {
    for (auto node = this->edges[side].begin(); node != this->edges[side].end(); ++node) {
      if (*node == object) {
        this->edges[side].erase(node);
        break;
      }
    }
  }
}

// OFFSET: 0x007E2C20
// FUNCTION: fn_09710
bool SnapObject::Contains(SnapObject* target) {
  if (this->visited == 1) {
    return false;
  }

  if (target == this) {
    return true;
  }

  this->visited = 1;

  for (int side = 0; side < snapEdgeCount; ++side) {
    for (auto node = this->edges[side].begin(); node != this->edges[side].end(); ++node) {
      if ((*node)->Contains(target)) {
        return true;
      }
    }
  }

  return false;
}

// OFFSET: 0x007E2C90
// FUNCTION: fn_09711
bool SnapObject::Connected(SnapObject* target) {
  if (this->visited == 1 || target == this) {
    return false;
  }

  this->visited = 1;

  for (int side = 0; side < snapEdgeCount; ++side) {
    if (!this->edges[side].empty()) {
      for (auto node = this->edges[side].begin(); node != this->edges[side].end(); ++node) {
        if ((*node)->Contains(target)) {
          return true;
        }
      }
    }
  }

  return false;
}

// OFFSET: 0x007E2B00
// FUNCTION: fn_09707
int SnapObject::GetHeight() const {
  return this->window->geometry.height;
}

// OFFSET: 0x007E2B10
// FUNCTION: fn_09708
void SnapObject::AccumulateHeight(int& height, int side) const {
  const SnapObject* lastPositiveHeightNeighbor = nullptr;
  height = (height + this->window->geometry.height);

  for (auto it = this->edges[side].begin(); it != this->edges[side].end(); ++it) {
    if ((*it)->window->geometry.height > 0) {
      lastPositiveHeightNeighbor = *it;
    }
  }

  if (lastPositiveHeightNeighbor) {
    lastPositiveHeightNeighbor->AccumulateHeight(height, side);
  }
}
