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
#include <algorithm>

extern template std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,SnapRectangle> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> *>,std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> * const) noexcept;
template __declspec(noinline) std::_Tree_find_result<std::map<UIWindow*, SnapRectangle>::_Mybase::_Nodeptr> std::map<UIWindow*, SnapRectangle>::_Mybase::_Find_lower_bound<UIWindow*>(UIWindow* const&) const;
template __declspec(noinline) void std::map<UIWindow*, SnapRectangle>::_Mybase::clear() noexcept;
template __declspec(noinline) std::_List_node<UIWindow*, void*>* std::list<UIWindow*>::_Emplace<UIWindow* const&>(std::_List_node<UIWindow*, void*>* const, UIWindow* const&);
