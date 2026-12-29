#include "Render/Renderer.h"

// OFFSET: 0x00543EC0
// FUNCTION: fn_01811
RenderPrimitive* CRenderer::AcquirePrimitive() {
  return this->primitives.Acquire();
}
