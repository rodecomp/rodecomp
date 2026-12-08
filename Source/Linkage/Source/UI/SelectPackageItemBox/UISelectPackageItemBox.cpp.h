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

// OFFSET: 0x00A6F380
// FUNCTION: fn_16770
template <>
template <>
inline void std::_List_node<SelectPackageItemBox::CTabInfoData,void *>::_Free_non_head<std::allocator<std::_List_node<SelectPackageItemBox::CTabInfoData,void *> > >(std::allocator<std::_List_node<SelectPackageItemBox::CTabInfoData,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}
