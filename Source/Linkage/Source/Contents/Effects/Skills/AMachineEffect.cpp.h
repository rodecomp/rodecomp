#pragma once

#include "Contents/Effects/Skills/AMachineEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"

#include <map>

template <>
// OFFSET: 0x006F67E0
// FUNCTION: fn_06848
inline CEZ2STRParticle * & std::map<int,CEZ2STRParticle *,std::less<int>,std::allocator<std::pair<int const ,CEZ2STRParticle *> > >::operator[](int && _Keyval) {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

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

// OFFSET: 0x006F6600
// FUNCTION: fn_06847
template <>
std::_Tree<std::_Tmap_traits<int, CEZ2STRParticle *, std::less<int>, std::allocator<std::pair<int const, CEZ2STRParticle *>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x006F64C0
// FUNCTION: fn_06845
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,CEZ2STRParticle *,std::less<int>,std::allocator<std::pair<int const ,CEZ2STRParticle *> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,CEZ2STRParticle *,std::less<int>,std::allocator<std::pair<int const ,CEZ2STRParticle *> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
      _Result._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Result._Location._Child = std::_Tree_child::_Left;
      _Result._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }

  return _Result;
}
