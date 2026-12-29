#pragma once

#include "Contents/Effects/Skills/BindTrapEffect.h"

// OFFSET: 0x006FB370
// FUNCTION: fn_06904
template <>
constexpr std::vector<CParticle *, std::allocator<CParticle *>>::~vector() noexcept {
  this->_Tidy();
}
