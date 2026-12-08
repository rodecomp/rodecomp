#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// OFFSET: 0x00548B90
// FUNCTION: fn_01861
template <>
constexpr void std::vector<std::uint32_t>::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}
