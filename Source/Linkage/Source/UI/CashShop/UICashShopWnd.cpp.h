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

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template __declspec(noinline) char* std::allocator<char>::allocate(const std::size_t);
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template void std::_Destroy_range<std::allocator<std::pair<std::string, std::string>>>(
  std::pair<std::string, std::string>*, std::pair<std::string, std::string>* const, std::allocator<std::pair<std::string, std::string>>&
) noexcept;

// OFFSET: 0x007CDA00
// FUNCTION: fn_09515
template <>
std::_Tree<std::_Tmap_traits<int, UIWindow *, std::less<int>, std::allocator<std::pair<int const, UIWindow *>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x007CDB20
// FUNCTION: fn_09516
template <>
std::list<ITEM_INFO, std::allocator<ITEM_INFO>>::~list() noexcept {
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
