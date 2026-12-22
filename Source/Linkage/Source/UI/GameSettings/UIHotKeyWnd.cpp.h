#pragma once

#include "Contents/Hotkeys/HotkeyInfo.h"

#include <map>

template __declspec(noinline) HotkeyInfo& std::map<int, HotkeyInfo>::operator[](const int&);


template <>
// OFFSET: 0x00942340
// FUNCTION: fn_12802
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,HotkeyInfo>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,HotkeyInfo>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

// OFFSET: 0x0090F8D0
// FUNCTION: fn_12481
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,HotkeyInfo,std::less<int>,std::allocator<std::pair<int const ,HotkeyInfo> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,HotkeyInfo,std::less<int>,std::allocator<std::pair<int const ,HotkeyInfo> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x0090F360
// FUNCTION: fn_12471
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,HotkeyInfo> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,HotkeyInfo>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,HotkeyInfo>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,HotkeyInfo>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// INLINED
template <>
template <>
inline std::pair<int const, HotkeyInfo>::pair(std::tuple<int const&>& _Val1, std::tuple<>&, std::index_sequence<0>, std::index_sequence<>)
  : first(std::get<0>(_Val1)), second(0, 0) {}

template <>
template <>
// OFFSET: 0x0090DEA0
// FUNCTION: fn_12455
std::pair<int const, HotkeyInfo>::pair(std::piecewise_construct_t, std::tuple<int const&> _Val1, std::tuple<> _Val2)
  : pair(_Val1, _Val2, std::index_sequence_for<int const&>{}, std::index_sequence_for<>{}) {}

template <>
// OFFSET: 0x00914C40
// FUNCTION: fn_12547
inline auto std::map<int, HotkeyInfo, std::less<int>, std::allocator<std::pair<int const, HotkeyInfo>>>::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}
