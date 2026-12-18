#pragma once

#include "Contents/Tables/ForbiddenWords.h"
#include "File/CommonObject.h"
#include "Network/TextEncoding.h"
#include <algorithm>
#include <atlconv.h>
#include <atlexcept.h>
#include <cctype>
#include <cstring>
#include <malloc.h>
#include <mbstring.h>
#include <windows.h>

template <>
// OFFSET: 0x00AE5E50
// FUNCTION: fn_18060
__declspec(noinline) constexpr std::vector<ForbiddenWord>::~vector() noexcept {
  this->_Tidy();
}

template __declspec(noinline) void std::vector<ForbiddenWord>::_Umove_if_noexcept(ForbiddenWord*, ForbiddenWord*, ForbiddenWord*);
template __declspec(noinline) ForbiddenWord* std::vector<ForbiddenWord>::_Umove(ForbiddenWord*, ForbiddenWord*, ForbiddenWord*);

template <>
template <>
// OFFSET: 0x00AE5C10
// FUNCTION: fn_18059
constexpr auto std::vector<ForbiddenWord>::_Emplace_reallocate<char *>(const pointer _Whereptr, char *&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<char *>(_Val0));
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
