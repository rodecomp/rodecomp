#pragma once
#include "UI/Window/UIControl.h"
#include "UI/RuneSystem/UIRuneSystemWnd.h"
template <>
template <>
constexpr void std::_Default_allocator_traits<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>::construct<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >&, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Ptr, std::basic_string<char,std::char_traits<char>,std::allocator<char> >&& _Args);
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >* std::_Uninitialized_move<std::basic_string<char,std::char_traits<char>,std::allocator<char> >*,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _First, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Last, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* _Dest, std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >& _Al);

template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::assign(const size_type _Count, const char _Ch);
class UIItemTagButton;
template <>
constexpr void std::allocator<UIItemTagButton *>::deallocate(UIItemTagButton ** const _Ptr, const size_t _Count);

#include "Render/Text/FontCache.h"
#include "Contents/Items/ItemDescriptionCopy.h"
#include "Client/Session/Session.h"
#include <format>
#include "UI/Edit/UIEditPaint.inl"

extern template std::vector<const char*>::vector(const std::vector<const char*>&);
extern template std::string std::operator+(const char* const, const std::string&);
extern template std::string std::operator+(const std::string&, const std::string&);
extern template void std::vector<unsigned char>::_Tidy() noexcept;
extern template std::_List_node<std::vector<UIItemTagButton*>, void*>* std::allocator<std::_List_node<std::vector<UIItemTagButton*>, void*>>::allocate(const std::size_t);


class UIItemTagButton;

template <>
// OFFSET: 0x004F9620
// FUNCTION: fn_00582
constexpr void std::vector<unsigned int,std::allocator<unsigned int>>::_Tidy() noexcept {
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
// OFFSET: 0x0086A7E0
// FUNCTION: fn_10981
constexpr void std::vector<UIItemTagButton*,std::allocator<UIItemTagButton*>>::_Tidy() noexcept {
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
template <>
// OFFSET: 0x0084DCA0
// FUNCTION: fn_10637
constexpr auto std::vector<UIItemTagButton *,std::allocator<UIItemTagButton *> >::_Emplace_reallocate<UIItemTagButton * const &>(const pointer _Whereptr, UIItemTagButton * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIItemTagButton * const &>(_Val));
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
// OFFSET: 0x0086AD30
// FUNCTION: fn_10997
constexpr auto std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::erase(const_iterator _Where) noexcept(std::is_nothrow_move_assignable_v<value_type>) -> iterator {
  const pointer _Whereptr = _Where._Ptr;
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;

  _Orphan_range(_Whereptr, _Mylast);
  std::_Move_unchecked(_Whereptr + 1, _Mylast, _Whereptr);
  _Alty_traits::destroy(_Getal(), std::_Unfancy(_Mylast - 1));
  --_Mylast;
  return iterator(_Whereptr, std::addressof(_My_data));
}

template <>
template <>
// OFFSET: 0x00511AB0
// FUNCTION: fn_00916
constexpr auto std::vector<int,std::allocator<int> >::_Emplace_reallocate<int>(const pointer _Whereptr, int&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<int>(_Val0));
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

#include "Linkage/Source/UI/Edit/StringVectorGrowth.h"

template <>
// OFFSET: 0x0084E760
// FUNCTION: fn_10645
constexpr std::vector<UIItemTagButton *,std::allocator<UIItemTagButton *> >::vector(const vector& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  auto& _My_data = _Mypair._Myval2;
  const auto& _Right_data = _Right._Mypair._Myval2;
  const pointer _Rightfirst = _Right_data._Myfirst;
  const pointer _Rightlast = _Right_data._Mylast;
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _My_data);
  if (_Rightfirst != _Rightlast) {
    _Buy_raw(static_cast<size_type>(_Rightlast - _Rightfirst));
    std::_Tidy_guard<vector> _Guard{this};
    _My_data._Mylast = _Ucopy(_Rightfirst, _Rightlast, _My_data._Myfirst);
    _Guard._Target = nullptr;
  }

  _Proxy._Release();
}

template unsigned int* std::allocator<unsigned int>::allocate(const std::size_t);
template __forceinline std::string* std::allocator<std::string>::allocate(const std::size_t);

template <>
// OFFSET: 0x0086A950
// FUNCTION: fn_10988
constexpr __declspec(allocator) std::_List_node<UIWindow *,void *>* std::allocator<std::_List_node<UIWindow *,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<UIWindow *,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0086AA10
// FUNCTION: fn_10990
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::assign(const size_type _Count, const char _Ch) {
  if (_Count <= _Mypair._Myval2._Myres) {
    char* const _Old_ptr = _Mypair._Myval2._Myptr();
    _Mypair._Myval2._Mysize = _Count;
    std::char_traits<char>::assign(_Old_ptr, _Count, _Ch);
    std::char_traits<char>::assign(_Old_ptr[_Count], char());
    return *this;
  }

  return _Reallocate_for(
    _Count,
    [](char* const _New_ptr, const size_type _Count, const char _Ch) {
      std::char_traits<char>::assign(_New_ptr, _Count, _Ch);
      std::char_traits<char>::assign(_New_ptr[_Count], char());
    },
    _Ch);
}

template <>
// OFFSET: 0x0086ABA0
// FUNCTION: fn_10992
constexpr void std::allocator<UIItemTagButton *>::deallocate(UIItemTagButton ** const _Ptr, const size_t _Count) {
  std::_Deallocate<std::_New_alignof<UIItemTagButton *>>(_Ptr, sizeof(UIItemTagButton *) * _Count);
}

template <>
template <>
// OFFSET: 0x00513320
// FUNCTION: fn_00939
constexpr void std::_Default_allocator_traits<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>::construct<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >&, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Ptr, std::basic_string<char,std::char_traits<char>,std::allocator<char> >&& _Args) {
  ::new (std::_Voidify_iter(_Ptr)) std::basic_string<char,std::char_traits<char>,std::allocator<char> >(std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(_Args));
}

template <>
// OFFSET: 0x00512C30
// FUNCTION: fn_00933
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >* std::_Uninitialized_move<std::basic_string<char,std::char_traits<char>,std::allocator<char> >*,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _First, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Last, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* _Dest, std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >& _Al) {
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  std::_Uninitialized_backout_al<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >> _Backout{_Dest, _Al};
  for (; _UFirst != _ULast; ++_UFirst) {
    _Backout._Emplace_back(std::move(*_UFirst));
  }

  return _Backout._Release();
}
