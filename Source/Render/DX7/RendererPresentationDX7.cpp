#include "Render/DeviceContext/DCSurface.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Render/DX7/DeviceOwnerDX7.h"
#include "Render/RendererBackBuffer.h"
#include "Render/DX7/RendererDX7.h"
#include "Render/Text/TextContext.h"
#include <cstdio>
#include <cstring>
#include <windows.h>
#include <timeapi.h>
#include <utility>

// OFFSET: 0x0055B000
// FUNCTION: fn_02087
void CRendererDX7::Present(bool option) {
  ++this->frame;
  const unsigned elapsed = GetTickCount() - this->time;

  if (static_cast<float>(elapsed) >= 1000.0f) {
    this->time = GetTickCount();
    this->rate = this->samples;
    this->samples = 0;
  } else {
    ++this->samples;
  }

  DeviceOwnerDX7* owner = g_deviceOwnerDX7;
  if (owner && owner->RestoreLostSurfaces() == TRUE) {
    return;
  }

  if (this->LockBackBuffer()) {
    this->UnlockBackBuffer();
  }

  owner = g_deviceOwnerDX7;
  if (owner) {
    const HRESULT result = owner->Present(option);
    if (FAILED(result) && result == DDERR_SURFACELOST) {
      owner = g_deviceOwnerDX7;
      if (owner) {
        owner->MarkSurfacesLost();
      }
    }
  }
}

// OFFSET: 0x0055D0F0
// FUNCTION: fn_02096
float CRendererDX7::FPS() const {
  return static_cast<float>(this->rate);
}

// OFFSET: 0x0055F8F0
// FUNCTION: fn_02120
void CRendererDX7::CleanupTextures() {
  const unsigned previous = this->time;
  const unsigned elapsed = timeGetTime() - previous;
  const unsigned count = this->samples;
  const float measured = (static_cast<float>(count) * 1000.0f) / static_cast<float>(elapsed);

  if (elapsed > 1000 && !(count & 1)) {
    this->samples = count >> 1;
    this->time = previous + (elapsed >> 1);
  }

  char text[128];
  std::sprintf(text, "%.01f fps", static_cast<double>(measured));
  const int y = this->viewport.height - 14;
  const int x = this->viewport.width - 40;
  CDCSurface drawing(GetRenderSystemHolder()->BackBufferSurface());
  TextContext context(drawing);
  context.SetFont(0, 12, 0, 0);
  SetTextColor(context.Dc(), 0xFFFF);
  TextOutA(context.Dc(), x, y, text, static_cast<int>(std::strlen(text)));
}

// OFFSET: 0x0055FAD0
// FUNCTION: fn_02121
int CRenderer::DrawBackBufferText(int x, int y, const char* text, COLORREF color) {
  CDCSurface surface(GetRenderSystemHolder()->BackBufferSurface());
  TextContext context(surface);
  context.SetFont(0, 12, 0, 0);
  SetTextColor(context.Dc(), color);
  TextOutA(context.Dc(), x, y, text, static_cast<int>(std::strlen(text)));
  return 0;
}

// OFFSET: 0x0055D200
// FUNCTION: fn_51697
SIZE CRenderer::MeasureText(const char* text, int length, int family, int height, unsigned char bold) {
  if (!text) {
    return SIZE{};
  }

  if (!length) {
    length = static_cast<int>(std::strlen(text));
    if (!length) {
      return SIZE{};
    }
  }

  CDCSurface surface(GetRenderSystemHolder()->BackBufferSurface());
  TextContext context(surface);
  context.SetFont(family, height, bold, 0);
  SIZE size;
  context.Measure(text, length, &size);
  return size;
}

// OFFSET: 0x005715E0
// FUNCTION: fn_02449
CTexture* TextureCache::Upload(int width, int height, const std::uint32_t* pixels, int format, int option, bool fullSize, bool dynamic, bool renderTarget) {
  int outputWidth;
  int outputHeight;

  if (fullSize == true) {
    outputWidth = width;
    outputHeight = height;
  } else {
    outputWidth = width / g_textureReduction;
    outputHeight = height / g_textureReduction;
  }

  CTexture* texture = GetRenderSystemHolder()->CreateTexture(outputWidth, outputHeight, format, dynamic, renderTarget);
  if (texture) {
    texture->Upload(0, 0, width, height, pixels, option, 0);
    texture->fullSize = fullSize;
  }

  return texture;
}
