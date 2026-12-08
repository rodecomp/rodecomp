#pragma once

#include <list>

template <>
// OFFSET: 0x00ACF5E0
// FUNCTION: fn_17798
inline void std::list<unsigned char,std::allocator<unsigned char> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}

template <>
// OFFSET: 0x00ACF6A0
// FUNCTION: fn_17800
inline void std::list<unsigned char,std::allocator<unsigned char> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}
