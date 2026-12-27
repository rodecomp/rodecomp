#include "Render/DX7/DeviceOwnerDX7.h"
#include "Render/DX7/RendererDX7.h"

#include <cstring>

// OFFSET: 0x0055A080
// FUNCTION: fn_02075
void CRendererDX7::CaptureBackBuffer() {
  DeviceOwnerDX7* owner = g_deviceOwnerDX7;
  if (owner) {
    owner->CaptureBackBufferImpl();
  }
}

// OFFSET: 0x0055D850
// FUNCTION: fn_02108
void CRendererDX7::RestoreBackBuffer() {
  DeviceOwnerDX7* owner = g_deviceOwnerDX7;
  if (owner) {
    owner->RestoreBackBufferImpl();
  }
}

// OFFSET: 0x0055D3E0
// FUNCTION: fn_02103
int CRendererDX7::LockBackBuffer() {
  DDSURFACEDESC2 description = {sizeof(description)};
  IDirectDrawSurface7* renderTarget = g_deviceOwnerDX7 ? g_deviceOwnerDX7->renderTarget : nullptr;

  if (FAILED(renderTarget->Lock(nullptr, &description, DDLOCK_WAIT, nullptr))) {
    return FALSE;
  }

  this->backBuffer.pixels = description.lpSurface;
  this->backBuffer.bitsPerPixel = description.ddpfPixelFormat.dwRGBBitCount;
  this->backBuffer.pitch = description.lPitch;

  return TRUE;
}

// OFFSET: 0x0055FBB0
// FUNCTION: fn_02122
void CRendererDX7::UnlockBackBuffer() {
  IDirectDrawSurface7* renderTarget = g_deviceOwnerDX7 ? g_deviceOwnerDX7->renderTarget : nullptr;
  renderTarget->Unlock(nullptr);
}

// OFFSET: 0x00548C00
// FUNCTION: fn_01862
void SurfaceDescription(DDSURFACEDESC2* result, DWORD flags, DWORD caps) {
  std::memset(result, 0, sizeof(*result));
  result->dwSize = sizeof(*result);
  result->dwFlags = flags;
  result->ddsCaps.dwCaps = caps;
  result->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
}
