#pragma once

#include "Contents/Movement/TerrainPathSearch.h"
#include "Resource/World/TerrainResource.h"

template __declspec(noinline) std::map<int, PathNode*>::_Mybase::~_Tree() noexcept;


// OFFSET: 0x00AD83D0
// FUNCTION: fn_17863
template <>
__declspec(noinline) constexpr std::vector<PathNode *, std::allocator<PathNode *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00AD84F0
// FUNCTION: fn_17864
template <>
__declspec(noinline) constexpr std::vector<PathNode, std::allocator<PathNode>>::~vector() noexcept {
  this->_Tidy();
}
