#pragma once

#include "Contents/Emblems/GuildEmblemReqBundle.h"
#include <deque>

template void std::deque<CGuildEmblemReqBundle::Recent>::push_back(CGuildEmblemReqBundle::Recent&&);
template void std::deque<CGuildEmblemReqBundle::Recent>::_Emplace_back_internal(CGuildEmblemReqBundle::Recent&&);

// OFFSET: 0x0065C6C0
// FUNCTION: fn_05151
template <>
std::deque<std::pair<unsigned int, unsigned int>, std::allocator<std::pair<unsigned int, unsigned int>>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

// OFFSET: 0x0065C790
// FUNCTION: fn_05152
template <>
std::deque<CGuildEmblemReqBundle::Recent, std::allocator<CGuildEmblemReqBundle::Recent>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}
