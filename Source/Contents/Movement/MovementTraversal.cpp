#include "Contents/Movement/TerrainPathSearch.h"

#include <algorithm>
#include <cstdlib>
namespace {
  enum PathNodeState : int {
    PATH_NODE_UNVISITED = 0,
    PATH_NODE_OPEN = 1,
    PATH_NODE_CLOSED = 2,
  };
}


// OFFSET: 0x00AD9550
// FUNCTION: fn_17879
bool CPathFinder::CanMove(int startX, int startY, int targetX, int targetY, char flag) const {
  C3dAttr* const attr = this->attr;
  if (targetX < 0 || targetY < 0 || targetX >= attr->width || targetY >= attr->height) {
    return false;
  }

  const TerrainHeightCell* cell = attr->CellAt(targetX, targetY);
  if (!cell || cell->type == TERRAIN_CELL_BLOCKED || (flag != 12 && cell->type == TERRAIN_CELL_CLIFF)) {
    return false;
  }

  if (startX == targetX || startY == targetY) {
    return true;
  }

  const TerrainHeightCell* side = attr->CellAt(startX, targetY);
  if (!side || side->type == TERRAIN_CELL_BLOCKED || side->type == TERRAIN_CELL_CLIFF) {
    return false;
  }

  side = attr->CellAt(targetX, startY);
  if (!side || side->type == TERRAIN_CELL_BLOCKED || side->type == TERRAIN_CELL_CLIFF) {
    return false;
  }

  return true;
}

// OFFSET: 0x00AD9840
// FUNCTION: fn_17885
void CPathFinder::Reset() {
  this->nodePool.erase(this->nodePool.begin(), this->nodePool.end());
  this->nodeMap.erase(this->nodeMap.begin(), this->nodeMap.end());
  std::vector<PathNode*>& open = this->openList.Nodes();
  open.erase(open.begin(), open.end());
}
