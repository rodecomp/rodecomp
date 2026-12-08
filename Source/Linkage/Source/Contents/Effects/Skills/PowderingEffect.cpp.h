#pragma once

#include "Contents/Effects/Skills/PowderingEffect.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include <algorithm>
#include <cstdlib>

// OFFSET: 0x00708F20
// FUNCTION: fn_07086
template <>
constexpr std::vector<CSpriteParticle *, std::allocator<CSpriteParticle *>>::~vector() noexcept {
  this->_Tidy();
}
