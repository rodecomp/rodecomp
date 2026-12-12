#pragma once

#include "Client/Session/Session.h"
#include "Contents/Jobs/JobInheritance.h"
#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>
#include "Contents/Jobs/JobId.h"

template __declspec(noinline) void std::vector<std::string>::resize(size_type, const std::string&);


template <>
// OFFSET: 0x00E040C0
// FUNCTION: fn_23712
constexpr void std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::resize(const size_type _Newsize, const value_type& _Val) {
  _Resize(_Newsize, _Val);
}
