#pragma once

#include "UI/Quest/UIRenewQuestWnd.h"
#include "Contents/Quest/RenewQuestMgr.h"

template <>
// OFFSET: 0x007FC1A0
// FUNCTION: fn_09968
inline RenewQuestRecommendedInfo & std::map<unsigned long,RenewQuestRecommendedInfo,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,RenewQuestRecommendedInfo> > >::operator[](unsigned long const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
extern template std::_Tree_unchecked_const_iterator<
  std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned long, RenewQuestOngoingInfo>>>, std::_Iterator_base0>&
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned long, RenewQuestOngoingInfo>>>, std::_Iterator_base0>::operator++() noexcept;
template __forceinline std::string std::operator+(const char* const, const std::string&);


template <>
// OFFSET: 0x007FC2C0
// FUNCTION: fn_09969
inline std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned long const ,RenewQuestRecommendedInfo> > > >& std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned long const ,RenewQuestRecommendedInfo> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

template <>
template <>
// OFFSET: 0x007F98A0
// FUNCTION: fn_09939
constexpr auto std::vector<UIStaticText *,std::allocator<UIStaticText *> >::_Emplace_reallocate<UIStaticText * const &>(const pointer _Whereptr, UIStaticText * const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIStaticText * const &>(_Val0));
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

extern template unsigned long* std::allocator<unsigned long>::allocate(const std::size_t);
extern template void std::vector<unsigned long>::_Change_array(unsigned long* const, const std::size_t, const std::size_t);


template <>
template <>
// OFFSET: 0x00637350
// FUNCTION: fn_04732
constexpr auto std::vector<unsigned long,std::allocator<unsigned long> >::_Emplace_reallocate<unsigned long const &>(const pointer _Whereptr, unsigned long const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<unsigned long const &>(_Val));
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

template UIWindow*& std::map<int, UIWindow*>::operator[](const int&);
