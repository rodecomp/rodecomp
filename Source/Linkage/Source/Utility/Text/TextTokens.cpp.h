#pragma once

#include "Utility/Text/TextTokens.h"
#include <cstring>

template <>
// INLINED
constexpr void std::string::reserve(size_type _Newcap) {
  if (_Mypair._Myval2._Mysize > _Newcap) {
    return;
  }

  if (_Mypair._Myval2._Myres == _Newcap) {
    return;
  }

  if (_Mypair._Myval2._Myres < _Newcap) {
    const size_type _Old_size = _Mypair._Myval2._Mysize;
    _Reallocate_grow_by(_Newcap - _Old_size, [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size) {
      std::char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size + 1);
    });

    _Mypair._Myval2._Mysize = _Old_size;
    return;
  }

  if (_BUF_SIZE > _Newcap && _Mypair._Myval2._Large_string_engaged()) {
    _Become_small();
    return;
  }
}

