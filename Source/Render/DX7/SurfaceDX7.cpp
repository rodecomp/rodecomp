#include "Render/DX7/DeviceOwnerDX7.h"
#include "Render/DX7/SurfaceDX7.h"
#include "Resource/Bitmap/IJL15Runtime.h"

#include <algorithm>
#include <cstring>

namespace {
  // INLINED
  std::uint32_t AlignDimension(int value) {
    const std::uint32_t dimension = value;
    constexpr std::uint32_t dimensionAlignment = 4;
    return dimension + ((0u - dimension) & (dimensionAlignment - 1));
  }

  // INLINED
  void Describe(DDSURFACEDESC2& description, DeviceOwnerDX7& owner, DWORD width, DWORD height) {
    description.dwSize = sizeof(description);
    description.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | DDSD_CKSRCBLT;
    description.dwWidth = width;
    description.dwHeight = height;
    description.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;

    description.ddpfPixelFormat = owner.primaryDescription.ddpfPixelFormat;
    description.ddckCKSrcBlt.dwColorSpaceLowValue = description.ddpfPixelFormat.dwRBitMask | description.ddpfPixelFormat.dwBBitMask;
    description.ddckCKSrcBlt.dwColorSpaceHighValue = description.ddckCKSrcBlt.dwColorSpaceLowValue;
  }
}

// OFFSET: 0x00543220
// FUNCTION: fn_01787
std::uint16_t DeviceOwnerDX7::PackColor(int red, int green, int blue) {
  return static_cast<std::uint16_t>(
    (static_cast<std::uint16_t>(red >> this->red.expansion) << this->red.shift) +
    (static_cast<std::uint16_t>(green >> this->green.expansion) << this->green.shift) +
    (static_cast<std::uint16_t>(blue >> this->blue.expansion) << this->blue.shift)
  );
}

// OFFSET: 0x00542B50
// FUNCTION: fn_01776
CSurfaceDX7::CSurfaceDX7(DeviceOwnerDX7& owner, int width, int height)
    : m_owner(&owner), m_surface(nullptr), m_width(AlignDimension(width)), m_height(AlignDimension(height)) {
  DDSURFACEDESC2 description{};
  Describe(description, *this->m_owner, this->m_width, this->m_height);
  this->m_owner->draw->CreateSurface(&description, &this->m_surface, nullptr);
}

// OFFSET: 0x00542C80
// FUNCTION: fn_01777
CSurfaceDX7::CSurfaceDX7(DeviceOwnerDX7* owner, IDirectDrawSurface7* surface) : m_owner(owner), m_surface(nullptr), m_width(0), m_height(0) {
  if (surface) {
    DDSURFACEDESC2 description = {sizeof(description)};

    if (SUCCEEDED(surface->GetSurfaceDesc(&description))) {
      this->m_width = description.dwWidth;
      this->m_height = description.dwHeight;
      this->m_surface = surface;
      surface->AddRef();
    }
  }
}

// OFFSET: 0x00542DC0
// FUNCTION: fn_01779
CSurfaceDX7::~CSurfaceDX7() {
  if (this->m_surface) {
    this->m_surface->Release();
    this->m_surface = nullptr;
  }
}

// OFFSET: 0x00543360
// FUNCTION: fn_01801
std::uint32_t CSurfaceDX7::Width() {
  return this->m_width;
}

// OFFSET: 0x00543310
// FUNCTION: fn_01796
std::uint32_t CSurfaceDX7::Height() {
  return this->m_height;
}

// OFFSET: 0x00543000
// FUNCTION: fn_01784
bool CSurfaceDX7::Resize(int width, int height) {
  this->m_width = AlignDimension(width);
  this->m_height = AlignDimension(height);

  if (this->m_surface) {
    this->m_surface->Release();
    this->m_surface = nullptr;
  }

  DDSURFACEDESC2 description{};
  Describe(description, *this->m_owner, this->m_width, this->m_height);
  return SUCCEEDED(this->m_owner->draw->CreateSurface(&description, &this->m_surface, nullptr));
}

// OFFSET: 0x00543370
// FUNCTION: fn_01802
SurfaceLock CSurfaceDX7::Lock() {
  SurfaceLock output{};

  if (!this->m_surface) {
    return output;
  }

  DDSURFACEDESC2 description{};

  if (FAILED(this->m_surface->Lock(nullptr, &description, DDLOCK_WAIT, nullptr))) {
    return output;
  }

  output.success = true;
  output.pixels = description.lpSurface;
  output.pitch = description.lPitch;
  output.width = description.dwWidth;
  output.height = description.dwHeight;
  output.bitsPerPixel = description.ddpfPixelFormat.dwRGBBitCount;
  return output;
}

// OFFSET: 0x00543710
// FUNCTION: fn_01804
void CSurfaceDX7::Unlock() {
  if (this->m_surface) {
    this->m_surface->Unlock(nullptr);
  }
}

// OFFSET: 0x005432A0
// FUNCTION: fn_01791
bool CSurfaceDX7::GetDC(HDC* output) {
  if (!this->m_surface) {
    return false;
  }

  return SUCCEEDED(this->m_surface->GetDC(output));
}

// OFFSET: 0x00543400
// FUNCTION: fn_01803
void CSurfaceDX7::ReleaseDC(HDC dc) {
  if (this->m_surface) {
    this->m_surface->ReleaseDC(dc);
  }
}

// OFFSET: 0x00543420
// FUNCTION: fn_48482
bool CSurfaceDX7::SaveJpeg(std::string filename) {
  const SurfaceLock lock = this->Lock();

  if (!lock.success) {
    return false;
  }

  auto* pixels = new unsigned char[this->m_width * this->m_height * 3];
  const DeviceOwnerDX7* owner = this->m_owner;
  const DWORD redMask = owner->redMask;
  const DWORD greenMask = owner->greenMask;
  const DWORD blueMask = owner->blueMask;
  const DWORD redShift = owner->red.shift;
  const DWORD greenShift = owner->green.shift;
  const DWORD blueShift = owner->blue.shift;
  const DWORD redExpansion = owner->red.expansion;
  const DWORD greenExpansion = owner->green.expansion;
  const DWORD blueExpansion = owner->blue.expansion;

  for (int y = this->m_height - 1; y >= 0; --y) {
    const unsigned char* source = static_cast<const unsigned char*>(lock.pixels) + lock.pitch * y;
    unsigned char* destination = &pixels[this->m_width * y * 3];

    if (lock.bitsPerPixel == 16) {
      for (std::uint32_t x = 0; x < this->m_width; ++x) {
        const DWORD pixel = reinterpret_cast<const std::uint16_t*>(source)[x];
        const DWORD red = ((pixel & redMask) >> redShift) << redExpansion;
        const DWORD green = ((pixel & greenMask) >> greenShift) << greenExpansion;
        const DWORD blue = ((pixel & blueMask) >> blueShift) << blueExpansion;
        destination[x * 3 + 0] = static_cast<unsigned char>(blue);
        destination[x * 3 + 1] = static_cast<unsigned char>(green);
        destination[x * 3 + 2] = static_cast<unsigned char>(red);
      }
    } else {
      for (std::uint32_t x = 0; x < this->m_width; ++x) {
        std::memcpy(&destination[x * 3], &source[x * 4], 3);
      }
    }
  }

  this->Unlock();
  IJL15Properties properties;
  std::memset(&properties, 0, sizeof(properties));

  if (ijlInit(&properties) != 0) {
    return false;
  }

  properties.dibWidth = this->m_width;
  properties.dibHeight = this->m_height;
  properties.dibBytes = pixels;
  properties.dibPadding = ((3 * this->m_width + 3) & ~3) - 3 * this->m_width;
  properties.dibChannels = 3;
  properties.dibColor = 2;
  properties.jpegFile = filename.c_str();
  properties.jpegWidth = this->m_width;
  properties.jpegHeight = this->m_height;

  if (ijlWrite(&properties, 8) != 0) {
    delete[] pixels;
    return false;
  }

  delete[] pixels;
  return true;
}

// OFFSET: 0x00543730
// FUNCTION: fn_01805
void CSurfaceDX7::Upload(int x, int y, int width, int height, const std::uint32_t* pixels, int, int sourceWidth) {
  if (!this->m_surface || !width || !height) {
    return;
  }

  const unsigned stride = sourceWidth ? sourceWidth : width;
  RECT rectangle{x, y, x + width, y + height};
  DDSURFACEDESC2 description = {sizeof(description)};

  if (FAILED(this->m_surface->Lock(&rectangle, &description, DDLOCK_WAIT | DDLOCK_WRITEONLY, nullptr))) {
    return;
  }

  constexpr std::uint32_t rgbColorMask = 0xFFFFFFu;
  constexpr std::uint32_t transparentMagentaRgb = 0xFF00FFu;
  const std::uint16_t transparent = this->m_owner->PackColor(255, 0, 255);

  if (description.ddpfPixelFormat.dwRGBBitCount == 16) {
    auto* line = static_cast<unsigned char*>(description.lpSurface);
    for (int row = 0; row < height; ++row) {
      auto* output = reinterpret_cast<std::uint16_t*>(line);
      for (int column = 0; column < width; ++column) {
        const std::uint32_t color = pixels[column];
        const std::uint16_t value = this->m_owner->PackColor((color >> 16) & 255, (color >> 8) & 255, color & 255);
        if (value != transparent) {
          output[column] = value;
        }
      }
      line += description.lPitch;
      pixels += stride;
    }
  } else {
    auto* line = static_cast<unsigned char*>(description.lpSurface);
    for (int row = 0; row < height; ++row) {
      auto* output = reinterpret_cast<std::uint32_t*>(line);
      for (int column = 0; column < width; ++column) {
        if ((pixels[column] & rgbColorMask) != transparentMagentaRgb) {
          output[column] = pixels[column];
        }
      }
      line += description.lPitch;
      pixels += stride;
    }
  }

  this->m_surface->Unlock(nullptr);
}

// OFFSET: 0x00542F70
// FUNCTION: fn_01783
void CSurfaceDX7::Fill(const RECT* rectangle, std::uint32_t color) {
  if (this->m_surface) {
    DDBLTFX effects;
    effects.dwSize = sizeof(effects);

    effects.dwFillColor = this->m_owner->PackColor(color & 255, (color >> 8) & 255, (color >> 16) & 255);
    this->m_surface->Blt(const_cast<RECT*>(rectangle), nullptr, nullptr, DDBLT_COLORFILL | DDBLT_WAIT, &effects);
  }
}

// OFFSET: 0x005430F0
// FUNCTION: fn_01785
void CSurfaceDX7::Draw(int x, int y, int width, int height, std::uint32_t) {
  RECT source{0, 0, width, height};
  if (x + width > static_cast<int>(this->m_owner->width)) {
    source.right = this->m_owner->width - x;
  }
  if (y + height > static_cast<int>(this->m_owner->height)) {
    source.bottom = this->m_owner->height - y;
  }
  if (x < 0) {
    source.left -= x;
    x = 0;
  }
  if (y < 0) {
    source.top = -y;
    y = 0;
  }
  if (source.right > source.left && source.bottom > source.top) {
    this->m_owner->renderTarget->BltFast(x, y, this->m_surface, &source, DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT);
  }
}

// OFFSET: 0x005431C0
// FUNCTION: fn_01786
void CSurfaceDX7::Stretch(int, int, int width, int height) {
  RECT destination{0, 0, width, height};
  this->m_owner->renderTarget->Blt(&destination, this->m_surface, nullptr, DDBLT_WAIT, nullptr);
}

// OFFSET: 0x00543270
// FUNCTION: fn_01788
DWORD DeviceOwnerDX7::BlueMask() {
  return this->blueMask;
}

// OFFSET: 0x00543280
// FUNCTION: fn_01789
DWORD DeviceOwnerDX7::BlueExpansion() {
  return this->blue.expansion;
}

// OFFSET: 0x00543290
// FUNCTION: fn_01790
DWORD DeviceOwnerDX7::BlueShift() {
  return this->blue.shift;
}

// OFFSET: 0x005432D0
// FUNCTION: fn_01792
IDirectDraw7* DeviceOwnerDX7::DirectDraw() {
  return this->draw;
}

// OFFSET: 0x005432E0
// FUNCTION: fn_01793
DWORD DeviceOwnerDX7::GreenMask() {
  return this->greenMask;
}

// OFFSET: 0x005432F0
// FUNCTION: fn_01794
DWORD DeviceOwnerDX7::GreenExpansion() {
  return this->green.expansion;
}

// OFFSET: 0x00543300
// FUNCTION: fn_01795
DWORD DeviceOwnerDX7::GreenShift() {
  return this->green.shift;
}

// OFFSET: 0x00543320
// FUNCTION: fn_01797
DWORD DeviceOwnerDX7::RedMask() {
  return this->redMask;
}

// OFFSET: 0x00543330
// FUNCTION: fn_01798
DWORD DeviceOwnerDX7::RedExpansion() {
  return this->red.expansion;
}

// OFFSET: 0x00543340
// FUNCTION: fn_01799
DWORD DeviceOwnerDX7::RedShift() {
  return this->red.shift;
}

// OFFSET: 0x00543350
// FUNCTION: fn_01800
IDirectDrawSurface7* DeviceOwnerDX7::RenderTarget() {
  return this->renderTarget;
}

// OFFSET: 0x00542D60
// FUNCTION: fn_01778
CSurfaceWallpaperDX7::CSurfaceWallpaperDX7(DeviceOwnerDX7& owner, int width, int height) : CSurfaceDX7(owner, width, height) {
}

// OFFSET: 0x00543990
// FUNCTION: fn_01806
void CSurfaceWallpaperDX7::Upload(int, int, int width, int height, const std::uint32_t* pixels, int, int) {
  CSurfaceDX7 temporarySurface(*this->m_owner, width, height);
  temporarySurface.Upload(0, 0, width, height, pixels, 0, 0);
  this->m_surface->Blt(nullptr, temporarySurface.m_surface, nullptr, DDBLT_WAIT, nullptr);
}
