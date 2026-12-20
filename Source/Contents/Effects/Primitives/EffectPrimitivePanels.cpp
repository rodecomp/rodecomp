#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"

// GLOBAL: gl_28559
float g_fogDepthOffset = 40.0f;

// GLOBAL: gl_28560
float g_foldingRibbonHalfWidth = 32.0f;

// GLOBAL: gl_28550
float g_effectHoverColorScale = 2.57f;

// GLOBAL: gl_28549
float g_effectHoverLowerY = -4.0f;

// GLOBAL: gl_28551
float g_effectHoverBaseAlpha = 50.0f;

// GLOBAL: gl_26018
float g_effectHoverUpperY = -0.5f;

// GLOBAL: gl_26019
float g_effectHoverAlphaScale = -100.0f;

// GLOBAL: gl_26164
float g_standingPanelHalfWidthNegative = -0.47f;

// GLOBAL: gl_28553
float g_standingPanelHalfWidthPositive = 0.47f;

// GLOBAL: gl_28554
float g_standingPanelHeightScale = -0.6f;

// GLOBAL: gl_28555
float g_standingPanelNegativeZero = -0.0f;

// INLINED
static vector3d Sum(const vector3d& left, const vector3d& right) {
  return vector3d{left.x + right.x, left.y + right.y, left.z + right.z};
}

// OFFSET: 0x00BF4630
// FUNCTION: fn_19995
void CEffectPrim::RenderFoldingRibbon(matrix& wtm) {
  ZeroVector3d vec[4];
  int rpCnt = 0;
  float base = g_ribbonNegativeTwelve;

  for (int ec = 0; ec < 4; ++ec) {
    EffectPrimitiveSlot& slot = this->state.slots[ec];
    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    const unsigned char shade = slot.height[3] == g_projectionDepthNumerator ? 30 : 155;

    {
      const float& dist = slot.distance;
      vector3d* v = vec;
      v[0].x = dist;
      v[1].x = dist;
      v[2].x = -dist;
      v[3].x = -dist;
      v[0].z = base;
      v[3].z = base;
      const float& edge = g_fireflyModeTwelve - slot.height[9] * g_attackMotionTimeMultiplier;
      v[1].z = edge;
      v[2].z = edge;
      v[0].y = slot.height[0];
      v[1].y = slot.height[0];
      v[2].y = slot.height[0];
      v[3].y = slot.height[0];
      const float& cosine = g_cosTable[slot.riseAngle];
      const float& sine = g_sinTable[slot.riseAngle];
      for (int i = 0; i < 4; ++i) {
        const float x = v[i].x;
        const float z = v[i].z;
        v[i].x = x * cosine - z * sine;
        v[i].z = z * cosine + x * sine;
      }
      const int angle = (slot.riseAngle >= 270 ? -270 : 90) + slot.riseAngle;
      const float shiftSin = g_sinTable[angle];
      const float shiftCos = g_cosTable[angle];
      for (int i = 0; i < 4; ++i) {
        v[i].x += shiftCos * 12.0f;
        v[i].z += shiftSin * 12.0f;
      }
    }
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[2]), static_cast<vector3d&>(vec[3]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, slot.height[9], 1.0f, 0);

    vector3d* v = vec;
    v[0].x = slot.distance;
    v[1].x = slot.distance;
    v[2].x = -slot.distance;
    v[3].x = -slot.distance;
    v[1].z = g_fireflyModeTwelve;
    v[2].z = g_fireflyModeTwelve;
    const float edge = g_fireflyModeTwelve - slot.height[9] * g_attackMotionTimeMultiplier;
    v[0].z = edge;
    v[3].z = edge;
    v[0].y = slot.height[0];
    v[1].y = slot.height[0];
    v[2].y = slot.height[0];
    v[3].y = slot.height[0];
    const float cosine = g_cosTable[slot.riseAngle];
    const float& sine = g_sinTable[slot.riseAngle];
    for (int i = 0; i < 4; ++i) {
      const float x = v[i].x;
      const float z = v[i].z;
      v[i].x = x * cosine - z * sine;
      v[i].z = x * sine + z * cosine;
    }
    const int angle = (slot.riseAngle >= 270 ? -270 : 90) + slot.riseAngle;
    const float shiftSin = g_sinTable[angle];
    const float shiftCos = g_cosTable[angle];
    for (int i = 0; i < 4; ++i) {
      v[i].x += shiftCos * 12.0f;
      v[i].z += shiftSin * 12.0f;
    }
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[2]), static_cast<vector3d&>(vec[3]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, 0.0f, slot.height[9], 0);

    int bend = angle - 20;
    if (bend < 0) {
      bend += 360;
    }

    float rest = g_projectionDepthNumerator - slot.height[9];
    const float half = rest * g_foldingRibbonHalfWidth;
    const float fog = rest * g_fogDepthOffset;
    vec[0].x = g_cosTable[bend] * half + vec[1].x;
    vec[0].z = g_sinTable[bend] * half + vec[1].z;
    vec[3].x = g_cosTable[bend] * fog + vec[2].x;
    vec[3].z = g_sinTable[bend] * fog + vec[2].z;
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, slot.height[9], 1.0f, 0);

    vector3d mid1;
    vector3d mid2;
    mid1 = vec[0];
    mid2 = vec[3];
    vec[0].z = g_sinTable[bend] * g_foldingRibbonHalfWidth + vec[1].z;
    vec[3].z = g_sinTable[bend] * g_fogDepthOffset + vec[2].z;
    vec[0].x = g_cosTable[bend] * g_foldingRibbonHalfWidth + vec[1].x;
    vec[3].x = g_cosTable[bend] * g_fogDepthOffset + vec[2].x;
    vec[1] = mid1;
    vec[2] = mid2;
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, 0.0f, slot.height[9], 0);

    bend -= 20;
    if (bend < 0) {
      bend += 360;
    }

    rest = g_projectionDepthNumerator - slot.height[9];
    mid1 = vec[0];
    mid2 = vec[3];
    vec[3].x = g_cosTable[bend] * (rest * g_fogDepthOffset) + vec[3].x;
    vec[3].z = g_sinTable[bend] * (rest * g_fogDepthOffset) + vec[3].z;
    vec[0].x = g_cosTable[bend] * (rest * g_foldingRibbonHalfWidth) + vec[0].x;
    vec[0].z = g_sinTable[bend] * (rest * g_foldingRibbonHalfWidth) + vec[0].z;
    vec[1] = mid1;
    vec[2] = mid2;
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, slot.height[9], 1.0f, 0);

    mid1 = vec[0];
    mid2 = vec[3];
    vec[0].x = g_cosTable[bend] * g_foldingRibbonHalfWidth + vec[1].x;
    vec[0].z = g_sinTable[bend] * g_foldingRibbonHalfWidth + vec[1].z;
    vec[3].x = g_cosTable[bend] * g_fogDepthOffset + vec[2].x;
    vec[3].z = g_sinTable[bend] * g_fogDepthOffset + vec[2].z;
    vec[2] = mid2;
    vec[1] = mid1;
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, 0.0f, slot.height[9], 0);
    base = g_ribbonNegativeTwelve;
  }
}

// OFFSET: 0x00BF7370
// FUNCTION: fn_20002
void CEffectPrim::RenderStandingPanels(matrix& wtm) {
  vector3d vec2{};
  vector3d vec3{};
  vector3d vec4{};
  vector3d vec1{};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    float topDist = this->state.slots[ec].distance;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * (topDist * g_effectHoverUpperY) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec2.y = -topDist * 2.0f;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * (topDist * g_effectHoverUpperY) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * (topDist * g_effectHoverUpperY) - g_sinTable[this->state.slots[ec].rotStart] * topDist;
    vec3.y = -topDist * 2.0f;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * (topDist * g_effectHoverUpperY) + g_cosTable[this->state.slots[ec].rotStart] * topDist;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * (topDist * g_depthAverageHalf) - g_sinTable[this->state.slots[ec].rotStart] * topDist;
    vec4.y = -topDist * 2.0f;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * (topDist * g_depthAverageHalf) + g_cosTable[this->state.slots[ec].rotStart] * topDist;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * (topDist * g_depthAverageHalf) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec1.y = -topDist * 2.0f;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * (topDist * g_depthAverageHalf) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    const int frame = static_cast<char>(this->state.slots[ec].process % 30);
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, frame + 87, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    float lowerDist = this->state.slots[ec].distance;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * (lowerDist * g_effectHoverUpperY) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec2.y = 0.0f;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * (lowerDist * g_effectHoverUpperY) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * (lowerDist * g_effectHoverUpperY) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec3.y = -lowerDist;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * (lowerDist * g_effectHoverUpperY) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * (lowerDist * g_depthAverageHalf) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec4.y = -lowerDist;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * (lowerDist * g_depthAverageHalf) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * (lowerDist * g_depthAverageHalf) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec1.y = 0.0f;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * (lowerDist * g_depthAverageHalf) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, frame, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    float upperDist = this->state.slots[ec].distance;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * (upperDist * g_effectHoverUpperY) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec2.y = -upperDist;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * (upperDist * g_effectHoverUpperY) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * (upperDist * g_effectHoverUpperY) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec3.y = -upperDist * 2.0f;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * (upperDist * g_effectHoverUpperY) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * (upperDist * g_depthAverageHalf) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec4.y = -upperDist * 2.0f;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * (upperDist * g_depthAverageHalf) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * (upperDist * g_depthAverageHalf) - g_sinTable[this->state.slots[ec].rotStart] * 0.0f;
    vec1.y = -upperDist;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * (upperDist * g_depthAverageHalf) + g_cosTable[this->state.slots[ec].rotStart] * 0.0f;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, frame + 30, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    float frontDist = this->state.slots[ec].distance;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthNegative) - g_sinTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    vec2.y = frontDist * g_standingPanelNegativeZero;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthNegative) + g_cosTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthNegative) - g_sinTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    vec3.y = frontDist * g_standingPanelHeightScale;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthNegative) + g_cosTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthPositive) - g_sinTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    vec4.y = frontDist * g_standingPanelHeightScale;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthPositive) + g_cosTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthPositive) - g_sinTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    vec1.y = frontDist * g_standingPanelNegativeZero;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * (frontDist * g_standingPanelHalfWidthPositive) + g_cosTable[this->state.slots[ec].rotStart] * g_heightSpeedSign;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, static_cast<char>(this->state.slots[ec].process % 27) + 60, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BF7960
// FUNCTION: fn_20003
void CEffectPrim::RenderHoverSquares(matrix& wtm) {
  vector3d vec1;
  vector3d vec2;
  vector3d vec3;
  vector3d vec4;
  vec1.x = 0.0f;
  vec1.y = 0.0f;
  vec1.z = 0.0f;
  vec2.x = 0.0f;
  vec2.y = 0.0f;
  vec2.z = 0.0f;
  vec3.x = 0.0f;
  vec3.y = 0.0f;
  vec3.z = 0.0f;
  vec4.x = 0.0f;
  vec4.y = 0.0f;
  vec4.z = 0.0f;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    EffectPrimitiveSlot& slot = this->state.slots[ec];
    if (slot.life != 1) {
      continue;
    }

    vec1.y = 0.0f;
    vec2.y = 0.0f;
    vec3.y = 0.0f;
    vec4.y = 0.0f;
    const unsigned short red = static_cast<unsigned short>(slot.flag1[10] * 2.57f);
    const unsigned short green = static_cast<unsigned short>(slot.flag1[11] * 2.57f);
    const unsigned short blue = static_cast<unsigned short>(slot.flag1[12] * 2.57f);
    vec1.x = slot.distance * g_cosTable[45];
    vec1.z = slot.distance * g_sinTable[45];
    vec2.x = slot.distance * g_cosTable[135];
    vec2.z = slot.distance * g_sinTable[135];
    vec3.x = slot.distance * g_cosTable[225];
    vec3.z = slot.distance * g_sinTable[225];
    vec4.x = slot.distance * g_cosTable[315];
    vec4.z = slot.distance * g_sinTable[315];
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    const vector3d corner1{vec1.x, vec1.y, vec1.z};
    const vector3d corner2{vec2.x, vec2.y, vec2.z};
    const vector3d corner3{vec3.x, vec3.y, vec3.z};
    const vector3d corner4{vec4.x, vec4.y, vec4.z};

    vec1 = Sum(slot.vecBPre, corner1);
    vec2 = Sum(slot.vecBPre, corner2);
    vec3 = Sum(slot.vecBPre, corner3);
    vec4 = Sum(slot.vecBPre, corner4);
    int alpha = 50;
    if (vec1.y < -4.0f) {
      alpha = static_cast<int>((vec1.y + 4.0f) * 15.0f + 50.0f);
    }
    if (-0.5f < vec1.y) {
      alpha = static_cast<int>(vec1.y * -100.0f);
    }
    if (alpha < 0) {
      alpha = 0;
    }
    if (vec1.y <= 0.0f) {
      this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }

    vec1 = Sum(slot.vecBNow, corner1);
    vec2 = Sum(slot.vecBNow, corner2);
    vec3 = Sum(slot.vecBNow, corner3);
    vec4 = Sum(slot.vecBNow, corner4);
    alpha = 50;
    if (vec1.y < -4.0f) {
      alpha = static_cast<int>((vec1.y + 4.0f) * 15.0f + 50.0f);
    }
    if (-0.5f < vec1.y) {
      alpha = static_cast<int>(vec1.y * -100.0f);
    }
    if (alpha < 0) {
      alpha = 0;
    }
    if (vec1.y <= 0.0f) {
      this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }

    vec1 = Sum(slot.vecTPre, corner1);
    vec2 = Sum(slot.vecTPre, corner2);
    vec3 = Sum(slot.vecTPre, corner3);
    vec4 = Sum(slot.vecTPre, corner4);
    alpha = 50;
    if (vec1.y < -4.0f) {
      alpha = static_cast<int>((vec1.y + 4.0f) * 15.0f + 50.0f);
    }
    if (-0.5f < vec1.y) {
      alpha = static_cast<int>(vec1.y * -100.0f);
    }
    if (alpha < 0) {
      alpha = 0;
    }
    if (vec1.y <= 0.0f) {
      this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }

    vec1 = Sum(slot.vecTNow, corner1);
    vec2 = Sum(slot.vecTNow, corner2);
    vec3 = Sum(slot.vecTNow, corner3);
    vec4 = Sum(slot.vecTNow, corner4);
    alpha = 50;
    if (vec1.y < -4.0f) {
      alpha = static_cast<int>((vec1.y + 4.0f) * 15.0f + 50.0f);
    }
    if (-0.5f < vec1.y) {
      alpha = static_cast<int>(vec1.y * -100.0f);
    }
    if (alpha < 0) {
      alpha = 0;
    }
    if (vec1.y <= 0.0f) {
      this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}
