#pragma once

#include "UI/GameSettings/UIHotkeyGuideWnd.h"
#include <map>

#include <cstddef>
#include <string>

template <>
// OFFSET: 0x00966AB0
// FUNCTION: fn_13162
inline HotkeyGuideLabel & std::map<int,HotkeyGuideLabel,std::less<int>,std::allocator<std::pair<int const ,HotkeyGuideLabel> > >::operator[](int && _Keyval) {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);

template <>
// OFFSET: 0x0096C2E0
// FUNCTION: fn_13168
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,HotkeyGuideLabel>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,HotkeyGuideLabel>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

#include <vector>
#include "Script/LuaScript.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "UI/Window/UIWindowMgr.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>

template <>
// OFFSET: 0x00966880
// FUNCTION: fn_13159
constexpr std::vector<HotkeyGuideEntry>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00966380
// FUNCTION: fn_13153
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,HotkeyGuideLabel,std::less<int>,std::allocator<std::pair<int const ,HotkeyGuideLabel> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,HotkeyGuideLabel,std::less<int>,std::allocator<std::pair<int const ,HotkeyGuideLabel> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x009662F0
// FUNCTION: fn_13152
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,HotkeyGuideLabel> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,HotkeyGuideLabel>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,HotkeyGuideLabel>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,HotkeyGuideLabel>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x0096C890
// FUNCTION: fn_13176
constexpr void std::vector<HotkeyGuideEntry,std::allocator<HotkeyGuideEntry> >::push_back(value_type&& _Val) {
  emplace_back(std::move(_Val));
}

// OFFSET: 0x00966050
// FUNCTION: fn_13150
template <>
template <>
constexpr std::pair<int const ,HotkeyGuideLabel>::pair(std::piecewise_construct_t, std::tuple<int const &> _Val1, std::tuple<> _Val2)
    : pair(_Val1, _Val2, std::index_sequence_for<int const &>{}, std::index_sequence_for<>{}) {}
