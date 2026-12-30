#include "Render/Renderer.h"

// OFFSET: 0x00559C50
// FUNCTION: fn_02072
void CRenderer::SubmitMultiTexturePrimitive(LightmappedCommand* primitive) {
  primitive->ApplyFogFactor();
  this->multiTextureQueue.push_back(primitive);
}

// INLINED
void SubmitAuxiliaryPrimitive(CRenderer& renderer, LightmappedCommand* primitive, const float& depthStart, const float& depthEnd, int reserved) {
  renderer.SubmitMultiTexturePrimitive(primitive);
}
