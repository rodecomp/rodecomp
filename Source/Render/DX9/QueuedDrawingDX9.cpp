#include "Render/DX9/DeviceOwnerDX9.h"
#include "Render/DX9/DeviceStateDX9.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/DX9/RendererFogDX9.h"
#include "Render/DX9/TextureDX9.h"

#include <algorithm>
#include <tuple>
#include <bit>
#include <cstdint>

namespace {

  // INLINED
void BindQueueTexture(CRendererDX9& renderer, UINT stage, CTexture* texture) {
  if (texture) {
    renderer.device->SetTexture(stage, static_cast<CTextureDX9*>(texture)->NativeTexture());
  } else {
    renderer.device->SetTexture(stage, nullptr);
  }
}

}

// OFFSET: 0x00567180
// FUNCTION: fn_02228
void CRendererDX9::DrawAuxiliaryQueue() {
  constexpr UINT baseTextureStage = 0;
  constexpr UINT lightmapStage = 1;
  auto& queue = this->auxiliaryQueue;

  if (queue.empty()) {
    return;
  }

  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  std::sort(queue.begin(), queue.end(), [](const auto& left, const auto& right) {
    return std::tie(left->texture, left->lightmap) < std::tie(right->texture, right->lightmap);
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
  this->device->SetSamplerState(baseTextureStage, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
  this->device->SetSamplerState(baseTextureStage, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
  this->device->SetSamplerState(lightmapStage, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
  this->device->SetSamplerState(lightmapStage, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
  for (LightmappedCommand*& command : queue) {
    if (command->vertexCount > 0) {
      BindQueueTexture(*this, baseTextureStage, command->texture);
      BindQueueTexture(*this, lightmapStage, command->lightmap);
      this->DrawAuxiliaryPrimitive(command);
    }
  }
}

// OFFSET: 0x00565C30
// FUNCTION: fn_46690
inline void CRendererDX9::DrawDepthSortedAlphaQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  std::sort(this->depthSortedAlphaQueue.begin(), this->depthSortedAlphaQueue.end());
  this->device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
  this->device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
  this->device->SetRenderState(D3DRS_ALPHAREF, 159);
  this->device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
  this->DrawDepthQueue(false, this->depthSortedAlphaQueue);
  this->device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
  this->device->SetRenderState(D3DRS_ALPHAREF, 159);
  this->device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_LESS);
  this->DrawDepthQueue(false, this->depthSortedAlphaQueue);
}

// OFFSET: 0x00566120
// FUNCTION: fn_46691
inline void CRendererDX9::DrawNoDepthAlphaQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
  this->device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
  this->DrawDepthQueue(false, this->noDepthAlphaQueue);
}

// OFFSET: 0x00566200
// FUNCTION: fn_46692
inline void CRendererDX9::DrawHighAlphaRefQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_ALPHAREF, 207);
  this->DrawDepthQueue(true, this->highAlphaRefQueue);
}

// OFFSET: 0x00566440
// FUNCTION: fn_46693
inline void CRendererDX9::DrawDepthSortedAdditiveQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
  this->DrawDepthQueue(true, this->depthSortedAdditiveQueue);
}

// OFFSET: 0x00566520
// FUNCTION: fn_46694
inline void CRendererDX9::DrawAdditiveQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
  this->DrawDepthQueue(true, this->additiveQueue);
}

// OFFSET: 0x00566600
// FUNCTION: fn_46695
inline void CRendererDX9::DrawNoDepthAdditiveQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
  this->DrawDepthQueue(true, this->noDepthAdditiveQueue);
}

// OFFSET: 0x005673F0
// FUNCTION: fn_46696
inline void CRendererDX9::DrawTopmostAlphaQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
  this->DrawDepthQueue(true, this->topmostAlphaQueue);
}

// OFFSET: 0x00566C00
// FUNCTION: fn_46701
inline void CRendererDX9::DrawNoDepthCustomBlendQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  for (const DepthPrimitive& entry : this->noDepthCustomBlendQueue) {
    RenderCommand* command = entry.primitive;
    const float depth = entry.depth;
    BindQueueTexture(*this, 0, command->texture);
    this->SetTextureMode(command->textureMode);
    if (depth >= 0.99f) {
      this->device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
      this->device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    } else {
      this->device->SetRenderState(D3DRS_SRCBLEND, command->sourceBlend);
      this->device->SetRenderState(D3DRS_DESTBLEND, command->destinationBlend);
    }
    this->DrawPrimitive(command);
  }
}

// INLINED
inline void CRendererDX9::DrawBlendCommand(RenderCommand* const& command) {
  BindQueueTexture(*this, 0, command->texture);
  this->SetTextureMode(command->textureMode);
  this->device->SetRenderState(D3DRS_SRCBLEND, command->sourceBlend);
  this->device->SetRenderState(D3DRS_DESTBLEND, command->destinationBlend);
  this->DrawPrimitive(command);
}

// OFFSET: 0x005662D0
// FUNCTION: fn_48899
inline void CRendererDX9::DrawCustomBlendQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
  this->device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
  this->device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
  for (RenderCommand*& command : this->customBlendQueue) {
    this->DrawBlendCommand(command);
  }
}

// OFFSET: 0x005674C0
// FUNCTION: fn_48900
inline void CRendererDX9::DrawTopmostCustomBlendQueue() {
  ScopedDeviceStateDX9 restore = this->device->CaptureState();
  this->device->SetRenderState(D3DRS_FOGENABLE, 0);
  this->device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
  for (RenderCommand*& command : this->topmostCustomBlendQueue) {
    if (command) {
      this->DrawBlendCommand(command);
    }
  }
}

// OFFSET: 0x00567610
// FUNCTION: fn_02229
void CRendererDX9::DrawQueues() {
  this->ApplyFog();
  this->device->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
  this->device->SetRenderState(D3DRS_ALPHAREF, 207);
  this->device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
  this->device->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
  this->device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
  this->DrawOpaqueQueues();
  this->DrawGroundQueues();
  this->device->SetRenderState(D3DRS_ALPHAREF, 1);
  this->device->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
  this->DrawAuxiliaryQueue();
  this->DrawTopmostCustomBlendQueue();
  this->DrawTopmostAlphaQueue();
  this->DrawDepthSortedAlphaQueue();
  this->DrawDepthSortedAdditiveQueue();
  this->device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
  this->DrawAlphaQueues();
  this->DrawHighAlphaRefQueue();
  this->device->SetRenderState(D3DRS_FOGENABLE, 0);
  this->DrawAdditiveQueue();
  this->DrawCustomBlendQueue();

  this->device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
  this->DrawNoDepthAdditiveQueue();
  this->DrawNoDepthAlphaQueue();
  this->DrawNoDepthCustomBlendQueue();
}
