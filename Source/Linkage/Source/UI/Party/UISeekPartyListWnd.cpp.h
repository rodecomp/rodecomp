#pragma once
#include <map>
#include <vector>
struct SeekPartyMapEntry;
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > > >,0> >::_Emplace<std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > >>(std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > >&& _Val) -> std::pair<_Nodeptr, bool>;

#include "UI/Party/UISeekPartyListWnd.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Party/PartyBookingMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Party/UISeekPartyWnd.h"
#include "UI/Party/UISeekPartyMBWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <cstdlib>
#include <cstring>

template __declspec(noinline) std::pair<std::map<int, std::vector<SeekPartyMapEntry>>::_Mybase::_Nodeptr, bool> std::map<int, std::vector<SeekPartyMapEntry>>::_Mybase::_Emplace<std::pair<const int, std::vector<SeekPartyMapEntry>>>(std::pair<const int, std::vector<SeekPartyMapEntry>>&&);

template <>
std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned short,UICheckBox *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned short,UICheckBox *>>>::_Insert_node(const std::_Tree_id<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned short,UICheckBox *>>>::_Nodeptr> _Loc, const std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned short,UICheckBox *>>>::_Nodeptr _Newnode) noexcept;


template <>
template <>
// OFFSET: 0x0090EF60
// FUNCTION: fn_12466
constexpr auto std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> >::_Emplace_reallocate<SeekPartyMapEntry>(const pointer _Whereptr, SeekPartyMapEntry&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<SeekPartyMapEntry>(_Val0));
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
// OFFSET: 0x00910380
// FUNCTION: fn_12501
constexpr std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> >::vector(const vector& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  auto& _My_data = _Mypair._Myval2;
  const auto& _Right_data = _Right._Mypair._Myval2;
  const pointer _Rightfirst = _Right_data._Myfirst;
  const pointer _Rightlast = _Right_data._Mylast;
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _My_data);
  if (_Rightfirst != _Rightlast) {
    _Buy_raw(static_cast<size_type>(_Rightlast - _Rightfirst));
    std::_Tidy_guard<vector> _Guard{this};
    _My_data._Mylast = _Ucopy(_Rightfirst, _Rightlast, _My_data._Myfirst);
    _Guard._Target = nullptr;
  }

  _Proxy._Release();
}

template <>
// OFFSET: 0x009150B0
// FUNCTION: fn_12551
inline std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,PartyBookingEntry> > > >& std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,PartyBookingEntry> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

template <>
template <>
// OFFSET: 0x0090FEF0
// FUNCTION: fn_12495
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > > >,0> >::_Emplace<std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > >>(std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > >&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<int,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > > >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  _Nodeptr _Where;
  bool _Ok;
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    _Where = _Loc._Bound;
    _Ok = false;
  } else {
    _Check_grow_by_1();
    _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<int const ,std::vector<SeekPartyMapEntry,std::allocator<SeekPartyMapEntry> > >>(_Val))._Release();
    _Where = _Scary->_Insert_node(_Loc._Location, _Inserted);
    _Ok = true;
  }
  return {_Where, _Ok};
}

template <>
// OFFSET: 0x00912BB0
// FUNCTION: fn_49414
inline std::map<int, std::vector<SeekPartyMapEntry>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
