#pragma once

#include <string>

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template std::string& std::string::operator=(std::string&&) noexcept;
template std::string std::operator+(const char* const, const std::string&);
