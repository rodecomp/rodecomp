#ifndef RAGNAROK_SOURCE_RENDER_DX9_RENDERERDX9_H
#define RAGNAROK_SOURCE_RENDER_DX9_RENDERERDX9_H

#include "Render/Renderer.h"
#include <list>
#include <vector>
#include "Render/DX9/TextureDX9.h"

class DeviceOwnerDX9;

class CRendererDX9 : public CRenderer {
public:
  explicit CRendererDX9(DeviceOwnerDX9& device);
  ~CRendererDX9() override;
  void SetCamera(const float* eye, const float* target, const float* up) override;
  void SetLighting(const float* direction, const float* diffuse, const float* ambient) override;
  void SetClearColor(unsigned color) override;
  void SetFog(int enabled) override;
  void ClearDepth(int clearColor) override;
  void ClearWorld() override;
  bool Draw() override;
  void Present(bool option) override;
  float FPS() const override;
  void CaptureBackBuffer() override;
  void RestoreBackBuffer() override;
  void DrawAuxiliaryPrimitive(LightmappedCommand* primitive) override;
  void DrawLightmappedPrimitive(LightmappedPrimitive* primitive) override;
  void DrawPrimitive(RenderCommand* primitive) override;
  bool RenderToTexture(int width, int height, const std::list<RenderCommand*>& primitives, CTexture*& texture) override;
  int SaveBitmap(const char* filename, CBitmapRes* overlay) override;
  int SaveJpeg(const char* filename, CBitmapRes* overlay) override;
  void CleanupTextures() override;
  bool SaveLogo(std::string filename) override;
  int LockBackBuffer() override;
  void UnlockBackBuffer() override;

  void SetTextureMode(int mode);
  void SetTexture(UINT stage, CTextureDX9* texture);
  void UpdateFPS();
  void DrawDepthQueue(bool sort, std::vector<DepthPrimitive>& queue);
  void DrawNoDepthCustomBlendQueue();
  void DrawDepthSortedAlphaQueue();
  void DrawNoDepthAlphaQueue();
  void DrawHighAlphaRefQueue();
  void DrawDepthSortedAdditiveQueue();
  void DrawAdditiveQueue();
  void DrawNoDepthAdditiveQueue();
  void DrawTopmostAlphaQueue();
  void DrawTopmostCustomBlendQueue();
  void DrawCustomBlendQueue();
  void DrawBlendCommand(RenderCommand* const& command);
  void DrawOpaqueQueues();
  void DrawGroundQueues();
  void DrawAlphaQueues();
  void DrawAuxiliaryQueue();
  void DrawBaseQueue();
  void DrawLightmapOverlayQueue();
  void DrawLightmappedQueue();
  void DrawQueues();
  void ApplyFog();
  bool SaveScreenshot(const char* filename, int format, CTexture* overlay, const tagRECT* rectangle);
  using CRenderer::Submit;
  void Submit(LightmappedPrimitive* command, int queue);

  /* 025C */ DeviceOwnerDX9* device;
  /* 0260 */ IDirect3DDevice9* nativeDevice;
  /* 0264 */ unsigned clearColor;
  /* 0268 */ unsigned lastTick;
  /* 026C */ unsigned frames;
  /* 0270 */ float fps;

private:
  bool SaveBitmapResource(const char* filename, int format, CBitmapRes* overlay);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CRendererDX9) == 0x274);
#endif

#endif
