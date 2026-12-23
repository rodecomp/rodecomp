#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "Contents/Items/ItemNaming.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Items/ItemInfo.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Items/ItemId.h"
#include "Client/Session/Session.h"
#include "Client/Input/InputCharset.h"
#include "File/File.h"
#include "Contents/Items/ItemDescription.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include <cstdlib>
#include <cstring>
#include <list>

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template std::vector<int>::vector(const std::vector<int>&);
using ItemCardNameTree = std::_Tree<std::_Tmap_traits<int, ItemCardName, std::less<int>, std::allocator<std::pair<const int, ItemCardName>>, false>>;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const int, ItemCardName>, void*>*> ItemCardNameTree::_Find_lower_bound<int>(const int&) const;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) void std::list<int>::push_back(const int&);
template std::vector<int>::~vector() noexcept;
template std::list<ITEM_INFO>::iterator std::list<ITEM_INFO>::erase(std::list<ITEM_INFO>::const_iterator) noexcept;


template <>
// OFFSET: 0x006D4F20
// FUNCTION: fn_06565
inline std::list<int,std::allocator<int> >::~list() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x006DA290
// FUNCTION: fn_06622
inline void std::list<int,std::allocator<int> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x006D4870
// FUNCTION: fn_52514
constexpr std::_Alloc_construct_ptr<std::allocator<std::_List_node<int, void*>>>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}
