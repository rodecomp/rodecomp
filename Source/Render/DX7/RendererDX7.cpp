#include "Render/DX7/RendererDX7.h"

#include <timeapi.h>

// OFFSET: 0x005599E0
// FUNCTION: fn_49340
// OFFSET: 0x00559A30
// FUNCTION: fn_02069
CRendererDX7::~CRendererDX7() {
}

// OFFSET: 0x0055FAA0
// FUNCTION: fn_45908
void CRendererDX7::ResetFrameRate() {
  this->samples = 0;
  this->time = timeGetTime();
  this->rate = 0;
}

// OFFSET: 0x00559420
// FUNCTION: fn_02065
CRendererDX7::CRendererDX7() {
  this->frame = 0;
  this->ResetFrameRate();
  this->boundTexture = nullptr;
  this->boundLightmap = nullptr;
  this->fog.enabled = 0;
  this->fog.supported = 0;
  this->unknown_004C = 0;

  constexpr std::size_t initialQueueCapacity = 1000;
  if (this->lightmappedFirst.capacity() < initialQueueCapacity) {
    this->lightmappedFirst.reserve(initialQueueCapacity);
  }
  if (this->opaqueQueue.capacity() < initialQueueCapacity) {
    this->opaqueQueue.reserve(initialQueueCapacity);
  }
  if (this->preOpaqueQueue.capacity() < initialQueueCapacity) {
    this->preOpaqueQueue.reserve(initialQueueCapacity);
  }
  if (this->postOpaqueQueue.capacity() < initialQueueCapacity) {
    this->postOpaqueQueue.reserve(initialQueueCapacity);
  }
  if (this->depthSortedAlphaQueue.capacity() < initialQueueCapacity) {
    this->depthSortedAlphaQueue.reserve(initialQueueCapacity);
  }
  if (this->alphaTestedQueue.capacity() < initialQueueCapacity) {
    this->alphaTestedQueue.reserve(initialQueueCapacity);
  }
  if (this->noDepthAlphaQueue.capacity() < initialQueueCapacity) {
    this->noDepthAlphaQueue.reserve(initialQueueCapacity);
  }
  if (this->alphaQueue.capacity() < initialQueueCapacity) {
    this->alphaQueue.reserve(initialQueueCapacity);
  }
  if (this->secondaryOpaqueQueue.capacity() < initialQueueCapacity) {
    this->secondaryOpaqueQueue.reserve(initialQueueCapacity);
  }
  if (this->secondaryAlphaQueue.capacity() < initialQueueCapacity) {
    this->secondaryAlphaQueue.reserve(initialQueueCapacity);
  }
  if (this->depthSortedAdditiveQueue.capacity() < initialQueueCapacity) {
    this->depthSortedAdditiveQueue.reserve(initialQueueCapacity);
  }
  if (this->additiveQueue.capacity() < initialQueueCapacity) {
    this->additiveQueue.reserve(initialQueueCapacity);
  }
  if (this->noDepthAdditiveQueue.capacity() < initialQueueCapacity) {
    this->noDepthAdditiveQueue.reserve(initialQueueCapacity);
  }
  if (this->customBlendQueue.capacity() < initialQueueCapacity) {
    this->customBlendQueue.reserve(initialQueueCapacity);
  }
  if (this->lightmappedSecond.capacity() < initialQueueCapacity) {
    this->lightmappedSecond.reserve(initialQueueCapacity);
  }
  if (this->topmostCustomBlendQueue.capacity() < initialQueueCapacity) {
    this->topmostCustomBlendQueue.reserve(initialQueueCapacity);
  }
  if (this->topmostAlphaQueue.capacity() < initialQueueCapacity) {
    this->topmostAlphaQueue.reserve(initialQueueCapacity);
  }
  if (this->highAlphaRefQueue.capacity() < initialQueueCapacity) {
    this->highAlphaRefQueue.reserve(initialQueueCapacity);
  }
  if (this->auxiliaryQueue.capacity() < initialQueueCapacity) {
    this->auxiliaryQueue.reserve(initialQueueCapacity);
  }
  this->twoPass = 0;
  if (this->noDepthCustomBlendQueue.capacity() < initialQueueCapacity) {
    this->noDepthCustomBlendQueue.reserve(initialQueueCapacity);
  }
}

// OFFSET: 0x0055EC00
// FUNCTION: fn_02113
void CRendererDX7::SetClearColor(unsigned color) {
  this->clearColor = color;
}

// OFFSET: 0x0055ED40
// FUNCTION: fn_02115
void CRendererDX7::SetCamera(const float* eye, const float* target, const float* up) {
}

// OFFSET: 0x0055F690
// FUNCTION: fn_02117
void CRendererDX7::SetTextureFormat(unsigned format) {
  this->textureFormat = format;
}
