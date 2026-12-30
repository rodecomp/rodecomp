#ifndef RAGNAROK_SOURCE_RENDER_RENDERSYSTEMBASE_H
#define RAGNAROK_SOURCE_RENDER_RENDERSYSTEMBASE_H

#include <memory>
#include <windows.h>

class CRenderer;
class CSurface;
class CTexture;

class CRenderSystemBase {
public:
  // INLINED
  virtual ~CRenderSystemBase() {}
  virtual std::int32_t Backend() = 0;
  virtual HRESULT Initialize(HWND window) = 0;
  virtual HRESULT Close() = 0;
  virtual bool IsFullscreen() = 0;
  virtual std::uint32_t Width() = 0;
  virtual std::uint32_t Height() = 0;
  virtual CRenderer* CreateRenderer() = 0;
  virtual void DestroyRenderer(CRenderer* renderer) = 0;
  virtual CSurface* CreateSurface(std::uint32_t width, std::uint32_t height) = 0;
  virtual CTexture* CreateTexture(std::uint32_t width, std::uint32_t height, std::int32_t format, bool option1, bool option2) = 0;
  virtual CSurface* CreateWallpaperSurface(std::uint32_t width, std::uint32_t height) = 0;
  virtual CTexture* DefaultTexture() = 0;
  virtual std::shared_ptr<CSurface> BackBufferSurface() = 0;
  virtual void UpdateMipmapFiltering() = 0;
  virtual void PrepareErrorDialog() = 0;
  virtual void EvictManagedTextures() = 0;
  virtual HRESULT RestoreAfterActivation() = 0;
  virtual HRESULT Present(bool option) = 0;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CRenderSystemBase) == 4);
#endif

#endif
