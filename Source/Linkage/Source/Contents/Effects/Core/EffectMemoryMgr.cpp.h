#pragma once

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
