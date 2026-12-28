#include "Contents/Models/ModelActor.h"
#include "Contents/Models/ModelNode.h"
#include "Contents/Models/ModelRendering.h"
#include "Render/Primitives/RenderCommandPool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Primitives/RenderVertexPool.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Resource/World/WorldResource.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Client/Mode/ModeMgr.h"

#include <algorithm>
#include <bit>
#include <cstring>

// INLINED
bool ModelTriangleVisible(const RenderVertex* a, const RenderVertex* b, const RenderVertex* c) {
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
void TransformModelUV(float& u, float& v, const ModelTextureTransform& transform) {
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
  const float cosineU = ClientCos(transform.values[rotationAngle]) * (u - g_depthAverageHalf);
  const float rotatedU = cosineU - ClientSin(transform.values[rotationAngle]) * (v - g_depthAverageHalf);
  const float resultU = rotatedU * transform.values[scaleU] + g_depthAverageHalf + transform.values[translationU];
  const float sineV = ClientSin(transform.values[rotationAngle]) * (u - g_depthAverageHalf);
  const float rotatedV = sineV + ClientCos(transform.values[rotationAngle]) * (v - g_depthAverageHalf);
  const float resultV = rotatedV * transform.values[scaleV] + g_depthAverageHalf + transform.values[translationV];

  u = resultU;
  v = resultV;
  return true;
}

// OFFSET: 0x00AB7D40
// FUNCTION: fn_17499
void C3dNodeV1::Draw(const float* matrix, unsigned char reversed, bool clip, unsigned char commandMode) {
  const struct matrix& camera = *reinterpret_cast<const struct matrix*>(matrix);
  struct matrix combined;
  combined.Compose(this->transform, camera);
  // GLOBAL: gl_24586
  static ProjectedVertex legacyProjected[30000];
  const int vertexCount = this->mesh->vertexCount;
  const vector3d* meshVertices = this->mesh->vertices;
  const vector3d lightColor = g_weatherEffect.lightColor;
  const vector3d ambient = g_weatherEffect.fog;

  if (g_weatherEffect.enabled) {
    g_modeMgr.GetGameMode();
  }

  const unsigned char alpha = this->model->alpha;

  for (int index = 0; index < vertexCount; ++index) {
    g_renderer->Project(&meshVertices[index].x, combined.values, legacyProjected[index]);
  }

  const unsigned outputVertexCount = static_cast<unsigned>(this->mesh->faceCount) * 3u;
  RenderVertex* vertices = g_renderer->vertices.Acquire(outputVertexCount);
  ModelFace* face = this->mesh->faces;
  const ModelFace* faceEnd = face + this->mesh->faceCount;
  ModelFaceState* state = this->faceState.empty() ? nullptr : &this->faceState[0];

  while (face != faceEnd) {
    const std::uint16_t texture = face->texture;
    RenderVertex* output;

    for (output = vertices; face != faceEnd; ++face, ++state) {
      if (face == nullptr) {
        break;
      }
      if (face->texture != texture) {
        break;
      }

      const RenderVertex* a = &legacyProjected[face->vertices[0]];
      const RenderVertex* b = &legacyProjected[face->vertices[1]];
      const RenderVertex& c = legacyProjected[face->vertices[2]];

      if (clip && !ModelTriangleVisible(a, b, &c)) {
        continue;
      }

      const bool winding = (c.y - a->y) * (b->x - a->x) < (b->y - a->y) * (c.x - a->x);
      if (!((winding && reversed == 0) || (!winding && reversed != 0)) && face->twoSided == 0) {
        continue;
      }

      output[0] = *a;
      output[1] = *b;
      output[2] = c;

      for (int i = 0; i < 3; ++i) {
        output[i].u = state->uv[i][0];
        output[i].v = state->uv[i][1];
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
        const int faceIndex = static_cast<int>(state - (this->faceState.empty() ? nullptr : &this->faceState[0]));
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

    if (output - vertices) {
      RenderCommand* command = g_renderer->AcquireCommand();
      command->vertices = vertices;
      command->vertexCount = static_cast<int>(output - vertices);
      command->texture = this->textures[texture % this->textures.size()];
      command->commandMode = commandMode;

      if (alpha < 255 || command->texture->Format() == TextureFormat::A4R4G4B4) {
        g_renderer->Submit(command, 1);
      } else {
        g_renderer->Submit(command, 0);
      }
      vertices = output;
    }
  }

  this->overrideColors = 0;

  for (std::list<C3dNode*>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
    (*it)->Draw(combined.values, reversed, clip, commandMode);
  }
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

// GLOBAL: gl_29986
static unsigned short g_modelCorderIndices[6][4] = {
  {0, 1, 0, 2}, {1, 3, 2, 3}, {4, 5, 4, 6}, {5, 7, 6, 7}, {0, 4, 1, 5}, {2, 6, 3, 7}
};

// OFFSET: 0x00AB8DB0
// FUNCTION: fn_48954
void C3dActor::DrawBounds(const float* matrix) {
  ProjectedVertex projected[8];
  for (int i = 0; i < sizeof(projected) / sizeof(projected[0]); ++i) {
    const vector3d& corner = this->oriented.corners[i];
    g_renderer->Project(&corner.x, matrix, projected[i]);
    projected[i].diffuse = 0xFFFFFFFF;
  }

  for (unsigned i = 0; i < 6; ++i) {
    RenderPrimitive* primitive = g_renderer->primitives.Acquire();
    for (int j = 0; j < 4; ++j) {
      primitive->vertices[j] = projected[g_modelCorderIndices[i][j]];
    }
    primitive->texture = g_texMgr.Default();
    primitive->primitiveType = 3;
    g_renderer->Submit(primitive, 0);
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
