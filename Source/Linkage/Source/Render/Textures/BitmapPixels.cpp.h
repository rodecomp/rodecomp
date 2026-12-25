#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// OFFSET: 0x00548B90
// FUNCTION: fn_01861
template <>
constexpr void std::vector<unsigned long>::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

#include "Contents/Configuration/ServiceConfiguration.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Textures/BitmapPixels.h"
#include "Render/RenderSystemBase.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Surface.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include <algorithm>
#include <cstring>
#include <vector>

template <>
// OFFSET: 0x00545950
// FUNCTION: fn_01833
constexpr std::vector<unsigned long,std::allocator<unsigned long> >::~vector() noexcept {
  _Tidy();
}
