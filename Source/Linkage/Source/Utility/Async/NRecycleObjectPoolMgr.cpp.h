#pragma once

#include <string>
#include <list>
#include <unordered_map>

class NRecycleObjectPoolInter;

template <>
// OFFSET: 0x00736C60
// FUNCTION: fn_07633
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::string, NRecycleObjectPoolInter*>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x00736D50
// FUNCTION: fn_07634
std::list<std::pair<const std::string, NRecycleObjectPoolInter*>>::~list() noexcept {
  this->_Tidy();
}

#include "Utility/Async/NRecycleObjectPoolMgr.h"
template __forceinline bool stdext::hash_compare<std::string, std::less<std::string>>::operator()(const std::string&, const std::string&) const;
template __forceinline bool std::less<std::string>::operator()(const std::string&, const std::string&) const;
template __forceinline std::strong_ordering std::operator<=>(const std::string&, const std::string&) noexcept;
template __forceinline int std::string::compare(const std::string&) const noexcept;

template <>
// OFFSET: 0x00736FE0
// FUNCTION: fn_07639
inline void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,NRecycleObjectPoolInter *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  auto& _Alvec = _Mypair._Get_first();
  if (_Oldsize < _Cells) {
    const auto _Newvec = _Alvec.allocate(_Cells);
    if (_Oldsize != 0) {
      _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
      _Alvec.deallocate(_Mypair._Myval2._Myfirst, _Oldsize);
    }

    _Mypair._Myval2._Myfirst = _Newvec;
    const auto _Newend = _Newvec + _Cells;
    _Mypair._Myval2._Mylast = _Newend;
    _Mypair._Myval2._Myend = _Newend;
    std::uninitialized_fill(_Newvec, _Newend, _Val);
  } else {
    std::fill(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast, _Val);
  }
}
