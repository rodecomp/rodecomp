#pragma once

#include <cstddef>
#include <string>
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/CashShop/UICashShopWnd.h"
#include "UI/Window/UIEnums.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Application/Registry.h"
#include "Client/Session/Session.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/UIScrollBarVariants.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Login/UIPasswordWnd.h"
#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <utility>
#include <windows.h>
#include <shellapi.h>
#include <timeapi.h>
#include "Client/Mode/GameModeEnums.h"
#include "UI/Edit/ItemDropCountMode.h"
#include <vector>

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template __declspec(noinline) char* std::allocator<char>::allocate(const std::size_t);
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) void std::_Destroy_range<std::allocator<std::pair<std::string, std::string>>>(
  std::pair<std::string, std::string>*, std::pair<std::string, std::string>* const, std::allocator<std::pair<std::string, std::string>>&
) noexcept;

// OFFSET: 0x007CDA00
// FUNCTION: fn_09515
template <>
inline std::_Tree<std::_Tmap_traits<int, UIWindow *, std::less<int>, std::allocator<std::pair<int const, UIWindow *>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x007CDB20
// FUNCTION: fn_09516
template <>
inline std::list<ITEM_INFO, std::allocator<ITEM_INFO>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x007CDBD0
// FUNCTION: fn_09517
template <>
constexpr std::vector<UIWindow *, std::allocator<UIWindow *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x007CDCF0
// FUNCTION: fn_09519
template <>
constexpr std::vector<UICashShopWnd_Item *, std::allocator<UICashShopWnd_Item *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x007D3B90
// FUNCTION: fn_09569
inline constexpr void std::vector<ITEM_INFO,std::allocator<ITEM_INFO>>::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  _My_data._Orphan_all();
  _Destroy(_Myfirst, _Mylast);
  _Mylast = _Myfirst;
}

template <>
// OFFSET: 0x007CE0B0
// FUNCTION: fn_09522
inline std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,UIWindow *> > > >& std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,UIWindow *> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

// OFFSET: 0x007CD560
// FUNCTION: fn_09510
template <>
template <>
inline void std::_List_node<ITEM_INFO,void *>::_Free_non_head<std::allocator<std::_List_node<ITEM_INFO,void *> > >(std::allocator<std::_List_node<ITEM_INFO,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x007CCF30
// FUNCTION: fn_09505
constexpr auto std::vector<UIWindow *,std::allocator<UIWindow *> >::_Emplace_reallocate<UIBmpRadioBtn * &>(const pointer _Whereptr, UIBmpRadioBtn * & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIBmpRadioBtn * &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
template <>
// OFFSET: 0x007CD100
// FUNCTION: fn_09506
constexpr auto std::vector<UICashShopWnd_CartItem *,std::allocator<UICashShopWnd_CartItem *> >::_Emplace_reallocate<UICashShopWnd_CartItem * const &>(const pointer _Whereptr, UICashShopWnd_CartItem * const & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UICashShopWnd_CartItem * const &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
// OFFSET: 0x007CDD80
// FUNCTION: fn_09520
constexpr std::vector<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x007D3C70
// FUNCTION: fn_09573
inline auto std::list<ITEM_INFO,std::allocator<ITEM_INFO> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
template <>
// OFFSET: 0x007CD2D0
// FUNCTION: fn_09507
constexpr auto std::vector<UICashShopWnd_Item *,std::allocator<UICashShopWnd_Item *> >::_Emplace_reallocate<UICashShopWnd_Item * const &>(const pointer _Whereptr, UICashShopWnd_Item * const & _Val0) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UICashShopWnd_Item * const &>(_Val0));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
// OFFSET: 0x007D3B70
// FUNCTION: fn_09568
inline void std::list<ITEM_INFO,std::allocator<ITEM_INFO> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}
template __forceinline std::basic_string<char>::~basic_string();
