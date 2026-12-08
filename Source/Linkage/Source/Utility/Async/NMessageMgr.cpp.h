#pragma once

#include "Utility/Async/NMessageMgr.h"
#include "Utility/Threading/NSyncObject.h"
#include <new>

// OFFSET: 0x007356E0
// FUNCTION: fn_07607
template <>
std::_Tree<std::_Tmap_traits<unsigned int, NInter *, std::less<unsigned int>, std::allocator<std::pair<unsigned int const, NInter *>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
