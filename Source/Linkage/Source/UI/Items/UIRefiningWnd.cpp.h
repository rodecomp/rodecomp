#pragma once

#include <string>

template std::string& std::string::operator=(std::string&&) noexcept;

#include <vector>
#include "UI/Items/UIRefiningWnd.h"

template <>
// OFFSET: 0x007F4C80
// FUNCTION: fn_09894
constexpr std::vector<RefiningMaterial>::~vector() noexcept {
  this->_Tidy();
}
