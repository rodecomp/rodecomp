#include "Render/DX7/QueuedDrawingDX7.h"

#include <algorithm>
#include <cstdint>

// OFFSET: 0x0055BE40
// FUNCTION: fn_02093
void CRendererDX7::DrawAuxiliaryQueue() {
  if (this->auxiliaryQueue.empty()) {
    return;
  }

  std::sort(this->auxiliaryQueue.begin(), this->auxiliaryQueue.end(), [](const LightmappedCommand* left, const LightmappedCommand* right) {
    if (left->texture == right->lightmap) {
      return reinterpret_cast<std::uintptr_t>(left->lightmap) < reinterpret_cast<std::uintptr_t>(right->lightmap);
    }

    return reinterpret_cast<std::uintptr_t>(left->texture) < reinterpret_cast<std::uintptr_t>(right->texture);
  });
  this->device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  this->device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
  this->device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
  this->device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
  this->device->SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  this->device->SetTextureStageState(1, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);

  for (auto it = this->auxiliaryQueue.begin(); it != this->auxiliaryQueue.end(); ++it) {
    LightmappedCommand* command = *it;

    if (command->vertexCount > 0) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      this->BindLightmap(static_cast<CTextureDX7*>(command->lightmap));
      command->DrawAuxiliary(reinterpret_cast<int>(this->device));
    }
  }

  this->device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  this->device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
  this->device->SetTextureStageState(1, D3DTSS_ADDRESS, D3DTADDRESS_BORDER);
  this->device->SetTexture(1, nullptr);
}
