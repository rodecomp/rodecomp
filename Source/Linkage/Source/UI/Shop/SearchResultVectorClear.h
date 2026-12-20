#pragma once

#include <vector>
#include "Client/Session/Session.h"

template <>
// OFFSET: 0x00943380
// FUNCTION: fn_12819
constexpr void std::vector<SearchStoreResult,std::allocator<SearchStoreResult> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  _My_data._Orphan_all();
  _Destroy(_Myfirst, _Mylast);
  _Mylast = _Myfirst;
}
