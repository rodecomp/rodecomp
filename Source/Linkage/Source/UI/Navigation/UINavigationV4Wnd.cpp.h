#pragma once

#include "UI/Chat/UINewChatWnd.h"
#include "UI/Buttons/UIBasicButton.h"
#include <atlconv.h>

template std::_Tree_find_result<std::_Tree_node<UIWindow*, void*>*>
std::_Tree<std::_Tset_traits<UIWindow*, std::less<UIWindow*>, std::allocator<UIWindow*>, false>>::_Find_lower_bound<UIWindow*>(UIWindow* const&) const;
template void std::vector<bool>::push_back(const bool&);

template <>
template <>
// OFFSET: 0x005C2570
// FUNCTION: fn_03533
constexpr auto std::vector<UIBasicButton *,std::allocator<UIBasicButton *> >::_Emplace_reallocate<UIBasicButton * const &>(const pointer _Whereptr, UIBasicButton * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIBasicButton * const &>(_Val));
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
// OFFSET: 0x005CA1F0
// FUNCTION: fn_03641
constexpr void std::vector<CActRes*>::_Tidy() noexcept {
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
// OFFSET: 0x005CA280
// FUNCTION: fn_03642
constexpr void std::vector<CSprRes*>::_Tidy() noexcept {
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
// OFFSET: 0x005C2B00
// FUNCTION: fn_03540
constexpr std::vector<CActRes *,std::allocator<CActRes *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x005C2B10
// FUNCTION: fn_03541
constexpr std::vector<CSprRes *,std::allocator<CSprRes *> >::~vector() noexcept {
  _Tidy();
}
template <>
// OFFSET: 0x0080D060
// FUNCTION: fn_10097
constexpr std::vector<CActRes *,std::allocator<CActRes *> >::vector(const size_type _Count, CActRes * const& _Val, const std::allocator<CActRes *>& _Al)
  : _Mypair(std::_One_then_variadic_args_t{}, _Al) {
  _Construct_n_copies_of_ty(_Count, _Val);
}
template std::vector<CActRes*>::vector(const size_type, CActRes* const&, const std::allocator<CActRes*>&);
