#pragma once

#include "Utility/Async/NAsyncWorkQueue.h"
#include "Utility/Threading/NSyncObject.h"
#include <algorithm>

// OFFSET: 0x00731FA0
// FUNCTION: fn_07566
template <>
std::list<NAsyncWorkPtr, std::allocator<NAsyncWorkPtr>>::~list() noexcept {
  this->_Tidy();
}
