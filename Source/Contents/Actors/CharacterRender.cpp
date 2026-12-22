#include "Contents/Actors/CharacterRender.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/AccessoryId.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Sprites/SpriteLayerDrawing.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Contents/Sprites/SpriteRidingPolicy.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Render/Textures/SpritePixels.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Script/LuaScript.h"

#include <algorithm>
#include <cstring>
#include <list>
#include <map>
#include <string>
#include <vector>
#include <windows.h>

constexpr float robeTopLayerThreshold = 320.0f;

// GLOBAL: gl_25256
static int g_headAnchorOffsetX;

// GLOBAL: gl_25257
static int g_headAnchorOffsetY;

struct CharacterRenderDrawItem {
  int flags;
  RenderCommand* command;
};

// OFFSET: 0x0080D2A0
// FUNCTION: fn_10099
CCharacterRender::CCharacterRender(int width, int renderHeight)
    : position{0.0f, 0.0f}, headJob(0), lowerHeadgear(0), upperHeadgear(0), middleHeadgear(0), lowerHeadgearLocation(0),
      upperHeadgearLocation(0), middleHeadgearLocation(0), madogearType(0), riding(0), bodyCostume(0), viewportOffsetX(0), viewportOffsetY(80.0f), bodyBlend(-1),
      bodyCellX(-1), bodyCellY(-1), viewportWidth(width), viewportHeight(renderHeight), cameraDistance(400.0f), cameraPitch(-45.0f),
      cameraYaw(0.0f), unknown_007C(0.0f), unknown_0080(0.0f), unknown_0084(0.0f), cameraUp{0.0f, 1.0f, 0.0f},
      screenX(0.0f), screenY(0.0f), robe(0), isHelmRobe(0) {
  this->position.x = 0.0f;
  this->position.y = 0.0f;
  this->position.z = 0.0f;
  this->actionIndex = 0;
  this->frameIndex = 0;
  this->drawShadow = 1;
}

// OFFSET: 0x0080D6D0
// FUNCTION: fn_49267
// OFFSET: 0x0080D730
// FUNCTION: fn_10101
CCharacterRender::~CCharacterRender() = default;

// OFFSET: 0x0080D7B0
// FUNCTION: fn_10102
bool CCharacterRender::ProjectCell(
  int unused, int layer, float scale, const SpriteFrameCell& cell, float x, float y, const float* position, float shift, float& bottomDepth,
  float& topDepth, const SpriteRleImage& image, SpriteQuad& quad, SpriteCellBounds& bounds, SpriteColor& color, int offsetX, int offsetY, bool flags
) const {
  const float depthBias = scale / g_heightScale * g_cameraScaleX;
  const double scaleY = scale * cell.scaleY;
  const float top = (cell.y + offsetY) * scaleY + y;
  const float bottom = ((static_cast<short>(image.doubleHeight) + 1) * image.height + cell.y + offsetY) * scaleY + y + 1.0;
  const double scaleX = scale * cell.scaleX;
  float left;
  float right;

  if (cell.mirrored & 1) {
    left = ((static_cast<short>(image.doubleWidth) + 1) * image.width + cell.x + offsetX) * scaleX + x;
    right = (offsetX + cell.x) * scaleX + x + 1.0;
    if (top >= g_renderer->viewport.height || bottom <= 0.0f || right >= g_renderer->viewport.width || left <= 0.0f) {
      return false;
    }
  } else {
    left = (cell.x + offsetX) * scaleX + x;
    right = ((static_cast<short>(image.doubleWidth) + 1) * image.width + cell.x + offsetX) * scaleX + x + 1.0;
    if (top >= g_renderer->viewport.height || bottom <= 0.0f || left >= g_renderer->viewport.width || right <= 0.0f) {
      return false;
    }
  }

  bottomDepth = 1.0f / ((bottom - y) * g_tangent + position[2]) + (layer + 3) * g_cameraScaleY + depthBias;
  topDepth = 1.0f / ((top - y) * g_tangent + position[2]) + (layer + 3) * g_cameraScaleY + depthBias;
  quad.top = top;
  quad.left = left + shift;
  quad.bottom = bottom;
  quad.right = right + shift;
  quad.bottomRhw = bottomDepth;
  quad.topRhw = topDepth;
  quad.angle = static_cast<float>(cell.rotation);
  bounds.left = static_cast<int>(left);
  bounds.top = static_cast<int>(top);
  bounds.right = static_cast<int>(right);
  bounds.bottom = static_cast<int>(bottom);
  color.alpha = static_cast<std::uint8_t>(static_cast<std::uint8_t>(cell.color >> 24) * 255.0f / 255.0f);
  color.red = static_cast<std::uint8_t>(GetRValue(cell.color) * 255.0f / 255.0f);
  color.green = static_cast<std::uint8_t>(GetGValue(cell.color) * 255.0f / 255.0f);
  color.blue = static_cast<std::uint8_t>(GetBValue(cell.color) * 255.0f / 255.0f);
  quad.colorChannels = color;

  return true;
}

// OFFSET: 0x0080DAA0
// FUNCTION: fn_10103
void CCharacterRender::OffsetLayerDepth(int layer, SpriteQuad& quad, float bottomDepth, float topDepth) const {
  switch (layer) {
  case SPRITE_LAYER_HEAD_LOW:
    if (g_cameraDistance < robeTopLayerThreshold) {
      quad.bottomRhw = bottomDepth + 0.000027f;
      quad.topRhw = topDepth + 0.000027f;
    } else {
      quad.bottomRhw = bottomDepth;
      quad.topRhw = topDepth;
    }
    break;
  case SPRITE_LAYER_HEAD_TOP:
    if (g_cameraDistance < robeTopLayerThreshold) {
      quad.bottomRhw = bottomDepth + 0.00004f;
      quad.topRhw = 0.0001f + topDepth;
    } else {
      quad.bottomRhw = bottomDepth;
      quad.topRhw = 0.000045f + topDepth;
    }
    break;
  case SPRITE_LAYER_HEAD_MID: {
    float& bottom = quad.bottomRhw;
    float& top = quad.topRhw;
    if (g_cameraDistance < robeTopLayerThreshold) {
      topDepth += 0.00003f;
      bottomDepth += 0.00003f;
    }
    bottom = bottomDepth;
    top = topDepth;
    break;
  }
  }
}

// OFFSET: 0x0080DF70
// FUNCTION: fn_10105
void CCharacterRender::RenderRobeCommands(
  std::list<CharacterRenderDrawItem>& commands, bool drawOnTop, const void*, int& layer, const float* position, float x, float y, float scale,
  float shift, float
) {
  if (this->robe <= 0 || this->isHelmRobe == 1 || (this->actionIndex >= 64 && this->actionIndex <= 71)
      || (this->bodyBlend == -1 && this->bodyCellX == -1 && this->bodyCellY == -1)) {
    return;
  }

  if (this->DrawOnTop() == drawOnTop) {
    std::string sprName = g_session.GetRobeSprName(
      this->job, this->headJob, this->appearance[0], this->robe, this->riding, this->bodyCostume
    );
    std::string actName = g_session.GetRobeActName(
      this->job, this->headJob, this->appearance[0], this->robe, this->riding, this->bodyCostume
    );
    if (!ResourceMgr::Instance().Exists(sprName) || !ResourceMgr::Instance().Exists(actName)) {
      return;
    }

    CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(sprName));
    CActRes* act = static_cast<CActRes*>(ResourceMgr::Instance().Load(actName));
    const ActionFrame& actionFrame = act->Frame(this->actionIndex, this->frameIndex);
    for (int index = 0; index < actionFrame.cellCount; ++index) {
      const SpriteFrameCell& cell = act->Frame(this->actionIndex, this->frameIndex).Cell(index);
      if (cell.image == -1) {
        continue;
      }

      reinterpret_cast<unsigned char*>(&const_cast<SpriteFrameCell&>(cell).color)[3] =
        static_cast<unsigned char>(g_session.GetRobeAlpha(this->robe));
      const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];

      SpriteQuad quad;
      SpriteCellBounds bounds;
      SpriteColor color;
      float bottomDepth;
      float topDepth;
      this->ProjectCell(
        layer, layer, scale, cell, x, y, position, shift, bottomDepth, topDepth, *image, quad, bounds, color, 0, 0,
        !drawOnTop
      );

      const float top = topDepth;
      const float bottom = bottomDepth;
      if (!drawOnTop && g_modeMgr.GetGameMode()->camera->camera.pitch >= -40.0f) {
        quad.bottomRhw = bottom - 0.0000065f;
        quad.topRhw = top - 0.0000065f;
      }
      if (this->actionIndex >= 58 && this->actionIndex <= 61) {
        quad.bottomRhw = quad.bottomRhw + 0.0000065f;
        quad.topRhw = quad.topRhw + 0.0000065f;
      }
      if (drawOnTop && g_session.IsTopLayerRobe(this->robe)) {
        if (g_cameraDistance < 320.0f) {
          quad.bottomRhw = bottom + 0.000251f;
          quad.topRhw = top + 0.000251f;
        } else {
          quad.bottomRhw = bottom + 0.00011f;
          quad.topRhw = top + 0.00011f;
        }
      }

      quad.image = image;
      CharacterRenderDrawItem item;
      item.command = this->BuildSpriteQuad(quad, sprite->palette, 1, 0.0f, 0.0f);
      item.flags = 1;
      commands.push_back(item);
    }
  }

  ++layer;
}

// OFFSET: 0x0080E4D0
// FUNCTION: fn_10107
void CCharacterRender::OffsetAccessoryLayerDepth(int layer, SpriteQuad& quad, float bottomDepth, float topDepth) const {
  switch (layer) {
  case SPRITE_LAYER_HEAD:
    switch (this->upperHeadgear) {
    case ACCESSORY_RABBIT_HEAD_DRESS:
      if (g_cameraDistance < 32.0f) {
        quad.bottomRhw = bottomDepth - 0.000008f;
        quad.topRhw = topDepth - 0.000008f;
      } else {
        quad.bottomRhw = bottomDepth - 0.0000005f;
        quad.topRhw = topDepth - 0.0000005f;
      }
      break;
    default:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = bottomDepth + 0.000025f;
        quad.topRhw = topDepth + 0.000025f;
      } else {
        quad.bottomRhw = bottomDepth;
        quad.topRhw = topDepth;
      }
      break;
    }
    break;
  case SPRITE_LAYER_HEAD_TOP:
    if (g_cameraDistance < robeTopLayerThreshold) {
      quad.bottomRhw = bottomDepth + 0.00004f;
      quad.topRhw = 0.0001f + topDepth;
    } else {
      quad.bottomRhw = bottomDepth;
      quad.topRhw = 0.000045f + topDepth;
    }
    break;
  case SPRITE_LAYER_HEAD_MID:
    if (this->upperHeadgear == ACCESSORY_BELIEVERS_CAP) {
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = 0.00035f;
        quad.bottomRhw += bottomDepth;
        quad.topRhw = 0.0006f + topDepth;
      } else {
        quad.bottomRhw = 0.00001f;
        quad.bottomRhw += bottomDepth;
        quad.topRhw = 0.00015f + topDepth;
      }
      break;
    }

    switch (this->middleHeadgear) {
    case ACCESSORY_LOVE_CHEEK:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = 0.00025f + bottomDepth;
        quad.topRhw = 0.0001f + topDepth;
      } else {
        quad.bottomRhw = 0.00005f + bottomDepth;
        quad.topRhw = 0.00005f + topDepth;
      }
      break;
    case ACCESSORY_CHARLESTON_ANTENNA:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = bottomDepth + 0.00009f;
        quad.topRhw = topDepth - 0.00005f;
      } else {
        quad.bottomRhw = bottomDepth;
        quad.topRhw = topDepth;
      }
      break;
    case ACCESSORY_LITTLE_AQUARIUM:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = bottomDepth + 0.000027f + 0.0004f;
        quad.topRhw = topDepth + 0.000027f + 0.0007f;
      } else {
        quad.bottomRhw = bottomDepth + 0.00007f;
        quad.topRhw = topDepth + 0.00017f;
      }
      break;
    case ACCESSORY_C_BLACK_CAT:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = bottomDepth + 0.0002f;
        quad.topRhw = topDepth + 0.0002f;
      } else {
        quad.bottomRhw = bottomDepth + 0.00004f;
        quad.topRhw = topDepth + 0.00006f;
      }
      break;
    default:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = bottomDepth + 0.00003f;
        quad.topRhw = topDepth + 0.00003f;
      } else {
        quad.bottomRhw = bottomDepth;
        quad.topRhw = topDepth;
      }
      break;
    }
    break;
  case SPRITE_LAYER_HEAD_LOW:
    switch (this->lowerHeadgear) {
    case ACCESSORY_JACK_CASTLE_BAT:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = 0.0008f + bottomDepth;
        quad.topRhw = 0.0008f + topDepth;
      } else {
        quad.bottomRhw = 0.00019f + bottomDepth;
        quad.topRhw = 0.00019f + topDepth;
      }
      break;
    case ACCESSORY_WORG_IN_MOUTH:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = 0.0008f + bottomDepth;
        quad.topRhw = 0.0008f + topDepth;
      } else {
        quad.bottomRhw = 0.00013f + bottomDepth;
        quad.topRhw = 0.00013f + topDepth;
      }
      break;
    case ACCESSORY_FLYING_GALAPAGO:
    case ACCESSORY_WHISTLE:
    case ACCESSORY_C_PORING_SOAP_PIPE:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = 0.0008f + bottomDepth;
        quad.topRhw = 0.0008f + topDepth;
      } else {
        quad.bottomRhw = 0.00019f + bottomDepth;
        quad.topRhw = 0.00019f + topDepth;
      }
      break;
    case ACCESSORY_SURVIVE_ORB:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = bottomDepth + 0.0008f;
        quad.topRhw = topDepth + 0.0008f;
      } else {
        quad.bottomRhw = bottomDepth + 0.00019f;
        quad.topRhw = topDepth + 0.00019f;
      }
      break;
    default:
      if (g_cameraDistance < robeTopLayerThreshold) {
        quad.bottomRhw = bottomDepth + 0.000027f;
        quad.topRhw = topDepth + 0.000027f;
      } else {
        quad.bottomRhw = bottomDepth;
        quad.topRhw = topDepth;
      }
      break;
    }
    break;
  default:
    quad.bottomRhw = bottomDepth;
    quad.topRhw = topDepth;
    break;
  }

  bool enabled = false;
  double nearOffset = 0.0;
  double farOffset = 0.0;
  g_session.m_hotkeyScript->Call("OffsetItemPos_GetUppingBottomItem", "d>bll", this->lowerHeadgear, &enabled, &nearOffset, &farOffset);

  if (layer == SPRITE_LAYER_HEAD_LOW && enabled == true) {
    if (0.0 == nearOffset) {
      nearOffset = 0.00025;
    }
    if (0.0 == farOffset) {
      farOffset = 0.0001;
    }

    if (g_cameraDistance < robeTopLayerThreshold) {
      quad.bottomRhw = static_cast<float>(bottomDepth + nearOffset);
      quad.topRhw = static_cast<float>(topDepth + nearOffset);
    } else {
      quad.bottomRhw = static_cast<float>(bottomDepth + farOffset);
      quad.topRhw = static_cast<float>(topDepth + farOffset);
    }
  }
}

// OFFSET: 0x008105A0
// FUNCTION: fn_10108
std::list<CharacterRenderDrawItem> CCharacterRender::BuildDrawList(unsigned char trackBounds, char* boundsUpdated) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const float* view = mode->camera->frame.view.values;
  const vector3d& worldPosition = this->position;
  vector3d position;
  position.x = worldPosition.x * view[0] + worldPosition.y * view[3] + worldPosition.z * view[6] + view[9];
  position.y = worldPosition.x * view[1] + worldPosition.y * view[4] + worldPosition.z * view[7] + view[10];
  position.z = worldPosition.x * view[2] + worldPosition.y * view[5] + worldPosition.z * view[8] + view[11];
  float depthBias = 0.0f;

  this->screenX = 0.0f;
  this->screenY = 0.0f;
  float rhw = 0.0f;
  g_renderer->ProjectViewport(&this->position.x, view, &this->screenX, &this->screenY, &rhw);
  float distanceScale = g_renderer->ScaleDistance(rhw);
  distanceScale = g_session.GetSkillFactor(this->job) * distanceScale;

  int swapCount = 0;
  bool headSeen = false;
  *boundsUpdated = 0;
  this->renderBounds.Set(static_cast<float>(g_renderer->viewport.width), static_cast<float>(g_renderer->viewport.height), 0.0f, 0.0f, rhw);

  std::list<CharacterRenderDrawItem> commands;
  if (this->drawShadow == 1) {
    if (RenderPrimitive* shadow = this->DrawShadow(view, 1.0f)) {
      CharacterRenderDrawItem item;
      item.flags = RSF_ALPHA | RSF_DEPTH_SORTED;
      item.command = shadow;
      commands.push_back(item);
    }
  }

  int layer = 0;
  CImfRes* imf = static_cast<CImfRes*>(
    ResourceMgr::Instance().Load(g_session.GetBodyImfName(this->job, this->appearance[0], this->appearance[1], this->bodyCostume).c_str())
  );
  this->RenderRobeCommands(commands, false, view, layer, &position.x, this->screenX, this->screenY, distanceScale, 0.0f, rhw);

  std::map<int, SpriteLayerQuad> quads;
  this->layerViews[2] = this->lowerHeadgear;
  this->layerViews[3] = this->upperHeadgear;
  this->layerViews[4] = this->middleHeadgear;
  this->layerViews[8] = this->robe;

  std::vector<CActRes*> actions(9, nullptr);
  std::vector<CSprRes*> sprites(9, nullptr);
  actions[0] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetBodyActionResourceName(
    this->riding == 1 ? g_session.GetRidingJob(this->job) : this->job, this->appearance[0], this->bodyCostume, 0
  )));
  sprites[0] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetBodySprName(
    this->riding == 1 ? g_session.GetRidingJob(this->job) : this->job, this->appearance[0], this->bodyCostume, 0
  )));
  actions[1] = static_cast<CActRes*>(
    ResourceMgr::Instance().Load(g_session.GetHeadActName(this->job, this->appearance[0], &this->appearance[1]))
  );
  sprites[1] = static_cast<CSprRes*>(
    ResourceMgr::Instance().Load(g_session.GetHeadSprName(this->job, this->appearance[0], &this->appearance[1]))
  );
  actions[2] = static_cast<CActRes*>(ResourceMgr::Instance().Load(
    g_session.GetAccessoryActName(this->job, this->appearance[0], this->appearance[1], this->layerViews[2])
  ));
  sprites[2] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(
    g_session.GetAccessorySprName(this->job, this->appearance[0], this->appearance[1], this->layerViews[2])
  ));
  actions[3] = static_cast<CActRes*>(ResourceMgr::Instance().Load(
    g_session.GetAccessoryActName(this->job, this->appearance[0], this->appearance[1], this->layerViews[3])
  ));
  sprites[3] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(
    g_session.GetAccessorySprName(this->job, this->appearance[0], this->appearance[1], this->layerViews[3])
  ));
  actions[4] = static_cast<CActRes*>(ResourceMgr::Instance().Load(
    g_session.GetAccessoryActName(this->job, this->appearance[0], this->appearance[1], this->layerViews[4])
  ));
  sprites[4] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(
    g_session.GetAccessorySprName(this->job, this->appearance[0], this->appearance[1], this->layerViews[4])
  ));
  if (this->isHelmRobe == 1) {
    actions[8] = static_cast<CActRes*>(ResourceMgr::Instance().Load(
      g_session.GetAccessoryActName(this->job, this->appearance[0], this->appearance[1], this->layerViews[8])
    ));
    sprites[8] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(
      g_session.GetAccessorySprName(this->job, this->appearance[0], this->appearance[1], this->layerViews[8])
    ));
  }

  bool hidesHead = false;
  for (int slot = 2; slot <= 3; ++slot) {
    if (g_session.IsSpecialMonsterJob(this->layerViews[slot]) == true) {
      hidesHead = true;
      break;
    }
  }

  for (int index = 8, spriteLayer = layer; index >= 0; --index) {
    const int actionDir = this->actionIndex - this->actionIndex % 8;
    int type = GetSpriteLayerOrder(imf, index, actionDir, this->actionIndex, this->frameIndex);
    const int order = type;
    if (!headSeen) {
      headSeen = order == SPRITE_LAYER_HEAD;
    }
    if (headSeen == true && type == SPRITE_LAYER_BODY) {
      type = SPRITE_LAYER_HEAD_LOW;
      ++swapCount;
    }
    if (swapCount == 1 && order == SPRITE_LAYER_HEAD_LOW) {
      type = SPRITE_LAYER_BODY;
      swapCount = 2;
    }
    if (type == SPRITE_LAYER_HEAD_LOW) {
      type = SPRITE_LAYER_HEAD_MID;
    } else if (type == SPRITE_LAYER_HEAD_MID) {
      type = SPRITE_LAYER_HEAD_LOW;
    }

    if ((*(actions.begin() + type)) == nullptr || (*(sprites.begin() + type)) == nullptr || type == SPRITE_LAYER_WEAPON || type == SPRITE_LAYER_WEAPON_EFFECT || type == SPRITE_LAYER_SHIELD) {
      continue;
    }

    int cellIndex;
    if (g_session.IsSpecialMonsterJob(this->layerViews[type])) {
      cellIndex = GetSlotLayer(SPRITE_LAYER_HEAD);
    } else {
      cellIndex = GetSlotLayer(type);
    }
    const int frameIndex = this->frameIndex;
    if (frameIndex >= static_cast<int>((*(actions.begin() + type))->FrameCount(this->actionIndex))) {
      continue;
    }

    const ActionFrame* frame = &(*(actions.begin() + type))->Frame(this->actionIndex, frameIndex);
    switch (type) {
      case SPRITE_LAYER_HEAD_LOW:
      case SPRITE_LAYER_HEAD_TOP:
      case SPRITE_LAYER_HEAD_MID:
      case SPRITE_LAYER_ROBE: {
        const int headCount = actions[SPRITE_LAYER_HEAD]->FrameCount(this->actionIndex);
        const int layerCount = (*(actions.begin() + type))->FrameCount(this->actionIndex);
        if (headCount > 0 && layerCount > 0 && headCount < layerCount && layerCount % headCount == 0) {
          frame = &(*(actions.begin() + type))->Frame(this->actionIndex, this->frameIndex * (layerCount / headCount));
        }
        break;
      }
    }

    const SpriteFrameCell* cell = &frame->Cell(cellIndex);
    if (cell->image == -1) {
      continue;
    }

    int offsetX = 0;
    int offsetY = 0;
    const SpriteRleImage* image = (*(sprites.begin() + type))->images[cell->imageType][cell->image];
    if (g_session.IsDoramJob(this->job) == true) {
      int doramX = 0;
      int doramY = 0;
      int direction = this->actionIndex % 8;
      direction = direction < 0 ? 7 : direction;
      direction = direction > 7 ? 0 : direction;
      g_session.m_hotkeyScript->Call("OffsetItemPos_GetOffsetForDoram", "ddd>dd", this->layerViews[type], direction, this->appearance[0], &doramX, &doramY);
      offsetX = doramX;
      offsetY = doramY;
    }

    switch (type) {
      case SPRITE_LAYER_HEAD: {
        CActRes* bodyAction = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetBodyActionResourceName(
          this->riding == 1 ? g_session.GetRidingJob(this->job) : this->job, this->appearance[0], this->bodyCostume, 0
        )));
        const ActionFrame& bodyFrame = bodyAction->Frame(this->actionIndex, this->frameIndex);
        if (frame->anchorCount > 0 && bodyFrame.anchorCount > 0) {
          const ActionAnchor& anchor = frame->anchors[0];
          const ActionAnchor& bodyAnchor = bodyFrame.anchors[0];
          if (anchor.attachmentId == bodyAnchor.attachmentId) {
            offsetX += bodyAnchor.x - anchor.x;
            offsetY += bodyAnchor.y - anchor.y;
            g_headAnchorOffsetX = offsetX;
            g_headAnchorOffsetY = offsetY;
          }
        }
        if (hidesHead == true) {
          continue;
        }
        break;
      }
      case SPRITE_LAYER_HEAD_LOW:
      case SPRITE_LAYER_HEAD_TOP:
      case SPRITE_LAYER_HEAD_MID:
      case SPRITE_LAYER_ROBE: {
        const ActionFrame* layerFrame = frame;
        int syncedIndex = 0;
        const ActionFrame* synced = g_session.GetSyncedFrame(actions[1], (*(actions.begin() + type)), this->actionIndex, this->frameIndex, 0, &syncedIndex);
        if (synced && syncedIndex != this->frameIndex) {
          layerFrame = synced;
          cell = &synced->Cell(cellIndex);
          if (cell->image != -1) {
            image = (*(sprites.begin() + type))->images[cell->imageType][cell->image];
          }
        }

        const ActionFrame& bodyFrame = actions[1]->Frame(this->actionIndex, this->frameIndex);
        if (layerFrame->anchorCount > 0 && bodyFrame.anchorCount > 0) {
          const ActionAnchor& anchor = layerFrame->anchors[0];
          const ActionAnchor& bodyAnchor = bodyFrame.anchors[0];
          if (anchor.attachmentId == bodyAnchor.attachmentId) {
            offsetX += bodyAnchor.x - anchor.x;
            offsetY += bodyAnchor.y - anchor.y;
          }
        }

        offsetX += g_headAnchorOffsetX;
        if (IsIgnoredRidingState(
              this->layerViews[type], this->job, this->actionIndex - this->actionIndex % 8, reinterpret_cast<const bool&>(this->riding)
            ) == true) {
          offsetY += SpriteRidingOffset(&bodyFrame, this->actionIndex, this->frameIndex, this->job, this->appearance[0], this->bodyCostume);
        } else {
          offsetY += g_headAnchorOffsetY;
        }

        const float projectionDepthNumerator = g_projectionDepthNumerator;
        if (projectionDepthNumerator != cell->scaleX) {
          offsetX = static_cast<int>(static_cast<float>(offsetX) / cell->scaleX);
        }
        if (projectionDepthNumerator != cell->scaleY) {
          offsetY = static_cast<int>(static_cast<float>(offsetY) / cell->scaleY);
        }
        break;
      }
    }

    SpriteQuad quad;
    SpriteCellBounds rect;
    {
      float bottomDepth = 0.0f;
      float topDepth = 0.0f;
      std::memset(&quad, 0, sizeof(quad));
      SpriteColor color{};
      if (!this->ProjectCell(
            index, spriteLayer, distanceScale, *cell, this->screenX, this->screenY, &position.x, 0.0f, bottomDepth, topDepth, *image,
            quad, rect, color, offsetX, offsetY, 0
          )) {
        continue;
      }

      *boundsUpdated = 1;
      layer = ++spriteLayer;
      switch (type) {
        case SPRITE_LAYER_HEAD_LOW:
        case SPRITE_LAYER_HEAD_TOP:
        case SPRITE_LAYER_HEAD_MID:
        case SPRITE_LAYER_ROBE:
          this->OffsetLayerDepth(type, quad, bottomDepth, topDepth);
          break;
        default:
          this->OffsetAccessoryLayerDepth(type, quad, bottomDepth, topDepth);
          break;
      }
    }

    quad.image = image;
    if (trackBounds == 1 && (type == SPRITE_LAYER_BODY || type == SPRITE_LAYER_HEAD)) {
      this->renderBounds.Include(&quad.top);
    }

    CSprRes* typeSprite = (*(sprites.begin() + type));
    const std::uint32_t* palette = typeSprite->palette;
    switch (type) {
      case SPRITE_LAYER_BODY:
        if (this->appearance[2] > 0) {
          const std::string name = g_session.GetBodyPalName(this->job, this->appearance[0], this->appearance[2], this->bodyCostume, 0, 0);
          CPaletteRes* res = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(name.c_str()));
          palette = res->palette;
        } else {
          palette = sprites[0]->palette;
        }
        break;
      case SPRITE_LAYER_HEAD:
        if (this->appearance[3] > 0) {
          const std::string name = g_session.GetHeadPalName(this->appearance[1], this->job, this->appearance[0], this->appearance[3]);
          CPaletteRes* res = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(name.c_str()));
          palette = res->palette;
        } else {
          palette = sprites[1]->palette;
        }
        break;
    }

    int blend;
    switch (type) {
      case SPRITE_LAYER_HEAD_LOW:
      case SPRITE_LAYER_HEAD_TOP:
      case SPRITE_LAYER_ROBE:
        blend = 1;
        break;
      case SPRITE_LAYER_HEAD_MID:
        blend = this->middleHeadgear != ACCESSORY_BATTLEONLINE;
        break;
      default:
        blend = RSF_ALPHA | RSF_DEPTH_SORTED;
        break;
    }

    switch (type) {
      case SPRITE_LAYER_HEAD_LOW:
      case SPRITE_LAYER_HEAD_TOP:
      case SPRITE_LAYER_HEAD_MID:
      case SPRITE_LAYER_ROBE: {
        const int direction = this->actionIndex % 8;
        if (this->layerViews[type] > 0) {
          int priority = -1;
          g_session.m_hotkeyScript->Call("GetLayerPriority", "ddd>d", direction, type, this->layerViews[type], &priority);
          if (priority != -1) {
            SpriteLayerQuad entry;
            entry.quad = quad;
            entry.palette = palette;
            entry.blend = blend;
            quads.insert(std::make_pair(priority, entry));
          }
        }
        break;
      }
      default: {
        RenderPrimitive* command = this->BuildSpriteQuad(quad, palette, blend, 0.0f, 0.0f);
        CharacterRenderDrawItem item;
        item.flags = blend;
        item.command = command;
        commands.push_back(item);
        break;
      }
    }

    if (type == SPRITE_LAYER_BODY) {
      this->bodyBlend = blend;
      this->bodyCellX = cell->x;
      this->bodyCellY = cell->y;
      this->RenderRobeCommands(commands, true, view, layer, &position.x, this->screenX, this->screenY, distanceScale, 0.0f, rhw);
      spriteLayer = layer;
    }
  }

  float maxBottom = depthBias;
  float maxTop = depthBias;
  for (std::map<int, SpriteLayerQuad>::iterator it = quads.begin(); it != quads.end(); ++it) {
    if (quads.begin() == it) {
      maxBottom = it->second.quad.bottomRhw;
      maxTop = it->second.quad.topRhw;
    } else {
      maxBottom = it->second.quad.bottomRhw > maxBottom ? it->second.quad.bottomRhw : maxBottom;
      maxTop = it->second.quad.topRhw > maxTop ? it->second.quad.topRhw : maxTop;
    }
  }

  for (std::map<int, SpriteLayerQuad>::iterator it = quads.begin(); it != quads.end(); ++it) {
    SpriteLayerQuad& entry = it->second;
    entry.quad.bottomRhw = depthBias + maxBottom;
    entry.quad.topRhw = depthBias + maxTop;
    RenderPrimitive* command = this->BuildSpriteQuad(entry.quad, entry.palette, entry.blend, 0.0f, 0.0f);
    commands.push_back({entry.blend, command});
    depthBias += 0.000001f;
  }

  return commands;
}
