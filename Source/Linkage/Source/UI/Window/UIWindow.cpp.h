#pragma once

#include <cstddef>
#include <string>
#include <vector>
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Client/Input/Mouse.h"
#include "UI/Window/UIEnums.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CMode.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "File/FileEnumeration.h"
#include "Contents/World/World.h"
#include "Contents/Actors/Pc.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Input/Language.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Replay/Replay.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeEvents.h"
#include "Network/TextEncoding.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Text/TextContext.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/BitmapImage.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Navigation/UIListBoxNaviSearch.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Navigation/UIScrollBarNavi.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/PixelTextWrapping.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UIPrivateAirplaneWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/InputFocus.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Window/WindowPolicy.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Map/PrivateAirplaneMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <atlconv.h>
#include <bit>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <mbstring.h>
#include <functional>
#include <set>
#include <span>
#include <windows.h>
#include <timeapi.h>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template std::vector<std::string>::~vector();
template std::_Tree_find_result<std::_Tree_node<UIWindow*, void*>*>
std::_Tree<std::_Tset_traits<UIWindow*, std::less<UIWindow*>, std::allocator<UIWindow*>, false>>::_Find_lower_bound<UIWindow*>(UIWindow* const&) const;
template __declspec(noinline) void std::vector<bool>::push_back(const bool&);
template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;


// OFFSET: 0x00A79CC0
// FUNCTION: fn_16915
template <>
inline std::list<UIWindow *, std::allocator<UIWindow *>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A79D30
// FUNCTION: fn_16916
template <>
constexpr std::vector<RenderPrimitive *, std::allocator<RenderPrimitive *>>::~vector() noexcept {
  this->_Tidy();
}

#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Input/Mouse.h"
#include "UI/Window/UIEnums.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CMode.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "File/FileEnumeration.h"
#include "Contents/World/World.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/Pc.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Input/Language.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Replay/Replay.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeEvents.h"
#include "Network/TextEncoding.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Text/TextContext.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/BitmapImage.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Navigation/UIListBoxNaviSearch.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Navigation/UIScrollBarNavi.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/PixelTextWrapping.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Layout/WindowCoordinates.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UIPrivateAirplaneWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/InputFocus.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Window/WindowPolicy.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Map/PrivateAirplaneMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <atlconv.h>
#include <bit>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <mbstring.h>
#include <functional>
#include <set>
#include <span>
#include <string>
#include <windows.h>
#include <timeapi.h>

template <>
// OFFSET: 0x005CA1F0
// FUNCTION: fn_03641
constexpr void std::vector<CActRes*>::_Tidy() noexcept {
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
// OFFSET: 0x005CA280
// FUNCTION: fn_03642
constexpr void std::vector<CSprRes*>::_Tidy() noexcept {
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
// OFFSET: 0x005C2B00
// FUNCTION: fn_03540
constexpr std::vector<CActRes *,std::allocator<CActRes *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x005C2B10
// FUNCTION: fn_03541
constexpr std::vector<CSprRes *,std::allocator<CSprRes *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x005C2A80
// FUNCTION: fn_03539
inline std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::~list() noexcept {
  this->_Tidy();
}

template __declspec(noinline) void std::vector<unsigned char>::_Buy_raw(size_type);
