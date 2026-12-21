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

  if (this->lightmappedFirst.capacity() < 1000) {
    this->lightmappedFirst.reserve(1000);
  }
  if (this->opaqueQueue.capacity() < 1000) {
    this->opaqueQueue.reserve(1000);
  }
  if (this->preOpaqueQueue.capacity() < 1000) {
    this->preOpaqueQueue.reserve(1000);
  }
  if (this->postOpaqueQueue.capacity() < 1000) {
    this->postOpaqueQueue.reserve(1000);
  }
  if (this->depthSortedAlphaQueue.capacity() < 1000) {
    this->depthSortedAlphaQueue.reserve(1000);
  }
  if (this->alphaTestedQueue.capacity() < 1000) {
    this->alphaTestedQueue.reserve(1000);
  }
  if (this->noDepthAlphaQueue.capacity() < 1000) {
    this->noDepthAlphaQueue.reserve(1000);
  }
  if (this->alphaQueue.capacity() < 1000) {
    this->alphaQueue.reserve(1000);
  }
  if (this->secondaryOpaqueQueue.capacity() < 1000) {
    this->secondaryOpaqueQueue.reserve(1000);
  }
  if (this->secondaryAlphaQueue.capacity() < 1000) {
    this->secondaryAlphaQueue.reserve(1000);
  }
  if (this->depthSortedAdditiveQueue.capacity() < 1000) {
    this->depthSortedAdditiveQueue.reserve(1000);
  }
  if (this->additiveQueue.capacity() < 1000) {
    this->additiveQueue.reserve(1000);
  }
  if (this->noDepthAdditiveQueue.capacity() < 1000) {
    this->noDepthAdditiveQueue.reserve(1000);
  }
  if (this->customBlendQueue.capacity() < 1000) {
    this->customBlendQueue.reserve(1000);
  }
  if (this->lightmappedSecond.capacity() < 1000) {
    this->lightmappedSecond.reserve(1000);
  }
  if (this->topmostCustomBlendQueue.capacity() < 1000) {
    this->topmostCustomBlendQueue.reserve(1000);
  }
  if (this->topmostAlphaQueue.capacity() < 1000) {
    this->topmostAlphaQueue.reserve(1000);
  }
  if (this->highAlphaRefQueue.capacity() < 1000) {
    this->highAlphaRefQueue.reserve(1000);
  }
  if (this->auxiliaryQueue.capacity() < 1000) {
    this->auxiliaryQueue.reserve(1000);
  }
  this->twoPass = 0;
  if (this->noDepthCustomBlendQueue.capacity() < 1000) {
    this->noDepthCustomBlendQueue.reserve(1000);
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
