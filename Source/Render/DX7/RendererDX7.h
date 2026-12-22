#ifndef RAGNAROK_SOURCE_RENDER_DX7_RENDERERDX7_H
#define RAGNAROK_SOURCE_RENDER_DX7_RENDERERDX7_H

#include "Render/Renderer.h"

#include <list>
#include <string>

class CTextureDX7;
class ResourceMgr;
struct IDirect3DDevice7;

class CRendererDX7 : public CRenderer {
public:
  CRendererDX7();
  ~CRendererDX7() override;

  /* 025C */ unsigned samples;
  /* 0260 */ unsigned time;
  /* 0264 */ unsigned rate;
  /* 0268 */ CTextureDX7* boundTexture;
  /* 026C */ CTextureDX7* boundLightmap;
  /* 0270 */ unsigned clearColor;
  /* 0274 */ IDirect3DDevice7* device;
  /* 0278 */ unsigned char padding_0278[4];
  /* 027C */ unsigned screenWidth;
  /* 0280 */ unsigned screenHeight;

  void SetCamera(const float* eye, const float* target, const float* up) override;
  void SetClearColor(unsigned color) override;
  void SetFog(int enabled) override;
  bool Draw() override;
  int LockBackBuffer() override;
  void UnlockBackBuffer() override;

  void SetTextureFormat(unsigned format);
  void SetLighting(const float* direction, const float* diffuse, const float* ambient);
  void ClearDepth(int clearColor);
  void ClearWorld() override;
  void DrawPrimitive(RenderCommand* primitive);
  void DrawLightmappedPrimitive(LightmappedPrimitive* primitive);
  void SetTextureMode(int mode);
  bool RenderToTexture(int width, int height, const std::list<RenderCommand*>& primitives, CTexture*& texture);
  int SaveBitmap(const char* filename, CBitmapRes* overlay) override;
  int SaveJpeg(const char* filename, CBitmapRes* overlay) override;
  bool SaveLogo(std::string filename) override;
  void SetTexture(unsigned stage, CTextureDX7* texture);
  void Present(bool option) override;
  float FPS() const override;
  void ResetFrameRate();
  void CaptureBackBuffer() override;
  void RestoreBackBuffer() override;
  void DrawAuxiliaryPrimitive(LightmappedCommand* primitive) override;
  void CleanupTextures() override;
  void DrawDepthSortedQueue();
  void DrawAlphaQueues();
  void DrawOpaqueQueues();
  void DrawGroundBaseQueue();
  void DrawAuxiliaryQueue();
  void ApplyFog();
  void DrawTopmostQueue();
  void DrawTopmostCustomBlendQueue();
  void DrawHighAlphaRefQueue();
  void DrawNoDepthCustomBlendQueue();
  void DrawNoDepthAlphaQueue();
  void DrawAlphaQueue();
  void DrawDepthSortedAdditiveQueue();
  void DrawAdditiveQueue();
  void DrawNoDepthAdditiveQueue();
  void DrawPostOpaqueQueue();
  void DrawLightmappedQueue();
  void DrawCustomBlendQueue();
  void FlushRenderList();
  void BindTexture(CTextureDX7* texture);
  void BindLightmap(CTextureDX7* lightmap);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CRendererDX7) == 0x284);
static_assert(offsetof(CRendererDX7, clearColor) == 0x0270);
static_assert(offsetof(CRendererDX7, boundTexture) == 0x0268);
static_assert(offsetof(CRendererDX7, boundLightmap) == 0x026C);
static_assert(offsetof(CRendererDX7, device) == 0x0274);
static_assert(offsetof(CRendererDX7, screenWidth) == 0x027C);
static_assert(offsetof(CRendererDX7, screenHeight) == 0x0280);
#endif

#endif
