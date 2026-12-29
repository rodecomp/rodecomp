#pragma once

#include "Render/Primitives/LightmappedPrimitive.h"

template LightmappedPrimitive** std::allocator<LightmappedPrimitive*>::allocate(const std::size_t);
