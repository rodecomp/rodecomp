#pragma once
#include <map>

#include <vector>
#include <map>

class UIString;
struct ExtendedListLine;
template <>
template <>
constexpr auto std::vector<UIString *,std::allocator<UIString *> >::_Emplace_reallocate<UIString * const &>(const pointer _Whereptr, UIString * const & _Val) -> pointer;
template <>
constexpr __declspec(allocator) UIString ** std::allocator<UIString *>::allocate(const size_t _Count);
template <>
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> >::allocate(const size_t _Count);

#include <cstddef>
#include <string>
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Replay/Replay.h"
#include "UI/Window/WindowPolicy.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Lists/UIListBox.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include <cstdio>
#include "UI/Text/UITextViewer.h"
#include "UI/Text/UIString.h"
#include "UI/Login/UIDescriptRace.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Resource/MSGSTRINGID.h"
#include <timeapi.h>

#include <map>

#include "UI/Lists/UIListBoxEx.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "Contents/Jobs/JobId.h"
#include <vector>

template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const int, ExtendedListLine>, void*>*>
std::_Tree<std::_Tmap_traits<int, ExtendedListLine, std::less<int>, std::allocator<std::pair<const int, ExtendedListLine>>, false>>::_Find_lower_bound<int>(const int&) const;

template <>
// OFFSET: 0x00872230
// FUNCTION: fn_11115
inline ExtendedListLine & std::map<int,ExtendedListLine,std::less<int>,std::allocator<std::pair<int const ,ExtendedListLine> > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

extern template std::size_t std::_Traits_find<std::char_traits<char>>(const char* const, const std::size_t, const std::size_t, const char* const, const std::size_t) noexcept;
extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template __declspec(noinline) std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template __forceinline bool std::basic_string<char>::_Equal(const char* const) const noexcept;

#include "UI/Window/WindowId.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "UI/Window/UIEnums.h"
#include "Client/Replay/Replay.h"
#include "UI/Window/WindowPolicy.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Lists/UIListBox.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include <cstdio>
#include "UI/Text/UITextViewer.h"
#include "UI/Text/UIString.h"
#include "UI/Login/UIDescriptRace.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Resource/MSGSTRINGID.h"
#include <timeapi.h>
extern template std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ExtendedListLine> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> *>,std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> * const) noexcept;

template <>
template <>
// OFFSET: 0x0086B8F0
// FUNCTION: fn_11008
constexpr auto std::vector<std::vector<UIString *,std::allocator<UIString *> >,std::allocator<std::vector<UIString *,std::allocator<UIString *> > > >::_Emplace_reallocate<std::vector<UIString *,std::allocator<UIString *> > >(const pointer _Whereptr, std::vector<UIString *,std::allocator<UIString *> >&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::vector<UIString *,std::allocator<UIString *> >>(_Val0));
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
// OFFSET: 0x0086B640
// FUNCTION: fn_11006
constexpr auto std::vector<UIString *,std::allocator<UIString *> >::_Emplace_reallocate<UIString * const &>(const pointer _Whereptr, UIString * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIString * const &>(_Val));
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
// OFFSET: 0x0089F3E0
// FUNCTION: fn_11618
constexpr __declspec(allocator) UIString ** std::allocator<UIString *>::allocate(const size_t _Count) {
  return static_cast<UIString **>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0089F560
// FUNCTION: fn_11622
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}
