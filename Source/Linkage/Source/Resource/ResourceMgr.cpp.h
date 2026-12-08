#pragma once

#include <map>
#include <vector>
#include "Resource/ResourceMgr.h"

template <>
// OFFSET: 0x00AEDFB0
// FUNCTION: fn_18168
constexpr std::vector<std::map<const ResourceName*, CRes*, ResourceNameLess>>::~vector() noexcept {
  this->_Tidy();
}

#include "Resource/ResourceMgr.h"
#include <map>
#include <utility>

template __forceinline std::pair<std::map<const ResourceName*, CRes*, ResourceNameLess>::iterator, bool> std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::insert<0, 0>(std::pair<const ResourceName* const, CRes*>&&);
template __forceinline std::pair<std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Nodeptr, bool> std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Emplace<std::pair<const ResourceName* const, CRes*>>(std::pair<const ResourceName* const, CRes*>&&);
template __forceinline std::_Tree_temp_node<std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Alnode>::_Tree_temp_node(std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Alnode&, std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Nodeptr, std::pair<const ResourceName* const, CRes*>&&);

template <>
// OFFSET: 0x005B77A0
// FUNCTION: fn_03414
constexpr void std::vector<char const *,std::allocator<char const *>>::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();

  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));

    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
template <>
// OFFSET: 0x00AED510
// FUNCTION: fn_18158
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<ResourceName const * const,CRes *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<ResourceName const * const,CRes *>,void *>>>(std::allocator<std::_Tree_node<std::pair<ResourceName const * const,CRes *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<ResourceName const * const,CRes *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00AEDC90
// FUNCTION: fn_18166
template <>
std::_Tree<std::_Tmap_traits<char const *, int, ResourceExtensionLess, std::allocator<std::pair<char const * const, int>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x00AEDF20
// FUNCTION: fn_18167
template <>
constexpr std::vector<CRes *, std::allocator<CRes *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00AF0F80
// FUNCTION: fn_18199
std::_Tree_val<std::_Tree_simple_types<std::pair<ResourceName const * const,CRes *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<ResourceName const * const,CRes *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x00AF1190
// FUNCTION: fn_18200
std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,int>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,int>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
