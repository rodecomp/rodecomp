#pragma once
#include "Contents/Navigation/NavigationManager.h"

template __declspec(noinline) std::vector<int>* std::allocator<std::vector<int>>::allocate(const std::size_t);
template __declspec(noinline) std::string* std::allocator<std::string>::allocate(const std::size_t);
template __declspec(noinline) NaviCell* std::allocator<NaviCell>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<NaviCell>::_Change_array(NaviCell* const, const std::size_t, const std::size_t);
template __declspec(noinline) void std::vector<NaviCell>::_Umove_if_noexcept(NaviCell*, NaviCell*, NaviCell*);
template __declspec(noinline) NaviCell* std::vector<NaviCell>::_Umove(NaviCell*, NaviCell*, NaviCell*);
template __declspec(noinline) std::vector<char>::vector(const std::size_t, const char&, const std::allocator<char>&);
extern template std::string& std::string::operator=(std::string&&) noexcept;
template __declspec(noinline) std::string& std::string::append(std::size_t, char);

template <>
// OFFSET: 0x005BDA40
// FUNCTION: fn_03477
constexpr __declspec(allocator) std::string* std::allocator<std::string>::allocate(const std::size_t _Count) {
  return static_cast<std::string*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
template <>
// OFFSET: 0x005BEE70
// FUNCTION: fn_03490
constexpr void std::vector<char,std::allocator<char> >::_Resize_reallocate<char>(const size_type _Newsize, char const& _Val) {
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
// OFFSET: 0x0099AD50
// FUNCTION: fn_13545
constexpr auto std::vector<NaviCell>::_Emplace_reallocate<const NaviCell&>(const pointer _Whereptr, const NaviCell& _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<NaviCell const&>(_Val));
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
// OFFSET: 0x005117A0
// FUNCTION: fn_00914
constexpr auto std::vector<std::vector<int,std::allocator<int> >,std::allocator<std::vector<int,std::allocator<int> > > >::_Emplace_reallocate<std::vector<int,std::allocator<int> > const &>(const pointer _Whereptr, std::vector<int,std::allocator<int> > const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::vector<int,std::allocator<int> > const &>(_Val0));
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
// OFFSET: 0x0051DBF0
// FUNCTION: fn_01043
__declspec(noinline) constexpr void std::vector<std::vector<int>>::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
// OFFSET: 0x0051A570
// FUNCTION: fn_00990
constexpr std::vector<std::vector<int>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00B90AF0
// FUNCTION: fn_19537
constexpr void std::_Destroy_range<std::allocator<NaviRouteLine> >(NaviRouteLine* _First, NaviRouteLine* const _Last, std::allocator<NaviRouteLine>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<NaviRouteLine>>::destroy(_Al, std::_Unfancy(_First));
  }
}

template <>
template <>
// OFFSET: 0x00B90B70
// FUNCTION: fn_19538
constexpr auto std::vector<NaviRouteLine,std::allocator<NaviRouteLine> >::_Emplace_reallocate<NaviRouteLine const &>(const pointer _Whereptr, NaviRouteLine const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<NaviRouteLine const &>(_Val));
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
// OFFSET: 0x00B90CF0
// FUNCTION: fn_19539
constexpr auto std::vector<NaviLink,std::allocator<NaviLink> >::_Emplace_reallocate<NaviLink>(const pointer _Whereptr, NaviLink&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<NaviLink>(_Val0));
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
// OFFSET: 0x00B92430
// FUNCTION: fn_19549
__declspec(noinline) constexpr decltype(auto) std::vector<PathCell>::emplace_back<const PathCell&>(const PathCell& _Val) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;
  if (_Mylast != _My_data._Myend) {
    return _Emplace_back_with_unused_capacity(_Val);
  }
  return *_Emplace_reallocate(_Mylast, _Val);
}

// OFFSET: 0x00B92B20
// FUNCTION: fn_19555
template <>
constexpr std::vector<NaviRouteLine, std::allocator<NaviRouteLine>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00B93010
// FUNCTION: fn_19559
constexpr auto std::vector<char,std::allocator<char> >::operator=(vector&& _Right) noexcept -> vector& {
  if (this != std::addressof(_Right)) {
    _Move_assign(_Right, std::_Choose_pocma<_Alty>{});
  }

  return *this;
}

template <>
// OFFSET: 0x00BA1820
// FUNCTION: fn_19653
constexpr void std::vector<NaviRouteLine,std::allocator<NaviRouteLine> >::push_back(value_type&& _Val) {
  emplace_back(std::move(_Val));
}

template <>
// OFFSET: 0x00BA18D0
// FUNCTION: fn_19654
constexpr void std::vector<char,std::allocator<char> >::resize(const size_type _Newsize, const value_type& _Val) {
  _Resize(_Newsize, _Val);
}
