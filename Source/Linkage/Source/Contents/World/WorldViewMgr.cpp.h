#pragma once

#include <cstddef>
#include <string>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

#include <vector>

class CWorldViewWorld;
struct WorldViewRecord;

template <>
// OFFSET: 0x006151A0
// FUNCTION: fn_04371
constexpr std::vector<CWorldViewWorld*>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00615230
// FUNCTION: fn_04372
constexpr std::vector<WorldViewRecord>::~vector() noexcept {
  this->_Tidy();
}
