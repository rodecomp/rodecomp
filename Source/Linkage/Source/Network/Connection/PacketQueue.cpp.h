#pragma once

#include "Network/Connection/PacketQueue.h"
#include <algorithm>
#include <cstring>
#include <vector>

template __declspec(noinline) char* std::allocator<char>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<char>::_Change_array(char* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x008C61D0
// FUNCTION: fn_11908
constexpr void std::vector<char,std::allocator<char> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);

  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}

template <>
// OFFSET: 0x00C7F310
// FUNCTION: fn_20427
constexpr void std::vector<char,std::allocator<char> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}
