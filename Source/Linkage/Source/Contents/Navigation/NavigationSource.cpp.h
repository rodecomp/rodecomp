#pragma once

#include <vector>

struct NaviLink;

template <>
// OFFSET: 0x00B88310
// FUNCTION: fn_19367
constexpr std::vector<NaviLink>::~vector() noexcept {
  this->_Tidy();
}

#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/FormatString.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>

template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) std::vector<char>::vector(const std::size_t, const char&, const std::allocator<char>&);
template __declspec(noinline) void std::_Destroy_range<std::allocator<NaviRouteLine>>(NaviRouteLine*, NaviRouteLine* const, std::allocator<NaviRouteLine>&) noexcept;
template __declspec(noinline) void std::_Destroy_range<std::allocator<NavigationTarget>>(NavigationTarget*, NavigationTarget* const, std::allocator<NavigationTarget>&) noexcept;
template __declspec(noinline) void std::vector<NavigationTarget>::_Destroy(NavigationTarget*, NavigationTarget*);

template <>
// INLINED
constexpr void std::vector<NavigationTarget, std::allocator<NavigationTarget>>::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  _My_data._Orphan_all();
  std::_Destroy_range(_Myfirst, _Mylast, _Getal());
  _Mylast = _Myfirst;
}

// OFFSET: 0x00B881F0
// FUNCTION: fn_19365
template <>
constexpr std::vector<CNavi_Link *, std::allocator<CNavi_Link *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B88280
// FUNCTION: fn_19366
template <>
constexpr std::vector<CNaviInfo *, std::allocator<CNaviInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B883A0
// FUNCTION: fn_19368
template <>
constexpr std::vector<NavigationTarget, std::allocator<NavigationTarget>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B88450
// FUNCTION: fn_19369
template <>
constexpr std::vector<NaviDataEntry, std::allocator<NaviDataEntry>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B92B20
// FUNCTION: fn_19555
template <>
constexpr std::vector<NaviRouteLine, std::allocator<NaviRouteLine>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00B8B090
// FUNCTION: fn_19407
constexpr auto std::vector<NavigationTarget,std::allocator<NavigationTarget> >::_Emplace_reallocate<NavigationTarget const &>(const pointer _Whereptr, NavigationTarget const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<NavigationTarget const &>(_Val));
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
// OFFSET: 0x00B8CA40
// FUNCTION: fn_19428
constexpr std::vector<CNavi_Object *,std::allocator<CNavi_Object *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00B90A10
// FUNCTION: fn_19535
constexpr void std::vector<NavigationTarget,std::allocator<NavigationTarget> >::push_back(const value_type& _Val) {
  emplace_back(_Val);
}

template <>
template <>
// OFFSET: 0x00B92430
// FUNCTION: fn_19549
__declspec(noinline) constexpr decltype(auto) std::vector<PathCell>::emplace_back<const PathCell&>(const PathCell& _Val) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;
  if (_Mylast != _My_data._Myend) {
    return _Emplace_back_with_unused_capacity(_Val);
  }
  return *_Emplace_reallocate(_Mylast, _Val);
}

template <>
// OFFSET: 0x00BA18D0
// FUNCTION: fn_19654
constexpr void std::vector<char,std::allocator<char> >::resize(const size_type _Newsize, const value_type& _Val) {
  _Resize(_Newsize, _Val);
}

#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/FormatString.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>

template __declspec(noinline) std::vector<int>* std::allocator<std::vector<int>>::allocate(const std::size_t);


template <>
template <>
// OFFSET: 0x005117A0
// FUNCTION: fn_00914
constexpr auto std::vector<std::vector<int,std::allocator<int> >,std::allocator<std::vector<int,std::allocator<int> > > >::_Emplace_reallocate<std::vector<int,std::allocator<int> > const &>(const pointer _Whereptr, std::vector<int,std::allocator<int> > const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::vector<int,std::allocator<int> > const &>(_Val0));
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
// OFFSET: 0x00B8B2C0
// FUNCTION: fn_19408
constexpr auto std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::allocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::_Emplace_reallocate<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >(const pointer _Whereptr, std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >>(_Val0));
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
// OFFSET: 0x0051DBF0
// FUNCTION: fn_01043
__declspec(noinline) constexpr void std::vector<std::vector<int>>::_Tidy() noexcept {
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
// OFFSET: 0x0051A570
// FUNCTION: fn_00990
constexpr std::vector<std::vector<int>>::~vector() noexcept {
  this->_Tidy();
}

#include "Contents/Navigation/NavigationManager.h"

extern template NaviLink* std::vector<NaviLink>::_Emplace_reallocate<NaviLink>(NaviLink* const, NaviLink&&);
