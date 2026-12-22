#ifndef RAGNAROK_SOURCE_RENDER_DX9_DEVICEOWNERDX9_H
#define RAGNAROK_SOURCE_RENDER_DX9_DEVICEOWNERDX9_H

#include "Render/DX9/DeviceStateDX9.h"
#include "Render/DX9/SurfaceDX9.h"
#include "Render/DX9/TextureDX9.h"

#include <utility>

class DeviceOwnerDX9 {
public:
  DeviceOwnerDX9();
  ~DeviceOwnerDX9();
  DeviceOwnerDX9(const DeviceOwnerDX9&) = delete;
  DeviceOwnerDX9& operator=(const DeviceOwnerDX9&) = delete;
  HRESULT Initialize(HWND window, UINT adapter);
  HRESULT CreateDevice(UINT adapter);
  HRESULT Reset();
  bool SelectFullscreenMode(DWORD adapter, UINT width, UINT height, D3DFORMAT format);
  __declspec(noinline) HRESULT AcquireBackBuffer();
  void SetInitialStates();

  std::pair<UINT, UINT> AdjustTextureDimensions(UINT width, UINT height) const;
  bool CanAutoGenerateMipmaps(D3DFORMAT format) const;
  HRESULT Close();
  void UpdateMipmapFiltering();
  void RestoreDisplayMode();
  HRESULT Present(unsigned char unused);
  HRESULT ClipFullscreenCursor();
  void ConfineFullscreenCursor();
  HRESULT CheckState();
  bool Begin();
  void End();
  bool CaptureBackBuffer();
  bool RestoreBackBuffer();
  ScopedDeviceStateDX9 SaveState();
  // INLINED
  ScopedDeviceStateDX9 CaptureState() {
    return ScopedDeviceStateDX9(this->state);
  }

  // INLINED
  HRESULT SetRenderState(D3DRENDERSTATETYPE type, DWORD value) {
    return this->state.SetRenderState(type, value);
  }

  // INLINED
  HRESULT SetTexture(UINT stage, IDirect3DBaseTexture9* texture) {
    return this->state.SetTexture(stage, texture);
  }

  // INLINED
  HRESULT SetSamplerState(UINT stage, D3DSAMPLERSTATETYPE type, DWORD value) {
    return this->state.SetSamplerState(stage, type, value);
  }

  // INLINED
  HRESULT SetTextureStageState(UINT stage, D3DTEXTURESTAGESTATETYPE type, DWORD value) {
    return this->state.SetTextureStageState(stage, type, value);
  }

  /* 0000 */ HWND window;
  /* 0004 */ IDirect3D9Ex* direct3D;
  /* 0008 */ IDirect3DDevice9Ex* device;
  /* 000C */ DeviceStateDX9 state;
  /* 04DC */ UINT adapter;
  /* 04E0 */ D3DPRESENT_PARAMETERS presentation;
  /* 0518 */ D3DDISPLAYMODEEX displayMode;
  /* 0530 */ D3DSURFACE_DESC backBufferDescription;
  /* 0550 */ D3DCAPS9 caps;
  /* 0680 */ IDirect3DSurface9* backBuffer;
  /* 0684 */ IDirect3DSurface9* capturedBackBuffer;
  /* 0688 */ bool dynamicTextures;
  /* 0689 */ unsigned char padding_0689[3];
  /* 068C */ HRESULT lastPresent;
};

// OFFSET: 0x005650F0
// FUNCTION: fn_02213
__declspec(noinline) inline ScopedDeviceStateDX9 DeviceOwnerDX9::SaveState() {
  return ScopedDeviceStateDX9(this->state);
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(DeviceOwnerDX9) == 0x690);
static_assert(offsetof(DeviceOwnerDX9, state) == 0x000C);
static_assert(offsetof(DeviceOwnerDX9, dynamicTextures) == 0x0688);
static_assert(offsetof(DeviceOwnerDX9, padding_0689) == 0x0689);
static_assert(offsetof(DeviceOwnerDX9, lastPresent) == 0x068C);
#endif

#endif
