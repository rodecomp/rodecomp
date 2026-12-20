#pragma once

#include <map>
#include <string>

template <>
// OFFSET: 0x008A59E0
// FUNCTION: fn_11683
inline auto std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> > >::operator[](key_type&& _Keyval) -> mapped_type& {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}
