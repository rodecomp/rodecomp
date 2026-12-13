#pragma once

#include <string>
#include <vector>

struct CashEmotionEntry;
template <>
template <>
constexpr auto std::vector<CashEmotionEntry, std::allocator<CashEmotionEntry>>::_Emplace_reallocate<int&, int&>(
  const pointer _Whereptr, int& _Val0, int& _Val1
) -> pointer;

#include "Contents/CashEmotion/CashEmotionMgr.h"

extern template std::string::basic_string(const std::string&);

template <>
template <>
// OFFSET: 0x005920C0
// FUNCTION: fn_02848
constexpr auto std::vector<CashEmotionEntry, std::allocator<CashEmotionEntry>>::_Emplace_reallocate<int&, int&>(
  const pointer _Whereptr, int& _Val0, int& _Val1
) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<int&>(_Val0), std::forward<int&>(_Val1));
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
