#include "Render/Primitives/DepthAlpha.h"
#include "Render/Primitives/LightmappedPrimitive.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Primitives/TextureQuad.h"

__declspec(noinline) std::uint32_t DepthAlpha(float reciprocalDepth);

// OFFSET: 0x0055D120
// FUNCTION: fn_45881
float DepthToRhw(float depth) {
  constexpr float farDepth = 1500.0f;
  constexpr float depthRange = 1490.0f;
  constexpr float nearFarProduct = 15000.0f;
  return (farDepth - depth * depthRange) / nearFarProduct;
}

// OFFSET: 0x0055D190
// FUNCTION: fn_02100
std::uint32_t DepthAlpha(float reciprocalDepth) {
  float value = ((1.0f / reciprocalDepth) - 10.0f) / 1490.0f;
  const float range = g_depthEnd - g_depthStart;

  if (range != 0.0f) {
    value = (value - g_depthStart) / range;
  }

  const float lower = 0.0f > value ? 0.0f : value;
  const float upper = 1.0f < lower ? 1.0f : lower;
  constexpr float maxAlpha = 255.0f;
  constexpr unsigned alphaShift = 24;
  const float alpha = (1.0f - upper) * maxAlpha;

  return static_cast<std::uint32_t>(alpha) << alphaShift;
}

// OFFSET: 0x0055D310
// FUNCTION: fn_02101
float RhwToDepth(float rhw) {
  constexpr float projectionDepthOffset = 10.0f;
  constexpr float depthScale = 1.0067114f;
  return ((1.0f / rhw - projectionDepthOffset) * depthScale) * rhw;
}
