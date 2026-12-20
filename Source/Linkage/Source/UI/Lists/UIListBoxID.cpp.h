#pragma once

#include "UI/Lists/UIListBoxID.h"

extern template std::_Tree_node<std::pair<int const ,IdListLine>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,IdListLine> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,IdListLine>,void *> *>,std::_Tree_node<std::pair<int const ,IdListLine>,void *> * const) noexcept;
template __declspec(noinline) std::_Tree_find_result<std::map<int, IdListLine>::_Mybase::_Nodeptr> std::map<int, IdListLine>::_Mybase::_Find_lower_bound<int>(const int&) const;
template <>
// OFFSET: 0x00872120
// FUNCTION: fn_11114
inline IdListLine& std::map<int, IdListLine, std::less<int>, std::allocator<std::pair<int const, IdListLine>>>::operator[](int const& _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template __declspec(noinline) IdListLine& std::map<int, IdListLine>::operator[](const int&);
