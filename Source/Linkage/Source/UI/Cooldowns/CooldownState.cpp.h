#pragma once

#include "UI/Cooldowns/CooldownState.h"
#include "Client/Replay/Replay.h"
#include "UI/Cooldowns/CooldownClock.h"
#include <cmath>
#include <cstring>
#include <windows.h>
#include <timeapi.h>

template __declspec(noinline) std::_Tree<std::_Tmap_traits<unsigned, CooldownEdge, std::less<unsigned>, std::allocator<std::pair<const unsigned, CooldownEdge>>, false>>::~_Tree() noexcept;

template <>
// OFFSET: 0x00CA57B0
// FUNCTION: fn_20950
std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,CooldownEdge>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,CooldownEdge>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x0090E510
// FUNCTION: fn_12460
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<unsigned int,CooldownEdge,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,CooldownEdge> >,0> >::_Copy_nodes<std::_Tree<std::_Tmap_traits<unsigned int,CooldownEdge,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,CooldownEdge> >,0> >::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, std::_Tree<std::_Tmap_traits<unsigned int,CooldownEdge,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,CooldownEdge> >,0> >::_Copy_tag _Movefl) -> _Nodeptr {
  const auto _Scary = _Get_scary();
  _Nodeptr _Newroot = _Scary->_Myhead;

  if (!_Rootnode->_Isnil) {
    std::bool_constant<std::is_same_v<key_type, value_type>> _Is_set;
    _Nodeptr _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, _Is_set);
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil) {
      _Newroot = _Pnode;
    }

    _TRY_BEGIN
    _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
    _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    _CATCH_ALL
    _Scary->_Erase_tree_and_orphan(_Getal(), _Newroot);
    _RERAISE;
    _CATCH_END
  }

  return _Newroot;
}

// OFFSET: 0x0090F520
// FUNCTION: fn_12474
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CooldownEdge> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned int const ,CooldownEdge>,void *> >>(std::allocator<std::_Tree_node<std::pair<unsigned int const ,CooldownEdge>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned int const ,CooldownEdge>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
#include <map>

// OFFSET: 0x00CA59C0
// FUNCTION: fn_20951
template void std::map<unsigned, CooldownEdge>::_Mybase::clear() noexcept;
