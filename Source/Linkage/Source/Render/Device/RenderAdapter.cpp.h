#pragma once

#include <cstddef>
#include <string>
#include "Contents/Configuration/ServiceOptions.h"
#include "Render/DX9/DeviceOwnerDX9.h"
#include "Render/DX9/RenderSystemDX9.h"
#include "Render/Device/RenderAdapter.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Device/DeviceSelection.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include <atlbase.h>
#include <cstring>
#include <vector>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template <>
// OFFSET: 0x0056E710
// FUNCTION: fn_02388
constexpr void std::vector<RenderAdapterInfo,std::allocator<RenderAdapterInfo> >::_Reallocate_exactly(const size_type _Newcapacity) {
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

template <>
// OFFSET: 0x00569A10
// FUNCTION: fn_02269
constexpr std::vector<RenderAdapterInfo,std::allocator<RenderAdapterInfo> >::~vector() noexcept {
  _Tidy();
}

template <>
template <>
// OFFSET: 0x0056A990
// FUNCTION: fn_02302
constexpr auto std::vector<RenderAdapterInfo,std::allocator<RenderAdapterInfo> >::_Emplace_reallocate<RenderAdapterInfo>(const pointer _Whereptr, RenderAdapterInfo&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<RenderAdapterInfo>(_Val0));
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
template __forceinline std::basic_string<char>::~basic_string();
