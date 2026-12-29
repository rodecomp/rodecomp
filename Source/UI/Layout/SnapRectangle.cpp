#include "UI/Layout/SnapRectangle.h"

#include "Utility/Text/TextTokens.h"

#include <cstdlib>
#include <cstring>
#include <utility>

namespace {
  constexpr int snapTolerance = 10;

  // INLINED
  bool SnapLeadingEdge(int edge, int value, int& offset) {
    if (value < edge - snapTolerance || value > edge + snapTolerance) {
      return false;
    }
    offset = edge - value;
    return true;
  }

  // INLINED
  bool SnapTrailingEdge(int edge, int value, int& offset) {
    if (value > edge + snapTolerance || value < edge - snapTolerance) {
      return false;
    }
    offset = edge - value;
    return true;
  }
}

// OFFSET: 0x009B50C0
// FUNCTION: fn_45773
bool SnapRectangle::Overlaps(int firstBegin, int firstEnd, int secondBegin, int secondEnd) const {
  return (secondBegin >= firstBegin && secondBegin <= firstEnd) || (secondEnd >= firstBegin && secondEnd <= firstEnd) ||
         (firstBegin >= secondBegin && firstBegin <= secondEnd) || (firstEnd >= secondBegin && firstEnd <= secondEnd);
}

// OFFSET: 0x009B5250
// FUNCTION: fn_13839
void SnapRectangle::Set(int x, int y, int width, int height) {
  this->left.position = x;
  this->left.begin = y;
  const int bottom = y + height;
  this->left.end = bottom;
  const int right = x + width;
  this->right.position = right;
  this->right.begin = y;
  this->right.end = bottom;
  this->top.position = y;
  this->top.begin = x;
  this->top.end = right;
  this->bottom.position = bottom;
  this->bottom.begin = x;
  this->bottom.end = right;
}

// OFFSET: 0x009B5200
// FUNCTION: fn_13838
void SnapRectangle::ReverseEdges() {
  Edge edge = this->left;
  this->left = this->right;
  this->right = edge;
  edge = this->top;
  this->top = this->bottom;
  this->bottom = edge;
}

// OFFSET: 0x009B4F70
// FUNCTION: fn_13836
void SnapRectangle::Snap(const SnapRectangle& other, int& dx, int& dy) const {
  dx = 0;
  dy = 0;
  if (this->Overlaps(this->left.begin, this->left.end, other.right.begin, other.right.end)) {
    if (SnapLeadingEdge(this->left.position, other.right.position, dx) || SnapTrailingEdge(this->right.position, other.left.position, dx)) {
      if (!SnapLeadingEdge(this->top.position, other.top.position, dy)) {
        SnapTrailingEdge(this->bottom.position, other.bottom.position, dy);
      }
    }
  }

  if (this->Overlaps(this->top.begin, this->top.end, other.bottom.begin, other.bottom.end)) {
    if (SnapLeadingEdge(this->top.position, other.bottom.position, dy) || SnapTrailingEdge(this->bottom.position, other.top.position, dy)) {
      if (SnapLeadingEdge(this->left.position, other.left.position, dx)) {
        return;
      }
      const int right = this->right.position;
      const int otherRight = other.right.position;
      if (otherRight <= right + snapTolerance && otherRight >= right - snapTolerance) {
        dx = right - otherRight;
      }
    }
  }
}

#include <map>

class UIWindow;

template <>
// OFFSET: 0x00AB0D00
// FUNCTION: fn_17324
void std::_Tree<std::_Tmap_traits<UIWindow*, SnapRectangle, std::less<UIWindow*>, std::allocator<std::pair<UIWindow* const, SnapRectangle>>, false>>::clear() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Orphan_ptr(nullptr);
  auto _Head = _Scary->_Myhead;
  _Scary->_Erase_tree(_Getal(), _Head->_Parent);
  _Head->_Parent = _Head;
  _Head->_Left = _Head;
  _Head->_Right = _Head;
  _Scary->_Mysize = 0;
}
