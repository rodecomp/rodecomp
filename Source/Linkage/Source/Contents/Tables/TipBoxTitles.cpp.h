#pragma once
#include <map>
struct TipBoxEntry;
template <>
inline TipBoxEntry& std::map<int, TipBoxEntry>::operator[](const int& _Keyval);

#include "Contents/Tables/TipBoxTitles.h"
#include "Client/Input/InputCharset.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/NLuaState.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <mbstring.h>
#include <new>
#include <windows.h>

#include <memory>
#include <vector>
#include "UI/Dialogs/TipBoxImageKind.h"

template <>
// OFFSET: 0x007AE440
// FUNCTION: fn_09137
constexpr void std::vector<TipBoxImage,std::allocator<TipBoxImage> >::_Tidy() noexcept {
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
// OFFSET: 0x007AE540
// FUNCTION: fn_09140
constexpr __declspec(allocator) TipBoxImage * std::allocator<TipBoxImage>::allocate(const size_t _Count) {
  return static_cast<TipBoxImage *>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template __declspec(noinline) std::string std::operator+(std::string&&, const char* const);

// OFFSET: 0x007ABD40
// FUNCTION: fn_09117
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,TipBoxEntry,std::less<int>,std::allocator<std::pair<int const ,TipBoxEntry> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,TipBoxEntry,std::less<int>,std::allocator<std::pair<int const ,TipBoxEntry> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x007ABC80
// FUNCTION: fn_09116
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,TipBoxEntry> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,TipBoxEntry>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,TipBoxEntry>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,TipBoxEntry>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x007AE190
// FUNCTION: fn_09135
constexpr void std::vector<TipBoxImage,std::allocator<TipBoxImage> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  if (_Newsize > max_size()) {
    _Xlength();
  }

  const size_type _Newcapacity = _Calculate_growth(_Newsize);

  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));

    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }

  _Buy_raw(_Newcapacity);
}


#include "Contents/Tables/TipBoxTitles.h"
#include "Client/Input/InputCharset.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/NLuaState.h"
#include "UI/Dialogs/TipBoxImageKind.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <mbstring.h>
#include <new>
#include <windows.h>

template <>
template <>
// OFFSET: 0x007AB860
// FUNCTION: fn_09113
constexpr void std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Assign_range<std::basic_string<char,std::char_traits<char>,std::allocator<char> > *>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > * _First, std::basic_string<char,std::char_traits<char>,std::allocator<char> > * _Last, std::forward_iterator_tag) {
  const auto _Newsize = _Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();

  if constexpr (std::conjunction_v<std::bool_constant<std::_Ptr_copy_cat<std::basic_string<char,std::char_traits<char>,std::allocator<char> > *, std::basic_string<char,std::char_traits<char>,std::allocator<char> >*>::_Trivially_copyable>,
                    std::_Uses_default_construct<_Alty, std::basic_string<char,std::char_traits<char>,std::allocator<char> >*, decltype(*_First)>,
                    std::_Uses_default_destroy<_Alty, std::basic_string<char,std::char_traits<char>,std::allocator<char> >*>>) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
    }

    _Mylast = std::_Refancy<pointer>(std::_Copy_memmove(_First, _Last, std::_Unfancy(_Myfirst)));
    return;
  }
  auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);

  if (_Newsize > _Oldsize) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
      _Oldsize = 0;
    }

    std::basic_string<char,std::char_traits<char>,std::allocator<char> > * const _Mid = std::next(_First, static_cast<difference_type>(_Oldsize));
    std::_Copy_unchecked(_First, _Mid, _Myfirst);
    _Mylast = _Ucopy(_Mid, _Last, _Mylast);
  } else {
    const pointer _Newlast = _Myfirst + _Newsize;
    std::_Copy_unchecked(_First, _Last, _Myfirst);
    _Destroy(_Newlast, _Mylast);
    _Mylast = _Newlast;
  }
}

template <>
// OFFSET: 0x007AC3F0
// FUNCTION: fn_09120
inline TipBoxEntry& std::map<int, TipBoxEntry>::operator[](const int& _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}
