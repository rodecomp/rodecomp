#pragma once

#include <string>

extern template void std::string::reserve(std::string::size_type);

#include <vector>
#include "Client/Mode/CLoginMode.h"

template <>
// OFFSET: 0x00D8C850
// FUNCTION: fn_22259
constexpr std::vector<MapStateEntry>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00D8C8F0
// FUNCTION: fn_22260
constexpr std::vector<LoginStringRecord>::~vector() noexcept {
  this->_Tidy();
}
