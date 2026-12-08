#pragma once

#include <deque>
#include "Utility/Async/NMessageQueue.h"

template <>
// OFFSET: 0x00736740
// FUNCTION: fn_07625
inline void std::deque<NMessageQueue::Record,std::allocator<NMessageQueue::Record> >::_Growmap(size_type _Count) {
  _Alpty _Almap(_Getal());
  size_type _Newsize = 0 < _Mapsize() ? _Mapsize() : 1;
  while (_Newsize - _Mapsize() < _Count || _Newsize < _Minimum_map_size) {
    if (max_size() / _Block_size - _Newsize < _Newsize) {
      _Xlen();
    }

    _Newsize *= 2;
  }
  _Count = _Newsize - _Mapsize();

  size_type _Myboff = _Myoff() / _Block_size;
  _Mapptr _Newmap = _Almap.allocate(_Mapsize() + _Count);
  _Mapptr _Myptr = _Newmap + _Myboff;

  _Myptr = std::uninitialized_copy(_Map() + _Myboff, _Map() + _Mapsize(), _Myptr);
  if (_Myboff <= _Count) {
    _Myptr = std::uninitialized_copy(_Map(), _Map() + _Myboff, _Myptr);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count - _Myboff);
    std::_Uninitialized_value_construct_n_unchecked1(_Newmap, _Myboff);
  } else {
    std::uninitialized_copy(_Map(), _Map() + _Count, _Myptr);
    _Myptr = std::uninitialized_copy(_Map() + _Count, _Map() + _Myboff, _Newmap);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count);
  }

  std::_Destroy_range(_Map() + _Myboff, _Map() + _Mapsize());
  if (_Map() != _Mapptr()) {
    _Almap.deallocate(_Map(), _Mapsize());
  }

  _Map() = _Newmap;
  _Mapsize() += _Count;
}

template <>
// OFFSET: 0x007368E0
// FUNCTION: fn_07626
inline void std::deque<NMessageQueue::Record,std::allocator<NMessageQueue::Record> >::_Tidy() noexcept {
  _Orphan_all();

  _Alpty _Almap(_Getal());
  while (!empty()) {
    pop_back();
  }

  for (size_type _Block = _Mapsize(); 0 < _Block;) {
    if (_Map()[--_Block]) {
      _Getal().deallocate(_Map()[_Block], _Block_size);
      std::_Destroy_in_place(_Map()[_Block]);
    }
  }

  if (_Map() != _Mapptr()) {
    _Almap.deallocate(_Map(), _Mapsize());
  }

  _Mapsize() = 0;
  _Map() = _Mapptr();
}
