#pragma once

#include <vector>

class CActRes;
template <>
constexpr auto std::vector<CActRes *,std::allocator<CActRes *> >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer;

#include "Contents/Actors/Pc.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"

class CSprRes;
template <>
// OFFSET: 0x00DB4FE0
// FUNCTION: fn_22657
constexpr auto std::vector<CSprRes *,std::allocator<CSprRes *> >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer {
  return std::_Uninitialized_fill_n(_Dest, _Count, _Val, _Getal());
}

template void std::vector<std::string>::_Construct_n_copies_of_ty(const std::size_t, const std::_Value_init_tag&);
template std::vector<std::string>::vector(const std::size_t, const std::allocator<std::string>&);
template void std::vector<std::string>::_Buy_nonzero(const std::size_t);


template <>
template <>
// OFFSET: 0x00DA7080
// FUNCTION: fn_22556
constexpr void std::vector<CActRes *,std::allocator<CActRes *> >::_Resize_reallocate<CActRes *>(const size_type _Newsize, CActRes * const& _Val) {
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
// OFFSET: 0x00DA7220
// FUNCTION: fn_22557
constexpr void std::vector<CSprRes *,std::allocator<CSprRes *> >::_Resize_reallocate<CSprRes *>(const size_type _Newsize, CSprRes * const& _Val) {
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

extern template ZeroVector3d* std::allocator<ZeroVector3d>::allocate(const std::size_t);
extern template void std::vector<ZeroVector3d>::_Change_array(ZeroVector3d* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x00CC4D40
// FUNCTION: fn_21171
constexpr auto std::vector<ZeroVector3d,std::allocator<ZeroVector3d> >::_Emplace_reallocate<ZeroVector3d const &>(const pointer _Whereptr, ZeroVector3d const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<ZeroVector3d const &>(_Val0));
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
// OFFSET: 0x00DB4F80
// FUNCTION: fn_22656
constexpr auto std::vector<CActRes *,std::allocator<CActRes *> >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer {
  return std::_Uninitialized_fill_n(_Dest, _Count, _Val, _Getal());
}

template <>
// OFFSET: 0x00DA7A10
// FUNCTION: fn_22559
inline std::_Tree<std::_Tmap_traits<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > >,0> >::~_Tree() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Erase_head(_Getal());
}

template <>
template <>
// OFFSET: 0x006F84E0
// FUNCTION: fn_06868
constexpr void std::vector<ZeroVector3d,std::allocator<ZeroVector3d> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Alty_traits::allocate(_Getal(), _Newcapacity);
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

  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_My_data._Myend - _Myfirst));
  }

  _Myfirst = _Newvec;
  _Mylast = _Newvec + _Newsize;
  _My_data._Myend = _Newvec + _Newcapacity;
}
