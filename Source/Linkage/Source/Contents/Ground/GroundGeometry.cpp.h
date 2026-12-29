#pragma once

#include <vector>
#include <array>

template <>
constexpr auto std::vector<std::array<float,3>,std::allocator<std::array<float,3> > >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer;

#include <vector>

struct GroundLightmap;

template <>
// OFFSET: 0x00ABDB50
// FUNCTION: fn_17552
constexpr std::vector<GroundLightmap>::~vector() noexcept {
  this->_Tidy();
}

#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/World/GroundResource.h"
#include "Utility/Math/AffineMatrix.h"

template <>
template <>
// OFFSET: 0x00ABCE90
// FUNCTION: fn_17542
constexpr void std::vector<std::array<float,3>,std::allocator<std::array<float,3> > >::_Resize_reallocate<std::array<float,3> >(const size_type _Newsize, std::array<float,3>  const& _Val) {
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
template <>
// OFFSET: 0x00ABD070
// FUNCTION: fn_17543
constexpr void std::vector<GroundCell,std::allocator<GroundCell> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
template <>
// OFFSET: 0x00ABD240
// FUNCTION: fn_17544
constexpr void std::vector<GroundQuad,std::allocator<GroundQuad> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/World/GroundResource.h"
#include "Utility/Math/AffineMatrix.h"

template <>
// OFFSET: 0x00AC3B10
// FUNCTION: fn_17616
constexpr auto std::vector<std::array<float,3>,std::allocator<std::array<float,3> > >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer {
  return std::_Uninitialized_fill_n(_Dest, _Count, _Val, _Getal());
}
