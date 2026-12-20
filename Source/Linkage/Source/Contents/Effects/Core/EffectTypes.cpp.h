#pragma once

#include "Contents/Effects/Core/EffectTypes.h"
#include <unordered_map>

#include "Linkage/Source/Contents/Effects/Core/IntHashVecGrowth.h"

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
