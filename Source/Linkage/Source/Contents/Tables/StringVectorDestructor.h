#pragma once

#include <string>
#include <vector>

template <>
// OFFSET: 0x00588710
// FUNCTION: fn_02728
constexpr std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::~vector() noexcept {
  _Tidy();
}
