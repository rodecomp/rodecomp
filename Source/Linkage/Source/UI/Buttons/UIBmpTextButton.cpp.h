#pragma once

#include "Render/Text/FontCache.h"
#include "UI/Buttons/UIBmpTextButton.h"

template <>
// OFFSET: 0x00850ED0
// FUNCTION: fn_10687
constexpr std::vector<BitmapButtonTextStyle,std::allocator<BitmapButtonTextStyle> >::~vector() noexcept {
  _Tidy();
}
