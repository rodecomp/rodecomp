#pragma once

#include <map>
#include "Contents/Movement/MovementRouteInterpolation.h"

template __declspec(noinline) PathCell* std::vector<PathCell>::_Ufill(PathCell* destination, std::size_t count, std::_Value_init_tag);

template <>
// OFFSET: 0x00AD8740
// FUNCTION: fn_17866
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PathNode *>>>,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PathNode *>>>,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PathNode *>>>::_Min(_Ptr->_Right);
  }

  return *this;
}

#include <map>

template <>
// OFFSET: 0x00AD8080
// FUNCTION: fn_17862
std::map<int, PathNode*>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
