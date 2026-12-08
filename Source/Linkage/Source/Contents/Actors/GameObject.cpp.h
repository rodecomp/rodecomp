#pragma once

#include <list>
#include "Contents/Actors/GameActor.h"

template <>
// OFFSET: 0x00CC4B80
// FUNCTION: fn_21170
inline void std::list<ActorDamageMessage,std::allocator<ActorDamageMessage> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}
