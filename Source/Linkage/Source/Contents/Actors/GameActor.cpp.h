#pragma once
#include <set>

#include <list>

class CGameObject;

extern template void std::list<CGameObject*>::push_back(CGameObject*&&);

template <>
// OFFSET: 0x00CC4900
// FUNCTION: fn_21167
inline auto std::_Tree<std::_Tset_traits<int,std::less<int>,std::allocator<int>,0> >::erase(const key_type& _Keyval) noexcept(noexcept(std::declval<const _Tree&>()._Eqrange(_Keyval))) -> size_type {
  const auto _Where = _Eqrange(_Keyval);
  const _Unchecked_const_iterator _First(_Where.first, nullptr);
  const _Unchecked_const_iterator _Last(_Where.second, nullptr);
  const auto _Num = static_cast<size_type>(std::distance(_First, _Last));
  _Erase_unchecked(_First, _Last);
  return _Num;
}
