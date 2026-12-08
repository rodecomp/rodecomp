#pragma once

#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/Window/UIEnums.h"
#include "Script/LuaScript.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Render/Primitives/AlphaRectangle.h"
#include "Render/Renderer.h"
#include "Render/Projection/ScreenGeometry.h"
#include "Render/Projection/ScreenRectangle.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Text/ColoredText.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Client/Replay/Replay.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "Resource/MSGSTRINGID.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <vector>
#include "Client/Mode/CGameMode.h"

extern template void std::string::resize(size_type, char);
template __declspec(noinline) std::vector<std::string>& std::map<std::string, std::vector<std::string>>::operator[](const std::string&);
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template std::string* std::vector<std::string>::_Ucopy<std::string*>(std::string*, std::string*, std::string*);

// OFFSET: 0x0090FAE0
// FUNCTION: fn_12486
template <>
template <>
inline void std::_List_node<WorldViewRecord,void *>::_Free_non_head<std::allocator<std::_List_node<WorldViewRecord,void *> > >(std::allocator<std::_List_node<WorldViewRecord,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
// OFFSET: 0x006FA8A0
// FUNCTION: fn_06893
constexpr void std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::push_back(value_type&& _Val) {
  emplace_back(std::move(_Val));
}

template <>
template <>
// OFFSET: 0x0090EB30
// FUNCTION: fn_12464
constexpr auto std::vector<RoMapMarker,std::allocator<RoMapMarker> >::_Emplace_reallocate<RoMapMarker const &>(const pointer _Whereptr, RoMapMarker const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<RoMapMarker const &>(_Val));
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
// OFFSET: 0x009432F0
// FUNCTION: fn_12818
constexpr void std::vector<RoMapMarker,std::allocator<RoMapMarker> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  _My_data._Orphan_all();
  _Destroy(_Myfirst, _Mylast);
  _Mylast = _Myfirst;
}
