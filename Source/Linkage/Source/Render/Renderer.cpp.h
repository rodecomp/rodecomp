#pragma once
struct SpriteAtlasPage;
#include <forward_list>
template <>
inline std::forward_list<SpriteAtlasPage,std::allocator<SpriteAtlasPage> >::~forward_list() noexcept;


#include "Render/Primitives/RenderVertexPool.h"
#include "Render/Textures/SpriteAtlas.h"
#include <list>
#include <unordered_map>
#include <vector>
#include "Render/Renderer.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include <algorithm>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <deque>

extern template std::deque<RenderPrimitive,std::allocator<RenderPrimitive> >::~deque() noexcept;
template <>
// OFFSET: 0x00561C60
// FUNCTION: fn_47691
inline std::list<std::pair<const SpriteAtlas::Key, SpriteAtlasRecord*>>::~list() noexcept {
  this->_Tidy();
}
// OFFSET: 0x00561CD0
// FUNCTION: fn_47690
template std::unordered_map<SpriteAtlas::Key, SpriteAtlasRecord*, SpriteAtlas::Hash>::~unordered_map();
template __declspec(noinline) std::vector<RenderVertexPool::Vertex>::~vector();

template <>
// OFFSET: 0x00562370
// FUNCTION: fn_02178
inline void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const SpriteAtlas::Key,SpriteAtlasRecord *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  auto& _Alvec = _Mypair._Get_first();
  if (_Oldsize < _Cells) {
    const auto _Newvec = _Alvec.allocate(_Cells);
    if (_Oldsize != 0) {
      _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
      _Alvec.deallocate(_Mypair._Myval2._Myfirst, _Oldsize);
    }

    _Mypair._Myval2._Myfirst = _Newvec;
    const auto _Newend = _Newvec + _Cells;
    _Mypair._Myval2._Mylast = _Newend;
    _Mypair._Myval2._Myend = _Newend;
    std::uninitialized_fill(_Newvec, _Newend, _Val);
  } else {
    std::fill(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast, _Val);
  }
}

template <>
// OFFSET: 0x00561D20
// FUNCTION: fn_02169
constexpr std::vector<RenderCommand *,std::allocator<RenderCommand *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00561DB0
// FUNCTION: fn_02170
constexpr std::vector<LightmappedPrimitive *,std::allocator<LightmappedPrimitive *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00561ED0
// FUNCTION: fn_02172
constexpr std::vector<LightmappedCommand *,std::allocator<LightmappedCommand *> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00561F60
// FUNCTION: fn_02173
constexpr std::vector<DepthPrimitive,std::allocator<DepthPrimitive> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x0055FF60
// FUNCTION: fn_02134
inline void std::deque<RenderCommand,std::allocator<RenderCommand> >::_Growmap(size_type _Count) {
  _Alpty _Almap(_Getal());
  size_type _Newsize = 0 < _Mapsize() ? _Mapsize() : 1;
  while (_Newsize - _Mapsize() < _Count || _Newsize < _Minimum_map_size) {
    if (max_size() / _Block_size - _Newsize < _Newsize) {
      _Xlen();
    }

    _Newsize *= 2;
  }
  _Count = _Newsize - _Mapsize();

  size_type _Myboff = _Myoff() / _Block_size;
  _Mapptr _Newmap = _Almap.allocate(_Mapsize() + _Count);
  _Mapptr _Myptr = _Newmap + _Myboff;

  _Myptr = std::uninitialized_copy(_Map() + _Myboff, _Map() + _Mapsize(), _Myptr);
  if (_Myboff <= _Count) {
    _Myptr = std::uninitialized_copy(_Map(), _Map() + _Myboff, _Myptr);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count - _Myboff);
    std::_Uninitialized_value_construct_n_unchecked1(_Newmap, _Myboff);
  } else {
    std::uninitialized_copy(_Map(), _Map() + _Count, _Myptr);
    _Myptr = std::uninitialized_copy(_Map() + _Count, _Map() + _Myboff, _Newmap);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count);
  }

  std::_Destroy_range(_Map() + _Myboff, _Map() + _Mapsize());
  if (_Map() != _Mapptr()) {
    _Almap.deallocate(_Map(), _Mapsize());
  }

  _Map() = _Newmap;
  _Mapsize() += _Count;
}

template <>
// OFFSET: 0x005617C0
// FUNCTION: fn_02164
inline std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<SpriteAtlas::Key const ,SpriteAtlasRecord *> > > > > >::~_Hash_vec() {
  _Tidy();
}

template <>
// OFFSET: 0x005624C0
// FUNCTION: fn_02179
inline void std::deque<LightmappedPrimitive>::_Growmap(size_type _Count) {
  _Alpty _Almap(_Getal());
  size_type _Newsize = 0 < _Mapsize() ? _Mapsize() : 1;
  while (_Newsize - _Mapsize() < _Count || _Newsize < _Minimum_map_size) {
    if (max_size() / _Block_size - _Newsize < _Newsize) {
      _Xlen();
    }

    _Newsize *= 2;
  }
  _Count = _Newsize - _Mapsize();

  size_type _Myboff = _Myoff() / _Block_size;
  _Mapptr _Newmap = _Almap.allocate(_Mapsize() + _Count);
  _Mapptr _Myptr = _Newmap + _Myboff;

  _Myptr = std::uninitialized_copy(_Map() + _Myboff, _Map() + _Mapsize(), _Myptr);
  if (_Myboff <= _Count) {
    _Myptr = std::uninitialized_copy(_Map(), _Map() + _Myboff, _Myptr);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count - _Myboff);
    std::_Uninitialized_value_construct_n_unchecked1(_Newmap, _Myboff);
  } else {
    std::uninitialized_copy(_Map(), _Map() + _Count, _Myptr);
    _Myptr = std::uninitialized_copy(_Map() + _Count, _Map() + _Myboff, _Newmap);
    std::_Uninitialized_value_construct_n_unchecked1(_Myptr, _Count);
  }

  std::_Destroy_range(_Map() + _Myboff, _Map() + _Mapsize());
  if (_Map() != _Mapptr()) {
    _Almap.deallocate(_Map(), _Mapsize());
  }

  _Map() = _Newmap;
  _Mapsize() += _Count;
}

template __declspec(noinline) void std::deque<LightmappedPrimitive>::_Growmap(std::size_t);

template <>
// OFFSET: 0x00561B90
// FUNCTION: fn_02168
inline std::forward_list<SpriteAtlasPage,std::allocator<SpriteAtlasPage> >::~forward_list() noexcept {
    clear();
}

template __declspec(noinline) std::forward_list<SpriteAtlasPage,std::allocator<SpriteAtlasPage> >::~forward_list() noexcept;
