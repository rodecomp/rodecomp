#ifndef RAGNAROK_SOURCE_RENDER_DEVICECONTEXT_RENDERSYSTEMHOLDER_H
#define RAGNAROK_SOURCE_RENDER_DEVICECONTEXT_RENDERSYSTEMHOLDER_H

#include "Client/Session/Session.h"
#include "Render/Device/RenderBackends.h"
#include "Render/RenderSystemBase.h"

#include <cstdint>
#include <memory>
#include <windows.h>

struct RenderSystemHolder {
  /* 0000 */ CRenderSystemBase* system;

  RenderSystemHolder();
  ~RenderSystemHolder() noexcept;
  CRenderer* CreateRenderer();
  CSurface* CreateSurface(std::uint32_t width, std::uint32_t height);
  CTexture* CreateTexture(std::uint32_t width, std::uint32_t height, std::int32_t format, bool dynamic, bool renderTarget);
  CSurface* CreateSurfaceOrTexture(std::uint32_t width, std::uint32_t height);
  HRESULT Close();
  void DestroyRenderer(CRenderer* renderer);
  void UpdateOption();
  void RestoreDisplayMode();
  void PrepareErrorDialog();
  std::int32_t Backend() const;
  const char* BackendName() const;
  static const char* BackendNameFor(std::int32_t backend);
  // OFFSET: 0x0056A260
  // FUNCTION: fn_46361
  static int PreferredBackend() {
    switch (g_session.DefaultRenderBackend()) {
    case RENDER_BACKEND_DX7:
      return RENDER_BACKEND_DX7;
    case RENDER_BACKEND_DX9:
      return RENDER_BACKEND_DX9;
    default:
      return RENDER_BACKEND_DX9;
    }
  }

  CTexture* BackBufferTexture() const;
  int Width() const;
  int Height() const;
  bool IsWindowed() const;
  HRESULT TestDevice() const;
  HRESULT Present(bool option) const;
  HRESULT Initialize(int backend, HWND window);
  std::shared_ptr<CSurface> BackBufferSurface() const;
};

RenderSystemHolder* GetRenderSystemHolder();

#endif
