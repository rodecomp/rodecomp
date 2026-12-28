#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

extern template std::string& std::string::assign(const char*, std::string::size_type);
extern template std::vector<std::string>::~vector();
template __declspec(noinline) std::_Tree_find_result<std::map<int, std::int64_t>::_Mybase::_Nodeptr> std::map<int, std::int64_t>::_Mybase::_Find_lower_bound<int>(const int&) const;

#include <functional>
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/World/World.h"
#include "Network/Packets/PacketLengths.h"
#include <windows.h>
#include <timeapi.h>
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}
#include "Contents/Skills/AutomaticSkills.h"
#include "Contents/Skills/SkillId.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"

class CSkillInfo;

template <>
// OFFSET: 0x005E5C50
// FUNCTION: fn_49465
inline std::_Func_class<bool, const CSkillInfo&>::~_Func_class() noexcept {
  this->_Tidy();
}
