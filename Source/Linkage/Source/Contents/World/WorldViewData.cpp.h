#pragma once

#include <cstddef>
#include <string>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

#include <vector>

class CWorldViewMap;
class CWorldViewField;

template <>
// OFFSET: 0x00613240
// FUNCTION: fn_04347
constexpr std::vector<CWorldViewMap*>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x006132D0
// FUNCTION: fn_04348
constexpr std::vector<CWorldViewField*>::~vector() noexcept {
  this->_Tidy();
}
