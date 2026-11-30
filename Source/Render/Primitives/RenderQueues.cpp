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
        this->queue_0210.push_back(primitive);
      } else if (flags & RSF_NO_DEPTH) {
        this->queue_0234.push_back({average(), primitive});
      } else {
        this->queue_01EC.push_back(primitive);
      }
    } else if (flags & RSF_ADDITIVE) {
      if (flags & RSF_DEPTH_SORTED) {
        this->queue_01C8.push_back({average(), primitive});
      } else if (flags & RSF_NO_DEPTH) {
        this->queue_01E0.push_back({average(), primitive});
      } else {
        this->queue_01D4.push_back({average(), primitive});
      }
    } else if (flags & RSF_ALPHA_REF_HIGH) {
      this->queue_0228.push_back({average(), primitive});
    } else if (flags & RSF_DEPTH_SORTED) {
      this->queue_0180.push_back({average(), primitive});
    } else if (flags & RSF_NO_DEPTH) {
      if (flags & RSF_TOPMOST) {
        this->queue_021C.push_back({average(), primitive});
      } else {
        this->queue_0198.push_back({average(), primitive});
      }
    } else if (flags & RSF_SECONDARY) {
      this->queue_01BC.push_back({first(), primitive});
    } else if (static_cast<unsigned char>(primitive->depthFlags) == 1) {
      this->queue_018C.push_back({first(), primitive});
    } else {
      this->queue_01A4.push_back({first(), primitive});
    }
  } else if (flags & RSF_PRE_OPAQUE) {
    this->queue_0168.push_back(primitive);
  } else if (flags & RSF_POST_OPAQUE) {
    this->queue_0174.push_back(primitive);
  } else if (flags & RSF_SECONDARY) {
    this->queue_01B0.push_back(primitive);
  } else {
    this->queue_015C.push_back(primitive);
  }
}

// OFFSET: 0x00559F70
// FUNCTION: fn_02074
void CRenderer::SubmitTriangle(RenderTriangle& triangle, int flags) {
  RenderCommand* command = this->AcquireCommand();
  command->vertices = triangle.vertices;
  command->vertexCount = 3;
  command->texture = triangle.texture;
  command->textureMode = TEXTURE_MODE_MODULATE_COLOR_AND_ALPHA;
  command->sourceBlend = triangle.sourceBlend;
  command->destinationBlend = triangle.destinationBlend;
  this->Submit(command, flags);
}
