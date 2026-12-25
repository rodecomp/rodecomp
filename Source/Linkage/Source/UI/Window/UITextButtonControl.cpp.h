#pragma once

#include "UI/Window/UIControl.h"

#include <map>

// OFFSET: 0x009EC3E0
// FUNCTION: fn_14558
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,unsigned int,std::less<int>,std::allocator<std::pair<int const ,unsigned int> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,unsigned int,std::less<int>,std::allocator<std::pair<int const ,unsigned int> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
      _Result._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Result._Location._Child = std::_Tree_child::_Left;
      _Result._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }

  return _Result;
}

template <>
// OFFSET: 0x009EC850
// FUNCTION: fn_14560
inline unsigned int& std::map<int, unsigned int, std::less<int>, std::allocator<std::pair<int const, unsigned int>>>::operator[](int const& _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, std::size_t, const char* const, std::size_t) noexcept;
