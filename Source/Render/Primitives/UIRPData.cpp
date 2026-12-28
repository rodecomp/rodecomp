#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Render/Primitives/UIRPData.h"

#include <algorithm>
#include <bit>

// OFFSET: 0x00812780
// FUNCTION: fn_10117
UIRPData::UIRPData() : m_texture(nullptr) {
}

// OFFSET: 0x00812800
// FUNCTION: fn_10118
UIRPData::~UIRPData() {
  if (this->m_texture) {
    delete this->m_texture;
    this->m_texture = nullptr;
  }
  this->m_primitives.clear();
}

// OFFSET: 0x008129D0
// FUNCTION: fn_10120
void UIRPData::Draw(int x, int y, CTexture* texture, std::uint32_t color, int width, int height, bool stretched) {
  constexpr float uiDepth = 0.000001f;
  constexpr float uiReciprocalW = 0.999999f;
  if (stretched == true && texture) {
    RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
    primitive->texture = texture;
    const int right = x + width;
    const int bottom = y + height;
    primitive->quad[0].x = static_cast<float>(x);
    primitive->quad[0].y = static_cast<float>(y);
    primitive->quad[0].u = g_textureOffsetX / static_cast<float>(texture->TextureWidth());
    primitive->quad[0].v = g_textureOffsetY / static_cast<float>(texture->TextureHeight());
    primitive->quad[1].x = static_cast<float>(right);
    primitive->quad[1].y = static_cast<float>(y);
    primitive->quad[1].u = (static_cast<float>(texture->Width()) + g_textureOffsetX) / static_cast<float>(texture->TextureWidth());
    primitive->quad[1].v = g_textureOffsetY / static_cast<float>(texture->TextureHeight());
    primitive->quad[2].x = static_cast<float>(x);
    primitive->quad[2].y = static_cast<float>(bottom);
    primitive->quad[2].u = g_textureOffsetX / static_cast<float>(texture->TextureWidth());
    primitive->quad[2].v = (static_cast<float>(texture->Height()) + g_textureOffsetX) / static_cast<float>(texture->TextureHeight());
    primitive->quad[3].x = static_cast<float>(right);
    primitive->quad[3].y = static_cast<float>(bottom);
    primitive->quad[3].u = (static_cast<float>(texture->Width()) + g_textureOffsetX) / static_cast<float>(texture->TextureWidth());
    primitive->quad[3].v = (static_cast<float>(texture->Height()) + g_textureOffsetX) / static_cast<float>(texture->TextureHeight());
    for (int corner = 0; corner < 4; ++corner) {
      primitive->quad[corner].z = uiDepth;
      primitive->quad[corner].rhw = uiReciprocalW;
      primitive->quad[corner].diffuse = color;
    }
    this->m_primitives.push_back(primitive);
  } else if (texture) {
    RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
    primitive->texture = texture;
    RenderVertex* quad = primitive->quad;
    const int imageWidth = texture->Width();
    const int imageHeight = texture->Height();
    int drawWidth;
    if (!width) {
      drawWidth = texture->Width();
    } else {
      drawWidth = width;
    }

    int drawHeight;
    if (!height) {
      drawHeight = texture->Height();
    } else {
      drawHeight = height;
    }

    const int textureWidth = static_cast<int>(texture->TextureWidth());
    const int textureHeight = static_cast<int>(texture->TextureHeight());
    quad[0].y = static_cast<float>(y);
    quad[0].x = static_cast<float>(x);
    quad[0].u = g_textureOffsetX / textureWidth;
    quad[0].v = g_textureOffsetY / textureHeight;
    quad[1].y = static_cast<float>(y);
    const int right = x + drawWidth;
    quad[1].x = static_cast<float>(right);
    quad[1].u = (drawWidth > imageWidth ? static_cast<float>(imageWidth) + g_textureOffsetX : static_cast<float>(drawWidth) + g_textureOffsetX) / textureWidth;
    quad[1].v = g_textureOffsetY / textureHeight;
    quad[2].x = static_cast<float>(x);
    const float bottom = static_cast<float>(y + drawHeight);
    quad[2].y = bottom;
    quad[2].u = g_textureOffsetX / textureWidth;
    quad[2].v =
      (drawHeight > imageHeight ? static_cast<float>(imageHeight) + g_textureOffsetY : static_cast<float>(drawHeight) + g_textureOffsetX) / textureHeight;
    quad[3].x = static_cast<float>(right);
    quad[3].y = bottom;
    quad[3].u = (drawWidth > imageWidth ? static_cast<float>(imageWidth) + g_textureOffsetX : static_cast<float>(drawWidth) + g_textureOffsetX) / textureWidth;
    quad[3].v =
      (drawHeight > imageHeight ? static_cast<float>(imageHeight) + g_textureOffsetY : static_cast<float>(drawHeight) + g_textureOffsetX) / textureHeight;
    for (int corner = 0; corner < 4; ++corner) {
      quad[corner].z = uiDepth;
      quad[corner].rhw = uiReciprocalW;
      quad[corner].diffuse = color;
    }
    this->m_primitives.push_back(primitive);
  }
}

// OFFSET: 0x0080DBA0
// FUNCTION: fn_10104
void CCharacterRender::RenderRobe(
  std::list<RenderCommand*>& primitives, bool drawOnTop, const void*, int& layer, const float* position, float x, float y, float scale,
  float shift, float, CActRes* baseAct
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
    int frame = this->frameIndex;
    if (baseAct) {
      int action = this->actionIndex;
      g_session.GetSyncedFrame(
        baseAct, act, action, ((action >= 0 && action < 8) || (action >= 16 && action <= 22)) ? 0 : frame, 0, &frame
      );
    }

    const ActionFrame& actionFrame = act->Frame(this->actionIndex, frame);
    for (int index = 0; index < actionFrame.cellCount; ++index) {
      const SpriteFrameCell& cell = actionFrame.Cell(index);
      if (cell.image == -1) {
        continue;
      }

      const_cast<SpriteFrameCell&>(cell).colorChannels.alpha = static_cast<std::uint8_t>(g_session.GetRobeAlpha(this->robe));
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

      if (!drawOnTop && g_modeMgr.GetGameMode()->camera->camera.pitch >= -40.0f) {
        quad.bottomRhw = bottomDepth - 0.0000065f;
        quad.topRhw = topDepth - 0.0000065f;
      }
      if (this->actionIndex >= 58 && this->actionIndex <= 61) {
        quad.bottomRhw = quad.bottomRhw + 0.0000065f;
        quad.topRhw = quad.topRhw + 0.0000065f;
      }

      quad.image = image;
      primitives.push_back(this->BuildSpriteQuad(quad, sprite->palette, this->bodyBlend, 0.0f, 0.0f));
    }
  }

  ++layer;
}
