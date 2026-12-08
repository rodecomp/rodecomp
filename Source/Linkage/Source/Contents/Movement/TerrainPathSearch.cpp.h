#pragma once
#include <vector>

#include "Contents/Movement/TerrainPathSearch.h"
#include "Resource/World/TerrainResource.h"
#include <algorithm>
#include <cstdlib>

template <>
template <>
// OFFSET: 0x00AD78B0
// FUNCTION: fn_17853
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,PathNode *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x00AD7C70
// FUNCTION: fn_17859
constexpr void std::vector<PathNode,std::allocator<PathNode> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, const std::_Value_init_tag& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);

  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}
