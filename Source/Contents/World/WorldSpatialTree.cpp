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

#include <cmath>

// OFFSET: 0x00AC64F0
// FUNCTION: fn_17651
CWorld::CWorld() {
  this->isPvpMap = false;
  this->serializedSpatial = nullptr;
  this->pending = 0;
  this->ground = nullptr;
  this->player = nullptr;
  this->isPKZone = 0;
  this->isSiegeMode = 0;
  this->isBattleFieldMode = 0;
  g_session.m_score1 = -1;
  g_session.m_score2 = -1;
  this->isEventPVPMode = 0;
  this->guildMasterNearby = false;
  this->nearbyRange = 2;
  this->backgroundFog = false;
}

// OFFSET: 0x00AC6FB0
// FUNCTION: fn_17654
CWorld::~CWorld() {
  delete this->ground;

  if (this->movies) {
    delete this->movies;
    this->movies = nullptr;
  }
}

// OFFSET: 0x00AC66F0
// FUNCTION: fn_17652
WorldSpatialTree::WorldSpatialTree() {
  this->parent = nullptr;
  for (unsigned index = 0; index < 4; ++index) {
    this->children[index] = nullptr;
  }
  this->dirty = 1;
}

// OFFSET: 0x00AC71E0
// FUNCTION: fn_17655
WorldSpatialTree::~WorldSpatialTree() {
  for (int index = 0; index < 4; ++index) {
    if (this->children[index]) {
      delete this->children[index];
      this->children[index] = nullptr;
    }
  }
}

// OFFSET: 0x00AC80C0
// FUNCTION: fn_17664
void CWorld::ClearChildren() {
  for (int index = 0; index < 4; ++index) {
    if (this->spatial.children[index]) {
      delete this->spatial.children[index];
      this->spatial.children[index] = nullptr;
    }
  }
}

// OFFSET: 0x00AC7460
// FUNCTION: fn_52048
void CWorld::MoveToCellEdge(vector3d& position) {
  const float size = static_cast<float>(this->terrain->cellSize);
  float offsetX = std::fmod(position.x + 10000.0f, size);
  float offsetZ = std::fmod(position.z + 10000.0f, size);
  const float half = size * 0.5f;
  offsetX = half > offsetX ? -offsetX : size - offsetX;
  offsetZ = half > offsetZ ? -offsetZ : size - offsetZ;

  const vector3d origin = position;
  if (std::fabs(offsetX) > std::fabs(offsetZ)) {
    offsetX = 0.0f;
    offsetZ = 0.0f > offsetZ ? offsetZ - 0.5f : offsetZ + 0.5f;
  } else {
    offsetZ = 0.0f;
    offsetX = 0.0f > offsetX ? offsetX - 0.5f : offsetX + 0.5f;
  }
  position.x += offsetX;
  position.z += offsetZ;
  if (this->terrain->CellType(position.x, position.z) == TERRAIN_CELL_BLOCKED) {
    position = origin;
    offsetX = std::fmod(position.x + 10000.0f, size);
    offsetZ = std::fmod(position.z + 10000.0f, size);
    offsetX = half > offsetX ? -offsetX : size - offsetX;
    offsetZ = half > offsetZ ? -offsetZ : size - offsetZ;
    if (std::fabs(offsetX) < std::fabs(offsetZ)) {
      offsetX = 0.0f;
      offsetZ = 0.0f > offsetZ ? offsetZ - 0.5f : offsetZ + 0.5f;
    } else {
      offsetZ = 0.0f;
      offsetX = 0.0f > offsetX ? offsetX - 0.5f : offsetX + 0.5f;
    }
    position.x += offsetX;
    position.z += offsetZ;
  }
}

// OFFSET: 0x00AC77D0
// FUNCTION: fn_17659
void WorldSpatialTree::Subdivide(int depth) {
  const float sumX = this->minimum.x + this->maximum.x;
  this->center.y = 0;
  this->minimum.y = -999999.0f;
  this->maximum.y = 999999.0f;
  this->center.x = sumX * 0.5f;
  this->center.z = (this->minimum.z + this->maximum.z) * 0.5f;

  if (depth != 5) {
    this->children[0] = new WorldSpatialTree;
    this->children[0]->parent = this;
    this->children[0]->minimum.x = this->minimum.x;
    this->children[0]->maximum.x = this->center.x;
    this->children[0]->minimum.z = this->minimum.z;
    this->children[0]->maximum.z = this->center.z;

    this->children[1] = new WorldSpatialTree;
    this->children[1]->parent = this;
    this->children[1]->minimum.x = this->center.x;
    this->children[1]->maximum.x = this->maximum.x;
    this->children[1]->minimum.z = this->minimum.z;
    this->children[1]->maximum.z = this->center.z;

    this->children[2] = new WorldSpatialTree;
    this->children[2]->parent = this;
    this->children[2]->minimum.x = this->minimum.x;
    this->children[2]->maximum.x = this->center.x;
    this->children[2]->minimum.z = this->center.z;
    this->children[2]->maximum.z = this->maximum.z;

    this->children[3] = new WorldSpatialTree;
    this->children[3]->parent = this;
    this->children[3]->minimum.x = this->center.x;
    this->children[3]->maximum.x = this->maximum.x;
    this->children[3]->minimum.z = this->center.z;
    this->children[3]->maximum.z = this->maximum.z;

    for (int index = 0; index < 4; ++index) {
      this->children[index]->Subdivide(depth + 1);
    }
  }
}

// OFFSET: 0x00AC8F60
// FUNCTION: fn_17681
void WorldSpatialTree::ReadBounds(CFile& input, int depth) {
  input.Read(&this->maximum.x, sizeof(float));
  input.Read(&this->maximum.y, sizeof(float));
  input.Read(&this->maximum.z, sizeof(float));
  input.Read(&this->minimum.x, sizeof(float));
  input.Read(&this->minimum.y, sizeof(float));
  input.Read(&this->minimum.z, sizeof(float));
  input.Read(&this->halfSize.x, sizeof(float));
  input.Read(&this->halfSize.y, sizeof(float));
  input.Read(&this->halfSize.z, sizeof(float));
  input.Read(&this->center.x, sizeof(float));
  input.Read(&this->center.y, sizeof(float));
  input.Read(&this->center.z, sizeof(float));

  if (depth != 5) {
    for (unsigned index = 0; index < 4; ++index) {
      this->children[index]->ReadBounds(input, depth + 1);
    }
  }
}

// OFFSET: 0x00AC7EE0
// FUNCTION: fn_17662
void WorldSpatialTree::CopyBounds(int depth, const WorldSpatialTree& source) {
  this->dirty = 0;

  this->maximum.x = source.maximum.x;
  this->maximum.y = source.maximum.y;
  this->maximum.z = source.maximum.z;
  this->minimum.x = source.minimum.x;
  this->minimum.y = source.minimum.y;
  this->minimum.z = source.minimum.z;
  this->halfSize.x = source.halfSize.x;
  this->halfSize.y = source.halfSize.y;
  this->halfSize.z = source.halfSize.z;
  this->center.x = source.center.x;
  this->center.y = source.center.y;
  this->center.z = source.center.z;

  if (depth != 5) {
    for (unsigned index = 0; index < 4; ++index) {
      this->children[index]->CopyBounds(depth + 1, *source.children[index]);
    }
  }
}

// OFFSET: 0x00ACA5D0
// FUNCTION: fn_17694
void WorldSpatialTree::RemoveModel(C3dActor* model, int depth) {
  if (depth == 5) {
    bool removed = false;
    auto current = this->objects.begin();

    while (current != this->objects.end()) {
      if (*current == model) {
        current = this->objects.erase(current);
        removed = true;
      } else {
        ++current;
      }
    }

    if (removed) {
      for (WorldSpatialTree* node = this; node; node = node->parent) {
        node->dirty = 1;
      }
    }
  } else {
    for (int index = 0; index < 4; ++index) {
      if (this->children[index]) {
        this->children[index]->RemoveModel(model, depth + 1);
      }
    }
  }
}

// OFFSET: 0x00AC8100
// FUNCTION: fn_17665
std::vector<C3dActor*>& WorldSpatialTree::ModelsAt(float x, float z, int depth) {
  if (depth == 5) {
    return this->objects;
  }

  const int next = depth + 1;
  WorldSpatialTree* child;

  if (this->center.x > x) {
    if (this->center.z > z) {
      child = this->children[0];
    } else {
      child = this->children[2];
    }
  } else if (this->center.z > z) {
    child = this->children[1];
  } else {
    child = this->children[3];
  }

  return child->ModelsAt(x, z, next);
}

// OFFSET: 0x00ACB560
// FUNCTION: fn_17704
void WorldSpatialTree::RefreshModelBounds(int depth) {
  this->dirty = 0;
  if (depth == 5) {
    float groundMinimum;
    float groundMaximum;
    float terrainMinimum;
    float terrainMaximum;
    this->ground->HeightBounds(this->groundCells, groundMinimum, groundMaximum);
    this->terrain->HeightBounds(this->terrainCells, terrainMinimum, terrainMaximum);
    this->maximum.y = terrainMaximum > groundMaximum ? terrainMaximum : groundMaximum;
    this->minimum.y = terrainMinimum < groundMinimum ? terrainMinimum : groundMinimum;

    std::vector<C3dActor*>::iterator object = this->objects.begin();
    while (object != this->objects.end()) {
      if (this->minimum.y > (*object)->bounds.minimum.y) {
        this->minimum.y = (*object)->bounds.minimum.y;
      }
      if (this->maximum.y < (*object)->bounds.maximum.y) {
        this->maximum.y = (*object)->bounds.maximum.y;
      }
      ++object;
    }

    WorldSpatialTree* node;
    for (node = this; node; node = node->parent) {
      if (node->minimum.y > this->minimum.y) {
        node->minimum.y = this->minimum.y;
      }
      if (node->maximum.y < this->maximum.y) {
        node->maximum.y = this->maximum.y;
      }
      const float low = node->minimum.y;
      const float high = node->maximum.y;
      node->center.y = (low + high) / 2;
      node->halfSize.x = node->maximum.x - node->center.x;
      node->halfSize.y = high - node->center.y;
      node->halfSize.z = node->maximum.z - node->center.z;
    }
    return;
  }

  for (int index = 0; index < 4; ++index) {
    if (this->children[index]->dirty) {
      this->children[index]->RefreshModelBounds(depth + 1);
    }
  }
}
