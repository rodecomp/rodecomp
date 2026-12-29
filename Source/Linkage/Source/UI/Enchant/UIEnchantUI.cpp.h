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

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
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
template <>
// INLINED
inline auto std::map<int, EnchantUI::CUISlot*>::_Try_emplace<int>(int&& _Keyval) -> std::pair<_Nodeptr, bool> {
  const auto _Scary0 = _Mybase::_Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc{{_Scary0->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary0->_Myhead};
  _Nodeptr _Trynode = _Loc._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Loc._Location._Parent = _Trynode;
    if (_Getcomp()(_Trynode->_Myval.first, _Keyval)) {
      _Loc._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Loc._Location._Child = std::_Tree_child::_Left;
      _Loc._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }
  if (!_Loc._Bound->_Isnil && !_Getcomp()(_Keyval, _Loc._Bound->_Myval.first)) {
    return {_Loc._Bound, false};
  }
  _Mybase::_Check_grow_by_1();
  const auto _Scary = _Mybase::_Get_scary();
  const auto _Inserted = std::_Tree_temp_node<_Alnode>(_Mybase::_Getal(), _Scary->_Myhead, std::piecewise_construct,
      std::forward_as_tuple(std::forward<int>(_Keyval)), std::forward_as_tuple())
                             ._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
}
template <>
template <>
// INLINED
inline auto std::map<int, EnchantUI::CUISlot*>::_Try_emplace<int const&>(int const& _Keyval) -> std::pair<_Nodeptr, bool> {
  const auto _Scary0 = _Mybase::_Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc{{_Scary0->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary0->_Myhead};
  _Nodeptr _Trynode = _Loc._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Loc._Location._Parent = _Trynode;
    if (_Getcomp()(_Trynode->_Myval.first, _Keyval)) {
      _Loc._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Loc._Location._Child = std::_Tree_child::_Left;
      _Loc._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }
  if (!_Loc._Bound->_Isnil && !_Getcomp()(_Keyval, _Loc._Bound->_Myval.first)) {
    return {_Loc._Bound, false};
  }
  _Mybase::_Check_grow_by_1();
  const auto _Scary = _Mybase::_Get_scary();
  const auto _Inserted = std::_Tree_temp_node<_Alnode>(_Mybase::_Getal(), _Scary->_Myhead, std::piecewise_construct,
      std::forward_as_tuple(std::forward<int const&>(_Keyval)), std::forward_as_tuple())
                             ._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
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
extern template std::map<int, EnchantPerfectInfo>::iterator std::map<int, EnchantPerfectInfo>::_Mybase::find(const int&);
template __declspec(noinline) std::map<int, EnchantPerfectUpgradeInfo>::iterator
std::map<int, EnchantPerfectUpgradeInfo>::_Mybase::find(const int&);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::OnCreate(int, int);
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::OnCreate(int, int);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::OnScroll(int);
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::OnScroll(int);
template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::ClearItems();
template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::ClearItems();
extern template int CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::AddData(const EnchantUI::CEnchantItemData&, bool);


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
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,unsigned long>>>,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,unsigned long>>>,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<int const,unsigned long>>>::_Min(_Ptr->_Right);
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

template <>
template <>
// OFFSET: 0x009F6880
// FUNCTION: fn_14756
constexpr void std::vector<EnchantUI::CUIEnchantItem *,std::allocator<EnchantUI::CUIEnchantItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, const std::_Value_init_tag& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}

template <>
template <>
// OFFSET: 0x009F6A30
// FUNCTION: fn_14757
constexpr void std::vector<EnchantUI::CUITargetItem *,std::allocator<EnchantUI::CUITargetItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, const std::_Value_init_tag& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}

// OFFSET: 0x009F6C80
// FUNCTION: fn_14764
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUITargetItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUITargetItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUITargetItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUITargetItem *>>> _Last) {
  _Adl_verify_range(_First, _Mid);
  _Adl_verify_range(_Mid, _Last);
  auto _UFirst = _Get_unwrapped(_First);
  auto _UMid = _Get_unwrapped(_Mid);
  const auto _ULast = _Get_unwrapped(_Last);
  if (_UFirst == _UMid) {
    return _Last;
  }

  if (_UMid == _ULast) {
    return _First;
  }

  std::reverse(_UFirst, _UMid);
  std::reverse(_UMid, _ULast);
  std::reverse(_UFirst, _ULast);
  _Seek_wrapped(_First, _UFirst + (_ULast - _UMid));
  return _First;
}

// OFFSET: 0x009F6CE0
// FUNCTION: fn_14765
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUIEnchantItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUIEnchantItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUIEnchantItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EnchantUI::CUIEnchantItem *>>> _Last) {
  _Adl_verify_range(_First, _Mid);
  _Adl_verify_range(_Mid, _Last);
  auto _UFirst = _Get_unwrapped(_First);
  auto _UMid = _Get_unwrapped(_Mid);
  const auto _ULast = _Get_unwrapped(_Last);
  if (_UFirst == _UMid) {
    return _Last;
  }

  if (_UMid == _ULast) {
    return _First;
  }

  std::reverse(_UFirst, _UMid);
  std::reverse(_UMid, _ULast);
  std::reverse(_UFirst, _ULast);
  _Seek_wrapped(_First, _UFirst + (_ULast - _UMid));
  return _First;
}

template <>
// OFFSET: 0x00A04000
// FUNCTION: fn_14934
inline void std::_Func_class<void,EnchantUI::CUIEnchantItem *,EnchantUI::CEnchantItemData const &>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}

template <>
// OFFSET: 0x00A04160
// FUNCTION: fn_14935
inline void std::_Func_class<void,EnchantUI::CUITargetItem *,ITEM_INFO const &>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}

extern template EnchantUI::CUIEnchantItem* CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::AddNewItem();
extern template EnchantUI::CUITargetItem* CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::AddNewItem();
