#pragma once

#include <vector>
#include "UI/Dialogs/UITransMenuWnd.h"
template __declspec(noinline) TransMenuItem* std::allocator<TransMenuItem>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<TransMenuItem>::_Change_array(TransMenuItem* const, const std::size_t, const std::size_t);

template <>
// OFFSET: 0x00951670
// FUNCTION: fn_12957
constexpr void std::vector<TransMenuItem,std::allocator<TransMenuItem> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}
