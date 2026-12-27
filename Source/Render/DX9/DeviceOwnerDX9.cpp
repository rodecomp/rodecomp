#include "Render/DX9/DeviceOwnerDX9.h"
#include "Client/Application/ErrorDialog.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Render/Device/Direct3DErrors.h"
#include "UI/GameSettings/GameSettingsUI.h"

#include <algorithm>
#include <cstring>
#include <fmt/core.h>
#include <format>

namespace {
  // STATIC: 0x01387430
  // GLOBAL: gl_24348
  HRESULT lastReported = D3D_OK;
  constexpr HRESULT invalidDevice = static_cast<HRESULT>(0x8200000Eu);
  constexpr HRESULT deviceError = static_cast<HRESULT>(0x82000000u);
}

struct DisplayModeSelectorDX9 {
  /* 0000 */ const D3DFORMAT& format;
  /* 0004 */ DeviceOwnerDX9* owner;
  /* 0008 */ const DWORD& adapter;
  /* 000C */ const UINT& width;
  /* 0010 */ const UINT& height;

  bool Select(D3DSCANLINEORDERING ordering);
};

// OFFSET: 0x0054B7C0
// FUNCTION: fn_01906
DeviceOwnerDX9::DeviceOwnerDX9() {
  this->adapter = 0;
  this->window = nullptr;
  this->direct3D = nullptr;
  this->device = nullptr;
  std::memset(&this->presentation, 0, sizeof(this->presentation) + sizeof(this->displayMode) + sizeof(this->backBufferDescription) + sizeof(this->caps));
  this->backBuffer = nullptr;
  this->capturedBackBuffer = nullptr;
  this->dynamicTextures = false;
  this->lastPresent = 0;
}

// OFFSET: 0x0054B830
// FUNCTION: fn_01907
DeviceOwnerDX9::~DeviceOwnerDX9() {}

// OFFSET: 0x0054B840
// FUNCTION: fn_01908
bool DisplayModeSelectorDX9::Select(D3DSCANLINEORDERING ordering) {
  D3DDISPLAYMODEFILTER filter{sizeof(filter), format, ordering};
  UINT refresh = 0;
  const UINT count = this->owner->direct3D->GetAdapterModeCountEx(this->adapter, &filter);
  for (UINT index = 0; index < count; ++index) {
    D3DDISPLAYMODEEX mode{sizeof(mode)};
    if (SUCCEEDED(this->owner->direct3D->EnumAdapterModesEx(this->adapter, &filter, index, &mode)) && mode.Width == this->width &&
        mode.Height == this->height && mode.RefreshRate >= refresh) {
      refresh = mode.RefreshRate;
      this->owner->displayMode = mode;
    }
  }

  return refresh != 0;
}

// OFFSET: 0x0054B980
// FUNCTION: fn_01910
std::pair<UINT, UINT> DeviceOwnerDX9::AdjustTextureDimensions(UINT width, UINT height) const {
  const auto roundUp = [](UINT value) {
    --value;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;
    ++value;

    return value + (value == 0);
  };

  width = roundUp(width);
  height = roundUp(height);
  const DWORD ratio = this->caps.MaxTextureAspectRatio;

  width = std::min<UINT>(width, this->caps.MaxTextureWidth);
  height = std::min<UINT>(height, this->caps.MaxTextureHeight);
  if (ratio != 0) {
    if (width / height > ratio) {
      height = width / ratio;
    }

    if (height / width > ratio) {
      width = height / ratio;
    }
  }

  return {width, height};
}

// OFFSET: 0x0054BAD0
// FUNCTION: fn_01911
bool DeviceOwnerDX9::Begin() {
  if (!this->device || this->CheckState() != D3D_OK || FAILED(this->device->BeginScene())) {
    return false;
  }

  this->state.Begin();
  return true;
}

// OFFSET: 0x0054BB60
// FUNCTION: fn_01913
HRESULT DeviceOwnerDX9::CheckState() {
  if (!this->device) {
    return invalidDevice;
  }

  HRESULT result;

  if (this->lastPresent != D3D_OK) {
    result = this->device->CheckDeviceState(this->window);

    if (result == S_PRESENT_OCCLUDED) {
      Sleep(16);
    } else {
      if (result == S_PRESENT_MODE_CHANGED) {
        if (!this->device) {
          result = invalidDevice;
        } else if (this->presentation.Windowed == 1) {
          result = this->device->ResetEx(&this->presentation, nullptr);
        } else {
          result = this->device->ResetEx(&this->presentation, &this->displayMode);
        }
      } else if (FAILED(result)) {
        if (lastReported != result) {
          const std::string message = fmt::format("{} : {}", Direct3DErrorName(result), Direct3DErrorDescription(result));
          ShowErrorDialog(message.c_str(), 0);
          lastReported = result;
        }
      }

      if (result == D3D_OK) {
        result = this->AcquireBackBuffer();
      }
    }

    this->lastPresent = result;
  } else {
    lastReported = D3D_OK;
    result = D3D_OK;
  }

  return result;
}

// OFFSET: 0x0054BD10
// FUNCTION: fn_01914
HRESULT DeviceOwnerDX9::CreateDevice(UINT selectedAdapter) {
  HRESULT result = Direct3DCreate9Ex(D3D_SDK_VERSION, &this->direct3D);
  if (FAILED(result)) {
    return result;
  }

  this->adapter = selectedAdapter;
  int width = g_configuredScreenWidth;
  int height = g_configuredScreenHeight;

  if (g_configuredFullscreen == 0) {
    RECT rectangle;
    GetClientRect(this->window, &rectangle);
    width = rectangle.right - rectangle.left;
    height = rectangle.bottom - rectangle.top;
  }

  std::memset(&this->presentation, 0, sizeof(this->presentation));
  this->presentation.BackBufferWidth = width;
  this->presentation.BackBufferHeight = height;
  this->presentation.BackBufferCount = 1;
  this->presentation.BackBufferFormat = D3DFMT_X8R8G8B8;
  this->presentation.MultiSampleType = D3DMULTISAMPLE_NONE;
  this->presentation.MultiSampleQuality = 0;
  this->presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
  this->presentation.hDeviceWindow = this->window;
  this->presentation.Windowed = g_configuredFullscreen == 0;
  this->presentation.EnableAutoDepthStencil = TRUE;
  this->presentation.AutoDepthStencilFormat = D3DFMT_D24S8;
  this->presentation.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER | D3DPRESENTFLAG_DISCARD_DEPTHSTENCIL;

  if (!this->presentation.Windowed) {
    if (!this->SelectFullscreenMode(selectedAdapter, width, height, D3DFMT_X8R8G8B8)) {
      return deviceError;
    }

    this->presentation.BackBufferWidth = this->displayMode.Width;
    this->presentation.BackBufferHeight = this->displayMode.Height;
    this->presentation.FullScreen_RefreshRateInHz = this->displayMode.RefreshRate;
  }

  result = this->direct3D->CreateDeviceEx(
    selectedAdapter, D3DDEVTYPE_HAL, this->window, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &this->presentation,
    this->presentation.Windowed ? nullptr : &this->displayMode, &this->device
  );

  if (FAILED(result)) {
    return static_cast<HRESULT>(0x82000004u);
  }

  if (FAILED(this->AcquireBackBuffer())) {
    return static_cast<HRESULT>(0x8200000Au);
  }

  if (FAILED(this->device->GetDeviceCaps(&this->caps))) {
    return deviceError;
  }

  return D3D_OK;
}

// OFFSET: 0x0054B920
// FUNCTION: fn_01909
HRESULT DeviceOwnerDX9::AcquireBackBuffer() {
  IDirect3DSurface9* surface = nullptr;
  HRESULT result = this->device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &surface);
  if (FAILED(result)) {
    return result;
  }

  result = surface->GetDesc(&this->backBufferDescription);
  if (FAILED(result)) {
    return result;
  }

  if (this->backBuffer) {
    this->backBuffer->Release();
  }

  this->backBuffer = surface;
  return D3D_OK;
}

// OFFSET: 0x0054C140
// FUNCTION: fn_01918
HRESULT DeviceOwnerDX9::Initialize(HWND value, UINT selectedAdapter) {
  if (!value) {
    return E_INVALIDARG;
  }

  this->window = value;
  const HRESULT result = this->CreateDevice(selectedAdapter);
  if (FAILED(result)) {
    this->Close();
    return result;
  }

  this->state.Initialize(this->device);
  this->SetInitialStates();
  this->UpdateMipmapFiltering();
  this->ClipFullscreenCursor();
  return D3D_OK;
}

// OFFSET: 0x0054C260
// FUNCTION: fn_51698
HRESULT DeviceOwnerDX9::Reset() {
  if (!this->device) {
    return static_cast<HRESULT>(0x8200000Eu);
  }

  if (this->presentation.Windowed == TRUE) {
    return this->device->ResetEx(&this->presentation, nullptr);
  }

  return this->device->ResetEx(&this->presentation, &this->displayMode);
}

// OFFSET: 0x0054C2A0
// FUNCTION: fn_01919
void DeviceOwnerDX9::SetInitialStates() {
  constexpr UINT baseTextureStage = 0;
  constexpr UINT lightmapTextureStage = 1;
  this->state.SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
  this->state.SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
  this->state.SetRenderState(D3DRS_ALPHATESTENABLE, 1);
  this->state.SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
  this->state.SetRenderState(D3DRS_ALPHAREF, 240);
  this->state.SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
  this->state.SetRenderState(D3DRS_ZWRITEENABLE, 1);
  this->state.SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
  this->state.SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
  this->state.SetTextureStageState(baseTextureStage, D3DTSS_TEXCOORDINDEX, 0);
  this->state.SetTextureStageState(baseTextureStage, D3DTSS_COLOROP, D3DTOP_MODULATE);
  this->state.SetTextureStageState(baseTextureStage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->state.SetTextureStageState(baseTextureStage, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  this->state.SetTextureStageState(baseTextureStage, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  this->state.SetTextureStageState(baseTextureStage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  this->state.SetTextureStageState(baseTextureStage, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  this->state.SetTextureStageState(lightmapTextureStage, D3DTSS_TEXCOORDINDEX, 1);
  this->state.SetTextureStageState(lightmapTextureStage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  this->state.SetTextureStageState(lightmapTextureStage, D3DTSS_COLOROP, D3DTOP_DISABLE);
  this->state.SetTextureStageState(lightmapTextureStage, D3DTSS_COLORARG2, D3DTA_CURRENT);
  this->state.SetTextureStageState(lightmapTextureStage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  this->state.SetSamplerState(baseTextureStage, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
  this->state.SetSamplerState(baseTextureStage, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
  this->state.SetSamplerState(baseTextureStage, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
  this->state.SetSamplerState(lightmapTextureStage, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
  this->state.SetSamplerState(lightmapTextureStage, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
  this->state.SetSamplerState(lightmapTextureStage, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
  this->state.SetSamplerState(baseTextureStage, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
  this->state.SetSamplerState(baseTextureStage, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
  this->state.SetSamplerState(lightmapTextureStage, D3DSAMP_ADDRESSU, D3DTADDRESS_BORDER);
  this->state.SetSamplerState(lightmapTextureStage, D3DSAMP_ADDRESSV, D3DTADDRESS_BORDER);
  this->state.SetSamplerState(lightmapTextureStage, D3DSAMP_BORDERCOLOR, 0xFF000000u);
}

// INLINED
template <typename T>
static void SafeRelease(T*& object) {
  if (object) {
    object->Release();
    object = nullptr;
  }
}

// OFFSET: 0x0054BFA0
// FUNCTION: fn_01915
HRESULT DeviceOwnerDX9::Close() {
  SafeRelease(this->backBuffer);
  SafeRelease(this->capturedBackBuffer);
  ULONG references = 0;

  if (this->device) {
    references = this->device->Release();
    this->device = nullptr;
  }

  SafeRelease(this->direct3D);
  return references > 0 ? static_cast<HRESULT>(0x8200000Bu) : D3D_OK;
}

// OFFSET: 0x0054C020
// FUNCTION: fn_45500
void DeviceOwnerDX9::UpdateMipmapFiltering() {
  if (!(this->caps.TextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR)) {
    this->dynamicTextures = false;
  } else {
    this->dynamicTextures = g_textureFiltering != 0;
  }
}

// OFFSET: 0x0054C050
// FUNCTION: fn_01916
void DeviceOwnerDX9::End() {
  if (this->device) {
    this->state.End();
    this->device->EndScene();
  }
}

// OFFSET: 0x0054C070
// FUNCTION: fn_01917
void DeviceOwnerDX9::RestoreDisplayMode() {
}

// OFFSET: 0x0054C080
// FUNCTION: fn_45930
bool DeviceOwnerDX9::SelectFullscreenMode(DWORD adapter, UINT width, UINT height, D3DFORMAT format) {
  DisplayModeSelectorDX9 selectMode{format, this, adapter, width, height};
  if (!selectMode.Select(D3DSCANLINEORDERING_PROGRESSIVE) && !selectMode.Select(D3DSCANLINEORDERING_INTERLACED)) {
    D3DDISPLAYMODEEX mode = {sizeof(mode)};
    D3DDISPLAYROTATION rotation = D3DDISPLAYROTATION_IDENTITY;
    if (SUCCEEDED(this->direct3D->GetAdapterDisplayModeEx(adapter, &mode, &rotation))) {
      this->displayMode = mode;
    } else {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x0054C490
// FUNCTION: fn_01920
HRESULT DeviceOwnerDX9::ClipFullscreenCursor() {
  this->ConfineFullscreenCursor();
  return D3D_OK;
}

// OFFSET: 0x0054C4D0
// FUNCTION: fn_45931
void DeviceOwnerDX9::ConfineFullscreenCursor() {
  if (!this->presentation.Windowed) {
    RECT rectangle;
    GetWindowRect(this->window, &rectangle);
    ClipCursor(&rectangle);
  }
}

// OFFSET: 0x0054C510
// FUNCTION: fn_01921
HRESULT DeviceOwnerDX9::Present(unsigned char) {
  if (!this->device) {
    return invalidDevice;
  }

  this->lastPresent = this->device->Present(nullptr, nullptr, nullptr, nullptr);
  return this->lastPresent;
}

// OFFSET: 0x005650F0
// FUNCTION: fn_02213
ScopedDeviceStateDX9 DeviceOwnerDX9::SaveState() {
  return ScopedDeviceStateDX9(this->state);
}
