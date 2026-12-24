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
    float x = vertex[0] * combined.values[0];
    x += vertex[1] * combined.values[3];
    x += vertex[2] * combined.values[6];
    x += combined.values[9];
    float y = vertex[1] * combined.values[4];
    y += vertex[0] * combined.values[1];
    y += vertex[2] * combined.values[7];
    y += combined.values[10];
    float z = vertex[0] * combined.values[2];
    z += vertex[1] * combined.values[5];
    z += vertex[2] * combined.values[8];
    z += combined.values[11];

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
