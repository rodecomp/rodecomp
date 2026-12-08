#pragma once

#include <deque>
#include "Render/Primitives/RenderPrimitive.h"

template <>
// OFFSET: 0x00561A50
// FUNCTION: fn_02167
std::deque<RenderPrimitive>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}
