#pragma once

#include <list>

struct BroadcastBalloonLine;

template <>
// OFFSET: 0x0063AD80
// FUNCTION: fn_04780
inline std::list<BroadcastBalloonLine>::~list() noexcept {
  this->_Tidy();
}

#include "Client/Mode/CGameMode.h"
#include <chrono>

// OFFSET: 0x00AF3A50
// FUNCTION: fn_18234
template <>
constexpr std::wstring::basic_string(const wchar_t* const _Ptr) : _Mypair(_Zero_then_variadic_args_t{}) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  _Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _Mypair._Myval2);
  _Tidy_init();
  assign(_Ptr);
  _Proxy._Release();
}

// OFFSET: 0x005507E0
// FUNCTION: fn_01986
template <>
constexpr std::wstring& std::wstring::assign(const wchar_t* const _Ptr, const size_type _Count) {
  if (_Count <= _Mypair._Myval2._Myres) {
    wchar_t* const _Old_ptr = _Mypair._Myval2._Myptr();
    _Mypair._Myval2._Mysize = _Count;
    traits_type::move(_Old_ptr, _Ptr, _Count);
    traits_type::assign(_Old_ptr[_Count], wchar_t());
    return *this;
  }

  return _Reallocate_for(
    _Count,
    [](wchar_t* const _New_ptr, const size_type _Count, const wchar_t* const _Ptr) {
      traits_type::copy(_New_ptr, _Ptr, _Count);
      traits_type::assign(_New_ptr[_Count], wchar_t());
    },
    _Ptr
  );
}

template <>
// OFFSET: 0x00550780
// FUNCTION: fn_01985
constexpr __declspec(allocator) wchar_t* std::allocator<wchar_t >::allocate(const size_t _Count) {
  return static_cast<wchar_t*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}
