#include "Render/DX9/SurfaceDX9.h"
#include "Render/DX9/DeviceOwnerDX9.h"

#include <algorithm>
#include <cstring>
#include <memory>

namespace {
  // OFFSET: 0x00570970
  // FUNCTION: fn_02430
  RECT Clip(const RECT& rectangle, const D3DSURFACE_DESC& description) {
    return {
      std::clamp<LONG>(rectangle.left, 0, description.Width), std::clamp<LONG>(rectangle.top, 0, description.Height),
      std::clamp<LONG>(rectangle.right, 0, description.Width), std::clamp<LONG>(rectangle.bottom, 0, description.Height)
    };
  }

  // INLINED
  UINT AlignDimension(int value) {
    const std::uint32_t dimension = value;
    return dimension + ((0u - dimension) & 3);
  }

  // INLINED
  std::uint16_t PackColorA4R4G4B4(std::uint32_t color) {
    return ((color >> 16) & 0xF000) | ((color & 255) >> 4) | ((color >> 8) & 0xF0) | ((color >> 12) & 0xF00);
  }

  // INLINED
  std::uint16_t PackColorR5G6B5(std::uint32_t color) {
    return ((color & 255) >> 3) | ((color >> 5) & 0x7E0) | ((color >> 8) & 0xF800);
  }

  // INLINED
  std::uint32_t ConvertColor(D3DFORMAT format, std::uint32_t color) {
    switch (format) {
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
      return PackColorA1R5G5B5(color);
    case D3DFMT_A4R4G4B4:
      return PackColorA4R4G4B4(color);
    case D3DFMT_R5G6B5:
      return PackColorR5G6B5(color);
    case D3DFMT_A8R8G8B8:
      return color;
    default:
      return 0;
    }
  }
}

// OFFSET: 0x00570C70
// FUNCTION: fn_02437
int BitsPerPixel(D3DFORMAT format) {
  switch (format) {
  case D3DFMT_R5G6B5:
  case D3DFMT_X1R5G5B5:
  case D3DFMT_A1R5G5B5:
  case D3DFMT_A4R4G4B4:
    return 16;
  case D3DFMT_A8R8G8B8:
  case D3DFMT_X8R8G8B8:
    return 32;
  default:
    return 0;
  }
}

// OFFSET: 0x00570D70
// FUNCTION: fn_02441
__declspec(noinline) std::uint16_t PackColorA1R5G5B5(std::uint32_t color) {
  constexpr std::uint32_t alphaBit = 0x8000;
  constexpr std::uint32_t sourceBlueMask = 0xFF;
  constexpr std::uint32_t greenMask = 0x03E0;
  constexpr std::uint32_t redMask = 0x7C00;
  return ((color >> 16) & alphaBit) | ((color & sourceBlueMask) >> 3) | ((color >> 6) & greenMask) | ((color >> 9) & redMask);
}

// OFFSET: 0x00570720
// FUNCTION: fn_02427
CSurfaceDX9::CSurfaceDX9(DeviceOwnerDX9& owner, int width, int height) : m_owner(&owner), m_surface(nullptr) {
  this->m_width = AlignDimension(width);
  this->m_height = AlignDimension(height);
  owner.device->CreateOffscreenPlainSurface(
    this->m_width, this->m_height, owner.backBufferDescription.Format, D3DPOOL_DEFAULT, std::addressof(this->m_surface), nullptr
  );
}

// OFFSET: 0x005707D0
// FUNCTION: fn_02428
CSurfaceDX9::CSurfaceDX9(DeviceOwnerDX9* owner, IDirect3DSurface9* surface) : m_owner(owner) {
  D3DSURFACE_DESC description;
  if (SUCCEEDED(surface->GetDesc(&description))) {
    this->m_width = description.Width;
    this->m_height = description.Height;
    this->m_surface = surface;
    surface->AddRef();
  } else {
    this->m_width = 0;
    this->m_height = 0;
    this->m_surface = nullptr;
  }
}

// OFFSET: 0x00570880
// FUNCTION: fn_46362
CSurfaceDX9::~CSurfaceDX9() {
  if (this->m_surface) {
    this->m_surface->Release();
    this->m_surface = nullptr;
  }
}

// OFFSET: 0x00570CB0
// FUNCTION: fn_02438
std::uint32_t CSurfaceDX9::Width() {
  return this->m_width;
}

// OFFSET: 0x00570C60
// FUNCTION: fn_02436
std::uint32_t CSurfaceDX9::Height() {
  return this->m_height;
}

// OFFSET: 0x00570A20
// FUNCTION: fn_02432
bool CSurfaceDX9::Resize(int width, int height) {
  if (this->m_surface) {
    this->m_surface->Release();
    this->m_surface = nullptr;
  }

  this->m_width = AlignDimension(width);
  this->m_height = AlignDimension(height);
  const D3DFORMAT format = this->m_owner->backBufferDescription.Format;
  return SUCCEEDED(this->m_owner->device->CreateOffscreenPlainSurface(this->m_width, this->m_height, format, D3DPOOL_DEFAULT, &this->m_surface, nullptr)) &&
         this->m_surface;
}

// OFFSET: 0x00570CC0
// FUNCTION: fn_02439
SurfaceLock CSurfaceDX9::Lock() {
  SurfaceLock output{};
  D3DSURFACE_DESC description;
  D3DLOCKED_RECT locked;

  if (this->m_surface && SUCCEEDED(this->m_surface->GetDesc(&description)) && SUCCEEDED(this->m_surface->LockRect(&locked, nullptr, 0))) {
    output.success = true;
    output.pixels = locked.pBits;
    output.pitch = locked.Pitch;
    output.width = description.Width;
    output.height = description.Height;
    output.bitsPerPixel = BitsPerPixel(description.Format);
  }

  return output;
}

// OFFSET: 0x00570DB0
// FUNCTION: fn_02442
void CSurfaceDX9::Unlock() {
  if (this->m_surface) {
    this->m_surface->UnlockRect();
  }
}

// OFFSET: 0x00570C30
// FUNCTION: fn_02435
bool CSurfaceDX9::GetDC(HDC* output) {
  return this->m_surface && SUCCEEDED(this->m_surface->GetDC(output));
}

// OFFSET: 0x00570D50
// FUNCTION: fn_02440
void CSurfaceDX9::ReleaseDC(HDC dc) {
  if (this->m_surface) {
    this->m_surface->ReleaseDC(dc);
  }
}

// OFFSET: 0x00570DC0
// FUNCTION: fn_02443
void CSurfaceDX9::Upload(int x, int y, int width, int height, const std::uint32_t* pixels, int, int sourceWidth) {
  constexpr std::uint32_t rgbMask = 0x00FFFFFFu;
  constexpr std::uint32_t transparentRgb = 0x00FF00FFu;
  if (!this->m_surface || !width || !height) {
    return;
  }

  const int stride = sourceWidth ? sourceWidth : width;
  D3DSURFACE_DESC description;
  if (FAILED(this->m_surface->GetDesc(&description))) {
    return;
  }

  RECT rectangle{x, y, x + width, y + height};
  D3DLOCKED_RECT locked;
  if (FAILED(this->m_surface->LockRect(&locked, &rectangle, 0))) {
    return;
  }

  if (BitsPerPixel(description.Format) == 16) {
    for (int row = 0; row < height; ++row) {
      auto* output = reinterpret_cast<std::uint16_t*>(static_cast<unsigned char*>(locked.pBits) + row * locked.Pitch);
      const std::uint32_t* source = pixels + row * stride;

      for (int column = 0; column < width; ++column) {
        const std::uint32_t color = source[column];
        if ((color & rgbMask) == transparentRgb) {
          output[column] = 0;
        } else {
          output[column] = static_cast<std::uint16_t>(ConvertColor(description.Format, color));
        }
      }
    }
  } else if (description.Format == D3DFMT_A8R8G8B8 || description.Format == D3DFMT_X8R8G8B8) {
    for (int row = 0; row < height; ++row) {
      auto* output = reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(locked.pBits) + row * locked.Pitch);
      const std::uint32_t* source = pixels + row * stride;

      for (int column = 0; column < width; ++column) {
        const std::uint32_t color = source[column];
        if ((color & rgbMask) == transparentRgb) {
          output[column] = 0;
        } else {
          output[column] = color;
        }
      }
    }
  }

  this->m_surface->UnlockRect();
}

// OFFSET: 0x005709F0
// FUNCTION: fn_02431
void CSurfaceDX9::Fill(const RECT* rectangle, std::uint32_t color) {
  if (this->m_surface) {
    this->m_owner->device->ColorFill(this->m_surface, rectangle, color);
  }
}

// OFFSET: 0x00570AA0
// FUNCTION: fn_02433
void CSurfaceDX9::Draw(int x, int y, int width, int height, std::uint32_t) {
  if (!this->m_surface) {
    return;
  }

  DeviceOwnerDX9* owner = this->m_owner;
  IDirect3DSurface9* backBuffer = owner->backBuffer;
  IDirect3DDevice9* device = owner->device;
  D3DSURFACE_DESC description;
  if (FAILED(this->m_surface->GetDesc(&description))) {
    return;
  }

  const RECT target{x, y, x + width, y + height};
  const RECT destination = Clip(target, owner->backBufferDescription);
  const RECT original{0, 0, destination.right - destination.left, destination.bottom - destination.top};
  const RECT source = Clip(original, description);
  device->StretchRect(this->m_surface, &source, backBuffer, &destination, D3DTEXF_NONE);
}

// OFFSET: 0x00570BA0
// FUNCTION: fn_02434
void CSurfaceDX9::Stretch(int x, int y, int width, int height) {
  IDirect3DSurface9* surface = this->m_surface;
  if (!surface) {
    return;
  }

  DeviceOwnerDX9* owner = this->m_owner;
  IDirect3DDevice9* device = owner->device;
  IDirect3DSurface9* backBuffer = owner->backBuffer;
  const RECT target{x, y, x + width, y + height};
  const RECT destination = Clip(target, owner->backBufferDescription);
  device->StretchRect(surface, nullptr, backBuffer, &destination, D3DTEXF_LINEAR);
}
