#pragma once

#include "Contents/Effects/Skills/AMachineEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"

template <>
template <>
// OFFSET: 0x006F6450
// FUNCTION: fn_06844
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,CEZ2STRParticle *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,CEZ2STRParticle *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,CEZ2STRParticle *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,CEZ2STRParticle *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
