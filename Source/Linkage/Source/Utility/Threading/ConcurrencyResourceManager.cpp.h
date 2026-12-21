#pragma once

#include "Utility/Threading/ConcurrencyResourceManager.h"

#include <map>

using ResourceMap = std::map<unsigned int, Concurrency::details::Resource*>;
using ResourceMapNode = std::_Tree_node<ResourceMap::value_type, void*>;
using ResourceMapVal = std::_Tree_val<std::_Tree_simple_types<ResourceMap::value_type>>;

template <>
// OFFSET: 0x00E88130
// FUNCTION: fn_25446
__declspec(noinline) Concurrency::details::Resource*& ResourceMap::operator[](const unsigned int& _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}
template <>
// OFFSET: 0x00E91CE0
// FUNCTION: fn_25527
ResourceMapNode* ResourceMapVal::_Insert_node(const std::_Tree_id<ResourceMapNode*> _Loc, ResourceMapNode* const _Newnode) noexcept {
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
template <>
// OFFSET: 0x00E88210
// FUNCTION: fn_25447
__declspec(noinline) std::_Tree_unchecked_const_iterator<ResourceMapVal, std::_Iterator_base0>&
std::_Tree_unchecked_const_iterator<ResourceMapVal, std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    ResourceMapNode* _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = ResourceMapVal::_Min(_Ptr->_Right);
  }

  return *this;
}

template <>
// OFFSET: 0x00E87EE0
// FUNCTION: fn_49262
inline ResourceMap::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
