#pragma once

#include "Client/Session/Session.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Models/ModelActor.h"
#include "Contents/Movies/BinkMovies.h"
#include "Contents/World/World.h"
#include "Contents/World/WorldSpatialTree.h"
#include "File/File.h"
#include "Resource/World/TerrainResource.h"

// OFFSET: 0x00AC6F20
// FUNCTION: fn_17653
template <>
constexpr std::vector<C3dActor *, std::allocator<C3dActor *>>::~vector() noexcept {
  this->_Tidy();
}
