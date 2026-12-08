#pragma once

#include <string>
#include <vector>
#include "UI/Enchant/EnchantUI.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Items/EnchantMgr.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UIRadioButton.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Text/UIStaticTextControl.h"
#include "Utility/Cipher/XorBytes.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <iterator>
#include <new>

#include <functional>
#include <map>

template <>
// OFFSET: 0x009F8780
// FUNCTION: fn_14780
inline std::function<void __cdecl(EnchantUI::CUIEnchantItem *,EnchantUI::CEnchantItemData const &)> & std::function<void __cdecl(EnchantUI::CUIEnchantItem *,EnchantUI::CEnchantItemData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009F8830
// FUNCTION: fn_14781
inline std::function<void __cdecl(EnchantUI::CUITargetItem *,ITEM_INFO const &)> & std::function<void __cdecl(EnchantUI::CUITargetItem *,ITEM_INFO const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009F88E0
// FUNCTION: fn_14782
inline EnchantUI::CUISlot * & std::map<int,EnchantUI::CUISlot *,std::less<int>,std::allocator<std::pair<int const ,EnchantUI::CUISlot *> > >::operator[](int && _Keyval) {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

template <>
// OFFSET: 0x00A04900
// FUNCTION: fn_14959
inline EnchantUI::CUISlot * & std::map<int,EnchantUI::CUISlot *,std::less<int>,std::allocator<std::pair<int const ,EnchantUI::CUISlot *> > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

extern template char* std::_UIntegral_to_buff<char, unsigned int>(char*, unsigned int);
extern template std::vector<int>::~vector();
template __declspec(noinline) std::map<int, EnchantPerfectInfo>::iterator std::map<int, EnchantPerfectInfo>::_Mybase::find(const int&);
template __declspec(noinline) std::map<int, std::map<int, EnchantPerfectInfo>>::iterator std::map<int, std::map<int, EnchantPerfectInfo>>::_Mybase::find(
    const int&);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::OnCreate(int, int);
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::OnCreate(int, int);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::Paint();
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::Paint();
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::OnWheel(int);
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::OnWheel(int);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::OnScroll(int);
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::OnScroll(int);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::ClearItems();
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::ClearItems();
template __declspec(noinline) int CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::AddData(const EnchantUI::CEnchantItemData&, bool);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::ClearData();
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::UpdateScrollBar();

// OFFSET: 0x009F7D40
// FUNCTION: fn_14776
template <>
constexpr std::vector<EnchantUI::CUIEnchantItem *, std::allocator<EnchantUI::CUIEnchantItem *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009F7DD0
// FUNCTION: fn_14777
template <>
constexpr std::vector<EnchantUI::CUITargetItem *, std::allocator<EnchantUI::CUITargetItem *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00A04A10
// FUNCTION: fn_14960
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,int>>>,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,int>>>,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<int const,int>>>::_Min(_Ptr->_Right);
  }

  return *this;
}

template <>
// OFFSET: 0x00A04A70
// FUNCTION: fn_14961
inline std::_Tree_unchecked_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,EnchantPerfectInfo> > > >& std::_Tree_unchecked_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,EnchantPerfectInfo> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

template <>
// OFFSET: 0x00A04AD0
// FUNCTION: fn_14962
inline std::_Tree_unchecked_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,unsigned __int64> > > >& std::_Tree_unchecked_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,unsigned __int64> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}
