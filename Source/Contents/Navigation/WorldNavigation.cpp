#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Movement/TerrainPathSearch.h"
#include "Contents/World/World.h"

#include <windows.h>
#include <mmsystem.h>

// OFFSET: 0x00B961E0
// FUNCTION: fn_19581
bool CNavigationManager::PlayerCell(int* column, int* row) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode == nullptr) {
    return false;
  }
  mode->PlayerCell(column, row);
  return true;
}

// OFFSET: 0x00CD5510
// FUNCTION: fn_21282
__declspec(noinline) void CGameMode::PlayerCell(int* column, int* row) const {
  const auto* player = static_cast<const CRenderObject*>(this->scene->player);
  this->WorldCell(player->placement.position.x, player->placement.position.z, *column, *row);
}

// OFFSET: 0x00CCFBD0
// FUNCTION: fn_51199
bool CGameMode::FindWalkPath(int startX, int startY, int fractionX, int fractionY, int destX, int destY, MovementRouteInterpolation* route) {
  if (!route) {
    return false;
  }

  return g_pathFinder.FindPath(timeGetTime(), startX, startY, fractionX, fractionY, destX, destY, 150, *route, 15);
}

// OFFSET: 0x00CCFC10
// FUNCTION: fn_21245
bool CGameMode::CanFindPath(int sx, int sy, int cellX, int cellY, int dx, int dy) {
  MovementRouteInterpolation pathInfo;
  return g_pathFinder.FindPath(timeGetTime(), sx, sy, cellX, cellY, dx, dy, 150, pathInfo, 15);
}
