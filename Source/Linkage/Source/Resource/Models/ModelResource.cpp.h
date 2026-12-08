#pragma once

#include "Client/Application/ErrorDialog.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Client/Session/Session.h"
#include "Contents/Jobs/JobId.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Models/AnimatedModelResource.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Resource/ResourceMgr.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <list>
#include <string>
#include <vector>

template <>
// OFFSET: 0x00561E40
// FUNCTION: fn_02171
constexpr std::vector<CTexture *,std::allocator<CTexture *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00756350
// FUNCTION: fn_07991
constexpr std::vector<ModelPositionKey,std::allocator<ModelPositionKey> >::~vector() noexcept {
  _Tidy();
}
