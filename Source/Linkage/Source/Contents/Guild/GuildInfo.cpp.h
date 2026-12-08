#pragma once

#include "Contents/Guild/GuildInfo.h"
#include <list>
#include <map>
#include <utility>

// OFFSET: 0x00AE3650
// FUNCTION: fn_18021
extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
template <>
inline void std::_List_node<GuildInfo::Member,void *>::_Free_non_head<std::allocator<std::_List_node<GuildInfo::Member,void *> >>(std::allocator<std::_List_node<GuildInfo::Member,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00AE36E0
// FUNCTION: fn_18022
template <>
template <>
inline void std::_List_node<GuildPositionEntry,void *>::_Free_non_head<std::allocator<std::_List_node<GuildPositionEntry,void *> >>(std::allocator<std::_List_node<GuildPositionEntry,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00AE3750
// FUNCTION: fn_18023
template <>
template <>
inline void std::_List_node<GuildInfo::RelatedGuild,void *>::_Free_non_head<std::allocator<std::_List_node<GuildInfo::RelatedGuild,void *> >>(std::allocator<std::_List_node<GuildInfo::RelatedGuild,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00AE37C0
// FUNCTION: fn_18024
template <>
template <>
inline void std::_List_node<GuildInfo::Unknown00ECEntry,void *>::_Free_non_head<std::allocator<std::_List_node<GuildInfo::Unknown00ECEntry,void *> >>(std::allocator<std::_List_node<GuildInfo::Unknown00ECEntry,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00AE3850
// FUNCTION: fn_18025
template <>
template <>
inline void std::_List_node<GuildTotalInfoEntry,void *>::_Free_non_head<std::allocator<std::_List_node<GuildTotalInfoEntry,void *> >>(std::allocator<std::_List_node<GuildTotalInfoEntry,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00952530
// FUNCTION: fn_12971
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,GuildPositionEntry> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,GuildPositionEntry>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,GuildPositionEntry>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,GuildPositionEntry>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x009525C0
// FUNCTION: fn_12972
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,GuildMemberManageEntry> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,GuildMemberManageEntry>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,GuildMemberManageEntry>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,GuildMemberManageEntry>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x00AE5140
// FUNCTION: fn_18049
inline auto std::list<GuildInfo::Member,std::allocator<GuildInfo::Member> >::erase(const const_iterator _Where) noexcept -> iterator {
  const auto _Result = _Where._Ptr->_Next;
  _Node::_Freenode(_Getal(), _Mypair._Myval2._Unlinknode(_Where._Ptr));
  return _Make_iter(_Result);
}
