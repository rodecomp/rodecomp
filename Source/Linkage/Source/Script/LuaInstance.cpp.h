#pragma once

#include <string>

template <>
// OFFSET: 0x0051EAC0
// FUNCTION: fn_01076
constexpr void std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::deallocate(std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Ptr, const size_t _Count) {
  std::_Deallocate<std::_New_alignof<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>>(_Ptr, sizeof(std::basic_string<char,std::char_traits<char>,std::allocator<char> >) * _Count);
}
