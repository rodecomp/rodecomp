#pragma once

#include <map>

template <>
inline std::map<int, long>::_Mybase::~_Tree() noexcept;

#include <string>
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/SkillDelayInfo/SkillDelayInfo.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/ResourceMgr.h"
#include "Contents/Skin/SkinMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Script/LuaScript.h"
#include "Utility/Text/StringUtil.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/UIRegisterMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include <algorithm>
#include <cstring>
#include <iterator>
#include <vector>
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <functional>
#include "Contents/Skills/SkillId.h"

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
// OFFSET: 0x00A71680
// FUNCTION: fn_16803
inline std::function<void __cdecl(SkillDelayInfo::CUIDelayItem *,SkillDelayInfo::CDelayItemData const &)> & std::function<void __cdecl(SkillDelayInfo::CUIDelayItem *,SkillDelayInfo::CDelayItemData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

extern template std::string std::operator+(std::string&&, const char* const);
template __declspec(noinline) void std::_List_node<SkillDelayInfo::CDelayItemData, void*>::_Free_non_head(
  std::allocator<std::_List_node<SkillDelayInfo::CDelayItemData, void*>>&, std::_List_node<SkillDelayInfo::CDelayItemData, void*>*
) noexcept;
template __declspec(noinline) std::list<SkillDelayInfo::CDelayItemData>::~list() noexcept;
template std::vector<std::string>::~vector() noexcept;


// OFFSET: 0x00A715F0
// FUNCTION: fn_16802
template <>
constexpr std::vector<SkillDelayInfo::CUIDelayItem *, std::allocator<SkillDelayInfo::CUIDelayItem *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00A70C20
// FUNCTION: fn_16791
constexpr auto std::vector<SkillDelayInfo::CUITime *,std::allocator<SkillDelayInfo::CUITime *> >::_Emplace_reallocate<SkillDelayInfo::CUITime * const &>(const pointer _Whereptr, SkillDelayInfo::CUITime * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<SkillDelayInfo::CUITime * const &>(_Val));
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
// OFFSET: 0x00A70EE0
// FUNCTION: fn_16794
constexpr void std::vector<SkillDelayInfo::CUIDelayItem *,std::allocator<SkillDelayInfo::CUIDelayItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

// OFFSET: 0x00A710E0
// FUNCTION: fn_16798
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SkillDelayInfo::CUIDelayItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SkillDelayInfo::CUIDelayItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SkillDelayInfo::CUIDelayItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<SkillDelayInfo::CUIDelayItem *>>> _Last) {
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

// INLINED
template <class Allocator, class Node>
static __forceinline void FreeDelayListNodes(Allocator& _Al, Node* _Head) noexcept {
  _Head->_Prev->_Next = nullptr;
  auto _Pnode = _Head->_Next;
  for (Node* _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    Node::_Freenode(_Al, _Pnode);
  }
}

template <>
// OFFSET: 0x00A71500
// FUNCTION: fn_16801
inline std::list<SkillDelayInfo::CDelayItemData,std::allocator<SkillDelayInfo::CDelayItemData> >::~list() noexcept {
  auto& _Al = this->_Getal();
  auto& _My_data = this->_Mypair._Myval2;
  _My_data._Orphan_all();
  FreeDelayListNodes(_Al, _My_data._Myhead);
  _Node::_Freenode0(_Al, _My_data._Myhead);
}

template <>
template <>
// OFFSET: 0x00A70DF0
// FUNCTION: fn_16792
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,long> > >::_Erase_head<std::allocator<std::_Tree_node<std::pair<int const ,long>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,long>,void *> >& _Al) noexcept {
  this->_Orphan_all();
  _Erase_tree(_Al, _Myhead->_Parent);
  std::allocator<std::_Tree_node<std::pair<int const ,long>,void *> >::value_type::_Freenode0(_Al, _Myhead);
}

template <>
// OFFSET: 0x00A71490
// FUNCTION: fn_49435
inline std::map<int, long>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
template <>
// OFFSET: 0x00A76E60
// FUNCTION: fn_16866
inline auto std::_Tree<std::_Tmap_traits<int,long,std::less<int>,std::allocator<std::pair<int const ,long> >,0> >::_Copy_nodes<std::_Tree<std::_Tmap_traits<int,long,std::less<int>,std::allocator<std::pair<int const ,long> >,0> >::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, _Copy_tag _Movefl) -> _Nodeptr {
  const auto _Scary = _Get_scary();
  _Nodeptr _Newroot = _Scary->_Myhead;

  if (!_Rootnode->_Isnil) {
    std::bool_constant<std::is_same_v<key_type, value_type>> _Is_set;
    _Nodeptr _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, _Is_set);
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil) {
      _Newroot = _Pnode;
    }

    try {
      _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
      _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    } catch (...) {
      _Scary->_Erase_tree_and_orphan(_Getal(), _Newroot);
      throw;
    }
  }

  return _Newroot;
}

template void CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>::ClearItems();
