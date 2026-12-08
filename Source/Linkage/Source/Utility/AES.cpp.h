#pragma once

#include "Utility/AES.h"
#include <cstring>
#include <vector>

template <>
// OFFSET: 0x0057C8D0
// FUNCTION: fn_02606
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}
