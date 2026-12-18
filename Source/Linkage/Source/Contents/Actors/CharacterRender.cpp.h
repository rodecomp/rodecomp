#pragma once
#include <map>
struct SpriteLayerQuad;
template <>
inline std::_Tree<std::_Tmap_traits<int,SpriteLayerQuad,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerQuad> >,0> >::~_Tree() noexcept;
#include "Contents/Actors/CharacterRender.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Sprites/SpriteLayerDrawing.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Contents/Sprites/SpriteRidingPolicy.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Render/Textures/SpritePixels.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Script/LuaScript.h"
#include <algorithm>
#include <cstring>
#include <list>
#include <map>
#include <string>
#include <vector>
#include <windows.h>

template <>
template <>
// OFFSET: 0x0080CEA0
// FUNCTION: fn_10095
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,SpriteLayerQuad> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,SpriteLayerQuad>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,SpriteLayerQuad>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,SpriteLayerQuad>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x0080CF10
// FUNCTION: fn_10096
inline auto std::_Tree<std::_Tmap_traits<int,SpriteLayerQuad,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerQuad> >,0>>::emplace<std::pair<int,SpriteLayerQuad> >(std::pair<int,SpriteLayerQuad>&& _Vals) -> std::pair<iterator, bool> {
  const auto _Result = _Emplace(std::forward<std::pair<int,SpriteLayerQuad> >(_Vals));
  return {iterator(_Result.first, _Get_scary()), _Result.second};
}

template <>
// OFFSET: 0x0080D060
// FUNCTION: fn_10097
constexpr std::vector<CActRes *,std::allocator<CActRes *> >::vector(const size_type _Count, CActRes * const& _Val, const std::allocator<CActRes *>& _Al)
  : _Mypair(std::_One_then_variadic_args_t{}, _Al) {
  _Construct_n_copies_of_ty(_Count, _Val);
}

template <>
// OFFSET: 0x0080D180
// FUNCTION: fn_10098
constexpr std::vector<CSprRes *,std::allocator<CSprRes *> >::vector(const size_type _Count, CSprRes * const& _Val, const std::allocator<CSprRes *>& _Al)
  : _Mypair(std::_One_then_variadic_args_t{}, _Al) {
  _Construct_n_copies_of_ty(_Count, _Val);
}

template __declspec(noinline) std::vector<CActRes*>::vector(const size_type, CActRes* const&, const std::allocator<CActRes*>&);
template __declspec(noinline) std::vector<CSprRes*>::vector(const size_type, CSprRes* const&, const std::allocator<CSprRes*>&);
template std::vector<CActRes*>::~vector() noexcept;
template std::vector<CSprRes*>::~vector() noexcept;
template void std::list<CharacterRenderDrawItem>::push_back(const CharacterRenderDrawItem&);
template __declspec(noinline) std::pair<std::map<int, SpriteLayerQuad>::iterator, bool> std::map<int, SpriteLayerQuad>::_Mybase::emplace<std::pair<int, SpriteLayerQuad>>(std::pair<int, SpriteLayerQuad>&&);
template std::map<int, SpriteLayerQuad>::_Mybase::~_Tree() noexcept;

template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, SpriteLayerResources>>>::_Erase_head(std::allocator<std::_Tree_node<std::pair<const int, SpriteLayerResources>, void*>>&) noexcept;
template __forceinline std::map<int, SpriteLayerResources>::_Mybase::~_Tree() noexcept;

// OFFSET: 0x007D46A0
// FUNCTION: fn_47693
template __declspec(noinline) std::map<int, SpriteLayerResources>::~map() noexcept;

// OFFSET: 0x0080D680
// FUNCTION: fn_47694
template std::map<int, SpriteLayerQuad>::~map() noexcept;


template <>
// OFFSET: 0x008126D0
// FUNCTION: fn_10116
inline void std::list<CharacterRenderDrawItem,std::allocator<CharacterRenderDrawItem> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x0080D590
// FUNCTION: fn_10100
inline std::_Tree<std::_Tmap_traits<int,SpriteLayerQuad,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerQuad> >,0> >::~_Tree() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Erase_head(_Getal());
}
