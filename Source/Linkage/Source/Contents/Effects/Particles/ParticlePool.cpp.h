#pragma once

#include "Contents/Effects/Particles/ParticlePool.h"

#include <map>

template <>
// OFFSET: 0x00B40600
// FUNCTION: fn_18852
inline bool & std::map<CParticle *,bool,std::less<CParticle *>,std::allocator<std::pair<CParticle * const,bool> > >::operator[](CParticle * const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
template <>
// OFFSET: 0x00B40230
// FUNCTION: fn_18847
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<CParticle * const,bool>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<CParticle * const,bool>,void *>>>(std::allocator<std::_Tree_node<std::pair<CParticle * const,bool>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<CParticle * const,bool>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00B403F0
// FUNCTION: fn_18850
template <>
std::_Tree<std::_Tmap_traits<CParticle *, bool, std::less<CParticle *>, std::allocator<std::pair<CParticle * const, bool>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x00B406E0
// FUNCTION: fn_18853
inline std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<CParticle * const,bool> > > >& std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<CParticle * const,bool> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

// OFFSET: 0x00B40910
// FUNCTION: fn_18859
template <>
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<CParticle * const,bool> > >::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept -> _Nodeptr {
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

  if (_Loc._Child == std::_Tree_child::_Right) {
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
