#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>

template <>
// OFFSET: 0x00872070
// FUNCTION: fn_11113
inline std::function<__int64 __cdecl(void)> & std::function<__int64 __cdecl(void)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}
