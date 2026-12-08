#pragma once

#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Party/AdventurerAgencyMgr.h"
#include "Script/LuaScript.h"
#include <json/value.h>
#include <new>

// OFFSET: 0x005CA7C0
// FUNCTION: fn_03649
template <>
constexpr std::vector<CAdvenPartyInfo, std::allocator<CAdvenPartyInfo>>::~vector() noexcept {
  this->_Tidy();
}
