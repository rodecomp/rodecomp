#include "Render/Primitives/RenderPrimitivePool.h"
#include <new>
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Contents/Actors/ActorEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/World/World.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Utility/Math/AffineMatrix.h"

#include <cstring>

// INLINED
static __forceinline float ToRadians(const float& degrees) {
  return (degrees / 180.0f) * 3.141592f;
}

// INLINED
static __forceinline bool IsParticleActive(const CSpriteParticle* particle) {
  if (0.0f == particle->life) {
    return true;
  }
  return particle->life * 60.0f > static_cast<float>(particle->elapsedFrames);
}

// OFFSET: 0x00B40B60
// FUNCTION: fn_18861
CSpriteParticle::CSpriteParticle(vector3d position, int flags)
  : CParticle(position, flags), velocity({0.0f, 0.0f, 0.0f}), sprite(nullptr), action(nullptr) {
  this->Reset();
}

// OFFSET: 0x00B40CA0
// FUNCTION: fn_45983
__declspec(noinline) CSpriteParticle::~CSpriteParticle() {
}

// OFFSET: 0x00B40D60
// FUNCTION: fn_45984
__forceinline void CSpriteParticle::ScaleByActorFadePulse(float& scale) const {
  if (CRenderObject* actor = FindRenderObject(this->actorId)) {
    actor->ScaleByFadePulse(scale);
  }
}

// OFFSET: 0x00B40D90
// FUNCTION: fn_18863
void CSpriteParticle::Reset() {
  CParticle::Reset();
  this->sprite = nullptr;
  this->action = nullptr;
  this->frameDelay = 0;
  this->spin = 0;
  this->velocity.x = 0;
  this->velocity.y = 0;
  this->velocity.z = 0;
  this->animation = 0;
  this->frame = 0;
  this->loopMode = MT_LOOP;
  this->applyActorExtentLift = {false, false};
  this->screenOffsetX = 0;
  this->screenOffsetY = 0;
  this->actorId = 0;
}

// OFFSET: 0x00B40E30
// FUNCTION: fn_18864
void CSpriteParticle::UpdateFrame() {
  if (!this->action || this->loopMode == MT_MANUAL_FRAME) {
    return;
  }

  const long long frameCount = this->action->FrameCount(this->animation);
  const long long delay = static_cast<long long>(this->frameDelay);
  if (0 == delay || (this->elapsedFrames >= delay && 0 == this->elapsedFrames % delay)) {
    ++this->frame;
  }

  switch (this->loopMode) {
  case MT_LOOP:
    if (this->frame >= frameCount) {
      this->frame = 0;
    }
    break;
  case MT_ONETIME:
    if (this->frame >= frameCount) {
      this->life = -1.0f;
    }
    break;
  case MT_STATIC:
    if (this->frame >= frameCount) {
      this->frame = static_cast<int>(frameCount) - 1;
    }
    break;
  }
}

namespace {
struct QuadPoint {
  float x;
  float y;
  float z;

  // INLINED
  QuadPoint() : x(0.0f), y(0.0f), z(0.0f) {
  }

  // INLINED
  void Set(float px, float py, float pz) {
    this->x = px;
    this->y = py;
    this->z = pz;
  }

  // INLINED
  void MatrixMult(const QuadPoint& point, const matrix& transform) {
    this->x = point.x * transform.v11 + point.y * transform.v21 + point.z * transform.v31 + transform.v41;
    this->y = point.x * transform.v12 + point.y * transform.v22 + point.z * transform.v32 + transform.v42;
    this->z = point.x * transform.v13 + point.y * transform.v23 + point.z * transform.v33 + transform.v43;
  }
};
}

// OFFSET: 0x00B40F30
// FUNCTION: fn_18865
void CSpriteParticle::Draw(char mode) {
  if (mode == 1) {
    this->UpdateFrame();
  }

  if (!IsParticleActive(this)) {
    return;
  }
  CSprRes* sprite = this->sprite;
  if (!sprite) {
    return;
  }
  CActRes* action = this->action;
  if (!action) {
    return;
  }

  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  float screenX;
  float screenY;
  float distance;
  g_renderer->ProjectViewport(&this->position.x, view, &screenX, &screenY, &distance);
  float scaleDistance = g_renderer->ScaleDistance(distance);
  this->ScaleByActorFadePulse(scaleDistance);

  const ActionFrame& frame = action->Frame(this->animation, this->frame);
  for (int i = 0; i < frame.cellCount; ++i) {
    const SpriteFrameCell& cell = frame.Cell(i);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    SpriteAtlasRecord record{};
    CTexture* texture = image->surface;
    if (!texture) {
      texture = g_renderer->atlas.Find(image, sprite->palette, record);
      if (!texture) {
        CRenderer* renderer = g_renderer;
        CTexture* inserted = renderer->atlas.Insert(image, sprite->palette, record);
        if (renderer != nullptr) {
          texture = inserted;
        } else {
          texture = inserted;
        }
      }
    } else {
      record.u0 = 0.0f;
      record.v0 = 0.0f;
      record.u1 = static_cast<float>(image->surface->ImageWidth()) / static_cast<float>(image->surface->TextureWidth());
      record.v1 = static_cast<float>(image->surface->ImageHeight()) / static_cast<float>(image->surface->TextureHeight());
    }

    if ((cell.mirrored & 1) != 0) {
      this->SetQuad(this->vertices, record.v1, record.v0, record.u1, record.u0);
    } else {
      this->SetQuad(this->vertices, record.v1, record.v0, record.u0, record.u1);
    }

    RenderPrimitive* primitive = g_renderer->primitives.Acquire();
    std::memcpy(primitive->vertices, this->vertices, sizeof(this->vertices));
    primitive->texture = texture;

    if ((this->renderOptions & 0x200) != 0) {
      const int a = static_cast<int>(
        static_cast<float>(this->alpha) * (1.0f / 255.0f) *
        (static_cast<float>(cell.colorChannels.alpha) * (1.0f / 255.0f)) * 255.0f
      );
      for (int v = 0; v < 4; ++v) {
        primitive->vertices[v].diffuse =
          ((static_cast<std::uint8_t>(a) << 8 | cell.colorChannels.red) << 8 | cell.colorChannels.green) << 8 | cell.colorChannels.blue;
      }
    }

    const float width = static_cast<float>(image->width);
    const float height = static_cast<float>(image->height);
    const float halfWidth = width * g_depthAverageHalf;
    const float halfHeight = height * g_depthAverageHalf;
    const float cellScaleX = (scaleDistance * cell.scaleX) / (distance * g_renderer->viewport.scaleX);
    const float cellScaleY = (scaleDistance * cell.scaleY) / (distance * g_renderer->viewport.scaleY);

    matrix scaleMatrix;
    scaleMatrix.SetScale(cellScaleX * halfWidth, cellScaleY * halfHeight, 1.0f);
    matrix cellRotation;
    cellRotation.MakeZRotation(ToRadians(static_cast<float>(cell.rotation)));
    matrix cellTranslate;
    cellTranslate.MakeTranslate((static_cast<float>(cell.x) + halfWidth) * cellScaleX, (static_cast<float>(cell.y) + halfHeight) * cellScaleY, 0.0f);

    matrix scratch;
    scratch.Compose(scaleMatrix, cellRotation);
    matrix cellMatrix;
    cellMatrix.Compose(scratch, cellTranslate);

    QuadPoint cellVertices[4];
    for (int v = 0; v < 4; ++v) {
      const RenderVertex& vertex = primitive->vertices[v];
      QuadPoint point;
      point.x = vertex.x;
      point.y = vertex.y;
      point.z = vertex.z;
      cellVertices[v].Set(
          point.x * cellMatrix.values[0] + point.y * cellMatrix.values[3] + point.z * cellMatrix.values[6] + cellMatrix.values[9],
          point.x * cellMatrix.values[1] + point.y * cellMatrix.values[4] + point.z * cellMatrix.values[7] + cellMatrix.values[10],
          point.x * cellMatrix.values[2] + point.y * cellMatrix.values[5] + point.z * cellMatrix.values[8] + cellMatrix.values[11]);
    }

    matrix worldScale;
    worldScale.SetScale(this->scale, this->scale, 1.0f);
    matrix worldRotation;
    worldRotation.MakeZRotation(ToRadians(this->angle));
    worldRotation.AppendXRotation(ToRadians(g_modeMgr.GetGameMode()->camera->camera.pitch));
    worldRotation.AppendYRotation(ToRadians(g_modeMgr.GetGameMode()->camera->camera.yaw));
    matrix worldTranslate;
    const vector3d& position = this->position;
    worldTranslate.MakeTranslate(position.x, position.y, position.z);

    scratch.Compose(worldScale, worldRotation);
    matrix world;
    world.Compose(scratch, worldTranslate);
    matrix finalTransform;
    finalTransform.Compose(world, this->transform);

    QuadPoint worldVertices[4];
    for (int v = 0; v < 4; ++v) {
      worldVertices[v].MatrixMult(cellVertices[v], finalTransform);
      g_renderer->Project(&worldVertices[v].x, view, primitive->vertices[v]);
    }

    if (CRenderObject* renderObject = FindRenderObject(this->actorId)) {
      float offsetX = this->screenOffsetX;
      float offsetY = this->screenOffsetY;
      CGameActor* actor = static_cast<CGameActor*>(renderObject);
      if (actor->GetMonsterTransformJob() <= 0) {
        if (this->applyActorExtentLift.first) {
          float extent[2];
          float* p = actor->GetExtent(extent);
          offsetX += p[0];
          offsetY += p[1];
        }
        if (this->applyActorExtentLift.second) {
          offsetY -= static_cast<float>(static_cast<double>(renderObject->hover.offset));
        }
      }
      offsetX *= scaleDistance;
      offsetY *= scaleDistance;
      primitive->vertices[0].x += offsetX;
      primitive->vertices[0].y += offsetY;
      primitive->vertices[1].x += offsetX;
      primitive->vertices[1].y += offsetY;
      primitive->vertices[2].x += offsetX;
      primitive->vertices[2].y += offsetY;
      primitive->vertices[3].x += offsetX;
      primitive->vertices[3].y += offsetY;
    }

    const float depthOffset = static_cast<float>(i) * 0.00001f + this->depthOffset;
    if (0.0f != depthOffset) {
      for (int v = 0; v < 4; ++v) {
        primitive->vertices[v].rhw += depthOffset;
        primitive->vertices[v].z = RhwToDepth(primitive->vertices[v].rhw);
      }
    }

    primitive->sourceBlend = 5;
    primitive->destinationBlend = this->flags != 5 ? 6 : 2;
    g_renderer->Submit(primitive, this->flags);
  }
}

// OFFSET: 0x00B41D60
// FUNCTION: fn_18866
void CSpriteParticle::SetAction(const char* name) {
  if (this->action) {
    this->action->Unlock();
  }

  this->action = static_cast<CActRes*>(ResourceMgr::Instance().Load(name));
  if (this->action) {
    this->action->Lock();
  }
}

// OFFSET: 0x00B41DA0
// FUNCTION: fn_18867
void CSpriteParticle::SetSprite(const char* name) {
  if (this->sprite) {
    this->sprite->Unlock();
  }

  this->sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(name));
  if (this->sprite) {
    this->sprite->Lock();
  }
}
