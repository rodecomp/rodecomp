#pragma once

#include <vector>

class UITextButton;

template __declspec(noinline) void std::vector<UITextButton*>::_Tidy() noexcept;
template __declspec(noinline) UITextButton** std::allocator<UITextButton*>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<UITextButton*>::_Change_array(UITextButton** const, const std::size_t, const std::size_t);
template __forceinline std::pair<int, int>* std::allocator<std::pair<int, int>>::allocate(const std::size_t);

template <>
// OFFSET: 0x0086FC90
// FUNCTION: fn_11093
constexpr std::vector<UITextButton*>::~vector() noexcept {
  this->_Tidy();
}
