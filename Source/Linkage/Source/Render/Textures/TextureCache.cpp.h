#pragma once

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Movies/BinkMovies.h"
#include "Contents/World/World.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/RenderSystemBase.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include <cstring>
#include <string>
#include <windows.h>
#include <timeapi.h>

template __declspec(noinline) std::string::basic_string(const char* const);
using TextureMap = std::map<const char*, CTexture*, TextureNameLess>;
template TextureMap::iterator TextureMap::_Mybase::find(const char* const&);

template <>
template <>
// OFFSET: 0x005710A0
// FUNCTION: fn_02444
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,CTexture *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<char const * const,CTexture *>,void *>>>(std::allocator<std::_Tree_node<std::pair<char const * const,CTexture *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<char const * const,CTexture *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
