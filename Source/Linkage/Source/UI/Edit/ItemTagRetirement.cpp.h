#pragma once

#include <list>
#include "UI/Edit/ItemTagRetirement.h"

template <>
template <>
// OFFSET: 0x0086BC50
// FUNCTION: fn_11012
inline void std::_List_node<ItemTagRecord,void *>::_Free_non_head<std::allocator<std::_List_node<ItemTagRecord,void *> >>(std::allocator<std::_List_node<ItemTagRecord,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
// OFFSET: 0x008A2290
// FUNCTION: fn_11639
inline void std::list<ItemTagRecord,std::allocator<ItemTagRecord> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}
