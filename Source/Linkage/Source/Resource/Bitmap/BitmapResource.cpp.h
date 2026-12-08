#pragma once
#include <string>
template <>
template <>
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Construct<const unsigned char*>(const unsigned char* _First, const unsigned char* const _Last, std::input_iterator_tag);


#include <string>

template __declspec(noinline) void std::string::reserve(const std::size_t);


#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/GifResource.h"
#include "Resource/ResourceMgr.h"
#include <algorithm>
#include <cstring>
#include <windows.h>
#include <string>
#include <timeapi.h>

template <>
template <>
// OFFSET: 0x0074A010
// FUNCTION: fn_07860
constexpr auto std::vector<std::pair<unsigned short,unsigned int *>,std::allocator<std::pair<unsigned short,unsigned int *> > >::_Emplace_reallocate<std::pair<unsigned short,unsigned int *> >(const pointer _Whereptr, std::pair<unsigned short,unsigned int *>&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::pair<unsigned short,unsigned int *>>(_Val0));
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
// OFFSET: 0x00749E50
// FUNCTION: fn_07859
constexpr void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Construct<const unsigned char*>(const unsigned char* _First, const unsigned char* const _Last, std::input_iterator_tag) {
  std::_Tidy_deallocate_guard<basic_string> _Guard{this};
  for (; _First != _Last; ++_First) {
    push_back(*_First);
  }

  _Guard._Target = nullptr;
}
