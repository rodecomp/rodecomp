#pragma once

#include "Contents/Guild/GuildMgr.h"
#include <utility>

template <>
template <>
// OFFSET: 0x0065D360
// FUNCTION: fn_05163
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CGuild> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned int const ,CGuild>,void *> > >(std::allocator<std::_Tree_node<std::pair<unsigned int const ,CGuild>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned int const ,CGuild>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
