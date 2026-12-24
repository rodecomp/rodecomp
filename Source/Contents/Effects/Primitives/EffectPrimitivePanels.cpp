#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"

// GLOBAL: gl_28560
float g_foldingRibbonHalfWidth = 32.0f;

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
  vector3d* v = vec;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    EffectPrimitiveState& state = this->state;
    EffectPrimitiveSlot& slot = this->state.slots[ec];
    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    const unsigned char shade = slot.height[3] == 1.0f ? 30 : 155;

    {
      const float dist = slot.distance;
      const float edge = 12.0f - slot.height[9] * 24.0f;
      v[0].z = -12.0f;
      v[1].z = edge;
      v[2].z = edge;
      v[3].z = -12.0f;
      v[0].x = dist;
      v[1].x = dist;
      v[2].x = -dist;
      v[3].x = -dist;
      v[0].y = slot.height[0];
      v[1].y = slot.height[0];
      v[2].y = slot.height[0];
      v[3].y = slot.height[0];
      for (int i = 0; i < 4; ++i) {
        const float cosine = g_cosTable[state.slots[ec].riseAngle];
        const float sine = g_sinTable[state.slots[ec].riseAngle];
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

    v[0].x = slot.distance;
    v[1].x = slot.distance;
    v[2].x = -slot.distance;
    v[3].x = -slot.distance;
    v[1].z = 12.0f;
    v[2].z = 12.0f;
    const float edge = 12.0f - slot.height[9] * 24.0f;
    v[0].z = edge;
    v[3].z = edge;
    v[0].y = slot.height[0];
    v[1].y = slot.height[0];
    v[2].y = slot.height[0];
    v[3].y = slot.height[0];
    const float cosine = g_cosTable[state.slots[ec].riseAngle];
    const float sine = g_sinTable[state.slots[ec].riseAngle];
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
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[2]), static_cast<vector3d&>(vec[3]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, 0.0f, slot.height[9], 0);

    int bend = angle - 20;
    if (bend < 0) {
      bend += 360;
    }

    const float half = (1.0f - slot.height[9]) * 32.0f;
    const float bendCos = g_cosTable[bend];
    const float bendSin = g_sinTable[bend];
    vec[0].x = vec[1].x + bendCos * half;
    vec[0].z = vec[1].z + bendSin * half;
    vec[3].x = vec[2].x + bendCos * ((1.0f - slot.height[9]) * 40.0f);
    vec[3].z = vec[2].z + bendSin * ((1.0f - slot.height[9]) * 40.0f);
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, slot.height[9], 1.0f, 0);

    vector3d mid1;
    vector3d mid2;
    mid1 = vec[0];
    mid2 = vec[3];
    vec[0].x = vec[1].x + g_cosTable[bend] * 32.0f;
    vec[0].z = vec[1].z + g_sinTable[bend] * 32.0f;
    vec[3].x = vec[2].x + g_cosTable[bend] * 40.0f;
    vec[3].z = vec[2].z + g_sinTable[bend] * 40.0f;
    vec[1] = mid1;
    vec[2] = mid2;
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, 0.0f, slot.height[9], 0);

    bend -= 20;
    if (bend < 0) {
      bend += 360;
    }

    const float foldHalf = (1.0f - slot.height[9]) * 32.0f;
    const float foldCos = g_cosTable[bend];
    const float foldSin = g_sinTable[bend];
    mid1 = vec[0];
    mid2 = vec[3];
    vec[0].x = mid1.x + foldCos * foldHalf;
    vec[0].z = mid1.z + foldSin * foldHalf;
    vec[3].x = mid2.x + foldCos * ((1.0f - slot.height[9]) * 40.0f);
    vec[3].z = mid2.z + foldSin * ((1.0f - slot.height[9]) * 40.0f);
    vec[1] = mid1;
    vec[2] = mid2;
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, slot.height[9], 1.0f, 0);

    mid1 = vec[0];
    mid2 = vec[3];
    const float lastCos = g_cosTable[bend];
    const float lastSin = g_sinTable[bend];
    vec[0].x = vec[1].x + lastCos * 32.0f;
    vec[0].z = vec[1].z + lastSin * 32.0f;
    vec[3].x = vec[2].x + lastCos * 40.0f;
    vec[3].z = vec[2].z + lastSin * 40.0f;
    vec[1] = mid1;
    vec[2] = mid2;
    this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec[1]), static_cast<vector3d&>(vec[0]), static_cast<vector3d&>(vec[3]), static_cast<vector3d&>(vec[2]), wtm, 0, static_cast<char>(slot.height[1]), 0, shade, shade, 255, 0.0f, 1.0f, 0.0f, slot.height[9], 0);
  }
}

// OFFSET: 0x00BF7370
// FUNCTION: fn_20002
void CEffectPrim::RenderStandingPanels(matrix& wtm) {
  constexpr int panelTextureFrameCount = 30;
  constexpr int insetTextureFrameCount = 27;
  vector3d vec2{};
  vector3d vec3{};
  vector3d vec4{};
  vector3d vec1{};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    float x;
    float z;
    x = this->state.slots[ec].distance * -0.5f;
    z = 0.0f;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec2.y = -this->state.slots[ec].distance * 2.0f;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * -0.5f;
    z = this->state.slots[ec].distance;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec3.y = -this->state.slots[ec].distance * 2.0f;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.5f;
    z = this->state.slots[ec].distance;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec4.y = -this->state.slots[ec].distance * 2.0f;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.5f;
    z = 0.0f;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec1.y = -this->state.slots[ec].distance * 2.0f;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    const int frame = this->state.slots[ec].process % panelTextureFrameCount;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, frame + 87, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    x = this->state.slots[ec].distance * -0.5f;
    z = 0.0f;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec2.y = 0.0f;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * -0.5f;
    z = 0.0f;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec3.y = -this->state.slots[ec].distance;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.5f;
    z = 0.0f;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec4.y = -this->state.slots[ec].distance;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.5f;
    z = 0.0f;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec1.y = 0.0f;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, frame, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    x = this->state.slots[ec].distance * -0.5f;
    z = 0.0f;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec2.y = -this->state.slots[ec].distance;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * -0.5f;
    z = 0.0f;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec3.y = -this->state.slots[ec].distance * 2.0f;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.5f;
    z = 0.0f;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec4.y = -this->state.slots[ec].distance * 2.0f;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.5f;
    z = 0.0f;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec1.y = -this->state.slots[ec].distance;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, frame + 30, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    x = this->state.slots[ec].distance * -0.47f;
    z = -1.0f;
    vec2.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec2.y = this->state.slots[ec].distance * -0.0f;
    vec2.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * -0.47f;
    z = -1.0f;
    vec3.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec3.y = this->state.slots[ec].distance * -0.6f;
    vec3.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.47f;
    z = -1.0f;
    vec4.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec4.y = this->state.slots[ec].distance * -0.6f;
    vec4.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    x = this->state.slots[ec].distance * 0.47f;
    z = -1.0f;
    vec1.x = g_cosTable[this->state.slots[ec].rotStart] * x - g_sinTable[this->state.slots[ec].rotStart] * z;
    vec1.y = this->state.slots[ec].distance * -0.0f;
    vec1.z = g_sinTable[this->state.slots[ec].rotStart] * x + g_cosTable[this->state.slots[ec].rotStart] * z;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, this->state.slots[ec].process % insetTextureFrameCount + 60, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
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
