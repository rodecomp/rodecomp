#pragma once

#include <string>

#include <map>

#include <array>
template <>
// OFFSET: 0x007341F0
// FUNCTION: fn_07593
inline std::array<char,2048> & std::map<int,std::array<char,2048>,std::less<int>,std::allocator<std::pair<int const ,std::array<char,2048> > > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

extern template std::string& std::string::insert(std::string::size_type, std::string::size_type, char);
