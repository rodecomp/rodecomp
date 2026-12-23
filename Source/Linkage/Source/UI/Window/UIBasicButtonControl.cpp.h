#pragma once
#include "UI/Window/UIControl.h"

#include <map>

template <>
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,unsigned int>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,unsigned int>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept;

template <>
// OFFSET: 0x009E1B90
// FUNCTION: fn_14400
inline CResPtr<CBitmapRes> & std::map<int,CResPtr<CBitmapRes>,std::less<int>,std::allocator<std::pair<int const ,CResPtr<CBitmapRes> > > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x009E1990
// FUNCTION: fn_14398
inline unsigned int& std::map<int, unsigned int, std::less<int>, std::allocator<std::pair<int const, unsigned int>>>::operator[](int&& _Keyval) {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}
