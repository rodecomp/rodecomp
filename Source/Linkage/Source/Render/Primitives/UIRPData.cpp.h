#pragma once

#include "Render/Primitives/RenderPrimitive.h"

#include <list>
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/CharacterRender.h"
#include "Contents/Camera/Camera.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Render/Textures/SpritePixels.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include <string>
#include <windows.h>

extern template void std::list<RenderCommand*>::push_back(RenderCommand*&&);
template <>
// OFFSET: 0x00812620
// FUNCTION: fn_10115
inline auto std::list<RenderCommand *,std::allocator<RenderCommand *> >::push_back(value_type&& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, std::move(_Val));
}
