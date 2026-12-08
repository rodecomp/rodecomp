#pragma once

#include <list>
#include "Contents/World/WorldSpatialTree.h"

template <>
// OFFSET: 0x00CCEF40
// FUNCTION: fn_21231
inline std::list<WorldSpatialTree *,std::allocator<WorldSpatialTree *> >::~list() noexcept {
  this->_Tidy();
}
