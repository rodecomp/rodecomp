#pragma once

#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include <map>

#include <cstddef>
#include <string>

#include <list>
#include <vector>

template <>
// OFFSET: 0x00714000
// FUNCTION: fn_07254
inline void std::list<CEZ2STRParticle *,std::allocator<CEZ2STRParticle *> >::push_back(value_type&& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, std::move(_Val));
}

template <>
// OFFSET: 0x00714CC0
// FUNCTION: fn_07262
inline CFromTheAbyssEffect::AbyssWave & std::map<__int64,CFromTheAbyssEffect::AbyssWave,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssWave> > >::operator[](__int64 const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00714DD0
// FUNCTION: fn_07263
inline CFromTheAbyssEffect::AbyssParticle & std::map<__int64,CFromTheAbyssEffect::AbyssParticle,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> > >::operator[](__int64 const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x0071B6A0
// FUNCTION: fn_07314
constexpr void std::vector<CEZ2STRParticle *,std::allocator<CEZ2STRParticle *> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);

  const pointer _Newvec = _Getal().allocate(_Newcapacity);

  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}

template <>
// OFFSET: 0x0071F540
// FUNCTION: fn_07343
inline void std::list<CParticle *,std::allocator<CParticle *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);

template <>
// OFFSET: 0x007163E0
// FUNCTION: fn_07272
std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const,CFromTheAbyssEffect::AbyssWave>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const,CFromTheAbyssEffect::AbyssWave>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x00714120
// FUNCTION: fn_07256
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle>,void *> > >(std::allocator<std::_Tree_node<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00714190
// FUNCTION: fn_07257
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssWave,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssWave> >,0> >::_Find_lower_bound<__int64>(const __int64& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssWave,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssWave> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x007141F0
// FUNCTION: fn_07258
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssParticle,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> >,0> >::_Find_lower_bound<__int64>(const __int64& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssParticle,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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
