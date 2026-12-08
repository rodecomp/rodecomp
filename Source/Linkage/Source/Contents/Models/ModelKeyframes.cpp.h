#pragma once

#include "Contents/Models/ModelAnimation.h"
#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"
#include <vector>

template __declspec(noinline) ModelPositionKey* std::allocator<ModelPositionKey>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<ModelPositionKey>::_Umove_if_noexcept(ModelPositionKey*, ModelPositionKey*, ModelPositionKey*);
template __declspec(noinline) ModelPositionKey* std::vector<ModelPositionKey>::_Umove(ModelPositionKey*, ModelPositionKey*, ModelPositionKey*);
template __declspec(noinline) void std::vector<ModelPositionKey>::_Change_array(ModelPositionKey* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x0053F660
// FUNCTION: fn_01706
constexpr auto std::vector<ModelPositionKey,std::allocator<ModelPositionKey> >::_Emplace_reallocate<ModelPositionKey const &>(const pointer _Whereptr, ModelPositionKey const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<ModelPositionKey const &>(_Val));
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

template __declspec(noinline) ModelScaleKey* std::allocator<ModelScaleKey>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<ModelScaleKey>::_Umove_if_noexcept(ModelScaleKey*, ModelScaleKey*, ModelScaleKey*);
template __declspec(noinline) ModelScaleKey* std::vector<ModelScaleKey>::_Umove(ModelScaleKey*, ModelScaleKey*, ModelScaleKey*);
template __declspec(noinline) void std::vector<ModelScaleKey>::_Change_array(ModelScaleKey* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x0053F8F0
// FUNCTION: fn_01708
constexpr auto std::vector<ModelScaleKey,std::allocator<ModelScaleKey> >::_Emplace_reallocate<ModelScaleKey const &>(const pointer _Whereptr, ModelScaleKey const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<ModelScaleKey const &>(_Val));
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

#include "Contents/Models/ModelAnimation.h"
#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"
#include <vector>

template __declspec(noinline) ModelRotationKey* std::allocator<ModelRotationKey>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<ModelRotationKey>::_Umove_if_noexcept(ModelRotationKey*, ModelRotationKey*, ModelRotationKey*);
template __declspec(noinline) void std::vector<ModelRotationKey>::_Change_array(ModelRotationKey* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x0053F790
// FUNCTION: fn_01707
constexpr auto std::vector<ModelRotationKey,std::allocator<ModelRotationKey> >::_Emplace_reallocate<ModelRotationKey>(const pointer _Whereptr, ModelRotationKey&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<ModelRotationKey>(_Val0));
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

