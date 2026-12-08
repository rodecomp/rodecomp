#pragma once

#include <vector>

struct PathCell;
template <>
__declspec(noinline) constexpr auto std::vector<PathCell,std::allocator<PathCell> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer;

#include <map>
#include "Contents/Movement/MovementRouteInterpolation.h"


template <>
// OFFSET: 0x00AD8740
// FUNCTION: fn_17866
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PathNode *>>>,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PathNode *>>>,std::_Iterator_base0>::operator++() noexcept {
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
template __declspec(noinline) std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PathNode *>>>,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,PathNode *>>>,std::_Iterator_base0>::operator++() noexcept;

#include <map>
#include "Contents/Movement/TerrainPathSearch.h"
#include "Utility/Math/AffineMatrix.h"
#include <vector>

template <>
// OFFSET: 0x00AD8080
// FUNCTION: fn_17862
inline std::map<int, PathNode*>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
template __declspec(noinline) std::map<int, PathNode*>::_Mybase::~_Tree() noexcept;

template <>
template <>
// OFFSET: 0x00AD7AD0
// FUNCTION: fn_17858
constexpr void std::vector<PathCell,std::allocator<PathCell> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

#include "Contents/Movement/MovementRouteInterpolation.h"
#include "Contents/Movement/TerrainPathSearch.h"
#include "Utility/Math/AffineMatrix.h"

template <>
// OFFSET: 0x00ADA340
// FUNCTION: fn_17897
__declspec(noinline) constexpr auto std::vector<PathCell,std::allocator<PathCell> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}
