#pragma once

#include <list>
#include "Contents/Effects/Particles/SpriteParticle.h"

template <>
// OFFSET: 0x006FD6B0
// FUNCTION: fn_06932
inline void std::list<CSpriteParticle *,std::allocator<CSpriteParticle *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}
