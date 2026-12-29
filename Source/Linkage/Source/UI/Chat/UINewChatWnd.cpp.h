#pragma once

#include "UI/Chat/UINewChatWnd.h"
#include "Client/Session/Session.h"
#include "UI/Window/UIResizer.h"

template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, std::size_t, const char* const, std::size_t) noexcept;
extern template std::string& std::string::operator+=(const char*);
extern template std::string& std::string::operator=(const std::string&);
extern template std::string std::string::substr(std::string::size_type, std::string::size_type) const;
extern template std::string* std::_Move_unchecked<std::string*, std::string*>(std::string*, std::string*, std::string*);
extern template std::map<int, UIWindow*>::map(const std::map<int, UIWindow*>&);
extern template void std::map<int, UIWindow*>::_Mybase::clear() noexcept;
extern template std::_Tree_unchecked_const_iterator<std::map<int, UIWindow*>::_Mybase::_Scary_val>& std::_Tree_unchecked_const_iterator<std::map<int, UIWindow*>::_Mybase::_Scary_val>::operator++() noexcept;
extern template std::string::size_type std::string::find(const char, const std::string::size_type) const noexcept;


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
