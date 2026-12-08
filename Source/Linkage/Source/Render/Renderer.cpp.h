#pragma once

#include "Render/Primitives/RenderVertexPool.h"
#include "Render/Textures/SpriteAtlas.h"
#include <list>
#include <unordered_map>
#include <vector>

template <>
// OFFSET: 0x00561C60
// FUNCTION: fn_47691
std::list<std::pair<const SpriteAtlas::Key, SpriteAtlasRecord*>>::~list() noexcept {
  this->_Tidy();
}
// OFFSET: 0x00561CD0
// FUNCTION: fn_47690
template std::unordered_map<SpriteAtlas::Key, SpriteAtlasRecord*, SpriteAtlas::Hash>::~unordered_map();
template __declspec(noinline) std::vector<RenderVertexPool::Vertex>::~vector();
