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

template <>
// OFFSET: 0x00B873B0
// FUNCTION: fn_19346
constexpr void std::vector<ReplayFileEntry,std::allocator<ReplayFileEntry> >::_Destroy(pointer _First, pointer _Last) {
  std::_Destroy_range(_First, _Last, _Getal());
}

