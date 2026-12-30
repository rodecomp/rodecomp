#include "Render/DX7/QueuedDrawingDX7.h"

#include <algorithm>

// OFFSET: 0x0055BE40
// FUNCTION: fn_02093
void CRendererDX7::DrawMultiTextureQueue() {
  constexpr DWORD baseTextureStage = 0;
  constexpr DWORD lightmapStage = 1;
  constexpr DWORD thirdTextureStage = 2;
  if (this->multiTextureQueue.empty()) {
    return;
  }

  std::sort(this->multiTextureQueue.begin(), this->multiTextureQueue.end(), [](const LightmappedCommand* left, const LightmappedCommand* right) {
    if (left->texture == right->lightmap) {
      return left->lightmap < right->lightmap;
    }

    return left->texture < right->texture;
  });
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_COLOROP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_COLORARG2, D3DTA_CURRENT);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
  this->device->SetTextureStageState(thirdTextureStage, D3DTSS_COLOROP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(thirdTextureStage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);

  for (auto it = this->multiTextureQueue.begin(); it != this->multiTextureQueue.end(); ++it) {
    LightmappedCommand* command = *it;

    if (command->vertexCount > 0) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      this->BindLightmap(static_cast<CTextureDX7*>(command->lightmap));
      command->DrawMultiTexture(this->device);
    }
  }

  this->device->SetTextureStageState(baseTextureStage, D3DTSS_COLOROP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_COLOROP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(baseTextureStage, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
  this->device->SetTextureStageState(lightmapStage, D3DTSS_ADDRESS, D3DTADDRESS_BORDER);
  this->device->SetTexture(lightmapStage, nullptr);
}
