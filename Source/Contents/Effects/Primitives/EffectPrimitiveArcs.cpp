#include "Contents/Effects/Primitives/EffectPrim.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Textures/SpritePixels.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Actors/GameActor.h"

// GLOBAL: gl_25993
float g_fireflyGroundOffset = 20.0f;

// GLOBAL: gl_26005
float g_fireflyArcStep33 = 33.0f;

// GLOBAL: gl_26006
float g_fireflyArcStep46 = 46.0f;

// GLOBAL: gl_26007
float g_fireflyArcStep59 = 59.0f;

// GLOBAL: gl_26008
float g_fireflyArcStep71 = 71.0f;

// GLOBAL: gl_26009
float g_fireflyArcStep84 = 84.0f;

// GLOBAL: gl_25995
float g_fireflyModeFive = 5.0f;

// GLOBAL: gl_28558
float g_fireflyModeTwelve = 12.0f;

// INLINED
static __forceinline void ZeroVector(vector3d& v) {
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 0.0f;
}

// INLINED
static __forceinline vector3d operator+(const vector3d& a, const vector3d& b) {
  vector3d result;
  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;
  return result;
}

// OFFSET: 0x00BEBC80
// FUNCTION: fn_19972
void CEffectPrim::RenderGroundArcGlow(matrix& wtm) {
  vector3d prevB;
  ZeroVector(prevB);
  vector3d curB;
  ZeroVector(curB);
  vector3d curT;
  ZeroVector(curT);
  vector3d prevT;
  ZeroVector(prevT);
  int rpCnt = 0;
  short alpha;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const int step = this->state.slots[ec].fullDisplayAngle / 20;
    int i = 0;
    for (int offset = 0; offset <= this->state.slots[ec].fullDisplayAngle; offset += step) {
      int angle = this->state.slots[ec].rotStart + offset;
      angle -= angle / 360 * 360;
      if (this->state.slots[ec].fullDisplayAngle == 360 && i == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      const float radius = g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].distance;
      curB.x = radius * cosine;
      curB.y = 0.0f;
      curB.z = radius * sine;
      curT.x = this->state.slots[ec].height[i] * g_cosTable[this->state.slots[ec].riseAngle] * cosine + curB.x;
      curT.z = this->state.slots[ec].height[i] * g_cosTable[this->state.slots[ec].riseAngle] * sine + curB.z;
      curT.y = -(this->state.slots[ec].height[i] * g_sinTable[this->state.slots[ec].riseAngle]);

      if (i > 0) {
        int texture;
        if (this->state.slots[ec].alphaT == 10) {
          texture = this->state.slots[ec].process / 3 % this->state.totalTexture;
        } else {
          texture = this->state.slots[ec].process % this->state.totalTexture;
          this->state.size = TEI_RECT_WHITE_ALPHA_BLEND;
          this->RenderTeiRect(&rpCnt, i - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, prevB, curB, curT, prevT, wtm, static_cast<char>(texture));
        }

        if (this->state.slots[ec].alphaT <= 2) {
          this->state.size = TEI_RECT_BLUE;
          alpha = this->state.slots[ec].alphaB * 3;
        } else if (this->state.slots[ec].alphaT == 3) {
          this->state.size = TEI_RECT_RED;
          alpha = this->state.slots[ec].alphaB * 3;
        } else if (this->state.slots[ec].alphaT == 4) {
          this->state.size = TEI_RECT_GREEN;
          alpha = this->state.slots[ec].alphaB * 2;
        } else if (this->state.slots[ec].alphaT == 5) {
          this->state.size = TEI_RECT_YELLOW;
          alpha = this->state.slots[ec].alphaB * 2;
        } else if (this->state.slots[ec].alphaT == 7) {
          this->state.size = TEI_RECT_MAGENTA;
          alpha = this->state.slots[ec].alphaB * 2;
        } else if (this->state.slots[ec].alphaT == 8) {
          this->state.size = TEI_RECT_CYAN;
          alpha = this->state.slots[ec].alphaB * 2;
        } else if (this->state.slots[ec].alphaT == 9) {
          this->state.size = TEI_RECT_DEEP_VIOLET;
          if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
            alpha = this->state.slots[ec].alphaB;
          } else {
            alpha = this->state.slots[ec].alphaB * 2;
          }
        } else if (this->state.slots[ec].alphaT == 6) {
          this->state.size = TEI_RECT_WHITE_ADDITIVE;
          alpha = this->state.slots[ec].alphaB * 2;
        } else if (this->state.slots[ec].alphaT == 10) {
          this->state.size = TEI_RECT_SOFT_RED;
          alpha = this->state.slots[ec].alphaB * 3;
        } else if (this->state.slots[ec].alphaT == 11) {
          this->state.size = TEI_RECT_BLACK_ALPHA_BLEND;
          if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
            alpha = this->state.slots[ec].alphaB;
          } else {
            alpha = this->state.slots[ec].alphaB * 2;
          }
        }

        if (alpha > 255) {
          alpha = 255;
        }
        this->RenderTeiRect(&rpCnt, i - 1, alpha, this->state.slots[ec].alphaB, prevB, curB, curT, prevT, wtm, static_cast<char>(texture));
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

// OFFSET: 0x00BEC150
// FUNCTION: fn_19973
void CEffectPrim::RenderGroundArc(matrix& wtm) {
  vector3d prevB;
  ZeroVector(prevB);
  vector3d curB;
  ZeroVector(curB);
  vector3d curT;
  ZeroVector(curT);
  vector3d prevT;
  ZeroVector(prevT);
  int rpCnt = 0;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].process <= 0) {
      continue;
    }

    const int step = this->state.slots[ec].fullDisplayAngle / 20;
    int i = 0;
    for (int offset = 0; offset <= this->state.slots[ec].fullDisplayAngle; offset += step) {
      int angle = this->state.slots[ec].rotStart + offset;
      angle -= angle / 360 * 360;
      if (this->state.slots[ec].fullDisplayAngle == 360 && i == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      curB.x = this->state.slots[ec].distance * cosine;
      curB.y = 5.0f;
      curB.z = this->state.slots[ec].distance * sine;
      curT.x = this->state.slots[ec].height[i] * g_cosTable[this->state.slots[ec].riseAngle] * cosine + curB.x;
      curT.z = this->state.slots[ec].height[i] * g_cosTable[this->state.slots[ec].riseAngle] * sine + curB.z;
      curT.y = g_fireflyModeFive - this->state.slots[ec].height[i] * g_sinTable[this->state.slots[ec].riseAngle];

      if (i > 0) {
        this->RenderTeiRect(
          &rpCnt, i - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, prevB, curB, curT, prevT, wtm,
          static_cast<char>(this->state.slots[ec].process % this->state.totalTexture)
        );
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

// OFFSET: 0x00BEC3D0
// FUNCTION: fn_19974
void CEffectPrim::RenderGroundArc2(matrix& wtm) {
  vector3d prevB;
  ZeroVector(prevB);
  vector3d curB;
  ZeroVector(curB);
  vector3d curT;
  ZeroVector(curT);
  vector3d prevT;
  ZeroVector(prevT);
  int rpCnt = 0;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].process <= 0) {
      continue;
    }

    const int step = this->state.slots[ec].fullDisplayAngle / 20;
    int i = 0;
    for (int offset = 0; offset <= this->state.slots[ec].fullDisplayAngle; offset += step) {
      int angle = this->state.slots[ec].rotStart + offset;
      angle -= angle / 360 * 360;
      if (this->state.slots[ec].fullDisplayAngle == 360 && i == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      curB.x = this->state.slots[ec].distance * cosine;
      curB.y = 5.0f;
      curB.z = this->state.slots[ec].distance * sine;
      curT.x = this->state.slots[ec].height[i] * g_cosTable[this->state.slots[ec].riseAngle] * cosine + curB.x;
      curT.z = this->state.slots[ec].height[i] * g_cosTable[this->state.slots[ec].riseAngle] * sine + curB.z;
      curT.y = g_fireflyModeFive - this->state.slots[ec].height[i] * g_sinTable[this->state.slots[ec].riseAngle];

      if (i > 0) {
        this->RenderTeiRect(
          &rpCnt, i - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, prevB, curB, curT, prevT, wtm,
          static_cast<char>(this->state.slots[ec].process % this->state.totalTexture)
        );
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

// OFFSET: 0x00BEC650
// FUNCTION: fn_19975
void CEffectPrim::RenderGroundArcStep(matrix& wtm) {
  vector3d prevB;
  ZeroVector(prevB);
  vector3d curB;
  ZeroVector(curB);
  vector3d curT;
  ZeroVector(curT);
  vector3d prevT;
  ZeroVector(prevT);
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const int step = this->state.slots[ec].fullDisplayAngle / 20;
    int i = 0;
    for (int offset = 0; offset <= this->state.slots[ec].fullDisplayAngle; offset += step) {
      int angle = this->state.slots[ec].rotStart + offset;
      angle -= angle / 360 * 360;
      if (this->state.slots[ec].fullDisplayAngle == 360 && i == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      curB.x = this->state.slots[ec].distance * cosine;
      curB.z = this->state.slots[ec].distance * sine;
      if (this->state.slots[ec].maxHeight == 6.001f) {
        curB.y = -2.0f;
      } else if (this->state.slots[ec].maxHeight == 24.001f) {
        curB.y = -1.0f;
      } else {
        curB.y = 0.0f;
      }

      const float riseX = this->state.slots[ec].height[i] * g_cosTable[this->state.slots[ec].riseAngle];
      const float riseY = this->state.slots[ec].height[i] * g_sinTable[this->state.slots[ec].riseAngle];
      curT.x = riseX * cosine + curB.x;
      curT.z = riseX * sine + curB.z;
      if (this->state.slots[ec].maxHeight == 6.001f) {
        curT.y = -(2.0f + riseY);
      } else if (this->state.slots[ec].maxHeight == 24.001f) {
        curT.y = -(g_projectionDepthNumerator + riseY);
      } else {
        curT.y = -riseY;
      }

      if (i > 0) {
        this->RenderTeiRect(
          &rpCnt, i - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, prevB, curB, curT, prevT, wtm,
          static_cast<char>(this->state.slots[ec].process % this->state.totalTexture)
        );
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

// OFFSET: 0x00BEC960
// FUNCTION: fn_19976
__declspec(safebuffers) void CEffectPrim::RenderSegmentSprites(matrix& wtm) {
  CSprRes* sprite = this->GetSprite();
  CActRes* action = this->GetActRes();

  for (int ec = 0; ec < 4; ++ec) {
    for (int seg = 0; seg < this->state.numSegment; ++seg) {
      vector3d position = this->state.records[seg].position + this->state.slots[ec].vecBNow;
      float yDepth = position.y;
      float xDepth = position.x;
      yDepth *= wtm.values[5];
      xDepth *= wtm.values[2];
      const float depth = yDepth + xDepth + position.z * wtm.values[8] + wtm.values[11];

      float screenX;
      float screenY;
      float reciprocalDepth;
      g_renderer->ProjectViewport(&position.x, wtm.values, &screenX, &screenY, &reciprocalDepth);
      const float distanceScale = g_renderer->ScaleDistance(reciprocalDepth);

      const ActionFrame& frame = action->Frame(this->render.previousAnimation, this->render.curMotion);
      for (int index = 0; index < frame.cellCount; ++index) {
        const SpriteFrameCell& cell = frame.Cell(index);
        if (cell.image == -1) {
          continue;
        }

        const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
        const float top = static_cast<float>(cell.y * static_cast<double>(this->state.records[seg].scale) * cell.scaleY * distanceScale + screenY);
        const float bottom = static_cast<float>(((image->doubleHeight + 1) * image->height + cell.y) * static_cast<double>(this->state.records[seg].scale) * cell.scaleY * distanceScale + screenY);
        if (top >= static_cast<float>(g_renderer->viewport.height) || bottom <= 0.0f) {
          continue;
        }

        float left;
        float right;
        if ((cell.mirrored & 1) != 0) {
          left = static_cast<float>(((image->doubleWidth + 1) * image->width + cell.x) * static_cast<double>(this->state.records[seg].scale) * cell.scaleX * distanceScale + screenX);
          right = static_cast<float>(cell.x * static_cast<double>(this->state.records[seg].scale) * cell.scaleX * distanceScale + screenX);
          if (right >= static_cast<float>(g_renderer->viewport.width) || left <= 0.0f) {
            continue;
          }
        } else {
          left = static_cast<float>(cell.x * static_cast<double>(this->state.records[seg].scale) * cell.scaleX * distanceScale + screenX);
          right = static_cast<float>(((image->doubleWidth + 1) * image->width + cell.x) * static_cast<double>(this->state.records[seg].scale) * cell.scaleX * distanceScale + screenX);
          if (left >= static_cast<float>(g_renderer->viewport.width) || right <= 0.0f) {
            continue;
          }
        }

        short alpha = static_cast<short>(cell.colorChannels.alpha * 0.85f);
        SpriteQuad quad;
        quad.top = top;
        quad.bottom = bottom;
        quad.left = left;
        quad.right = right;
        quad.image = image;
        quad.bottomRhw = 1.0f / ((bottom - screenY) * g_tangent + depth) + 0.0001f;
        quad.topRhw = 1.0f / ((top - screenY) * g_tangent + depth) + 0.0001f;
        if ((this->state.pattern & 0x200) != 0) {
          if (this->state.slots[ec].flag1[0] == 0) {
            quad.color = (((((alpha << 8) + cell.colorChannels.red) << 8) + cell.colorChannels.green) << 8) + cell.colorChannels.blue;
          } else if (this->state.slots[ec].flag1[0] == 1) {
            quad.color = (alpha << 24) + 0x3737FF;
          }
        } else {
          quad.color = this->state.records[seg].color;
        }
        quad.angle = static_cast<float>(cell.rotation) + this->state.roll;
        this->DrawQuad(quad, sprite->palette, 5, 0.0f, 0.0f, 0);

        alpha = static_cast<short>(cell.colorChannels.alpha * 0.5f);
        quad.image = image;
        quad.top -= 4.0f;
        quad.bottom += 4.0f;
        quad.left -= 4.0f;
        quad.right += 4.0f;
        quad.bottomRhw = 1.0f / ((bottom - screenY) * g_tangent + depth) + 0.0002f;
        quad.topRhw = 1.0f / ((top - screenY) * g_tangent + depth) + 0.0002f;
        if ((this->state.pattern & 0x200) != 0) {
          if (this->state.slots[ec].flag1[0] == 0) {
            quad.color = (((alpha << 8) + cell.colorChannels.red) << 16) + 0x3737;
          } else if (this->state.slots[ec].flag1[0] == 1) {
            quad.color = (alpha << 24) + 0x3737FF;
          }
        } else {
          quad.color = this->state.records[seg].color;
        }
        quad.angle = static_cast<float>(cell.rotation) + this->state.roll;
        this->DrawQuad(quad, sprite->palette, 5, 0.0f, 0.0f, 0);
      }
    }
  }
}

// OFFSET: 0x00BECEB0
// FUNCTION: fn_19977
void CEffectPrim::RenderGroundSquare(matrix& wtm) {
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    int angle = this->state.slots[ec].rotStart;
    float cosA = g_cosTable[angle];
    float sinA = g_sinTable[angle];
    const double radius = (g_sinTable[this->state.slots[ec].riseAngle] + 1.0f) * (this->state.slots[ec].distance * 0.1f) + this->state.slots[ec].distance * 0.8;

    this->state.slots[ec].vecBPre.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecBPre.z = static_cast<float>(sinA * radius);
    this->state.slots[ec].vecBPre.y = this->state.slots[ec].height[0];
    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }
    cosA = g_cosTable[angle];
    sinA = g_sinTable[angle];
    this->state.slots[ec].vecBNow.y = this->state.slots[ec].height[0];
    this->state.slots[ec].vecBNow.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecBNow.z = static_cast<float>(sinA * radius);
    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }
    cosA = g_cosTable[angle];
    sinA = g_sinTable[angle];
    this->state.slots[ec].vecTNow.y = this->state.slots[ec].height[0];
    this->state.slots[ec].vecTNow.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecTNow.z = static_cast<float>(sinA * radius);
    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }
    cosA = g_cosTable[angle];
    sinA = g_sinTable[angle];
    this->state.slots[ec].vecTPre.y = this->state.slots[ec].height[0];
    this->state.slots[ec].vecTPre.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecTPre.z = static_cast<float>(sinA * radius);

    const short alpha = this->state.slots[ec].alphaB;
    if (this->state.slots[ec].height[2] == 1.0f) {
      this->RenderTeiRect(
        &rpCnt, alpha, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 1,
        static_cast<char>(this->state.slots[ec].height[1]), 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
    } else {
      this->RenderTeiRect(
        &rpCnt, alpha, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0,
        static_cast<char>(this->state.slots[ec].height[1]), 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
    }
  }
}

// OFFSET: 0x00BED140
// FUNCTION: fn_19978
void CEffectPrim::RenderGroundSquareBlend(matrix& wtm) {
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const int angle = this->state.slots[ec].rotStart;
    float cosA = g_cosTable[angle];
    float sinA = g_sinTable[angle];
    const double radius = (g_sinTable[this->state.slots[ec].riseAngle] + 1.0f) * (this->state.slots[ec].distance * 0.1f) + this->state.slots[ec].distance * 0.8;

    this->state.slots[ec].vecBPre.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecBPre.z = static_cast<float>(sinA * radius);
    this->state.slots[ec].vecBPre.y = this->state.slots[ec].height[0];
    int angle2 = angle + (angle < 270 ? 90 : -270);
    cosA = g_cosTable[angle2];
    sinA = g_sinTable[angle2];
    this->state.slots[ec].vecBNow.y = this->state.slots[ec].height[0];
    this->state.slots[ec].vecBNow.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecBNow.z = static_cast<float>(sinA * radius);
    angle2 += angle2 + 90 < 360 ? 90 : -270;
    cosA = g_cosTable[angle2];
    sinA = g_sinTable[angle2];
    this->state.slots[ec].vecTNow.y = this->state.slots[ec].height[0];
    this->state.slots[ec].vecTNow.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecTNow.z = static_cast<float>(sinA * radius);
    const int angle4 = angle2 + (angle2 + 90 < 360 ? 90 : -270);
    cosA = g_cosTable[angle4];
    sinA = g_sinTable[angle4];
    this->state.slots[ec].vecTPre.y = this->state.slots[ec].height[0];
    this->state.slots[ec].vecTPre.x = static_cast<float>(cosA * radius);
    this->state.slots[ec].vecTPre.z = static_cast<float>(sinA * radius);

    short alpha = static_cast<short>(this->state.slots[ec].process % 256 * 2);
    if (alpha > 255) {
      alpha = 511 - alpha;
    }

    this->RenderTeiRect(
      &rpCnt, alpha, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f,
      1.0f, 0
    );
    this->RenderTeiRect(
      &rpCnt, 255 - alpha, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 1, 1, 0, 255, 255, 255, 0.0f, 1.0f,
      0.0f, 1.0f, 0
    );
  }
}

// OFFSET: 0x00BED490
// FUNCTION: fn_19979
__declspec(safebuffers) void CEffectPrim::RenderJitterQuads(matrix& wtm) {
  vector3d vec1;
  ZeroVector(vec1);
  vector3d vec2;
  ZeroVector(vec2);
  vector3d vec3;
  ZeroVector(vec3);
  vector3d vec4;
  ZeroVector(vec4);
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    if (this->state.slots[ec].height[8] >= 360.0f || this->state.slots[ec].height[8] < 0.0f) {
      this->state.slots[ec].height[8] = 0.0f;
    }

    int angle = this->state.slots[ec].fullDisplayAngle;
    const float radius = this->state.slots[ec].distance * g_sinTable[static_cast<int>(this->state.slots[ec].height[8])] * 0.05f + this->state.slots[ec].distance;
    vec1.x = radius * g_cosTable[angle];
    vec1.y = 0.0f;
    vec1.z = radius * g_sinTable[angle];
    angle += rand() % 16 + 85;
    if (angle >= 360) {
      angle -= 360;
    }
    if (angle < 0) {
      angle += 360;
    }
    vec2.x = radius * g_cosTable[angle];
    vec2.y = 0.0f;
    vec2.z = radius * g_sinTable[angle];
    angle += rand() % 16 + 85;
    if (angle >= 360) {
      angle -= 360;
    }
    if (angle < 0) {
      angle += 360;
    }
    vec3.x = radius * g_cosTable[angle];
    vec3.y = 0.0f;
    vec3.z = radius * g_sinTable[angle];
    angle += rand() % 16 + 85;
    if (angle >= 360) {
      angle -= 360;
    }
    if (angle < 0) {
      angle += 360;
    }
    vec4.x = radius * g_cosTable[angle];
    vec4.y = 0.0f;
    vec4.z = radius * g_sinTable[angle];
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    vec1.x = this->state.slots[ec].vecBNow.x + vec1.x;
    vec1.y = this->state.slots[ec].vecBNow.y + vec1.y;
    vec1.z = this->state.slots[ec].vecBNow.z + vec1.z;
    vec2.x = this->state.slots[ec].vecBNow.x + vec2.x;
    vec2.y = this->state.slots[ec].vecBNow.y + vec2.y;
    vec2.z = this->state.slots[ec].vecBNow.z + vec2.z;
    vec3.x = this->state.slots[ec].vecBNow.x + vec3.x;
    vec3.y = this->state.slots[ec].vecBNow.y + vec3.y;
    vec3.z = this->state.slots[ec].vecBNow.z + vec3.z;
    vec4.x = this->state.slots[ec].vecBNow.x + vec4.x;
    vec4.y = this->state.slots[ec].vecBNow.y + vec4.y;
    vec4.z = this->state.slots[ec].vecBNow.z + vec4.z;

    switch (this->state.slots[0].flag1[1]) {
    case JITTER_QUAD_BLUE_GLOW:
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x + 0.2f, vec2.y + 0.0f, vec2.z + 0.0f}, vector3d{vec1.x + 0.2f, vec1.y + 0.0f, vec1.z + 0.0f},
        vector3d{vec4.x + 0.2f, vec4.y + 0.0f, vec4.z + 0.0f}, vector3d{vec3.x + 0.2f, vec3.y + 0.0f, vec3.z + 0.0f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x - 0.2f, vec2.y - 0.0f, vec2.z - 0.0f}, vector3d{vec1.x - 0.2f, vec1.y - 0.0f, vec1.z - 0.0f},
        vector3d{vec4.x - 0.2f, vec4.y - 0.0f, vec4.z - 0.0f}, vector3d{vec3.x - 0.2f, vec3.y - 0.0f, vec3.z - 0.0f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x + 0.0f, vec2.y + 0.0f, vec2.z + 0.2f}, vector3d{vec1.x + 0.0f, vec1.y + 0.0f, vec1.z + 0.2f},
        vector3d{vec4.x + 0.0f, vec4.y + 0.0f, vec4.z + 0.2f}, vector3d{vec3.x + 0.0f, vec3.y + 0.0f, vec3.z + 0.2f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x - 0.0f, vec2.y - 0.0f, vec2.z - 0.2f}, vector3d{vec1.x - 0.0f, vec1.y - 0.0f, vec1.z - 0.2f},
        vector3d{vec4.x - 0.0f, vec4.y - 0.0f, vec4.z - 0.2f}, vector3d{vec3.x - 0.0f, vec3.y - 0.0f, vec3.z - 0.2f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      break;
    case JITTER_QUAD_WHITE_ADDITIVE:
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x + 0.2f, vec2.y + 0.0f, vec2.z + 0.0f}, vector3d{vec1.x + 0.2f, vec1.y + 0.0f, vec1.z + 0.0f},
        vector3d{vec4.x + 0.2f, vec4.y + 0.0f, vec4.z + 0.0f}, vector3d{vec3.x + 0.2f, vec3.y + 0.0f, vec3.z + 0.0f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x - 0.2f, vec2.y - 0.0f, vec2.z - 0.0f}, vector3d{vec1.x - 0.2f, vec1.y - 0.0f, vec1.z - 0.0f},
        vector3d{vec4.x - 0.2f, vec4.y - 0.0f, vec4.z - 0.0f}, vector3d{vec3.x - 0.2f, vec3.y - 0.0f, vec3.z - 0.0f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x + 0.0f, vec2.y + 0.0f, vec2.z + 0.2f}, vector3d{vec1.x + 0.0f, vec1.y + 0.0f, vec1.z + 0.2f},
        vector3d{vec4.x + 0.0f, vec4.y + 0.0f, vec4.z + 0.2f}, vector3d{vec3.x + 0.0f, vec3.y + 0.0f, vec3.z + 0.2f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x - 0.0f, vec2.y - 0.0f, vec2.z - 0.2f}, vector3d{vec1.x - 0.0f, vec1.y - 0.0f, vec1.z - 0.2f},
        vector3d{vec4.x - 0.0f, vec4.y - 0.0f, vec4.z - 0.2f}, vector3d{vec3.x - 0.0f, vec3.y - 0.0f, vec3.z - 0.2f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      break;
    default:
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x + 0.2f, vec2.y + 0.0f, vec2.z + 0.0f}, vector3d{vec1.x + 0.2f, vec1.y + 0.0f, vec1.z + 0.0f},
        vector3d{vec4.x + 0.2f, vec4.y + 0.0f, vec4.z + 0.0f}, vector3d{vec3.x + 0.2f, vec3.y + 0.0f, vec3.z + 0.0f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x - 0.2f, vec2.y - 0.0f, vec2.z - 0.0f}, vector3d{vec1.x - 0.2f, vec1.y - 0.0f, vec1.z - 0.0f},
        vector3d{vec4.x - 0.2f, vec4.y - 0.0f, vec4.z - 0.0f}, vector3d{vec3.x - 0.2f, vec3.y - 0.0f, vec3.z - 0.0f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x + 0.0f, vec2.y + 0.0f, vec2.z + 0.2f}, vector3d{vec1.x + 0.0f, vec1.y + 0.0f, vec1.z + 0.2f},
        vector3d{vec4.x + 0.0f, vec4.y + 0.0f, vec4.z + 0.2f}, vector3d{vec3.x + 0.0f, vec3.y + 0.0f, vec3.z + 0.2f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB / 2, vector3d{vec2.x - 0.0f, vec2.y - 0.0f, vec2.z - 0.2f}, vector3d{vec1.x - 0.0f, vec1.y - 0.0f, vec1.z - 0.2f},
        vector3d{vec4.x - 0.0f, vec4.y - 0.0f, vec4.z - 0.2f}, vector3d{vec3.x - 0.0f, vec3.y - 0.0f, vec3.z - 0.2f}, wtm, 0,
        this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
      break;
    }
  }
}

// OFFSET: 0x00BEFD80
// FUNCTION: fn_19983
void CEffectPrim::RenderFanWedge(matrix& wtm) {
  vector3d tip{};
  vector3d left{};
  vector3d right{};
  vector3d back{};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    int angle = this->state.slots[ec].riseAngle - 7;
    if (angle < 0) {
      angle += 360;
    }
    float cs = g_cosTable[angle];
    float sn = g_sinTable[angle];
    left.x = cs * this->state.slots[ec].distance;
    left.z = sn * this->state.slots[ec].distance;
    float dist = left.x;
    cs = g_cosTable[this->state.slots[ec].rotStart];
    sn = g_sinTable[this->state.slots[ec].rotStart];
    left.x = cs * dist;
    left.y = sn * dist;
    left.y += this->state.slots[ec].height[0];

    angle = this->state.slots[ec].riseAngle + 7;
    if (angle >= 360) {
      angle -= 360;
    }
    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    right.x = cs * this->state.slots[ec].distance;
    right.z = sn * this->state.slots[ec].distance;
    dist = right.x;
    cs = g_cosTable[this->state.slots[ec].rotStart];
    sn = g_sinTable[this->state.slots[ec].rotStart];
    right.x = cs * dist;
    right.y = sn * dist;
    right.y += this->state.slots[ec].height[0];

    angle = this->state.slots[ec].riseAngle - 270;
    if (angle < 0) {
      angle += 360;
    }
    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    back.x = cs * 7.0f;
    back.z = sn * 7.0f;
    dist = back.x;
    cs = g_cosTable[this->state.slots[ec].rotStart];
    sn = g_sinTable[this->state.slots[ec].rotStart];
    back.x = cs * dist;
    back.y = sn * dist;
    back.y += this->state.slots[ec].height[0];

    angle = this->state.slots[ec].riseAngle - 90;
    if (angle < 0) {
      angle += 360;
    }
    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    tip.x = cs * 7.0f;
    tip.z = sn * 7.0f;
    dist = tip.x;
    cs = g_cosTable[this->state.slots[ec].rotStart];
    sn = g_sinTable[this->state.slots[ec].rotStart];
    tip.x = cs * dist;
    tip.y = sn * dist;
    tip.y += this->state.slots[ec].height[0];

    this->RenderTeiRect(
      &rpCnt, this->state.slots[ec].alphaB, tip, left, right, back, wtm, 0, static_cast<unsigned char>(this->state.slots[ec].height[1]), 0, 105,
      105, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
    );
  }
}

// OFFSET: 0x00BF1210
// FUNCTION: fn_19986
void CEffectPrim::RenderFanSlice(matrix& wtm) {
  vector3d center2{};
  vector3d left{};
  vector3d right{};
  vector3d center{};
  int rpCnt = 0;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    int angle = this->state.slots[ec].riseAngle - 5;
    if (angle < 0) {
      angle += 360;
    }
    float cs = g_cosTable[angle];
    float sn = g_sinTable[angle];
    left.x = cs * this->state.slots[ec].distance;
    left.z = sn * this->state.slots[ec].distance;
    float dist = left.x;
    cs = g_cosTable[this->state.slots[ec].rotStart];
    sn = g_sinTable[this->state.slots[ec].rotStart];
    left.x = cs * dist;
    left.y = sn * dist;
    left.y += this->state.slots[ec].height[0];

    angle = this->state.slots[ec].riseAngle + 5;
    if (angle >= 360) {
      angle -= 360;
    }
    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    right.x = cs * this->state.slots[ec].distance;
    right.z = sn * this->state.slots[ec].distance;
    dist = right.x;
    cs = g_cosTable[this->state.slots[ec].rotStart];
    sn = g_sinTable[this->state.slots[ec].rotStart];
    right.x = cs * dist;
    right.y = sn * dist;
    right.y += this->state.slots[ec].height[0];

    center.x = 0.0f;
    center.z = 0.0f;
    center.y = this->state.slots[ec].height[0];
    center2.x = 0.0f;
    center2.z = 0.0f;
    center2.y = this->state.slots[ec].height[0];

    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, left, right, center, center2, wtm, 0, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
  }
}

// OFFSET: 0x00BF0010
// FUNCTION: fn_19984
void CEffectPrim::RenderFanTrail(matrix& wtm) {
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    const int angle = this->state.slots[ec].riseAngle;
    const float size = this->state.slots[ec].maxHeight;
    int side[2];
    side[0] = angle - 20;
    side[1] = angle + 20;
    const int leftAngle = side[0] < 0 ? side[0] + 360 : side[0];

    vector3d left;
    left.x = size * g_cosTable[leftAngle];
    left.z = size * g_sinTable[leftAngle];
    const float leftX = left.x;
    left.x = leftX * g_cosTable[this->state.slots[ec].rotStart];
    left.y = leftX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];

    const float rotCos = g_cosTable[this->state.slots[ec].rotStart];
    const float rotSin = g_sinTable[this->state.slots[ec].rotStart];
    const int rightAngle = side[1] >= 360 ? side[1] - 360 : side[1];
    vector3d right;
    right.x = size * g_cosTable[rightAngle];
    right.z = size * g_sinTable[rightAngle];
    const float rightX = right.x;
    right.x = rightX * rotCos;
    right.y = rightX * rotSin + this->state.slots[ec].height[0];

    const int backRightAngle = side[1] - 180 < 0 ? side[1] - 180 + 360 : side[1] - 180;
    vector3d backRight;
    backRight.x = size * g_cosTable[backRightAngle];
    backRight.z = size * g_sinTable[backRightAngle];
    const float backRightX = backRight.x;
    backRight.x = backRightX * rotCos;
    backRight.y = backRightX * rotSin + this->state.slots[ec].height[0];

    const int backLeftRaw = side[0] + 180;
    const int backLeftAngle = backLeftRaw >= 360 ? backLeftRaw - 360 : backLeftRaw;
    vector3d backLeft;
    backLeft.x = size * g_cosTable[backLeftAngle];
    backLeft.z = size * g_sinTable[backLeftAngle];
    const float backLeftX = backLeft.x;
    backLeft.x = backLeftX * rotCos;
    backLeft.y = backLeftX * rotSin + this->state.slots[ec].height[0];

    const float dirCos = g_cosTable[angle];
    const float dirSin = g_sinTable[angle];

    for (short step = 0; step < 6; ++step) {
      const float dist = step * this->state.slots[ec].maxHeight + this->state.slots[ec].distance;
      const float offX = dist * dirCos;
      const float offZ = dist * dirSin;
      if (dist > 100.0f) {
        break;
      }

      if (dist > 0.0f) {
        this->RenderTeiRect(
          &rpCnt, this->state.slots[ec].alphaB, vector3d{backRight.x + offX, backRight.y + 0.0f, backRight.z + offZ}, vector3d{left.x + offX, left.y + 0.0f, left.z + offZ}, vector3d{right.x + offX, right.y + 0.0f, right.z + offZ}, vector3d{backLeft.x + offX, backLeft.y + 0.0f, backLeft.z + offZ}, wtm, 0,
          static_cast<unsigned char>(this->state.slots[ec].height[1]), 0, 105, 105, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
        );
      }
    }
  }
}

// OFFSET: 0x00BF0370
// FUNCTION: fn_19985
void CEffectPrim::RenderCurvedFanTrail(matrix& wtm) {
  vector3d vec1{};
  vector3d vec2{};
  vector3d vec3{};
  vector3d vec4{};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }
    for (short step = 0; step < 7; ++step) {
      const float dist = step * this->state.slots[ec].maxHeight + this->state.slots[ec].distance;
      short angle = this->state.slots[ec].riseAngle;
      if (dist > 20.0f) {
        angle += 5;
      }
      if (dist > 33.0f) {
        angle += 5;
      }
      if (dist > 46.0f) {
        angle += 5;
      }
      if (dist > 59.0f) {
        angle += 5;
      }
      if (dist > 71.0f) {
        angle += 5;
      }
      if (dist > 84.0f) {
        angle += 5;
      }
      if (angle >= 360) {
        angle -= 360;
      }

      int side[2];
      side[0] = angle - 15;
      int backLeftAngle = side[0];
      const int leftAngle = side[0] < 0 ? side[0] + 360 : side[0];
      vector3d left;
      left.x = this->state.slots[ec].maxHeight * g_cosTable[leftAngle];
      left.z = this->state.slots[ec].maxHeight * g_sinTable[leftAngle];
      const float leftX = left.x;
      left.x = leftX * g_cosTable[this->state.slots[ec].rotStart];
      left.y = leftX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];
      side[1] = angle + 15;
      const int rightAngle = side[1] >= 360 ? side[1] - 360 : side[1];
      vector3d right;
      right.x = this->state.slots[ec].maxHeight * g_cosTable[rightAngle];
      right.z = this->state.slots[ec].maxHeight * g_sinTable[rightAngle];
      const float rightX = right.x;
      right.x = rightX * g_cosTable[this->state.slots[ec].rotStart];
      right.y = rightX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];
      const int backRightAngle = side[1] - 180 < 0 ? side[1] - 180 + 360 : side[1] - 180;
      vector3d backRight;
      backRight.x = this->state.slots[ec].maxHeight * g_cosTable[backRightAngle];
      backRight.z = this->state.slots[ec].maxHeight * g_sinTable[backRightAngle];
      const float backRightX = backRight.x;
      backRight.x = backRightX * g_cosTable[this->state.slots[ec].rotStart];
      backRight.y = backRightX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];
      backLeftAngle += 180;
      if (backLeftAngle >= 360) {
        backLeftAngle -= 360;
      }
      vector3d backLeft;
      backLeft.x = this->state.slots[ec].maxHeight * g_cosTable[backLeftAngle];
      backLeft.z = this->state.slots[ec].maxHeight * g_sinTable[backLeftAngle];
      const float backLeftX = backLeft.x;
      backLeft.x = backLeftX * g_cosTable[this->state.slots[ec].rotStart];
      backLeft.y = backLeftX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];

      float remain = dist;
      int dir = this->state.slots[ec].riseAngle;
      vector3d bend0{};
      if (dist > 20.0f) {
        remain = dist - 20.0f;
        bend0.x = g_cosTable[dir] * 20.0f;
        bend0.z = g_sinTable[dir] * 20.0f;
      }
      vector3d bend1{};
      if (dist > 33.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep33;
        bend1.x = g_cosTable[dir] * 13.0f;
        bend1.z = g_sinTable[dir] * 13.0f;
      }
      vector3d bend2{};
      if (dist > 46.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep46;
        bend2.x = g_cosTable[dir] * 13.0f;
        bend2.z = g_sinTable[dir] * 13.0f;
      }
      vector3d bend3{};
      if (dist > 59.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep59;
        bend3.x = g_cosTable[dir] * 13.0f;
        bend3.z = g_sinTable[dir] * 13.0f;
      }
      vector3d bend4{};
      if (dist > 71.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep71;
        bend4.x = g_cosTable[dir] * 12.0f;
        bend4.z = g_sinTable[dir] * 12.0f;
      }
      vector3d bend5{};
      if (dist > 84.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep84;
        bend5.x = g_cosTable[dir] * 13.0f;
        bend5.z = g_sinTable[dir] * 13.0f;
      }
      if (dist > 20.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
      }
      vector3d tail;
      tail.x = remain * g_cosTable[dir];
      tail.y = 0.0f;
      tail.z = remain * g_sinTable[dir];

      vec1 = bend0 + backRight + bend1 + bend2 + bend3 + bend4 + bend5 + tail;
      vec2 = bend0 + left + bend1 + bend2 + bend3 + bend4 + bend5 + tail;
      vec3 = bend0 + right + bend1 + bend2 + bend3 + bend4 + bend5 + tail;
      vec4 = bend0 + backLeft + bend1 + bend2 + bend3 + bend4 + bend5 + tail;

      if (dist > 100.0f) {
        break;
      }

      if (dist > 0.0f) {
        this->RenderTeiRect(
          &rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, static_cast<unsigned char>(this->state.slots[ec].height[1]), 0,
          65, 65, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
        );
      }
    }

    for (short step = 0; step < 7; ++step) {
      const float dist = step * this->state.slots[ec].maxHeight + this->state.slots[ec].height[10];
      short angle = this->state.slots[ec].riseAngle;
      if (dist > 20.0f) {
        angle += 5;
      }
      if (dist > 33.0f) {
        angle += 5;
      }
      if (dist > 46.0f) {
        angle += 5;
      }
      if (dist > 59.0f) {
        angle += 5;
      }
      if (dist > 71.0f) {
        angle += 5;
      }
      if (dist > 84.0f) {
        angle += 5;
      }
      if (angle >= 360) {
        angle -= 360;
      }

      int side[2];
      side[0] = angle - 25;
      int turn = side[0];
      if (turn < 0) {
        turn += 360;
      }
      vector3d left;
      left.x = this->state.slots[ec].maxHeight * g_cosTable[turn];
      left.z = this->state.slots[ec].maxHeight * g_sinTable[turn];
      const float leftX = left.x;
      left.x = leftX * g_cosTable[this->state.slots[ec].rotStart];
      left.y = leftX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];
      side[1] = angle + 25;
      turn = side[1];
      if (turn >= 360) {
        turn -= 360;
      }
      vector3d right;
      right.x = this->state.slots[ec].maxHeight * g_cosTable[turn];
      right.z = this->state.slots[ec].maxHeight * g_sinTable[turn];
      const float rightX = right.x;
      right.x = rightX * g_cosTable[this->state.slots[ec].rotStart];
      right.y = rightX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];
      side[1] -= 180;
      if (side[1] < 0) {
        side[1] += 360;
      }
      vector3d backRight;
      backRight.x = this->state.slots[ec].maxHeight * g_cosTable[side[1]];
      backRight.z = this->state.slots[ec].maxHeight * g_sinTable[side[1]];
      const float backRightX = backRight.x;
      backRight.x = backRightX * g_cosTable[this->state.slots[ec].rotStart];
      backRight.y = backRightX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];
      side[0] += 180;
      if (side[0] >= 360) {
        side[0] -= 360;
      }
      vector3d backLeft;
      backLeft.x = this->state.slots[ec].maxHeight * g_cosTable[side[0]];
      backLeft.z = this->state.slots[ec].maxHeight * g_sinTable[side[0]];
      const float backLeftX = backLeft.x;
      backLeft.x = backLeftX * g_cosTable[this->state.slots[ec].rotStart];
      backLeft.y = backLeftX * g_sinTable[this->state.slots[ec].rotStart] + this->state.slots[ec].height[0];

      float remain = dist;
      int dir = this->state.slots[ec].riseAngle;
      vector3d bend0{};
      if (dist > 20.0f) {
        bend0.x = g_cosTable[dir] * 20.0f;
        bend0.z = g_sinTable[dir] * 20.0f;
        remain = dist - 20.0f;
      }
      vector3d bend1{};
      if (dist > 33.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep33;
        bend1.x = g_cosTable[dir] * 13.0f;
        bend1.z = g_sinTable[dir] * 13.0f;
      }
      vector3d bend2{};
      if (dist > 46.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep46;
        bend2.x = g_cosTable[dir] * 13.0f;
        bend2.z = g_sinTable[dir] * 13.0f;
      }
      vector3d bend3{};
      if (dist > 59.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep59;
        bend3.x = g_cosTable[dir] * 13.0f;
        bend3.z = g_sinTable[dir] * 13.0f;
      }
      vector3d bend4{};
      if (dist > 71.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep71;
        bend4.x = g_cosTable[dir] * 12.0f;
        bend4.z = g_sinTable[dir] * 12.0f;
      }
      vector3d bend5{};
      if (dist > 84.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
        remain = dist - g_fireflyArcStep84;
        bend5.x = g_cosTable[dir] * 13.0f;
        bend5.z = g_sinTable[dir] * 13.0f;
      }
      if (dist > 20.0f) {
        dir += 5;
        if (dir >= 360) {
          dir -= 360;
        }
      }
      vector3d tail;
      tail.x = remain * g_cosTable[dir];
      tail.y = 0.0f;
      tail.z = remain * g_sinTable[dir];

      vec1 = bend0 + backRight + bend1 + bend2 + bend3 + bend4 + bend5 + tail;
      vec2 = bend0 + left + bend1 + bend2 + bend3 + bend4 + bend5 + tail;
      vec3 = bend0 + right + bend1 + bend2 + bend3 + bend4 + bend5 + tail;
      vec4 = bend0 + backLeft + bend1 + bend2 + bend3 + bend4 + bend5 + tail;

      if (dist > 100.0f) {
        break;
      }

      if (dist > 0.0f) {
        this->RenderTeiRect(
          &rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, static_cast<unsigned char>(this->state.slots[ec].height[1]), 0,
          35, 35, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
        );
      }
    }
  }
}

// OFFSET: 0x00BEE900
// FUNCTION: fn_19980
__declspec(safebuffers) void CEffectPrim::RenderTwinFacingSquares(matrix& wtm) {
  int rpCnt = 0;

  if (this->state.slots[0].life != 1 || this->state.slots[0].alphaB <= 0) {
    return;
  }

  vector3d vec1;
  vector3d vec2;
  vector3d vec3;
  vector3d vec4;
  float cs;
  float sn;

  const float wave = this->state.slots[0].distance * g_sinTable[static_cast<int>(this->state.slots[0].height[8])] * 0.05f;
  float radius = wave + this->state.slots[0].distance;
  int angle = this->state.slots[0].process * 2;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec1.x = radius * cs;
  vec1.z = radius * sn;
  vec1.y = 0.0f;

  angle += 90;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec2.x = radius * cs;
  vec2.z = radius * sn;
  vec2.y = 0.0f;

  angle += 90;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec3.x = radius * cs;
  vec3.z = radius * sn;
  vec3.y = 0.0f;

  angle += 90;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec4.x = radius * cs;
  vec4.z = radius * sn;
  vec4.y = 0.0f;
  this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

  vec1.x += this->state.slots[0].vecBNow.x;
  vec1.y += this->state.slots[0].vecBNow.y;
  vec1.z += this->state.slots[0].vecBNow.z;
  vec2.x += this->state.slots[0].vecBNow.x;
  vec2.y += this->state.slots[0].vecBNow.y;
  vec2.z += this->state.slots[0].vecBNow.z;
  vec3.x += this->state.slots[0].vecBNow.x;
  vec3.y += this->state.slots[0].vecBNow.y;
  vec3.z += this->state.slots[0].vecBNow.z;
  vec4.x += this->state.slots[0].vecBNow.x;
  vec4.y += this->state.slots[0].vecBNow.y;
  vec4.z += this->state.slots[0].vecBNow.z;

  if (this->state.slots[0].flag1[0] == 10) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else if (this->state.slots[0].flag1[0] == 11) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 200, 200, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else if (this->state.slots[0].flag1[0] == 12) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else if (this->state.slots[0].flag1[0] == 13) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 100, 150, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }

  int pulse = this->state.slots[0].process * 5;
  pulse %= 90;
  radius = this->state.slots[0].distance * g_sinTable[static_cast<int>(this->state.slots[0].height[8])] * 0.05f +
           (g_sinTable[pulse] * 2.0f + g_projectionDepthNumerator) * this->state.slots[0].distance;
  angle = this->state.slots[0].process * 2;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec1.x = radius * cs;
  vec1.z = radius * sn;
  vec1.y = 0.0f;

  angle += 90;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec2.x = radius * cs;
  vec2.z = radius * sn;
  vec2.y = 0.0f;

  angle += 90;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec3.x = radius * cs;
  vec3.z = radius * sn;
  vec3.y = 0.0f;

  angle += 90;
  angle %= 360;
  cs = g_cosTable[angle];
  sn = g_sinTable[angle];
  vec4.x = radius * cs;
  vec4.z = radius * sn;
  vec4.y = 0.0f;
  this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

  vec1.x += this->state.slots[0].vecBNow.x;
  vec1.y += this->state.slots[0].vecBNow.y;
  vec1.z += this->state.slots[0].vecBNow.z;
  vec2.x += this->state.slots[0].vecBNow.x;
  vec2.y += this->state.slots[0].vecBNow.y;
  vec2.z += this->state.slots[0].vecBNow.z;
  vec3.x += this->state.slots[0].vecBNow.x;
  vec3.y += this->state.slots[0].vecBNow.y;
  vec3.z += this->state.slots[0].vecBNow.z;
  vec4.x += this->state.slots[0].vecBNow.x;
  vec4.y += this->state.slots[0].vecBNow.y;
  vec4.z += this->state.slots[0].vecBNow.z;

  if (this->state.slots[0].flag1[0] == 10) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 1, 0, 255, 20, 20, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else if (this->state.slots[0].flag1[0] == 11) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 200, 200, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else if (this->state.slots[0].flag1[0] == 12) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else if (this->state.slots[0].flag1[0] == 13) {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 100, 150, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  } else {
    this->RenderTeiRect(&rpCnt, this->state.slots[0].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BEEF80
// FUNCTION: fn_19981
__declspec(safebuffers) void CEffectPrim::RenderPillarSquares(matrix& wtm) {
  int rpCnt = 0;
  EffectPrimitiveSlot& slot = this->state.slots[0];

  if (slot.life != 1 || slot.alphaB <= 0) {
    return;
  }

  vector3d vec1;
  vector3d vec2;
  vector3d vec3;
  vector3d vec4;
  vec1.y = 0.0f;
  vec2.y = 0.0f;
  vec3.y = 0.0f;
  vec4.y = 0.0f;

  float radius = slot.distance * g_sinTable[static_cast<int>(slot.height[8])] * 0.05f + slot.distance;
  vec1.x = radius * g_cosTable[0];
  vec1.z = radius * g_sinTable[0];
  vec2.x = radius * g_cosTable[90];
  vec2.z = radius * g_sinTable[90];
  vec3.x = radius * g_cosTable[180];
  vec3.z = radius * g_sinTable[180];
  vec4.x = radius * g_cosTable[270];
  vec4.z = radius * g_sinTable[270];
  this->Tei_TowardScreen(vec1, vec2, vec3, vec4, slot.alphaT, this->state.slots[1].alphaT);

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
  this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 68, 42, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

  vec1.y = 0.0f;
  vec2.y = 0.0f;
  vec3.y = 0.0f;
  vec4.y = 0.0f;
  radius = slot.distance * g_sinTable[static_cast<int>(slot.height[8])] * 0.05f + slot.distance * 0.5f;
  vec1.x = radius * g_cosTable[0];
  vec1.z = radius * g_sinTable[0];
  vec2.x = radius * g_cosTable[90];
  vec2.z = radius * g_sinTable[90];
  vec3.x = radius * g_cosTable[180];
  vec3.z = radius * g_sinTable[180];
  vec4.x = radius * g_cosTable[270];
  vec4.z = radius * g_sinTable[270];
  this->Tei_TowardScreen(vec1, vec2, vec3, vec4, slot.alphaT, this->state.slots[1].alphaT);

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
  this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 155, 155, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

  for (int ec = 0; ec < 4; ++ec) {
    const int angle = this->state.slots[ec].rotStart;
    const float height = this->state.slots[ec].height[12] * 0.5f;

    const float cosA = g_cosTable[angle];
    const float sinA = g_sinTable[angle];
    this->state.slots[ec].vecTPre.x = cosA * height - sinA * 0.0f;
    this->state.slots[ec].vecTPre.z = sinA * height + cosA * 0.0f;
    this->state.slots[ec].vecTPre.y = height;
    const int opposite = angle + (angle < 180 ? 180 : -180);
    const float cosB = g_cosTable[opposite];
    const float sinB = g_sinTable[opposite];
    this->state.slots[ec].vecTNow.y = height;
    this->state.slots[ec].vecTNow.x = cosB * height - sinB * 0.0f;
    this->state.slots[ec].vecTNow.z = sinB * height + cosB * 0.0f;

    this->state.slots[ec].vecTPre += slot.vecBNow;
    this->state.slots[ec].vecTNow += slot.vecBNow;

    vec1 = this->state.slots[ec].vecTPre;
    vec1.y -= this->state.slots[ec].height[12];
    vec2 = this->state.slots[ec].vecTNow;
    vec2.y -= this->state.slots[ec].height[12];

    unsigned char shade;
    if (ec == 0) {
      shade = 105;
    } else if (ec == 1) {
      shade = 35;
    } else {
      shade = ec == 2 ? 75 : 5;
    }

    if (this->state.slots[ec].height[12] > 0.0f) {
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].riseAngle, this->state.slots[ec].vecTPre, this->state.slots[ec].vecTNow, vec2, vec1, wtm, 0, 1, 0, shade, shade, 255, 0.0f, 1.0f, 0.0f,
        1.0f, 0
      );
    }
  }
}

// OFFSET: 0x00BEF6C0
// FUNCTION: fn_19982
void CEffectPrim::RenderBladeFins(matrix& wtm) {
  vector3d base{};
  vector3d outer{};
  vector3d inner{};
  vector3d base2{};
  int rpCnt = 0;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    base2.x = 0.0f;
    base2.y = -6.0f;
    base2.z = 0.0f;
    base.x = 0.0f;
    base.y = -6.0f;
    base.z = 0.0f;
    outer.y = -6.0f;
    inner.y = -6.0f;

    int angle = this->state.slots[ec].riseAngle - 25;
    if (angle < 0) {
      angle += 360;
    }
    inner.x = this->state.slots[ec].height[0] * g_cosTable[angle];
    inner.z = this->state.slots[ec].height[0] * g_sinTable[angle];
    angle -= 90;
    if (angle < 0) {
      angle += 360;
    }
    outer.x = this->state.slots[ec].maxHeight * g_cosTable[angle] + inner.x;
    outer.z = this->state.slots[ec].maxHeight * g_sinTable[angle] + inner.z;

    if (this->state.slots[ec].flag1[0] == 1) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB / 4, base, outer, inner, base2, wtm, 1, 0, 0, 255, 89, 182, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, base, outer, inner, base2, wtm, 0, 0, 0, 255, 25, 25, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 2) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB / 4, base, outer, inner, base2, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, base, outer, inner, base2, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB / 4, base, outer, inner, base2, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, base, outer, inner, base2, wtm, 0, 0, 0, 25, 25, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    }

    angle = this->state.slots[ec].riseAngle + 25;
    if (angle >= 360) {
      angle -= 360;
    }
    inner.x = this->state.slots[ec].height[0] * g_cosTable[angle];
    inner.z = this->state.slots[ec].height[0] * g_sinTable[angle];
    angle -= 90;
    if (angle < 0) {
      angle += 360;
    }
    outer.x = this->state.slots[ec].maxHeight * g_cosTable[angle] + inner.x;
    outer.z = this->state.slots[ec].maxHeight * g_sinTable[angle] + inner.z;

    if (this->state.slots[ec].flag1[0] == 1) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB / 4, base, outer, inner, base2, wtm, 1, 0, 0, 255, 89, 182, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, base, outer, inner, base2, wtm, 0, 0, 0, 255, 25, 25, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 2) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB / 4, base, outer, inner, base2, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, base, outer, inner, base2, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB / 4, base, outer, inner, base2, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, base, outer, inner, base2, wtm, 0, 0, 0, 25, 25, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    }
  }
}

// OFFSET: 0x00BF1400
// FUNCTION: fn_19987
void CEffectPrim::RenderPolygonFrames(matrix& wtm) {
  vector3d p0;
  ZeroVector(p0);
  vector3d p1;
  ZeroVector(p1);
  vector3d p2;
  ZeroVector(p2);
  vector3d p3;
  ZeroVector(p3);
  int rpCnt = 0;
  float radius;
  float top;
  int angle;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    radius = slot.distance;
    angle = slot.fullDisplayAngle;
    p0.x = radius * g_cosTable[angle];
    p0.y = 0.0f;
    p0.z = radius * g_sinTable[angle];
    if (slot.height[10] == 0.0f) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 1.0f) {
      angle -= 60;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 2.0f) {
      angle -= 130;
      if (angle < 0) {
        angle += 360;
      }
    }
    p1.x = radius * g_cosTable[angle];
    p1.y = 0.0f;
    p1.z = radius * g_sinTable[angle];
    if (slot.height[10] == 0.0f) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 1.0f) {
      angle -= 120;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 2.0f) {
      angle -= 50;
      if (angle < 0) {
        angle += 360;
      }
    }
    p2.x = radius * g_cosTable[angle];
    p2.y = 0.0f;
    p2.z = radius * g_sinTable[angle];
    if (slot.height[10] == 0.0f) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 1.0f) {
      angle -= 60;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 2.0f) {
      angle -= 130;
      if (angle < 0) {
        angle += 360;
      }
    }
    p3.x = radius * g_cosTable[angle];
    p3.y = 0.0f;
    p3.z = radius * g_sinTable[angle];

    top = p1.z > p0.z ? p1.z : p0.z;
    top = p2.z > top ? p2.z : top;
    top = p3.z > top ? p3.z : top;
    p0.z -= top;
    p1.z -= top;
    p2.z -= top;
    p3.z -= top;
    this->Tei_TowardScreen(p0, p1, p2, p3, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    p0 += slot.vecBNow;
    p1 += slot.vecBNow;
    p2 += slot.vecBNow;
    p3 += slot.vecBNow;

    switch (slot.flag1[2]) {
    case POLYGON_FRAME_UNKNOWN_0:
    case POLYGON_FRAME_UNKNOWN_3:
      this->RenderTeiRect(&rpCnt, slot.alphaB, p0, p1, p2, p3, wtm, 1, slot.flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      break;
    case POLYGON_FRAME_GREEN:
      this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p0, p3, p2, wtm, 0, slot.flag1[0], 1, 205, 255, 205, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      break;
    case POLYGON_FRAME_RED_GLOW:
      this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p0, p3, p2, wtm, 0, slot.flag1[0], 1, 255, 5, 5, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p0, p3, p2, wtm, 0, slot.flag1[0], 1, 255, 155, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      break;
    case POLYGON_FRAME_PALE_GREEN:
      this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p0, p3, p2, wtm, 1, slot.flag1[0], 1, 225, 255, 225, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      break;
    }

    radius = slot.distance * g_sinTable[static_cast<int>(slot.height[8])] * 0.05f + slot.distance;
    angle = slot.fullDisplayAngle;
    p0.x = radius * g_cosTable[angle];
    p0.y = 0.0f;
    p0.z = radius * g_sinTable[angle];
    if (slot.height[10] == 0.0f) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 1.0f) {
      angle -= 60;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 2.0f) {
      angle -= 130;
      if (angle < 0) {
        angle += 360;
      }
    }
    p1.x = radius * g_cosTable[angle];
    p1.y = 0.0f;
    p1.z = radius * g_sinTable[angle];
    if (slot.height[10] == 0.0f) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 1.0f) {
      angle -= 120;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 2.0f) {
      angle -= 50;
      if (angle < 0) {
        angle += 360;
      }
    }
    p2.x = radius * g_cosTable[angle];
    p2.y = 0.0f;
    p2.z = radius * g_sinTable[angle];
    if (slot.height[10] == 0.0f) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 1.0f) {
      angle -= 60;
      if (angle < 0) {
        angle += 360;
      }
    } else if (slot.height[10] == 2.0f) {
      angle -= 130;
      if (angle < 0) {
        angle += 360;
      }
    }
    p3.x = radius * g_cosTable[angle];
    p3.y = 0.0f;
    p3.z = radius * g_sinTable[angle];

    top = p1.z > p0.z ? p1.z : p0.z;
    top = p2.z > top ? p2.z : top;
    top = p3.z > top ? p3.z : top;
    p0.z -= top;
    p1.z -= top;
    p2.z -= top;
    p3.z -= top;
    this->Tei_TowardScreen(p0, p1, p2, p3, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    p0 += slot.vecBNow;
    p1 += slot.vecBNow;
    p2 += slot.vecBNow;
    p3 += slot.vecBNow;

    switch (slot.flag1[2]) {
    case POLYGON_FRAME_UNKNOWN_0:
    case POLYGON_FRAME_UNKNOWN_3:
      this->RenderTeiRect(&rpCnt, slot.alphaB, p0, p1, p2, p3, wtm, 1, slot.flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      break;
    case POLYGON_FRAME_GREEN:
      this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p0, p3, p2, wtm, 0, slot.flag1[0], 1, 105, 255, 105, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      break;
    case POLYGON_FRAME_RED_GLOW:
      this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p0, p3, p2, wtm, 0, slot.flag1[0], 1, 255, 5, 5, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p0, p3, p2, wtm, 0, slot.flag1[0], 1, 255, 155, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      break;
    }
  }
}

// OFFSET: 0x00BF6AD0
// FUNCTION: fn_20000
__declspec(safebuffers) void CEffectPrim::RenderSegmentSpriteGlow(matrix& wtm) {
  CSprRes* sprite = this->GetSprite();
  CActRes* action = this->GetActRes();
  const int opacity = static_cast<int>(this->state.alpha);
  const std::int16_t alpha = static_cast<std::int16_t>(opacity);

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life <= 0 || !(this->state.alpha > 0.0f)) {
      continue;
    }

    for (int seg = 0; seg < this->state.numSegment; ++seg) {
      const vector3d& position = this->state.records[seg].position;
      float xDepth = position.x;
      float yDepth = position.y;
      yDepth *= wtm.values[5];
      xDepth *= wtm.values[2];
      const float depth = yDepth + xDepth + position.z * wtm.values[8] + wtm.values[11];

      float screenX;
      float screenY;
      float reciprocalDepth;
      g_renderer->ProjectViewport(&position.x, wtm.values, &screenX, &screenY, &reciprocalDepth);
      const float distanceScale = g_renderer->ScaleDistance(reciprocalDepth);

      const ActionFrame& frame = action->Frame(this->render.previousAnimation, this->render.curMotion);
      const auto drawGlow = [&](const RenderBounds& bounds, const SpriteFrameCell& cell, const SpriteRleImage* image, std::uint32_t color) {
        SpriteQuad glow;
        float topY = bounds.top;
        glow.top = topY - 1.0f;
        glow.bottom = bounds.bottom + 1.0f;
        glow.left = bounds.left - 1.0f;
        glow.right = bounds.right + 1.0f;
        const float centerY = screenY;
        topY -= centerY;
        glow.bottomRhw = 1.0f / ((bounds.bottom - centerY) * g_tangent + depth) + 0.0001f;
        glow.image = image;
        glow.topRhw = 1.0f / (topY * g_tangent + depth) + 0.0001f;
        glow.color = color;
        glow.angle = static_cast<float>(cell.rotation) + this->state.roll;
        this->DrawQuad(glow, sprite->palette, 5, 0.0f, 0.0f, 0);
      };

      for (int index = 0; index < frame.cellCount; ++index) {
        const SpriteFrameCell& cell = frame.Cell(index);
        if (cell.image == -1) {
          continue;
        }

        const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
        const double distance = distanceScale;
        const float scale = this->state.records[seg].scale;
        const double scaledTop = static_cast<double>(cell.y) * scale * cell.scaleY;
        RenderBounds bounds;
        bounds.top = static_cast<float>(scaledTop * distance + screenY);
        const int imageHeight = (image->doubleHeight + 1) * image->height;
        const int cellBottom = cell.y + imageHeight;
        const double scaledBottom = static_cast<double>(cellBottom) * scale * cell.scaleY;
        bounds.bottom = static_cast<float>(scaledBottom * distance + screenY);
        if (bounds.top >= static_cast<float>(g_renderer->viewport.height) || bounds.bottom <= 0.0f) {
          continue;
        }

        const double horizontalScale = scale;
        const double scaleX = cell.scaleX;
        if ((cell.mirrored & 1) != 0) {
          const auto cellRight = static_cast<std::int32_t>((image->doubleWidth + 1) * image->width + static_cast<std::uint32_t>(cell.x));
          bounds.left = static_cast<float>(cellRight * horizontalScale * scaleX * distance + screenX);
          bounds.right = static_cast<float>(cell.x * horizontalScale * scaleX * distance + screenX);
          if (bounds.right >= static_cast<float>(g_renderer->viewport.width) || bounds.left <= 0.0f) {
            continue;
          }
        } else {
          bounds.left = static_cast<float>(cell.x * horizontalScale * scaleX * distance + screenX);
          const auto cellRight = static_cast<std::int32_t>((image->doubleWidth + 1) * image->width + static_cast<std::uint32_t>(cell.x));
          bounds.right = static_cast<float>(cellRight * horizontalScale * scaleX * distance + screenX);
          if (bounds.left >= static_cast<float>(g_renderer->viewport.width) || bounds.right <= 0.0f) {
            continue;
          }
        }

        SpriteQuad quad;
        quad.top = bounds.top;
        quad.bottom = bounds.bottom;
        quad.left = bounds.left;
        quad.right = bounds.right;
        quad.image = image;
        quad.bottomRhw = 1.0f / ((bounds.bottom - screenY) * g_tangent + depth);
        quad.topRhw = 1.0f / ((bounds.top - screenY) * g_tangent + depth);
        quad.angle = static_cast<float>(cell.rotation) + this->state.roll;

        unsigned char red = cell.colorChannels.red;
        unsigned char green = cell.colorChannels.green;
        unsigned char blue = cell.colorChannels.blue;
        this->GetColorOverride(&red, &green, &blue);
        const std::uint32_t alphaChannel = alpha;
        const std::uint32_t color = (((((alphaChannel << 8) + red) << 8) + green) << 8) + blue;
        quad.color = color;
        this->DrawQuad(quad, sprite->palette, this->state.slots[ec].flag1[2] != 1 ? 0x101 : 5, 0.0f, 0.0f, 0);

        drawGlow(bounds, cell, image, color);
      }
    }
  }
}

// OFFSET: 0x00BF6FD0
// FUNCTION: fn_20001
__declspec(safebuffers) void CEffectPrim::RenderTaperedQuad(matrix& wtm) {
  vector3d vec1;
  ZeroVector(vec1);
  vector3d vec2;
  ZeroVector(vec2);
  vector3d vec3;
  ZeroVector(vec3);
  vector3d vec4;
  ZeroVector(vec4);
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    const float dist = this->state.slots[ec].distance;
    const int angle = this->state.slots[ec].fullDisplayAngle;
    const float inner = dist - this->state.slots[ec].rotStart * dist / 50.0f;
    const float cosA = g_cosTable[angle];
    const float sinA = g_sinTable[angle];
    int angle1 = angle - 90;
    if (0 > angle1) {
      angle1 += 360;
    }
    int angle2 = angle1 - 180;
    if (angle2 < 0) {
      angle2 += 360;
    }

    const float innerX = cosA * inner;
    const float innerZ = sinA * inner;
    vec1.x = dist * g_cosTable[angle1] * 0.5f + innerX;
    vec1.y = 0.0f;
    vec1.z = dist * g_sinTable[angle1] * 0.5f + innerZ;
    vec2.x = dist * g_cosTable[angle2] * 0.5f + innerX;
    vec2.y = 0.0f;
    vec2.z = dist * g_sinTable[angle2] * 0.5f + innerZ;

    int angle4 = angle - 90;
    if (angle < 90) {
      angle4 = angle + 270;
    }
    int angle3 = angle4 - 180;
    if (angle3 < 0) {
      angle3 += 360;
    }
    vec4.x = dist * g_cosTable[angle4] * 0.5f + cosA * dist;
    vec4.y = 0.0f;
    vec4.z = dist * g_sinTable[angle4] * 0.5f + sinA * dist;
    vec3.x = dist * g_cosTable[angle3] * 0.5f + cosA * dist;
    vec3.y = 0.0f;
    vec3.z = dist * g_sinTable[angle3] * 0.5f + sinA * dist;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    vec1 += this->state.slots[ec].vecBNow;
    vec2 += this->state.slots[ec].vecBNow;
    vec3 += this->state.slots[ec].vecBNow;
    vec4 += this->state.slots[ec].vecBNow;
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, this->state.slots[ec].flag1[0], 1, 100, 100, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
  }
}
