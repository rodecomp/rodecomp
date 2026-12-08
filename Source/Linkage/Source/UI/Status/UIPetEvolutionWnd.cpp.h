#pragma once

#include <vector>

class UITextButton;

template __declspec(noinline) void std::vector<UITextButton*>::_Tidy() noexcept;

template <>
// OFFSET: 0x0086FC90
// FUNCTION: fn_11093
constexpr std::vector<UITextButton*>::~vector() noexcept {
  this->_Tidy();
}
