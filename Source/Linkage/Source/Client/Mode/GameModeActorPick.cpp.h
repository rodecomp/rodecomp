#pragma once

#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Contents/Items/BarterMarketItemMgr.h"

template int std::_Traits_compare<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template std::vector<char>::vector(const std::size_t, const char&, const std::allocator<char>&);
extern template std::string& std::string::operator=(std::string&&) noexcept;
extern template std::string& std::string::operator=(const char* const);
template std::unordered_set<std::uint32_t>::size_type std::_Hash<std::_Uset_traits<std::uint32_t, std::_Uhash_compare<std::uint32_t, std::hash<std::uint32_t>, std::equal_to<std::uint32_t>>, std::allocator<std::uint32_t>, false>>::erase(const std::uint32_t&) noexcept;
template void std::_Tree<std::_Tmap_traits<std::uint32_t, std::pair<int, int>, std::less<std::uint32_t>, std::allocator<std::pair<const std::uint32_t, std::pair<int, int>>>, false>>::clear() noexcept;
template void std::_Tree<std::_Tmap_traits<std::uint32_t, MiniMapMember, std::less<std::uint32_t>, std::allocator<std::pair<const std::uint32_t, MiniMapMember>>, false>>::clear() noexcept;
template std::_Tree_node<std::pair<const int, MultiIllustrationWindow>, void*>* std::allocator<std::_Tree_node<std::pair<const int, MultiIllustrationWindow>, void*>>::allocate(const std::size_t);
template std::_List_node<UIWindow*, void*>* std::allocator<std::_List_node<UIWindow*, void*>>::allocate(const std::size_t);
template BarterChunk16* std::allocator<BarterChunk16>::allocate(const std::size_t);

template void std::vector<SearchStoreResult>::clear() noexcept;
