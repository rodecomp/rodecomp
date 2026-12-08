#pragma once

#include "Network/Packets/PacketLengths.h"
#include <map>
#include <memory>

using PacketLengthNodeAllocator = std::allocator<std::_Tree_node<std::pair<const int, PacketLengthValue>, void*>>;

template __forceinline std::map<int, PacketLengthValue>::~map() noexcept;
template __forceinline std::_Tree<std::_Tmap_traits<int, PacketLengthValue, std::less<int>, std::allocator<std::pair<const int, PacketLengthValue>>, false>>::~_Tree() noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, PacketLengthValue>>>::_Erase_head<PacketLengthNodeAllocator>(PacketLengthNodeAllocator&) noexcept;
template void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, PacketLengthValue>>>::_Erase_tree<PacketLengthNodeAllocator>(PacketLengthNodeAllocator&, std::_Tree_node<std::pair<const int, PacketLengthValue>, void*>*) noexcept;

template <>
// OFFSET: 0x00B09ED0
// FUNCTION: fn_18389
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PacketLengthValue>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PacketLengthValue>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
