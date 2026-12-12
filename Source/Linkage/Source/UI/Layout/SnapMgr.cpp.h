#pragma once

#include "UI/Layout/SnapMgr.h"
#include "UI/Layout/SnapObject.h"
#include "UI/Window/UIWindow.h"
#include "Render/Renderer.h"
#include "UI/Window/UIWindowMgr.h"
#include <cstdlib>

template __declspec(noinline) void std::list<SnapObject*>::push_back(SnapObject* const&);


template <>
// OFFSET: 0x007E3700
// FUNCTION: fn_09722
inline auto std::list<SnapObject *,std::allocator<SnapObject *> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x007E21A0
// FUNCTION: fn_09693
inline std::list<SnapObject *,std::allocator<SnapObject *> >::list() : _Mypair(std::_Zero_then_variadic_args_t{}) {
  _Alloc_sentinel_and_proxy();
}
