#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <json/reader.h>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template std::vector<std::string>::~vector();

// OFFSET: 0x005BB7C0
// FUNCTION: fn_48399
template std::deque<Json::Value*>::~deque();
// OFFSET: 0x005BB890
// FUNCTION: fn_48401
template std::deque<Json::Reader::ErrorInfo>::~deque();
// OFFSET: 0x005BBA20
// FUNCTION: fn_48400
template std::stack<Json::Value*>::~stack();
