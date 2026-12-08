#pragma once

#include "UI/Buttons/ButtonState.h"
#include "Render/Text/FontCache.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include <cstring>
#include <vector>

template <>
// OFFSET: 0x00850ED0
// FUNCTION: fn_10687
constexpr std::vector<BitmapButtonTextStyle,std::allocator<BitmapButtonTextStyle> >::~vector() noexcept {
  _Tidy();
}
