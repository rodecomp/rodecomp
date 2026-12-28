#include "Contents/Models/ModelNode.h"

#include <cstring>
#include <memory>

// OFFSET: 0x00AB5CE0
// FUNCTION: fn_17464
C3dNode::C3dNode() : model(nullptr), parent(nullptr), mesh(nullptr), alpha(1.0f), overrideColors(0) {
}

// OFFSET: 0x00AB66A0
// FUNCTION: fn_17471
C3dNode::~C3dNode() {
  for (C3dNode* child : this->children) {
    delete child;
  }

  this->children.clear();
  this->textures.clear();
  this->faceState.clear();
  this->faceValues.clear();
}

// OFFSET: 0x00AB7040
// FUNCTION: fn_17481
void C3dNode::Initialize(const C3dNodeRes&) {
}

// OFFSET: 0x00AB9110
// FUNCTION: fn_17506
void C3dNode::Animate(double) {
}

// OFFSET: 0x00AB7D30
// FUNCTION: fn_17498
void C3dNode::Draw(const float*, unsigned char, bool, unsigned char) {
}

// OFFSET: 0x00AB7050
// FUNCTION: fn_17482
void C3dNodeV1::Initialize(const C3dNodeRes& base) {
  const auto& resource = static_cast<const C3dNodeResV1&>(base);
  this->name = resource.name;
  this->mesh = resource.mesh;
  this->textures.resize(resource.textures.size());
  for (unsigned int i = 0; i < resource.textures.size(); ++i) {
    this->textures[i] = resource.textures[i];
  }

  this->alpha = static_cast<float>(resource.alpha) / 255.0f;

  if (this->scaleKeys.size() == 0) {
    this->scaleKeys.Add(0, resource.scale[0], resource.scale[1], resource.scale[2], 1.0f, 0.0f, 0.0f, 0.0f);
  }

  std::vector<ModelRotationKey>& rotationKeys = this->rotationKeys;
  const std::vector<ModelRotationKey>& rotations = resource.rotationKeys;
  if (&rotationKeys != &rotations) {
    rotationKeys.assign(rotations.data(), std::to_address(rotations.end()));
  }

  if (this->rotationKeys.size() == 0) {
    this->rotationKeys.Add(0, resource.axis[0], resource.axis[1], resource.axis[2], resource.angle);
  }

  std::vector<ModelPositionKey>& positionKeys = this->positionKeys;
  positionKeys = resource.legacyPositionKeys;

  if (this->positionKeys.size() == 0) {
    this->positionKeys.Add(0, resource.position[0], resource.position[1], resource.position[2]);
  }

  for (auto it = resource.children.begin(); it != resource.children.end(); ++it) {
    C3dNode* child = new C3dNodeV1;
    this->children.push_back(child);
    child->model = this->model;
    child->parent = this;
    child->Initialize(**it);
  }

  this->faceState.resize(this->mesh->faceCount);
  this->faceValues.resize(this->mesh->faceCount * 9u);
}

// OFFSET: 0x00AB73F0
// FUNCTION: fn_17484
void C3dNodeV2::Initialize(const C3dNodeRes& base) {
  const auto& resource = static_cast<const C3dNodeResV2&>(base);
  this->name = resource.name;
  this->mesh = resource.mesh;
  std::memcpy(this->resourceTransform.values, resource.transform, sizeof(resource.transform));

  if (!this->parent) {
    this->localTransform = this->resourceTransform;
  } else {
    const matrix world = this->resourceTransform;
    const matrix parentWorld = static_cast<C3dNodeV2*>(this->parent)->resourceTransform;
    matrix inverse;
    inverse.MakeInverse(parentWorld);
    this->localTransform.Compose(world, inverse);
  }

  auto& scaleKeys = this->scaleKeys;
  scaleKeys = resource.scaleKeys;
  auto& rotationKeys = this->rotationKeys;
  rotationKeys = resource.rotationKeys;
  auto& positionKeys = this->positionKeys;
  positionKeys = resource.positionKeys;
  auto& textureKeys = this->textureKeys;
  textureKeys = resource.textureKeys;

  for (auto resourceChildIt = resource.children.begin(); resourceChildIt != resource.children.end(); ++resourceChildIt) {
    auto* child = new C3dNodeV2;
    child->parent = this;
    child->model = this->model;
    child->Initialize(**resourceChildIt);
    this->children.push_back(child);
  }

  this->alpha = static_cast<float>(resource.alpha) * 0.00390625f;
  for (auto it = resource.textures.begin(); it != resource.textures.end(); ++it) {
    this->textures.push_back(*it);
  }

  this->alpha = static_cast<float>(resource.alpha) / 255.0f;
  this->faceState.resize(this->mesh->faceCount);
  this->faceValues.resize(this->mesh->faceCount * 9u);
}

// OFFSET: 0x00AB9120
// FUNCTION: fn_17507
void C3dNodeV1::Animate(double frame) {
  const int sampleFrame = static_cast<int>(frame);
  matrix position;
  matrix scale;
  matrix rotation;
  position.Identity();
  scale.Identity();
  rotation.Identity();
  this->positionKeys.Sample(sampleFrame, position);
  this->rotationKeys.Sample(sampleFrame, rotation);
  this->scaleKeys.Sample(sampleFrame, scale);
  matrix combined;
  combined.Compose(scale, rotation);
  this->transform.Compose(combined, position);

  for (auto it = this->children.begin(); it != this->children.end(); ++it) {
    (*it)->Animate(frame);
  }
}

// INLINED
inline bool ModelTriangleVisible(const RenderVertex* a, const RenderVertex* b, const RenderVertex* c) {
  if (std::min(std::min(a->x, b->x), c->x) >= static_cast<float>(g_renderer->viewport.width)) {
    return false;
  }

  if (0.0f > std::max(std::max(a->x, b->x), c->x)) {
    return false;
  }

  if (std::min(std::min(a->y, b->y), c->y) >= static_cast<float>(g_renderer->viewport.height)) {
    return false;
  }

  if (0.0f > std::max(std::max(a->y, b->y), c->y)) {
    return false;
  }

  return !(0.0f > a->rhw || 0.0f > b->rhw || 0.0f > c->rhw);
}

namespace {
  struct ProjectedVertex : RenderVertex {
    // INLINED
    ProjectedVertex() : RenderVertex{0, 0, 0, 0, 0, 0xFF000000u, 0, 0} {
    }
  };
}

// INLINED
inline void TransformModelUV(float& u, float& v, const ModelTextureTransform& transform) {
  const float cosineU = ClientCos(transform.values[4]) * (u - g_depthAverageHalf);
  const float rotatedU = cosineU - ClientSin(transform.values[4]) * (v - g_depthAverageHalf);
  const float resultU = rotatedU * transform.values[2] + g_depthAverageHalf + transform.values[0];
  const float cosineV = ClientCos(transform.values[4]) * (v - g_depthAverageHalf);
  const float rotatedV = ClientSin(transform.values[4]) * (u - g_depthAverageHalf) + cosineV;
  const float resultV = rotatedV * transform.values[3] + g_depthAverageHalf + transform.values[1];

  u = resultU;
  v = resultV;
}


// OFFSET: 0x00AB6D40
// FUNCTION: fn_51920
bool C3dNodeV2::TransformTexture(int texture, float& u, float& v) {
  const auto found = this->textureTransforms.find(texture);
  if (found == this->textureTransforms.end()) {
    return false;
  }

  const ModelTextureTransform& transform = found->second;
  enum TextureTransformIndex : int { translationU, translationV, scaleU, scaleV, rotationAngle };
  const float cosineU = ClientCos(transform.values[rotationAngle]) * (u - 0.5f);
  const float rotatedU = cosineU - ClientSin(transform.values[rotationAngle]) * (v - 0.5f);
  const float resultU = rotatedU * transform.values[scaleU] + 0.5f + transform.values[translationU];
  const float sineV = ClientSin(transform.values[rotationAngle]) * (u - 0.5f);
  const float rotatedV = sineV + ClientCos(transform.values[rotationAngle]) * (v - 0.5f);
  const float resultV = rotatedV * transform.values[scaleV] + 0.5f + transform.values[translationV];

  u = resultU;
  v = resultV;
  return true;
}


// OFFSET: 0x00AB84B0
// FUNCTION: fn_17500
void C3dNodeV2::Draw(const float* matrix, unsigned char reversed, bool clip, unsigned char commandMode) {
  auto& faceState = this->faceState;
  const struct matrix& camera = *reinterpret_cast<const struct matrix*>(matrix);
  struct matrix combined;
  combined.Compose(this->transform, camera);
  // GLOBAL: gl_24587
  static ProjectedVertex projected[30000];
  const vector3d* meshVertices = this->mesh->vertices;
  const int vertexCount = this->mesh->vertexCount;
  const vector3d lightColor = g_weatherEffect.lightColor;
  const vector3d ambient = g_weatherEffect.fog;

  if (g_weatherEffect.enabled) {
    g_modeMgr.GetGameMode();
  }

  const unsigned char alpha = this->model->alpha;

  for (int index = 0; index < vertexCount; ++index) {
    g_renderer->Project(&meshVertices[index].x, combined.values, projected[index]);
  }

  const unsigned outputVertexCount = static_cast<unsigned>(this->mesh->faceCount) * 3u;
  RenderVertex* vertices = g_renderer->vertices.Acquire(outputVertexCount);
  ModelFace* face = this->mesh->faces;
  ModelFace* const faceEnd = face + this->mesh->faceCount;
  ModelFaceState* state = faceState.empty() ? nullptr : &faceState[0];

  while (face != faceEnd) {
    RenderVertex* output = vertices;
    const std::uint16_t texture = face->texture;
    int flags = 0;

    while (face != faceEnd && face && face->texture == texture) {
      const RenderVertex& a = projected[face->vertices[0]];
      const RenderVertex& b = projected[face->vertices[1]];
      const RenderVertex& c = projected[face->vertices[2]];

      if (!clip || ModelTriangleVisible(&a, &b, &c)) {
        const bool winding = (c.y - a.y) * (b.x - a.x) > (b.y - a.y) * (c.x - a.x);

        if ((winding == true && reversed == 0) || (winding == false && reversed == 1) || face->twoSided == 1) {
          output[0] = a;
          output[1] = b;
          output[2] = c;

          for (int corner = 0; corner < 3; ++corner) {
            output[corner].u = state->uv[corner][0];
            output[corner].v = state->uv[corner][1];
          }

          for (int corner = 0; corner < 3; ++corner) {
            const auto found = this->textureTransforms.find(face->texture);

            if (found != this->textureTransforms.end()) {
              TransformModelUV(output[corner].u, output[corner].v, found->second);
              flags = 0x20;
            }
          }

          if (g_overrideColor) {
            for (int corner = 0; corner < 3; ++corner) {
              SpriteColor color = state->colorChannels[corner];
              color.alpha = alpha;
              color.red = static_cast<std::uint8_t>(color.red * ambient.x);
              color.green = static_cast<std::uint8_t>(color.green * ambient.y);
              color.blue = static_cast<std::uint8_t>(color.blue * ambient.z);
              output[corner].diffuseChannels = color;
            }
          } else if (this->overrideColors) {
            for (int corner = 0; corner < 3; ++corner) {
              SpriteColor color = state->colorChannels[corner];
              color.alpha = 0x80;
              output[corner].diffuseChannels = color;
            }
          } else if (g_weatherEffect.enabled) {
            const int faceIndex = static_cast<int>(state - (faceState.empty() ? nullptr : &faceState[0]));
            for (int corner = 0; corner < 3; ++corner) {
              SpriteColor color = state->colorChannels[corner];
              color.alpha = alpha;
              const int channel = faceIndex * 9 + corner * 3;
              color.red = static_cast<std::uint8_t>(this->faceValues[channel] * lightColor.x);
              color.green = static_cast<std::uint8_t>(this->faceValues[channel + 1] * lightColor.y);
              color.blue = static_cast<std::uint8_t>(this->faceValues[channel + 2] * lightColor.z);
              output[corner].diffuseChannels = color;
            }
          } else {
            for (int corner = 0; corner < 3; ++corner) {
              SpriteColor color = state->colorChannels[corner];
              color.alpha = alpha;
              color.red = static_cast<std::uint8_t>(color.red * lightColor.x);
              color.green = static_cast<std::uint8_t>(color.green * lightColor.y);
              color.blue = static_cast<std::uint8_t>(color.blue * lightColor.z);
              output[corner].diffuseChannels = color;
            }
          }

          output += 3;
        }
      }

      ++face;
      ++state;
    }

    const int count = static_cast<int>(output - vertices);

    if (count) {
      RenderCommand* command = g_renderer->AcquireCommand();
      command->vertices = vertices;
      command->vertexCount = count;
      command->texture = this->textures[texture % this->textures.size()];
      command->commandMode = commandMode;

      if (alpha < 255 || command->texture->Format() == TextureFormat::A4R4G4B4) {
        g_renderer->Submit(command, flags | 1);
      } else {
        g_renderer->Submit(command, flags);
      }
      vertices = output;
    }
  }

  this->overrideColors = 0;

  for (std::list<C3dNode*>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
    (*it)->Draw(combined.values, reversed, clip, commandMode);
  }
}


// OFFSET: 0x00AB9210
// FUNCTION: fn_17508
void C3dNodeV2::Animate(double frame) {
  this->transform.Identity();
  const float selected = static_cast<float>(frame);
  this->scaleKeys.Sample(selected, this->transform);
  this->rotationKeys.Sample(selected, this->localTransform, this->transform);
  this->positionKeys.Sample(selected, this->localTransform, this->transform);
  this->textureTransforms.clear();

  for (auto it = this->textureKeys.begin(); it != this->textureKeys.end(); ++it) {
    it->second.Sample(selected, this->textureTransforms[it->first]);
  }

  for (auto it = this->children.begin(); it != this->children.end(); ++it) {
    (*it)->Animate(frame);
  }
}
