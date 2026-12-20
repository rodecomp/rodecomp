#pragma once

#include "Contents/Items/BarterMarketItemMgr.h"
#include <vector>

template <>
// OFFSET: 0x00844B40
// FUNCTION: fn_10566
constexpr std::vector<BarterChunk16,std::allocator<BarterChunk16> >::vector(const vector& _Right)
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
