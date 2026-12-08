#pragma once

#include "Contents/Effects/Particles/ParticlePool.h"

template <>
template <>
// OFFSET: 0x00B40230
// FUNCTION: fn_18847
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<CParticle * const,bool>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<CParticle * const,bool>,void *>>>(std::allocator<std::_Tree_node<std::pair<CParticle * const,bool>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<CParticle * const,bool>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
