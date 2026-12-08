#pragma once

#include "Contents/Actors/ActorNameCard.h"

// OFFSET: 0x005BF360
// FUNCTION: fn_03492
template <>
std::deque<unsigned int, std::allocator<unsigned int>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}
