#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Models/ModelActor.h"
#include "Contents/Models/ModelNode.h"
#include "Contents/World/World.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"

#include <cmath>
#include <cstring>

union ModelColor {
  std::uint32_t value;
  struct {
    unsigned char b;
    unsigned char g;
    unsigned char r;
    unsigned char a;
  };
};

// GLOBAL: gl_25474
static ModelColor g_modelFaceColors[90000];

namespace {
  // INLINED
  inline void Light(const float* normal, const matrix transform, const float* direction, const float* diffuse, const float* ambient, float* output) {
    float transformed[3];
    transformed[0] = ((normal[0] * transform.values[0] + normal[1] * transform.values[3]) + normal[2] * transform.values[6]) + 0.0f;
    transformed[1] = ((normal[0] * transform.values[1] + normal[1] * transform.values[4]) + normal[2] * transform.values[7]) + 0.0f;
    transformed[2] = ((normal[0] * transform.values[2] + normal[1] * transform.values[5]) + normal[2] * transform.values[8]) + 0.0f;
    const float inverse = 1.0f / SquareRoot((transformed[1] * transformed[1] + transformed[0] * transformed[0]) + transformed[2] * transformed[2]);
    const float dot = transformed[1] * inverse * direction[1] + transformed[0] * inverse * direction[0] + transformed[2] * inverse * direction[2];
    const float amount = dot > 0.0f ? dot : 0.0f;
    output[0] = amount * diffuse[0] + ambient[0];
    output[1] = amount * diffuse[1] + ambient[1];
    output[2] = amount * diffuse[2] + ambient[2];
    output[0] = output[0] < 1.0f ? output[0] : 1.0f;
    output[1] = output[1] < 1.0f ? output[1] : 1.0f;
    output[2] = output[2] < 1.0f ? output[2] : 1.0f;
  }

  // INLINED
  unsigned char Scale(float factor, float light, unsigned char channel) {
    const float value = (factor * light) * static_cast<float>(channel);
    return static_cast<unsigned char>(255.0f < value ? 255.0f : value);
  }

  // INLINED
  ModelColor LitColor(std::uint32_t source, float alpha, std::uint32_t shaded, const float* light) {
    const float factor = shaded > 0u ? 0.5f : 1.0f;
    ModelColor color;
    color.value = source;
    color.a = static_cast<unsigned char>(alpha * 255.0f);
    color.r = Scale(factor, light[0], color.r);
    color.g = Scale(factor, light[1], color.g);
    color.b = Scale(factor, light[2], color.b);
    return color;
  }

  // INLINED
  void GroundPosition(vector3d& world, const C3dNode* node, const float* matrix, const vector3d& vertex) {
    const vector3d position{
      ((vertex.y * matrix[3] + vertex.x * matrix[0]) + vertex.z * matrix[6]) + matrix[9],
      ((vertex.x * matrix[1] + vertex.y * matrix[4]) + vertex.z * matrix[7]) + matrix[10],
      ((vertex.x * matrix[2] + vertex.y * matrix[5]) + vertex.z * matrix[8]) + matrix[11]};
    world.x = position.x + node->model->GetPosition().x;
    world.y = position.y + node->model->GetPosition().y;
    world.z = position.z + node->model->GetPosition().z;
  }

  // INLINED
  int AddChannel(std::uint32_t sampled, std::uint32_t channel) {
    const int value = static_cast<int>(sampled) + channel;
    return value > 255 ? 255 : value;
  }
}

// OFFSET: 0x00AB78B0
// FUNCTION: fn_17491
C3dNode* C3dNode::Find(const char* selected) {
  if (this->name.compare(selected) == 0) {
    return this;
  }

  for (std::list<C3dNode*>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
    if (C3dNode* found = (*it)->Find(selected)) {
      return found;
    }
  }

  return nullptr;
}

// OFFSET: 0x00AB94A0
// FUNCTION: fn_17509
void C3dNode::OverrideColors() {
  this->overrideColors = 1;

  for (std::list<C3dNode*>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
    (*it)->OverrideColors();
  }
}

// OFFSET: 0x00ABB450
// FUNCTION: fn_17515
void C3dNode::SampleGroundColors(const CRenderer*, const float* matrix, const C3dGround15& ground) {
  const vector3d* vertices = this->mesh->vertices;
  const ModelFace* faces = this->mesh->faces;

  vector3d world;
  std::uint32_t sampled[3];
  constexpr int faceColorComponentCount = static_cast<int>((sizeof(faces[0].vertices) / sizeof(faces[0].vertices[0])) * (sizeof(sampled) / sizeof(sampled[0])));

  for (int index = 0; index < this->mesh->faceCount; ++index) {
    const ModelFace& face = faces[index];
    const ModelFaceState& state = this->faceState[index];

    GroundPosition(world, this, matrix, vertices[face.vertices[0]]);
    ground.WorldColor(world, sampled);
    this->faceValues[index * faceColorComponentCount] = AddChannel(sampled[0], (state.colors[0] >> 16) & 255u);
    this->faceValues[index * faceColorComponentCount + 1] = AddChannel(sampled[1], (state.colors[0] >> 8) & 255u);
    this->faceValues[index * faceColorComponentCount + 2] = AddChannel(sampled[2], state.colors[0] & 255u);

    GroundPosition(world, this, matrix, vertices[face.vertices[1]]);
    ground.WorldColor(world, sampled);
    this->faceValues[index * faceColorComponentCount + 3] = AddChannel(sampled[0], (state.colors[1] >> 16) & 255u);
    this->faceValues[index * faceColorComponentCount + 4] = AddChannel(sampled[1], (state.colors[1] >> 8) & 255u);
    this->faceValues[index * faceColorComponentCount + 5] = AddChannel(sampled[2], state.colors[1] & 255u);

    GroundPosition(world, this, matrix, vertices[face.vertices[2]]);
    ground.WorldColor(world, sampled);
    this->faceValues[index * faceColorComponentCount + 6] = AddChannel(sampled[0], (state.colors[2] >> 16) & 255u);
    this->faceValues[index * faceColorComponentCount + 7] = AddChannel(sampled[1], (state.colors[2] >> 8) & 255u);
    this->faceValues[index * faceColorComponentCount + 8] = AddChannel(sampled[2], state.colors[2] & 255u);
  }
}

// OFFSET: 0x00ABBB00
// FUNCTION: fn_17521
void C3dNode::Prepare(const float* matrix, const float* direction, const float* diffuse, const float* ambient, int shade) {
  struct matrix combined;
  combined.Compose(this->transform, *reinterpret_cast<const struct matrix*>(matrix));
  const struct matrix rotation = combined;

  const ModelTextureVertex* textureVertices;

  switch (shade) {
  case MODEL_SHADE_SMOOTH: {
    const ModelFace* faces = this->mesh->faces;
    textureVertices = this->mesh->textureVertices;
    const vector3d* normals = this->mesh->vertexNormals;
    for (int index = 0; index < this->mesh->faceCount; ++index) {
      for (int corner = 0; corner < 3; ++corner) {
        float light[3];
        Light(&normals[index * 3 + corner].x, rotation, direction, diffuse, ambient, light);
        g_modelFaceColors[index * 3 + corner] = LitColor(this->model->color, this->alpha, textureVertices[faces[index].textureVertices[corner]].shaded, light);
      }
    }
    break;
  }
  case MODEL_SHADE_FLAT: {
    ModelMesh* mesh = this->mesh;
    const ModelFace* faces = mesh->faces;
    textureVertices = mesh->textureVertices;
    const vector3d* normals = mesh->faceNormals;
    for (int index = 0; index < this->mesh->faceCount; ++index) {
      float light[3];
      Light(&normals[index].x, rotation, direction, diffuse, ambient, light);

      for (int corner = 0; corner < 3; ++corner) {
        const float red = light[0];
        const float green = light[1];
        const float blue = light[2];
        ModelColor color;
        color.value = this->model->color;
        color.a = static_cast<unsigned char>(this->alpha * 255.0f);
        const float factor = textureVertices[faces[index].textureVertices[corner]].shaded > 0u ? 0.5f : 1.0f;
        color.r = Scale(factor, red, color.r);
        color.g = Scale(factor, green, color.g);
        color.b = Scale(factor, blue, color.b);
        g_modelFaceColors[index * 3 + corner] = color;
      }
    }
    break;
  }
  case MODEL_SHADE_UNLIT: {
    for (int index = 0; index < this->mesh->faceCount; ++index) {
      for (int corner = 0; corner < 3; ++corner) {
        g_modelFaceColors[index * 3 + corner].value = this->model->color;
        g_modelFaceColors[index * 3 + corner].a = static_cast<unsigned char>(this->alpha * 255.0f);
      }
    }
    break;
  }
  }

  const ModelFace* face = this->mesh->faces;
  const ModelFace* const end = face + this->mesh->faceCount;
  textureVertices = this->mesh->textureVertices;
  ModelFaceState* state = &this->faceState[0];
  const ModelColor* colors = g_modelFaceColors;

  while (face != end) {
    const std::uint16_t texture = face->texture;
    CTexture* image = this->textures[texture % this->textures.size()];

    const float u = static_cast<float>(static_cast<double>(image->ImageWidth())) / static_cast<float>(static_cast<double>(image->TextureWidth()));
    const float v = static_cast<float>(static_cast<double>(image->ImageHeight())) / static_cast<float>(static_cast<double>(image->TextureHeight()));

    while (face != end && face->texture == texture) {
      for (int corner = 0; corner < 3; ++corner) {
        state->colors[corner] = colors[corner].value;
      }

      if (this->mesh->textureVertexCount == 0) {
        for (int corner = 0; corner < 3; ++corner) {
          float* uv = state->uv[corner];
          uv[0] = u;
          uv[1] = v;
        }
      } else {
        for (int corner = 0; corner < 3; ++corner) {
          const std::uint16_t vertex = face->textureVertices[corner];
          const float scaledU = u * textureVertices[vertex].u;
          const float scaledV = v * textureVertices[vertex].v;
          state->uv[corner][0] = scaledU;
          state->uv[corner][1] = scaledV;
        }
      }

      ++face;
      ++state;
      colors += 3;
    }
  }

  this->SampleGroundColors(g_renderer, combined.values, *g_modeMgr.GetGameMode()->scene->ground);

  for (std::list<C3dNode*>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
    (*it)->Prepare(combined.values, direction, diffuse, ambient, shade);
  }
}

// OFFSET: 0x00AB5DE0
// FUNCTION: fn_17465
C3dNodeV1::C3dNodeV1() = default;

// OFFSET: 0x00AB67C0
// FUNCTION: fn_47497
C3dNodeV1::~C3dNodeV1() = default;

// OFFSET: 0x00AB5EA0
// FUNCTION: fn_17466
C3dNodeV2::C3dNodeV2() = default;

// OFFSET: 0x00AB6860
// FUNCTION: fn_47479
C3dNodeV2::~C3dNodeV2() = default;
