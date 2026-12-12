#pragma once
#include <deque>

#include "Contents/Effects/Core/EffectMemoryPool.h"

namespace {

  template class CEffectMemoryPool<CParticle>;
  template class CEffectMemoryPool<CEZ2STRParticle>;
  template void CEffectMemoryPool<CSpriteParticle>::Free(CParticle* particle);
template void CEffectMemoryPool<CMultiTexParticle>::Free(CParticle* particle);


}

// OFFSET: 0x00B814E0
// FUNCTION: fn_19255
template <>
std::deque<CEZ2STRParticle *, std::allocator<CEZ2STRParticle *>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

// OFFSET: 0x00B815B0
// FUNCTION: fn_19256
template <>
std::deque<CMultiTexParticle *, std::allocator<CMultiTexParticle *>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

// OFFSET: 0x00B81680
// FUNCTION: fn_19257
template <>
std::deque<CParticle *, std::allocator<CParticle *>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

// OFFSET: 0x00B81750
// FUNCTION: fn_19258
template <>
std::deque<CSpriteParticle *, std::allocator<CSpriteParticle *>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

template <>
// OFFSET: 0x00B82780
// FUNCTION: fn_19280
inline void std::deque<CEZ2STRParticle *,std::allocator<CEZ2STRParticle *> >::_Growmap(size_type _Count) {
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
// OFFSET: 0x00B82930
// FUNCTION: fn_19281
inline void std::deque<CMultiTexParticle *,std::allocator<CMultiTexParticle *> >::_Growmap(size_type _Count) {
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
// OFFSET: 0x00B82AE0
// FUNCTION: fn_19282
inline void std::deque<CParticle *,std::allocator<CParticle *> >::_Growmap(size_type _Count) {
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
// OFFSET: 0x00B82C90
// FUNCTION: fn_19283
inline void std::deque<CSpriteParticle *,std::allocator<CSpriteParticle *> >::_Growmap(size_type _Count) {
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
