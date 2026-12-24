#include "Client/Mode/ModeMgr.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/World/World.h"
#include "Network/Packets/NoticeEnums.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Render/Textures/SpritePixels.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>
#include <cstdlib>
#include <windows.h>

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(tagRECT) == 0x10);
static_assert(offsetof(tagRECT, left) == 0x0);
static_assert(offsetof(tagRECT, top) == 0x4);
static_assert(offsetof(tagRECT, right) == 0x8);
static_assert(offsetof(tagRECT, bottom) == 0xC);
#endif

// OFFSET: 0x00CA93D0
// FUNCTION: fn_51765
void CGameActor::AddMoveDistance(const vector3d& previous, int unused) {
  const float deltaX = this->placement.position.x - previous.x;
  const float deltaZ = this->placement.position.z - previous.z;
  this->dist += SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
}

// OFFSET: 0x00CA9430
// FUNCTION: fn_51767
void CGameActor::AdjustDummyDirection(int& direction) {
  if (this->objectType == NPC_MOB_TYPE) {
    const int job = this->job;
    if ((job >= JT_S_DUMMY_100_SMALL && job <= JT_S_DUMMY_100_DORAMP) || (job >= JT_S_DUMMY_SMALL_R10 && job <= JT_S_DUMMY_LARGE_R30)) {
      direction += 4;
    }
  }
}

// OFFSET: 0x00CA9470
// FUNCTION: fn_52440
vector3d CRenderObject::GetVelocityTo(vector3d to, float speed) const {
  const float scale = speed / this->CalcDist(to.x, to.y, to.z);
  return vector3d{
    (to.x - this->placement.position.x) * scale, (to.y - this->placement.position.y) * scale, (to.z - this->placement.position.z) * scale};
}

// OFFSET: 0x00CA9530
// FUNCTION: fn_51769
void CGameActor::SetAccel(float value) {
  this->accel.x = ClientSine(static_cast<int>(this->render.angle)) * value;
  this->accel.z = ClientCosine(static_cast<int>(this->render.angle)) * -value;
}

// OFFSET: 0x00CA9580
// FUNCTION: fn_21007
float CRenderObject::Heading(float x, float z, float targetX, float targetZ) {
  const float deltaX = targetX - x;
  const float deltaZ = targetZ - z;
  float angle = (static_cast<float>(std::atan2(static_cast<double>(deltaX), static_cast<double>(-deltaZ))) / 3.141592f) * 180.0f;
  if (angle >= 360.0f) {
    angle -= 360.0f;
  }

  if (angle < 0.0f) {
    angle += 360.0f;
  }

  return angle;
}

// OFFSET: 0x00CA9610
// FUNCTION: fn_21008
void CRenderObject::Face(float x, float z) {
  const float deltaX = x - this->placement.position.x;
  const float deltaZ = z - this->placement.position.z;
  if (0.0f != deltaX || 0.0f != deltaZ) {
    float angle = (static_cast<float>(std::atan2(static_cast<double>(deltaX), static_cast<double>(-deltaZ))) / 3.141592f) * 180.0f;
    this->render.angle = angle;
    if (angle >= 360.0f) {
      angle -= 360.0f;
      this->render.angle = angle;
    }

    if (angle < 0.0f) {
      this->render.angle = angle + 360.0f;
    }
  }
}

// OFFSET: 0x00CA96C0
// FUNCTION: fn_21009
float CRenderObject::CalcDist(float x, float z) const {
  const float deltaX = x - this->placement.position.x;
  const float deltaZ = z - this->placement.position.z;
  return SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
}

// OFFSET: 0x00CA9700
// FUNCTION: fn_21010
float CRenderObject::CalcDist(float x, float y, float z) const {
  const float deltaX = x - this->placement.position.x;
  const float deltaZ = z - this->placement.position.z;
  const float deltaY = y - this->placement.position.y;
  const float horizontal = SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
  return SquareRoot(horizontal * horizontal + deltaY * deltaY);
}

// INLINED
static void GroundLightAt(const vector3d& position, float& red, float& green, float& blue) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  GroundGeometry* ground = mode->scene->ground;
  if (ground->IsNewVer()) {
    int column;
    int row;
    mode->WorldCell(position.x, position.z, column, row);
    ground->Lighting(column, row, red, green, blue);
  }
}

// OFFSET: 0x00CA9770
// FUNCTION: fn_21011
bool CRenderObject::PrepareSprite(
  int unused, int layer, float scale, const SpriteFrameCell& cell, float x, float y, const float* position, float shift, float* bottomDepth,
  float* topDepth, const SpriteRleImage* image, SpriteQuad* quad, tagRECT* bounds, std::uint32_t* color, int offsetX, int offsetY, bool behind
) {
  const float depthBias = this->render.distanceScale * g_cameraScaleX;
  const float scaleY = scale * cell.scaleY * this->render.scale;
  const float scaleX = scale * cell.scaleX * this->render.scale;
  float top = static_cast<float>(static_cast<double>(cell.y + offsetY) * scaleY + static_cast<double>(y));
  float bottom = static_cast<float>(
    static_cast<double>((image->doubleHeight + 1) * image->height + cell.y + offsetY) * scaleY + static_cast<double>(y) + 1.0
  );
  float left;
  float right;

  if (cell.mirrored & 1) {
    left = static_cast<float>(static_cast<double>((image->doubleWidth + 1) * image->width + cell.x + offsetX) * scaleX + static_cast<double>(x));
    right = static_cast<float>(static_cast<double>(offsetX + cell.x) * scaleX + static_cast<double>(x) + 1.0);
    if (top >= static_cast<float>(g_renderer->viewport.height) || bottom <= 0.0f || right >= static_cast<float>(g_renderer->viewport.width) ||
        left <= 0.0f) {
      return false;
    }
  } else {
    left = static_cast<float>(static_cast<double>(cell.x + offsetX) * scaleX + static_cast<double>(x));
    right = static_cast<float>(static_cast<double>((image->doubleWidth + 1) * image->width + cell.x + offsetX) * scaleX + static_cast<double>(x) + 1.0);
    if (top >= static_cast<float>(g_renderer->viewport.height) || bottom <= 0.0f || left >= static_cast<float>(g_renderer->viewport.width) ||
        right <= 0.0f) {
      return false;
    }
  }

  if ((this->render.flags & 0x80) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 0.0f;
    if (phase <= 18) {
      factor = g_sinTable[phase * 5] * 0.3f;
    } else if (phase <= 20) {
      factor = 0.3f;
    } else if (phase <= 23) {
      factor = static_cast<float>(23 - phase) * 0.1f;
    }
    factor *= bottom - top;
    top -= factor;
    bottom -= factor;
  }

  if ((this->render.flags & 0x20) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 1.0f;
    if (phase <= 3) {
      factor = (100.0f - static_cast<float>(phase) * 20.0f) * 0.01f;
    } else if (phase <= 33) {
      int remainder = std::rand() % 6;
      if (remainder < 0) {
        remainder = 0;
      }
      factor = 0.4f - static_cast<float>(remainder) * 0.01f;
    }
    top += (bottom - top) * (1.0f - factor);
  }

  if (this->render.flatDepth != 0) {
    *bottomDepth = (static_cast<float>(unused) * g_cameraScaleY + 0.1f - g_cameraScaleY * 20.0f) +
                   static_cast<float>(this->render.depthLayer) * g_cameraScaleY;
    *topDepth = (static_cast<float>(unused) * g_cameraScaleY + 0.1f - g_cameraScaleY * 20.0f) +
                static_cast<float>(this->render.depthLayer) * g_cameraScaleY;
  } else {
    const float height = bottom - y;
    const float rise = top - y;
    if (this->render.isLieOnGround) {
      *bottomDepth = 1.0f / (position[2] - height * g_cotangent) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
      *topDepth = 1.0f / (position[2] - rise * g_cotangent) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
    } else if (behind) {
      *bottomDepth = 1.0f / (height * 0.06f + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
      *topDepth = 1.0f / (rise * 0.06f + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
    } else {
      *bottomDepth = 1.0f / (height * g_tangent + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
      *topDepth = 1.0f / (rise * g_tangent + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
    }
  }

  quad->left = left + shift;
  quad->top = top;
  quad->bottom = bottom;
  quad->right = right + shift;
  quad->bottomRhw = *bottomDepth;
  quad->topRhw = *topDepth;
  quad->angle = static_cast<float>(cell.rotation + this->render.spriteAngle);
  bounds->left = static_cast<int>(left);
  bounds->top = static_cast<int>(top);
  bounds->right = static_cast<int>(right);
  bounds->bottom = static_cast<int>(bottom);

  float lightRed = 1.0f;
  float lightGreen = 1.0f;
  float lightBlue = 1.0f;
  if (this->render.useGroundLighting == 1 && g_serviceOptions.Get(TT_LIGHTMAP_ON_OFF)) {
    GroundLightAt(this->placement.position, lightRed, lightGreen, lightBlue);
  }

  const float alpha = static_cast<float>(this->render.colorChannels.alpha);
  const float red = static_cast<float>(this->render.colorChannels.red) * lightRed;
  const float green = static_cast<float>(this->render.colorChannels.green) * lightGreen;
  const float blue = static_cast<float>(this->render.colorChannels.blue) * lightBlue;
  if (this->render.isSingleColor && this->render.overrideColor != 0xFFFF0000) {
    *color = this->render.overrideColor;
  } else {
    SpriteColor* channels = reinterpret_cast<SpriteColor*>(color);
    channels->alpha = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.alpha) * alpha) / 255.0f);
    channels->red = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.red) * red) / 255.0f);
    channels->green = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.green) * green) / 255.0f);
    channels->blue = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.blue) * blue) / 255.0f);
  }
  quad->color = *color;

  if ((this->render.flags & 0x40) != 0) {
    const short phase = this->render.effectPhase;
    if (phase <= 36) {
      float angle = 180.0f - g_sinTable[90 + phase * 5] * 180.0f;
      quad->angle = angle;
      if (angle >= 360.0f) {
        quad->angle = angle - 360.0f;
        return true;
      }
    } else {
      quad->angle = 0.0f;
    }
  }

  return true;
}

// OFFSET: 0x00CAD9E0
// FUNCTION: fn_21057
bool CRenderObject::GetTargetPos(std::uint32_t targetAid, vector3d& targetPos) const {
  const CGameMode* mode = g_modeMgr.GetGameMode();
  bool found = true;

  if (targetAid == g_session.m_aid) {
    const vector3d& playerPos = mode->scene->player->placement.position;
    targetPos = playerPos;
  } else if (const CRenderObject* actor = mode->scene->GetGameActorByAID(targetAid)) {
    targetPos = actor->placement.position;
  } else {
    found = false;
    const vector3d& playerPos = mode->scene->player->placement.position;
    const vector3d& position = this->placement.position;
    const vector3d delta = {playerPos.x - position.x, playerPos.y - position.y, playerPos.z - position.z};
    targetPos = vector3d{position.x - delta.x, position.y - delta.y, position.z - delta.z};
  }

  return found;
}
