#pragma once

#include <map>

class UIWindow;

template <>
// OFFSET: 0x00914B30
// FUNCTION: fn_12546
inline auto std::map<int, UIWindow*, std::less<int>, std::allocator<std::pair<int const, UIWindow*>>>::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}
