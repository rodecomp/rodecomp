#pragma once

#include "UI/Window/UIWindow.h"
#include <unordered_set>

// OFFSET: 0x00A87FD0
// FUNCTION: fn_17082
template <>
template <>
inline auto std::_Hash<std::_Uset_traits<UIWindow *,std::_Uhash_compare<UIWindow *,std::hash<UIWindow *>,std::equal_to<UIWindow *> >,std::allocator<UIWindow *>,false> >::emplace<UIWindow * const &>(UIWindow * const & _V0) -> std::pair<iterator, bool> {
  const auto& _Keyval = _V0;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::forward<UIWindow * const &>(_V0));
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Uset_traits<UIWindow *,std::_Uhash_compare<UIWindow *,std::hash<UIWindow *>,std::equal_to<UIWindow *> >,std::allocator<UIWindow *>,false>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
