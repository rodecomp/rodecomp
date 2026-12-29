#pragma once

#include <string>

extern template std::string std::operator+(const std::string&, const char* const);
template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
