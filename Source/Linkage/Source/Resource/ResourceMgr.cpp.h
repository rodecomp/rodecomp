#pragma once

#include "Resource/ResourceMgr.h"
#include <map>
#include <utility>

template __forceinline std::pair<std::map<const ResourceName*, CRes*, ResourceNameLess>::iterator, bool> std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::insert<0, 0>(std::pair<const ResourceName* const, CRes*>&&);
template __forceinline std::pair<std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Nodeptr, bool> std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Emplace<std::pair<const ResourceName* const, CRes*>>(std::pair<const ResourceName* const, CRes*>&&);
template __forceinline std::_Tree_temp_node<std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Alnode>::_Tree_temp_node(std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Alnode&, std::map<const ResourceName*, CRes*, ResourceNameLess>::_Mybase::_Nodeptr, std::pair<const ResourceName* const, CRes*>&&);

template <>
// OFFSET: 0x005B77A0
// FUNCTION: fn_03414
constexpr void std::vector<char const *,std::allocator<char const *>>::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();

  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));

    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
template <>
// OFFSET: 0x00AED510
// FUNCTION: fn_18158
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<ResourceName const * const,CRes *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<ResourceName const * const,CRes *>,void *>>>(std::allocator<std::_Tree_node<std::pair<ResourceName const * const,CRes *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<ResourceName const * const,CRes *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00AEDC90
// FUNCTION: fn_18166
template <>
std::_Tree<std::_Tmap_traits<char const *, int, ResourceExtensionLess, std::allocator<std::pair<char const * const, int>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x00AEDF20
// FUNCTION: fn_18167
template <>
constexpr std::vector<CRes *, std::allocator<CRes *>>::~vector() noexcept {
  this->_Tidy();
}
