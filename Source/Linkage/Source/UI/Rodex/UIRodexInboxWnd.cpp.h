#pragma once

#include "UI/Rodex/UIRodexInboxWnd.h"

template <>
template <>
// OFFSET: 0x008038F0
// FUNCTION: fn_10030
constexpr auto std::vector<std::pair<int,__int64>,std::allocator<std::pair<int,__int64> > >::_Emplace_reallocate<std::pair<int,__int64> >(const pointer _Whereptr, std::pair<int,__int64>&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::pair<int,__int64>>(_Val0));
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
// OFFSET: 0x00804CA0
// FUNCTION: fn_10037
inline auto std::_Tree<std::_Tmap_traits<__int64,RodexMail,std::greater<__int64>,std::allocator<std::pair<__int64 const ,RodexMail> >,0> >::erase<std::_Tree<std::_Tmap_traits<__int64,RodexMail,std::greater<__int64>,std::allocator<std::pair<__int64 const ,RodexMail> >,0> >::iterator, 0>(iterator _Where) noexcept -> iterator {
  const auto _Scary = _Get_scary();
  return iterator(_Erase_unchecked(_Where._Unwrapped()), _Scary);
}
