#pragma once

#include "Resource/World/GroundResource.h"
#include "Resource/ResourceMgr.h"
#include <cstring>

// OFFSET: 0x0074E2F0
// FUNCTION: fn_07907
template <>
constexpr std::vector<GroundWater, std::allocator<GroundWater>>::~vector() noexcept {
  this->_Tidy();
}
