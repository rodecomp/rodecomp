#pragma once

#include "UI/Layout/SnapMgr.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIWindow.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIFrameWnd.h"
#include <algorithm>

extern template std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,SnapRectangle> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> *>,std::_Tree_node<std::pair<UIWindow * const,SnapRectangle>,void *> * const) noexcept;
template __declspec(noinline) std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow* const, SnapRectangle>>>, std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow* const, SnapRectangle>>>, std::_Iterator_base0>::operator++() noexcept;
template __declspec(noinline) std::_Tree_find_result<std::map<UIWindow*, SnapRectangle>::_Mybase::_Nodeptr> std::map<UIWindow*, SnapRectangle>::_Mybase::_Find_lower_bound<UIWindow*>(UIWindow* const&) const;
