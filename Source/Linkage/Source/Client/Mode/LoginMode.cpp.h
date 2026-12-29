#pragma once

#include <string>

extern template void std::string::reserve(std::string::size_type);
#include <vector>

template void std::vector<int>::_Change_array(int* const, const std::size_t, const std::size_t);
#include "Client/Mode/CLoginMode.h"
#include "Client/Session/Session.h"
template unsigned int* std::allocator<unsigned int>::allocate(const std::size_t);

template <>
// OFFSET: 0x00D8C850
// FUNCTION: fn_22259
constexpr std::vector<MapStateEntry>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00D8C8F0
// FUNCTION: fn_22260
constexpr std::vector<LoginStringRecord>::~vector() noexcept {
  this->_Tidy();
}


template <>
template <>
// OFFSET: 0x00D8C420
// FUNCTION: fn_22256
constexpr auto std::vector<MapStateEntry,std::allocator<MapStateEntry> >::_Emplace_reallocate<MapStateEntry const &>(const pointer _Whereptr, MapStateEntry const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<MapStateEntry const &>(_Val0));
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
// OFFSET: 0x00D9E3C0
// FUNCTION: fn_22326
constexpr void std::vector<MapStateEntry,std::allocator<MapStateEntry> >::push_back(const value_type& _Val) {
  emplace_back(_Val);
}

template <>
// OFFSET: 0x00D9E280
// FUNCTION: fn_22323
inline void std::_Tree<std::_Tmap_traits<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> >,0> >::clear() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Orphan_ptr(nullptr);
  auto _Head = _Scary->_Myhead;
  _Scary->_Erase_tree(_Getal(), _Head->_Parent);
  _Head->_Parent = _Head;
  _Head->_Left = _Head;
  _Head->_Right = _Head;
  _Scary->_Mysize = 0;
}

template <>
// OFFSET: 0x00D9E300
// FUNCTION: fn_22324
inline void std::_Tree<std::_Tset_traits<unsigned int,std::less<unsigned int>,std::allocator<unsigned int>,0> >::clear() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Orphan_ptr(nullptr);
  auto _Head = _Scary->_Myhead;
  _Scary->_Erase_tree(_Getal(), _Head->_Parent);
  _Head->_Parent = _Head;
  _Head->_Left = _Head;
  _Head->_Right = _Head;
  _Scary->_Mysize = 0;
}
