#pragma once

#include <vector>

class RuneData;

template <>
// OFFSET: 0x00765680
// FUNCTION: fn_08102
constexpr std::vector<RuneData*>::~vector() noexcept {
  this->_Tidy();
}

#include "Contents/RuneSystem/RuneSystem.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Session/Session.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "Script/LuaFileOperations.h"
#include "Script/LuaScript.h"
#include "Script/NLuaState.h"
#include "Utility/Text/FormatString.h"
extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}
#include <algorithm>
#include <format>
#include <new>
#include <string>
#include <windows.h>

#include <vector>

template <>
// OFFSET: 0x007690F0
// FUNCTION: fn_08166
constexpr auto std::vector<int,std::allocator<int> >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer {
  return std::_Uninitialized_fill_n(_Dest, _Count, _Val, _Getal());
}

template __declspec(noinline) std::string std::operator+(std::string&&, const char* const);

template <>
// OFFSET: 0x00768AC0
// FUNCTION: fn_08163
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::pair<int,int>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::pair<int,int>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x00768CD0
// FUNCTION: fn_08164
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int>>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int>>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x00768EE0
// FUNCTION: fn_08165
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x007655F0
// FUNCTION: fn_08101
template <>
constexpr std::vector<CTagData *, std::allocator<CTagData *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00765090
// FUNCTION: fn_08100
inline std::map<int, DecomTypes>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x007641D0
// FUNCTION: fn_08089
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> > > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> > > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x00764080
// FUNCTION: fn_08086
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> > >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::vector<Decom_ItemInfo,std::allocator<Decom_ItemInfo> > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00764180
// FUNCTION: fn_08088
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > >,std::less<int>,std::allocator<std::pair<int const ,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > > > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > >,std::less<int>,std::allocator<std::pair<int const ,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > > > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x00763FF0
// FUNCTION: fn_08085
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > > >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
