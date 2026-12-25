#pragma once
#include <vector>
struct ModelRotationKey;
template <>
constexpr std::vector<ModelRotationKey,std::allocator<ModelRotationKey> >::~vector() noexcept;

#include "Client/Application/ErrorDialog.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Client/Session/Session.h"
#include "Contents/Jobs/JobId.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Models/AnimatedModelResource.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Resource/ResourceMgr.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <list>
#include <string>
#include <vector>

template <>
// OFFSET: 0x00561E40
// FUNCTION: fn_02171
constexpr std::vector<CTexture *,std::allocator<CTexture *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00756350
// FUNCTION: fn_07991
constexpr std::vector<ModelPositionKey,std::allocator<ModelPositionKey> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x007562B0
// FUNCTION: fn_07990
constexpr std::vector<ModelRotationKey,std::allocator<ModelRotationKey> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x0075D570
// FUNCTION: fn_08035
constexpr __declspec(allocator) std::_List_node<ModelVolume *,void *>* std::allocator<std::_List_node<ModelVolume *,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<ModelVolume *,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0075D5D0
// FUNCTION: fn_08036
constexpr __declspec(allocator) std::_List_node<C3dNodeRes *,void *>* std::allocator<std::_List_node<C3dNodeRes *,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<C3dNodeRes *,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0075D630
// FUNCTION: fn_08037
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,ModelTextureChannels>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,ModelTextureChannels>,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<int const ,ModelTextureChannels>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0075D6A0
// FUNCTION: fn_08038
inline void std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}

template <>
template <>
// OFFSET: 0x00753B80
// FUNCTION: fn_07965
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<ModelTextureKey,std::allocator<ModelTextureKey> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<ModelTextureKey,std::allocator<ModelTextureKey> > > >,0> >::_Copy_nodes<std::_Tree<std::_Tmap_traits<int,std::vector<ModelTextureKey,std::allocator<ModelTextureKey> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<ModelTextureKey,std::allocator<ModelTextureKey> > > >,0> >::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, _Copy_tag _Movefl) -> _Nodeptr {
  const auto _Scary = _Get_scary();
  _Nodeptr _Newroot = _Scary->_Myhead;

  if (!_Rootnode->_Isnil) {
    std::bool_constant<std::is_same_v<key_type, value_type>> _Is_set;
    _Nodeptr _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, _Is_set);
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil) {
      _Newroot = _Pnode;
    }

    try {
      _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
      _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    } catch (...) {
      _Scary->_Erase_tree_and_orphan(_Getal(), _Newroot);
      throw;
    }
  }

  return _Newroot;
}

template <>
template <>
// OFFSET: 0x00753C90
// FUNCTION: fn_07966
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ModelTextureChannels> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,ModelTextureChannels>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,ModelTextureChannels>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,ModelTextureChannels>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x00754F90
// FUNCTION: fn_07977
inline std::list<int,std::allocator<int> >::list() : _Mypair(std::_Zero_then_variadic_args_t{}) {
  _Alloc_sentinel_and_proxy();
}

// OFFSET: 0x00753D40
// FUNCTION: fn_07967
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,ModelMesh *> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,ModelMesh *>,void *> >>(std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,ModelMesh *>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,ModelMesh *>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
