#pragma once

#include "Client/Browser/WebBrowser.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Text/UIRoundBoxTooltipWnd.h"

template <>
// OFFSET: 0x00A881E0
// FUNCTION: fn_17083
constexpr void std::fill<std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow *>>,std::_Iterator_base0>*, std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow *>>,std::_Iterator_base0>>(std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow *>>,std::_Iterator_base0>* const _First, std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow *>>,std::_Iterator_base0>* const _Last, const std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow *>>,std::_Iterator_base0>& _Val) {
  std::_Adl_verify_range(_First, _Last);
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  for (; _UFirst != _ULast; ++_UFirst) {
    *_UFirst = _Val;
  }
}


template __declspec(noinline) std::_List_node<UIWindow*, void*>* std::list<UIWindow*>::_Emplace<UIWindow* const&>(std::_List_node<UIWindow*, void*>* const, UIWindow* const&);

template std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<HWND const, CWebBrowser*>>>, std::_Iterator_base0>&
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<HWND const, CWebBrowser*>>>, std::_Iterator_base0>::operator++() noexcept;

template __declspec(noinline) void std::fill<std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>*, std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>>(std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>* const, std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>* const, const std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>&);
