#pragma once

#include "Client/Session/Session.h"
#include "Contents/Jobs/JobId.h"
#include "Script/LuaScript.h"

template <>
template <>
// OFFSET: 0x00DBC170
// FUNCTION: fn_22695
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,float>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,float>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,float>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,float>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
