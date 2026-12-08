#pragma once

#include "Render/Primitives/RenderPrimitive.h"

#include <list>

extern template void std::list<RenderPrimitive*>::push_back(RenderPrimitive* const&);

template <>
// OFFSET: 0x00812620
// FUNCTION: fn_10115
inline auto std::list<RenderCommand *,std::allocator<RenderCommand *> >::push_back(value_type&& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, std::move(_Val));
}
