#pragma once

#include <map>

template <>
template <>
// OFFSET: 0x00946730
// FUNCTION: fn_12843
inline auto std::_Tree<std::_Tmap_traits<int,void (__cdecl*)(void),std::less<int>,std::allocator<std::pair<int const ,void (__cdecl*)(void)> >,0> >::_Find_lower_bound<int>(int const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,void (__cdecl*)(void),std::less<int>,std::allocator<std::pair<int const ,void (__cdecl*)(void)> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
