#pragma once

#include "Contents/Movement/TerrainPathSearch.h"
#include "Resource/World/TerrainResource.h"

extern template std::map<int, PathNode*>::_Mybase::~_Tree() noexcept; 

// OFFSET: 0x00AD83D0
// FUNCTION: fn_17863
template <>
constexpr std::vector<PathNode *, std::allocator<PathNode *>>::~vector() noexcept;

// OFFSET: 0x00AD84F0
// FUNCTION: fn_17864
template <>
constexpr std::vector<PathNode, std::allocator<PathNode>>::~vector() noexcept;
