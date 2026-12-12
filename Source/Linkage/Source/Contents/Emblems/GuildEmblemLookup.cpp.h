#pragma once

#include <cstddef>
#include <string>

#include "Contents/Guild/GuildMgr.h"
#include "Client/Replay/Replay.h"
#include "Contents/Emblems/GuildEmblemReqBundle.h"
#include "Resource/ResourceMgr.h"
#include <map>

extern template std::string::basic_string(const std::string&);
extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
using GuildTree = std::_Tree<std::_Tmap_traits<unsigned int, CGuild, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, CGuild>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const unsigned int, CGuild>, void*>*> GuildTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
template std::_Tree_find_result<std::_Tree_node<std::pair<const unsigned int, CGuild>, void*>*>
std::map<unsigned int, CGuild>::_Mybase::_Find_lower_bound<unsigned int>(const unsigned int&) const;
template <>
// OFFSET: 0x0065EFA0
// FUNCTION: fn_05182
std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int,CGuild>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int,CGuild>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
