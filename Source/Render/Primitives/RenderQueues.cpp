#include "Render/Primitives/DepthAlpha.h"
#include "Render/Primitives/RenderCommandPool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"

#include <algorithm>

// OFFSET: 0x00559CA0
// FUNCTION: fn_02073
void CRenderer::Submit(RenderCommand* primitive, int flags) {
  if (this->fog.supported) {
    primitive->ApplyDepthAlpha();
  }

  if (flags & RSF_ALPHA) {
    const auto first = [primitive]() { return primitive->vertices[0].rhw; };
    const auto average = [primitive, first]() {
      const float second = primitive->vertices[1].rhw;
      return (first() - second) * 0.5f + second;
    };
    if (flags & RSF_CUSTOM_BLEND) {
      if (flags & RSF_TOPMOST) {
        this->topmostCustomBlendQueue.push_back(primitive);
      } else if (flags & RSF_NO_DEPTH) {
        this->noDepthCustomBlendQueue.push_back({average(), primitive});
      } else {
        this->customBlendQueue.push_back(primitive);
      }
    } else if (flags & RSF_ADDITIVE) {
      if (flags & RSF_DEPTH_SORTED) {
        this->depthSortedAdditiveQueue.push_back({average(), primitive});
      } else if (flags & RSF_NO_DEPTH) {
        this->noDepthAdditiveQueue.push_back({average(), primitive});
      } else {
        this->additiveQueue.push_back({average(), primitive});
      }
    } else if (flags & RSF_ALPHA_REF_HIGH) {
      this->highAlphaRefQueue.push_back({average(), primitive});
    } else if (flags & RSF_DEPTH_SORTED) {
      this->depthSortedAlphaQueue.push_back({average(), primitive});
    } else if (flags & RSF_NO_DEPTH) {
      if (flags & RSF_TOPMOST) {
        this->topmostAlphaQueue.push_back({average(), primitive});
      } else {
        this->noDepthAlphaQueue.push_back({average(), primitive});
      }
    } else if (flags & RSF_SECONDARY) {
      this->secondaryAlphaQueue.push_back({first(), primitive});
    } else if (primitive->depthTest == 1) {
      this->alphaTestedQueue.push_back({first(), primitive});
    } else {
      this->alphaQueue.push_back({first(), primitive});
    }
  } else if (flags & RSF_PRE_OPAQUE) {
    this->preOpaqueQueue.push_back(primitive);
  } else if (flags & RSF_POST_OPAQUE) {
    this->postOpaqueQueue.push_back(primitive);
  } else if (flags & RSF_SECONDARY) {
    this->secondaryOpaqueQueue.push_back(primitive);
  } else {
    this->opaqueQueue.push_back(primitive);
  }
}

// OFFSET: 0x00559F70
// FUNCTION: fn_02074
void CRenderer::SubmitTriangle(RenderTriangle& triangle, int flags) {
  RenderCommand* command = this->AcquireCommand();
  command->vertices = triangle.vertices;
  command->vertexCount = static_cast<std::int32_t>(sizeof(triangle.vertices) / sizeof(triangle.vertices[0]));
  command->texture = triangle.texture;
  command->textureMode = TEXTURE_MODE_MODULATE_COLOR_AND_ALPHA;
  command->sourceBlend = triangle.sourceBlend;
  command->destinationBlend = triangle.destinationBlend;
  this->Submit(command, flags);
}
