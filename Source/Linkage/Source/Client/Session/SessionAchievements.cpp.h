#pragma once
#include <map>
struct AchievementRecord;
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,AchievementRecord,std::less<int>,std::allocator<std::pair<int const ,AchievementRecord> >,0> >::_Emplace<std::pair<int,AchievementRecord>>(std::pair<int,AchievementRecord>&& _Val) -> std::pair<_Nodeptr, bool>;

#include <vector>
struct TrackedAchievementObjective;
template <>
template <>
constexpr auto std::vector<TrackedAchievementObjective,std::allocator<TrackedAchievementObjective> >::_Ucopy<TrackedAchievementObjective *>(TrackedAchievementObjective * _First, TrackedAchievementObjective * _Last, pointer _Dest) -> pointer;

#include "Client/Session/Session.h"

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template std::string& std::string::assign(const char*, const std::size_t);
template std::vector<TrackedAchievementObjective>::~vector() noexcept;
template std::pair<std::_Tree_node<std::pair<const int, AchievementRecord>, void*>*, bool> std::map<int, AchievementRecord>::_Mybase::_Emplace<std::pair<int, AchievementRecord>>(std::pair<int, AchievementRecord>&&);

template <>
template <>
// OFFSET: 0x00E04420
// FUNCTION: fn_23716
constexpr auto std::vector<TrackedAchievement,std::allocator<TrackedAchievement> >::_Emplace_reallocate<TrackedAchievement const &>(const pointer _Whereptr, TrackedAchievement const & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<TrackedAchievement const &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
template <>
// OFFSET: 0x00E04640
// FUNCTION: fn_23717
constexpr auto std::vector<TrackedAchievementObjective,std::allocator<TrackedAchievementObjective> >::_Emplace_reallocate<TrackedAchievementObjective const &>(const pointer _Whereptr, TrackedAchievementObjective const & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<TrackedAchievementObjective const &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template int* std::allocator<int>::allocate(const std::size_t);
template void std::vector<int>::_Change_array(int* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x00E04170
// FUNCTION: fn_23713
constexpr void std::vector<TrackedAchievementObjective,std::allocator<TrackedAchievementObjective> >::_Assign_range<TrackedAchievementObjective *>(TrackedAchievementObjective * _First, TrackedAchievementObjective * _Last, std::forward_iterator_tag) {
  const auto _Newsize = _Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if constexpr (std::conjunction_v<std::bool_constant<std::_Ptr_copy_cat<TrackedAchievementObjective *, TrackedAchievementObjective*>::_Trivially_copyable>,
                    std::_Uses_default_construct<_Alty, TrackedAchievementObjective*, decltype(*_First)>,
                    std::_Uses_default_destroy<_Alty, TrackedAchievementObjective*>>) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
    }

    _Mylast = std::_Refancy<pointer>(std::_Copy_memmove(_First, _Last, std::_Unfancy(_Myfirst)));
    return;
  }
  auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Newsize > _Oldsize) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
      _Oldsize = 0;
    }

    TrackedAchievementObjective * const _Mid = std::next(_First, static_cast<difference_type>(_Oldsize));
    std::_Copy_unchecked(_First, _Mid, _Myfirst);
    _Mylast = _Ucopy(_Mid, _Last, _Mylast);
  } else {
    const pointer _Newlast = _Myfirst + _Newsize;
    std::_Copy_unchecked(_First, _Last, _Myfirst);
    _Destroy(_Newlast, _Mylast);
    _Mylast = _Newlast;
  }
}

template <>
template <>
// OFFSET: 0x00E04C50
// FUNCTION: fn_23720
inline auto std::_Tree<std::_Tmap_traits<int,AchievementRecord,std::less<int>,std::allocator<std::pair<int const ,AchievementRecord> >,0> >::_Find_lower_bound<int>(int const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,AchievementRecord,std::less<int>,std::allocator<std::pair<int const ,AchievementRecord> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
template <>
// OFFSET: 0x00E05D00
// FUNCTION: fn_23727
constexpr auto std::vector<TrackedAchievementObjective,std::allocator<TrackedAchievementObjective> >::_Ucopy<TrackedAchievementObjective *>(TrackedAchievementObjective * _First, TrackedAchievementObjective * _Last, pointer _Dest) -> pointer {
  return std::_Uninitialized_copy(_First, _Last, _Dest, _Getal());
}

template <>
// OFFSET: 0x00E06290
// FUNCTION: fn_23733
inline auto std::map<int,AchievementRecord,std::less<int>,std::allocator<std::pair<int const ,AchievementRecord> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
template <>
// OFFSET: 0x00E05F20
// FUNCTION: fn_23731
auto std::_Tree<std::_Tmap_traits<int,AchievementRecord,std::less<int>,std::allocator<std::pair<int const ,AchievementRecord> >,0> >::_Emplace<std::pair<int,AchievementRecord>>(std::pair<int,AchievementRecord>&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<int,AchievementRecord,std::less<int>,std::allocator<std::pair<int const ,AchievementRecord> >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  _Nodeptr _Where;
  bool _Ok;
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    _Where = _Loc._Bound;
    _Ok = false;
  } else {
    _Check_grow_by_1();
    _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<int,AchievementRecord>>(_Val))._Release();
    _Where = _Scary->_Insert_node(_Loc._Location, _Inserted);
    _Ok = true;
  }
  return {_Where, _Ok};
}
template std::basic_string<char>::~basic_string();

template void std::vector<TrackedAchievementObjective>::_Tidy() noexcept;
