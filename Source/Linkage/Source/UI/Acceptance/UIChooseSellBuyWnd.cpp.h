#pragma once

#include <map>

#include <vector>

#include <string>
#include <string>
#include "UI/Lists/UIListBoxID.h"

template <>
// OFFSET: 0x00872120
// FUNCTION: fn_11114
inline IdListLine & std::map<int,IdListLine,std::less<int>,std::allocator<std::pair<int const ,IdListLine> > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x0090BD30
// FUNCTION: fn_12426
constexpr void std::vector<std::pair<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Tidy() noexcept {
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
// OFFSET: 0x0090C490
// FUNCTION: fn_12446
constexpr void std::vector<int,std::allocator<int> >::push_back(const value_type& _Val) {
  emplace_back(_Val);
}

class UIBitmapButton;

#include "UI/Window/FrameTextCache.h"

template <> template <> std::_Hash_find_last_result<FrameTextCache::_Nodeptr>
FrameTextCache::_Mybase::_Find_last<FrameTextKey>(const FrameTextKey& key, const std::size_t hash) const;

template <>
// OFFSET: 0x0090B910
// FUNCTION: fn_12424
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,UIBitmapButton *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,UIBitmapButton *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x008CC080
// FUNCTION: fn_12001
inline std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > > > >& std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

// OFFSET: 0x008C5F50
// FUNCTION: fn_11905
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
