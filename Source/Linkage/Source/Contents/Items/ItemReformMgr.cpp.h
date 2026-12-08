#pragma once

#include <cstdint>
#include <map>

template <>
// OFFSET: 0x005F94B0
// FUNCTION: fn_04076
std::map<int, std::uint64_t>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

#include <string>
#include "Contents/Items/ItemReformMgr.h"
#include <map>
#include "Client/Application/ErrorDialog.h"
#include "Contents/Items/ItemDBToIDMgr.h"
#include "Utility/Text/FormatString.h"
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <new>
#include <utility>
#include <vector>

extern template std::string& std::string::insert(std::string::size_type, const char*, std::string::size_type);

template <>
// OFFSET: 0x005FB650
// FUNCTION: fn_04088
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::vector<unsigned __int64,std::allocator<unsigned __int64>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::vector<unsigned __int64,std::allocator<unsigned __int64>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005FB860
// FUNCTION: fn_04089
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,unsigned __int64>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,unsigned __int64>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005FBA70
// FUNCTION: fn_04090
std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned __int64,ItemReformInfo>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned __int64,ItemReformInfo>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
template <>
// OFFSET: 0x005F8D20
// FUNCTION: fn_04066
constexpr auto std::vector<unsigned __int64,std::allocator<unsigned __int64> >::_Emplace_reallocate<unsigned __int64 const &>(const pointer _Whereptr, unsigned __int64 const & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);

  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);

  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<unsigned __int64 const &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}
