#pragma once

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

#include <cstdint>
#include <map>
#include "Contents/Skills/AutomaticSkills.h"
#include "Contents/Skills/SkillId.h"
#include "Client/Session/Session.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include <cstring>

using InstantValueTree = std::_Tree<std::_Tmap_traits<int, std::int64_t, std::less<int>, std::allocator<std::pair<const int, std::int64_t>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const int, std::int64_t>, void*>*> InstantValueTree::_Find_lower_bound<int>(const int&) const;
template __declspec(noinline) std::_Tree_find_result<std::map<int, std::int64_t>::_Mybase::_Nodeptr> std::map<int, std::int64_t>::_Mybase::_Find_lower_bound<int>(const int&) const;
