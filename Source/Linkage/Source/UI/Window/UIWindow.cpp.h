#pragma once

#include "UI/Chat/UINewChatWnd.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Text/TextMarkup.h"

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) void std::vector<bool>::push_back(const bool&);

// OFFSET: 0x00A79CC0
// FUNCTION: fn_16915
template <>
inline std::list<UIWindow *, std::allocator<UIWindow *>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A79D30
// FUNCTION: fn_16916
template <>
constexpr std::vector<RenderPrimitive *, std::allocator<RenderPrimitive *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x005C2A80
// FUNCTION: fn_03539
inline std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::~list() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00A79630
// FUNCTION: fn_16908
constexpr auto std::vector<RenderPrimitive *,std::allocator<RenderPrimitive *> >::_Emplace_reallocate<RenderPrimitive * const &>(const pointer _Whereptr, RenderPrimitive * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<RenderPrimitive * const &>(_Val));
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

  {
    auto& _Data = _Mypair._Myval2;
    pointer& _First = _Data._Myfirst;
    pointer& _Last = _Data._Mylast;
    pointer& _End = _Data._Myend;

    _Data._Orphan_all();
    if (_First) {
      _Destroy(_First, _Last);
      _Getal().deallocate(_First, static_cast<size_type>(_End - _First));
    }

    _First = _Newvec;
    _Last = _Newvec + _Newsize;
    _End = _Newvec + _Newcapacity;
  }
  return _Newvec + _Whereoff;
}

extern template std::string& std::string::insert(std::string::size_type, const char*, std::string::size_type);
template <>
template <>
// OFFSET: 0x00A78DF0
// FUNCTION: fn_16898
constexpr std::vector<unsigned char,std::allocator<unsigned char> >::vector(const char* _First, const char* _Last, const allocator_type& _Al)
    : _Mypair(std::_One_then_variadic_args_t{}, _Al) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _Mypair._Myval2);
  std::_Adl_verify_range(_First, _Last);
  _Range_construct_or_tidy(std::_Get_unwrapped(_First), std::_Get_unwrapped(_Last), std::_Iter_cat_t<const char*>{});
  _Proxy._Release();
}

template <>
template <>
// OFFSET: 0x00A791E0
// FUNCTION: fn_16906
constexpr auto std::vector<TextLink,std::allocator<TextLink> >::_Emplace_reallocate<TextLink const &>(const pointer _Whereptr, TextLink const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<TextLink const &>(_Val));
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
template __forceinline std::size_t std::_Traits_find<std::char_traits<char>>(const char* const, const std::size_t, const std::size_t, const char* const, const std::size_t) noexcept;
