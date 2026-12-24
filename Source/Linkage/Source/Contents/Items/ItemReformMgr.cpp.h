#pragma once

#include <cstdint>
#include <map>

template <>
// OFFSET: 0x005F94B0
// FUNCTION: fn_04076
inline std::map<int, std::uint64_t>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

struct ItemReformInfo;

template <>
// OFFSET: 0x005F9530
// FUNCTION: fn_49484
inline std::map<std::uint64_t, ItemReformInfo>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
#include <string>
#include "Contents/Items/ItemReformMgr.h"
#include <map>
#include "Client/Application/ErrorDialog.h"
#include "Contents/Items/ItemDBToIDMgr.h"
#include "Utility/Text/FormatString.h"
#include <new>
#include <utility>
#include <vector>

// OFFSET: 0x005F9870
// FUNCTION: fn_49383
template std::map<int, unsigned __int64>::~map() noexcept;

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
inline std::_Tree_val<std::_Tree_simple_types<std::pair<const int,unsigned __int64>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,unsigned __int64>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

template <>
template <>
// OFFSET: 0x005F9120
// FUNCTION: fn_04071
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<unsigned __int64,std::allocator<unsigned __int64> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<unsigned __int64,std::allocator<unsigned __int64> > > >,0> >::_Find_lower_bound<int>(int const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::vector<unsigned __int64,std::allocator<unsigned __int64> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<unsigned __int64,std::allocator<unsigned __int64> > > >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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

template <>
template <>
// OFFSET: 0x005F8F80
// FUNCTION: fn_04068
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,unsigned __int64> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,unsigned __int64>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,unsigned __int64>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,unsigned __int64>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x005F8EF0
// FUNCTION: fn_04067
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::vector<unsigned __int64,std::allocator<unsigned __int64> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::vector<unsigned __int64,std::allocator<unsigned __int64> > >,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,std::vector<unsigned __int64,std::allocator<unsigned __int64> > >,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::vector<unsigned __int64,std::allocator<unsigned __int64> > >,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x005F8FF0
// FUNCTION: fn_04069
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,ItemReformInfo> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,ItemReformInfo>,void *> >>(std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,ItemReformInfo>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,ItemReformInfo>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x005F9170
// FUNCTION: fn_04072
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<unsigned __int64,ItemReformInfo,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,ItemReformInfo> >,0> >::_Find_lower_bound<unsigned __int64>(const unsigned __int64& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<unsigned __int64,ItemReformInfo,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,ItemReformInfo> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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

template <>
template <>
// OFFSET: 0x005F8C10
// FUNCTION: fn_04065
inline auto std::_Tree<std::_Tmap_traits<int,unsigned __int64,std::less<int>,std::allocator<std::pair<int const ,unsigned __int64> >,0>>::_Copy_nodes<std::_Tree<std::_Tmap_traits<int,unsigned __int64,std::less<int>,std::allocator<std::pair<int const ,unsigned __int64> >,0>>::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, _Copy_tag _Movefl) -> _Nodeptr {
  const auto _Scary = _Get_scary();
  _Nodeptr _Newroot = _Scary->_Myhead;

  if (!_Rootnode->_Isnil) {
    std::bool_constant<std::is_same_v<key_type, value_type>> _Is_set;
    _Nodeptr _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, _Is_set);
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil) {
      _Newroot = _Pnode;
    }

    try {
      _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
      _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    } catch (...) {
      _Scary->_Erase_tree_and_orphan(_Getal(), _Newroot);
      throw;
    }
  }

  return _Newroot;
}
template __forceinline std::basic_string<char>::~basic_string();
