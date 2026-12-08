#pragma once

#include "Contents/Effects/Particles/ParticlePool.h"

#include <map>

template <>
// OFFSET: 0x00B40600
// FUNCTION: fn_18852
inline bool & std::map<CParticle *,bool,std::less<CParticle *>,std::allocator<std::pair<CParticle * const,bool> > >::operator[](CParticle * const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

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

// OFFSET: 0x00B403F0
// FUNCTION: fn_18850
template <>
std::_Tree<std::_Tmap_traits<CParticle *, bool, std::less<CParticle *>, std::allocator<std::pair<CParticle * const, bool>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x00B406E0
// FUNCTION: fn_18853
inline std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<CParticle * const,bool> > > >& std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<CParticle * const,bool> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}
