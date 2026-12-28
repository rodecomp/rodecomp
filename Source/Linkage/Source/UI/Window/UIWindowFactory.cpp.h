#pragma once

#include <list>

class UIWindow;

extern template std::_List_node<UIWindow*, void*>* std::list<UIWindow*>::_Emplace<UIWindow* const&>(std::_List_node<UIWindow*, void*>* const, UIWindow* const&);

#include <map>

struct SavedWindowRectangle;

template std::_List_node<UIWindow*, void*>* std::list<UIWindow*>::_Emplace<UIWindow*>(std::_List_node<UIWindow*, void*>* const, UIWindow*&&);
