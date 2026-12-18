#pragma once

#include <deque>
#include "Render/Primitives/LightmappedPrimitive.h"

template __forceinline LightmappedPrimitive** std::allocator<LightmappedPrimitive*>::allocate(const std::size_t);
