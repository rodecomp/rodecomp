#include "Render/DX7/QueuedDrawingDX7.h"

#include <algorithm>
#include <cstdint>

// OFFSET: 0x0055B0C0
// FUNCTION: fn_02088
void CRendererDX7::DrawDepthSortedQueue() {
  std::sort(this->depthSortedAlphaQueue.begin(), this->depthSortedAlphaQueue.end());

  for (auto it = this->depthSortedAlphaQueue.begin(); it != this->depthSortedAlphaQueue.end(); ++it) {
    RenderCommand* command = it->primitive;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(reinterpret_cast<int>(this->device));
  }
}

// OFFSET: 0x0055B9E0
// FUNCTION: fn_02091
void CRendererDX7::DrawOpaqueQueues() {
  this->device->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
  std::sort(this->opaqueQueue.begin(), this->opaqueQueue.end(), RenderCommandTextureLess());

  for (auto it = this->opaqueQueue.begin(); it != this->opaqueQueue.end(); ++it) {
    if (RenderCommand* command = *it) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      command->Draw(reinterpret_cast<int>(this->device));
    }
  }

  this->device->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  std::sort(this->secondaryOpaqueQueue.begin(), this->secondaryOpaqueQueue.end(), RenderCommandTextureLess());

  for (auto it = this->secondaryOpaqueQueue.begin(); it != this->secondaryOpaqueQueue.end(); ++it) {
    if (RenderCommand* command = *it) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      command->Draw(reinterpret_cast<int>(this->device));
    }
  }

  this->device->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
}

// OFFSET: 0x0055BC40
// FUNCTION: fn_02092
void CRendererDX7::DrawGroundBaseQueue() {
  std::sort(this->preOpaqueQueue.begin(), this->preOpaqueQueue.end(), RenderCommandTextureLess());

  for (auto it = this->preOpaqueQueue.begin(); it != this->preOpaqueQueue.end(); ++it) {
    RenderCommand* command = *it;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(reinterpret_cast<int>(this->device));
  }
}
