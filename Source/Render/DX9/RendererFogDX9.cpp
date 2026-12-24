#include <d3d9.h>
#include "Render/DX9/D3DX9Runtime.h"
#include "Render/DX9/DeviceStateDX9.h"
#include "Render/DX9/RendererFogDX9.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/DX9/DeviceOwnerDX9.h"
#include "Render/DX9/TextureDX9.h"
#include "Render/Primitives/TextureQuad.h"

#include <bit>

// INLINED
static inline DWORD FtoDW(float value) {
  return std::bit_cast<DWORD>(value);
}

// OFFSET: 0x00567E20
// FUNCTION: fn_02230
void CRendererDX9::SetFog(int enabled) {
  const int supported = (this->device->caps.RasterCaps & D3DPRASTERCAPS_FOGVERTEX) != 0;
  this->fog.dirty = 1;
  this->fog.supported = supported;
  this->fog.enabled = enabled;
  g_fogRange = 1;
  g_fogVertexMode = D3DFOG_LINEAR;
}

// OFFSET: 0x005654D0
// FUNCTION: fn_02217
void CRendererDX9::ApplyFog() {
  if (this->fog.dirty == 1) {
    const float inverseAspect = 1.0f / this->viewport.aspect;
    const bool supported = (this->device->caps.RasterCaps & D3DPRASTERCAPS_FOGVERTEX) != 0;
    constexpr float nearPlane = 10.0f;
    constexpr float farPlane = 1500.0f;
    constexpr float depthSpan = 1490.0f;
    const float start = g_depthStart * depthSpan + nearPlane;
    const float end = g_depthEnd * depthSpan + nearPlane;
    D3DMATRIX identity;
    identity._12 = identity._13 = identity._14 = identity._21 = identity._23 = identity._24 = identity._31 = identity._32 = identity._34 = identity._41 =
      identity._42 = identity._43 = 0.0f;
    identity._11 = identity._22 = identity._33 = identity._44 = 1.0f;
    D3DMATRIX projection;
    D3DXMatrixPerspectiveFovLH(&projection, 0.2617994f, inverseAspect, nearPlane, farPlane);
    this->nativeDevice->SetTransform(D3DTS_WORLD, &identity);
    this->nativeDevice->SetTransform(D3DTS_PROJECTION, &projection);
    this->nativeDevice->SetTransform(D3DTS_VIEW, &identity);
    this->device->state.SetRenderState(D3DRS_FOGCOLOR, g_worldOverlayColor);
    this->device->state.SetRenderState(D3DRS_RANGEFOGENABLE, g_fogRange);
    this->device->state.SetRenderState(D3DRS_FOGSTART, FtoDW(start));
    this->device->state.SetRenderState(D3DRS_FOGEND, FtoDW(end));
    this->device->state.SetRenderState(D3DRS_FOGDENSITY, FtoDW(g_fogDensity));
    if (supported) {
      this->device->state.SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
      this->device->state.SetRenderState(D3DRS_FOGVERTEXMODE, g_fogVertexMode);
    } else {
      this->fog.enabled = 0;
    }

    this->fog.dirty = 0;
  }

  this->device->state.SetRenderState(D3DRS_FOGENABLE, this->fog.enabled);
}
