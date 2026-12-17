#pragma once

#include <map>

#include "Client/Session/Session.h"
#include "Contents/Jobs/JobNames.h"
#include "Contents/Jobs/JobId.h"
#include "Script/LuaScript.h"
#include <cstring>
#include <list>
#include <vector>
template __declspec(noinline) int* std::allocator<int>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<int>::_Change_array(int* const, const std::size_t, const std::size_t);

template __declspec(noinline) std::_Tree_find_result<std::map<unsigned, const char*>::_Mybase::_Nodeptr>
std::map<unsigned, const char*>::_Mybase::_Find_lower_bound<unsigned>(const unsigned&) const;
template <>
// OFFSET: 0x00CA2FA0
// FUNCTION: fn_20917
constexpr void std::vector<int,std::allocator<int> >::resize(const size_type _Newsize, const value_type& _Val) {
  _Resize(_Newsize, _Val);
}

template __declspec(noinline) const char** std::allocator<const char*>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<const char*>::_Change_array(const char** const, const std::size_t, const std::size_t);


template <>
template <>
// OFFSET: 0x00DC04C0
// FUNCTION: fn_22733
constexpr void std::vector<char const *,std::allocator<char const *> >::_Resize_reallocate<char const *>(const size_type _Newsize, char const * const& _Val) {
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
