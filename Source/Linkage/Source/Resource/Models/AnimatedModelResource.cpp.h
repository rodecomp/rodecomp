#pragma once

#include <list>

struct AnimatedModelNode;

template <>
// OFFSET: 0x00755EE0
// FUNCTION: fn_49427
inline std::list<AnimatedModelNode*>::~list() noexcept {
  this->_Tidy();
}

#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Models/AnimatedModelResource.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceByteReader.h"
#include "Resource/ResourceMgr.h"
#include <cstdlib>
#include <cstring>
#include <string>

template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template __declspec(noinline) void std::list<std::string>::push_back(std::string&&);
template __declspec(noinline) std::string std::operator+(std::string&&, std::string&&);


template <>
// OFFSET: 0x0075D510
// FUNCTION: fn_08034
constexpr __declspec(allocator) std::_List_node<AnimatedModelNode *,void *>* std::allocator<std::_List_node<AnimatedModelNode *,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<AnimatedModelNode *,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}
