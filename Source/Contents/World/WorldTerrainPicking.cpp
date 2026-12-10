#include "Client/Input/Mouse.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Camera/Camera.h"
#include "Contents/World/World.h"
#include "Contents/World/WorldRayQuery.h"
#include "Contents/World/WorldSpatialTree.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UITextButton.h"
#include "Contents/World/WorldTerrainPicking.h"
#include "Resource/World/TerrainResource.h"

struct TerrainPickRay {
  // INLINED
  TerrainPickRay() : originX(0.0f), originY(0.0f), originZ(0.0f), directionX(0.0f), directionY(0.0f), directionZ(0.0f) {}

  float originX;
  float originY;
  float originZ;
  float directionX;
  float directionY;
  float directionZ;
};

// OFFSET: 0x00CCEF40
// FUNCTION: fn_21231
WorldRayQuery::~WorldRayQuery() = default;

// OFFSET: 0x00CD4060
// FUNCTION: fn_21274
bool CGameMode::PickScreenTerrain(int& column, int& row) {
  WorldRayQuery query;
  TerrainPickRay pick;
  float* ray = &pick.originX;
  const float* inverse = this->camera->frame.inverse.values;
  const float* origin = &this->camera->frame.eye.x;
  g_renderer->Ray(g_mouse.x, g_mouse.y, origin, inverse, ray);
  query.Collect(ray, &this->scene->spatial);
  float nearest = 999999.0f;

  for (std::list<WorldSpatialTree*>::iterator it = query.nodes.begin(); it != query.nodes.end(); ++it) {
    WorldSpatialTree* node = *it;
    C3dAttr* terrain = node->terrain;
    int candidateRow = node->terrainCells[1];

    while (candidateRow <= node->terrainCells[3]) {
      int candidateColumn = node->terrainCells[0];

      while (candidateColumn <= node->terrainCells[2]) {
        const float distance = terrain->RayDistance(ray, candidateColumn, candidateRow);

        if (nearest > distance) {
          nearest = distance;
          column = candidateColumn;
          row = candidateRow;
        }

        candidateColumn = candidateColumn + 1;
      }

      candidateRow = candidateRow + 1;
    }
  }

  return nearest < 999999.0f;
}
