#pragma once

#include <map>

#include "Contents/Sprites/SpriteLayerDrawing.h"
#include "Contents/Actors/AccessoryId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Contents/Sprites/SpriteRidingPolicy.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Script/LuaScript.h"
#include "Utility/Text/FormatString.h"
#include <cstring>
#include <tuple>

template <>
// OFFSET: 0x00642160
// FUNCTION: fn_04819
inline std::_Tree_val<std::_Tree_simple_types<std::pair<const int,SpriteLayerQuad>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,SpriteLayerQuad>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

template <>
// OFFSET: 0x00642370
// FUNCTION: fn_04820
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,SpriteLayerResources>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,SpriteLayerResources>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x0063F110
// FUNCTION: fn_04804
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,SpriteLayerResources,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerResources> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,SpriteLayerResources,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerResources> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x0063F0C0
// FUNCTION: fn_04803
inline auto std::_Tree<std::_Tmap_traits<int,SpriteLayerQuad,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerQuad> >,0> >::_Find_lower_bound<int>(int const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,SpriteLayerQuad,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerQuad> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x0063F340
// FUNCTION: fn_04805
inline auto std::map<int, int, std::less<int>, std::allocator<std::pair<int const, int>>>::operator[](key_type&& _Keyval) -> mapped_type& {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

template <>
// OFFSET: 0x0063F420
// FUNCTION: fn_04806
inline auto std::map<int, int, std::less<int>, std::allocator<std::pair<int const, int>>>::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}
struct SpriteLayerResources;

#include "UI/Login/FuncDrawWNDChar.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "UI/Window/UIWindow.h"

using CharacterResourceMap = std::map<int, SpriteLayerResources>;
template __forceinline std::_Tree_temp_node<CharacterResourceMap::_Mybase::_Alnode>::_Tree_temp_node(
  CharacterResourceMap::_Mybase::_Alnode&, CharacterResourceMap::_Mybase::_Nodeptr, const std::piecewise_construct_t&, std::tuple<const int&>&&, std::tuple<>&&
);

template __forceinline std::pair<std::_Tree_node<std::pair<const int, SpriteLayerResources>, void*>*, bool>
std::map<int, SpriteLayerResources>::_Try_emplace<const int&>(const int&);
template std::_Tree<std::_Tmap_traits<int, SpriteLayerResources, std::less<int>, std::allocator<std::pair<const int, SpriteLayerResources>>, false>>::~_Tree() noexcept;
template void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, SpriteLayerResources>>>::_Erase_head(
  std::allocator<std::_Tree_node<std::pair<const int, SpriteLayerResources>, void*>>&
) noexcept;
extern template std::_Tree_node<std::pair<const int, SpriteLayerResources>, void*>*
std::_Tree_val<std::_Tree_simple_types<std::pair<const int, SpriteLayerResources>>>::_Insert_node(
  std::_Tree_id<std::_Tree_node<std::pair<const int, SpriteLayerResources>, void*>*>, std::_Tree_node<std::pair<const int, SpriteLayerResources>, void*>* const
) noexcept;

template <>
// OFFSET: 0x007E6590
// FUNCTION: fn_09734
constexpr __declspec(allocator) std::_List_node<int,void *>* std::allocator<std::_List_node<int,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<int,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x007E65F0
// FUNCTION: fn_09735
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,int>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,int>,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<int const ,int>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x007E3DD0
// FUNCTION: fn_09726
inline std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,int> > > >& std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,int> > > >::operator--() noexcept {
  _Mybase::operator--();
  return *this;
}

template <>
template <>
// OFFSET: 0x007E37B0
// FUNCTION: fn_09723
inline auto std::list<int,std::allocator<int> >::_Emplace<int const &>(const _Nodeptr _Where, int const & _Val) -> _Nodeptr {
  size_type& _Mysize = _Mypair._Myval2._Mysize;
  if (_Mysize == max_size()) {
    std::_Xlength_error("list too long");
  }

  std::_List_node_emplace_op2<_Alnode> _Op{_Getal(), std::forward<int const &>(_Val)};
  ++_Mysize;
  return _Op._Transfer_before(_Where);
}
