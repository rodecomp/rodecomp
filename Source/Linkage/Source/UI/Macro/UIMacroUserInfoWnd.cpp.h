#pragma once
#include <string>
template <>
constexpr std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >& std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >::append(const size_type _Count, const wchar_t _Ch);

#include <vector>

struct MacroReporterEntry;
struct MacroReporterRecord;
template <>
template <>
constexpr auto std::vector<MacroReporterEntry,std::allocator<MacroReporterEntry> >::_Emplace_reallocate<MacroReporterEntry>(const pointer _Whereptr, MacroReporterEntry&& _Val0) -> pointer;
template <>
constexpr auto std::vector<MacroReporterRecord,std::allocator<MacroReporterRecord> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer;

#include <vector>
#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "Contents/Actors/ActorPickNode.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/World/World.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UIRadioBtn.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Layout/SnapMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowBorder.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <algorithm>
#include <atlconv.h>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>

class UIButton;

// OFFSET: 0x007F2EF0
// FUNCTION: fn_09877
template <>
constexpr void std::vector<UIButton*>::push_back(const value_type& _Val) {
  emplace_back(_Val);
}

template UIButton** std::allocator<UIButton*>::allocate(const std::size_t);
template void std::vector<UIButton*>::_Change_array(UIButton** const, const std::size_t, const std::size_t);


template <>
template <>
// OFFSET: 0x007EE0A0
// FUNCTION: fn_09825
constexpr auto std::vector<UIButton *,std::allocator<UIButton *> >::_Emplace_reallocate<UIButton * &>(const pointer _Whereptr, UIButton * & _Val) -> pointer {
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
  const pointer _Newvec = static_cast<UIButton**>(std::_Allocate<std::_New_alignof<UIButton*>>(std::_Get_size_of_n<sizeof(UIButton*)>(_Newcapacity))); // INLINED
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIButton * &>(_Val));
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

  {
    auto& _Data = _Mypair._Myval2;
    if (_Data._Myfirst) {
      _Destroy(_Data._Myfirst, _Data._Mylast);
      _Getal().deallocate(_Data._Myfirst, static_cast<size_type>(_Data._Myend - _Data._Myfirst));
    }
    _Data._Myfirst = _Newvec;
    _Data._Mylast = _Newvec + _Newsize;
    _Data._Myend = _Newvec + _Newcapacity;
  }
  return _Newvec + _Whereoff;
}

template <>
template <>
// OFFSET: 0x007EE640
// FUNCTION: fn_09828
constexpr void std::vector<MacroReporterRecord,std::allocator<MacroReporterRecord> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

template <>
// OFFSET: 0x007F2D20
// FUNCTION: fn_09871
constexpr void std::vector<MacroReporterEntry,std::allocator<MacroReporterEntry> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  _My_data._Orphan_all();
  _Destroy(_Myfirst, _Mylast);
  _Mylast = _Myfirst;
}

template <>
// OFFSET: 0x007F2F20
// FUNCTION: fn_09878
constexpr void std::vector<MacroReporterEntry,std::allocator<MacroReporterEntry> >::push_back(value_type&& _Val) {
  emplace_back(std::move(_Val));
}

#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "Contents/Actors/ActorPickNode.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/World/World.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Contents/World/World.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UIRadioBtn.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Layout/SnapMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowBorder.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <algorithm>
#include <atlconv.h>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>
#include <vector>

template <>
template <>
// OFFSET: 0x007EE270
// FUNCTION: fn_09826
constexpr auto std::vector<std::pair<UIBitmapButton *,UITextButton *>,std::allocator<std::pair<UIBitmapButton *,UITextButton *> > >::_Emplace_reallocate<std::pair<UIBitmapButton *,UITextButton *> >(const pointer _Whereptr, std::pair<UIBitmapButton *,UITextButton *>&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::pair<UIBitmapButton *,UITextButton *>>(_Val0));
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
// OFFSET: 0x007EE430
// FUNCTION: fn_09827
constexpr auto std::vector<MacroReporterEntry,std::allocator<MacroReporterEntry> >::_Emplace_reallocate<MacroReporterEntry>(const pointer _Whereptr, MacroReporterEntry&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<MacroReporterEntry>(_Val0));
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
// OFFSET: 0x007F2980
// FUNCTION: fn_09862
constexpr auto std::vector<MacroReporterRecord,std::allocator<MacroReporterRecord> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x007F2B80
// FUNCTION: fn_09870
constexpr std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >& std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >::append(const size_type _Count, const wchar_t _Ch) {
  const size_type _Old_size = _Mypair._Myval2._Mysize;
  if (_Count <= _Mypair._Myval2._Myres - _Old_size) {
    _Mypair._Myval2._Mysize = _Old_size + _Count;
    wchar_t* const _Old_ptr = _Mypair._Myval2._Myptr();
    std::char_traits<wchar_t>::assign(_Old_ptr + _Old_size, _Count, _Ch);
    std::char_traits<wchar_t>::assign(_Old_ptr[_Old_size + _Count], wchar_t());
    return *this;
  }

  return _Reallocate_grow_by(
    _Count,
    [](wchar_t* const _New_ptr, const wchar_t* const _Old_ptr, const size_type _Old_size, const size_type _Count,
      const wchar_t _Ch) {
      std::char_traits<wchar_t>::copy(_New_ptr, _Old_ptr, _Old_size);
      std::char_traits<wchar_t>::assign(_New_ptr + _Old_size, _Count, _Ch);
      std::char_traits<wchar_t>::assign(_New_ptr[_Old_size + _Count], wchar_t());
    },
    _Count, _Ch);
}
