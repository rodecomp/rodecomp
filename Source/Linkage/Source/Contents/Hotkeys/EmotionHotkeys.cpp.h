#pragma once
#include <string>
#include <vector>
template <>
constexpr std::string* std::vector<std::string>::_Ufill(std::string* _Dest, const size_type _Count, std::_Value_init_tag);

#include <cstddef>
#include <string>
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "File/File.h"
#include "File/ShortcutFilename.h"
#include "Network/TextEncoding.h"
#include "Script/LuaInstance.h"
#include "Resource/MSGSTRINGID.h"
#include <direct.h>
#include <format>
#include <json/value.h>
#include <io.h>
#include <vector>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template <>
template <>
// OFFSET: 0x005BB050
// FUNCTION: fn_03453
constexpr void std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
template <>
// OFFSET: 0x00E27E90
// FUNCTION: fn_23946
constexpr decltype(auto) std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::emplace_back<char const *>(char const *&& _Val0) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;
  if (_Mylast != _My_data._Myend) {
    return _Emplace_back_with_unused_capacity(std::forward<char const *>(_Val0));
  }

  std::basic_string<char,std::char_traits<char>,std::allocator<char> >& _Result = *_Emplace_reallocate(_Mylast, std::forward<char const *>(_Val0));
  return _Result;
}

template <>
// OFFSET: 0x005BD9C0
// FUNCTION: fn_03476
constexpr std::string* std::vector<std::string>::_Ufill(std::string* _Dest, const size_type _Count, std::_Value_init_tag) {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

#include "Contents/Hotkeys/UserHotkeyMgr.h"
#include "Contents/Hotkeys/UserHotkeyScript.h"

#include <list>

template std::list<CUserHotkeyMgr::Hotkey>::~list() noexcept;
