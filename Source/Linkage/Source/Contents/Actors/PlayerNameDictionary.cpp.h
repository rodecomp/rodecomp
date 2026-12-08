#pragma once

#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <windows.h>
#include <timeapi.h>
#include <map>

template __declspec(noinline) void std::deque<std::uint32_t>::pop_front() noexcept;
template __declspec(noinline) std::map<std::uint32_t, CPlayerNameDictionary::Entry>::_Mybase::iterator
std::map<std::uint32_t, CPlayerNameDictionary::Entry>::_Mybase::find(const std::uint32_t&);

template <>
// OFFSET: 0x0060B820
// FUNCTION: fn_04268
std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int,CPlayerNameDictionary::Entry>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int,CPlayerNameDictionary::Entry>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0060BA30
// FUNCTION: fn_04269
inline void std::deque<CPlayerNameDictionary::Request,std::allocator<CPlayerNameDictionary::Request> >::_Tidy() noexcept {
  _Orphan_all();

  _Alpty _Almap(_Getal());
  while (!empty()) {
    pop_back();
  }

  for (size_type _Block = _Mapsize(); 0 < _Block;) {
    if (_Map()[--_Block]) {
      _Getal().deallocate(_Map()[_Block], _Block_size);
      std::_Destroy_in_place(_Map()[_Block]);
    }
  }

  if (_Map() != _Mapptr()) {
    _Almap.deallocate(_Map(), _Mapsize());
  }

  _Mapsize() = 0;
  _Map() = _Mapptr();
}

template <>
// OFFSET: 0x0060B670
// FUNCTION: fn_04267
inline void std::deque<CPlayerNameDictionary::Request,std::allocator<CPlayerNameDictionary::Request> >::_Growmap(size_type _Count) {
  _Alpty _Almap(_Getal());
  size_type _Newsize = 0 < _Mapsize() ? _Mapsize() : 1;
  while (_Newsize - _Mapsize() < _Count || _Newsize < _Minimum_map_size) {
    if (max_size() / _Block_size - _Newsize < _Newsize) {
      _Xlen();
    }

    _Newsize *= 2;
  }
  _Count = _Newsize - _Mapsize();

  size_type _Myboff = _Myoff() / _Block_size;
  _Mapptr _Newmap = _Almap.allocate(_Mapsize() + _Count);
  _Mapptr _Myptr = _Newmap + _Myboff;

  _Myptr = std::uninitialized_copy(_Map() + _Myboff, _Map() + _Mapsize(), _Myptr);
  if (_Myboff <= _Count) {
    _Myptr = std::uninitialized_copy(_Map(), _Map() + _Myboff, _Myptr);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count - _Myboff);
    std::_Uninitialized_value_construct_n_unchecked1(_Newmap, _Myboff);
  } else {
    std::uninitialized_copy(_Map(), _Map() + _Count, _Myptr);
    _Myptr = std::uninitialized_copy(_Map() + _Count, _Map() + _Myboff, _Newmap);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count);
  }

  std::_Destroy_range(_Map() + _Myboff, _Map() + _Mapsize());
  if (_Map() != _Mapptr()) {
    _Almap.deallocate(_Map(), _Mapsize());
  }

  _Map() = _Newmap;
  _Mapsize() += _Count;
}
