#ifndef RAGNAROK_SOURCE_RENDER_RENDERER_H
#define RAGNAROK_SOURCE_RENDER_RENDERER_H

#include "Render/Primitives/LightmappedPrimitive.h"
#include "Render/Primitives/RenderCommandPool.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Primitives/RenderVertexPool.h"
#include "Render/RendererBackBuffer.h"
#include "Render/DX9/RendererFogDX9.h"
#include "Render/Projection/RendererViewport.h"
#include "Render/Textures/SpriteAtlas.h"

#include <string>
#include <new>

class CRenderSystemBase;
class CBitmapRes;

class CRenderer {
public:
  CRenderer();
  virtual ~CRenderer();
  virtual void SetCamera(const float* eye, const float* target, const float* up) = 0;
  virtual void SetLighting(const float* direction, const float* diffuse, const float* ambient) = 0;
  virtual void SetClearColor(unsigned color) = 0;
  virtual void SetFog(int enabled) = 0;
  virtual void ClearDepth(int clearColor) = 0;
  virtual void ClearWorld() = 0;
  virtual bool Draw() = 0;
  virtual void Present(bool option) = 0;
  virtual float FPS() const = 0;
  virtual void CaptureBackBuffer() = 0;
  virtual void RestoreBackBuffer() = 0;
  virtual void DrawAuxiliaryPrimitive(LightmappedCommand* primitive) = 0;
  virtual void DrawLightmappedPrimitive(LightmappedPrimitive* primitive) = 0;
  virtual void DrawPrimitive(RenderCommand* primitive) = 0;
  virtual bool RenderToTexture(int width, int height, const std::list<RenderCommand*>& primitives, CTexture*& texture) = 0;
  virtual int SaveBitmap(const char* filename, CBitmapRes* overlay) = 0;
  virtual int SaveJpeg(const char* filename, CBitmapRes* overlay) = 0;
  virtual void CleanupTextures() = 0;
  virtual bool SaveLogo(std::string filename) = 0;
  virtual int LockBackBuffer() = 0;
  virtual void UnlockBackBuffer() = 0;
  void SetSize(int width, int height);
  void Project(const float* position, const float* matrix, RenderVertex& output) const;
  void Project(const float* position, const float* matrix, LightmappedVertex& output) const;
  void Ray(int x, int y, const float* origin, const float* matrix, float* output) const;
  RenderCommand* AcquireCommand();
  RenderPrimitive* AcquirePrimitive();
  float* ProjectViewport(const float* position, const float* matrix, float* x, float* y, float* reciprocalDepth);
  float* ProjectViewportCentered(const float* position, const float* matrix, float* x, float* y, float* reciprocalDepth, float width, float height);
  float ScaleDistance(float distance) const;
  float UiScaleX() const;
  float UiScaleY() const;
  std::uint32_t BlendColor(std::uint32_t base, std::uint32_t overlay);
  void Submit(RenderCommand* primitive, int flags);
  void SubmitTriangle(RenderTriangle& triangle, int flags);
  void SubmitAuxiliaryPrimitive(LightmappedCommand* primitive);
  void DrawBattleFieldIcon();
  void DrawHourlyBanner();
  void DrawOverlays();
  void ClearFrame();
  void ReserveQueues(unsigned count);
  void ClearQueues();
  SIZE MeasureText(const char* text, int length, int family, int height, unsigned char bold);
  int DrawBackBufferText(int x, int y, const char* text, COLORREF color);
  /* 0004 */ RendererViewport viewport;
  /* 0038 */ unsigned frame;
  /* 003C */ float viewDirectionX;
  /* 0040 */ float viewDirectionY;
  /* 0044 */ float viewDirectionZ;
  /* 0048 */ unsigned char twoPass;
  /* 0049 */ unsigned char padding_0049[3];
  /* 004C */ int unknown_004C;
  /* 0050 */ RenderCommandPool commands;
  /* 0070 */ RenderPrimitivePool primitives;
  /* 0090 */ LightmappedPrimitivePool lightmapped;
  /* 00B0 */ RenderVertexPool vertices;
  /* 00C0 */ SpriteAtlas atlas;
  /* 0150 */ RendererFogDX9 fog;
  /* 015C */ std::vector<RenderCommand*> opaqueQueue;
  /* 0168 */ std::vector<RenderCommand*> preOpaqueQueue;
  /* 0174 */ std::vector<RenderCommand*> postOpaqueQueue;
  /* 0180 */ std::vector<DepthPrimitive> depthSortedAlphaQueue;
  /* 018C */ std::vector<DepthPrimitive> alphaTestedQueue;
  /* 0198 */ std::vector<DepthPrimitive> noDepthAlphaQueue;
  /* 01A4 */ std::vector<DepthPrimitive> alphaQueue;
  /* 01B0 */ std::vector<RenderCommand*> secondaryOpaqueQueue;
  /* 01BC */ std::vector<DepthPrimitive> secondaryAlphaQueue;
  /* 01C8 */ std::vector<DepthPrimitive> depthSortedAdditiveQueue;
  /* 01D4 */ std::vector<DepthPrimitive> additiveQueue;
  /* 01E0 */ std::vector<DepthPrimitive> noDepthAdditiveQueue;
  /* 01EC */ std::vector<RenderCommand*> customBlendQueue;
  /* 01F8 */ std::vector<LightmappedPrimitive*> lightmappedFirst;
  /* 0204 */ std::vector<LightmappedPrimitive*> lightmappedSecond;
  /* 0210 */ std::vector<RenderCommand*> topmostCustomBlendQueue;
  /* 021C */ std::vector<DepthPrimitive> topmostAlphaQueue;
  /* 0228 */ std::vector<DepthPrimitive> highAlphaRefQueue;
  /* 0234 */ std::vector<DepthPrimitive> noDepthCustomBlendQueue;
  /* 0240 */ std::vector<LightmappedCommand*> auxiliaryQueue;
  /* 024C */ unsigned textureFormat;
  /* 0250 */ RendererBackBuffer backBuffer;

  CRenderer(const CRenderer&) = delete;
  CRenderer& operator=(const CRenderer&) = delete;
};

extern CRenderer* g_renderer;

// OFFSET: 0x0090AED0
// FUNCTION: fn_12418
inline int ScaleByScreenHeight(int value) {
  return g_renderer->viewport.height * value / 480;
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CRenderer) == 0x25C);
static_assert(offsetof(CRenderer, padding_0049) == 0x0049);
static_assert(offsetof(CRenderer, commands) == 0x0050);
static_assert(offsetof(CRenderer, primitives) == 0x0070);
static_assert(offsetof(CRenderer, lightmapped) == 0x0090);
static_assert(offsetof(CRenderer, vertices) == 0x00B0);
static_assert(offsetof(CRenderer, atlas) == 0x00C0);
static_assert(offsetof(CRenderer, fog) == 0x0150);
static_assert(offsetof(CRenderer, opaqueQueue) == 0x015C);
static_assert(offsetof(CRenderer, lightmappedFirst) == 0x01F8);
static_assert(offsetof(CRenderer, auxiliaryQueue) == 0x0240);
static_assert(offsetof(CRenderer, backBuffer) == 0x0250);
#endif

// INLINED
inline void CRenderer::ReserveQueues(unsigned count) {
  this->lightmappedFirst.reserve(count);
  this->opaqueQueue.reserve(count);
  this->preOpaqueQueue.reserve(count);
  this->postOpaqueQueue.reserve(count);
  this->depthSortedAlphaQueue.reserve(count);
  this->alphaTestedQueue.reserve(count);
  this->noDepthAlphaQueue.reserve(count);
  this->alphaQueue.reserve(count);
  this->secondaryOpaqueQueue.reserve(count);
  this->secondaryAlphaQueue.reserve(count);
  this->depthSortedAdditiveQueue.reserve(count);
  this->additiveQueue.reserve(count);
  this->noDepthAdditiveQueue.reserve(count);
  this->customBlendQueue.reserve(count);
  this->lightmappedSecond.reserve(count);
  this->topmostCustomBlendQueue.reserve(count);
  this->topmostAlphaQueue.reserve(count);
  this->highAlphaRefQueue.reserve(count);
  this->noDepthCustomBlendQueue.reserve(count);
  this->auxiliaryQueue.reserve(count);
}

// INLINED
inline void CRenderer::ClearQueues() {
  this->opaqueQueue.clear();
  this->preOpaqueQueue.clear();
  this->postOpaqueQueue.clear();
  this->depthSortedAlphaQueue.clear();
  this->alphaTestedQueue.clear();
  this->noDepthAlphaQueue.clear();
  this->alphaQueue.clear();
  this->secondaryOpaqueQueue.clear();
  this->secondaryAlphaQueue.clear();
  this->depthSortedAdditiveQueue.clear();
  this->additiveQueue.clear();
  this->noDepthAdditiveQueue.clear();
  this->customBlendQueue.clear();
  this->lightmappedFirst.clear();
  this->lightmappedSecond.clear();
  this->topmostCustomBlendQueue.clear();
  this->topmostAlphaQueue.clear();
  this->highAlphaRefQueue.clear();
  this->noDepthCustomBlendQueue.clear();
  this->auxiliaryQueue.clear();
}

// OFFSET: 0x00CA63D0
// FUNCTION: fn_20958
inline RenderCommand* CRenderer::AcquireCommand() {
  return this->commands.Acquire();
}

#endif
