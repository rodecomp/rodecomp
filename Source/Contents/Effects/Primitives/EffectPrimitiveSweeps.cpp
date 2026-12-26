#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotionHelpers.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>

// INLINED
static void SetBladeCorner(vector3d& corner, int angle, const EffectPrimitiveSlot& slot) {
  corner.x = g_cosTable[angle] * slot.distance;
  corner.z = g_sinTable[angle] * slot.distance;
  const float radial = corner.x;
  corner.x = g_cosTable[slot.rotStart] * radial;
  corner.y = g_sinTable[slot.rotStart] * radial + slot.height[0];
}

// OFFSET: 0x00BF1F00
// FUNCTION: fn_19988
__declspec(safebuffers) void CEffectPrim::RenderSpinSquares(matrix& wtm) {
  constexpr int tiltHeightIndex = 8;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->slots[ec].life != 1 || this->slots[ec].alphaB <= 0) {
      continue;
    }

    EffectPrimitiveSlot& slot = this->slots[static_cast<short>(ec)];
    float tilt = slot.height[tiltHeightIndex];
    const int angle1 = slot.fullDisplayAngle;
    float radius = slot.distance;
    if (tilt >= g_fullCircleAngle || tilt < 0.0f) {
      slot.height[tiltHeightIndex] = 0.0f;
      tilt = 0.0f;
    }

    vector3d vec1;
    vector3d vec2;
    vector3d vec3;
    vector3d vec4;
    vec1.y = 0.0f;
    vec2.y = 0.0f;
    vec3.y = 0.0f;
    vec4.y = 0.0f;

    int angle = angle1 + (angle1 < 270 ? 90 : -270);
    radius += radius * g_sinTable[static_cast<int>(tilt)] * 0.05f;
    vec1.x = radius * g_cosTable[angle1];
    vec1.z = radius * g_sinTable[angle1];
    vec2.x = radius * g_cosTable[angle];
    vec2.z = radius * g_sinTable[angle];
    angle += angle + 90 < 360 ? 90 : -270;
    vec3.x = radius * g_cosTable[angle];
    vec3.z = radius * g_sinTable[angle];
    const int angle4 = angle + (angle + 90 < 360 ? 90 : -270);
    vec4.x = radius * g_cosTable[angle4];
    vec4.z = radius * g_sinTable[angle4];
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->slots[0].alphaT, this->slots[1].alphaT);

    vec1 += slot.vecBNow;
    vec2 += slot.vecBNow;
    vec3 += slot.vecBNow;
    vec4 += slot.vecBNow;

    for (int drop = 0, turn = 0; drop < 72; drop += 2, ++turn) {
      const short spin = static_cast<short>(turn * 45 + slot.process) % 360;
      const float offsetX = g_cosTable[spin] * 10.0f;
      vector3d corner1;
      vector3d corner2;
      vector3d corner3;
      vector3d corner4;
      corner1.x = offsetX + vec1.x;
      corner2.x = offsetX + vec2.x;
      corner3.x = offsetX + vec3.x;
      corner4.x = offsetX + vec4.x;
      const float offsetZ = g_sinTable[spin] * 10.0f;
      corner1.z = offsetZ + vec1.z;
      corner2.z = offsetZ + vec2.z;
      corner3.z = offsetZ + vec3.z;
      corner4.z = offsetZ + vec4.z;
      const float lift = static_cast<float>(drop);
      corner1.y = vec1.y - lift;
      corner2.y = vec2.y - lift;
      corner3.y = vec3.y - lift;
      corner4.y = vec4.y - lift;
      this->RenderTeiRect(&rpCnt, slot.alphaB, corner1, corner2, corner3, corner4, wtm, 1, slot.flag1[0], 1, 55, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }

    this->RenderSpinSquare(wtm, &rpCnt, 2.0f, static_cast<short>(ec), 0, 25, 25, 255);
  }
}

// OFFSET: 0x00BF23A0
// FUNCTION: fn_19989
__declspec(safebuffers) void CEffectPrim::RenderSpinSquare(
  matrix& wtm, int* rpCnt, float scale, short slotIndex, short pw, unsigned char red, unsigned char green, unsigned char blue
) {
  EffectPrimitiveSlot& slot = this->slots[slotIndex];
  const float distance = slot.distance;
  const float scaled = distance * scale;
  float tilt = slot.height[8];
  const int angle1 = slot.fullDisplayAngle;
  if (tilt >= g_fullCircleAngle || tilt < 0.0f) {
    slot.height[8] = 0.0f;
    tilt = 0.0f;
  }

  vector3d vec1;
  vector3d vec2;
  vector3d vec3;
  vector3d vec4;
  vec1.y = 0.0f;
  vec2.y = 0.0f;
  vec3.y = 0.0f;
  vec4.y = 0.0f;

  const float radius = distance * g_sinTable[static_cast<int>(tilt)] * 0.05f + scaled;
  int angle = angle1;
  vec1.x = radius * g_cosTable[angle];
  vec1.z = radius * g_sinTable[angle];
  angle += 90;
  if (angle >= 360) {
    angle -= 360;
  }
  const int angle2 = angle;
  angle += 90;
  if (angle >= 360) {
    angle -= 360;
  }
  const int angle3 = angle;
  angle += 90;
  if (angle >= 360) {
    angle -= 360;
  }
  const int angle4 = angle;
  vec2.x = radius * g_cosTable[angle2];
  vec2.z = radius * g_sinTable[angle2];
  vec3.x = radius * g_cosTable[angle3];
  vec3.z = radius * g_sinTable[angle3];
  vec4.x = radius * g_cosTable[angle4];
  vec4.z = radius * g_sinTable[angle4];
  this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->slots[0].alphaT, this->slots[1].alphaT);

  vec1.x = slot.vecBNow.x + vec1.x;
  vec1.y = slot.vecBNow.y + vec1.y;
  vec1.z = slot.vecBNow.z + vec1.z;
  vec2.x = slot.vecBNow.x + vec2.x;
  vec2.y = slot.vecBNow.y + vec2.y;
  vec2.z = slot.vecBNow.z + vec2.z;
  vec3.x = slot.vecBNow.x + vec3.x;
  vec3.y = slot.vecBNow.y + vec3.y;
  vec3.z = slot.vecBNow.z + vec3.z;
  vec4.x = slot.vecBNow.x + vec4.x;
  vec4.y = slot.vecBNow.y + vec4.y;
  vec4.z = slot.vecBNow.z + vec4.z;

  for (int drop = 0, turn = 0; drop < 72; drop += 2, ++turn) {
    const short spin = static_cast<short>(turn * 45 + slot.process) % 360;
    const float offsetX = g_cosTable[spin] * 10.0f;
    vector3d corner1;
    vector3d corner2;
    vector3d corner3;
    vector3d corner4;
    corner1.x = offsetX + vec1.x;
    corner2.x = offsetX + vec2.x;
    corner3.x = offsetX + vec3.x;
    corner4.x = offsetX + vec4.x;
    const float offsetZ = g_sinTable[spin] * 10.0f;
    corner1.z = offsetZ + vec1.z;
    corner2.z = offsetZ + vec2.z;
    corner3.z = offsetZ + vec3.z;
    corner4.z = offsetZ + vec4.z;
    const float lift = static_cast<float>(drop);
    corner1.y = vec1.y - lift;
    corner2.y = vec2.y - lift;
    corner3.y = vec3.y - lift;
    corner4.y = vec4.y - lift;
    this->RenderTeiRect(rpCnt, slot.alphaB, corner1, corner2, corner3, corner4, wtm, pw, slot.flag1[0], 1, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BF27D0
// FUNCTION: fn_19990
void CEffectPrim::RenderTrailingArc(matrix& wtm) {
  vector3d prevT;
  vector3d prevB;
  vector3d curB;
  vector3d curT;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->slots[ec].life != 1 || this->slots[ec].process <= 0) {
      continue;
    }

    const int texture = this->slots[ec].process % this->totalTexture;
    const int step = this->slots[ec].fullDisplayAngle / 20;
    int i = 0;
    for (int offset = 0; offset <= this->slots[ec].fullDisplayAngle; offset += step) {
      int angle = offset + this->slots[ec].rotStart;
      angle %= 360;
      if (this->slots[ec].fullDisplayAngle == 360 && i == 20) {
        angle = this->slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      curB.x = cosine * this->slots[ec].distance;
      curB.z = sine * this->slots[ec].distance;
      curB.y = 0.0f;

      const int riseAngle = this->slots[ec].riseAngle;
      const float height = this->slots[ec].height[i];
      const float radial = g_cosTable[riseAngle] * height;
      const float vertical = g_sinTable[riseAngle] * height;
      curT.x = curB.x + cosine * radial;
      curT.z = curB.z + sine * radial;
      curT.y = -vertical;

      const vector3d& displacement = this->slots[0].vecTNow;
      curB.x -= displacement.x * 0.75f;
      curB.z -= displacement.z * 0.75f;
      curT.x -= displacement.x;
      curT.z -= displacement.z;

      if (i > 0) {
        this->size = this->slots[ec].vecTPre.x;
        this->RenderTeiRect(&rpCnt, i - 1, this->slots[ec].alphaB, this->slots[ec].alphaB, prevB, curB, curT, prevT, wtm, static_cast<char>(texture));
      }

      ++i;
      if (i >= 21) {
        i = 20;
      }
      prevB = curB;
      prevT = curT;
    }
  }
}

// OFFSET: 0x00BF34D0
// FUNCTION: fn_19992
void CEffectPrim::RenderBladeQuads(matrix& wtm) {
  int angle;
  float cosine;
  float sine;
  float radial;
  vector3d vec4{};
  vector3d vec1{};
  vector3d vec2{};
  vector3d vec3{};
  int rpCnt = 0;

  const int slotCount = sizeof(this->slots) / sizeof(this->slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->slots[ec].life == 1 && this->slots[ec].alphaB > 0) {
      angle = this->slots[ec].riseAngle - 2;
      if (angle < 0) {
        angle += 360;
      }
      cosine = g_cosTable[angle];
      sine = g_sinTable[angle];
      vec1.x = cosine * this->slots[ec].distance;
      vec1.z = sine * this->slots[ec].distance;
      radial = vec1.x;
      cosine = g_cosTable[this->slots[ec].rotStart];
      sine = g_sinTable[this->slots[ec].rotStart];
      vec1.x = cosine * radial;
      vec1.y = sine * radial;
      vec1.y += this->slots[ec].height[0];

      angle = this->slots[ec].riseAngle + 2;
      if (angle >= 360) {
        angle -= 360;
      }
      cosine = g_cosTable[angle];
      sine = g_sinTable[angle];
      vec2.x = cosine * this->slots[ec].distance;
      vec2.z = sine * this->slots[ec].distance;
      radial = vec2.x;
      cosine = g_cosTable[this->slots[ec].rotStart];
      sine = g_sinTable[this->slots[ec].rotStart];
      vec2.x = cosine * radial;
      vec2.y = sine * radial;
      vec2.y += this->slots[ec].height[0];

      angle = this->slots[ec].riseAngle - 182;
      if (angle < 0) {
        angle += 360;
      }
      cosine = g_cosTable[angle];
      sine = g_sinTable[angle];
      vec3.x = cosine * this->slots[ec].distance;
      vec3.z = sine * this->slots[ec].distance;
      radial = vec3.x;
      cosine = g_cosTable[this->slots[ec].rotStart];
      sine = g_sinTable[this->slots[ec].rotStart];
      vec3.x = cosine * radial;
      vec3.y = sine * radial;
      vec3.y += this->slots[ec].height[0];

      angle = this->slots[ec].riseAngle + 182;
      if (angle >= 360) {
        angle -= 360;
      }
      cosine = g_cosTable[angle];
      sine = g_sinTable[angle];
      vec4.x = cosine * this->slots[ec].distance;
      vec4.z = sine * this->slots[ec].distance;
      radial = vec4.x;
      cosine = g_cosTable[this->slots[ec].rotStart];
      sine = g_sinTable[this->slots[ec].rotStart];
      vec4.x = cosine * radial;
      vec4.y = sine * radial;
      vec4.y += this->slots[ec].height[0];
      vec4 += this->slots[ec].vecBNow;
      vec1 += this->slots[ec].vecBNow;
      vec2 += this->slots[ec].vecBNow;
      vec3 += this->slots[ec].vecBNow;

      if (this->slots[ec].flag1[2] == BLADE_QUAD_CYAN_AND_RED) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->slots[ec].flag1[2] == BLADE_QUAD_WHITE_AND_YELLOW) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->slots[ec].flag1[2] == BLADE_QUAD_RED_AND_PINK) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 100, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->slots[ec].flag1[2] == BLADE_QUAD_PALE_BLUE_AND_BLUE) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 200, 200, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }

      angle = this->slots[ec].riseAngle - 8;
      if (angle < 0) {
        angle += 360;
      }
      SetBladeCorner(vec1, angle, this->slots[ec]);

      angle = this->slots[ec].riseAngle + 8;
      if (angle >= 360) {
        angle -= 360;
      }
      SetBladeCorner(vec2, angle, this->slots[ec]);

      angle = this->slots[ec].riseAngle - 188;
      if (angle < 0) {
        angle += 360;
      }
      SetBladeCorner(vec3, angle, this->slots[ec]);

      angle = this->slots[ec].riseAngle + 188;
      if (angle >= 360) {
        angle -= 360;
      }
      SetBladeCorner(vec4, angle, this->slots[ec]);
      vec4 += this->slots[ec].vecBNow;
      vec1 += this->slots[ec].vecBNow;
      vec2 += this->slots[ec].vecBNow;
      vec3 += this->slots[ec].vecBNow;

      if (this->slots[ec].flag1[2] == BLADE_QUAD_CYAN_AND_RED) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->slots[ec].flag1[2] == BLADE_QUAD_WHITE_AND_YELLOW) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->slots[ec].flag1[2] == BLADE_QUAD_RED_AND_PINK) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 166, 210, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->slots[ec].flag1[2] == BLADE_QUAD_PALE_BLUE_AND_BLUE) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }
  }
}

// OFFSET: 0x00BF3BD0
// FUNCTION: fn_19993
__declspec(safebuffers) void CEffectPrim::RenderGlowSquare(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->slots[ec].life != 1) {
      continue;
    }

    vec1.x = this->slots[ec].distance * g_cosTable[45];
    vec1.y = 0.0f;
    vec1.z = this->slots[ec].distance * g_sinTable[45];
    vec2.x = this->slots[ec].distance * g_cosTable[135];
    vec2.y = 0.0f;
    vec2.z = this->slots[ec].distance * g_sinTable[135];
    vec3.x = this->slots[ec].distance * g_cosTable[225];
    vec3.y = 0.0f;
    vec3.z = this->slots[ec].distance * g_sinTable[225];
    vec4.x = this->slots[ec].distance * g_cosTable[315];
    vec4.y = 0.0f;
    vec4.z = this->slots[ec].distance * g_sinTable[315];
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->slots[0].alphaT, this->slots[1].alphaT);

    vector3d base1;
    base1 = vec1;
    vector3d base2;
    base2 = vec2;
    vector3d base3;
    base3 = vec3;
    vector3d base4;
    base4 = vec4;
    vector3d& vecBNow = this->slots[ec].vecBNow;
    vec1 = vector3d{vecBNow.x + vec1.x, vecBNow.y + vec1.y, vecBNow.z + vec1.z};
    vec2 = vector3d{vecBNow.x + vec2.x, vecBNow.y + vec2.y, vecBNow.z + vec2.z};
    vec3 = vector3d{vecBNow.x + vec3.x, vecBNow.y + vec3.y, vecBNow.z + vec3.z};
    vec4 = vector3d{vecBNow.x + vec4.x, vecBNow.y + vec4.y, vecBNow.z + vec4.z};

    const int alpha = this->slots[ec].alphaB < 0 ? 0 : this->slots[ec].alphaB;
    if (this->slots[ec].flag1[0] == 0) {
      this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->slots[ec].flag1[0] == 1) {
      this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 160, 160, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->slots[ec].flag1[0] == 2) {
      this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 90, 90, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    }

    vec1.x = base1.x * 1.1f + this->slots[ec].vecBNow.x;
    vec1.y = base1.y * 1.1f + this->slots[ec].vecBNow.y;
    vec1.z = base1.z * 1.1f + this->slots[ec].vecBNow.z;
    vec2.x = base2.x * 1.1f + this->slots[ec].vecBNow.x;
    vec2.y = base2.y * 1.1f + this->slots[ec].vecBNow.y;
    vec2.z = base2.z * 1.1f + this->slots[ec].vecBNow.z;
    vec3.x = base3.x * 1.1f + this->slots[ec].vecBNow.x;
    vec3.y = base3.y * 1.1f + this->slots[ec].vecBNow.y;
    vec3.z = base3.z * 1.1f + this->slots[ec].vecBNow.z;
    vec4.x = base4.x * 1.1f + this->slots[ec].vecBNow.x;
    vec4.y = base4.y * 1.1f + this->slots[ec].vecBNow.y;
    vec4.z = base4.z * 1.1f + this->slots[ec].vecBNow.z;
    this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 1, 1, 0.0f, 1.0f, 0.0f, 1.0f, 1);
  }
}

// INLINED
static __forceinline vector3d ZeroVector() {
  return vector3d();
}

// OFFSET: 0x00BF4110
// FUNCTION: fn_19994
void CEffectPrim::RenderArcWalls(matrix& wtm) {
  vector3d prevB = ZeroVector();
  vector3d prevT = ZeroVector();
  vector3d curB;
  curB.x = 0.0f;
  curB.y = 0.0f;
  curB.z = 0.0f;
  vector3d curT;
  curT.x = 0.0f;
  curT.y = 0.0f;
  curT.z = 0.0f;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->slots[ec].life != 1) {
      continue;
    }

    const int step = this->slots[ec].fullDisplayAngle / 4;
    int i = 0;
    for (int offset = 0; offset <= this->slots[ec].fullDisplayAngle; offset += step) {
      int angle = this->slots[ec].rotStart + offset;
      angle %= 360;
      if (this->slots[ec].fullDisplayAngle == 360 && i == 4) {
        angle = this->slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      curB.x = cosine * this->slots[ec].distance;
      curB.z = sine * this->slots[ec].distance;
      curB.y = 0.0f;
      const float riseX = g_cosTable[this->slots[ec].riseAngle] * this->slots[ec].height[i];
      const float riseY = g_sinTable[this->slots[ec].riseAngle] * this->slots[ec].height[i];
      curT.x = curB.x + cosine * riseX;
      curT.z = curB.z + sine * riseX;
      curT.y = -riseY;
      curB += this->slots[ec].vecBNow;
      curB += this->slots[ec].vecTPre;
      curT += this->slots[ec].vecBNow;
      curT += this->slots[ec].vecTPre;

      if (i > 0) {
        this->RenderTeiRect(&rpCnt, this->slots[ec].alphaB / 5, prevB, curB, prevT, curT, wtm, 1, 0, 0, 255, 10, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }

      ++i;
      if (i > 4) {
        i = 4;
      }
      prevB = curB;
      prevT = curT;
    }

    i = 0;
    for (int offset = 0; offset <= this->slots[ec].fullDisplayAngle; offset += step) {
      int angle = this->slots[ec].rotStart + 45 + offset;
      angle %= 360;
      if (this->slots[ec].fullDisplayAngle == 360 && i == 4) {
        angle = this->slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      curB.x = cosine * this->slots[ec].distance * 1.5f;
      curB.z = sine * this->slots[ec].distance * 1.5f;
      curB.y = 0.0f;
      const float riseX = g_cosTable[this->slots[ec].riseAngle] * this->slots[ec].height[i];
      const float riseY = g_sinTable[this->slots[ec].riseAngle] * this->slots[ec].height[i];
      curT.x = curB.x + cosine * riseX;
      curT.z = curB.z + sine * riseX;
      curT.y = -riseY;
      curB += this->slots[ec].vecBNow;
      curB += this->slots[ec].vecTPre;
      curT += this->slots[ec].vecBNow;
      curT += this->slots[ec].vecTPre;

      if (i > 0) {
        this->RenderTeiRect(&rpCnt, i - 1, this->slots[ec].alphaB, this->slots[ec].alphaB, prevB, curB, curT, prevT, wtm, 0);
      }

      ++i;
      if (i > 4) {
        i = 4;
      }
      prevB = curB;
      prevT = curT;
    }
  }
}

// OFFSET: 0x00BF2AC0
// FUNCTION: fn_19991
void CEffectPrim::RenderJitterSweeps(matrix& wtm) {
  vector3d vec1;
  vector3d vec2;
  vector3d vec3;
  vector3d vec4;
  vector3d vecA;
  vector3d vecB;
  int rpCnt = 0;
  vector3d bottoms[20];
  vector3d bottomsCopy[20];
  vector3d tops[20];
  vector3d topsCopy[20];
  float radius;
  short angle;
  int alpha;
  float rx;
  float rz;
  float ry;
  float heightR[21];
  float distXR[21];
  float distZR[21];
  float tx;
  int ec;
  int i;
  int j;
  float speed;

  for (ec = 0; ec < 4; ++ec) {
    for (i = 0; i < this->slots[ec].vecTNow.y; ++i) {
      heightR[i] = SafeRandom(7) * 0.1f - 0.3f;
      distXR[i] = SafeRandom(7) * 0.1f - 0.3f;
      distZR[i] = SafeRandom(7) * 0.1f - 0.3f;
    }

    if (this->slots[ec].life == 1 && this->slots[ec].alphaB > 0 && this->slots[ec].process > 0) {
      for (j = 0; j < this->slots[ec].vecTNow.y; ++j) {
        speed = 0.0f;
        if (this->slots[ec].height[j] > 0.0f) {
          rx = this->slots[ec].height[j] / 90.0f;
          rx *= this->slots[ec].distance;
          speed += rx;
        }

        angle = static_cast<short>(this->slots[ec].height[j]);
        vecA.y = -this->slots[ec].distance * g_sinTable[angle] * this->slots[ec].vecTNow.x;
        vecA.x = speed * g_cosTable[this->slots[ec].riseAngle];
        vecA.z = speed * g_sinTable[this->slots[ec].riseAngle];
        vecA.y += heightR[j] - 2.0f;
        vecA.x += distXR[j];
        vecA.z += distZR[j];

        speed = 0.0f;
        if (this->slots[ec].height[j + 1] > 0.0f) {
          rx = this->slots[ec].height[j + 1] / 90.0f;
          rx *= this->slots[ec].distance;
          speed += rx;
        }

        angle = static_cast<short>(this->slots[ec].height[j + 1]);
        vecB.y = -this->slots[ec].distance * g_sinTable[angle] * this->slots[ec].vecTNow.x;
        vecB.x = speed * g_cosTable[this->slots[ec].riseAngle];
        vecB.z = speed * g_sinTable[this->slots[ec].riseAngle];
        vecB.y += heightR[j + 1] - 2.0f;
        vecB.x += distXR[j + 1];
        vecB.z += distZR[j + 1];

        this->Get_Angle(vecA.x - vecB.x, vecA.z - vecB.z, &angle);

        vecA += this->slots[ec].vecBNow;
        vecB += this->slots[ec].vecBNow;

        angle += 90;
        if (angle >= 360) {
          angle -= 360;
        }

        if (j > 0 && j < 19) {
          for (i = 0; i <= 3; ++i) {
            radius = this->slots[ec].maxHeight;
            rx = radius * g_cosTable[i * 120];
            ry = radius * g_sinTable[i * 120];
            tx = rx;
            rx = tx * g_cosTable[angle];
            rz = tx * g_sinTable[angle];

            vec2 = vecA;
            vec2.x += rx;
            vec2.y += ry;
            vec2.z += rz;

            vec4 = vecB;
            vec4.x += rx;
            vec4.y += ry;
            vec4.z += rz;

            if (i > 0) {
              alpha = this->slots[ec].alphaB - j * 5;
              if (alpha > 0 && ec == 0) {
                if (this->slots[ec].fullDisplayAngle == 3) {
                  this->RenderTeiRect(
                    &rpCnt, static_cast<short>(alpha), vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 255, SafeRandom(51), SafeRandom(26) + 100, 0.0f, 1.0f, 0.0f, 1.0f,
                    0
                  );
                } else {
                  this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 255, j * 3, j * 3, 0.0f, 1.0f, 0.0f, 1.0f, 0);
                }
              }
            }

            vec1 = vec2;
            vec3 = vec4;
          }

          if (ec > 0) {
            alpha = this->slots[ec].alphaB;
            if (ec == 1) {
              alpha /= 3;
            } else if (ec == 2) {
              alpha /= 2;
            }
            this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec2, vec4, tops[j], bottoms[j], wtm, 0, 0, 1, 255, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          }
          if (ec == 0) {
            bottoms[j] = vec2;
            bottomsCopy[j] = vec2;
            tops[j] = vec4;
            topsCopy[j] = vec4;
          }
        }
      }
    }
  }
}
