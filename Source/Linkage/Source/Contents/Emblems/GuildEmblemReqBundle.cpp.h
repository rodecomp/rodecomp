#pragma once

#include "Contents/Emblems/GuildEmblemReqBundle.h"
#include <deque>

template void std::deque<CGuildEmblemReqBundle::Recent>::push_back(CGuildEmblemReqBundle::Recent&&);
template void std::deque<CGuildEmblemReqBundle::Recent>::_Emplace_back_internal(CGuildEmblemReqBundle::Recent&&);

// OFFSET: 0x0065C6C0
// FUNCTION: fn_05151
template <>
std::deque<std::pair<unsigned int, unsigned int>, std::allocator<std::pair<unsigned int, unsigned int>>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

// OFFSET: 0x0065C790
// FUNCTION: fn_05152
template <>
std::deque<CGuildEmblemReqBundle::Recent, std::allocator<CGuildEmblemReqBundle::Recent>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

template <>
// OFFSET: 0x0065CEE0
// FUNCTION: fn_05157
inline void std::deque<CGuildEmblemReqBundle::Recent,std::allocator<CGuildEmblemReqBundle::Recent> >::_Growmap(size_type _Count) {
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
// OFFSET: 0x0065CD30
// FUNCTION: fn_05156
inline void std::deque<std::pair<unsigned int,unsigned int>,std::allocator<std::pair<unsigned int,unsigned int> > >::_Growmap(size_type _Count) {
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
// OFFSET: 0x0065D0A0
// FUNCTION: fn_05160
inline void std::deque<std::pair<unsigned int,unsigned int>,std::allocator<std::pair<unsigned int,unsigned int> > >::pop_front() noexcept {
  size_type _Block = _Getblock(_Myoff());
  _Alty_traits::destroy(_Getal(), std::_Unfancy(_Map()[_Block] + _Myoff() % _Block_size));
  if (--_Mysize() == 0) {
    _Myoff() = 0;
  } else {
    ++_Myoff();
  }
}
