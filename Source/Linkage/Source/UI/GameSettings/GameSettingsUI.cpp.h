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
#include "Network/Packets/NoticeEnums.h"

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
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

template __declspec(noinline) void CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::SelectItem(CUIListItem*);
template __declspec(noinline) void CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::SelectItem(CUIListItem*);
template __declspec(noinline) void CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderSystemInfo>::SelectItem(CUIListItem*);
template __declspec(noinline) void CUIListBoxEx<GameSettingsUI::CUIComboItem, std::string>::SelectItem(CUIListItem*);
template __declspec(noinline) std::list<RenderAdapterInfo>::~list() noexcept;
template __declspec(noinline) std::list<RenderResolutionInfo>::~list() noexcept;
template __declspec(noinline) std::list<RenderSystemInfo>::~list() noexcept;
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::Paint();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderSystemInfo>::Paint();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::Paint();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::Paint();
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::Selected() const;
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::Selected() const;
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, RenderSystemInfo>::Selected() const;
template unsigned int CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::Selected() const;
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::UpdateListHeight();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::UpdateListHeight();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderSystemInfo>::UpdateListHeight();
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::UpdateListHeight();
template int CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::AddItem(const std::string& value, bool refresh);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::Create(int width, int itemHeight, int visibleItems);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::Create(int width, int itemHeight, int visibleItems);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderSystemInfo>::Create(int width, int itemHeight, int visibleItems);
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::Create(int width, int itemHeight, int visibleItems);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::OnListSelect(GameSettingsUI::CUIComboItem*, const RenderAdapterInfo&);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::OnListSelect(GameSettingsUI::CUIComboItem*, const RenderResolutionInfo&);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderSystemInfo>::OnListSelect(GameSettingsUI::CUIComboItem*, const RenderSystemInfo&);
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::OnListSelect(GameSettingsUI::CUIComboItem*, const std::string&);
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::ToggleDropDown();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::ToggleDropDown();
template void CUIComboBox<GameSettingsUI::CUIComboItem, RenderSystemInfo>::ToggleDropDown();
template void CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::ToggleDropDown();
template bool CUIComboBox<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::SelectIndex(int index);
template bool CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::SelectIndex(int index);
template bool CUIComboBox<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::SelectIndex(int index);
template bool CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::SelectIndex(int index);
template bool CUIComboBox<GameSettingsUI::CUIComboItem, RenderSystemInfo>::SelectIndex(int index);
template bool CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderSystemInfo>::SelectIndex(int index);
template bool CUIComboBox<GameSettingsUI::CUIComboItem, std::string>::SelectIndex(int index);
template bool CUIListBoxEx<GameSettingsUI::CUIComboItem, std::string>::SelectIndex(int index);
template int CUIListBoxEx<GameSettingsUI::CUIOptionItem, TALKTYPE>::AddData(const TALKTYPE& value, bool refresh);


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

// INLINED
template <class Allocator, class Node>
static __forceinline void FreeSettingsListNodes(Allocator& _Al, Node* _Head) noexcept {
  _Head->_Prev->_Next = nullptr;
  auto _Pnode = _Head->_Next;
  for (Node* _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    Node::_Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x00A3C230
// FUNCTION: fn_15883
__declspec(noinline) void std::_List_node<RenderAdapterInfo,void *>::_Free_non_head<std::allocator<std::_List_node<RenderAdapterInfo,void *> > >(std::allocator<std::_List_node<RenderAdapterInfo,void *> > & _Al, _Nodeptr _Head) noexcept {
  FreeSettingsListNodes(_Al, _Head);
}

template <>
template <>
// OFFSET: 0x00A3C2B0
// FUNCTION: fn_15884
__declspec(noinline) void std::_List_node<RenderResolutionInfo,void *>::_Free_non_head<std::allocator<std::_List_node<RenderResolutionInfo,void *> > >(std::allocator<std::_List_node<RenderResolutionInfo,void *> > & _Al, _Nodeptr _Head) noexcept {
  FreeSettingsListNodes(_Al, _Head);
}

template <>
template <>
// OFFSET: 0x00A3C320
// FUNCTION: fn_15885
__declspec(noinline) void std::_List_node<RenderSystemInfo,void *>::_Free_non_head<std::allocator<std::_List_node<RenderSystemInfo,void *> > >(std::allocator<std::_List_node<RenderSystemInfo,void *> > & _Al, _Nodeptr _Head) noexcept {
  FreeSettingsListNodes(_Al, _Head);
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

template <>
template <>
// OFFSET: 0x00A18BC0
// FUNCTION: fn_15309
constexpr auto std::vector<GameSettingsUI::CUIListPage *,std::allocator<GameSettingsUI::CUIListPage *> >::_Emplace_reallocate<GameSettingsUI::CUIListPage * const &>(const pointer _Whereptr, GameSettingsUI::CUIListPage * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<GameSettingsUI::CUIListPage * const &>(_Val));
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
// OFFSET: 0x00A18F40
// FUNCTION: fn_15311
constexpr void std::vector<GameSettingsUI::CUIOptionItem *,std::allocator<GameSettingsUI::CUIOptionItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x00A3BEF0
// FUNCTION: fn_15879
constexpr void std::vector<GameSettingsUI::CUIComboItem *,std::allocator<GameSettingsUI::CUIComboItem *> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

// OFFSET: 0x00A192E0
// FUNCTION: fn_15339
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIComboItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIComboItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIComboItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIComboItem *>>> _Last) {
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

// OFFSET: 0x00A19340
// FUNCTION: fn_15340
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIOptionItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIOptionItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIOptionItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<GameSettingsUI::CUIOptionItem *>>> _Last) {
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
template <>
// OFFSET: 0x00A18D90
// FUNCTION: fn_15310
constexpr void std::vector<GameSettingsUI::CUIComboItem *,std::allocator<GameSettingsUI::CUIComboItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x00A1ABA0
// FUNCTION: fn_15353
inline std::list<RenderAdapterInfo,std::allocator<RenderAdapterInfo> >::~list() noexcept {
  auto& _Al = this->_Getal();
  auto& _My_data = this->_Mypair._Myval2;
  _My_data._Orphan_all();
  FreeSettingsListNodes(_Al, _My_data._Myhead);
  _Node::_Freenode0(_Al, _My_data._Myhead);
}

template <>
// OFFSET: 0x00A1AC40
// FUNCTION: fn_15354
inline std::list<RenderResolutionInfo,std::allocator<RenderResolutionInfo> >::~list() noexcept {
  auto& _Al = this->_Getal();
  auto& _My_data = this->_Mypair._Myval2;
  _My_data._Orphan_all();
  FreeSettingsListNodes(_Al, _My_data._Myhead);
  _Node::_Freenode0(_Al, _My_data._Myhead);
}

template <>
// OFFSET: 0x00A1ACD0
// FUNCTION: fn_15355
inline std::list<RenderSystemInfo,std::allocator<RenderSystemInfo> >::~list() noexcept {
  auto& _Al = this->_Getal();
  auto& _My_data = this->_Mypair._Myval2;
  _My_data._Orphan_all();
  FreeSettingsListNodes(_Al, _My_data._Myhead);
  _Node::_Freenode0(_Al, _My_data._Myhead);
}

template <>
// OFFSET: 0x00A1AED0
// FUNCTION: fn_15358
inline std::function<void __cdecl(GameSettingsUI::CUIComboItem *,RenderAdapterInfo const &)> & std::function<void __cdecl(GameSettingsUI::CUIComboItem *,RenderAdapterInfo const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x00A1AF80
// FUNCTION: fn_15359
inline std::function<void __cdecl(GameSettingsUI::CUIComboItem *,RenderResolutionInfo const &)> & std::function<void __cdecl(GameSettingsUI::CUIComboItem *,RenderResolutionInfo const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x00A1B030
// FUNCTION: fn_15360
inline std::function<void __cdecl(GameSettingsUI::CUIComboItem *,RenderSystemInfo const &)> & std::function<void __cdecl(GameSettingsUI::CUIComboItem *,RenderSystemInfo const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x00A3B2C0
// FUNCTION: fn_15798
inline void std::_Func_class<void,GameSettingsUI::CUIComboItem *,RenderAdapterInfo const &>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x00A3B420
// FUNCTION: fn_15799
inline void std::_Func_class<void,GameSettingsUI::CUIComboItem *,RenderResolutionInfo const &>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x00A3B580
// FUNCTION: fn_15800
inline void std::_Func_class<void,GameSettingsUI::CUIComboItem *,RenderSystemInfo const &>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x00A3B6E0
// FUNCTION: fn_15801
inline void std::_Func_class<void,GameSettingsUI::CUIComboItem *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x00A3B840
// FUNCTION: fn_15802
inline void std::_Func_class<void,GameSettingsUI::CUIOptionItem *,enum TALKTYPE const &>::_Swap(_Func_class& _Right) noexcept {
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

template void CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderAdapterInfo>::ClearItems();
template void CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderResolutionInfo>::ClearItems();
template void CUIListBoxEx<GameSettingsUI::CUIComboItem, RenderSystemInfo>::ClearItems();
template void CUIListBoxEx<GameSettingsUI::CUIComboItem, std::string>::ClearItems();
template void CUIListBoxEx<GameSettingsUI::CUIOptionItem, TALKTYPE>::ClearItems();
