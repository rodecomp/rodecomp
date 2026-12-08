#pragma once

#include "UI/Login/UINewSelectCharWnd.h"
#include <map>
#include <utility>

// OFFSET: 0x007D3D80
// FUNCTION: fn_09574
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::pair<CSprRes *,CActRes *> > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::pair<CSprRes *,CActRes *> >,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,std::pair<CSprRes *,CActRes *> >,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::pair<CSprRes *,CActRes *> >,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
