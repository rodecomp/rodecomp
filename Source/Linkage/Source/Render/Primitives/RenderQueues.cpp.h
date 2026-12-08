#pragma once

#include "Render/Primitives/DepthAlpha.h"
#include "Render/Primitives/RenderCommandPool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include <algorithm>

template <>
// OFFSET: 0x00560930
// FUNCTION: fn_02159
inline constexpr void std::vector<DepthPrimitive,std::allocator<DepthPrimitive>>::push_back(value_type&& _Val) {
  emplace_back(std::move(_Val));
}
