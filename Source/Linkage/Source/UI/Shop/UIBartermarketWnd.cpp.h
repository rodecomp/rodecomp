#pragma once

#include "UI/Shop/UIBartermarketWnd.h"
#include "Render/Text/FontCache.h"
#include <format>

extern template std::vector<int>::vector(const std::vector<int>&);
extern template std::vector<const char*>::vector(const std::vector<const char*>&);
// OFFSET: 0x00840010
// FUNCTION: fn_10537
template <> inline std::map<int, int>::map(const map& _Right) : _Mybase(_Right, _Alnode_traits::select_on_container_copy_construction(_Right._Getal())) {
}
template std::vector<int>::~vector() noexcept;
template std::vector<const char*>::~vector() noexcept;
template __forceinline std::pair<bool, BarterMarketItem> std::make_pair<bool, BarterMarketItem&>(bool&&, BarterMarketItem&);
template std::pair<bool, BarterMarketEntry> std::make_pair<bool, BarterMarketEntry&>(bool&&, BarterMarketEntry&);


template void std::vector<BarterChunk16>::_Buy_raw(const std::size_t);

template <>
template <>
// OFFSET: 0x0083FE10
// FUNCTION: fn_10535
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::_Find_lower_bound<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
      _Result._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Result._Location._Child = std::_Tree_child::_Left;
      _Result._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }

  return _Result;
}

template <>
// OFFSET: 0x00844A90
// FUNCTION: fn_10565
inline auto std::list<ITEM_INFO,std::allocator<ITEM_INFO> >::erase(const const_iterator _First, const const_iterator _Last) noexcept -> iterator {
  std::_Adl_verify_range(_First, _Last);
  return _Make_iter(_Unchecked_erase(_First._Ptr, _Last._Ptr));
}

template <>
// OFFSET: 0x0083FEA0
// FUNCTION: fn_10536
inline std::list<BarterMarketItem,std::allocator<BarterMarketItem> >::list(const list& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alnode_traits::select_on_container_copy_construction(_Right._Getal())) {
  _Construct_range_unchecked(_Right._Unchecked_begin(), _Right._Unchecked_end());
}

// OFFSET: 0x008402A0
// FUNCTION: fn_47698
template std::pair<std::string, int>::~pair();
