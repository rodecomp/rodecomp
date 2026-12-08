#pragma once

#include "Client/Session/Session.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/AdventureGuide/AdventureGuideMgr.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"
#include "UI/Lists/UIListBoxTemplate.h"
#include "Render/Renderer.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Items/ItemDescription.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include <cstring>
#include <format>
#include <list>
#include <regex>
#include <utility>
#include "Utility/Cipher/Obfuscate.h"

#include <functional>
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemType.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
extern template std::_Tree_node<std::pair<int const ,AdventureGuide::CUIPage *>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,AdventureGuide::CUIPage *> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,AdventureGuide::CUIPage *>,void *> *>,std::_Tree_node<std::pair<int const ,AdventureGuide::CUIPage *>,void *> * const) noexcept;
extern template std::_Tree<std::_Tmap_traits<int,AdventureGuide::CUIPage *,std::less<int>,std::allocator<std::pair<int const ,AdventureGuide::CUIPage *> >,0> >::~_Tree() noexcept;
template <>
// OFFSET: 0x009C02D0
// FUNCTION: fn_13966
inline std::function<void __cdecl(AdventureGuide::CUIItemInfo *,AdventureGuide::CItemData const &)> & std::function<void __cdecl(AdventureGuide::CUIItemInfo *,AdventureGuide::CItemData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009C0430
// FUNCTION: fn_13968
inline std::function<void __cdecl(AdventureGuide::CUIMonsterInfo *,AdventureGuide::CMonsterData const &)> & std::function<void __cdecl(AdventureGuide::CUIMonsterInfo *,AdventureGuide::CMonsterData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009C04E0
// FUNCTION: fn_13969
inline std::function<void __cdecl(AdventureGuide::CUIQuestInfo *,AdventureGuide::CQuestInfo const &)> & std::function<void __cdecl(AdventureGuide::CUIQuestInfo *,AdventureGuide::CQuestInfo const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009C0590
// FUNCTION: fn_13970
inline std::function<void __cdecl(AdventureGuide::CUITabInfo *,Guide_Intro::Contents const &)> & std::function<void __cdecl(AdventureGuide::CUITabInfo *,Guide_Intro::Contents const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009D7CB0
// FUNCTION: fn_14215
inline void std::_Func_class<void,AdventureGuide::CUISubTab *>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x009D7E10
// FUNCTION: fn_14216
inline void std::_Func_class<void,AdventureGuide::CUITab *>::_Swap(_Func_class& _Right) noexcept {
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

using StatusRequestTree = std::_Tree<std::_Tset_traits<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<unsigned int, void*>*>
StatusRequestTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
extern template AdventureGuide::CUIQuestInfo** std::allocator<AdventureGuide::CUIQuestInfo*>::allocate(std::size_t);
extern template void std::_List_node<AdventureGuide::CItemData, void*>::_Free_non_head(
  std::allocator<std::_List_node<AdventureGuide::CItemData, void*>>&, std::_List_node<AdventureGuide::CItemData, void*>*) noexcept;
extern template void std::_List_node<AdventureGuide::CQuestInfo, void*>::_Free_non_head(
  std::allocator<std::_List_node<AdventureGuide::CQuestInfo, void*>>&, std::_List_node<AdventureGuide::CQuestInfo, void*>*) noexcept;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<unsigned int, void*>*>
StatusRequestTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
template __declspec(noinline) std::string std::sub_match<std::string::const_iterator>::str() const;
template __declspec(noinline) void CUIListBox<AdventureGuide::CUISubTab>::UpdateScrollBar();
template __declspec(noinline) void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::UpdateScrollBar();
template std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const std::function<void(CUIListItem*)>&);
template void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::UpdateScrollBar();
template void CUIListBox<AdventureGuide::CUITab>::UpdateScrollBar();
template void CUIListBox<AdventureGuide::CUISubTab>::UpdateScrollBar();
template void CUIListBox<AdventureGuide::CUISubTab>::OnCreate(int, int);
template void CUIListBox<AdventureGuide::CUITab>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::OnCreate(int, int);
template void std::vector<std::string>::_Buy_nonzero(const std::size_t);
template __forceinline void std::vector<std::string>::_Buy_raw(const std::size_t);
template __forceinline std::_List_node<AdventureGuide::CUITab*, void*>* std::allocator<std::_List_node<AdventureGuide::CUITab*, void*>>::allocate(const std::size_t);

template bool CUIListBox<AdventureGuide::CUISubTab>::SelectFirstItem();
template bool CUIListBox<AdventureGuide::CUITab>::SelectFirstItem();

// OFFSET: 0x009D88B0
// FUNCTION: fn_14261
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,AdventureGuide::CUIPage *,std::less<int>,std::allocator<std::pair<int const ,AdventureGuide::CUIPage *> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,AdventureGuide::CUIPage *,std::less<int>,std::allocator<std::pair<int const ,AdventureGuide::CUIPage *> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x004F0F90
// FUNCTION: fn_00380
constexpr std::vector<std::_Loop_vals_t,std::allocator<std::_Loop_vals_t> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x004F96B0
// FUNCTION: fn_00583
constexpr void std::vector<std::_Tgt_state_t<std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > >::_Grp_t,std::allocator<std::_Tgt_state_t<std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > >::_Grp_t> >::_Tidy() noexcept {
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
