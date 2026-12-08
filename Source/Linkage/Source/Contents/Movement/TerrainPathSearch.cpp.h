#pragma once

#include "Contents/Movement/TerrainPathSearch.h"
#include "Resource/World/TerrainResource.h"
#include <algorithm>
#include <cstdlib>

template <>
template <>
// OFFSET: 0x00AD78B0
// FUNCTION: fn_17853
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,PathNode *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
