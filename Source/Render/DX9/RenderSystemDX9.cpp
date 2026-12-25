#include "Render/DX9/RenderSystemDX9.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Render/Device/DeviceSelection.h"
#include "Render/Device/DisplayMode.h"
#include "Render/Device/RenderAdapter.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Device/RenderBackends.h"

#include <new>
#include <algorithm>
#include <atlbase.h>
#include <fmt/core.h>
#include <format>
#include <utility>
#include <vector>

// OFFSET: 0x0056CF60
// FUNCTION: fn_02353
CRenderSystemDX9::CRenderSystemDX9() {
  this->m_device = new DeviceOwnerDX9;
}

// OFFSET: 0x0056D180
// FUNCTION: fn_02355
CRenderSystemDX9::~CRenderSystemDX9() {
  delete this->m_device;
  this->m_device = nullptr;
}

// OFFSET: 0x0056E250
// FUNCTION: fn_02373
std::int32_t CRenderSystemDX9::Backend() {
  return RENDER_BACKEND_DX9;
}

// OFFSET: 0x0056D670
// FUNCTION: fn_02363
HRESULT CRenderSystemDX9::Close() {
  this->m_defaultTexture.reset();
  this->m_backBuffer = nullptr;

  return this->m_device->Close();
}

// OFFSET: 0x0056E3E0
// FUNCTION: fn_02376
bool CRenderSystemDX9::IsWindowed() {
  return this->m_device->presentation.Windowed == 0;
}

// OFFSET: 0x0056E260
// FUNCTION: fn_02374
std::uint32_t CRenderSystemDX9::Width() {
  return this->m_device->presentation.BackBufferWidth;
}

// OFFSET: 0x0056E270
// FUNCTION: fn_02375
HRESULT CRenderSystemDX9::Initialize(HWND window) {
  const std::vector<RenderAdapterInfo> adapters = EnumerateAdaptersDX9();

  if (adapters.size() == 0) {
    MessageBoxA(nullptr, "No compatible devices", "Error", MB_OK);
    return D3DERR_NOTAVAILABLE;
  }

  const RenderAdapterInfo selected = SelectedRenderAdapter();
  UINT ordinal = D3DADAPTER_DEFAULT;

  for (size_t i = 0; i < adapters.size(); ++i) {
    const RenderAdapterInfo& adapter = adapters[i];

    if (adapter.Matches(selected)) {
      ordinal = adapter.ordinal;
      break;
    }
  }

  return this->m_device->Initialize(window, ordinal);
}

// OFFSET: 0x0056DB90
// FUNCTION: fn_02370
std::uint32_t CRenderSystemDX9::Height() {
  return this->m_device->presentation.BackBufferHeight;
}

// OFFSET: 0x0056D3F0
// FUNCTION: fn_02359
CRenderer* CRenderSystemDX9::CreateRenderer() {
  auto* renderer = new CRendererDX9(*this->m_device);
  renderer->SetSize(this->CRenderSystemDX9::Width(), this->CRenderSystemDX9::Height());
  return renderer;
}

// OFFSET: 0x0056D720
// FUNCTION: fn_02364
void CRenderSystemDX9::DestroyRenderer(CRenderer* renderer) {
  delete renderer;
}

// OFFSET: 0x0056D480
// FUNCTION: fn_02360
CSurface* CRenderSystemDX9::CreateSurface(std::uint32_t width, std::uint32_t height) {
  return new (std::nothrow) CSurfaceDX9(*this->m_device, width, height);
}

// OFFSET: 0x0056D510
// FUNCTION: fn_02361
CTexture* CRenderSystemDX9::CreateTexture(std::uint32_t width, std::uint32_t height, std::int32_t format, bool dynamic, bool renderTarget) {
  return new (std::nothrow) CTextureDX9(*this->m_device, width, height, format, dynamic, renderTarget);
}

// OFFSET: 0x0056D5B0
// FUNCTION: fn_02362
CSurface* CRenderSystemDX9::CreateSurfaceOrTexture(std::uint32_t width, std::uint32_t height) {
  if (this->m_device->caps.MaxTextureWidth >= width && this->m_device->caps.MaxTextureHeight >= height) {
    return this->CRenderSystemDX9::CreateTexture(width, height, TextureFormat::A1R5G5B5, false, false);
  }

  return this->CRenderSystemDX9::CreateSurface(width, height);
}

// OFFSET: 0x0056DAC0
// FUNCTION: fn_02369
CTexture* CRenderSystemDX9::BackBufferTexture() {
  if (!this->m_defaultTexture) {
    const auto create = [this]() { return std::unique_ptr<CTextureDX9>(new CTextureDX9(*this->m_device)); };
    this->m_defaultTexture = create();
  }

  return this->m_defaultTexture.get();
}

// OFFSET: 0x0056DBA0
// FUNCTION: fn_02371
std::shared_ptr<CSurface> CRenderSystemDX9::BackBufferSurface() {
  if (!this->m_backBuffer) {
    IDirect3DSurface9* backBuffer = this->m_device->backBuffer;
    this->m_backBuffer = std::make_shared<CSurfaceDX9>(this->m_device, backBuffer);
  }

  return this->m_backBuffer;
}

// OFFSET: 0x0056DCF0
// FUNCTION: fn_02372
std::vector<RenderResolutionInfo> EnumerateDisplayModesDX9(UINT adapter) {
  CComPtr<IDirect3D9Ex> direct3D;
  const HRESULT createResult = Direct3DCreate9Ex(D3D_SDK_VERSION, &direct3D);
  if (FAILED(createResult)) {
    return {};
  }

  const UINT count = direct3D->GetAdapterModeCount(adapter, D3DFMT_X8R8G8B8);
  std::vector<std::pair<unsigned, unsigned>> dimensions;
  dimensions.reserve(count);

  for (UINT index = 0; index < count; ++index) {
    D3DDISPLAYMODE mode;

    if (SUCCEEDED(direct3D->EnumAdapterModes(adapter, D3DFMT_X8R8G8B8, index, &mode)) && mode.Height >= 664) {
      dimensions.emplace_back(mode.Width, mode.Height);
    }
  }

  std::sort(dimensions.begin(), dimensions.end());
  const auto last = std::unique(dimensions.begin(), dimensions.end());
  dimensions.erase(last, dimensions.end());

  std::vector<RenderResolutionInfo> result;
  result.reserve(dimensions.size());

  for (const auto& [width, height] : dimensions) {
    const std::string description = fmt::format("{} x {}", width, height);
    result.push_back({width, height, 32, description});
  }

  return result;
}

// OFFSET: 0x0056D740
// FUNCTION: fn_02365
void CRenderSystemDX9::UpdateOption() {
  this->m_device->UpdateMipmapFiltering();
}

// OFFSET: 0x0056D760
// FUNCTION: fn_02367
void CRenderSystemDX9::PrepareErrorDialog() {
}

// OFFSET: 0x0056D770
// FUNCTION: fn_02368
std::vector<RenderAdapterInfo> EnumerateAdaptersDX9() {
  CComPtr<IDirect3D9Ex> direct3D;
  const HRESULT result = Direct3DCreate9Ex(D3D_SDK_VERSION, &direct3D);

  if (FAILED(result)) {
    return {};
  }

  const UINT count = direct3D->GetAdapterCount();
  std::vector<RenderAdapterInfo> adapters;
  adapters.reserve(count);

  for (UINT ordinal = 0; ordinal < count; ++ordinal) {
    D3DADAPTER_IDENTIFIER9 identifier;

    if (SUCCEEDED(direct3D->GetAdapterIdentifier(ordinal, 0, &identifier))) {
      adapters.push_back({2, ordinal, identifier.Description, g_defaultDrawGuidDX7, g_defaultDrawGuidDX7, identifier.DeviceIdentifier, identifier.DeviceName});
    }
  }

  return adapters;
}

// OFFSET: 0x0056D750
// FUNCTION: fn_02366
void CRenderSystemDX9::RestoreDisplayMode() {
  this->m_device->RestoreDisplayMode();
}

// OFFSET: 0x0056E3F0
// FUNCTION: fn_02377
HRESULT CRenderSystemDX9::TestDevice() {
  return this->m_device->ClipFullscreenCursor();
}

// OFFSET: 0x0056E400
// FUNCTION: fn_02378
HRESULT CRenderSystemDX9::Present(bool option) {
  return this->m_device->Present(option);
}
