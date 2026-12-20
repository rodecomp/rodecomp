#pragma once

#include "Contents/Actors/ActorNameCard.h"

#include <map>

template __declspec(noinline) std::_Tree_find_result<std::map<unsigned int, CActorNameCard>::_Mybase::_Nodeptr> std::map<unsigned int, CActorNameCard>::_Mybase::_Find_lower_bound<unsigned int>(const unsigned int&) const;
template <>
// OFFSET: 0x005BF5E0
// FUNCTION: fn_03494
inline CActorNameCard & std::map<unsigned int,CActorNameCard,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,CActorNameCard> > >::operator[](unsigned int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

// OFFSET: 0x005BF360
// FUNCTION: fn_03492
template <>
inline std::deque<unsigned int, std::allocator<unsigned int>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

template <>
// OFFSET: 0x005BF6E0
// FUNCTION: fn_03495
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CActorNameCard> > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CActorNameCard> > >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CActorNameCard> > >::_Min(_Ptr->_Right);
  }

  return *this;
}
template __declspec(noinline) std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CActorNameCard> > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CActorNameCard> > >,std::_Iterator_base0>::operator++() noexcept;

template <>
template <>
// OFFSET: 0x005BED80
// FUNCTION: fn_03488
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CActorNameCard> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned int const ,CActorNameCard>,void *> >>(std::allocator<std::_Tree_node<std::pair<unsigned int const ,CActorNameCard>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned int const ,CActorNameCard>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x005C1B70
// FUNCTION: fn_03521
inline void std::deque<CActorNameCardHolder::Request,std::allocator<CActorNameCardHolder::Request> >::_Tidy() noexcept {
  _Orphan_all();
  _Alpty _Almap(_Getal());
  while (!empty()) {
    pop_back();
  }

  for (size_type _Block = _Mapsize(); 0 < _Block;) {
    if (_Map()[--_Block]) {
      _Getal().deallocate(_Map()[_Block], _Block_size);
      std::_Destroy_in_place(_Map()[_Block]);
    }
  }

  if (_Map() != _Mapptr()) {
    _Almap.deallocate(_Map(), _Mapsize());
  }

  _Mapsize() = 0;
  _Map() = _Mapptr();
}

#include <string>
#include <vector>

template __declspec(noinline) void std::vector<std::string>::_Tidy() noexcept;
template std::vector<std::string>::~vector() noexcept;

#include "Linkage/Source/Contents/Tables/StringVectorDestructor.h"

#include <map>

template __forceinline bool std::less<std::string>::operator()(const std::string&, const std::string&) const;
template __forceinline int std::string::compare(const std::string&) const noexcept;
template __forceinline std::_Tree_find_result<std::_Tree_node<std::pair<const std::string, int>, void*>*> std::map<std::string, int>::_Mybase::_Find_lower_bound<std::string>(const std::string&) const;
template std::pair<std::_Tree_node<std::pair<const std::string, int>, void*>*, bool> std::map<std::string, int>::_Try_emplace<std::string>(std::string&&);

#include "Client/Session/Session.h"

template __declspec(noinline) void std::_Destroy_range<std::allocator<SearchStoreResult>>(SearchStoreResult*, SearchStoreResult* const, std::allocator<SearchStoreResult>&) noexcept;
template void std::vector<SearchStoreResult>::_Destroy(SearchStoreResult*, SearchStoreResult*);

#include "Contents/Items/BarterMarketItemMgr.h"

template __declspec(noinline) void std::vector<BarterChunk16>::_Buy_raw(const std::size_t);
template std::vector<BarterChunk16>::vector(const std::vector<BarterChunk16>&);

#include "Linkage/Source/UI/Shop/BarterChunkVectorCopy.h"

#include "Contents/Achievement/AchievementMgr.h"

template std::pair<int, AchievementInfo>::pair(int&, AchievementInfo&);

#include "Contents/Rodex/RodexMailStore.h"

template std::map<__int64, RodexMail, std::greater<__int64>>::_Mybase::iterator std::map<__int64, RodexMail, std::greater<__int64>>::_Mybase::find(const __int64&);

template __declspec(noinline) void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, std::pair<int, int>>>>::_Erase_head<std::allocator<std::_Tree_node<std::pair<const int, std::pair<int, int>>, void*>>>(std::allocator<std::_Tree_node<std::pair<const int, std::pair<int, int>>, void*>>&) noexcept;
template void std::vector<std::map<int, std::pair<int, int>>>::_Tidy() noexcept;

#include "Linkage/Source/Contents/Time/MapPairVectorTidy.h"
#include "Contents/Party/PartyBookingMgr.h"

template __declspec(noinline) void std::vector<PartyBookingMapInfo>::_Tidy() noexcept;
template void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, std::vector<PartyBookingMapInfo>>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int, std::vector<PartyBookingMapInfo>>, void*>>>(std::allocator<std::_Tree_node<std::pair<const int, std::vector<PartyBookingMapInfo>>, void*>>&, std::_Tree_node<std::pair<const int, std::vector<PartyBookingMapInfo>>, void*>*) noexcept;

#include <set>

template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<int, void*>*> std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false>>::_Find_lower_bound<int>(const int&) const;
template std::pair<std::set<int>::iterator, bool> std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false>>::insert<0, 0>(const int&);

#include "Contents/Hotkeys/UserHotkeyMgr.h"

#include <list>

template std::list<CUserHotkeyMgr::Hotkey>::list(const std::list<CUserHotkeyMgr::Hotkey>&);
