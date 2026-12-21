#pragma once

#include <list>
#include "Contents/Clan/ClanInfo.h"

template <>
template <>
// OFFSET: 0x00ADED20
// FUNCTION: fn_17962
inline void std::_List_node<ClanRelation,void *>::_Free_non_head<std::allocator<std::_List_node<ClanRelation,void *> >>(std::allocator<std::_List_node<ClanRelation,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
// OFFSET: 0x00ADEEE0
// FUNCTION: fn_49217
inline std::list<ClanRelation>::~list() noexcept {
  this->_Tidy();
}
