#pragma once
struct MiniPartyInfoEntry;
#include <xmemory>
template <>

constexpr MiniPartyInfoEntry* std::_Uninitialized_move<MiniPartyInfoEntry*, std::allocator<MiniPartyInfoEntry>>(
  MiniPartyInfoEntry* const _First, MiniPartyInfoEntry* const _Last, MiniPartyInfoEntry* _Dest, std::allocator<MiniPartyInfoEntry>& _Al
);

#include <string>
template <>

constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >::size_type std::basic_string<char,std::char_traits<char>,std::allocator<char> >::find(const basic_string& _Right, const size_type _Off) const noexcept;

#include <vector>
struct MiniPartyInfoEntry;
template <>
constexpr void std::vector<MiniPartyInfoEntry,std::allocator<MiniPartyInfoEntry> >::_Destroy(pointer _First, pointer _Last);
#include <list>

#include <cstddef>
#include <string>
#include <vector>
#include "Contents/Messenger/MessengerMember.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Input/Mouse.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Render/Renderer.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Lists/UIScrollBar.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/World/World.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Render/Text/TextContext.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Window/WindowBorder.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Utility/Text/FormatString.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Text/UIStaticText.h"
#include "File/ShortcutFilename.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Buttons/UIRadioBtn.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/WindowBorder.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Utility/Text/FormatString.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Client/Mode/CMode.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Party/UIPartySettingWnd.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <timeapi.h>
#include "Client/Mode/ModeDragState.h"
#include "UI/Buttons/ButtonState.h"

template <>


template <>

// OFFSET: 0x00739680
// FUNCTION: fn_07691
constexpr auto std::vector<MiniPartyInfoEntry,std::allocator<MiniPartyInfoEntry> >::_Emplace_reallocate<MiniPartyInfoEntry>(const pointer _Whereptr, MiniPartyInfoEntry&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<MiniPartyInfoEntry>(_Val0));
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

// OFFSET: 0x0073FEF0
// FUNCTION: fn_07724
constexpr void std::vector<MiniPartyInfoEntry,std::allocator<MiniPartyInfoEntry> >::push_back(value_type&& _Val) {
  emplace_back(std::move(_Val));
}

extern template std::string::basic_string(const std::string&);
extern template std::vector<unsigned char>::vector(std::size_t, const unsigned char&, const std::allocator<unsigned char>&);
template __declspec(noinline) std::vector<unsigned char>::vector(const std::size_t, const unsigned char&, const std::allocator<unsigned char>&);
template __declspec(noinline) std::vector<unsigned char>::vector(const std::vector<unsigned char>&);


// OFFSET: 0x00739F60
// FUNCTION: fn_07699
template <>
constexpr std::vector<MiniPartyInfoEntry, std::allocator<MiniPartyInfoEntry>>::~vector() noexcept {
  this->_Tidy();
}

template <>

template <>

// OFFSET: 0x007398E0
// FUNCTION: fn_07692
inline void std::_List_node<MessengerMember,void *>::_Free_non_head<std::allocator<std::_List_node<MessengerMember,void *> > >(std::allocator<std::_List_node<MessengerMember,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>

// OFFSET: 0x0073FFA0
// FUNCTION: fn_07725
constexpr auto std::vector<MiniPartyInfoEntry,std::allocator<MiniPartyInfoEntry> >::size() const noexcept -> size_type {
  auto& _My_data = _Mypair._Myval2;
  return static_cast<size_type>(_My_data._Mylast - _My_data._Myfirst);
}

template <>

// OFFSET: 0x0073FDF0
// FUNCTION: fn_07720
constexpr void std::vector<MiniPartyInfoEntry,std::allocator<MiniPartyInfoEntry> >::_Destroy(pointer _First, pointer _Last) {
  std::_Destroy_range(_First, _Last, _Getal());
}

template <>

// OFFSET: 0x0073FEB0
// FUNCTION: fn_07723
constexpr std::basic_string<char,std::char_traits<char>,std::allocator<char> >::size_type std::basic_string<char,std::char_traits<char>,std::allocator<char> >::find(const basic_string& _Right, const size_type _Off) const noexcept {
  return static_cast<size_type>(std::_Traits_find<std::char_traits<char>>(_Mypair._Myval2._Myptr(), _Mypair._Myval2._Mysize, _Off,
    _Right._Mypair._Myval2._Myptr(), _Right._Mypair._Myval2._Mysize));
}

template <>

// OFFSET: 0x00739960
// FUNCTION: fn_07693
constexpr MiniPartyInfoEntry* std::_Uninitialized_move<MiniPartyInfoEntry*,std::allocator<MiniPartyInfoEntry> >(
  MiniPartyInfoEntry* const _First, MiniPartyInfoEntry* const _Last, MiniPartyInfoEntry* _Dest, std::allocator<MiniPartyInfoEntry>& _Al) {
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  std::_Uninitialized_backout_al<std::allocator<MiniPartyInfoEntry>> _Backout{_Dest, _Al};
  for (; _UFirst != _ULast; ++_UFirst) {
    _Backout._Emplace_back(std::move(*_UFirst));
  }

  return _Backout._Release();
}
