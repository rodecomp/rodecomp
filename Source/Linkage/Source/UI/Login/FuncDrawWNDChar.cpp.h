#pragma once
#include <map>
struct SpriteLayerResources;
template <>
inline __declspec(noinline) SpriteLayerResources& std::map<int, SpriteLayerResources>::operator[](const int& _Keyval);

#include "UI/Login/FuncDrawWNDChar.h"
#include "Client/Session/Session.h"
#include "Script/LuaScript.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Contents/Sprites/SpriteRidingPolicy.h"
#include "Resource/Sprites/ActionResource.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Skills/ClientSkills.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Script/LuaScript.h"
#include "UI/Window/UIWindow.h"

using CharacterResourceMap = std::map<int, SpriteLayerResources>;
template __forceinline std::_Tree_temp_node<CharacterResourceMap::_Mybase::_Alnode>::_Tree_temp_node(
  CharacterResourceMap::_Mybase::_Alnode&, CharacterResourceMap::_Mybase::_Nodeptr, const std::piecewise_construct_t&, std::tuple<const int&>&&, std::tuple<>&&
);

template __forceinline std::pair<std::_Tree_node<std::pair<const int, SpriteLayerResources>, void*>*, bool>
std::map<int, SpriteLayerResources>::_Try_emplace<const int&>(const int&);
template __forceinline std::_Tree<std::_Tmap_traits<int, SpriteLayerResources, std::less<int>, std::allocator<std::pair<const int, SpriteLayerResources>>, false>>::~_Tree() noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, SpriteLayerResources>>>::_Erase_head(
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
