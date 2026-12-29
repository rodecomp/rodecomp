#pragma once

#include "Contents/Items/ItemInfo.h"

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template void std::_List_node<ITEM_INFO, void*>::_Free_non_head<std::allocator<std::_List_node<ITEM_INFO, void*>>>(
  std::allocator<std::_List_node<ITEM_INFO, void*>>&, std::_List_node<ITEM_INFO, void*>*
) noexcept;

#include "UI/Items/UIMerchantItemLogWnd.h"
#include "Render/Text/FontCache.h"

template <>
// OFFSET: 0x0099E1A0
// FUNCTION: fn_13572
constexpr std::vector<UIMerchantItemLogWnd::lcData>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x0099DE10
// FUNCTION: fn_13569
constexpr auto std::vector<UIMerchantItemLogWnd::lcData,std::allocator<UIMerchantItemLogWnd::lcData> >::_Emplace_reallocate<UIMerchantItemLogWnd::lcData const &>(const pointer _Whereptr, UIMerchantItemLogWnd::lcData const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIMerchantItemLogWnd::lcData const &>(_Val));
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
