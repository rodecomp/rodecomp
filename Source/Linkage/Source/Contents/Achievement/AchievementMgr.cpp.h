#pragma once

#include <cstddef>
#include <string>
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
inline AchievementInfo & std::map<int,AchievementInfo,std::less<int>,std::allocator<std::pair<int const ,AchievementInfo> > >::operator[](int const & _Keyval) {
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
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,AchievementInfo>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,AchievementInfo>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
