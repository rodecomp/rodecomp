#pragma once

#include "UI/Layout/SnapObject.h"

// OFFSET: 0x007E2360
// FUNCTION: fn_09696
template <>
inline std::list<SnapObject *, std::allocator<SnapObject *>>::~list() noexcept {
  this->_Tidy();
}
