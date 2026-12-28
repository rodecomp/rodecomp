#pragma once

#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Browser/WebBrowser.h"
#include "Client/Input/Mouse.h"
#include "Client/Replay/Replay.h"
#include "Contents/Messenger/MessengerMember.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Lists/UIDropDownBox.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Layout/WindowCoordinates.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/CashEmotion/UICashEmotionListWnd.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UISecondCostumeWnd.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Login/UISelCharForUServerWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Shop/UInCash_CallWnd.h"
#include "UI/Skill/UINewSkillListWnd.h"
#include "UI/Party/MiniPartyGrid.h"
#include "UI/Party/MiniPartyPlacement.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "UI/Dialogs/UIMenuWnd.h"
#include "UI/Login/UIChangeNameWnd.h"
#include "UI/Login/UIWaitDBSaveWnd.h"
#include <new>
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIWindowMgr.inl"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Text/UIRoundBoxTooltipWnd.h"
#include <algorithm>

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

template __declspec(noinline) std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<HWND const, CWebBrowser*>>>, std::_Iterator_base0>&
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<HWND const, CWebBrowser*>>>, std::_Iterator_base0>::operator++() noexcept;

template __declspec(noinline) void std::fill<std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>*, std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>>(std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>* const, std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>* const, const std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<UIWindow*>>>&);
