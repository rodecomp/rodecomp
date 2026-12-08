#pragma once

#include <cstddef>
#include <string>
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Network/TextEncoding.h"
#include <new>
#include "Contents/Sprites/SpriteLayerDrawing.h"
#include "Contents/Messenger/WhisperBlockMgrTreeTypes.h"

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

template __declspec(noinline) std::map<int, std::pair<CSprRes*, CActRes*>>::~map();
template __declspec(noinline) std::map<std::string, int>::_Mybase::~_Tree();
template __declspec(noinline) std::map<std::string, int>::~map();
template __declspec(noinline) std::_Alloc_construct_ptr<AllocTreeNodeStringInt>::~_Alloc_construct_ptr();
template __declspec(noinline) std::_Tree_temp_node_alloc<AllocTreeNodeStringInt>::~_Tree_temp_node_alloc();
template __declspec(noinline) std::_Tree_temp_node<AllocTreeNodeStringInt>::~_Tree_temp_node();
