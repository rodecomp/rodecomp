#pragma once

#include "Contents/Effects/Skills/EvilLandEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Skills/NyanggrassEffect.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"

// OFFSET: 0x006FE380
// FUNCTION: fn_06945
template <>
constexpr std::vector<CMultiTexParticle *, std::allocator<CMultiTexParticle *>>::~vector() noexcept {
  this->_Tidy();
}
