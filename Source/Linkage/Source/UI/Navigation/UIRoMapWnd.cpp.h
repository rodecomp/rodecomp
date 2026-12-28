#pragma once
#include <vector>
struct RoMapMarker;
template <>
constexpr std::vector<RoMapMarker,std::allocator<RoMapMarker> >::~vector() noexcept;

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

template __declspec(noinline) std::vector<std::string>& std::map<std::string, std::vector<std::string>>::operator[](const std::string&);
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
#include "Script/MiniMapPosition.h"
using KafraServiceMapTree = std::_Tree<std::_Tmap_traits<
  std::string, std::vector<std::string>, std::less<std::string>, std::allocator<std::pair<const std::string, std::vector<std::string>>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const std::string, std::vector<std::string>>, void*>*>
KafraServiceMapTree::_Find_lower_bound<std::string>(const std::string&) const;
using MiniMapPositionTree =
  std::_Tree<std::_Tmap_traits<std::string, MiniMapPosition, std::less<std::string>, std::allocator<std::pair<const std::string, MiniMapPosition>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const std::string, MiniMapPosition>, void*>*>
MiniMapPositionTree::_Find_lower_bound<std::string>(const std::string&) const;
extern template MiniMapPosition& std::map<std::string, MiniMapPosition>::operator[](const std::string&);
extern template std::string* std::vector<std::string>::_Ucopy<std::string*>(std::string*, std::string*, std::string*);
template __forceinline std::basic_string<char>::~basic_string() noexcept;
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

template <>
// OFFSET: 0x00913BB0
// FUNCTION: fn_12538
constexpr std::vector<RoMapMarker,std::allocator<RoMapMarker> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x009436A0
// FUNCTION: fn_12826
inline auto std::list<WorldViewRecord,std::allocator<WorldViewRecord> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
template <>
// OFFSET: 0x0090FA50
// FUNCTION: fn_12485
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > >,0> >::_Find_lower_bound<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x0090F590
// FUNCTION: fn_12475
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RoMapMarker> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RoMapMarker>,void *> >>(std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RoMapMarker>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RoMapMarker>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x00914F70
// FUNCTION: fn_12550
inline auto std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00912C20
// FUNCTION: fn_49413
inline std::map<std::string, RoMapMarker>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
