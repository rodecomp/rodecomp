#pragma once

#include "Contents/Effects/Skills/PowderingEffect.h"

// OFFSET: 0x00708F20
// FUNCTION: fn_07086
template <>
constexpr std::vector<CSpriteParticle *, std::allocator<CSpriteParticle *>>::~vector() noexcept {
  this->_Tidy();
}
