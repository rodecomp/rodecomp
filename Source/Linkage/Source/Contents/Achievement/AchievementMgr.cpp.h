#pragma once
struct AchievementReward;
#include <vector>
template <>
constexpr std::vector<AchievementReward,std::allocator<AchievementReward> >::~vector() noexcept;

#include <vector>
struct AchievementReward;
template <>
template <>
constexpr auto std::vector<AchievementReward,std::allocator<AchievementReward> >::_Ucopy<AchievementReward *>(AchievementReward * _First, AchievementReward * _Last, pointer _Dest) -> pointer;

#include <cstddef>
#include <string>
#include <map>
struct AchievementInfo;

template <>
// OFFSET: 0x00551CA0
// FUNCTION: fn_49404
inline std::map<int, std::vector<int>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x0066CB40
// FUNCTION: fn_49405
inline std::map<int, AchievementInfo>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

#include "Contents/Achievement/AchievementMgr.h"
#include "Client/Session/Session.h"
#include "Script/NLuaState.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <map>
#include <memory>
#include <vector>

template <>
// OFFSET: 0x0066CF90
// FUNCTION: fn_05307
inline AchievementInfo& std::map<int, AchievementInfo, std::less<int>, std::allocator<std::pair<int const, AchievementInfo>>>::operator[](int const& _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x0066D090
// FUNCTION: fn_05308
inline std::vector<int,std::allocator<int> > & std::map<int,std::vector<int,std::allocator<int> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > > >::operator[](int && _Keyval) {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

template <>
// OFFSET: 0x0066D190
// FUNCTION: fn_05309
inline std::vector<int,std::allocator<int> > & std::map<int,std::vector<int,std::allocator<int> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x0066FD60
// FUNCTION: fn_05333
constexpr void std::vector<AchievementReward,std::allocator<AchievementReward> >::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
// OFFSET: 0x0066FE30
// FUNCTION: fn_05335
constexpr __declspec(allocator) AchievementReward * std::allocator<AchievementReward>::allocate(const size_t _Count) {
  return static_cast<AchievementReward *>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

extern template int std::_Traits_compare<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;

template <>
// OFFSET: 0x0066FB50
// FUNCTION: fn_05332
inline std::_Tree_val<std::_Tree_simple_types<std::pair<int const,AchievementInfo>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,AchievementInfo>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

#include "Contents/Achievement/AchievementMgr.h"
#include "Client/Session/Session.h"
#include "Script/NLuaState.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <new>
#include <utility>
#include <windows.h>
template __declspec(noinline) int* std::allocator<int>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<int>::_Change_array(int* const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x0066BFB0
// FUNCTION: fn_05292
constexpr void std::vector<AchievementReward,std::allocator<AchievementReward> >::_Assign_range<AchievementReward *>(AchievementReward * _First, AchievementReward * _Last, std::forward_iterator_tag) {
  const auto _Newsize = _Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if constexpr (std::conjunction_v<std::bool_constant<std::_Ptr_copy_cat<AchievementReward *, AchievementReward*>::_Trivially_copyable>,
                    std::_Uses_default_construct<_Alty, AchievementReward*, decltype(*_First)>,
                    std::_Uses_default_destroy<_Alty, AchievementReward*>>) {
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

    AchievementReward * const _Mid = std::next(_First, static_cast<difference_type>(_Oldsize));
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
// OFFSET: 0x0066C190
// FUNCTION: fn_05294
constexpr auto std::vector<AchievementReward,std::allocator<AchievementReward> >::_Emplace_reallocate<AchievementReward>(const pointer _Whereptr, AchievementReward&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<AchievementReward>(_Val0));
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
// OFFSET: 0x0066C410
// FUNCTION: fn_05296
inline auto std::_Tree<std::_Tmap_traits<int,AchievementInfo,std::less<int>,std::allocator<std::pair<int const ,AchievementInfo> >,0> >::_Find_lower_bound<int>(int const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,AchievementInfo,std::less<int>,std::allocator<std::pair<int const ,AchievementInfo> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x0066C340
// FUNCTION: fn_05295
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,AchievementInfo> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,AchievementInfo>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,AchievementInfo>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,AchievementInfo>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x0066C4B0
// FUNCTION: fn_05298
constexpr auto std::vector<AchievementReward,std::allocator<AchievementReward> >::_Ucopy<AchievementReward *>(AchievementReward * _First, AchievementReward * _Last, pointer _Dest) -> pointer {
  return std::_Uninitialized_copy(_First, _Last, _Dest, _Getal());
}

template <>
template <>
// OFFSET: 0x0066C460
// FUNCTION: fn_05297
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<int,std::allocator<int> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,0> >::_Find_lower_bound<int>(int const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::vector<int,std::allocator<int> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x0066CDD0
// FUNCTION: fn_05305
constexpr std::vector<AchievementReward,std::allocator<AchievementReward> >::~vector() noexcept {
    _Tidy();
}
template __forceinline std::basic_string<char>::~basic_string();
