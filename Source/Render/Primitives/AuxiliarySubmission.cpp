#include "Render/Primitives/AuxiliarySubmission.h"
#include "Render/Renderer.h"
#include "Render/Primitives/DepthAlpha.h"

// OFFSET: 0x00559C50
// FUNCTION: fn_02072
void CRenderer::SubmitAuxiliaryPrimitive(LightmappedCommand* primitive) {
  primitive->ApplyAuxiliaryDepthAlpha();
  this->auxiliaryQueue.push_back(primitive);
}

// INLINED
void SubmitAuxiliaryPrimitive(CRenderer& renderer, LightmappedCommand* primitive, const float& depthStart, const float& depthEnd, int reserved) {
  renderer.SubmitAuxiliaryPrimitive(primitive);
}
