#pragma once

#include "Utility/Async/NAsyncWorkMgr.h"
#include <new>

// OFFSET: 0x007314A0
// FUNCTION: fn_07548
template <>
constexpr std::vector<NAsyncWorkThread *, std::allocator<NAsyncWorkThread *>>::~vector() noexcept {
  this->_Tidy();
}
