#pragma once

#include <map>

class UIWindow;
namespace TagTextViewer {
  struct Position;
}

template <>
// OFFSET: 0x0083E350
// FUNCTION: fn_10516
std::map<UIWindow*, TagTextViewer::Position>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

#include <string>
#include "UI/Text/UITagTextViewer.h"
#include <map>

#include <map>
#include "UI/Text/UITagTextViewer.h"
#include "UI/Window/UIEnums.h"
#include <algorithm>
#include "Contents/Map/MapSkyMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/CreateLineInfo.h"
#include <vector>

extern template std::string::basic_string(const char*);

template <>
// OFFSET: 0x0083FC00
// FUNCTION: fn_10534
std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,TagTextViewer::Position>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,TagTextViewer::Position>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0083E5C0
// FUNCTION: fn_10517
inline std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,TagTextViewer::Position> > > >& std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,TagTextViewer::Position> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

// OFFSET: 0x0083DF60
// FUNCTION: fn_10513
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,TagTextViewer::Position> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<UIWindow * const,TagTextViewer::Position>,void *> > >(std::allocator<std::_Tree_node<std::pair<UIWindow * const,TagTextViewer::Position>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<UIWindow * const,TagTextViewer::Position>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x005FEBB0
// FUNCTION: fn_04134
constexpr void std::vector<LineWindows,std::allocator<LineWindows> >::_Tidy() noexcept {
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


#include "UI/Text/UITagTextViewer.h"
#include "UI/Window/UIEnums.h"
#include <algorithm>
#include "Contents/Map/MapSkyMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/CreateLineInfo.h"

template <>
// OFFSET: 0x0083DFD0
// FUNCTION: fn_10514
constexpr std::vector<LineWindows,std::allocator<LineWindows> >::vector(const vector& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  auto& _My_data = _Mypair._Myval2;
  const auto& _Right_data = _Right._Mypair._Myval2;
  const pointer _Rightfirst = _Right_data._Myfirst;
  const pointer _Rightlast = _Right_data._Mylast;
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _My_data);
  if (_Rightfirst != _Rightlast) {
    _Buy_raw(static_cast<size_type>(_Rightlast - _Rightfirst));
    std::_Tidy_guard<vector> _Guard{this};
    _My_data._Mylast = _Ucopy(_Rightfirst, _Rightlast, _My_data._Myfirst);
    _Guard._Target = nullptr;
  }

  _Proxy._Release();
}
