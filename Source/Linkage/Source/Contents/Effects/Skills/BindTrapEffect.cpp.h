#pragma once

#include "Contents/Effects/Skills/BindTrapEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Math/AffineMatrix.h"
#include <cstring>

// OFFSET: 0x006FB370
// FUNCTION: fn_06904
template <>
constexpr std::vector<CParticle *, std::allocator<CParticle *>>::~vector() noexcept {
  this->_Tidy();
}
