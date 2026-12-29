#pragma once

#include "Render/Device/RenderAdapter.h"
#include <atlbase.h>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

template <>
// OFFSET: 0x00569A10
// FUNCTION: fn_02269
constexpr std::vector<RenderAdapterInfo,std::allocator<RenderAdapterInfo> >::~vector() noexcept {
  _Tidy();
}
template std::basic_string<char>::~basic_string();
