#pragma once

#include <vector>

struct GroundLightmap;

template <>
// OFFSET: 0x00ABDB50
// FUNCTION: fn_17552
constexpr std::vector<GroundLightmap>::~vector() noexcept {
  this->_Tidy();
}

#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/World/GroundResource.h"
#include "Utility/Math/AffineMatrix.h"
