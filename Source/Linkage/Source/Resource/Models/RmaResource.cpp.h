#pragma once

#include <vector>

struct RmaAction;
template <>
constexpr auto std::vector<RmaAction,std::allocator<RmaAction> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer;

#include <string>
#include <vector>
#include "Resource/Models/RmaResource.h"
#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Utility/Text/Tokenizer.h"
#include "Resource/ResourceMgr.h"
#include <cstdlib>
#include <strstream>
#include <cstring>

extern template std::vector<int>::~vector();

template __declspec(noinline) void std::vector<std::string>::resize(std::size_t);
template void std::vector<int>::resize(std::size_t);

template <>
template <>
// OFFSET: 0x00745D60
// FUNCTION: fn_07765
constexpr void std::vector<RmaAction,std::allocator<RmaAction> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x007466F0
// FUNCTION: fn_07776
constexpr std::vector<RmaAction,std::allocator<RmaAction> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00748020
// FUNCTION: fn_07823
constexpr void std::vector<int,std::allocator<int> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

#include "Resource/Models/RmaResource.h"
#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Utility/Text/Tokenizer.h"
#include "Resource/ResourceMgr.h"
#include <cstdlib>
#include <strstream>
#include <cstring>

template <>
// OFFSET: 0x00747920
// FUNCTION: fn_07805
constexpr auto std::vector<RmaAction,std::allocator<RmaAction> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}
