#pragma once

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

template __declspec(noinline) std::string::~basic_string() noexcept;
template __declspec(noinline) std::pair<CSprRes*, CActRes*>& std::map<int, std::pair<CSprRes*, CActRes*>>::operator[](const int&);
template __forceinline std::pair<std::_Tree_node<std::pair<const int, std::pair<CSprRes*, CActRes*>>, void*>*, bool>
std::map<int, std::pair<CSprRes*, CActRes*>>::_Try_emplace<const int&>(const int&);
template __forceinline std::_Tree<std::_Tmap_traits<int, std::pair<CSprRes*, CActRes*>, std::less<int>, std::allocator<std::pair<const int, std::pair<CSprRes*, CActRes*>>>, false>>::~_Tree() noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, std::pair<CSprRes*, CActRes*>>>>::_Erase_head(
  std::allocator<std::_Tree_node<std::pair<const int, std::pair<CSprRes*, CActRes*>>, void*>>&
) noexcept;
