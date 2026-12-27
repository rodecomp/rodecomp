#pragma once

#include <cstddef>
#include <string>

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

#include <map>
struct ModelTextureTransform;
extern template std::_Tree<std::_Tmap_traits<int, ModelTextureTransform, std::less<int>, std::allocator<std::pair<int const, ModelTextureTransform>>, 0>>::~_Tree() noexcept;
extern template std::map<int, ModelTextureTransform>::~map() noexcept;
