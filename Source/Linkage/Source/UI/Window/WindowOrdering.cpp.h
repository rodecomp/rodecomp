#pragma once

#include "UI/Events/UIRoulletteWnd.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Clan/UIClanWnd.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/Layout/SnapObject.h"
#include "Render/Renderer.h"
#include <cstdlib>
#include <algorithm>

extern template std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,SnapRectangle> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> *>,std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> * const) noexcept;
template __declspec(noinline) std::_Tree_find_result<std::map<UIWindow*, SnapRectangle>::_Mybase::_Nodeptr> std::map<UIWindow*, SnapRectangle>::_Mybase::_Find_lower_bound<UIWindow*>(UIWindow* const&) const;
extern template void std::map<UIWindow*, SnapRectangle>::_Mybase::clear() noexcept;

template <>
// OFFSET: 0x007E3700
// FUNCTION: fn_09722
auto std::list<SnapObject *,std::allocator<SnapObject *> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x007E21A0
// FUNCTION: fn_09693
inline std::list<SnapObject *,std::allocator<SnapObject *> >::list() : _Mypair(std::_Zero_then_variadic_args_t{}) {
  _Alloc_sentinel_and_proxy();
}
