#pragma once

#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpriteAtlasDtorTypes.h"

#include <unordered_map>

template __declspec(noinline) std::unordered_map<SpriteAtlasKeyDtor, SpriteAtlasRecord*, SpriteAtlasHashDtor>::~unordered_map();
