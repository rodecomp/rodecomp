#include "Contents/Models/ModelNode.h"

#include <cstring>

// OFFSET: 0x00ABB300
// FUNCTION: fn_17514
void C3dNode::AccumulateBounds(float* bounds, const matrix& parent) {
  enum BoundIndex : int { minimumX, minimumY, minimumZ, maximumX, maximumY, maximumZ };
  matrix combined;
  combined.Compose(this->transform, parent);

  const auto* vertices = this->mesh->vertices;
  for (int index = 0; index < this->mesh->vertexCount; ++index) {
    const auto& vertex = vertices[index];
    float x = vertex.x * combined.v11;
    x += vertex.y * combined.v21;
    x += vertex.z * combined.v31;
    x += combined.v41;
    float y = vertex.y * combined.v22;
    y += vertex.x * combined.v12;
    y += vertex.z * combined.v32;
    y += combined.v42;
    float z = vertex.x * combined.v13;
    z += vertex.y * combined.v23;
    z += vertex.z * combined.v33;
    z += combined.v43;

    if (bounds[minimumX] > x) {
      bounds[minimumX] = x;
    }

    if (x > bounds[maximumX]) {
      bounds[maximumX] = x;
    }

    if (bounds[minimumY] > y) {
      bounds[minimumY] = y;
    }

    if (y > bounds[maximumY]) {
      bounds[maximumY] = y;
    }

    if (bounds[minimumZ] > z) {
      bounds[minimumZ] = z;
    }

    if (z > bounds[maximumZ]) {
      bounds[maximumZ] = z;
    }
  }

  for (auto childIt = this->children.begin(); childIt != this->children.end(); ++childIt) {
    C3dNode* child = *childIt;
    child->AccumulateBounds(bounds, combined);
  }
}
