#pragma once

#include "Contents/Effects/Core/EffectTypes.h"
#include <unordered_map>

template <>
// OFFSET: 0x00C40880
// FUNCTION: fn_20126
inline void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,int>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  auto& _Alvec = _Mypair._Get_first();
  if (_Oldsize < _Cells) {
    const auto _Newvec = _Alvec.allocate(_Cells);
    if (_Oldsize != 0) {
      _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
      _Alvec.deallocate(_Mypair._Myval2._Myfirst, _Oldsize);
    }

    _Mypair._Myval2._Myfirst = _Newvec;
    const auto _Newend = _Newvec + _Cells;
    _Mypair._Myval2._Mylast = _Newend;
    _Mypair._Myval2._Myend = _Newend;
    std::uninitialized_fill(_Newvec, _Newend, _Val);
  } else {
    std::fill(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast, _Val);
  }
}

template <>
// OFFSET: 0x00C40B20
// FUNCTION: fn_20128
inline auto std::_Hash<std::_Umap_traits<int,int,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int>>,std::allocator<std::pair<const int,int>>,false>>::_Insert_new_node_before(const std::size_t _Hashval, const _Nodeptr _Insert_before, const _Nodeptr _Newnode) noexcept -> _Nodeptr {
  const _Nodeptr _Insert_after = _Insert_before->_Prev;
  ++_List._Mypair._Myval2._Mysize;
  std::_Construct_in_place(_Newnode->_Next, _Insert_before);
  std::_Construct_in_place(_Newnode->_Prev, _Insert_after);
  _Insert_after->_Next = _Newnode;
  _Insert_before->_Prev = _Newnode;

  const auto _Head = _List._Mypair._Myval2._Myhead;
  const auto _Bucket_array = _Vec._Mypair._Myval2._Myfirst;
  const size_type _Bucket = _Hashval & _Mask;
  _Unchecked_iterator& _Bucket_lo = _Bucket_array[_Bucket << 1];
  _Unchecked_iterator& _Bucket_hi = _Bucket_array[(_Bucket << 1) + 1];
  if (_Bucket_lo._Ptr == _Head) {
    _Bucket_lo._Ptr = _Newnode;
    _Bucket_hi._Ptr = _Newnode;
  } else if (_Bucket_lo._Ptr == _Insert_before) {
    _Bucket_lo._Ptr = _Newnode;
  } else if (_Bucket_hi._Ptr == _Insert_after) {
    _Bucket_hi._Ptr = _Newnode;
  }

  return _Newnode;
}

template <>
// OFFSET: 0x00C40B80
// FUNCTION: fn_20129
inline void std::_Hash<std::_Umap_traits<int,int,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int>>,std::allocator<std::pair<const int,int>>,false>>::_Rehash_for_1() {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  const auto _Newsize = _Oldsize + 1;
  _Forced_rehash(_Desired_grow_bucket_count(_Newsize));
}
