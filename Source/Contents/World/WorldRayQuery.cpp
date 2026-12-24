#include "Contents/World/WorldRayQuery.h"
#include "Contents/World/WorldSpatialTree.h"
#include "Utility/Math/Vector3d.h"

#include <cmath>

// OFFSET: 0x00AC6450
// FUNCTION: fn_17650
WorldRayQuery::WorldRayQuery() {
  this->origin.x = 0.0f;
  this->origin.y = 0.0f;
  this->origin.z = 0.0f;
  this->direction.x = 0.0f;
  this->direction.y = 0.0f;
  this->direction.z = 0.0f;
}

// OFFSET: 0x00AC7C50
// FUNCTION: fn_17661
int WorldRayQuery::Intersects(const float* bounds) const {
  float entry = -999999.0f;
  float exit = 999999.0f;
  const vector3d center = {(bounds[3] + bounds[0]) * 0.5f, (bounds[4] + bounds[1]) * 0.5f, (bounds[5] + bounds[2]) * 0.5f};
  const vector3d extent = {bounds[3] - center.x, bounds[4] - center.y, bounds[5] - center.z};
  const vector3d offset = {center.x - this->origin.x, center.y - this->origin.y, center.z - this->origin.z};

  if (std::fabs(this->direction.x) > 0.00001f) {
    const float inverse = 1.0f / this->direction.x;
    const float first = (offset.x + extent.x) * inverse;
    const float second = (offset.x - extent.x) * inverse;

    if (first > second) {
      if (second > entry) {
        entry = second;
      }

      if (first < exit) {
        exit = first;
      }
    } else {
      if (first > entry) {
        entry = first;
      }

      if (second < exit) {
        exit = second;
      }
    }

    if (entry > exit) {
      return 0;
    }

    if (exit < 0.0f) {
      return 0;
    }
  } else {
    const float scaled = extent.x * 0.7f;

    if (-offset.x - scaled > 0.0f) {
      return 0;
    }

    if (scaled - offset.x < 0.0f) {
      return 0;
    }
  }

  if (std::fabs(this->direction.y) > 0.00001f) {
    const float inverse = 1.0f / this->direction.y;
    const float first = (offset.y + extent.y) * inverse;
    const float second = (offset.y - extent.y) * inverse;

    if (first > second) {
      if (second > entry) {
        entry = second;
      }

      if (first < exit) {
        exit = first;
      }
    } else {
      if (first > entry) {
        entry = first;
      }

      if (second < exit) {
        exit = second;
      }
    }

    if (entry > exit) {
      return 0;
    }

    if (exit < 0.0f) {
      return 0;
    }
  } else {
    const float scaled = extent.y * 0.7f;

    if (-offset.y - scaled > 0.0f) {
      return 0;
    }

    if (scaled - offset.y < 0.0f) {
      return 0;
    }
  }

  if (std::fabs(this->direction.z) > 0.00001f) {
    const float inverse = 1.0f / this->direction.z;
    const float first = (offset.z + extent.z) * inverse;
    const float second = (offset.z - extent.z) * inverse;

    if (first > second) {
      if (second > entry) {
        entry = second;
      }

      if (first < exit) {
        exit = first;
      }
    } else {
      if (first > entry) {
        entry = first;
      }

      if (second < exit) {
        exit = second;
      }
    }

    if (entry > exit) {
      return 0;
    }

    if (exit < 0.0f) {
      return 0;
    }
  } else {
    const float scaled = extent.z * 0.7f;

    if (-offset.z - scaled > 0.0f) {
      return 0;
    }

    if (scaled - offset.z < 0.0f) {
      return 0;
    }
  }

  if (entry > 0.0f) {
    if (entry > this->limit) {
      return 0;
    }
  } else if (exit > this->limit) {
    return 0;
  }

  return 1;
}

// OFFSET: 0x00AC76D0
// FUNCTION: fn_51378
void WorldRayQuery::Collect(const WorldRay& ray, WorldSpatialTree* root) {
  this->origin = ray.origin;
  this->direction = ray.direction;
  this->limit = ray.limit;

  if (root) {
    constexpr int childCount = 4;
    constexpr int firstChildDepth = 1;
    for (int index = 0; index < childCount; ++index) {
      if (root->children[index] && this->Intersects(&root->children[index]->minimum.x)) {
        this->CollectNode(root->children[index], firstChildDepth);
      }
    }
  }
}

// OFFSET: 0x00AC7C30
// FUNCTION: fn_51379
int WorldRayQuery::IntersectsNode(const WorldSpatialTree* node) const {
  if (!node) {
    return 0;
  }

  return this->Intersects(&node->minimum.x);
}

// OFFSET: 0x00AC7750
// FUNCTION: fn_17658
void WorldRayQuery::Collect(const float* ray, WorldSpatialTree* root) {
  auto* target = &this->direction.x;
  target[0] = ray[3];
  target[1] = ray[4];
  target[2] = ray[5];
  auto* target2 = &this->origin.x;
  target2[0] = ray[0];
  target2[1] = ray[1];
  target2[2] = ray[2];
  this->limit = 999999.0f;

  if (root) {
    for (int index = 0; index < 4; ++index) {
      if (root->children[index] && this->Intersects(&root->children[index]->minimum.x)) {
        this->CollectNode(root->children[index], 1);
      }
    }
  }
}

// OFFSET: 0x00AC7F70
// FUNCTION: fn_17663
void WorldRayQuery::CollectNode(WorldSpatialTree* node, int depth) {
  auto check = [this](WorldSpatialTree* child) -> int {
    if (!child) {
      return 0;
    }
    return this->Intersects(&child->minimum.x);
  };
  if (!node) {
    return;
  }

  if (depth == 5) {
    this->nodes.push_back(node);
    return;
  }

  for (int index = 0; index < 4; ++index) {
    int result = check(node->children[index]);
    if (result == 0) {
      continue;
    } else {
      this->CollectNode(node->children[index], depth + 1);
    }
  }
}

// OFFSET: 0x00AC8070
// FUNCTION: fn_51944
void WorldRayQuery::ClearNodes() {
  this->nodes.erase(this->nodes.begin(), this->nodes.end());
}
