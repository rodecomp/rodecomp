#ifndef RAGNAROK_SOURCE_RENDER_DX7_QUEUEDDRAWINGDX7_H
#define RAGNAROK_SOURCE_RENDER_DX7_QUEUEDDRAWINGDX7_H

#include "Render/DX7/TextureDX7.h"
#include "Render/DX7/RendererDX7.h"
#include "Render/Primitives/RenderQueues.h"

#include <cstddef>
#include <cstdint>
#include <d3d.h>

// OFFSET: 0x0055F8B0
// FUNCTION: fn_45907
inline void CRendererDX7::BindTexture(CTextureDX7* texture) {
  if (this->boundTexture != texture) {
    if (!texture) {
      this->device->SetTexture(0, nullptr);
    } else {
      this->device->SetTexture(0, texture->NativeSurface());
    }
    this->boundTexture = texture;
  }
}

// OFFSET: 0x0055ED00
// FUNCTION: fn_45906
inline void CRendererDX7::BindLightmap(CTextureDX7* lightmap) {
  if (this->boundLightmap != lightmap) {
    if (!lightmap) {
      this->device->SetTexture(1, nullptr);
    } else {
      this->device->SetTexture(1, lightmap->NativeSurface());
    }
    this->boundLightmap = lightmap;
  }
}

struct RenderCommandTextureLess {
  // INLINED
  bool operator()(const RenderCommand* left, const RenderCommand* right) const {
    return reinterpret_cast<std::uintptr_t>(left->texture) < reinterpret_cast<std::uintptr_t>(right->texture);
  }
};

#endif
