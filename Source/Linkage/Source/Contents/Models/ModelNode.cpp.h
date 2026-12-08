#pragma once

#include <map>
#include "Contents/Models/ModelNode.h"

template __declspec(noinline) std::_Tree_find_result<std::map<int, ModelTextureTransform>::_Mybase::_Nodeptr>
std::map<int, ModelTextureTransform>::_Mybase::_Find_lower_bound<int>(const int&) const;

// OFFSET: 0x00AB60B0
// FUNCTION: fn_17467
template <>
std::_Tree<std::_Tmap_traits<int, ModelTextureTransform, std::less<int>, std::allocator<std::pair<int const, ModelTextureTransform>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x00AB62F0
// FUNCTION: fn_17468
template <>
constexpr std::vector<ModelFaceState, std::allocator<ModelFaceState>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00AB6390
// FUNCTION: fn_17469
template <>
constexpr std::vector<ModelScaleKey, std::allocator<ModelScaleKey>>::~vector() noexcept {
  this->_Tidy();
}
