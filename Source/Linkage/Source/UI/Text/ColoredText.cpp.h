#pragma once
#include "Network/TextEncoding.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Text/TextContext.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/UIWindow.h"
#include "Utility/Text/TextTokens.h"
#include <algorithm>
#include <cstring>
#include <deque>
#include <string>
#include <vector>
#include <windows.h>

#include <string>

extern template std::string& std::string::insert(std::string::size_type, const char*, std::string::size_type);

template <>
template <>
// OFFSET: 0x00A78DF0
// FUNCTION: fn_16898
constexpr std::vector<unsigned char,std::allocator<unsigned char> >::vector(const char* _First, const char* _Last, const allocator_type& _Al)
    : _Mypair(std::_One_then_variadic_args_t{}, _Al) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _Mypair._Myval2);
  std::_Adl_verify_range(_First, _Last);
  _Range_construct_or_tidy(std::_Get_unwrapped(_First), std::_Get_unwrapped(_Last), std::_Iter_cat_t<const char*>{});
  _Proxy._Release();
}
