#pragma once
#include <map>
struct RobeAlpha;
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,RobeAlpha,std::less<int>,std::allocator<std::pair<int const ,RobeAlpha> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr>;

#include <vector>
#include <map>


extern template std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::pair<int,int> > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> *>,std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> * const) noexcept;
template <>
constexpr auto std::vector<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > >,std::allocator<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > > > >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer;

#include <cstddef>
#include <string>
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Session/Session.h"
#include "Contents/Achievement/AchievementMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Navigation/NavigationManager.h"
#include "File/CommonObject.h"
#include "File/File.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Script/LuaScript.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <timeapi.h>
#include <windows.h>
#include <map>
#include "Contents/Configuration/ServiceEnums.h"
#include <vector>

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) std::pair<std::string, std::vector<std::string>>::pair(std::string&, std::vector<std::string>&);
template __declspec(noinline) std::_Tree_find_result<std::map<int, RobeAlpha>::_Mybase::_Nodeptr> std::map<int, RobeAlpha>::_Mybase::_Find_lower_bound<int>(const int&) const;
template __declspec(noinline) std::_Tree_find_result<std::map<int, SessionRecord6144>::_Mybase::_Nodeptr> std::map<int, SessionRecord6144>::_Mybase::_Find_lower_bound<int>(const int&) const;
template std::vector<CNaviInfo*>::size_type std::vector<CNaviInfo*>::size() const noexcept;
extern template SessionRecord6178Entry* std::vector<SessionRecord6178Entry>::_Ucopy<SessionRecord6178Entry*>(SessionRecord6178Entry*, SessionRecord6178Entry*, SessionRecord6178Entry*);
template __declspec(noinline) SessionRecord6178Entry* std::allocator<SessionRecord6178Entry>::allocate(std::size_t);
extern template std::vector<AchievementReward>::~vector() noexcept;

template <>
// OFFSET: 0x00E02B70
// FUNCTION: fn_23666
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,RobeAlpha>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,RobeAlpha>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x00DBC670
// FUNCTION: fn_22706
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,SessionShop,std::less<int>,std::allocator<std::pair<int const ,SessionShop> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,SessionShop,std::less<int>,std::allocator<std::pair<int const ,SessionShop> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x00B87970
// FUNCTION: fn_19357
constexpr auto std::vector<CNaviInfo *,std::allocator<CNaviInfo *> >::_Emplace_reallocate<CNaviInfo * const &>(const pointer _Whereptr, CNaviInfo * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<CNaviInfo * const &>(_Val));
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
// OFFSET: 0x00DC05D0
// FUNCTION: fn_22734
constexpr void std::vector<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > >,std::allocator<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > > > >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

template <>
// OFFSET: 0x00E03380
// FUNCTION: fn_23671
constexpr void std::vector<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > >,std::allocator<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > > > >::_Tidy() noexcept {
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

#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Session/Session.h"
#include "Contents/Achievement/AchievementMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Navigation/NavigationManager.h"
#include "File/CommonObject.h"
#include "File/File.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Script/LuaScript.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <timeapi.h>
#include <windows.h>

template <>
// OFFSET: 0x00E03520
// FUNCTION: fn_23674
constexpr auto std::vector<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > >,std::allocator<std::map<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > > > > >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x00DC7110
// FUNCTION: fn_22787
inline auto std::map<int,SessionShop,std::less<int>,std::allocator<std::pair<int const ,SessionShop> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00E03880
// FUNCTION: fn_23690
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,SessionShop>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,SessionShop>,void *>>::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<int const ,SessionShop>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x00E03940
// FUNCTION: fn_23692
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,RobeAlpha>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,RobeAlpha>,void *>>::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<int const ,RobeAlpha>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x00E03A00
// FUNCTION: fn_23694
constexpr __declspec(allocator) std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *>* std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *>>::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
template <>
// OFFSET: 0x00DBC6C0
// FUNCTION: fn_22707
inline auto std::_Tree<std::_Tmap_traits<int,RobeAlpha,std::less<int>,std::allocator<std::pair<int const ,RobeAlpha> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,RobeAlpha,std::less<int>,std::allocator<std::pair<int const ,RobeAlpha> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
