#pragma once

#include <vector>

// OFFSET: 0x00548B90
// FUNCTION: fn_01861
template <>
constexpr void std::vector<unsigned long>::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

template <>
// OFFSET: 0x00545950
// FUNCTION: fn_01833
constexpr std::vector<unsigned long,std::allocator<unsigned long> >::~vector() noexcept {
  _Tidy();
}
