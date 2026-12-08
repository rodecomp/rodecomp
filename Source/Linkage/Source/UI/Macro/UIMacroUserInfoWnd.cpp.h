#pragma once

#include <vector>

class UIButton;

// OFFSET: 0x007F2EF0
// FUNCTION: fn_09877
template <>
constexpr void std::vector<UIButton*>::push_back(const value_type& _Val) {
  emplace_back(_Val);
}
