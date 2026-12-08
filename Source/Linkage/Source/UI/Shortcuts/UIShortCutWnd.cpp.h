#pragma once
#include <map>
struct SubChatWndInfo;
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> >,0> >::erase<std::_Tree<std::_Tmap_traits<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> >,0> >::iterator, 0>(iterator _Where) noexcept -> iterator;

#include <string>
#include <xutility>
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Items/ItemType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "Client/Input/Mouse.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "UI/Shortcuts/ShortcutActivation.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Shortcuts/ShortcutCooldowns.h"
#include "UI/Window/UIWindowMgr.inl"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Chat/UISubChatHisWnd.h"
#include "UI/Chat/UISubChatMiniWnd.h"
#include "UI/Navigation/UIMemorialDunWnd.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Buttons/UIWindowCallBtnWnd.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Client/Application/Launcher.h"
#include "Client/Replay/Replay.h"
#include "Contents/Navigation/NavigationManager.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "Utility/Text/FormatString.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/PixelTextWrapping.h"
#include "Network/TextEncoding.h"
#include "File/File.h"
#include "Render/Renderer.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Window/UIResizer.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/CashEmotion/UICashEmotionMiniWnd.h"
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>
#include <new>
#include <vector>
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "UI/Edit/UIEditCtrl.h"
#include <mbstring.h>
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "Client/Session/MemorialDungeonState.h"

extern template std::string* std::_Move_unchecked<std::string*, std::string*>(std::string*, std::string*, std::string*);
template char* std::allocator<char>::allocate(const std::size_t);
template __declspec(noinline) std::map<int, SubChatWndInfo>::iterator std::map<int, SubChatWndInfo>::_Mybase::find(const int&);
template __declspec(noinline) std::map<int, SubChatWndInfo>::iterator std::map<int, SubChatWndInfo>::_Mybase::erase(std::map<int, SubChatWndInfo>::iterator) noexcept;
template __declspec(noinline) std::map<int, SubChatWndInfo>::map(const std::map<int, SubChatWndInfo>&);
template __declspec(noinline) void std::map<int, SubChatWndInfo>::_Mybase::clear() noexcept;
template __declspec(noinline) std::map<int, SubChatWndInfo>::~map() noexcept;
template SubChatWndInfo& std::map<int, SubChatWndInfo>::operator[](const int&);
// OFFSET: 0x00915170
// FUNCTION: fn_12553
template <>
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const int, SubChatWndInfo>>>, std::_Iterator_base0>&
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const int, SubChatWndInfo>>>, std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<const int, SubChatWndInfo>>>::_Min(_Ptr->_Right);
  }

  return *this;
}

template __declspec(noinline) std::map<int, UIWindow*>::map(const std::map<int, UIWindow*>&);
template __declspec(noinline) void std::map<int, UIWindow*>::_Mybase::clear() noexcept;

template <>
template <>
// OFFSET: 0x0090E960
// FUNCTION: fn_12463
constexpr auto std::vector<UIChatHisBox *,std::allocator<UIChatHisBox *> >::_Emplace_reallocate<UIChatHisBox * const &>(const pointer _Whereptr, UIChatHisBox * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIChatHisBox * const &>(_Val));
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
// OFFSET: 0x0090E110
// FUNCTION: fn_12457
constexpr void std::vector<SkillInfoEntry,std::allocator<SkillInfoEntry> >::_Assign_range<SkillInfoEntry *>(SkillInfoEntry * _First, SkillInfoEntry * _Last, std::forward_iterator_tag) {
  const auto _Newsize = _Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();

  if constexpr (std::conjunction_v<std::bool_constant<std::_Ptr_copy_cat<SkillInfoEntry *, SkillInfoEntry*>::_Trivially_copyable>,
                    std::_Uses_default_construct<_Alty, SkillInfoEntry*, decltype(*_First)>,
                    std::_Uses_default_destroy<_Alty, SkillInfoEntry*>>) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
    }

    _Mylast = std::_Refancy<pointer>(std::_Copy_memmove(_First, _Last, std::_Unfancy(_Myfirst)));
    return;
  }
  auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);

  if (_Newsize > _Oldsize) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
      _Oldsize = 0;
    }

    SkillInfoEntry * const _Mid = std::next(_First, static_cast<difference_type>(_Oldsize));
    std::_Copy_unchecked(_First, _Mid, _Myfirst);
    _Mylast = _Ucopy(_Mid, _Last, _Mylast);
  } else {
    const pointer _Newlast = _Myfirst + _Newsize;
    std::_Copy_unchecked(_First, _Last, _Myfirst);
    _Destroy(_Newlast, _Mylast);
    _Mylast = _Newlast;
  }
}

template <>
// OFFSET: 0x00914B30
// FUNCTION: fn_12546
inline auto std::map<int,UIWindow *,std::less<int>,std::allocator<std::pair<int const ,UIWindow *> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00913590
// FUNCTION: fn_12533
inline std::list<CooldownState,std::allocator<CooldownState> >::~list() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x0090F180
// FUNCTION: fn_12467
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,UIWindow *> > >::_Erase_head<std::allocator<std::_Tree_node<std::pair<int const ,UIWindow *>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,UIWindow *>,void *> >& _Al) noexcept {
  this->_Orphan_all();
  _Erase_tree(_Al, _Myhead->_Parent);
  std::allocator<std::_Tree_node<std::pair<int const ,UIWindow *>,void *> >::value_type::_Freenode0(_Al, _Myhead);
}

template <>
// OFFSET: 0x00910090
// FUNCTION: fn_12497
inline std::map<int,UIWindow *,std::less<int>,std::allocator<std::pair<int const ,UIWindow *> > >::map(const map& _Right) : _Mybase(_Right, _Alnode_traits::select_on_container_copy_construction(_Right._Getal())) {}

template <>
// OFFSET: 0x009101F0
// FUNCTION: fn_12499
inline std::map<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> > >::map(const map& _Right) : _Mybase(_Right, _Alnode_traits::select_on_container_copy_construction(_Right._Getal())) {}

template <>
// OFFSET: 0x00914D30
// FUNCTION: fn_12548
inline auto std::map<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
template <>
// OFFSET: 0x0090FDD0
// FUNCTION: fn_12491
inline auto std::_Tree<std::_Tmap_traits<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> >,0> >::erase<std::_Tree<std::_Tmap_traits<int,SubChatWndInfo,std::less<int>,std::allocator<std::pair<int const ,SubChatWndInfo> >,0> >::iterator, 0>(iterator _Where) noexcept -> iterator {
  const auto _Scary = _Get_scary();
  return iterator(_Erase_unchecked(_Where._Unwrapped()), _Scary);
}
