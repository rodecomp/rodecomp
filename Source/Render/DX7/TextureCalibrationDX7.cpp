#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Render/DX7/DeviceOwnerDX7.h"
#include "Render/DX7/RendererFogDX7.h"
#include "Utility/Math/AffineMatrix.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/DX7/SurfaceDX7.h"
#include "Render/DX7/TextureDX7.h"
#include "Render/Projection/ScreenGeometry.h"

#include <bit>
#include <cmath>
#include <cstring>

// OFFSET: 0x0054A740
// FUNCTION: fn_45916
DWORD DeviceOwnerDX7::UnpackBlue(std::uint16_t pixel) const {
  return ((pixel & this->blueMask) >> this->blue.shift) << this->blue.expansion;
}

// OFFSET: 0x0054A770
// FUNCTION: fn_45917
DWORD DeviceOwnerDX7::UnpackGreen(std::uint16_t pixel) const {
  return ((pixel & this->greenMask) >> this->green.shift) << this->green.expansion;
}

// OFFSET: 0x0054A7A0
// FUNCTION: fn_45918
DWORD DeviceOwnerDX7::UnpackRed(std::uint16_t pixel) const {
  return ((pixel & this->redMask) >> this->red.shift) << this->red.expansion;
}

// OFFSET: 0x0054B040
// FUNCTION: fn_01905
bool DeviceOwnerDX7::CalibrateTextureCoordinates() {
  std::uint32_t pattern[16] = {0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0};
  CSurfaceDX7 readback(*this, this->width, this->height);
  auto& surface = readback.m_surface;
  CTextureDX7 texture(*this, 4, 4, TextureFormat::A1R5G5B5);
  texture.Upload(0, 0, 4, 4, pattern, 0, 0);
  this->device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 0);
  this->device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, 0);
  this->device->SetRenderState(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  this->device->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  this->device->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  this->device->SetTexture(0, texture.NativeSurface());
  unsigned i = 0, columns = this->width >> 2;
  unsigned rows = this->height >> 2;
  int bestScore = -1024;
  int best = 0x8080;

  while (i < 0x10000) {
    DDSURFACEDESC2 locked;
    unsigned j;
    int pixelBytes;
    this->device->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
    if (FAILED(this->device->BeginScene())) {
      return false;
    }

    for (j = 0; j < columns * rows; ++j) {
      const int sampleIndex = static_cast<int>(i + j);
      if (sampleIndex > 0xFFFF) {
        break;
      }

      int x = static_cast<int>(j % columns) * 4;
      int y = static_cast<int>(j / columns) * 4;
      float tu = static_cast<float>(sampleIndex % 256) * 0.00390625f;
      float tv = static_cast<float>(sampleIndex / 256) * 0.00390625f;
      ScreenPoint xy[2] = {ScreenPoint(static_cast<float>(x), static_cast<float>(y)), ScreenPoint(static_cast<float>(x + 4), static_cast<float>(y + 4))};
      const float textureWidth = static_cast<float>(texture.TextureWidth());
      const float textureHeight = static_cast<float>(texture.TextureHeight());
      ScreenPoint uv[2] = {
        ScreenPoint((tu + 0.0f) / textureWidth, (tv + 0.0f) / textureHeight),
        ScreenPoint((tu + 4.0f) / textureWidth, (tv + 4.0f) / textureHeight)};
      RenderVertex vertices[4] = {
        {xy[0].x, xy[0].y, 0.00001f, 0.99999f, 0xFFFFFFFF, 0xFFFFFFFF, uv[0].x, uv[0].y},
        {xy[0].x, xy[1].y, 0.00001f, 0.99999f, 0xFFFFFFFF, 0xFFFFFFFF, uv[0].x, uv[1].y},
        {xy[1].x, xy[0].y, 0.00001f, 0.99999f, 0xFFFFFFFF, 0xFFFFFFFF, uv[1].x, uv[0].y},
        {xy[1].x, xy[1].y, 0.00001f, 0.99999f, 0xFFFFFFFF, 0xFFFFFFFF, uv[1].x, uv[1].y}
      };

      this->device->DrawPrimitive(D3DPT_TRIANGLESTRIP, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, vertices, 4, 0);
    }

    this->device->EndScene();
    surface->Blt(nullptr, this->renderTarget, nullptr, DDBLT_WAIT, nullptr);
    locked.dwSize = sizeof(locked);
    ZeroMemory(&locked.dwFlags, sizeof(locked) - 4);
    if (FAILED(surface->Lock(nullptr, &locked, DDLOCK_WAIT, nullptr))) {
      return false;
    }

    pixelBytes = locked.ddpfPixelFormat.dwRGBBitCount >> 3;
    for (j = 0; j < columns * rows; ++j) {
      if (static_cast<int>(i + j) > 0xFFFF) {
        break;
      }

      int bright = 0;
      int dark = 0;
      const int column = static_cast<int>(j % columns);
      const int row = static_cast<int>(j / columns);

      for (int k = 0; k < 16; ++k) {
        int x = column * 4 + k % 4;
        int y = row * 4 + k / 4;
        DWORD pixel;
        if (pixelBytes == 2) {
          pixel = *reinterpret_cast<WORD*>(static_cast<BYTE*>(locked.lpSurface) + y * locked.lPitch + x * pixelBytes);
        } else {
          pixel = *reinterpret_cast<DWORD*>(static_cast<BYTE*>(locked.lpSurface) + y * locked.lPitch + x * pixelBytes);
        }

        if (pattern[k] != 0) {
          bright += this->UnpackRed(pixel) + this->UnpackGreen(pixel) + this->UnpackBlue(pixel);
        } else {
          dark += this->UnpackRed(pixel) + this->UnpackGreen(pixel) + this->UnpackBlue(pixel);
        }
      }

      if (bright >= 0x1680 && dark <= 0x180) {
        if (bright - dark > bestScore) {
          bestScore = bright - dark;
          best = static_cast<int>(i + j);
        }
      }
    }
    surface->Unlock(nullptr);
    i += columns * rows;
  }

  const float offsetX = static_cast<float>(best % 256) * 0.00390625f;
  const float offsetY = static_cast<float>(best / 256) * 0.00390625f;
  g_textureOffsetX = offsetX;
  g_textureOffsetY = offsetY;
  this->device->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  this->device->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  return true;
}

// OFFSET: 0x00548C30
// FUNCTION: fn_01863
HRESULT PerspectiveMatrixDX7(D3DMATRIX& matrix, float fov, float aspect, float nearPlane, float farPlane) {
  if (std::fabs(farPlane - nearPlane) < 0.01f) {
    return E_INVALIDARG;
  }
  if (std::fabs(ClientSin(fov / 2)) < 0.01f) {
    return E_INVALIDARG;
  }

  const float width = aspect * (ClientCos(fov / 2) / ClientSin(fov / 2));
  const float height = 1.0f * (ClientCos(fov / 2) / ClientSin(fov / 2));
  const float depth = farPlane / (farPlane - nearPlane);

  ZeroMemory(&matrix, sizeof(D3DMATRIX));
  matrix._11 = width;
  matrix._22 = height;
  matrix._33 = depth;
  matrix._34 = 1.0f;
  matrix._43 = -depth * nearPlane;

  return S_OK;
}

