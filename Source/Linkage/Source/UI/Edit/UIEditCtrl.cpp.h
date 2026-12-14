#pragma once
#include <string>
#include <xmemory>
template <>
template <>
constexpr void std::_Default_allocator_traits<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>::construct<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >&, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Ptr, std::basic_string<char,std::char_traits<char>,std::allocator<char> >&& _Args);
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >* std::_Uninitialized_move<std::basic_string<char,std::char_traits<char>,std::allocator<char> >*,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _First, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Last, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* _Dest, std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >& _Al);

#include <string>
template <>
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::assign(const size_type _Count, const char _Ch);
class UIItemTagButton;
#include <xmemory>
template <>
constexpr void std::allocator<UIItemTagButton *>::deallocate(UIItemTagButton ** const _Ptr, const size_t _Count);

#include <string>
#include <vector>
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/ItemFilterEnums.h"
#include "UI/Edit/ItemDropCountMode.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Contents/Items/ItemId.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Render/Text/FontCache.h"
#include "Contents/Items/ItemType.h"
#include "Client/Input/InputCharset.h"
#include "Client/Input/Language.h"
#include "Client/Input/Mouse.h"
#include "Client/Replay/Replay.h"
#include "File/File.h"
#include "Network/TextEncoding.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Text/TextContext.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "UI/Layout/SnapMgr.h"
#include "Contents/Skin/SkinMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Bitmap/BitmapImage.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Contents/Items/ItemDescriptionCopy.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Shop/ItemDrawing.h"
#include "Utility/Text/FormatString.h"
#include "UI/Window/InputFocus.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Render/Renderer.h"
#include "Render/Projection/ScreenRectangle.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Render/Textures/SpritePixels.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UIBmpTextButton2.h"
#include "UI/Buttons/UINaviLinkButton.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Buttons/UITextureButton.h"
#include "UI/Items/UIItemPurchaseWnd.h"
#include "UI/Items/UIParaItemShopWnd.h"
#include "UI/Items/UIItemSellWnd.h"
#include "UI/Items/UIItemSellWnd2.h"
#include "UI/Items/UIItemShopWnd.h"
#include "UI/Items/UIItemShopWnd2.h"
#include "UI/Items/UIItemStoreFindWnd.h"
#include "UI/Items/UIItemStoreSubWnd.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Items/UIItemWnd.h"
#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantItemPurchaseWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"
#include "UI/Shop/UIMerchantItemWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Shop/UINoticeMessageBox_LockSellItem.h"
#include "UI/Skill/UISkillListWnd.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UITab.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Login/UIPasswordWnd.h"
#include "Client/Session/Session.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "UI/Shop/UIMerchantItemPurchaseMSGWnd.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Shop/PriceCommission.h"
#include "UI/Shop/PriceColor.h"
#include "Utility/Text/GroupedInteger.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "UI/Edit/ItemTagRetirement.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Contents/Tables/TipBoxTitles.h"
#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <list>
#include <mbstring.h>
#include <map>
#include <string_view>
#include <windows.h>
#include <timeapi.h>
#include "Contents/Items/ItemLink.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Shop/UIBartermarketWnd.h"
#include "UI/Edit/UIEditPaint.inl"
#include "Resource/MSGSTRINGID.h"
#include "UI/Edit/UIEditCtrlHelpers.h"
#include "UI/Edit/UICandidateWnd.h"
#include "UI/Items/UIMakeTargetProcessWnd.h"

extern template std::vector<const char*>::vector(const std::vector<const char*>&);
extern template std::string std::operator+(const char* const, const std::string&);
extern template std::string std::operator+(const std::string&, const std::string&);
extern template void std::vector<unsigned char>::_Tidy() noexcept;
template __declspec(noinline) std::_List_node<std::vector<UIItemTagButton*>, void*>* std::allocator<std::_List_node<std::vector<UIItemTagButton*>, void*>>::allocate(const std::size_t);
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;

class UIItemTagButton;

template <>
// OFFSET: 0x004F9620
// FUNCTION: fn_00582
constexpr void std::vector<unsigned int,std::allocator<unsigned int>>::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
// OFFSET: 0x0086A7E0
// FUNCTION: fn_10981
constexpr void std::vector<UIItemTagButton*,std::allocator<UIItemTagButton*>>::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
template <>
// OFFSET: 0x0084DCA0
// FUNCTION: fn_10637
constexpr auto std::vector<UIItemTagButton *,std::allocator<UIItemTagButton *> >::_Emplace_reallocate<UIItemTagButton * const &>(const pointer _Whereptr, UIItemTagButton * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIItemTagButton * const &>(_Val));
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
// OFFSET: 0x0086AD30
// FUNCTION: fn_10997
constexpr auto std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::erase(const_iterator _Where) noexcept(std::is_nothrow_move_assignable_v<value_type>) -> iterator {
  const pointer _Whereptr = _Where._Ptr;
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;

  _Orphan_range(_Whereptr, _Mylast);
  std::_Move_unchecked(_Whereptr + 1, _Mylast, _Whereptr);
  _Alty_traits::destroy(_Getal(), std::_Unfancy(_Mylast - 1));
  --_Mylast;
  return iterator(_Whereptr, std::addressof(_My_data));
}

template <>
template <>
// OFFSET: 0x00511AB0
// FUNCTION: fn_00916
constexpr auto std::vector<unsigned int,std::allocator<unsigned int> >::_Emplace_reallocate<unsigned int>(const pointer _Whereptr, unsigned int&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<unsigned int>(_Val0));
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
// OFFSET: 0x00511DF0
// FUNCTION: fn_00918
constexpr auto std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Emplace_reallocate<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >(const pointer _Whereptr, std::basic_string<char,std::char_traits<char>,std::allocator<char> >&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(_Val0));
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
// OFFSET: 0x0084E760
// FUNCTION: fn_10645
constexpr std::vector<UIItemTagButton *,std::allocator<UIItemTagButton *> >::vector(const vector& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  auto& _My_data = _Mypair._Myval2;
  const auto& _Right_data = _Right._Mypair._Myval2;
  const pointer _Rightfirst = _Right_data._Myfirst;
  const pointer _Rightlast = _Right_data._Mylast;
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _My_data);
  if (_Rightfirst != _Rightlast) {
    _Buy_raw(static_cast<size_type>(_Rightlast - _Rightfirst));
    std::_Tidy_guard<vector> _Guard{this};
    _My_data._Mylast = _Ucopy(_Rightfirst, _Rightlast, _My_data._Myfirst);
    _Guard._Target = nullptr;
  }

  _Proxy._Release();
}

template __declspec(noinline) unsigned int* std::allocator<unsigned int>::allocate(const std::size_t);
template __forceinline std::string* std::allocator<std::string>::allocate(const std::size_t);
template __forceinline void std::vector<std::string>::_Change_array(std::string* const, const std::size_t, const std::size_t);
template __forceinline void std::vector<std::string>::_Destroy(std::string*, std::string*);


template <>
// OFFSET: 0x0086A950
// FUNCTION: fn_10988
constexpr __declspec(allocator) std::_List_node<UIWindow *,void *>* std::allocator<std::_List_node<UIWindow *,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<UIWindow *,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0086AA10
// FUNCTION: fn_10990
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >& std::basic_string<char,std::char_traits<char>,std::allocator<char> >::assign(const size_type _Count, const char _Ch) {
  if (_Count <= _Mypair._Myval2._Myres) {
    char* const _Old_ptr = _Mypair._Myval2._Myptr();
    _Mypair._Myval2._Mysize = _Count;
    std::char_traits<char>::assign(_Old_ptr, _Count, _Ch);
    std::char_traits<char>::assign(_Old_ptr[_Count], char());
    return *this;
  }

  return _Reallocate_for(
    _Count,
    [](char* const _New_ptr, const size_type _Count, const char _Ch) {
      std::char_traits<char>::assign(_New_ptr, _Count, _Ch);
      std::char_traits<char>::assign(_New_ptr[_Count], char());
    },
    _Ch);
}

template <>
// OFFSET: 0x0086ABA0
// FUNCTION: fn_10992
constexpr void std::allocator<UIItemTagButton *>::deallocate(UIItemTagButton ** const _Ptr, const size_t _Count) {
  std::_Deallocate<std::_New_alignof<UIItemTagButton *>>(_Ptr, sizeof(UIItemTagButton *) * _Count);
}

template <>
template <>
// OFFSET: 0x00513320
// FUNCTION: fn_00939
constexpr void std::_Default_allocator_traits<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>::construct<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >&, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Ptr, std::basic_string<char,std::char_traits<char>,std::allocator<char> >&& _Args) {
  ::new (std::_Voidify_iter(_Ptr)) std::basic_string<char,std::char_traits<char>,std::allocator<char> >(std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(_Args));
}

template <>
// OFFSET: 0x00512C30
// FUNCTION: fn_00933
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >* std::_Uninitialized_move<std::basic_string<char,std::char_traits<char>,std::allocator<char> >*,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _First, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* const _Last, std::basic_string<char,std::char_traits<char>,std::allocator<char> >* _Dest, std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >& _Al) {
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  std::_Uninitialized_backout_al<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >> _Backout{_Dest, _Al};
  for (; _UFirst != _ULast; ++_UFirst) {
    _Backout._Emplace_back(std::move(*_UFirst));
  }

  return _Backout._Release();
}
