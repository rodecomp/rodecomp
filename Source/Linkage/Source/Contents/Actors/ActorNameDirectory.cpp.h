#pragma once

#include "Contents/Actors/ActorNameCard.h"
#include <algorithm>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
using ActorNameCardTree = std::_Tree<std::_Tmap_traits<
  std::uint32_t, CActorNameCard, std::less<std::uint32_t>,
  std::allocator<std::pair<const std::uint32_t, CActorNameCard>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const std::uint32_t, CActorNameCard>, void*>*>
ActorNameCardTree::_Find_lower_bound<std::uint32_t>(const std::uint32_t&) const;
template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const std::uint32_t, CActorNameCard>, void*>*>
ActorNameCardTree::_Find_lower_bound<std::uint32_t>(const std::uint32_t&) const;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

template <>
// OFFSET: 0x005C1C50
// FUNCTION: fn_03524
inline auto std::_Tree<std::_Tmap_traits<unsigned int,CActorNameCard,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,CActorNameCard> >,0> >::erase(const key_type& _Keyval) noexcept(noexcept(std::declval<const _Tree&>()._Eqrange(_Keyval))) -> size_type {
  const auto _Where = _Eqrange(_Keyval);
  const _Unchecked_const_iterator _First(_Where.first, nullptr);
  const _Unchecked_const_iterator _Last(_Where.second, nullptr);
  const auto _Num = static_cast<size_type>(std::distance(_First, _Last));
  _Erase_unchecked(_First, _Last);
  return _Num;
}
