#pragma once

#include "Client/Session/Session.h"

using SummonHpTree =
  std::_Tree<std::_Tmap_traits<std::int64_t, std::int64_t, std::less<std::int64_t>, std::allocator<std::pair<const std::int64_t, std::int64_t>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const std::int64_t, std::int64_t>, void*>*>
SummonHpTree::_Find_lower_bound<std::int64_t>(const std::int64_t&) const;
extern template std::string::basic_string(const std::string&);
extern template TrackedAchievementObjective* std::vector<TrackedAchievementObjective>::_Ucopy<TrackedAchievementObjective*>(TrackedAchievementObjective*, TrackedAchievementObjective*, TrackedAchievementObjective*);
extern template TrackedAchievementObjective* std::allocator<TrackedAchievementObjective>::allocate(std::size_t);
template std::vector<TrackedAchievementObjective>::~vector() noexcept;

// OFFSET: 0x00E04030
// FUNCTION: fn_47474
template void std::vector<std::pair<const char*, int>>::push_back(const std::pair<const char*, int>&);

template <>
// OFFSET: 0x00DC2870
// FUNCTION: fn_22759
inline std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,MapPosEntry,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,MapPosEntry> > >::map() : _Mybase(key_compare()) {}
