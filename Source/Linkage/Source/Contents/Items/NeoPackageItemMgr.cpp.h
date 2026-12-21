#pragma once

#include <map>

#include "Contents/Items/NeoPackageItemMgr.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Script/LuaInstance.h"
#include <cstdlib>
#include <windows.h>

#include <memory>

template <>
// OFFSET: 0x006D1800
// FUNCTION: fn_49421
std::map<int, std::map<int, NEO_PACKAGEITEM::PackageGroup>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x006D2930
// FUNCTION: fn_06529
constexpr __declspec(allocator) std::_List_node<NEO_PACKAGEITEM::PackageEntry,void *> * std::allocator<std::_List_node<NEO_PACKAGEITEM::PackageEntry,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<NEO_PACKAGEITEM::PackageEntry,void *> *>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x006D2510
// FUNCTION: fn_06527
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::map<int,NEO_PACKAGEITEM::PackageGroup,std::less<int>,std::allocator<std::pair<const int,NEO_PACKAGEITEM::PackageGroup>>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::map<int,NEO_PACKAGEITEM::PackageGroup,std::less<int>,std::allocator<std::pair<const int,NEO_PACKAGEITEM::PackageGroup>>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006D2720
// FUNCTION: fn_06528
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,NEO_PACKAGEITEM::PackageGroup>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,NEO_PACKAGEITEM::PackageGroup>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x006D15B0
// FUNCTION: fn_06517
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::map<int,NEO_PACKAGEITEM::PackageGroup,std::less<int>,std::allocator<std::pair<int const ,NEO_PACKAGEITEM::PackageGroup> > >,std::less<int>,std::allocator<std::pair<int const ,std::map<int,NEO_PACKAGEITEM::PackageGroup,std::less<int>,std::allocator<std::pair<int const ,NEO_PACKAGEITEM::PackageGroup> > > > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::map<int,NEO_PACKAGEITEM::PackageGroup,std::less<int>,std::allocator<std::pair<int const ,NEO_PACKAGEITEM::PackageGroup> > >,std::less<int>,std::allocator<std::pair<int const ,std::map<int,NEO_PACKAGEITEM::PackageGroup,std::less<int>,std::allocator<std::pair<int const ,NEO_PACKAGEITEM::PackageGroup> > > > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x006D13E0
// FUNCTION: fn_06514
template <>
template <>
constexpr std::pair<int const, NEO_PACKAGEITEM::PackageGroup>::pair(
  std::piecewise_construct_t, std::tuple<int const&> _Val1, std::tuple<NEO_PACKAGEITEM::PackageGroup&&> _Val2
)
    : pair(_Val1, _Val2, std::index_sequence_for<int const &>{}, std::index_sequence_for<NEO_PACKAGEITEM::PackageGroup &&>{}) {}
