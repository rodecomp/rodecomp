#pragma once
#include <string>
template <>
constexpr int
std::_Traits_compare<std::char_traits<char>>(const char* const _Left, const size_t _Left_size, const char* const _Right, const size_t _Right_size) noexcept;
#include <string>
template <>
constexpr bool
std::_Traits_equal<std::char_traits<char>>(const char* const _Left, const size_t _Left_size, const char* const _Right, const size_t _Right_size) noexcept;
#include <string>
template <>
inline char* std::_UIntegral_to_buff<char,unsigned int>(char* _RNext, unsigned int _UVal);
#include <string>
template <>
constexpr std::basic_string_view<char, std::char_traits<char>>::const_pointer std::basic_string_view<char, std::char_traits<char>>::data() const noexcept;
#include <string>
template <>
constexpr std::basic_string_view<char,std::char_traits<char> >::size_type std::basic_string_view<char,std::char_traits<char> >::length() const noexcept;
#include <string>
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string(const basic_string& _Right);
#include <string>
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string(const char* const _Ptr);
#include <string>
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::append(const size_type _Count, const char _Ch);
#include <string>
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::append(const char* const _Ptr, const size_type _Count);
#include <string>
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::assign(const char* const _Ptr, const size_type _Count);
#include <string>
template <>
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::clear() noexcept;
#include <string>
template <>
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::push_back(const char _Ch);
#include <string>
template <>
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::reserve(const size_type _Newcap);
#include <string>
template <>
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::resize(const size_type _Newsize, const char _Ch);
#include <string>
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> > std::basic_string<char,std::char_traits<char>,std::allocator<char> >::substr(const size_type _Off, const size_type _Count) const;

#include <xlocale>
template <>
inline const std::codecvt<char,char,_Mbstatet>& __cdecl std::use_facet<std::codecvt<char,char,_Mbstatet>>(const std::locale& _Loc);

#include <map>
#include <string>
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::_Emplace<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>>(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>&& _Val) -> std::pair<_Nodeptr, bool>;
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Emplace<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >&& _Val) -> std::pair<_Nodeptr, bool>;

#include <vector>
template <>
constexpr std::vector<unsigned char,std::allocator<unsigned char> >::~vector() noexcept;

#include "Resource/Json/JsonCppLoader.h"
#include "Contents/Effects/EffectResourceSwitcher.h"

#include <memory>
#include <vector>

template <>
// OFFSET: 0x004F9500
// FUNCTION: fn_00580
constexpr void std::vector<char,std::allocator<char> >::_Tidy() noexcept {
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
// OFFSET: 0x004F9590
// FUNCTION: fn_00581
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::_Tidy() noexcept {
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
// OFFSET: 0x004F9740
// FUNCTION: fn_00584
constexpr void std::vector<jsoncons::basic_json<char,jsoncons::sorted_policy,std::allocator<char> >,std::allocator<jsoncons::basic_json<char,jsoncons::sorted_policy,std::allocator<char> > > >::_Tidy() noexcept {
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
// OFFSET: 0x004FA050
// FUNCTION: fn_00620
constexpr __declspec(allocator) char * std::allocator<char>::allocate(const size_t _Count) {
  return static_cast<char *>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0051DF70
// FUNCTION: fn_01056
constexpr __declspec(allocator) int * std::allocator<int>::allocate(const size_t _Count) {
  return static_cast<int *>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template __declspec(noinline) jsoncons::json& jsoncons::json::at(const jsoncons::json::string_view_type&);
template jsoncons::range<jsoncons::json::object_iterator, jsoncons::json::const_object_iterator> jsoncons::json::object_range();


template <>
// OFFSET: 0x0051C1E0
// FUNCTION: fn_01028
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,ReputeGroupRecord>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,ReputeGroupRecord>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0051C3F0
// FUNCTION: fn_01029
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,ReputeInfoRecord>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,ReputeInfoRecord>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0051C600
// FUNCTION: fn_01030
inline std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0051C810
// FUNCTION: fn_01031
inline std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>> const,int>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>> const,int>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0051D050
// FUNCTION: fn_01035
inline std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>> const,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>> const,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x004F0EC0
// FUNCTION: fn_00375
template <>
constexpr std::vector<char, std::allocator<char>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x004E5230
// FUNCTION: fn_00246
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, const std::_Value_init_tag& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}

#include "Resource/Json/JsonCppLoader.h"
#include <jsoncons_ext/bson/bson.hpp>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>

template <>
template <>
// OFFSET: 0x00511980
// FUNCTION: fn_00915
constexpr auto std::vector<unsigned char,std::allocator<unsigned char> >::_Emplace_reallocate<unsigned char>(const pointer _Whereptr, unsigned char&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<unsigned char>(_Val0));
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

#include "Resource/Json/JsonCppLoader.h"
#include <jsoncons_ext/bson/bson.hpp>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
template __declspec(noinline) void std::vector<char>::_Buy_raw(size_type);

template <>
// OFFSET: 0x00517DE0
// FUNCTION: fn_00976
constexpr std::vector<int,std::allocator<int> >::vector(const vector& _Right)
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

template <>
// OFFSET: 0x004F0ED0
// FUNCTION: fn_00376
constexpr std::vector<unsigned char,std::allocator<unsigned char> >::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x005106D0
// FUNCTION: fn_00904
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::_Emplace<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>>(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    return {_Loc._Bound, false};
  }

  _Check_grow_by_1();
  _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>>(_Val))._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
}

template <>
template <>
// OFFSET: 0x00510D40
// FUNCTION: fn_00908
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Emplace<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    return {_Loc._Bound, false};
  }

  _Check_grow_by_1();
  _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>(_Val))._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
}

// OFFSET: 0x00517AA0
// FUNCTION: fn_00972
template <>
template <>
constexpr std::pair<int const, ReputeInfoRecord>::pair(
  std::pair<int, ReputeInfoRecord>&& _Right
) noexcept(std::is_nothrow_constructible_v<int const, int> && std::is_nothrow_constructible_v<ReputeInfoRecord, ReputeInfoRecord>)
    : first(std::forward<int>(_Right.first)), second(std::forward<ReputeInfoRecord>(_Right.second)) {}

template <>
// OFFSET: 0x004EE250
// FUNCTION: fn_00325
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string(const basic_string& _Right)
  : _Mypair(std::_One_then_variadic_args_t{}, _Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _Mypair._Myval2);
  _Construct_lv_contents(_Right);
  _Proxy._Release();
}

template <>
// OFFSET: 0x004EE2E0
// FUNCTION: fn_00326
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string(const char* const _Ptr) : _Mypair(std::_Zero_then_variadic_args_t{}) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _Mypair._Myval2);
  _Tidy_init();
  assign(_Ptr);
  _Proxy._Release();
}

template <>
// OFFSET: 0x004FA430
// FUNCTION: fn_00631
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::append(const size_type _Count, const char _Ch) {
  const size_type _Old_size = _Mypair._Myval2._Mysize;
  if (_Count <= _Mypair._Myval2._Myres - _Old_size) {
    _Mypair._Myval2._Mysize = _Old_size + _Count;
    char* const _Old_ptr = _Mypair._Myval2._Myptr();
    std::char_traits<char>::assign(_Old_ptr + _Old_size, _Count, _Ch);
    std::char_traits<char>::assign(_Old_ptr[_Old_size + _Count], char());
    return *this;
  }

  return _Reallocate_grow_by(
    _Count,
    [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size, const size_type _Count,
      const char _Ch) {
      std::char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size);
      std::char_traits<char>::assign(_New_ptr + _Old_size, _Count, _Ch);
      std::char_traits<char>::assign(_New_ptr[_Old_size + _Count], char());
    },
    _Count, _Ch);
}

template <>
// OFFSET: 0x004FA5C0
// FUNCTION: fn_00633
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::append(const char* const _Ptr, const size_type _Count) {
  const size_type _Old_size = _Mypair._Myval2._Mysize;
  if (_Count <= _Mypair._Myval2._Myres - _Old_size) {
    _Mypair._Myval2._Mysize = _Old_size + _Count;
    char* const _Old_ptr = _Mypair._Myval2._Myptr();
    std::char_traits<char>::move(_Old_ptr + _Old_size, _Ptr, _Count);
    std::char_traits<char>::assign(_Old_ptr[_Old_size + _Count], char());
    return *this;
  }

  return _Reallocate_grow_by(
    _Count,
    [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size, const char* const _Ptr,
      const size_type _Count) {
      std::char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size);
      std::char_traits<char>::copy(_New_ptr + _Old_size, _Ptr, _Count);
      std::char_traits<char>::assign(_New_ptr[_Old_size + _Count], char());
    },
    _Ptr, _Count);
}

template <>
// OFFSET: 0x004FA8F0
// FUNCTION: fn_00637
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::assign(const char* const _Ptr, const size_type _Count) {
  if (_Count <= _Mypair._Myval2._Myres) {
    char* const _Old_ptr = _Mypair._Myval2._Myptr();
    _Mypair._Myval2._Mysize = _Count;
    std::char_traits<char>::move(_Old_ptr, _Ptr, _Count);
    std::char_traits<char>::assign(_Old_ptr[_Count], char());
    return *this;
  }

  return _Reallocate_for(
    _Count,
    [](char* const _New_ptr, const size_type _Count, const char* const _Ptr) {
      std::char_traits<char>::copy(_New_ptr, _Ptr, _Count);
      std::char_traits<char>::assign(_New_ptr[_Count], char());
    },
    _Ptr);
}

template <>
// OFFSET: 0x004FB1C0
// FUNCTION: fn_00644
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::clear() noexcept {
  _Eos(0);
}

template <>
// OFFSET: 0x00502BE0
// FUNCTION: fn_00745
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::push_back(const char _Ch) {
  const size_type _Old_size = _Mypair._Myval2._Mysize;
  if (_Old_size < _Mypair._Myval2._Myres) {
    _Mypair._Myval2._Mysize = _Old_size + 1;
    char* const _Ptr = _Mypair._Myval2._Myptr();
    std::char_traits<char>::assign(_Ptr[_Old_size], _Ch);
    std::char_traits<char>::assign(_Ptr[_Old_size + 1], char());
    return;
  }

  _Reallocate_grow_by(
    1,
    [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size, const char _Ch) {
      std::char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size);
      std::char_traits<char>::assign(_New_ptr[_Old_size], _Ch);
      std::char_traits<char>::assign(_New_ptr[_Old_size + 1], char());
    },
    _Ch);
}

template <>
// OFFSET: 0x005049A0
// FUNCTION: fn_00758
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::reserve(const size_type _Newcap) {
  if (_Mypair._Myval2._Myres >= _Newcap) {
    return;
  }

  const size_type _Old_size = _Mypair._Myval2._Mysize;
  _Reallocate_grow_by(
    _Newcap - _Old_size, [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size) {
      std::char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size + 1);
    });

  _Mypair._Myval2._Mysize = _Old_size;
}

template <>
// OFFSET: 0x00504AE0
// FUNCTION: fn_00760
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::resize(const size_type _Newsize, const char _Ch) {
  const size_type _Old_size = size();
  if (_Newsize <= _Old_size) {
    _Eos(_Newsize);
  } else {
    append(_Newsize - _Old_size, _Ch);
  }
}

template <>
// OFFSET: 0x00505300
// FUNCTION: fn_00768
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> > std::basic_string<char,std::char_traits<char>,std::allocator<char> >::substr(const size_type _Off, const size_type _Count) const {
  return basic_string(*this, _Off, _Count, get_allocator());
}

template <>
// OFFSET: 0x004E5B50
// FUNCTION: fn_00253
constexpr int std::_Traits_compare<std::char_traits<char> >(const char* const _Left, const size_t _Left_size,
  const char* const _Right, const size_t _Right_size) noexcept {
  const int _Ans = std::char_traits<char>::compare(_Left, _Right, (std::min)(_Left_size, _Right_size));
  if (_Ans != 0) {
    return _Ans;
  }

  if (_Left_size < _Right_size) {
    return -1;
  }

  if (_Left_size > _Right_size) {
    return 1;
  }

  return 0;
}

template <>
// OFFSET: 0x004E5BE0
// FUNCTION: fn_00254
constexpr bool std::_Traits_equal<std::char_traits<char> >(const char* const _Left, const size_t _Left_size,
  const char* const _Right, const size_t _Right_size) noexcept {
  return _Left_size == _Right_size && std::char_traits<char>::compare(_Left, _Right, _Left_size) == 0;
}

template <>
// OFFSET: 0x004E5C50
// FUNCTION: fn_00255
inline char* std::_UIntegral_to_buff<char,unsigned int>(char* _RNext, unsigned int _UVal) {
  auto _UVal_trunc = static_cast<unsigned long>(_UVal);
  do {
    *--_RNext = static_cast<char>('0' + _UVal_trunc % 10);
    _UVal_trunc /= 10;
  } while (_UVal_trunc != 0);
  return _RNext;
}

template <>
// OFFSET: 0x004FB4B0
// FUNCTION: fn_00655
constexpr std::basic_string_view<char,std::char_traits<char> >::const_pointer std::basic_string_view<char,std::char_traits<char> >::data() const noexcept {
  return _Mydata;
}

template <>
// OFFSET: 0x004FDC10
// FUNCTION: fn_00702
constexpr std::basic_string_view<char,std::char_traits<char> >::size_type std::basic_string_view<char,std::char_traits<char> >::length() const noexcept {
  return _Mysize;
}

template <>
template <>
// OFFSET: 0x00510ED0
// FUNCTION: fn_00909
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::vector<int,std::allocator<int> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<int,std::allocator<int> > > >,0> >::_Emplace<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<int,std::allocator<int> > >>(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<int,std::allocator<int> > >&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::vector<int,std::allocator<int> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<int,std::allocator<int> > > >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    return {_Loc._Bound, false};
  }

  _Check_grow_by_1();
  _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<int,std::allocator<int> > >>(_Val))._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
}

template <>
template <>
// OFFSET: 0x00511410
// FUNCTION: fn_00912
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,bool> >,0> >::_Emplace<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,bool>>(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,bool>&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,bool> >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    return {_Loc._Bound, false};
  }

  _Check_grow_by_1();
  _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,bool>>(_Val))._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
}

template <>
// OFFSET: 0x004ECB80
// FUNCTION: fn_00311
inline const std::codecvt<char,char,_Mbstatet>& __cdecl std::use_facet<std::codecvt<char,char,_Mbstatet>>(const std::locale& _Loc) {
    _BEGIN_LOCK(_LOCK_LOCALE)
    const std::locale::facet* _Psave = std::_Facetptr<std::codecvt<char,char,_Mbstatet>>::_Psave;

    const size_t _Id         = std::codecvt<char,char,_Mbstatet>::id;
    const std::locale::facet* _Pf = _Loc._Getfacet(_Id);
    if (!_Pf) {
        if (_Psave) {
            _Pf = _Psave;
        } else if (std::codecvt<char,char,_Mbstatet>::_Getcat(&_Psave, &_Loc) == static_cast<size_t>(-1)) {
            std::_Throw_bad_cast();
        } else {
            auto _Pfmod = const_cast<std::locale::facet*>(_Psave);
            std::unique_ptr<std::_Facet_base> _Psave_guard(static_cast<std::_Facet_base*>(_Pfmod));
            std::_Facet_Register(_Pfmod);
            _Pfmod->_Incref();
            std::_Facetptr<std::codecvt<char,char,_Mbstatet>>::_Psave = _Psave;
            _Pf                       = _Psave;

            (void) _Psave_guard.release();
        }
    }

    return static_cast<const std::codecvt<char,char,_Mbstatet>&>(*_Pf);
    _END_LOCK()
}


template <>
// OFFSET: 0x0051DAB0
// FUNCTION: fn_01041
constexpr void std::vector<int>::_Tidy() noexcept {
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
// OFFSET: 0x0051A550
// FUNCTION: fn_00988
constexpr std::vector<int>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00510870
// FUNCTION: fn_00905
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,EZ2STREffectRecord> >,0> >::_Emplace<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord>>(std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord>&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,EZ2STREffectRecord> >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    return {_Loc._Bound, false};
  }

  _Check_grow_by_1();
  _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord>>(_Val))._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
}

#include <jsoncons/detail/string_wrapper.hpp>
#include <memory>
#include <vector>

template <>
// OFFSET: 0x004F0DC0
// FUNCTION: fn_52506
jsoncons::detail::string_wrapper<char, std::allocator<char>>::~string_wrapper() noexcept {
  if (ptr_ != nullptr) {
    destroy(ptr_);
  }
}

template <>
// OFFSET: 0x004F0E30
// FUNCTION: fn_52517
jsoncons::detail::tagged_string_wrapper<unsigned char, std::allocator<char>>::~tagged_string_wrapper() noexcept {
  if (ptr_ != nullptr) {
    destroy(ptr_);
  }
}

template <>
// OFFSET: 0x004F1350
// FUNCTION: fn_52507
constexpr std::vector<bool, std::allocator<bool>>::~vector() noexcept {
}

#include <jsoncons/json.hpp>
#include <map>

// OFFSET: 0x004F0A50
// FUNCTION: fn_52799
template jsoncons::key_value<std::string, jsoncons::json>::~key_value();

// OFFSET: 0x00519FF0
// FUNCTION: fn_52585
template std::map<std::string, std::vector<int>>::~map();

// OFFSET: 0x00518F90
// FUNCTION: fn_47696
template std::map<std::string, int>::_Mybase::~_Tree() noexcept;

// OFFSET: 0x00519F30
// FUNCTION: fn_47697
template std::map<std::string, int>::~map() noexcept;

// OFFSET: 0x00518BB0
// FUNCTION: fn_47699
template std::_Alloc_construct_ptr<std::allocator<std::_Tree_node<std::pair<const std::string, int>, void*>>>::~_Alloc_construct_ptr();

// OFFSET: 0x00519440
// FUNCTION: fn_47701
template std::_Tree_temp_node<std::allocator<std::_Tree_node<std::pair<const std::string, int>, void*>>>::~_Tree_temp_node();

