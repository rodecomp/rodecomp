#pragma once

#include "UI/Chat/UINewChatWnd.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Input/Mouse.h"
#include "Client/Mode/CMode.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/TextEncoding.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Chat/UISubChatHisWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Text/TextWrapping.h"
#include "Client/Mode/ModeMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <windows.h>
#include <mbstring.h>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "UI/Chat/ChatTarget.h"
#include "UI/Text/UITextViewer.h"

template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, std::size_t, const char* const, std::size_t) noexcept;
extern template std::string& std::string::operator+=(const char*);
template __declspec(noinline) std::string& std::string::operator=(const std::string&);
template __declspec(noinline) std::string std::string::substr(std::string::size_type, std::string::size_type) const;
template __declspec(noinline) std::string* std::_Move_unchecked<std::string*, std::string*>(std::string*, std::string*, std::string*);
template __declspec(noinline) std::map<int, UIWindow*>::map(const std::map<int, UIWindow*>&);
template __declspec(noinline) void std::map<int, UIWindow*>::_Mybase::clear() noexcept;
template __declspec(noinline) std::_Tree_unchecked_const_iterator<std::map<int, UIWindow*>::_Mybase::_Scary_val>& std::_Tree_unchecked_const_iterator<std::map<int, UIWindow*>::_Mybase::_Scary_val>::operator++() noexcept;
template __declspec(noinline) std::string::size_type std::string::find(const char, const std::string::size_type) const noexcept;


template <>
// OFFSET: 0x00943800
// FUNCTION: fn_12828
constexpr void std::vector<UIChatHisBox *,std::allocator<UIChatHisBox *> >::push_back(const value_type& _Val) {
  emplace_back(_Val);
}

template <>
// OFFSET: 0x00943240
// FUNCTION: fn_12816
inline void std::_Tree<std::_Tmap_traits<int,UIWindow *,std::less<int>,std::allocator<std::pair<int const ,UIWindow *> >,0> >::clear() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Orphan_ptr(nullptr);
  auto _Head = _Scary->_Myhead;
  _Scary->_Erase_tree(_Getal(), _Head->_Parent);
  _Head->_Parent = _Head;
  _Head->_Left = _Head;
  _Head->_Right = _Head;
  _Scary->_Mysize = 0;
}

template <>
// OFFSET: 0x009432C0
// FUNCTION: fn_12817
inline void std::_Tree<std::_Tmap_traits<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> >,0> >::clear() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Orphan_ptr(nullptr);
  auto _Head = _Scary->_Myhead;
  _Scary->_Erase_tree(_Getal(), _Head->_Parent);
  _Head->_Parent = _Head;
  _Head->_Left = _Head;
  _Head->_Right = _Head;
  _Scary->_Mysize = 0;
}

template <>
// OFFSET: 0x009435A0
// FUNCTION: fn_12824
inline auto std::_Tree<std::_Tmap_traits<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> >,0> >::find(const key_type& _Keyval) -> iterator {
  return iterator(_Find(_Keyval), _Get_scary());
}
