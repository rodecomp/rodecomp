#pragma once

#include <string>
#include <vector>

extern template std::vector<int>::vector(const std::vector<int>&);
extern template std::vector<const char*>::vector(const std::vector<const char*>&);
extern template std::string std::operator+(const char* const, const std::string&);
extern template std::string std::operator+(const std::string&, const std::string&);
extern template void std::vector<unsigned char>::_Tidy() noexcept;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
