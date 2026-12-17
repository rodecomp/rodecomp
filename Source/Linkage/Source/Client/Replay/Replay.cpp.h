#pragma once

#include <vector>

struct ReplayCachedPacket;

template <>
// OFFSET: 0x00B83A40
// FUNCTION: fn_19303
constexpr std::vector<ReplayCachedPacket>::~vector() noexcept {
  this->_Tidy();
}

#include "File/CommonObject.h"
#include "Client/Replay/Replay.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/WindowId.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Skills/SkillInfo.h"
#include "Client/Session/Session.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <string>
#include <windows.h>
#include <timeapi.h>
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "UI/EntryQueue/UIEntryQueueWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Messenger/MessengerMember.h"

#include <vector>

template <>
// OFFSET: 0x00B87400
// FUNCTION: fn_19348
constexpr auto std::vector<ReplayCachedPacket,std::allocator<ReplayCachedPacket> >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer {
  return std::_Uninitialized_fill_n(_Dest, _Count, _Val, _Getal());
}

template void std::list<ITEM_INFO>::_Construct_range_unchecked<ITEM_INFO*>(ITEM_INFO*, ITEM_INFO*);
#include "Contents/ClientState.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Contents/Configuration/ServiceEnums.h"

template <>
// OFFSET: 0x00B873B0
// FUNCTION: fn_19346
constexpr void std::vector<ReplayFileEntry,std::allocator<ReplayFileEntry> >::_Destroy(pointer _First, pointer _Last) {
  std::_Destroy_range(_First, _Last, _Getal());
}

template <>
// OFFSET: 0x005C1040
// FUNCTION: fn_03510
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::_Buy_raw(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  const auto _Newvec = _Getal().allocate(_Newcapacity);
  _Myfirst = _Newvec;
  _Mylast = _Newvec;
  _Myend = _Newvec + _Newcapacity;
}

template <>
template <>
// OFFSET: 0x00B83070
// FUNCTION: fn_19296
constexpr auto std::vector<ReplayFileEntry,std::allocator<ReplayFileEntry> >::_Emplace_reallocate<ReplayFileEntry const &>(const pointer _Whereptr, ReplayFileEntry const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<ReplayFileEntry const &>(_Val));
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
// OFFSET: 0x00B832B0
// FUNCTION: fn_19297
constexpr void std::vector<ReplayCachedPacket,std::allocator<ReplayCachedPacket> >::_Resize_reallocate<ReplayCachedPacket>(const size_type _Newsize, ReplayCachedPacket const& _Val) {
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

#include "File/CommonObject.h"
#include "Client/Replay/Replay.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Skills/SkillInfo.h"
#include "Client/Session/Session.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <string>
#include <windows.h>
#include <timeapi.h>
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "UI/EntryQueue/UIEntryQueueWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/ClientState.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Messenger/MessengerMember.h"
template __declspec(noinline) void std::vector<char>::_Change_array(char* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x00B83500
// FUNCTION: fn_19299
constexpr void std::vector<char,std::allocator<char> >::assign<unsigned char const *, 0>(unsigned char const * _First, unsigned char const * _Last) {
  std::_Adl_verify_range(_First, _Last);
  _Assign_range(std::_Get_unwrapped(_First), std::_Get_unwrapped(_Last), std::_Iter_cat_t<unsigned char const *>{});
}
