#pragma once

#include <map>
#include <xtree>
#include "UI/Window/WindowId.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Device/DisplayMode.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Render/Device/DeviceSelection.h"
#include "Render/Renderer.h"
#include "Render/Textures/TextureCache.h"
#include "Render/Device/RenderAdapter.h"
#include "Render/Device/RenderBackends.h"
#include "Resource/ResourcePreload.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIRadioButton.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "UI/Lists/UIDropDownBox.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowBorder.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/StringUtil.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iterator>
#include <list>
#include <string>
#include <vector>

template <>
// OFFSET: 0x00A1B0E0
// FUNCTION: fn_15361
inline std::function<void __cdecl(GameSettingsUI::CUIComboItem *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &)> & std::function<void __cdecl(GameSettingsUI::CUIComboItem *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x00A1B190
// FUNCTION: fn_15362
inline std::function<void __cdecl(GameSettingsUI::CUIOptionItem *,TALKTYPE const &)> & std::function<void __cdecl(GameSettingsUI::CUIOptionItem *,TALKTYPE const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template __declspec(noinline) std::list<RenderAdapter>::~list() noexcept;
template __declspec(noinline) std::list<DisplayMode>::~list() noexcept;
template __declspec(noinline) std::list<RenderBackend>::~list() noexcept;
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::Paint();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderBackend>::Paint();
template void CUIComboBox<GameSettingsUI::CUIComboItem, DisplayMode>::Paint();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapter>::Paint();
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapter>::Selected() const;
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, DisplayMode>::Selected() const;
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, RenderBackend>::Selected() const;
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::Selected() const;
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapter>::UpdateListHeight();
template void CUIComboBox<GameSettingsUI::CUIComboItem, DisplayMode>::UpdateListHeight();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderBackend>::UpdateListHeight();
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::UpdateListHeight();
template int CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::AddItem(const std::string& value, bool refresh);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapter>::Create(int width, int itemHeight, int visibleItems);
template void CUIComboBox<GameSettingsUI::CUIComboItem, DisplayMode>::Create(int width, int itemHeight, int visibleItems);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderBackend>::Create(int width, int itemHeight, int visibleItems);
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::Create(int width, int itemHeight, int visibleItems);

// OFFSET: 0x00A1AD60
// FUNCTION: fn_15356
template <>
constexpr std::vector<GameSettingsUI::CUIComboItem *, std::allocator<GameSettingsUI::CUIComboItem *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A1ADF0
// FUNCTION: fn_15357
template <>
constexpr std::vector<GameSettingsUI::CUIOptionItem *, std::allocator<GameSettingsUI::CUIOptionItem *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00A3C230
// FUNCTION: fn_15883
void std::_List_node<RenderAdapter,void *>::_Free_non_head<std::allocator<std::_List_node<RenderAdapter,void *> > >(std::allocator<std::_List_node<RenderAdapter,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x00A3C2B0
// FUNCTION: fn_15884
void std::_List_node<DisplayMode,void *>::_Free_non_head<std::allocator<std::_List_node<DisplayMode,void *> > >(std::allocator<std::_List_node<DisplayMode,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x00A3C320
// FUNCTION: fn_15885
void std::_List_node<RenderBackend,void *>::_Free_non_head<std::allocator<std::_List_node<RenderBackend,void *> > >(std::allocator<std::_List_node<RenderBackend,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00A3C1E0
// FUNCTION: fn_15882
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<enum TALKTYPE,int,std::less<enum TALKTYPE>,std::allocator<std::pair<enum TALKTYPE const ,int> >,0> >::_Find_lower_bound<enum TALKTYPE>(const enum TALKTYPE& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<enum TALKTYPE,int,std::less<enum TALKTYPE>,std::allocator<std::pair<enum TALKTYPE const ,int> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
      _Result._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Result._Location._Child = std::_Tree_child::_Left;
      _Result._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }

  return _Result;
}
