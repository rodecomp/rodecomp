#pragma once

#include "UI/Window/WindowId.h"
#include "UI/ProbabilityTable/UIProbabilityTable.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Network/TextEncoding.h"
#include "UI/Edit/UIEditBoxEx.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Window/UIControl.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Text/UIStaticTextControl.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Renderer.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <cstring>
#include <iterator>
#include <string>
#include <string_view>

#include <functional>
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
// OFFSET: 0x00A48470
// FUNCTION: fn_16112
inline std::function<void __cdecl(ProbabilityTable::CUIItem *,ProbabilityTable::CItemData const &)> & std::function<void __cdecl(ProbabilityTable::CUIItem *,ProbabilityTable::CItemData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const std::function<void(CUIListItem*)>&);
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::SelectItem(CUIListItem* item);


// OFFSET: 0x00A48350
// FUNCTION: fn_16110
template <>
std::list<ProbabilityTable::CItemData, std::allocator<ProbabilityTable::CItemData>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A483E0
// FUNCTION: fn_16111
template <>
constexpr std::vector<ProbabilityTable::CUIItem *, std::allocator<ProbabilityTable::CUIItem *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A4D300
// FUNCTION: fn_16185
template <>
template <>
inline void std::_List_node<ProbabilityTable::CItemData,void *>::_Free_non_head<std::allocator<std::_List_node<ProbabilityTable::CItemData,void *> > >(std::allocator<std::_List_node<ProbabilityTable::CItemData,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x00A47D40
// FUNCTION: fn_16103
constexpr void std::vector<ProbabilityTable::CUIItem *,std::allocator<ProbabilityTable::CUIItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

// OFFSET: 0x00A47F40
// FUNCTION: fn_16107
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<ProbabilityTable::CUIItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<ProbabilityTable::CUIItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<ProbabilityTable::CUIItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<ProbabilityTable::CUIItem *>>> _Last) {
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
// OFFSET: 0x00A4D0C0
// FUNCTION: fn_16173
inline void std::_Func_class<void,ProbabilityTable::CUIItem *,ProbabilityTable::CItemData const &>::_Swap(_Func_class& _Right) noexcept {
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
