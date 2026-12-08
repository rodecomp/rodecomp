#pragma once

#include "Contents/Actors/ActorNameCard.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include <algorithm>
#include <cstdint>
#include <windows.h>
#include <timeapi.h>

using ActorNameCardTree = std::_Tree<std::_Tmap_traits<
  std::uint32_t, CActorNameCard, std::less<std::uint32_t>,
  std::allocator<std::pair<const std::uint32_t, CActorNameCard>>, false>>;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const std::uint32_t, CActorNameCard>, void*>*>
ActorNameCardTree::_Find_lower_bound<std::uint32_t>(const std::uint32_t&) const;
template __declspec(noinline) void std::deque<std::uint32_t>::pop_front() noexcept;
template __declspec(noinline) ActorNameCardTree::iterator ActorNameCardTree::find(const std::uint32_t&);

template <>
// OFFSET: 0x005C1480
// FUNCTION: fn_03515
inline void std::deque<unsigned int,std::allocator<unsigned int> >::_Growmap(size_type _Count) {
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
// OFFSET: 0x005C1630
// FUNCTION: fn_03516
inline void std::deque<CActorNameCardHolder::Request,std::allocator<CActorNameCardHolder::Request> >::_Growmap(size_type _Count) {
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
