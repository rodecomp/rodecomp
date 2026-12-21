#pragma once

#include <list>
#include "Contents/Schedule/Schedule.h"

template <>
// OFFSET: 0x00BA9620
// FUNCTION: fn_19740
inline void std::list<CSchedule *,std::allocator<CSchedule *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x00BA8F80
// FUNCTION: fn_49261
inline std::list<CSchedule*>::~list() noexcept {
  this->_Tidy();
}
