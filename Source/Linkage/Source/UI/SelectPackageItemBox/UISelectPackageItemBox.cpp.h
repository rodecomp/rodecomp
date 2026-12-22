#pragma once

#include "UI/SelectPackageItemBox/SelectPackageItemBox.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Render/Renderer.h"
#include "UI/Items/UIGameItem.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <new>

#include <functional>
#include "UI/Window/UIEnums.h"
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
// OFFSET: 0x00A68E40
// FUNCTION: fn_16653
inline std::function<void __cdecl(SelectPackageItemBox::CUIItemInfo *,ITEM_INFO const &)> & std::function<void __cdecl(SelectPackageItemBox::CUIItemInfo *,ITEM_INFO const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x00A68EF0
// FUNCTION: fn_16654
inline std::function<void __cdecl(SelectPackageItemBox::CUITabInfo *,SelectPackageItemBox::CTabInfoData const &)> & std::function<void __cdecl(SelectPackageItemBox::CUITabInfo *,SelectPackageItemBox::CTabInfoData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template __declspec(noinline) std::string::basic_string(const std::string&);
template std::function<void(CUIListItem*)>&
std::function<void(CUIListItem*)>::operator=(const std::function<void(CUIListItem*)>&);
template __declspec(noinline) std::list<ITEM_INFO>::~list() noexcept;
template __declspec(noinline) std::list<SelectPackageItemBox::CTabInfoData>::~list() noexcept;


// OFFSET: 0x00A68CD0
// FUNCTION: fn_16651
template <>
constexpr std::vector<SelectPackageItemBox::CUIItemInfo *, std::allocator<SelectPackageItemBox::CUIItemInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A68D60
// FUNCTION: fn_16652
template <>
constexpr std::vector<SelectPackageItemBox::CUITabInfo *, std::allocator<SelectPackageItemBox::CUITabInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// INLINED
template <class Allocator, class Node>
static __forceinline void FreePackageListNodes(Allocator& _Al, Node* _Head) noexcept {
  _Head->_Prev->_Next = nullptr;
  auto _Pnode = _Head->_Next;
  for (Node* _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    Node::_Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00A6F380
// FUNCTION: fn_16770
template <>
template <>
__declspec(noinline) void std::_List_node<SelectPackageItemBox::CTabInfoData,void *>::_Free_non_head<std::allocator<std::_List_node<SelectPackageItemBox::CTabInfoData,void *> > >(std::allocator<std::_List_node<SelectPackageItemBox::CTabInfoData,void *> > & _Al, _Nodeptr _Head) noexcept {
  FreePackageListNodes(_Al, _Head);
}

template <>
template <>
// OFFSET: 0x00A68020
// FUNCTION: fn_16636
constexpr void std::vector<SelectPackageItemBox::CUIItemInfo *,std::allocator<SelectPackageItemBox::CUIItemInfo *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x00A681D0
// FUNCTION: fn_16637
constexpr void std::vector<SelectPackageItemBox::CUITabInfo *,std::allocator<SelectPackageItemBox::CUITabInfo *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

// OFFSET: 0x00A68420
// FUNCTION: fn_16644
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUIItemInfo *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUIItemInfo *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUIItemInfo *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUIItemInfo *>>> _Last) {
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

// OFFSET: 0x00A68480
// FUNCTION: fn_16645
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUITabInfo *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUITabInfo *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUITabInfo *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SelectPackageItemBox::CUITabInfo *>>> _Last) {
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
// OFFSET: 0x00A68C40
// FUNCTION: fn_16650
inline std::list<SelectPackageItemBox::CTabInfoData,std::allocator<SelectPackageItemBox::CTabInfoData> >::~list() noexcept {
  auto& _Al = this->_Getal();
  auto& _My_data = this->_Mypair._Myval2;
  _My_data._Orphan_all();
  FreePackageListNodes(_Al, _My_data._Myhead);
  _Node::_Freenode0(_Al, _My_data._Myhead);
}

template <>
// OFFSET: 0x00A6EF40
// FUNCTION: fn_16750
inline void std::_Func_class<void,SelectPackageItemBox::CUIItemInfo *,ITEM_INFO const &>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x00A6F0A0
// FUNCTION: fn_16751
inline void std::_Func_class<void,SelectPackageItemBox::CUITabInfo *,SelectPackageItemBox::CTabInfoData const &>::_Swap(_Func_class& _Right) noexcept {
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

template void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::ClearItems();
template void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::ClearItems();
