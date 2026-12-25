#pragma once

#include <functional>

class CUIListItem;

template <>
// OFFSET: 0x009BEF60
// FUNCTION: fn_49463
inline std::_Func_class<void, CUIListItem*>::~_Func_class() noexcept {
  this->_Tidy();
}

#include "UI/Window/WindowId.h"
#include "UI/Quest/UIOngoingQuestInfo.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Render/Renderer.h"
#include "UI/Items/UIGameItem.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Quest/UIRenewQuestWnd.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Window/UIRegisterMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstring>
#include <format>
#include <string>

#include <functional>
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
// OFFSET: 0x00A4FB10
// FUNCTION: fn_16220
inline std::function<void __cdecl(OngoingQuestInfo::CUIRewardItem *,OngoingQuestInfo::CRewardItemData const &)> & std::function<void __cdecl(OngoingQuestInfo::CUIRewardItem *,OngoingQuestInfo::CRewardItemData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const std::function<void(CUIListItem*)>&);
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const unsigned long, RenewQuestOngoingInfo>, void*>*>
std::map<unsigned long, RenewQuestOngoingInfo>::_Mybase::_Find_lower_bound<unsigned long>(const unsigned long&) const;
// OFFSET: 0x00A4FA80
// FUNCTION: fn_16219
template <>
constexpr std::vector<OngoingQuestInfo::CUIRewardItem *, std::allocator<OngoingQuestInfo::CUIRewardItem *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00A4F3D0
// FUNCTION: fn_16212
constexpr void std::vector<OngoingQuestInfo::CUIRewardItem *,std::allocator<OngoingQuestInfo::CUIRewardItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

// OFFSET: 0x00A4F5D0
// FUNCTION: fn_16216
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<OngoingQuestInfo::CUIRewardItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<OngoingQuestInfo::CUIRewardItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<OngoingQuestInfo::CUIRewardItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<OngoingQuestInfo::CUIRewardItem *>>> _Last) {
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
// OFFSET: 0x00A54A20
// FUNCTION: fn_16278
inline void std::_Func_class<void,OngoingQuestInfo::CUIRewardItem *,OngoingQuestInfo::CRewardItemData const &>::_Swap(_Func_class& _Right) noexcept {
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

template void CUIListBoxEx<OngoingQuestInfo::CUIRewardItem, OngoingQuestInfo::CRewardItemData>::ClearItems();
