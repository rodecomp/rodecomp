#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Client/Application/ErrorDialog.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/World/World.h"
#include "Resource/Sprites/ActionResource.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Effects/Core/RagEffectState.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Resource/World/TerrainResource.h"
#include "Contents/Actors/RenderObjectState.h"
#include "Utility/Math/AffineMatrix.h"
#include "Render/Renderer.h"
#include "Render/Projection/RenderProjection.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotionHelpers.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Projection/RenderProjection.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include <timeapi.h>

// GLOBAL: gl_25988
float g_cameraYawOffset = 90.0f;

// GLOBAL: gl_26027
float g_effectPrimitiveOuterSpan = 6.0f;

namespace {
  struct SplinePoint {
    /* 0000 */ float x;
    /* 0004 */ float y;
    /* 0008 */ float z;
  };

  // INLINED
  __forceinline int Random(int range) {
    if (range == 0) {
      return 0;
    }

    return std::ranges::max(rand() % range, 0);
  }

  // INLINED
  void Upward(vector3d& out, float distance, const float* matrix) {
    const vector3d point{0.0f, -distance, 0.0f};
    out.x = ((matrix[3] * point.y + matrix[0] * point.x) + point.z * matrix[6]) + matrix[9];
    out.y = ((matrix[4] * point.y + matrix[1] * point.x) + point.z * matrix[7]) + matrix[10];
    out.z = ((matrix[5] * point.y + matrix[2] * point.x) + point.z * matrix[8]) + matrix[11];
  }

  // INLINED
  void Lift(vector3d& out, float distance, const float* matrix) {
    const vector3d point{0.0f, distance, 0.0f};
    out.x = ((matrix[3] * point.y + matrix[0] * point.x) + point.z * matrix[6]) + matrix[9];
    out.y = ((matrix[4] * point.y + matrix[1] * point.x) + point.z * matrix[7]) + matrix[10];
    out.z = ((matrix[5] * point.y + matrix[2] * point.x) + point.z * matrix[8]) + matrix[11];
  }
}

// OFFSET: 0x00BB8C50
// FUNCTION: fn_19785
bool CEffectPrim::MoveEffectPrimitive() {
  this->orgPos = this->master->placement.position + this->deltaPos2;

  if (this->changePoint == this->stateCnt) {
    this->changePointReached = 1;

    if (this->changeWidthSpeed != 0.0001f) {
      this->widthSpeed = this->changeWidthSpeed;
    }

    if (this->changeHeightSpeed != 0.0001f) {
      this->heightSpeed = this->changeHeightSpeed;
    }

    if (this->changeSpeed != 0.0001f) {
      this->speed = this->changeSpeed;
    }

    if (this->changeWidthAccel != 0.0001f) {
      this->widthAccel = this->changeWidthAccel;
    }

    if (this->changeHeightAccel != 0.0001f) {
      this->heightAccel = this->changeHeightAccel;
    }

    if (this->changeAccel != 0.0001f) {
      this->accel = this->changeAccel;
    }

    if (this->changeSpeedX != 0.0001f) {
      this->speed3d.x = this->changeSpeedX;
    }

    if (this->changeSpeedY != 0.0001f) {
      this->speed3d.y = this->changeSpeedY;
    }

    if (this->changeSpeedZ != 0.0001f) {
      this->speed3d.z = this->changeSpeedZ;
    }

    this->changeAccelX = 0.0001f;
    this->changeAccelY = 0.0001f;
    this->changeAccelZ = 0.0001f;
    this->changeWidthSpeed = 0.0001f;
    this->changeHeightSpeed = 0.0001f;
    this->changeSpeed = 0.0001f;
    this->changeWidthAccel = 0.0001f;
    this->changeHeightAccel = 0.0001f;
    this->changeAccel = 0.0001f;
    this->changeSpeedX = 0.0001f;
    this->changeSpeedY = 0.0001f;
    this->changeSpeedZ = 0.0001f;
    this->changeAccelX = 0.0001f;
    this->changeAccelY = 0.0001f;
    this->changeAccelZ = 0.0001f;
  }

  this->speed3d += this->deltaPosAccel;
  this->widthSpeed += this->widthAccel;
  this->heightSpeed += this->heightAccel;
  this->longSpeed += this->longAccel;
  this->latiSpeed += this->latiAccel;
  this->speed += this->accel;

  if ((this->pattern & 0x400u) != 0) {
    this->speed3d.Set(0.0f, 0.0f, 0.0f);
    vector3d point;
    point = vector3d(0.0f, 0.0f, this->speed);
    this->speed3d.MatrixMult(point, this->transform);
    this->deltaPos += this->speed3d;
  } else if ((this->pattern & 0x100u) != 0) {
    this->deltaPos += this->speed3d;
  } else {
    vector3d point;
    point = vector3d(0.0f, 0.0f, this->speed);
    this->speed3d.MatrixMult(point, this->transform);
    this->deltaPos += this->speed3d;
  }

  if ((this->pattern & 0x400u) != 0) {
    if (g_masterReachDistance >= this->CalcDist(this->master->deltaPos.x, this->master->deltaPos.z)) {
      this->masterReached = 1;
      return false;
    }

    this->longitude = this->render.angle;
  }

  this->placement.position = this->orgPos + this->deltaPos;
  this->widthSize += this->widthSpeed;
  this->heightSize += this->heightSpeed;
  this->longitude += this->longSpeed;
  this->latitude += this->latiSpeed;

  if (this->heightSize > this->maxHeightSize) {
    this->heightSpeed = this->heightAccel = 0;
  }

  if ((this->pattern & 0x200u) != 0) {
    const CGameMode* mode = g_modeMgr.GetGameMode();
    const float roll = mode->camera->camera.pitch;
    this->rotTransform.MakeZRotation(roll);
    this->rotTransform.AppendYRotation(GetRadian(static_cast<int>(this->render.angle)));
  } else if ((this->pattern & 0x40u) != 0) {
    const CGameMode* mode = g_modeMgr.GetGameMode();
    this->longitude = mode->camera->camera.yaw + g_cameraYawOffset;
    this->roll = mode->camera->camera.pitch;
    this->rotTransform.MakeXRotation(GetRadian(static_cast<int>(this->latitude)));
    this->rotTransform.AppendZRotation(GetRadian(static_cast<int>(this->roll)));
    this->rotTransform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));
  } else {
    this->rotTransform.MakeZRotation(GetRadian(static_cast<int>(this->roll)));
    this->rotTransform.AppendXRotation(GetRadian(static_cast<int>(this->latitude)));
    this->rotTransform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));
  }

  if ((this->pattern & 2u) != 0) {
    this->v1 = this->chCnt / 10.0f;
    this->v2 = this->v1 + 1.0f;

    if (++this->chCnt == 10) {
      this->chCnt = 0;
    }
  }

  if ((this->pattern & 0x10u) != 0) {
    this->master->deltaPos = this->deltaPos2 + this->deltaPos;
  }

  if ((this->pattern & 4u) != 0 && this->placement.position.y > g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z)) {
    this->pattern &= ~4u;
    this->stateCnt = this->duration - 25;
    this->speed = 0;
    this->master->flag = 1;
  }

  if ((this->pattern & 0x20u) != 0 && this->stateCnt % static_cast<int>(this->type) == 0) {
    this->heightSpeed *= -1.0f;
  }

  if ((this->pattern & 0x800u) != 0 && (this->red == 254 || this->blue == 254 || this->green == 254)) {
    if (this->RGBCycleDelay != 0) {
      ++this->RGBCycleCnt;
    }

    if (this->RGBCycleDelay == this->RGBCycleCnt) {
      this->red += this->redSpeed;
      this->green += this->greenSpeed;
      this->blue += this->blueSpeed;
      this->RGBCycleCnt = 0;
    }
  } else {
    this->red += this->redSpeed;
    this->green += this->greenSpeed;
    this->blue += this->blueSpeed;
  }

  if ((this->pattern & 0x800u) != 0) {
    if (this->red > 254) {
      this->red = 0;
    } else if (this->red < 0) {
      this->red = 254;
    }

    if (this->green > 254) {
      this->green = 0;
    } else if (this->green < 0) {
      this->green = 254;
    }

    if (this->blue > 254) {
      this->blue = 0;
    } else if (this->blue < 0) {
      this->blue = 254;
    }
  } else {
    if (this->red > 255) {
      this->red = 0;
    } else if (this->red < 0) {
      this->red = 255;
    }

    if (this->green > 255) {
      this->green = 255;
    } else if (this->green < 0) {
      this->green = 0;
    }

    if (this->blue > 255) {
      this->blue = 255;
    } else if (this->blue < 0) {
      this->blue = 0;
    }
  }

  this->ProcessAlpha();

  if (!this->AnimTexture()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BB6180
// FUNCTION: fn_19773
bool CEffectPrim::Prim3DCasting4() {
  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      this->slots[index].distance -= 0.05f;
      if (this->slots[index].distance <= 0.0f) {
        this->slots[index].distance = 10.0f;
        this->slots[index].alphaB = 0;
      }

      this->slots[index].riseAngle = static_cast<std::int16_t>(90.0f - this->slots[index].distance * 9.0f);
      this->slots[index].maxHeight = this->slots[index].distance;

      if (this->slots[index].process >= this->duration - 40) {
        this->slots[index].alphaB -= 3;
        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      } else if (this->slots[index].alphaB < 70) {
        this->slots[index].alphaB += 1;
      }

      for (int i = 0; i < 21; ++i) {
        if (this->slots[index].flag1[i] == 0) {
          this->slots[index].height[i] = this->slots[index].maxHeight;

          if (this->slots[index].height[i] < 0.0f) {
            this->slots[index].height[i] = 0.0f;
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BB62A0
// FUNCTION: fn_19774
bool CEffectPrim::Prim3DCasting5() {
  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      this->slots[index].distance += 0.1f;

      if (this->slots[index].distance >= 13.0f) {
        this->slots[index].distance = 3.0f;
        this->slots[index].alphaB = 0;
        if (this->slots[index].process > 50) {
          this->slots[index].life = 0;
        }
      }
      this->slots[index].maxHeight = this->slots[index].distance - 3.0f;
      if (this->slots[index].maxHeight > 5.0f) {
        this->slots[index].maxHeight = 10.0f - this->slots[index].maxHeight;
        if (this->slots[index].alphaB > 0) {
          this->slots[index].alphaB -= 2;
        }
      } else {
        this->slots[index].alphaB += 2;
      }

      this->slots[index].maxHeight *= 2.0f;

      this->slots[index].riseAngle = static_cast<std::int16_t>(90.0f - (this->slots[index].distance - 3.0f) * 5.0f);

      for (int i = 0; i < 21; ++i) {
        if (this->slots[index].flag1[i] == 0) {
          this->slots[index].height[i] = this->slots[index].maxHeight;

          if (this->slots[index].height[i] < 0.0f) {
            this->slots[index].height[i] = 0.0f;
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BB6820
// FUNCTION: fn_19777
bool CEffectPrim::Prim3DCylinder() {
  this->orgPos = this->master->placement.position + this->deltaPos2;

  this->speed += this->accel;
  this->heightSpeed += this->heightAccel;
  this->outerSpeed += this->outerAccel;
  this->innerSpeed += this->innerAccel;
  this->longSpeed += this->longAccel;
  this->latiSpeed += this->latiAccel;
  this->longitude += this->longSpeed;
  this->latitude += this->latiSpeed;

  this->transform.MakeXRotation(GetRadian(static_cast<int>(this->latitude)));
  this->transform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));

  Upward(this->speed3d, this->speed, this->transform.values);
  this->deltaPos += this->speed3d;

  this->placement.position = this->orgPos + this->deltaPos;

  this->longitude += this->longSpeed;
  this->outerSize += this->outerSpeed;
  this->innerSize += this->innerSpeed;
  this->heightSize += this->heightSpeed;

  if (this->heightSize > this->maxHeightSize) {
    this->heightSize = this->maxHeightSize;
  }

  if ((this->pattern & 1u) != 0) {
    if (this->stateCnt == this->fadeOutCnt) {
      this->outerSpeed = -(this->outerSize / static_cast<float>(this->duration - this->stateCnt + 1));
    }
  }

  this->ProcessAlpha();

  if (this->stateCnt % this->animSpeed == 0) {
    const int total = this->totalTexture;
    ++this->render.curMotion;

    if (this->repeatAnim == 0) {
      if (this->render.curMotion == total) {
        return false;
      }
    } else {
      this->render.curMotion %= total;
    }
  }

  return true;
}

// OFFSET: 0x00BB6B30
// FUNCTION: fn_19778
bool CEffectPrim::Prim3DCylinderHalf() {
  this->orgPos = this->master->placement.position + this->deltaPos2;

  this->speed += this->accel;
  this->outerSpeed += this->outerAccel;
  this->innerSpeed += this->innerAccel;
  this->heightSpeed += this->heightAccel;

  this->transform.MakeXRotation(GetRadian(static_cast<int>(this->latitude)));
  this->transform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));

  Upward(this->speed3d, this->speed, this->transform.values);
  this->deltaPos += this->speed3d;

  this->placement.position = this->orgPos + this->deltaPos;

  this->longitude += this->longSpeed;
  this->outerSize += this->outerSpeed;
  this->innerSize += this->innerSpeed;
  this->heightSize += this->heightSpeed;

  if (this->heightSize > this->maxHeightSize) {
    this->heightSize = this->maxHeightSize;
  }

  if ((this->pattern & 1u) != 0) {
    if (this->stateCnt == this->fadeOutCnt) {
      this->outerSpeed = -(this->outerSize / static_cast<float>(this->duration - this->stateCnt + 1));
    }
  }

  this->ProcessAlpha();

  if (this->stateCnt % this->animSpeed == 0) {
    const int total = this->totalTexture;
    ++this->render.curMotion;

    if (this->repeatAnim == 0) {
      if (this->render.curMotion == total) {
        return false;
      }
    } else {
      this->render.curMotion %= total;
    }
  }

  return true;
}

// OFFSET: 0x00BB8610
// FUNCTION: fn_19784
__declspec(noinline) void CEffectPrim::AdvanceEffectPrimitive() {
  this->orgPos = {
    this->master->placement.position.x + this->deltaPos2.x, this->master->placement.position.y + this->deltaPos2.y,
    this->master->placement.position.z + this->deltaPos2.z
  };

  if (this->stateCnt == this->changePoint) {
    this->speed = this->changeSpeed;
    this->accel = this->changeAccel;
  }

  this->speed = this->accel + this->speed;
  Forward(this->speed3d, this->speed, this->transform.values);
  this->deltaPos += this->speed3d;
  this->placement.position = this->deltaPos + this->orgPos;

  if ((this->pattern & 1u) != 0 && this->stateCnt == this->chCnt) {
    this->accel = 0;
    this->speed = 0;
  }

  if ((this->pattern & 2u) != 0) {
    if (this->stateCnt == this->duration - 30) {
      this->speed = this->changeSpeedY;
      this->accel = this->changeAccelY;
    }
  } else {
    this->ProcessAlpha();
  }
}

// OFFSET: 0x00BAE3A0
// FUNCTION: fn_19764
unsigned char CEffectPrim::AnimMotion() {
  CActRes* action = this->GetActRes();

  if (this->stateCnt % this->animSpeed != 0) {
    return true;
  }

  const unsigned animation = static_cast<unsigned>(this->render.previousAnimation);
  ++this->render.curMotion;

  if (this->repeatAnim == 0) {
    if ((this->pattern & 0x800u) != 0) {
      const unsigned frameCount = action->FrameCount(animation);
      if (this->render.curMotion == frameCount) {
        --this->render.curMotion;
      }
    } else if (this->render.curMotion == action->FrameCount(animation)) {
      return false;
    }
  } else {
    this->render.curMotion %= action->FrameCount(animation);
  }

  return true;
}

// OFFSET: 0x00BB5E80
// FUNCTION: fn_19772
bool CEffectPrim::UpdateFireWall() {
  int i;
  int ec;
  int middle;
  int m2;

  this->placement.position = this->master->placement.position;

  middle = (21 - 1) / 2;
  m2 = 90 / middle;

  for (ec = 0; ec < 4; ec++) {
    if (this->size == 3.0f && ec < 3) {
      ec = 3;
    }
    if (this->slots[ec].life == 1) {
      this->slots[ec].process += 1;

      if (ec < 3) {
        this->slots[ec].rotStart += ec + 3;
      }

      if (this->slots[ec].rotStart >= 360) {
        this->slots[ec].rotStart -= 360;
      }

      if (this->slots[ec].process >= this->duration - 40) {
        if (ec < 3) {
          this->slots[ec].alphaB -= 5;
          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }
        } else {
          this->slots[ec].alphaB -= 3;
          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }
        }
      } else if (this->slots[ec].process < 20) {
        if (ec == 3) {
          this->slots[ec].alphaB += 8;
          if (this->slots[ec].alphaB > 100) {
            this->slots[ec].alphaB = 100;
          }
        } else {
          this->slots[ec].alphaB += 10;
          if (this->slots[ec].alphaB > 180) {
            this->slots[ec].alphaB = 180;
          }
        }
      }

      if (ec < 3) {
        for (i = 0; i < 21; i++) {
          int sinLimit;

          if (this->slots[ec].flag1[i] == 0) {
            sinLimit = 90 + (i - middle) * m2;

            if (this->slots[ec].process <= 90) {
              this->slots[ec].height[i] = this->slots[ec].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->slots[ec].process];
            }

            if (this->slots[ec].height[i] > this->slots[ec].maxHeight * g_sinTable[sinLimit]) {
              this->slots[ec].height[i] = this->slots[ec].maxHeight * g_sinTable[sinLimit];
              this->slots[ec].flag1[i] = 1;
            }

            if (this->slots[ec].height[i] < 0) {
              this->slots[ec].height[i] = 0;
            }
          }
        }
      } else {
        for (i = 0; i < 21; i++) {
          int sinLimit;

          if (this->slots[ec].flag1[i] == 0) {
            sinLimit = 90 + (i - middle) * m2;

            if (this->slots[ec].process <= 90) {
              this->slots[ec].height[i] = this->slots[ec].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->slots[ec].process];
            } else {
              this->slots[ec].flag1[i] = 1;
            }

            if (this->slots[ec].height[i] > this->slots[ec].maxHeight * g_sinTable[sinLimit]) {
              this->slots[ec].flag1[i] = 1;
            }

            if (this->slots[ec].height[i] < 0) {
              this->slots[ec].height[i] = 0;
            }
          } else {
            int pr;

            pr = this->slots[ec].process % 360;

            sinLimit = 90 + (i - middle) * m2;

            this->slots[ec].height[i] = this->slots[ec].maxHeight * g_sinTable[sinLimit] * 0.55f;
            this->slots[ec].height[i] += this->slots[ec].maxHeight * g_sinTable[sinLimit] * 0.45f * g_sinTable[pr];
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BB63C0
// FUNCTION: fn_19775
bool CEffectPrim::UpdateStoneCurse() {
  int i;
  int ec;
  int middle;
  int m2;

  this->placement.position = this->master->placement.position;

  middle = (21 - 1) / 2;
  m2 = 90 / middle;

  for (ec = 0; ec < 4; ec++) {
    if (this->size == 3.0f && ec < 3) {
      ec = 3;
    }

    if (this->slots[ec].life == 1) {
      this->slots[ec].process += 1;

      if (ec < 3) {
        this->slots[ec].rotStart += ec + 3;
      }

      if (this->slots[ec].rotStart >= 360) {
        this->slots[ec].rotStart -= 360;
      }

      if (this->slots[ec].process >= this->duration - 40) {
        if (ec < 3) {
          this->slots[ec].alphaB -= 5;
          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }
        } else {
          this->slots[ec].alphaB -= 2;
          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }
        }
      } else if (this->slots[ec].process < 20) {
        if (this->slots[ec].alphaT != 1) {
          if (ec == 3) {
            this->slots[ec].alphaB += 8;
            if (this->slots[ec].alphaB > 60) {
              this->slots[ec].alphaB = 60;
            }
          } else {
            this->slots[ec].alphaB += 10;
            if (this->slots[ec].alphaB > 180) {
              this->slots[ec].alphaB = 180;
            }
          }
        }
      }

      for (i = 0; i < 21; i++) {
        int sinLimit;

        if (this->slots[ec].flag1[i] == 0) {
          sinLimit = 90 + (i - middle) * m2;

          if (this->slots[ec].process <= 90) {
            this->slots[ec].height[i] = this->slots[ec].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->slots[ec].process];
          }

          if (this->slots[ec].height[i] > this->slots[ec].maxHeight * g_sinTable[sinLimit]) {
            this->slots[ec].height[i] = this->slots[ec].maxHeight * g_sinTable[sinLimit];
            this->slots[ec].flag1[i] = 1;
          }

          if (this->slots[ec].height[i] < 0) {
            this->slots[ec].height[i] = 0;
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BB65C0
// FUNCTION: fn_19776
void CEffectPrim::Prim3DCircle() {
  this->orgPos = this->master->placement.position + this->deltaPos2;

  if (this->changePoint == this->stateCnt) {
    this->radiusAccel = this->changeAccel;
    this->radiusSpeed = this->changeSpeed;
  }

  this->speed += this->accel;
  this->longSpeed += this->longAccel;
  this->radiusSpeed += this->radiusAccel;
  this->innerSpeed += this->innerAccel;
  this->longitude += this->longSpeed;
  this->radius += this->radiusSpeed;
  this->innerSize += this->innerSpeed;

  this->transform.MakeXRotation(GetRadian(static_cast<int>(this->latitude)));
  this->transform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));

  Forward(this->speed3d, this->speed, this->transform.values);
  this->deltaPos += this->speed3d;
  this->placement.position = this->orgPos + this->deltaPos;

  if ((this->pattern & 1u) != 0 || this->radius < this->innerSize) {
    this->size = this->radius;
  } else {
    this->size = this->innerSize;
  }

  this->ProcessAlpha();
  this->ShiftSegment();
}

// OFFSET: 0x00BBAB10
// FUNCTION: fn_19790
void CEffectPrim::PrimBottom2() {
  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].height[0] == static_cast<float>(COLOR_PLANE_PALE_RED_ALPHA_BLEND)) {
        this->slots[ec].fullDisplayAngle += 4;

        if (this->slots[ec].fullDisplayAngle >= 360) {
          this->slots[ec].fullDisplayAngle -= 360;
        }

        this->slots[ec].maxHeight = 20.0f + 10.0f * g_sinTable[this->slots[ec].fullDisplayAngle];
      } else {
        this->slots[ec].fullDisplayAngle += 2;

        if (this->slots[ec].fullDisplayAngle >= 360) {
          this->slots[ec].fullDisplayAngle -= 360;
        }

        this->slots[ec].maxHeight = 20.0f + 10.0f * g_sinTable[this->slots[ec].fullDisplayAngle];
      }
    }
  }
}

// OFFSET: 0x00BBABC0
// FUNCTION: fn_19791
void CEffectPrim::PrimBottom() {
  int i;

  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].process % 6 == 0) {
        for (i = 3; i > 0; --i) {
          if (this->slots[i].life > 0) {
            this->slots[i].fullDisplayAngle = this->slots[i - 1].fullDisplayAngle;
            this->slots[i].distance = this->slots[i - 1].distance + 0.5f;
            this->slots[i].height[8] = this->slots[i - 1].height[8];
            this->slots[i].alphaB = this->slots[i - 1].alphaB - 50;

            if (this->slots[i].alphaB < 0) {
              this->slots[i].alphaB = 0;
            }

            this->slots[i].vecBNow = this->slots[i - 1].vecBNow;
            this->slots[i].fullDisplayAngle = this->slots[i - 1].fullDisplayAngle;
            this->slots[i].flag1[0] = this->slots[i - 1].flag1[0];
            this->slots[i].flag1[2] = FIELD_PANEL_REVERSED_BLUE;
            this->slots[i].height[7] = 0;
          }
        }
      }

      this->slots[ec].height[8] += 5.0f;

      if (this->slots[ec].height[8] >= 360.0f) {
        this->slots[ec].height[8] -= 360.0f;
      }

      this->slots[ec].rotStart += 1;

      if (this->slots[ec].rotStart >= 360) {
        this->slots[ec].rotStart -= 360;
      }

      this->slots[ec].vecBNow.x = this->placement.position.x;
      this->slots[ec].vecBNow.z = this->placement.position.z;
      this->slots[ec].vecBPre.y = this->placement.position.y - 6.0f;
      this->slots[ec].vecBNow.y = this->slots[ec].vecBPre.y + 3.0f * g_sinTable[this->slots[ec].rotStart];

      if (this->slots[ec].flag1[2] == FIELD_PANEL_REVERSED_WHITE) {
        this->slots[ec].fullDisplayAngle += 10;

        if (this->slots[ec].fullDisplayAngle >= 360) {
          this->slots[ec].fullDisplayAngle -= 360;
        }
      }
    }
  }
}

// OFFSET: 0x00BBAF30
// FUNCTION: fn_19792
void CEffectPrim::PrimBottomOut() {
  const CView* view = g_modeMgr.GetGameMode()->camera;
  this->slots[0].alphaT = static_cast<std::int16_t>(view->camera.yaw);
  this->slots[0].alphaT = 360 - this->slots[0].alphaT;

  this->slots[1].alphaT = static_cast<std::int16_t>(view->camera.pitch);
  this->slots[1].alphaT = 360 - this->slots[1].alphaT + 90;

  if (this->slots[1].alphaT >= 360) {
    this->slots[1].alphaT -= 360;
  }

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 10) {
      this->slots[index].alphaB += 25;
    } else {
      this->slots[index].alphaB -= 5;

      if (this->slots[index].alphaB <= 0) {
        this->slots[index].alphaB = 0;
        this->slots[index].process = 0;
        if (this->slots[index].flag1[1] == 0) {
          this->slots[index].vecBNow.y = this->placement.position.y;
        } else {
          this->slots[index].vecBNow.y = this->placement.position.y - 5.0f;
        }
      }

      this->slots[index].vecBNow.y -= 0.2f;
    }

    this->slots[index].height[8] += 5.0f;

    if (this->slots[index].height[8] >= 360.0f) {
      this->slots[index].height[8] -= 360.0f;
    }

    if (this->slots[index].flag1[1] == 1) {
      this->slots[index].fullDisplayAngle += 5;

      if (this->slots[index].fullDisplayAngle >= 360) {
        this->slots[index].fullDisplayAngle -= 360;
      }
    }
  }
}

// OFFSET: 0x00BBB120
// FUNCTION: fn_19793
void CEffectPrim::PrimBubbleDrop() {
  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].process > 0) {
        if (this->slots[ec].process > 3) {
          this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
          this->slots[ec + 3].distance = this->slots[ec + 2].distance;
          this->slots[ec + 3].height[8] = this->slots[ec + 2].height[8];
          this->slots[ec + 3].alphaB = this->slots[ec + 2].alphaB - 25;

          if (this->slots[ec + 3].alphaB < 0) {
            this->slots[ec + 3].alphaB = 0;
          }

          this->slots[ec + 3].vecBNow = this->slots[ec + 2].vecBNow;

          this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
          this->slots[ec + 3].flag1[0] = this->slots[ec + 2].flag1[0];
        }

        if (this->slots[ec].process > 2) {
          this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
          this->slots[ec + 2].distance = this->slots[ec + 1].distance;
          this->slots[ec + 2].height[8] = this->slots[ec + 1].height[8];
          this->slots[ec + 2].alphaB = this->slots[ec + 1].alphaB - 25;

          if (this->slots[ec + 2].alphaB < 0) {
            this->slots[ec + 2].alphaB = 0;
          }

          this->slots[ec + 2].vecBNow = this->slots[ec + 1].vecBNow;

          this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
          this->slots[ec + 2].flag1[0] = this->slots[ec + 1].flag1[0];
        }

        if (this->slots[ec].process > 1) {
          this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
          this->slots[ec + 1].distance = this->slots[ec].distance;
          this->slots[ec + 1].height[8] = this->slots[ec].height[8];
          this->slots[ec + 1].alphaB = this->slots[ec].alphaB - 100;

          if (this->slots[ec + 1].alphaB < 0) {
            this->slots[ec + 1].alphaB = 0;
          }

          this->slots[ec + 1].vecBNow = this->slots[ec].vecBNow;

          this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
          this->slots[ec + 1].flag1[0] = this->slots[ec].flag1[0];
        }

        if (this->slots[ec].process <= 10) {
          this->slots[ec].alphaB += 20;
        }

        if (this->slots[ec].process < this->slots[ec].flag1[4]) {
          this->slots[ec].fullDisplayAngle -= 15;

          if (this->slots[ec].fullDisplayAngle < 0) {
            this->slots[ec].fullDisplayAngle += 360;
          }

          this->slots[ec].vecBPre.y += this->slots[ec].height[1];
          this->slots[ec].vecBNow = this->placement.position + this->slots[ec].vecBPre;
        } else {
          this->slots[ec].alphaB -= 10;

          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BBB9D0
// FUNCTION: fn_19795
void CEffectPrim::PrimChemical2() {
  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    ++slot.process;

    if (slot.process <= 20) {
      slot.alphaB += 4;
    } else if (slot.process > 50) {
      slot.alphaB -= 2;

      if (slot.alphaB < 0) {
        slot.alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BBBB40
// FUNCTION: fn_19796
void CEffectPrim::PrimChemical3() {
  FaceCamera(this->slots);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 10) {
      if (this->slots[index].flag1[0] < 10) {
        this->slots[index].alphaB += 12;
      } else {
        this->slots[index].alphaB += 20;
      }
    }

    if (this->slots[index].flag1[0] >= 10) {
      this->slots[index].height[3] += 0.05f;
    }

    this->slots[index].height[1] += this->slots[index].height[3];

    if (this->slots[index].height[1] >= 200.0f) {
      this->slots[index].height[1] -= 200.0f;
    }

    if (this->slots[index].process > 20) {
      if (this->slots[index].flag1[0] < 10) {
        this->slots[index].alphaB -= 4;
      } else {
        this->slots[index].alphaB -= 2;
      }

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BBBC40
// FUNCTION: fn_19797
void CEffectPrim::PrimChemical() {
  const CView* view = g_modeMgr.GetGameMode()->camera;
  this->slots[0].alphaT = static_cast<std::int16_t>(view->camera.yaw);
  this->slots[0].alphaT = 360 - this->slots[0].alphaT;

  this->slots[1].alphaT = static_cast<std::int16_t>(view->camera.pitch);
  this->slots[1].alphaT = 360 - this->slots[1].alphaT + 90;

  if (this->slots[1].alphaT >= 360) {
    this->slots[1].alphaT -= 360;
  }

  for (int index = 0; index < 4; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      if (this->slots[index].process <= 10) {
        this->slots[index].alphaB += 18;
      } else if (this->slots[index].process > 20) {
        this->slots[index].alphaB -= 15;
        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      }
    }
  }
}

// OFFSET: 0x00BBCB30
// FUNCTION: fn_19800
void CEffectPrim::PrimEffectTexture2() {
  FaceCamera(this->slots);

  for (int index = 0; index < 1; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].height[8] >= 360.0f) {
      this->slots[index].height[8] -= 360.0f;
    }

    if (this->slots[index].process <= 30) {
      this->slots[index].alphaB += 10;

      if (this->slots[index].alphaB > 255) {
        this->slots[index].alphaB = 255;
      }
    } else {
      this->slots[index].alphaB -= 3;

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }

    this->slots[index].vecBNow.y = this->slots[index].vecBPre.y;
  }
}

// OFFSET: 0x00BBCF10
// FUNCTION: fn_19802
void CEffectPrim::PrimEffectTexture_Ani() {
  FaceCamera(this->slots);
  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      const int frameTicks = this->slots[index].flag1[4] == 0 ? 8 : 6;

      if (this->slots[index].process % frameTicks == 0) {
        this->slots[index].flag1[0]++;

        if (this->slots[index].flag1[0] >= this->totalTexture) {
          this->slots[index].flag1[0] = 0;
        }
      }

      if (this->slots[index].alphaB >= 255) {
        this->slots[index].alphaB = 255;
      } else if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }

      this->slots[index].vecBNow.y = this->slots[index].vecBPre.y;
      this->slots[index].vecBNow.x = this->placement.position.x;
      this->slots[index].vecBNow.z = this->placement.position.z;
    }
  }
}

// OFFSET: 0x00BBD480
// FUNCTION: fn_19805
void CEffectPrim::PrimFirstAid() {
  const CView* view = g_modeMgr.GetGameMode()->camera;
  this->slots[0].alphaT = static_cast<std::int16_t>(view->camera.yaw);
  this->slots[0].alphaT = 360 - this->slots[0].alphaT;

  this->slots[1].alphaT = static_cast<std::int16_t>(view->camera.pitch);
  this->slots[1].alphaT = 360 - this->slots[1].alphaT + 90;

  if (this->slots[1].alphaT >= 360) {
    this->slots[1].alphaT -= 360;
  }

  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 1; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      this->slots[index].height[8] += 3;
      if (this->slots[index].height[8] >= 360) {
        this->slots[index].height[8] -= 360;
      }

      if (this->slots[index].process <= 20) {
        this->slots[index].alphaB += 4;
      }

      if (this->slots[index].process > 100) {
        this->slots[index].alphaB--;
        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      }
    }
  }
}

// OFFSET: 0x00BBF3F0
// FUNCTION: fn_19816
void CEffectPrim::PrimIntimidate() {
  const CView* view = g_modeMgr.GetGameMode()->camera;
  this->slots[0].alphaT = static_cast<std::int16_t>(view->camera.yaw);
  this->slots[0].alphaT = 360 - this->slots[0].alphaT;

  this->slots[1].alphaT = static_cast<std::int16_t>(view->camera.pitch);
  this->slots[1].alphaT = 360 - this->slots[1].alphaT + 90;

  if (this->slots[1].alphaT >= 360) {
    this->slots[1].alphaT -= 360;
  }

  for (int index = 0; index < 4; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      if (this->slots[index].process > 0) {
        this->slots[index].distance += this->slots[index].height[0];
      }

      if (this->slots[index].process <= 10 && this->slots[index].process > 0) {
        if (this->slots[index].flag1[0] == ORBIT_SQUARE_LIGHT_BLUE) {
          this->slots[index].alphaB += 15;
        } else {
          this->slots[index].alphaB += 25;
        }
      } else if (this->slots[index].process > 25) {
        this->slots[index].alphaB -= 7;
        if (this->slots[index].alphaB <= 0) {
          this->slots[index].alphaB = 0;
        }
      }

      if (this->slots[index].flag1[0] == ORBIT_SQUARE_FACING_PALE_RED) {
        this->slots[index].rotStart += 3;
      }

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].flag1[0] == ORBIT_SQUARE_FACING_PALE_RED) {
        this->slots[index].height[2] += 3;
      } else {
        this->slots[index].height[2] += 5;
      }

      if (this->slots[index].height[2] >= 360) {
        this->slots[index].height[2] -= 360;
      }
    }
  }
}

// OFFSET: 0x00BC09F0
// FUNCTION: fn_19824
__declspec(noinline) void CEffectPrim::PrimPoison() {
  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    ++slot.process;

    if (slot.maxHeight >= 30.0f) {
      slot.maxHeight -= 30.0f;
    }

    if (slot.flag1[10] == 1) {
      if (slot.process < 10) {
        if (slot.alphaB <= 45) {
          slot.alphaB += 10;
        }
      } else if (slot.process > 65) {
        if (slot.alphaB >= 10) {
          slot.alphaB -= 10;
        }
      }
    } else if (slot.alphaB <= 45) {
      slot.alphaB += 5;
    }
  }
}

// OFFSET: 0x00BBEA00
// FUNCTION: fn_19813
void CEffectPrim::PrimGuard() {
  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process <= 1) {
        this->slots[index].rotStart = static_cast<std::int16_t>(this->master->parent->render.angle + 270.0f);
      } else {
        if (this->slots[index].flag1[0] == 1) {
          this->slots[index].rotStart += 10;
        } else {
          this->slots[index].rotStart = static_cast<std::int16_t>(this->master->parent->render.angle + 270.0f);
        }
      }

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].process < 10) {
        if (this->slots[index].alphaB < 100) {
          this->slots[index].alphaB += 20;
        }
      } else if (this->slots[index].process > 26) {
        this->slots[index].height[0] += 0.1f;

        if (this->slots[index].alphaB > 0) {
          this->slots[index].alphaB -= 6;
        }

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      }
    }
  }
}

// OFFSET: 0x00BBFAA0
// FUNCTION: fn_19818
bool CEffectPrim::PrimLineLink() {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  const CRenderObject* target = nullptr;

  this->placement.position = this->master->placement.position;

  for (int slot = 0; slot < 1; ++slot) {
    ++this->slots[slot].process;

    this->slots[slot].vecTNow = this->placement.position;
    this->slots[slot].vecTNow.y -= 8.0f;

    if (this->slots[slot].height[4] == 2.0f) {
      if (this->slots[slot].process > 40) {
        this->slots[slot].alphaB -= 3;

        if (this->slots[slot].alphaB < 0) {
          this->slots[slot].alphaB = 0;
        }
      } else if (this->slots[slot].process < 20) {
        this->slots[slot].alphaB += 6;
      }
    } else if (this->slots[slot].height[4] == g_masterReachDistance) {
      const int phase = this->slots[slot].process % 360;

      if (this->slots[slot].process <= 80) {
        ++this->slots[slot].alphaB;
      }

      this->slots[slot].maxHeight += g_sinTable[phase] * 0.005f;
    } else if (this->slots[slot].process % 10 < 5) {
      this->slots[slot].alphaB += 2;
    } else {
      this->slots[slot].alphaB -= 2;
    }

    if (this->slots[slot].height[0] > 0.0f) {
      if (this->slots[slot].height[0] == static_cast<float>(g_session.m_aid)) {
        target = static_cast<const CRenderObject*>(gameMode->scene->player);
      } else {
        target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->slots[slot].height[0]));
      }
    }

    if (target == nullptr) {
      this->slots[slot].life = 0;
      this->slots[slot].alphaB = 0;
    } else {
      this->slots[slot].vecTPre = target->placement.position;
      this->slots[slot].vecTPre.y -= 8.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BC1AA0
// FUNCTION: fn_19830
void CEffectPrim::PrimSMA() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 0) {
      continue;
    }

    if (this->slots[index].process == 1) {
      const float x = this->deltaPos.x - this->placement.position.x;
      const float z = this->deltaPos.z - this->placement.position.z;
      this->Get_Angle(x, z, &this->slots[index].rotStart);
    }

    this->slots[index].vecBNow.x += this->slots[index].height[1] * g_cosTable[this->slots[index].rotStart];
    this->slots[index].vecBNow.z += this->slots[index].height[1] * g_sinTable[this->slots[index].rotStart];
  }
}

// OFFSET: 0x00BC2A60
// FUNCTION: fn_19835
void CEffectPrim::PrimShieldBoomerang3() {
  char ra;

  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].process > 0) {
        ra = 3;

        if (this->slots[ec].process % ra == 0) {
          if (this->slots[ec].process > 3) {
            this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
            this->slots[ec + 3].distance = this->slots[ec + 2].distance;
            this->slots[ec + 3].height[8] = this->slots[ec + 2].height[8];
            this->slots[ec + 3].alphaB = this->slots[ec + 2].alphaB - 25;

            if (this->slots[ec + 3].alphaB < 0) {
              this->slots[ec + 3].alphaB = 0;
            }

            this->slots[ec + 3].vecBNow = this->slots[ec + 2].vecBNow;

            this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
            this->slots[ec + 3].flag1[0] = this->slots[ec + 2].flag1[0];
          }

          if (this->slots[ec].process > 2) {
            this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
            this->slots[ec + 2].distance = this->slots[ec + 1].distance;
            this->slots[ec + 2].height[8] = this->slots[ec + 1].height[8];
            this->slots[ec + 2].alphaB = this->slots[ec + 1].alphaB - 25;

            if (this->slots[ec + 2].alphaB < 0) {
              this->slots[ec + 2].alphaB = 0;
            }

            this->slots[ec + 2].vecBNow = this->slots[ec + 1].vecBNow;

            this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
            this->slots[ec + 2].flag1[0] = this->slots[ec + 1].flag1[0];
          }

          if (this->slots[ec].process > 1) {
            this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
            this->slots[ec + 1].distance = this->slots[ec].distance;
            this->slots[ec + 1].height[8] = this->slots[ec].height[8];
            this->slots[ec + 1].alphaB = this->slots[ec].alphaB - 150;

            if (this->slots[ec + 1].alphaB < 0) {
              this->slots[ec + 1].alphaB = 0;
            }

            this->slots[ec + 1].vecBNow = this->slots[ec].vecBNow;

            this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
            this->slots[ec + 1].flag1[0] = this->slots[ec].flag1[0];
          }
        }

        this->slots[ec].fullDisplayAngle -= 15;

        if (this->slots[ec].fullDisplayAngle < 0) {
          this->slots[ec].fullDisplayAngle += 360;
        }

        if (this->slots[ec].process <= 5) {
          this->slots[ec].alphaB += 45;

          if (this->slots[ec].alphaB > 255) {
            this->slots[ec].alphaB = 255;
          }
        }

        if (this->slots[ec].process >= 15) {
          this->slots[ec].alphaB -= 10;

          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }
        }

        this->slots[ec].vecBNow.x += this->slots[ec].height[1] * g_cosTable[this->slots[ec].rotStart];
        this->slots[ec].vecBNow.z += this->slots[ec].height[1] * g_sinTable[this->slots[ec].rotStart];
      }
    }
  }
}

// OFFSET: 0x00BC2D60
// FUNCTION: fn_19836
void CEffectPrim::PrimShieldBoomerang() {
  float rx;
  float rz;
  std::int16_t angle;
  char ra;

  FaceCamera(this->slots);
  FollowMaster(*this);

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].process > 0) {
        if (this->slots[ec].flag1[2] == 1) {
          ra = 1;
        } else {
          ra = 3;
        }

        if (this->slots[ec].flag1[2] == 1) {
          if (this->slots[ec].process <= 10) {
            this->slots[ec].alphaB += 25;
          }

          if (this->slots[ec].alphaB >= 255) {
            this->slots[ec].alphaB = 255;
          }
        }

        if (this->slots[ec].process % ra == 0) {
          if (this->slots[ec].process > 3) {
            this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
            this->slots[ec + 3].distance = this->slots[ec + 2].distance;
            this->slots[ec + 3].height[8] = this->slots[ec + 2].height[8];
            this->slots[ec + 3].alphaB = this->slots[ec + 2].alphaB - 25;

            if (this->slots[ec + 3].alphaB < 0) {
              this->slots[ec + 3].alphaB = 0;
            }

            this->slots[ec + 3].vecBNow = this->slots[ec + 2].vecBNow;

            this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
            this->slots[ec + 3].flag1[0] = this->slots[ec + 2].flag1[0];
          }

          if (this->slots[ec].process > 2) {
            this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
            this->slots[ec + 2].distance = this->slots[ec + 1].distance;
            this->slots[ec + 2].height[8] = this->slots[ec + 1].height[8];
            this->slots[ec + 2].alphaB = this->slots[ec + 1].alphaB - 25;

            if (this->slots[ec + 2].alphaB < 0) {
              this->slots[ec + 2].alphaB = 0;
            }

            this->slots[ec + 2].vecBNow = this->slots[ec + 1].vecBNow;

            this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
            this->slots[ec + 2].flag1[0] = this->slots[ec + 1].flag1[0];
          }

          if (this->slots[ec].process > 1) {
            this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
            this->slots[ec + 1].distance = this->slots[ec].distance;
            this->slots[ec + 1].height[8] = this->slots[ec].height[8];
            this->slots[ec + 1].alphaB = this->slots[ec].alphaB - 150;

            if (this->slots[ec + 1].alphaB < 0) {
              this->slots[ec + 1].alphaB = 0;
            }

            this->slots[ec + 1].vecBNow = this->slots[ec].vecBNow;

            this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
            this->slots[ec + 1].flag1[0] = this->slots[ec].flag1[0];
          }
        }

        this->slots[ec].fullDisplayAngle -= 15;

        if (this->slots[ec].fullDisplayAngle < 0) {
          this->slots[ec].fullDisplayAngle += 360;
        }

        if (this->slots[ec].process == 1) {
          rx = this->deltaPos.x - this->slots[ec].vecBNow.x;
          rz = this->deltaPos.z - this->slots[ec].vecBNow.z;
          this->Get_Angle(rx, rz, &this->slots[ec].rotStart);
        }

        if (this->slots[ec].flag1[1] == 0) {
          if (this->slots[ec].maxHeight < this->slots[ec].height[1] * this->slots[ec].process) {
            if (this->slots[ec].flag1[2] == 1) {
              this->slots[ec].flag1[1] = 2;
              this->slots[ec].height[1] *= 3;

              if (ClampedRandom(2) == 0) {
                this->slots[ec].rotStart += ClampedRandom(45);

                if (this->slots[ec].rotStart >= 360) {
                  this->slots[ec].rotStart -= 360;
                }
              } else {
                this->slots[ec].rotStart -= ClampedRandom(45);

                if (this->slots[ec].rotStart < 0) {
                  this->slots[ec].rotStart += 360;
                }
              }
            } else {
              this->slots[ec].flag1[1] = 1;
            }
          }

          this->slots[ec].vecBNow.y += this->slots[ec].height[2];
        } else if (this->slots[ec].flag1[1] == 1) {
          rx = this->placement.position.x - this->slots[ec].vecBNow.x;
          rz = this->placement.position.z - this->slots[ec].vecBNow.z;
          this->Get_Angle(rx, rz, &angle);

          if (this->slots[ec].rotStart < angle - 4 || this->slots[ec].rotStart > angle + 4) {
            this->slots[ec].rotStart += 5;

            if (this->slots[ec].rotStart >= 360) {
              this->slots[ec].rotStart -= 360;
            }
          } else {
            this->slots[ec].flag1[1] = 2;
          }
        } else {
          this->slots[ec].alphaB -= 12;

          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }

          this->slots[ec].vecBNow.y -= this->slots[ec].height[2] * 1.0f;
        }

        this->slots[ec].vecBNow.x += this->slots[ec].height[1] * g_cosTable[this->slots[ec].rotStart];
        this->slots[ec].vecBNow.z += this->slots[ec].height[1] * g_sinTable[this->slots[ec].rotStart];
      }
    }
  }
}

// OFFSET: 0x00BBF520
// FUNCTION: fn_19817
bool CEffectPrim::PrimKouenka() {
  FollowMaster(*this);

  for (int index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      for (int i = 0; i < 4; i += 2) {
        if (this->slots[index].height[i + 1] > this->slots[index].height[i]) {
          this->slots[index].height[i] += 3;

          if (this->slots[index].height[i] > 359) {
            this->slots[index].height[i] = 359;
          }

          if (this->slots[index].height[i] > this->slots[index].height[i + 1]) {
            this->slots[index].height[i + 1] = static_cast<float>(Random(static_cast<int>(this->slots[index].height[i])));
          }
        } else {
          this->slots[index].height[i] -= 2;

          if (this->slots[index].height[i] < 0) {
            this->slots[index].height[i] = 0;
          }

          if (this->slots[index].height[i] <= this->slots[index].height[i + 1]) {
            this->slots[index].height[i + 1] = static_cast<float>(359 - Random(static_cast<int>(this->slots[index].height[i])));
          }
        }
      }

      this->slots[index].vecBPre.y -= this->slots[index].maxHeight;
      this->alpha -= 3;

      if (this->alpha < 3) {
        this->alpha = 0;
      }

      this->slots[index].vecBPre.x += 0.15f * g_sinTable[static_cast<int>(this->slots[index].height[0])];
      this->slots[index].vecBPre.z += 0.15f * g_sinTable[static_cast<int>(this->slots[index].height[2])];

      this->deltaPos = this->slots[index].vecBPre;
    }
  }

  this->placement.position = this->deltaPos;

  if ((this->pattern & 0x20) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    const float longitude = mode->camera->camera.yaw;
    this->roll = this->render.angle - longitude;
  }

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BC27B0
// FUNCTION: fn_19834
bool CEffectPrim::PrimSakura() {
  this->placement.position.x = this->master->placement.position.x;
  this->placement.position.y = this->master->placement.position.y;
  this->placement.position.z = this->master->placement.position.z;

  EffectPrimitiveSlot& slot = this->slots[0];

  if (slot.life == 1) {
    for (int i = 0; i < 4; i += 2) {
      if (slot.height[i + 1] > slot.height[i]) {
        slot.height[i] += 3;

        if (slot.height[i] > 359) {
          slot.height[i] = 359;
        }

        if (slot.height[i] > slot.height[i + 1]) {
          slot.height[i + 1] = static_cast<float>(Random(static_cast<int>(slot.height[i])));
        }
      } else {
        slot.height[i] -= 2;

        if (slot.height[i] < 0) {
          slot.height[i] = 0;
        }

        if (slot.height[i] <= slot.height[i + 1]) {
          slot.height[i + 1] = static_cast<float>(359 - Random(static_cast<int>(slot.height[i])));
        }
      }
    }

    slot.vecBPre.y += slot.maxHeight;

    if (slot.flag1[0] == 0) {
      slot.vecBPre.x += 0.24f * g_sinTable[static_cast<int>(slot.height[0])];
      slot.vecBPre.z += 0.30f * g_sinTable[static_cast<int>(slot.height[2])];
    } else {
      slot.vecBPre.x += 0.12f * g_sinTable[static_cast<int>(slot.height[0])];
      slot.vecBPre.z += 0.15f * g_sinTable[static_cast<int>(slot.height[2])];
    }

    if (slot.vecBPre.y > this->placement.position.y) {
      slot.vecBPre.x = this->placement.position.x + Random(300) - 150;
      slot.vecBPre.y = this->placement.position.y - 200;
      slot.vecBPre.z = this->placement.position.z + Random(300) - 150;
    }

    this->deltaPos = slot.vecBPre;
  }

  this->placement.position = this->deltaPos;

  if ((this->pattern & 0x20) != 0) {
    this->roll = this->render.angle - g_modeMgr.GetGameMode()->camera->camera.yaw;
  }

  this->ProcessAlpha();
  this->ShiftSegment();
  return this->AnimMotion();
}

// OFFSET: 0x00BC4410
// FUNCTION: fn_19843
void CEffectPrim::PrimTeiHit2() {
  FaceCamera(this->slots);
  this->placement.position = this->master->placement.position;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->slots[ec].life != 1) {
      continue;
    }

    ++this->slots[ec].process;

    if (this->slots[ec].process <= 0) {
      continue;
    }

    this->slots[ec].fullDisplayAngle -= 5;

    if (this->slots[ec].fullDisplayAngle < 0) {
      this->slots[ec].fullDisplayAngle += 360;
    }

    if (this->slots[ec].process == 1) {
      const float rx = this->deltaPos.x - this->placement.position.x;
      const float rz = this->deltaPos.z - this->placement.position.z;
      this->Get_Angle(rx, rz, &this->slots[ec].rotStart);
      this->slots[ec].rotStart += Random(60) - 30;

      if (this->slots[ec].rotStart >= 360) {
        this->slots[ec].rotStart -= 360;
      }

      if (this->slots[ec].rotStart < 0) {
        this->slots[ec].rotStart += 360;
      }
    } else if (this->slots[ec].process <= 10) {
      this->slots[ec].alphaB += 15;
    } else {
      this->slots[ec].alphaB -= 3;

      if (this->slots[ec].alphaB < 0) {
        this->slots[ec].alphaB = 0;
        this->slots[ec].life = 0;
      }
    }

    this->slots[ec].vecBNow.y += this->slots[ec].height[2];
    this->slots[ec].vecBNow.x += this->slots[ec].height[1] * g_cosTable[this->slots[ec].rotStart];
    this->slots[ec].vecBNow.z += this->slots[ec].height[1] * g_sinTable[this->slots[ec].rotStart];
  }
}

// OFFSET: 0x00BC3C70
// FUNCTION: fn_19840
__declspec(noinline) bool CEffectPrim::PrimSuperAngel() {
  this->placement.position.x = this->master->placement.position.x;
  this->placement.position.y = this->master->placement.position.y;
  this->placement.position.z = this->master->placement.position.z;

  if (this->slots[0].life == 1) {
    ++this->slots[0].process;
    this->slots[0].vecBNow.y -= 0.1f;
    this->slots[0].vecBPre = this->slots[0].vecBNow;
    this->deltaPos.x = this->slots[0].vecBPre.x;
    this->deltaPos.y = this->slots[0].vecBPre.y;
    this->deltaPos.z = this->slots[0].vecBPre.z;

    if (this->slots[0].process < 50) {
      if (this->slots[0].flag1[1] == 0) {
        if (this->slots[0].flag1[0] == 1) {
          if (this->alpha < 200.0f) {
            this->alpha += 5.0f;
          }
        } else if (this->slots[0].flag1[0] == 10) {
          if (this->alpha < 255.0f) {
            this->alpha += 10.0f;
          }

          if (this->alpha > 255.0f) {
            this->alpha = 255.0f;
          }
        } else if (this->slots[0].flag1[0] == 11) {
          this->alpha = 0.0f;
        } else if (this->slots[0].flag1[0] >= 2) {
          if (this->slots[0].process < 30 && this->alpha < 150.0f) {
            this->alpha += 5.0f;
          }
        } else if (this->alpha < 245.0f) {
          this->alpha += 5.0f;
        }
      } else if (this->alpha < static_cast<float>(40 - this->slots[0].flag1[1])) {
        this->alpha += 1.0f;
      }
    }

    if (this->slots[0].process > 30) {
      if (this->slots[0].flag1[0] == 0) {
        if (this->slots[0].process % 3 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 29) {
          this->render.curMotion = 29;
        }
      } else if (this->slots[0].flag1[0] == 1) {
        if (this->slots[0].process % 3 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 29) {
          this->render.curMotion = 29;
        }
      } else if (this->slots[0].flag1[0] == 10 || this->slots[0].flag1[0] == 11) {
        if (this->slots[0].process % 4 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 15) {
          this->render.curMotion = 15;
        }
      } else if (this->slots[0].flag1[0] >= 2) {
        if (this->slots[0].process % 3 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 29) {
          this->render.curMotion = 29;
        }
      }
    }

    if (this->slots[0].flag1[0] == 0) {
      if (this->slots[0].process > 100) {
        this->alpha -= 4.0f;

        if (this->alpha < 0.0f) {
          this->alpha = 0.0f;
        }
      }
    } else if (this->slots[0].flag1[0] == 2) {
      if (this->slots[0].process > 30) {
        this->alpha -= 3.0f;

        if (this->alpha < 0.0f) {
          this->alpha = 0.0f;
        }
      }
    } else if (this->slots[0].flag1[0] == 3) {
      if (this->slots[0].process > 60) {
        this->alpha -= 3.0f;

        if (this->alpha < 0.0f) {
          this->alpha = 0.0f;
        }
      }
    } else if (this->slots[0].flag1[0] == 4) {
      if (this->slots[0].process > 70) {
        this->alpha -= 3.0f;

        if (this->alpha < 0.0f) {
          this->alpha = 0.0f;
        }
      }
    } else if (this->slots[0].flag1[0] == 10) {
      if (this->slots[0].process > 100) {
        this->alpha -= 6.0f;

        if (this->alpha < 0.0f) {
          this->alpha = 0.0f;
        }
      }
    } else if (this->slots[0].flag1[1] != 0) {
      if (this->slots[0].process > 75) {
        this->alpha -= 3.0f;

        if (this->alpha < 0.0f) {
          this->alpha = 0.0f;
        }
      }
    } else if (this->slots[0].process > 75) {
      this->alpha -= 6.0f;

      if (this->alpha < 0.0f) {
        this->alpha = 0.0f;
      }
    }
  }

  this->placement.position.x = this->deltaPos.x;
  this->placement.position.y = this->deltaPos.y;
  this->placement.position.z = this->deltaPos.z;
  this->ShiftSegment();
  return true;
}

// OFFSET: 0x00BC3FA0
// FUNCTION: fn_19841
void CEffectPrim::PrimTanji2() {
  float rx;
  float rz;
  char ra;

  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].process > 0) {
        if (this->slots[ec].flag1[2] == 1) {
          ra = 1;
        } else {
          ra = 3;
        }

        if (this->slots[ec].flag1[2] == 1) {
          if (this->slots[ec].process <= 10) {
            this->slots[ec].alphaB += 25;
          }

          if (this->slots[ec].alphaB >= 255) {
            this->slots[ec].alphaB = 255;
          }
        }

        if (this->slots[ec].process % ra == 0) {
          if (this->slots[ec].process > 3) {
            this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
            this->slots[ec + 3].distance = this->slots[ec + 2].distance;
            this->slots[ec + 3].height[8] = this->slots[ec + 2].height[8];
            this->slots[ec + 3].alphaB = this->slots[ec + 2].alphaB - 25;

            if (this->slots[ec + 3].alphaB < 0) {
              this->slots[ec + 3].alphaB = 0;
            }

            this->slots[ec + 3].vecBNow = this->slots[ec + 2].vecBNow;

            this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
            this->slots[ec + 3].flag1[0] = this->slots[ec + 2].flag1[0];
          }

          if (this->slots[ec].process > 2) {
            this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
            this->slots[ec + 2].distance = this->slots[ec + 1].distance;
            this->slots[ec + 2].height[8] = this->slots[ec + 1].height[8];
            this->slots[ec + 2].alphaB = this->slots[ec + 1].alphaB - 25;

            if (this->slots[ec + 2].alphaB < 0) {
              this->slots[ec + 2].alphaB = 0;
            }

            this->slots[ec + 2].vecBNow = this->slots[ec + 1].vecBNow;

            this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
            this->slots[ec + 2].flag1[0] = this->slots[ec + 1].flag1[0];
          }

          if (this->slots[ec].process > 1) {
            this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
            this->slots[ec + 1].distance = this->slots[ec].distance;
            this->slots[ec + 1].height[8] = this->slots[ec].height[8];
            this->slots[ec + 1].alphaB = this->slots[ec].alphaB - 150;

            if (this->slots[ec + 1].alphaB < 0) {
              this->slots[ec + 1].alphaB = 0;
            }

            this->slots[ec + 1].vecBNow = this->slots[ec].vecBNow;

            this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
            this->slots[ec + 1].flag1[0] = this->slots[ec].flag1[0];
          }
        }

        this->slots[ec].fullDisplayAngle -= 15;

        if (this->slots[ec].fullDisplayAngle < 0) {
          this->slots[ec].fullDisplayAngle += 360;
        }

        if (this->slots[ec].process == 1) {
          rx = this->deltaPos.x - this->slots[ec].vecBNow.x;
          rz = this->deltaPos.z - this->slots[ec].vecBNow.z;
          this->Get_Angle(rx, rz, &this->slots[ec].rotStart);
        }

        this->slots[ec].vecBNow.x += this->slots[ec].height[1] * g_cosTable[this->slots[ec].rotStart];
        this->slots[ec].vecBNow.z += this->slots[ec].height[1] * g_sinTable[this->slots[ec].rotStart];

        if (this->slots[ec].process % 4 == 0) {
          CRagEffect* effect = g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_AIRTEXTURE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);

          if (effect) {
            vector3d position = this->slots[ec].vecBNow;
            effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BBE350
// FUNCTION: fn_19811
bool CEffectPrim::PrimGhost() {
  int angle;

  FollowMaster(*this);

  for (int index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process <= 250) {
        if (this->slots[index].height[1] > this->alpha) {
          this->alpha += 1.0f;
        }
      }

      if (this->slots[index].process >= 2600) {
        int a;
        a = 360;
        a /= this->slots[index].flag1[0];

        if (this->slots[index].flag1[2] <= 1) {
          if (this->slots[index].process % a == 0) {
            ++this->slots[index].flag1[0];
          }

          this->slots[index].distance *= 1.002f;
        }

        if (this->slots[index].process % 15 == 0) {
          if (this->slots[index].flag1[2] == 2) {
            this->alpha -= 5.0f;
          } else {
            this->alpha -= 1.0f;
          }

          if (this->alpha < 0.0f) {
            this->alpha = 0.0f;
          }
        }
      }

      this->slots[index].riseAngle += 3;

      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }

      this->slots[index].rotStart += this->slots[index].flag1[0];

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      this->slots[index].vecBPre = this->slots[index].vecBNow;

      if (this->slots[index].flag1[2] == 2) {
        int doubled;
        doubled = this->slots[index].rotStart * 2;

        if (doubled >= 360) {
          doubled -= 360;
        }

        this->slots[index].vecBPre.x += this->slots[index].distance * g_cosTable[this->slots[index].rotStart];
        this->slots[index].vecBPre.z += this->slots[index].distance * g_sinTable[doubled];
      } else {
        this->slots[index].vecBPre.x += this->slots[index].distance * g_cosTable[this->slots[index].rotStart];
        this->slots[index].vecBPre.z += this->slots[index].distance * g_sinTable[this->slots[index].rotStart];
      }

      this->slots[index].vecBPre.y += this->slots[index].maxHeight * g_sinTable[this->slots[index].riseAngle];

      this->deltaPos = this->slots[index].vecBPre;

      CGameMode* mode = g_modeMgr.GetGameMode();
      const float longitude = mode->camera->camera.yaw;
      int a2;
      a2 = static_cast<int>(longitude);

      angle = this->slots[index].rotStart;
      angle = angle + a2;

      if (angle < 0) {
        angle += 360;
      }

      if (angle >= 360) {
        angle -= 360;
      }

      if (this->slots[index].flag1[2] == 0) {
        if (angle >= 180 && angle < 270) {
          this->render.previousAnimation = 6;
        } else if (angle >= 90 && angle < 180) {
          this->render.previousAnimation = 0;
        } else if (angle >= 0 && angle < 90) {
          this->render.previousAnimation = 0;
        } else {
          this->render.previousAnimation = 6;
        }
      } else {
        if (ClampedRandom(999) == 1) {
          this->render.previousAnimation = 1;
        }

        if (ClampedRandom(1001) == 0) {
          this->render.previousAnimation = 0;
        }
      }
    }
  }

  this->placement.position = this->deltaPos;

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BC4730
// FUNCTION: fn_19844
void CEffectPrim::PrimThrowItem() {
  float rx;
  float rz;

  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      float a;
      float b;

      ++this->slots[ec].process;

      if (this->slots[ec].process % 2 == 1) {
        if (this->slots[ec].process > 3) {
          this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
          this->slots[ec + 3].distance = this->slots[ec + 2].distance;
          this->slots[ec + 3].height[8] = this->slots[ec + 2].height[8];
          this->slots[ec + 3].alphaB = this->slots[ec + 2].alphaB - 25;

          if (this->slots[ec + 3].alphaB < 0) {
            this->slots[ec + 3].alphaB = 0;
          }

          this->slots[ec + 3].vecBNow = this->slots[ec + 2].vecBNow;

          this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
          this->slots[ec + 3].flag1[0] = this->slots[ec + 2].flag1[0];
        }

        if (this->slots[ec].process > 2) {
          this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
          this->slots[ec + 2].distance = this->slots[ec + 1].distance;
          this->slots[ec + 2].height[8] = this->slots[ec + 1].height[8];
          this->slots[ec + 2].alphaB = this->slots[ec + 1].alphaB - 25;

          if (this->slots[ec + 2].alphaB < 0) {
            this->slots[ec + 2].alphaB = 0;
          }

          this->slots[ec + 2].vecBNow = this->slots[ec + 1].vecBNow;

          this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
          this->slots[ec + 2].flag1[0] = this->slots[ec + 1].flag1[0];
        }

        if (this->slots[ec].process > 1) {
          this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
          this->slots[ec + 1].distance = this->slots[ec].distance;
          this->slots[ec + 1].height[8] = this->slots[ec].height[8];
          this->slots[ec + 1].alphaB = this->slots[ec].alphaB - 150;

          if (this->slots[ec + 1].alphaB < 0) {
            this->slots[ec + 1].alphaB = 0;
          }

          this->slots[ec + 1].vecBNow = this->slots[ec].vecBNow;

          this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
          this->slots[ec + 1].flag1[0] = this->slots[ec].flag1[0];
        }
      }

      if (this->slots[ec].flag1[2] == 15) {
        this->slots[ec].fullDisplayAngle += 45;
      } else {
        this->slots[ec].fullDisplayAngle += 10;
      }

      if (this->slots[ec].fullDisplayAngle >= 360) {
        this->slots[ec].fullDisplayAngle -= 360;
      }

      if (this->slots[ec].process == 1) {
        rx = this->deltaPos.x - this->slots[ec].vecBNow.x;
        rz = this->deltaPos.z - this->slots[ec].vecBNow.z;
        this->Get_Angle(rx, rz, &this->slots[ec].rotStart);
      }

      b = static_cast<float>(this->slots[ec].process);
      b /= static_cast<float>(this->slots[ec].flag1[1]);

      if (b > 1.05f) {
        this->slots[ec].alphaB -= 20;

        if (this->slots[ec].alphaB < 0) {
          this->slots[ec].alphaB = 0;
        }
      } else {
        int sinH;

        if (b > 1.0f) {
          b = 1.0f;
        }

        a = 180.0f * b;
        sinH = static_cast<int>(a);
        this->slots[ec].vecBPre.y += this->slots[ec].height[2];

        if (this->slots[ec].flag1[2] == 0) {
          this->slots[ec].vecBNow.y = this->slots[ec].vecBPre.y - g_sinTable[sinH] * 10.0f;
        } else if (this->slots[ec].flag1[2] == 15) {
          this->slots[ec].vecBNow.y = this->slots[ec].vecBPre.y - g_sinTable[sinH];
        } else {
          this->slots[ec].vecBNow.y = this->slots[ec].vecBPre.y - g_sinTable[sinH] * 30.0f;
        }

        this->slots[ec].vecBNow.x += this->slots[ec].height[1] * g_cosTable[this->slots[ec].rotStart];
        this->slots[ec].vecBNow.z += this->slots[ec].height[1] * g_sinTable[this->slots[ec].rotStart];
      }
    }
  }
}

// OFFSET: 0x00BC06B0
// FUNCTION: fn_19822
bool CEffectPrim::PrimPeong() {
  FaceCamera(this->slots);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 0) {
      continue;
    }

    if (this->slots[index].process <= 90) {
      const float cosine = g_cosTable[this->slots[index].riseAngle];
      float sine = g_sinTable[this->slots[index].riseAngle];
      this->slots[index].vecBPre.x += cosine * this->slots[index].maxHeight;
      this->slots[index].vecBPre.z += sine * this->slots[index].maxHeight;

      int angle = this->slots[index].process * 2;

      if (angle >= 360) {
        angle -= 360;
      }

      sine = g_sinTable[angle];
      this->slots[index].vecBPre.y = this->slots[index].vecBNow.y - sine * this->slots[index].maxHeight * 50.0f;
    }

    if (this->slots[index].process <= 25) {
      this->slots[index].alphaB += 2;
    }

    if (this->slots[index].process > 70) {
      --this->slots[index].alphaB;
    }

    if (this->slots[index].alphaB < 0) {
      this->slots[index].alphaB = 0;
    }
  }

  return true;
}

// OFFSET: 0x00BBDE10
// FUNCTION: fn_19810
void CEffectPrim::PrimGI3() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;
      this->slots[index].distance -= 0.01f;

      if (this->slots[index].process >= 10) {
        this->slots[index].alphaB -= 1;

        if (this->slots[index].alphaB <= 0) {
          this->slots[index].alphaB = 0;

          if (this->slots[index].process > 30) {
            this->slots[index].life = 0;
          }

          this->slots[index].distance = 20.0f;
          this->slots[index].riseAngle = 81 + 9;
        }
      } else {
        this->slots[index].alphaB += 10;
      }

      for (int sample = 0; sample < 21; ++sample) {
        this->slots[index].height[sample] = this->slots[index].maxHeight * g_sinTable[this->slots[index].process];
      }
    }
  }
}

// OFFSET: 0x00BB6F30
// FUNCTION: fn_19779
bool CEffectPrim::Prim3DParticle() {
  this->orgPos = this->master->placement.position + this->deltaPos2;

  const int frame = this->stateCnt;

  if (frame == this->changePoint) {
    this->speed3d.x = this->changeSpeedX;
    this->speed3d.y = this->changeSpeedY;
    this->speed3d.z = this->changeSpeedZ;
    this->deltaPosAccel.x = this->changeAccelX;
    this->deltaPosAccel.y = this->changeAccelY;
    this->deltaPosAccel.z = this->changeAccelZ;
  }

  this->speed += this->accel;
  this->sizeSpeed += this->sizeAccel;

  if ((this->pattern & 0x400u) != 0) {
    this->speed3d.x += this->deltaPosAccel.x;
    this->speed3d.y += this->deltaPosAccel.y;
    this->speed3d.z += this->deltaPosAccel.z;

    this->deltaPos += this->speed3d;
    this->roll += this->rollSpeed;
    this->size += this->sizeSpeed;
  } else if ((this->pattern & 1u) != 0 || frame > this->fadeInCnt) {
    Forward(this->speed3d, this->speed, this->transform.values);

    this->deltaPos += this->speed3d;
    this->roll += this->rollSpeed;
    this->size += this->sizeSpeed;
  }

  if ((this->pattern & 2u) != 0) {
    if (this->stateCnt % this->chCnt == 0) {
      this->chCnt = ClampedRandom(8) + 12;
      this->deltaPos3.x = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;
      this->deltaPos3.z = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;

      if (ClampedRandom(2) == 0) {
        this->deltaPos3.x *= -1.0f;
      }

      if (ClampedRandom(2) == 0) {
        this->deltaPos3.z *= -1.0f;
      }
    }

    this->deltaPos.x += this->deltaPos3.x;
  }

  if ((this->pattern & 4u) != 0) {
    if (this->stateCnt % this->chCnt == 0) {
      this->speed = static_cast<float>(ClampedRandom(35) + 15) / 100.0f;
      this->longitude = (this->longitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->latitude = (this->latitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->transform.MakeYRotation(GetRadian(static_cast<int>(this->longitude)));
      this->transform.AppendXRotation(GetRadian(static_cast<int>(this->latitude)));
      this->chCnt = ClampedRandom(10) + 5;
    }
  }

  if ((this->pattern & 8u) != 0) {
    if (this->stateCnt % this->chCnt == 0) {
      this->longitude = (this->longitude - 5.0f) + static_cast<float>(ClampedRandom(10));
      this->latitude = (this->latitude - 5.0f) + static_cast<float>(ClampedRandom(10));
      this->transform.MakeXRotation(GetRadian(static_cast<int>(this->latitude)));
      this->transform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));
      this->chCnt = ClampedRandom(15) + 5;
    }
  }

  this->placement.position = this->orgPos + this->deltaPos;

  if ((this->pattern & 0x100u) != 0) {
    if (this->CalcDist(this->master->deltaPos.x, this->master->deltaPos.z) <= 3.0f) {
      return false;
    }
  }

  if ((this->pattern & 0x20u) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->roll = this->render.angle - mode->camera->camera.yaw;
  }

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BB75B0
// FUNCTION: fn_19780
bool CEffectPrim::Prim3DParticleGravity() {
  CGameMode* mode = g_modeMgr.GetGameMode();

  this->orgPos = this->master->placement.position + this->deltaPos2;

  this->speed += this->accel;
  this->gravSpeed += this->gravAccel;
  this->speed = this->speed < 0.0f ? 0.0f : this->speed;

  Forward(this->speed3d, this->speed, this->transform.values);
  this->deltaPos.x += this->speed3d.x;
  this->deltaPos.y += this->gravSpeed;
  this->deltaPos.z += this->speed3d.z;

  this->placement.position = this->orgPos + this->deltaPos;
  this->size += this->sizeSpeed;

  const float z = this->placement.position.z;
  if (this->gravSpeed > 0.0f && this->placement.position.y > mode->scene->terrain->Height(this->placement.position.x, z)) {
    this->gravSpeed /= -1.5f;

    if (this->playWaveType == 1) {
      char name[52];
      std::sprintf(name, "effect\\EF_Coin%d.wav", ClampedRandom(3) + 1);
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      g_soundMgr->PlayWave(
        name, this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
      );
    }
  }

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BB9610
// FUNCTION: fn_19786
bool CEffectPrim::Prim3DTextureNoMaster() {
  vector3d origin;
  origin = this->orgPos + this->deltaPos2;

  if (this->changePoint == this->stateCnt) {
    if (this->changeWidthSpeed != 0.0001f) {
      this->widthSpeed = this->changeWidthSpeed;
    }

    if (this->changeHeightSpeed != 0.0001f) {
      this->heightSpeed = this->changeHeightSpeed;
    }

    if (this->changeSpeed != 0.0001f) {
      this->speed = this->changeSpeed;
    }

    if (this->changeWidthAccel != 0.0001f) {
      this->widthAccel = this->changeWidthAccel;
    }

    if (this->changeHeightAccel != 0.0001f) {
      this->heightAccel = this->changeHeightAccel;
    }

    if (this->changeAccel != 0.0001f) {
      this->accel = this->changeAccel;
    }

    if (this->changeSpeedX != 0.0001f) {
      this->speed3d.x = this->changeSpeedX;
    }

    if (this->changeSpeedY != 0.0001f) {
      this->speed3d.y = this->changeSpeedY;
    }

    if (this->changeSpeedZ != 0.0001f) {
      this->speed3d.z = this->changeSpeedZ;
    }

    if (this->changeAccelX != 0.0001f) {
      this->deltaPosAccel.x = this->changeAccelX;
    }

    if (this->changeAccelY != 0.0001f) {
      this->deltaPosAccel.y = this->changeAccelY;
    }

    if (this->changeAccelZ != 0.0001f) {
      this->deltaPosAccel.z = this->changeAccelZ;
    }
  }

  this->speed3d += this->deltaPosAccel;

  this->widthSpeed += this->widthAccel;
  this->heightSpeed += this->heightAccel;
  this->longSpeed += this->longAccel;
  this->latiSpeed += this->latiAccel;

  this->speed += this->accel;

  if ((this->pattern & 0x400u) != 0) {
    this->speed3d = {0.0f, 0.0f, 0.0f};
    this->speed3d.MatrixMult(vector3d(0.0f, 0.0f, this->speed), this->transform);
    this->deltaPos += this->speed3d;
  } else if ((this->pattern & 0x100u) != 0) {
    this->deltaPos += this->speed3d;
  } else {
    this->speed3d.MatrixMult(vector3d(0.0f, 0.0f, this->speed), this->transform);
    this->deltaPos += this->speed3d;
  }

  if ((this->pattern & 0x400u) != 0) {
    if (g_masterReachDistance >= this->CalcDist(this->master->deltaPos.x, this->master->deltaPos.z)) {
      this->masterReached = 1;
      return false;
    }

    this->longitude = this->render.angle;
  }

  this->placement.position = origin + this->deltaPos;
  this->widthSize += this->widthSpeed;
  this->longitude += this->longSpeed;
  this->heightSize += this->heightSpeed;
  float& latitude = this->latitude;
  latitude += this->latiSpeed;

  if (this->heightSize > this->maxHeightSize) {
    this->heightSpeed = this->heightAccel = 0;
  }

  if ((this->pattern & 0x200u) != 0) {
    this->rotTransform.MakeZRotation(g_modeMgr.GetGameMode()->camera->camera.pitch);
    this->rotTransform.AppendYRotation(GetRadian(static_cast<int>(this->render.angle)));
  } else if ((this->pattern & 0x40u) != 0) {
    const CGameMode* mode = g_modeMgr.GetGameMode();
    this->longitude = mode->camera->camera.yaw + g_cameraYawOffset;
    this->roll = mode->camera->camera.pitch;
    this->rotTransform.MakeXRotation(GetRadian(static_cast<int>(this->latitude)));
    this->rotTransform.AppendZRotation(GetRadian(static_cast<int>(this->roll)));
    this->rotTransform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));
  } else {
    this->rotTransform.MakeZRotation(GetRadian(static_cast<int>(this->roll)));
    this->rotTransform.AppendXRotation(GetRadian(static_cast<int>(this->latitude)));
    this->rotTransform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));
  }

  if ((this->pattern & 2u) != 0) {
    this->v1 = this->chCnt / 10.0f;
    this->v2 = this->chCnt / 10.0f + 1.0f;

    if (++this->chCnt == 10) {
      this->chCnt = 0;
    }
  }

  if ((this->pattern & 0x10u) != 0) {
    this->master->deltaPos = this->deltaPos2 + this->deltaPos;
  }

  if ((this->pattern & 4u) != 0 && this->placement.position.y > g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z)) {
    this->pattern &= ~4u;
    this->stateCnt = this->duration - 25;
    this->speed = 0;
    this->master->flag = 1;
  }

  if ((this->pattern & 0x20u) != 0 && this->stateCnt % this->type == 0) {
    this->heightSpeed *= -1.0f;
  }

  if ((this->pattern & 0x800u) != 0 && (this->red == 254 || this->blue == 254 || this->green == 254)) {
    if (this->RGBCycleDelay != 0) {
      ++this->RGBCycleCnt;
    }

    if (this->RGBCycleDelay == this->RGBCycleCnt) {
      this->red += this->redSpeed;
      this->green += this->greenSpeed;
      this->blue += this->blueSpeed;
      this->RGBCycleCnt = 0;
    }
  } else {
    this->red += this->redSpeed;
    this->green += this->greenSpeed;
    this->blue += this->blueSpeed;
  }

  if ((this->pattern & 0x800u) != 0) {
    if (this->red > 254) {
      this->red = 0;
    } else if (this->red < 0) {
      this->red = 254;
    }

    if (this->green > 254) {
      this->green = 0;
    } else if (this->green < 0) {
      this->green = 254;
    }

    if (this->blue > 254) {
      this->blue = 0;
    } else if (this->blue < 0) {
      this->blue = 254;
    }
  } else {
    if (this->red > 255) {
      this->red = 0;
    } else if (this->red < 0) {
      this->red = 255;
    }

    if (this->green > 255) {
      this->green = 255;
    } else if (this->green < 0) {
      this->green = 0;
    }

    if (this->blue > 255) {
      this->blue = 255;
    } else if (this->blue < 0) {
      this->blue = 0;
    }
  }

  this->ProcessAlpha();

  if (this->stateCnt % this->animSpeed == 0) {
    const auto totalTexture = this->totalTexture;
    const auto next = this->render.curMotion + 1u;
    this->render.curMotion = next;

    if (this->repeatAnim == 0) {
      if (next == totalTexture) {
        return false;
      }
    } else {
      this->render.curMotion = static_cast<int>(next) % totalTexture;
    }
  }

  return true;
}

// OFFSET: 0x00BB78A0
// FUNCTION: fn_19781
bool CEffectPrim::Prim3DParticleNoMaster() {
  vector3d orgPos = this->orgPos + this->deltaPos2;

  const int frame = this->stateCnt;

  if (frame == this->changePoint) {
    this->speed3d.x = this->changeSpeedX;
    this->speed3d.y = this->changeSpeedY;
    this->speed3d.z = this->changeSpeedZ;
    this->deltaPosAccel.x = this->changeAccelX;
    this->deltaPosAccel.y = this->changeAccelY;
    this->deltaPosAccel.z = this->changeAccelZ;
  }

  this->speed += this->accel;
  this->sizeSpeed += this->sizeAccel;

  if ((this->pattern & 0x400u) != 0) {
    this->speed3d.x += this->deltaPosAccel.x;
    this->speed3d.y += this->deltaPosAccel.y;
    this->speed3d.z += this->deltaPosAccel.z;

    this->deltaPos += this->speed3d;
    this->roll += this->rollSpeed;
    this->size += this->sizeSpeed;
  } else if ((this->pattern & 1u) != 0 || frame > this->fadeInCnt) {
    Forward(this->speed3d, this->speed, this->transform.values);

    this->deltaPos += this->speed3d;
    this->roll += this->rollSpeed;
    this->size += this->sizeSpeed;
  }

  if ((this->pattern & 2u) != 0) {
    if (this->stateCnt % this->chCnt == 0) {
      this->chCnt = ClampedRandom(8) + 12;
      this->deltaPos3.x = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;
      this->deltaPos3.z = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;

      if (ClampedRandom(2) == 0) {
        this->deltaPos3.x *= -1.0f;
      }

      if (ClampedRandom(2) == 0) {
        this->deltaPos3.z *= -1.0f;
      }
    }

    this->deltaPos.x += this->deltaPos3.x;
  }

  if ((this->pattern & 4u) != 0) {
    if (this->stateCnt % this->chCnt == 0) {
      this->speed = static_cast<float>(ClampedRandom(35) + 15) / 100.0f;
      this->longitude = (this->longitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->latitude = (this->latitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->transform.MakeYRotation(GetRadian(static_cast<int>(this->longitude)));
      this->transform.AppendXRotation(GetRadian(static_cast<int>(this->latitude)));
      this->chCnt = ClampedRandom(10) + 5;
    }
  }

  if ((this->pattern & 8u) != 0) {
    if (this->stateCnt % this->chCnt == 0) {
      this->longitude = (this->longitude - g_fireflyModeFive) + static_cast<float>(ClampedRandom(10));
      this->latitude = (this->latitude - g_fireflyModeFive) + static_cast<float>(ClampedRandom(10));
      this->transform.MakeXRotation(GetRadian(static_cast<int>(this->latitude)));
      this->transform.AppendYRotation(GetRadian(static_cast<int>(this->longitude)));
      this->chCnt = ClampedRandom(15) + 5;
    }
  }

  this->placement.position = orgPos + this->deltaPos;

  if ((this->pattern & 0x20u) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->roll = this->render.angle - mode->camera->camera.yaw;
  }

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BB7EC0
// FUNCTION: fn_19782
bool CEffectPrim::Prim3DParticleOrbit() {
  this->orgPos = this->master->placement.position;

  this->radiusSpeed += this->radiusAccel;
  this->gravSpeed += this->gravAccel;
  this->longSpeed += this->longAccel;

  this->radius += this->radiusSpeed;
  this->longitude += this->longSpeed;
  this->deltaPos2.y += this->gravSpeed;
  this->orgPos += this->deltaPos2;
  this->roll += this->rollSpeed;

  if (this->stateCnt == this->changePoint) {
    this->gravSpeed = this->changeSpeed;
    this->gravAccel = this->changeAccel;
  }

  if (this->chRadiSpeed != 0) {
    int index = this->colorCycleIndex;
    const std::uint32_t count = this->chPoint.size();

    if (index < 0 || static_cast<std::uint32_t>(index) >= count) {
      this->colorCycleIndex = 0;
      index = 0;
    }

    if (static_cast<float>(this->stateCnt) == this->chPoint[index]) {
      this->radiusSpeed = this->chVal1[index];
      this->radiusAccel = this->chVal2[index];
      this->colorCycleIndex = index + 1;
    }
  }

  this->transform.MakeYRotation(GetRadian(static_cast<int>(this->longitude)));
  Forward(this->deltaPos, this->radius, this->transform.values);
  this->placement.position = this->orgPos + this->deltaPos;
  this->size += this->sizeSpeed;

  this->latitude += this->latiSpeed;
  this->transform.AppendZRotation(this->latitude);

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BB8180
// FUNCTION: fn_19783
bool CEffectPrim::Prim3DParticleSpline() {
  auto& rotation = this->rotTransform;
  const vector3d point = this->master->placement.position + this->deltaPos2;
  const int roll = static_cast<int>(this->roll);
  this->orgPos = point;

  this->speed += this->accel;
  this->latitude += this->latiSpeed;
  this->latiSpeed += this->latiAccel;
  this->gravSpeed += this->gravAccel;

  Forward(this->speed3d, this->speed - this->gravSpeed, this->transform.values);
  rotation.MakeTransform(this->rotAxis, GetRadian(roll));
  Lift(this->deltaPos3, this->latitude, rotation.values);

  this->size += this->sizeSpeed;
  this->deltaPos -= this->speed3d;
  this->placement.position = this->orgPos + this->deltaPos + this->deltaPos3;

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BE6FE0
// FUNCTION: fn_19931
void CEffectPrim::ShiftSegment() {
  float level;

  for (int index = this->numSegment - 1; index > 0; --index) {
    this->records[index].position = this->records[index - 1].position;
    for (int i = 0; i < 4; ++i) {
      this->records[index].corners[i] = this->records[index - 1].corners[i];
    }
    this->records[index].radius = this->records[index - 1].radius;
    this->records[index].angle = this->records[index - 1].angle;
    std::memcpy(this->records[index].matrix, this->records[index - 1].matrix, sizeof(this->records[index].matrix));

    level = this->alpha / static_cast<float>(this->numSegment);
    this->records[index].alpha = this->alpha - static_cast<float>(index) * level;
    this->records[index].color = (static_cast<int>(this->records[index].alpha) << 24) + (static_cast<unsigned char>(this->red) << 16) +
                                        (static_cast<unsigned char>(this->green) << 8) + static_cast<unsigned char>(this->blue);

    level = this->size / static_cast<float>(this->numSegment);
    this->records[index].scale = this->size - static_cast<float>(index) * level / 2.0f;
  }

  this->records[0].position = this->placement.position;
  for (int i = 0; i < 4; ++i) {
    this->records[0].corners[i] = this->segPos[i];
  }
  this->records[0].radius = this->radius;
  this->records[0].scale = this->size;
  this->records[0].angle = this->longitude;
  std::memcpy(this->records[0].matrix, this->transform.values, sizeof(this->records[0].matrix));
  this->records[0].alpha = this->alpha;
  this->records[0].color = (static_cast<int>(this->records[0].alpha) << 24) + (static_cast<unsigned char>(this->red) << 16) +
                                  (static_cast<unsigned char>(this->green) << 8) + static_cast<unsigned char>(this->blue);
}

// INLINED
static __forceinline void ShrinkLast(EffectPrimitiveSlot& slot, int value, float growth) {
  const float height = slot.height[value] - 5.0f;
  slot.height[value] = height;

  if (height > 0.0f) {
    slot.distance *= growth;
  }

  if (height < 0.0f) {
    slot.height[value] = 0.0f;
  }
}

// OFFSET: 0x00BB9FA0
// FUNCTION: fn_19787
bool CEffectPrim::PrimAcidDemon() {
  this->placement.position = this->master->placement.position;

  const int middle = (21 - 1) / 2;
  const int m2 = 90 / middle;

  for (int ec = 0; ec < 4; ++ec) {
  auto& slots = this->slots;
    if (slots[ec].life == 1) {
      slots[ec].process += 1;

      if (ec == 3) {
        slots[ec].rotStart = static_cast<std::int16_t>(slots[3].rotStart + (2 + ClampedRandom(2)));
      } else {
        slots[ec].rotStart += 4 + ClampedRandom(3);
      }

      if (slots[ec].rotStart >= 360) {
        slots[ec].rotStart -= 360;
      }

      if (slots[ec].process >= 40) {
        slots[ec].alphaB -= 15;
        if (slots[ec].alphaB < 0) {
          slots[ec].alphaB = 0;
        }
      } else if (slots[ec].process < 20) {
        slots[ec].alphaB += 5;
        if (slots[ec].alphaB > 80) {
          slots[ec].alphaB = 80;
        }
      }

      if (ec == 3) {
        slots[ec].maxHeight *= 1.025f;
      } else {
        slots[ec].maxHeight *= 1.005f;
      }

      for (int i = 0; i < 21; ++i) {
        const int sinLimit = 90 + (i - middle) * m2;

        if (slots[ec].process <= 90) {
          slots[ec].height[i] = g_sinTable[sinLimit] * slots[ec].maxHeight * g_sinTable[slots[ec].process];
        } else {
          slots[ec].flag1[i] = 1;
        }

        if (slots[ec].height[i] > g_sinTable[sinLimit] * slots[ec].maxHeight) {
          slots[ec].flag1[i] = 1;
        }

        if (slots[ec].height[i] < 0.0f) {
          slots[ec].height[i] = 0.0f;
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BBA1D0
// FUNCTION: fn_19788
bool CEffectPrim::PrimAsuraCasting() {
  FaceCamera(this->slots);

  if (this->slots[0].flag1[4] == HALO_LAYER_FOLLOW_MASTER) {
    FollowMaster(*this);
  }

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    if (++this->slots[index].process <= 0) {
      continue;
    }

    if (this->slots[index].flag1[4] == HALO_LAYER_TIGHT_RAISED) {
      if (this->slots[index].process < 20) {
        this->slots[index].height[1] += 13.0f;

        if (this->slots[index].height[1] >= 33.0f) {
          this->slots[index].height[1] = 33.0f;
        }

        this->slots[index].height[2] += 13.0f;

        if (this->slots[index].height[2] >= 56.0f) {
          this->slots[index].height[2] = 56.0f;
        }

        this->slots[index].height[3] += 13.0f;

        if (this->slots[index].height[3] >= 79.0f) {
          this->slots[index].height[3] = 79.0f;
        }

        this->slots[index].height[4] += 13.0f;

        if (this->slots[index].height[4] >= 102.0f) {
          this->slots[index].height[4] = 102.0f;
        }

        this->slots[index].height[5] += 13.0f;

        if (this->slots[index].height[5] >= 125.0f) {
          this->slots[index].height[5] = 125.0f;
        }

        this->slots[index].height[6] += 13.0f;

        if (this->slots[index].height[6] >= 148.0f) {
          this->slots[index].height[6] = 148.0f;
        }

        this->slots[index].height[7] += 13.0f;

        if (this->slots[index].height[7] >= 171.0f) {
          this->slots[index].height[7] = 171.0f;
        }

        this->slots[index].height[8] += 13.0f;

        if (this->slots[index].height[8] >= 194.0f) {
          this->slots[index].height[8] = 194.0f;
        }

        this->slots[index].height[9] += 13.0f;

        if (this->slots[index].height[9] >= 217.0f) {
          this->slots[index].height[9] = 217.0f;
        }

        this->slots[index].height[10] += 13.0f;

        if (this->slots[index].height[10] >= 240.0f) {
          this->slots[index].height[10] = 240.0f;
        }
      } else {
        for (int value = 1; value < 9; ++value) {
          this->slots[index].height[value] -= 2.0f;

          if (this->slots[index].height[value] < 0.0f) {
            this->slots[index].height[value] = 0.0f;
          }
        }

        if (this->slots[index].process > 100) {
          ShrinkLast(this->slots[index], 9, 1.005f);
          ShrinkLast(this->slots[index], 10, 1.005f);
        }
      }

      continue;
    }

    if (this->slots[index].process < 20) {
        this->slots[index].height[1] += 13.0f;

        if (this->slots[index].height[1] >= 70.0f) {
          this->slots[index].height[1] = 70.0f;
        }

        this->slots[index].height[2] += 13.0f;

        if (this->slots[index].height[2] >= 90.0f) {
          this->slots[index].height[2] = 90.0f;
        }

        this->slots[index].height[3] += 13.0f;

        if (this->slots[index].height[3] >= 110.0f) {
          this->slots[index].height[3] = 110.0f;
        }

        this->slots[index].height[4] += 13.0f;

        if (this->slots[index].height[4] >= 130.0f) {
          this->slots[index].height[4] = 130.0f;
        }

        this->slots[index].height[5] += 13.0f;

        if (this->slots[index].height[5] >= 150.0f) {
          this->slots[index].height[5] = 150.0f;
        }

        this->slots[index].height[6] += 13.0f;

        if (this->slots[index].height[6] >= 170.0f) {
          this->slots[index].height[6] = 170.0f;
        }

        this->slots[index].height[7] += 13.0f;

        if (this->slots[index].height[7] >= 190.0f) {
          this->slots[index].height[7] = 190.0f;
        }

        this->slots[index].height[8] += 13.0f;

        if (this->slots[index].height[8] >= 210.0f) {
          this->slots[index].height[8] = 210.0f;
        }

        this->slots[index].height[9] += 13.0f;

        if (this->slots[index].height[9] >= 230.0f) {
          this->slots[index].height[9] = 230.0f;
        }

        this->slots[index].height[10] += 13.0f;

        if (this->slots[index].height[10] >= 250.0f) {
          this->slots[index].height[10] = 250.0f;
        }
    } else {
      for (int value = 1; value < 10; ++value) {
        this->slots[index].height[value] -= 5.0f;

        if (this->slots[index].height[value] < 0.0f) {
          this->slots[index].height[value] = 0.0f;
        }
      }

      if (this->slots[index].process > (this->slots[index].flag1[4] != HALO_LAYER_TIGHT_RAISED_QUICK_FADE ? 140 : 25)) {
        ShrinkLast(this->slots[index], 10, 1.01f);
      }
    }

    if (this->slots[index].process < 50 && this->slots[index].flag1[4] != HALO_LAYER_TIGHT_RAISED_QUICK_FADE) {
      this->slots[index].distance -= 0.1f;
    }
  }

  return true;
}

// OFFSET: 0x00BBD230
// FUNCTION: fn_48904
void CEffectPrim::PrimElectric() {
  for (int index = 0; index < 4; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process > 0) {
        this->slots[index].distance += 0.4f;
        if (this->slots[index].distance > 15.0f) {
          this->slots[index].alphaB -= 2;
        }

        if (this->slots[index].process <= 25) {
          this->slots[index].alphaB += 5 + SafeRandom(4);
        }

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
        if (this->slots[index].process == 1) {
          for (int j = 0; j < 21; j++) {
            this->slots[index].height[0] += 9;
            if (this->slots[index].height[0] > 180) {
              this->slots[index].height[0] = 180;
            } else {
              for (int value = this->slots[index].vecTNow.y; value >= 1; value--) {
                this->slots[index].height[value] = this->slots[index].height[value - 1];
                this->slots[index].flag1[value] = this->slots[index].flag1[value - 1];
              }
            }
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BBD020
// FUNCTION: fn_19803
void CEffectPrim::PrimElectric2() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    if (++this->slots[index].process <= 0) {
      continue;
    }

    this->slots[index].distance += 0.6f;

    if (this->slots[index].process <= 10) {
      const int boost = std::rand() % 6;
      this->slots[index].alphaB += static_cast<std::int16_t>((boost >= 0 ? boost : 0) + 15);
    }

    if (this->slots[index].process > 20) {
      this->slots[index].alphaB -= 5;
    }

    if (this->slots[index].alphaB < 0) {
      this->slots[index].alphaB = 0;
    }

    if (this->slots[index].process == 1) {
      for (int step = 21; step != 0; --step) {
        this->slots[index].height[0] += 18.0f;

        if (this->slots[index].height[0] >= 360.0f) {
          this->slots[index].height[0] -= 360.0f;
          continue;
        }

        for (int value = static_cast<int>(this->slots[index].vecTNow.y); value >= 1; --value) {
          this->slots[index].height[value] = this->slots[index].height[value - 1];
        }
      }
    } else {
      for (int value = 0; static_cast<float>(value) <= this->slots[index].vecTNow.y; ++value) {
        this->slots[index].height[value] += 8.0f;

        if (this->slots[index].height[value] >= 360.0f) {
          this->slots[index].height[value] -= 360.0f;
        }

        if (this->slots[index].height[value] < 0.0f) {
          this->slots[index].height[value] += 360.0f;
        }
      }
    }
  }
}

// OFFSET: 0x00BBD560
// FUNCTION: fn_19806
__declspec(noinline) bool CEffectPrim::PrimFlowerCast() {
  FollowMaster(*this);

  const int middle = (21 - 1) / 2;
  const int m2 = 90 / middle;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      const float sinwave = g_sinTable[(this->slots[index].process % 90) * 4] * 2.5f;
      this->slots[index].maxHeight = this->slots[index].vecTNow.y + sinwave;

      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }

      if (this->slots[index].riseAngle < 0) {
        this->slots[index].riseAngle += 360;
      }

      if (this->slots[index].process > 110) {
        this->slots[index].alphaB -= 1;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      } else if (this->slots[index].process < 20) {
        this->slots[index].alphaB += 5;

        if (this->slots[index].alphaB > 180) {
          this->slots[index].alphaB = 180;
        }
      }

      for (int value = 0; value < 21; ++value) {
        if (this->slots[index].flag1[value] == 0) {
          const int sinLimit = 90 + (value - middle) * m2;

          if (this->slots[index].process <= 90) {
            this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->slots[index].process];
          } else {
            this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[sinLimit];
          }

          if (this->slots[index].height[value] > this->slots[index].maxHeight * g_sinTable[sinLimit]) {
            this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[sinLimit];
            this->slots[index].flag1[value] = 1;
          }

          if (this->slots[index].height[value] < 0.0f) {
            this->slots[index].height[value] = 0.0f;
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BBD740
// FUNCTION: fn_19807
void CEffectPrim::PrimForest() {
  for (int index = 0; index < 4; ++index) {
    int phase;
    if (this->slots[index].life > 0) {
      this->slots[index].process++;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].flag1[0] == 13) {
        if (this->slots[index].process <= 40) {
          this->slots[index].alphaB += 1;
        }

        if (this->slots[index].alphaB <= 0) {
          this->slots[index].alphaB = 0;
        }
      } else if (this->slots[index].flag1[0] >= 11) {
        if (this->slots[index].process <= 40) {
          this->slots[index].alphaB += 1;
        } else if (this->slots[index].process > 140) {
          this->slots[index].alphaB -= 1;
        }

        if (this->slots[index].alphaB <= 0) {
          this->slots[index].alphaB = 0;
        }
      }

      if (index == 1 || index == 3) {
        phase = this->slots[index].process;
        phase %= 720;
        phase /= 2;

        this->slots[index].maxHeight = this->slots[index].height[0];
        this->slots[index].maxHeight += g_sinTable[phase] * 0.5f;
      }
    }
  }
}

// OFFSET: 0x00BBFDD0
// FUNCTION: fn_19819
bool CEffectPrim::PrimMapParticle() {
  FaceCamera(this->slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      for (int value = 0; value < 4; value += 2) {
        if (this->slots[index].height[value + 1] > this->slots[index].height[value]) {
          this->slots[index].height[value] += 1.0f;

          if (this->slots[index].height[value] > 359.0f) {
            this->slots[index].height[value] = 359.0f;
          }

          if (this->slots[index].height[value] > this->slots[index].height[value + 1]) {
            this->slots[index].height[value + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->slots[index].height[value])));
          }
        } else {
          this->slots[index].height[value] -= 1.0f;

          if (this->slots[index].height[value] < 0.0f) {
            this->slots[index].height[value] = 0.0f;
          }

          if (this->slots[index].height[value] <= this->slots[index].height[value + 1]) {
            this->slots[index].height[value + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->slots[index].height[value])));
          }
        }
      }

      for (int value = 4; value < 8; ++value) {
        this->slots[index].height[value] -= 1.0f;

        if (this->slots[index].height[value] < 0.0f) {
          this->slots[index].height[value] += 360.0f;
        }
      }

      this->slots[index].vecBPre.x = g_sinTable[static_cast<int>(this->slots[index].height[4])] * 20.0f;
      this->slots[index].vecBPre.z = g_cosTable[static_cast<int>(this->slots[index].height[4])] * 20.0f;

      this->slots[index].vecBNow.x = g_sinTable[static_cast<int>(this->slots[index].height[5])] * 20.0f;
      this->slots[index].vecBNow.z = g_cosTable[static_cast<int>(this->slots[index].height[5])] * 20.0f;

      this->slots[index].vecTPre.x = g_sinTable[static_cast<int>(this->slots[index].height[6])] * 20.0f;
      this->slots[index].vecTPre.z = g_cosTable[static_cast<int>(this->slots[index].height[6])] * 20.0f;

      this->slots[index].vecTNow.x = g_sinTable[static_cast<int>(this->slots[index].height[7])] * 20.0f;
      this->slots[index].vecTNow.z = g_cosTable[static_cast<int>(this->slots[index].height[7])] * 20.0f;

      if (this->slots[index].vecBPre.y < 0.0f) {
        this->slots[index].vecBPre.x += 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[0])];
        this->slots[index].vecBPre.z += 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[2])];
      }

      if (this->slots[index].vecBNow.y < 0.0f) {
        this->slots[index].vecBNow.x -= 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[0])];
        this->slots[index].vecBNow.z -= 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[2])];
      }

      if (this->slots[index].vecTPre.y < 0.0f) {
        this->slots[index].vecTPre.x += 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[0])];
        this->slots[index].vecTPre.z -= 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[2])];
      }

      if (this->slots[index].vecTNow.y < 0.0f) {
        this->slots[index].vecTNow.x -= 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[0])];
        this->slots[index].vecTNow.z += 2.5f * g_sinTable[static_cast<int>(this->slots[index].height[2])];
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC02F0
// FUNCTION: fn_19820
void CEffectPrim::PrimParticleSpread() {
  FaceCamera(this->slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    float speed;

    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      speed = this->slots[index].maxHeight * g_sinTable[static_cast<int>(this->slots[index].height[2])];
      this->slots[index].vecBPre.y -= speed;
      speed = this->slots[index].maxHeight * g_cosTable[static_cast<int>(this->slots[index].height[2])];
      this->slots[index].vecBPre.x += speed * g_sinTable[static_cast<int>(this->slots[index].height[0])];
      this->slots[index].vecBPre.z += speed * g_cosTable[static_cast<int>(this->slots[index].height[0])];

      speed = this->slots[index].maxHeight * g_sinTable[static_cast<int>(this->slots[index].height[6])];
      this->slots[index].vecBNow.y -= speed;
      speed = this->slots[index].maxHeight * g_cosTable[static_cast<int>(this->slots[index].height[6])];
      this->slots[index].vecBNow.x += speed * g_sinTable[static_cast<int>(this->slots[index].height[4])];
      this->slots[index].vecBNow.z += speed * g_cosTable[static_cast<int>(this->slots[index].height[4])];

      speed = this->slots[index].maxHeight * g_sinTable[static_cast<int>(this->slots[index].height[10])];
      this->slots[index].vecTPre.y -= speed;
      speed = this->slots[index].maxHeight * g_cosTable[static_cast<int>(this->slots[index].height[10])];
      this->slots[index].vecTPre.x += speed * g_sinTable[static_cast<int>(this->slots[index].height[8])];
      this->slots[index].vecTPre.z += speed * g_cosTable[static_cast<int>(this->slots[index].height[8])];

      if (this->slots[index].process > 25) {
        this->slots[index].maxHeight *= 0.9f;

        for (int value = 12; value < 15; ++value) {
          this->slots[index].height[value] -= 6.0f;

          if (this->slots[index].height[value] < 0.0f) {
            this->slots[index].height[value] = 0.0f;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BC0540
// FUNCTION: fn_19821
void CEffectPrim::PrimParticleUp() {
  FaceCamera(this->slots);
  FollowMaster(*this);

  int index = 0;
  for (int flash = 36; flash > 8; flash -= 7, ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 0) {
      continue;
    }

    this->slots[index].fullDisplayAngle -= 5;

    if (this->slots[index].fullDisplayAngle < 0) {
      this->slots[index].fullDisplayAngle += 360;
    }

    if (this->slots[index].process == 1) {
      this->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    } else if (this->slots[index].process <= 10) {
      this->slots[index].alphaB += 15;
    } else {
      if (this->slots[index].flag1[1] == 1) {
        if (this->slots[index].process == flash - 1 || this->slots[index].process == flash) {
          this->slots[index].flag1[0] = 1;
        } else {
          this->slots[index].flag1[0] = 0;
        }
      }

      this->slots[index].alphaB -= 3;

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
        this->slots[index].life = 0;
      }
    }

    this->slots[index].vecBNow.y -= this->slots[index].height[2];
    this->slots[index].vecBNow.x += this->slots[index].height[1] * g_cosTable[this->slots[index].rotStart];
    this->slots[index].vecBNow.z += this->slots[index].height[1] * g_sinTable[this->slots[index].rotStart];
  }
}

// OFFSET: 0x00BC07F0
// FUNCTION: fn_19823
bool CEffectPrim::PrimPeongUp() {
  FaceCamera(this->slots);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    if (++this->slots[index].process <= 0) {
      continue;
    }

    const std::int16_t alpha = static_cast<std::int16_t>(this->slots[index].alphaB + (this->slots[index].process >= 30 ? -2 : 5));
    this->slots[index].alphaB = alpha;

    if (alpha < 0) {
      this->slots[index].alphaB = 0;
    }

    DriftSlotAngles(this->slots[index], 2, 3.0f, 2.0f);

    float height = this->slots[index].vecBPre.y;

    if (height < 0.0f) {
      this->slots[index].vecBPre.x += g_sinTable[static_cast<int>(this->slots[index].height[0])] * 0.03f;
      this->slots[index].vecBPre.z += g_sinTable[static_cast<int>(this->slots[index].height[2])] * 0.03f;
    }

    this->slots[index].vecBPre.y = height - this->slots[index].maxHeight;
  }

  return true;
}

// OFFSET: 0x00BC0AE0
// FUNCTION: fn_19825
void CEffectPrim::PrimPokJuk() {
  FaceCamera(this->slots);
  FollowMaster(*this);

  int trailPeriod = 3;
  int beatPeriod = 20;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process > 0) {
        if (this->slots[index].process % trailPeriod == 0) {
          this->slots[index].vecTPre = this->slots[index].vecTNow;
          this->slots[index].vecTNow = this->slots[index].vecBPre;
          this->slots[index].vecBPre = this->slots[index].vecBNow;
        }

        if (this->slots[index].process <= 160 + 20 + this->slots[index].flag1[2] && this->slots[index].process >= 160 + this->slots[index].flag1[2]) {
          char per;

          per = static_cast<char>(this->slots[index].process % beatPeriod);

          if (per == 15 || per == 19) {
            this->slots[index].flag1[3] = 1;
          } else if (per == 17) {
            this->slots[index].flag1[3] = 2;
          } else {
            this->slots[index].flag1[3] = 0;
          }
        } else {
          this->slots[index].flag1[3] = 0;
        }

        this->slots[index].rotStart += 5;

        if (this->slots[index].rotStart >= 360) {
          this->slots[index].rotStart -= 360;
        }

        if (this->slots[index].flag1[1] == 0) {
          this->slots[index].vecBNow.y -= 0.25f;

          if (this->slots[index].process > 154) {
            this->slots[index].flag1[1] = 1;
            this->slots[index].alphaB = 250;
          }
        } else if (this->slots[index].flag1[1] == 1) {
          float rx;
          float cs1;
          float sn1;

          sn1 = g_sinTable[this->slots[index].fullDisplayAngle];
          cs1 = g_cosTable[this->slots[index].fullDisplayAngle];

          this->slots[index].vecBNow.y += sn1 * this->slots[index].distance;

          rx = cs1 * this->slots[index].distance;

          cs1 = g_cosTable[this->slots[index].riseAngle];
          sn1 = g_sinTable[this->slots[index].riseAngle];

          this->slots[index].vecBNow.y += 0.02f;

          this->slots[index].vecBNow.x += cs1 * rx;
          this->slots[index].vecBNow.z += sn1 * rx;

          this->slots[index].distance *= 0.98f;
          this->slots[index].alphaB -= 1;

          if (ClampedRandom(2) == 0) {
            this->slots[index].alphaB -= 1;
          }

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        if (this->slots[index].process > 2000) {
          this->slots[index].process = 0;
          this->slots[index].flag1[1] = 0;
          this->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
          this->slots[index].vecBNow = this->placement.position;
          this->slots[index].vecBNow.x -= 15.0f;
          this->slots[index].distance = 0.4f + static_cast<float>(ClampedRandom(100)) * 0.004f;
        }
      }
    }
  }
}

// OFFSET: 0x00BC1F80
// FUNCTION: fn_19832
void CEffectPrim::PrimSTIN4() {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  EffectPrimitiveSlot* slots = this->slots;

  for (int index = 0; index < 1; ++index) {
    EffectPrimitiveSlot& slot = slots[index];

    if (slot.life != 1 || ++slot.process <= 0) {
      continue;
    }

    const CRenderObject* target;

    if (this->deltaPos.y == static_cast<float>(g_session.m_aid)) {
      target = static_cast<const CRenderObject*>(gameMode->scene->player);
    } else {
      target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->deltaPos.y));
    }

    if (target == nullptr) {
      slot.flag1[1] = 10;

      if (slot.process == 1) {
        return;
      }
    }

    slot.riseAngle += 30;

    if (slot.riseAngle >= 360) {
      slot.riseAngle -= 360;
    }

    if (slot.process == 1) {
      this->Get_Angle(target->placement.position.x - this->placement.position.x, target->placement.position.z - this->placement.position.z, &slot.rotStart);
      if (slot.flag1[2] == 0) {
        slot.rotStart += ClampedRandom(21) + 25;

        if (slot.rotStart >= 360) {
          slot.rotStart -= 360;
        }
      } else {
        slot.rotStart -= ClampedRandom(21) + 25;

        if (slot.rotStart < 0) {
          slot.rotStart += 360;
        }
      }
    } else if (slot.process <= 20) {
      slot.alphaB += 8;

      if (slot.alphaB > 120) {
        slot.alphaB = 120;
      }
    } else {
      slot.flag1[1] = 10;
    }

    if (slot.process > 5) {
      if (slot.flag1[1] == 0) {
        std::int16_t heading;
        this->Get_Angle(target->placement.position.x - slot.vecBNow.x, target->placement.position.z - slot.vecBNow.z, &heading);

        if (slot.rotStart >= heading - 3 && slot.rotStart <= heading + 3) {
          slot.flag1[1] = 10;
        } else if (slot.flag1[2] == 0) {
          slot.rotStart -= 5;

          if (slot.rotStart < 0) {
            slot.rotStart += 360;
          }
        } else {
          slot.rotStart += 5;

          if (slot.rotStart >= 360) {
            slot.rotStart -= 360;
          }
        }
      } else if (slot.flag1[1] == 10) {
        for (int fade = 0; fade < 4; ++fade) {
          slots[fade].alphaB -= 5;

          if (slots[fade].alphaB < 0) {
            slots[fade].alphaB = 0;
            slots[fade].life = 0;
          }
        }

        if (slot.flag1[2] == 0) {
          --slot.rotStart;

          if (slot.rotStart < 0) {
            slot.rotStart += 360;
          }
        } else {
          ++slot.rotStart;

          if (slot.rotStart >= 360) {
            slot.rotStart -= 360;
          }
        }
      }
    }

    slot.vecBNow.x += slot.height[1] * g_cosTable[slot.rotStart];
    slot.vecBNow.z += slot.height[1] * g_sinTable[slot.rotStart];

    if (slot.process % 3 == 0) {
      for (int trail = 2; trail > -1; --trail) {
        slots[trail + 1].vecBNow = slots[trail].vecBNow;
        slots[trail + 1].alphaB = static_cast<std::int16_t>(slots[trail].alphaB * 0.8f);
        slots[trail + 1].riseAngle = slots[trail].riseAngle;
      }
    }
  }
}

// OFFSET: 0x00BC2690
// FUNCTION: fn_19833
void CEffectPrim::PrimSaintWing() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;
    ++this->slots[index].riseAngle;

    if (this->slots[index].riseAngle >= 360) {
      this->slots[index].riseAngle -= 360;
    }

    this->slots[index].height[0] = -9.0f - static_cast<float>(this->slots[1].alphaT - 115) * 0.17f;
    this->slots[index].fullDisplayAngle = static_cast<std::int16_t>(static_cast<int>(g_sinTable[this->slots[index].riseAngle] * 20.0f + 20.0f));

    if (index == 0 || index == 2) {
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      this->slots[index].rotStart = static_cast<std::int16_t>(static_cast<int>(player->render.angle + 135.0f));
    } else if (index == 1 || index == 3) {
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      this->slots[index].rotStart = static_cast<std::int16_t>(static_cast<int>(player->render.angle + 45.0f));
    }
  }
}

// OFFSET: 0x00BC3720
// FUNCTION: fn_19837
bool CEffectPrim::PrimSoulParticle() {
  FaceCamera(this->slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      for (int value = 0; value < 12; value += 2) {
        if (this->slots[index].height[value + 1] > this->slots[index].height[value]) {
          this->slots[index].height[value] += 3.0f;

          if (this->slots[index].height[value] > 359.0f) {
            this->slots[index].height[value] = 359.0f;
          }

          if (this->slots[index].height[value] > this->slots[index].height[value + 1]) {
            this->slots[index].height[value + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->slots[index].height[value])));
          }
        } else {
          this->slots[index].height[value] -= 2.0f;

          if (this->slots[index].height[value] < 0.0f) {
            this->slots[index].height[value] = 0.0f;
          }

          if (this->slots[index].height[value] <= this->slots[index].height[value + 1]) {
            this->slots[index].height[value + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->slots[index].height[value])));
          }
        }
      }

      for (int value = 12; value < 15; ++value) {
        if (this->slots[index].process < 10) {
          this->slots[index].height[value] += 20.0f;
        } else if (this->slots[index].process > 30) {
          this->slots[index].height[value] -= 3.0f;

          if (this->slots[index].height[value] < 0.0f) {
            this->slots[index].height[value] = 0.0f;
          }
        }
      }

      if (this->slots[index].vecBPre.y < 0.0f) {
        this->slots[index].vecBPre.x += this->slots[index].maxHeight * g_sinTable[static_cast<int>(this->slots[index].height[0])];
        this->slots[index].vecBPre.z += this->slots[index].maxHeight * g_sinTable[static_cast<int>(this->slots[index].height[2])];
      }

      this->slots[index].vecBPre.y -= this->slots[index].maxHeight;

      if (this->slots[index].vecBNow.y < 0.0f) {
        this->slots[index].vecBNow.x -= this->slots[index].maxHeight * g_sinTable[static_cast<int>(this->slots[index].height[4])];
        this->slots[index].vecBNow.z -= this->slots[index].maxHeight * g_sinTable[static_cast<int>(this->slots[index].height[6])];
      }

      {
        const float y = this->slots[index].vecBNow.y;
        this->slots[index].vecBNow.y = y + this->slots[index].maxHeight;
      }

      if (this->slots[index].vecTPre.y < 0.0f) {
        this->slots[index].vecTPre.x += this->slots[index].maxHeight * 1.2f * g_sinTable[static_cast<int>(this->slots[index].height[8])];
        this->slots[index].vecTPre.z -= this->slots[index].maxHeight * 1.2f * g_sinTable[static_cast<int>(this->slots[index].height[10])];
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC3A60
// FUNCTION: fn_19838
void CEffectPrim::PrimSphereWind2() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    const int process = this->slots[index].process + 1;
    this->slots[index].process = process;

    if (process <= 0) {
      continue;
    }

    if (process <= 25) {
      this->slots[index].alphaB += 2;
    } else if (process > 70) {
      this->slots[index].alphaB -= 2;
    }

    if (this->slots[index].alphaB < 0) {
      this->slots[index].alphaB = 0;
    }

    this->slots[index].distance *= 1.01f;
    ++this->slots[index].riseAngle;

    if (ClampedRandom(2) == 0) {
      ++this->slots[index].riseAngle;
    }

    if (this->slots[index].riseAngle >= 360) {
      this->slots[index].riseAngle -= 360;
    }

    this->slots[index].rotStart += this->slots[index].height[1];

    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }
  }
}

// OFFSET: 0x00BC4BF0
// FUNCTION: fn_19845
bool CEffectPrim::PrimTwilight() {
  FaceCamera(this->slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process < 50) {
        this->slots[index].alphaB += 5;
      }

      if (this->slots[index].process > this->slots[index].rotStart) {
        this->slots[index].alphaB -= 5;
      }

      for (int i = 0; i < 4; i += 2) {
        if (this->slots[index].height[i + 1] > this->slots[index].height[i]) {
          this->slots[index].height[i] += 1.0f;

          if (this->slots[index].height[i] > 359.0f) {
            this->slots[index].height[i] = 359.0f;
          }

          if (this->slots[index].height[i] > this->slots[index].height[i + 1]) {
            this->slots[index].height[i + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->slots[index].height[i])));
          }
        } else {
          this->slots[index].height[i] -= 1.0f;

          if (this->slots[index].height[i] < 0.0f) {
            this->slots[index].height[i] = 0.0f;
          }

          if (this->slots[index].height[i] <= this->slots[index].height[i + 1]) {
            this->slots[index].height[i + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->slots[index].height[i])));
          }
        }
      }

      this->slots[index].vecBNow.x += 0.1f * g_sinTable[static_cast<int>(this->slots[index].height[0])];
      this->slots[index].vecBNow.z += 0.1f * g_sinTable[static_cast<int>(this->slots[index].height[2])];

      this->slots[index].height[8] += 1.0f;

      if (this->slots[index].height[8] >= 360.0f) {
        this->slots[index].height[8] -= 360.0f;
      }

      ++this->slots[index].fullDisplayAngle;

      if (this->slots[index].fullDisplayAngle >= 360) {
        this->slots[index].fullDisplayAngle -= 360;
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC5440
// FUNCTION: fn_19847
__declspec(noinline) bool CEffectPrim::PrimWind() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process > 0) {
        this->slots[index].rotStart += 5;

        if (this->slots[index].rotStart >= 360) {
          this->slots[index].rotStart -= 360;
        }

        if (this->slots[index].alphaT == 2) {
          this->slots[index].fullDisplayAngle += 3;

          if (this->slots[index].fullDisplayAngle > 180) {
            this->slots[index].fullDisplayAngle = 180;
          }
        } else {
          this->slots[index].fullDisplayAngle += 3;

          if (this->slots[index].fullDisplayAngle > 120) {
            this->slots[index].fullDisplayAngle = 120;
          }
        }

        if (this->slots[index].alphaT == 1) {
          if (this->slots[index].process > 20) {
            this->slots[index].alphaB -= 2;

            if (this->slots[index].alphaB < 0) {
              this->slots[index].alphaB = 0;
            }
          }

          if (this->slots[index].process > 20) {
            this->slots[index].distance += 0.1f;
          }
        } else if (this->slots[index].alphaT == 2) {
          if (this->slots[index].process > 50) {
            this->slots[index].alphaB -= 1;

            if (this->slots[index].alphaB < 0) {
              this->slots[index].alphaB = 0;
            }
          }

          if (this->slots[index].process > 12) {
            this->slots[index].distance += 0.1f;
          }
        }

        if (this->slots[index].process > 1400) {
          if (this->slots[index].alphaT != 3) {
            this->slots[index].alphaB -= 3;
          }

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        if (this->slots[index].alphaT == 2) {
          if (this->slots[index].process < 12) {
            this->slots[index].alphaB += 1;
          }
        } else {
          if (this->slots[index].process < 12) {
            this->slots[index].alphaB += 10;

            if (this->slots[index].alphaB > 250) {
              this->slots[index].alphaB = 250;
            }
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC5580
// FUNCTION: fn_19848
bool CEffectPrim::PrimDriftingSquares() {
  FaceCamera(this->slots);

  this->placement.position = this->master->placement.position;

  for (int ec = 0; ec < 4; ++ec) {
    float speed = 0.05f;
    ++this->slots[ec].process;
    if (this->slots[ec].life != 1) {
      continue;
    }

    if (this->slots[ec].flag1[11] < 120) {
      ++this->slots[ec].flag1[11];
    }
    if (this->slots[ec].flag1[0] == DRIFTING_SQUARE_SINGLE_VERTICAL) {
      speed = 0.03f;
    } else {
      if (this->slots[ec].flag1[12] < 120) {
        ++this->slots[ec].flag1[12];
      }
      if (this->slots[ec].flag1[13] < 120) {
        ++this->slots[ec].flag1[13];
      }
      if (this->slots[ec].flag1[14] < 120) {
        ++this->slots[ec].flag1[14];
      }
    }

    DriftSlotAngles(this->slots[ec], 8, 3.0f, 2.0f);

    const char mode = this->slots[ec].flag1[0];
    if (mode == DRIFTING_SQUARE_SINGLE_VERTICAL) {
      this->slots[ec].vecBPre.y += g_sinTable[static_cast<int>(this->slots[ec].height[0])] * speed;
    } else {
      this->slots[ec].vecBPre.x += g_sinTable[static_cast<int>(this->slots[ec].height[0])] * speed;
      this->slots[ec].vecBPre.z += speed * g_sinTable[static_cast<int>(this->slots[ec].height[2])];
    }

    short reach = static_cast<short>(this->slots[ec].vecBPre.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->slots[ec].vecBPre.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if ((mode == DRIFTING_SQUARE_SINGLE_VERTICAL && this->slots[ec].process > 3000) || reach >= 30) {
      this->slots[ec].flag1[11] -= 2;
      if (this->slots[ec].flag1[11] <= 1) {
        if (mode == DRIFTING_SQUARE_SINGLE_VERTICAL) {
          this->slots[ec].process = 0;
          this->slots[ec].vecBPre.y = 0.0f;
          this->slots[ec].vecBPre.x = 0.0f;
          this->slots[ec].vecBPre.z = 0.0f;
        } else {
          this->slots[ec].vecBPre.x = static_cast<float>(std::rand() % 31 - 15);
          this->slots[ec].vecBPre.z = static_cast<float>(std::rand() % 31 - 15);
        }
      }
    } else {
      const int roll = mode == DRIFTING_SQUARE_SINGLE_VERTICAL ? std::rand() % 20 : std::rand() % 125;
      if (roll == 0 && this->slots[ec].flag1[11] > 100 && this->slots[ec].flag1[7] == 0) {
        this->slots[ec].flag1[7] = 1;
      }
      if (this->slots[ec].flag1[7] >= 1) {
        ++this->slots[ec].flag1[7];
        if (this->slots[ec].flag1[7] <= 90) {
          this->slots[ec].flag1[11] -= 6;
          if (this->slots[ec].flag1[11] < 0) {
            this->slots[ec].flag1[11] = 0;
          }
        } else if (this->slots[ec].flag1[7] < 120) {
          this->slots[ec].flag1[11] += 4;
          if (this->slots[ec].flag1[11] > 120) {
            this->slots[ec].flag1[11] = 120;
          }
        } else {
          this->slots[ec].flag1[7] = 0;
        }
      }
    }

    if (this->slots[ec].flag1[0] == DRIFTING_SQUARE_SINGLE_VERTICAL) {
      return true;
    }

    this->slots[ec].vecBNow.x -= speed * g_sinTable[static_cast<int>(this->slots[ec].height[4])];
    this->slots[ec].vecBNow.z -= speed * g_sinTable[static_cast<int>(this->slots[ec].height[6])];
    reach = static_cast<short>(this->slots[ec].vecBNow.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->slots[ec].vecBNow.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if (reach >= 30) {
      this->slots[ec].flag1[12] -= 2;
      if (this->slots[ec].flag1[12] <= 1) {
        this->slots[ec].vecBNow.x = static_cast<float>(std::rand() % 31 - 15);
        this->slots[ec].vecBNow.z = static_cast<float>(std::rand() % 31 - 15);
      }
    } else {
      if (std::rand() % 125 == 0 && this->slots[ec].flag1[12] > 100 && this->slots[ec].flag1[8] == 0) {
        this->slots[ec].flag1[8] = 1;
      }
      if (this->slots[ec].flag1[8] >= 1) {
        ++this->slots[ec].flag1[8];
        if (this->slots[ec].flag1[8] <= 90) {
          this->slots[ec].flag1[12] -= 6;
          if (this->slots[ec].flag1[12] < 0) {
            this->slots[ec].flag1[12] = 0;
          }
        } else if (this->slots[ec].flag1[8] < 120) {
          this->slots[ec].flag1[12] += 4;
          if (this->slots[ec].flag1[12] > 120) {
            this->slots[ec].flag1[12] = 120;
          }
        } else {
          this->slots[ec].flag1[8] = 0;
        }
      }
    }

    this->slots[ec].vecTPre.x += speed * g_sinTable[static_cast<int>(this->slots[ec].height[8])];
    this->slots[ec].vecTPre.z -= speed * g_sinTable[static_cast<int>(this->slots[ec].height[10])];
    reach = static_cast<short>(this->slots[ec].vecTPre.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->slots[ec].vecTPre.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if (reach > 30) {
      this->slots[ec].flag1[13] -= 2;
      if (this->slots[ec].flag1[13] <= 1) {
        this->slots[ec].vecTPre.x = static_cast<float>(std::rand() % 31 - 15);
        this->slots[ec].vecTPre.z = static_cast<float>(std::rand() % 31 - 15);
      }
    } else {
      if (std::rand() % 125 == 0 && this->slots[ec].flag1[13] > 100 && this->slots[ec].flag1[9] == 0) {
        this->slots[ec].flag1[9] = 1;
      }
      if (this->slots[ec].flag1[9] >= 1) {
        ++this->slots[ec].flag1[9];
        if (this->slots[ec].flag1[9] <= 90) {
          this->slots[ec].flag1[13] -= 6;
          if (this->slots[ec].flag1[13] < 0) {
            this->slots[ec].flag1[13] = 0;
          }
        } else if (this->slots[ec].flag1[9] < 120) {
          this->slots[ec].flag1[13] += 4;
          if (this->slots[ec].flag1[13] > 120) {
            this->slots[ec].flag1[13] = 120;
          }
        } else {
          this->slots[ec].flag1[9] = 0;
        }
      }
    }

    this->slots[ec].vecTNow.x -= speed * g_sinTable[static_cast<int>(this->slots[ec].height[12])];
    this->slots[ec].vecTNow.z += speed * g_sinTable[static_cast<int>(this->slots[ec].height[14])];
    reach = static_cast<short>(this->slots[ec].vecTNow.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->slots[ec].vecTNow.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if (reach > 30) {
      this->slots[ec].flag1[14] -= 2;
      if (this->slots[ec].flag1[14] <= 1) {
        this->slots[ec].vecTNow.x = static_cast<float>(std::rand() % 31 - 15);
        this->slots[ec].vecTNow.z = static_cast<float>(std::rand() % 31 - 15);
      }
    } else {
      if (std::rand() % 125 == 0 && this->slots[ec].flag1[14] > 100 && this->slots[ec].flag1[10] == 0) {
        this->slots[ec].flag1[10] = 1;
      }
      if (this->slots[ec].flag1[10] >= 1) {
        ++this->slots[ec].flag1[10];
        if (this->slots[ec].flag1[10] <= 90) {
          this->slots[ec].flag1[14] -= 6;
          if (this->slots[ec].flag1[14] < 0) {
            this->slots[ec].flag1[14] = 0;
          }
        } else if (this->slots[ec].flag1[10] < 120) {
          this->slots[ec].flag1[14] += 4;
          if (this->slots[ec].flag1[14] > 120) {
            this->slots[ec].flag1[14] = 120;
          }
        } else {
          this->slots[ec].flag1[10] = 0;
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BBAA10
// FUNCTION: fn_19789
void CEffectPrim::PrimFadeInFollow() {
  FaceCamera(this->slots);
  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;
      if (this->slots[index].alphaB < 255) {
        ++this->slots[index].alphaB;
      }
    }
  }
}

// OFFSET: 0x00BBD390
// FUNCTION: fn_19804
void CEffectPrim::PrimAnimatedFlash() {
  const CView* view = g_modeMgr.GetGameMode()->camera;
  this->slots[0].alphaT = static_cast<std::int16_t>(view->camera.yaw);
  this->slots[0].alphaT = 360 - this->slots[0].alphaT;

  this->slots[1].alphaT = static_cast<std::int16_t>(view->camera.pitch);
  this->slots[1].alphaT = 360 - this->slots[1].alphaT + 90;

  if (this->slots[1].alphaT >= 360) {
    this->slots[1].alphaT -= 360;
  }

  for (int index = 0; index < 1; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process % 4 == 0) {
        this->slots[index].flag1[0]++;

        if (this->slots[index].flag1[0] >= this->totalTexture) {
          this->slots[index].flag1[0] = 0;
        }
      }

      if (this->slots[index].process < 30) {
        this->slots[index].alphaB += 10;
      } else if (this->slots[index].process > 80) {
        this->slots[index].alphaB -= 3;
      }

      if (this->slots[index].alphaB >= 255) {
        this->slots[index].alphaB = 255;
      } else if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BBBE40
// FUNCTION: fn_19798
void CEffectPrim::PrimBobbing() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life > 0) {
      this->slots[index].process++;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].flag1[0] == 11) {
        if (this->slots[index].process <= 40) {
          this->slots[index].alphaB += 1;
        } else if (this->slots[index].process > 140) {
          this->slots[index].alphaB -= 1;
        }

        if (this->slots[index].alphaB <= 0) {
          this->slots[index].alphaB = 0;
        }
      }

      int phase = this->slots[index].process;
      phase %= 360;
      this->slots[index].maxHeight = this->slots[index].height[0];
      this->slots[index].maxHeight += g_sinTable[phase] * 0.1f;
    }
  }
}

// OFFSET: 0x00BBE960
// FUNCTION: fn_19812
void CEffectPrim::PrimGrowFollow() {
  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life > 0) {
      ++this->slots[index].process;

      if (this->slots[index].process <= 0) {
        continue;
      }

      if (this->slots[index].process <= 10) {
        if (this->size == static_cast<float>(SIZED_SQUARE_FOREGROUND_BLUE)) {
          this->slots[index].alphaB += 6;
        } else {
          this->slots[index].alphaB += 2;
        }
      }

      this->slots[index].distance *= 1.07f;

      if (this->slots[index].process > 10 && --this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BC3BD0
// FUNCTION: fn_19839
void CEffectPrim::PrimSpinFade() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1 || ++this->slots[index].process <= 0) {
      continue;
    }

    const int turn = std::rand() % 3;
    this->slots[index].rotStart += (turn >= 0 ? turn : 0) + 3;
    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }

    if (this->slots[index].flag1[5] == 1) {
      if (this->slots[index].process > 120) {
        --this->slots[index].alphaB;
      }
    } else if (this->slots[index].flag1[5] != 10 && this->slots[index].process > 60) {
      --this->slots[index].alphaB;
    }

    if (this->slots[index].process <= 40) {
      ++this->slots[index].alphaB;
    }

    if (this->slots[index].alphaB < 0) {
      this->slots[index].alphaB = 0;
    }
  }
}

// OFFSET: 0x00BC4380
// FUNCTION: fn_19842
void CEffectPrim::PrimExpandPulse() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process > 0) {
      this->slots[index].distance = this->slots[index].height[0] + this->slots[index].distance;
    }

    if (this->slots[index].process >= 11 && this->slots[index].process <= 20) {
      if (this->slots[index].flag1[1] == 16) {
        this->slots[index].alphaB += 15;
      } else if (this->slots[index].flag1[1] == 24) {
        if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
          this->slots[index].alphaB += 8;
        } else {
          this->slots[index].alphaB += 15;
        }
      } else {
        this->slots[index].alphaB += 15;
      }
    } else {
      this->slots[index].alphaB -= 5;
      if (this->slots[index].alphaB <= 0) {
        this->slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BC17D0
// FUNCTION: fn_19829
void CEffectPrim::PrimPulseRing() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process > 0) {
        if (this->slots[index].height[3] == 0.0f) {
          this->slots[index].fullDisplayAngle += 1;
        } else {
          this->slots[index].fullDisplayAngle += 1;
        }

        if (this->slots[index].fullDisplayAngle >= 360) {
          this->slots[index].fullDisplayAngle -= 360;
        }

        const int angle = this->slots[index].fullDisplayAngle;

        if (this->slots[index].process > this->slots[index].alphaT) {
          this->slots[index].alphaB -= 2;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        if (this->slots[index].height[3] == 0.0f) {
          this->slots[index].height[2] = this->slots[index].maxHeight * g_sinTable[angle] * 0.35f;
          this->slots[index].height[2] += this->slots[index].maxHeight * 0.65f;
        } else {
          this->slots[index].height[2] = this->slots[index].maxHeight * g_sinTable[angle] * 0.35f;
          this->slots[index].height[2] += this->slots[index].maxHeight * 0.65f;
        }

        if (this->slots[index].process < 90) {
          this->slots[index].height[2] *= g_sinTable[this->slots[index].process];
        }

        if (static_cast<float>(PULSE_RING_OSCILLATING_BLUE_CHANNEL) == this->slots[index].height[3]) {
          if (0.0f == this->slots[index].height[6]) {
            this->slots[index].height[5] += 1.0f;

            if (this->slots[index].height[5] > 200.0f) {
              this->slots[index].height[6] = 1.0f;
              this->slots[index].height[5] = 200.0f;
            }
          } else if (1.0f == this->slots[index].height[6]) {
            this->slots[index].height[5] -= 1.0f;

            if (this->slots[index].height[5] < 0.0f) {
              this->slots[index].height[6] = 0.0f;
              this->slots[index].height[5] = 0.0f;
            }
          }
        }
      }
    }
  }
}

// INLINED
static float Advanced(float step, float distance) {
  return distance + step;
}

// OFFSET: 0x00BBDC30
// FUNCTION: fn_19809
void CEffectPrim::PrimWaveSpin() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    const int process = slot.process + 1;
    slot.process = process;
    if (this->accel != 99.0f) {
      slot.rotStart += 5;
    } else {
      slot.rotStart += 3;
    }

    if (slot.rotStart >= 360) {
      slot.rotStart -= 360;
    }

    slot.distance = Advanced(this->accel != 99.0f ? 0.3f : 0.1f, slot.distance);
    slot.riseAngle -= 1;
    if (this->accel != 99.0f) {
      if (slot.riseAngle < 40) {
        slot.riseAngle = 40;
      }
    } else if (slot.riseAngle < 30) {
      slot.riseAngle = 30;
    }

    if (process > 10) {
      if (slot.alphaT == 2) {
        slot.alphaB -= 8;
      } else if (slot.alphaT == 3) {
        slot.alphaB -= 5;
      } else if (slot.alphaT == 4) {
        slot.alphaB -= 5;
      } else if (5 == slot.alphaT) {
        slot.alphaB -= 4;
      } else {
        slot.alphaB -= 2;
      }

      if (slot.alphaB <= 0) {
        slot.alphaB = 0;
      }
    } else {
      if (slot.alphaT == 1) {
        slot.alphaB += 10;
      } else {
        slot.alphaB += 20;
      }
    }

    const int phase = index * 90;
    for (int point = 0; point < 21; ++point) {
      const int wave = (phase + slot.process) % 360;
      slot.height[point] = g_sinTable[9 * point] * slot.maxHeight;
      slot.height[point] = g_sinTable[9 * point] * slot.maxHeight * 0.15f * g_sinTable[wave] + slot.height[point];
    }
  }
}

// OFFSET: 0x00BBC080
// FUNCTION: fn_19799
bool CEffectPrim::PrimFieldFireflies() {
  FaceCamera(this->slots);
  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    if (this->slots[index].height[7] < static_cast<float>(FIELD_FIREFLY_MAP_CLOUD)) {
      ++this->slots[index].process;
      if (this->slots[index].flag1[2] == FIELD_PANEL_ANIMATED_WHITE && this->slots[index].process % 14 == 0) {
        ++this->slots[index].flag1[0];
        if (this->slots[index].flag1[0] > 5) {
          this->slots[index].flag1[0] = 0;
        }
      }

      if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_ALTITUDE_GATED_CLOUD)) {
        if (this->slots[index].process < 80 && this->placement.position.y < this->slots[index].height[6]) {
          this->slots[index].alphaB += 2;
        }
      } else if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_GROUND_LEVEL_CLOUD)) {
        if (this->slots[index].process < 80) {
          this->slots[index].alphaB += 2;
        }
      } else if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_TERRAIN_FOG)) {
        if (this->slots[index].process < 170) {
          ++this->slots[index].alphaB;
        }
      } else if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_LOW_SLOW_DARK_RED_CLOUD)) {
        if (this->slots[index].process < 80) {
          this->slots[index].alphaB += 2;
        }
      } else if (static_cast<float>(FIELD_FIREFLY_DARK_RED_CLOUD) == this->slots[index].height[7] || static_cast<float>(FIELD_FIREFLY_BLACK_CLOUD) == this->slots[index].height[7] ||
                 static_cast<float>(FIELD_FIREFLY_PALE_RED_CLOUD) == this->slots[index].height[7] || static_cast<float>(FIELD_FIREFLY_INDIGO_CLOUD) == this->slots[index].height[7]) {
        if (this->slots[index].process < 70) {
          ++this->slots[index].alphaB;
        }
      } else if (this->slots[index].process < 80) {
        this->slots[index].alphaB += 3;
      }

      if (this->slots[index].process > this->slots[index].rotStart && --this->slots[index].alphaB <= 0) {
        this->slots[index].process = 0;
        this->slots[index].alphaB = 0;

        vector3d& offset = this->slots[index].vecBNow;
        if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_ALTITUDE_GATED_CLOUD)) {
          if (this->placement.position.y > this->slots[index].height[6]) {
            this->slots[index].process = 300;
          }
          offset.x = static_cast<float>(SafeRandom(300) - 150);
          offset.z = static_cast<float>(SafeRandom(300) - 150);
        } else if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_GROUND_LEVEL_CLOUD)) {
          offset.x = static_cast<float>(SafeRandom(300) - 150);
          offset.z = static_cast<float>(SafeRandom(300) - 150);
        } else if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_LOW_SLOW_DARK_RED_CLOUD)) {
          offset.x = static_cast<float>(SafeRandom(300) - 150);
          offset.z = static_cast<float>(SafeRandom(300) - 150);
        } else if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_TERRAIN_FOG)) {
          offset.x = static_cast<float>(SafeRandom(300) - 150);
          offset.z = static_cast<float>(SafeRandom(300) - 150);
          const C3dAttr* grid = g_modeMgr.GetGameMode()->scene->terrain;
          const auto& position = this->placement.position;
          offset.y = grid->Height(position.x + offset.x, position.z + offset.z) - 20.0f - static_cast<float>(SafeRandom(5));
        } else {
          offset.x = static_cast<float>(SafeRandom(200) + 25);
          offset.z = static_cast<float>(SafeRandom(200) + 25);
          if (g_modeMgr.GetGameMode()->MapName() == "ecl_fild01.rsw") {
            offset.x = static_cast<float>(SafeRandom(400) + 25);
            offset.z = static_cast<float>(SafeRandom(400) + 25);
          }
          if (SafeRandom(2) == 0) {
            offset.x *= -1.0f;
          }
          if (SafeRandom(2) == 0) {
            offset.z *= -1.0f;
          }
        }

        offset.x += this->placement.position.x;
        offset.z += this->placement.position.z;
      }

      const std::size_t slotIndex = index;
      for (std::size_t axis = 0; axis < 4; axis += 2) {
        if (this->slots[slotIndex].height[axis + 1] > this->slots[slotIndex].height[axis]) {
          this->slots[slotIndex].height[axis] += 1.0f;

          if (this->slots[slotIndex].height[axis] > 359.0f) {
            this->slots[slotIndex].height[axis] = 359.0f;
          }

          if (this->slots[slotIndex].height[axis] > this->slots[slotIndex].height[axis + 1]) {
            this->slots[slotIndex].height[axis + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->slots[slotIndex].height[axis])));
          }
        } else {
          this->slots[slotIndex].height[axis] -= 1.0f;

          if (this->slots[slotIndex].height[axis] < 0.0f) {
            this->slots[slotIndex].height[axis] = 0.0f;
          }

          if (this->slots[slotIndex].height[axis] <= this->slots[slotIndex].height[axis + 1]) {
            this->slots[slotIndex].height[axis + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->slots[slotIndex].height[axis])));
          }
        }
      }

      if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_TERRAIN_FOG)) {
        this->slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->slots[index].height[0])] * 0.015f;
        this->slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->slots[index].height[2])] * 0.015f;
      } else if (this->slots[index].height[7] == g_effectIconRadius) {
        if (g_sinTable[static_cast<int>(this->slots[index].height[0])] > 0.0f) {
          this->slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->slots[index].height[0])] * 0.2f;
        } else {
          this->slots[index].vecBNow.x -= g_sinTable[static_cast<int>(this->slots[index].height[0])] * 0.2f;
        }
        this->slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->slots[index].height[2])] * 0.05f;
      } else if (this->slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_LOW_SLOW_DARK_RED_CLOUD)) {
        this->slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->slots[index].height[0])] * 0.035f;
        this->slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->slots[index].height[2])] * 0.035f;
      } else {
        this->slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->slots[index].height[0])] * 0.05f;
        this->slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->slots[index].height[2])] * 0.05f;
      }
    }

    this->slots[index].height[8] += 1.0f;
    if (this->slots[index].height[8] >= 360.0f) {
      this->slots[index].height[8] -= 360.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BBD830
// FUNCTION: fn_19808
bool CEffectPrim::PrimRisingFan2() {
  FaceCamera(this->slots);

  if (this->slots[0].flag1[4] == RIPPLE_FOLLOW_MASTER) {
    const CRagEffect* master = this->master;
    this->placement.position = master->placement.position;
  }

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 0) {
      continue;
    }

    if (this->slots[index].process < 20) {
      RaiseFanHeights(this->slots[index], 13.0f);
    } else {
      for (int step = 1; step < 10; ++step) {
        this->slots[index].height[step] -= 5.0f;

        if (this->slots[index].height[step] < 0.0f) {
          this->slots[index].height[step] = 0.0f;
        }
      }

      if (this->slots[index].process > 100) {
        this->slots[index].height[10] -= 5.0f;

        if (this->slots[index].height[10] > 0.0f) {
          this->slots[index].distance *= 1.01f;
        }

        if (this->slots[index].height[10] < 0.0f) {
          this->slots[index].height[10] = 0.0f;
        }
      }
    }

    this->slots[index].distance *= 1.01f;
  }

  return true;
}

namespace {
  // INLINED
  __forceinline int NonNegativeRandom(int range) {
    const int value = rand() % range;
    return value >= 0 ? value : 0;
  }
}

// OFFSET: 0x00BBEAF0
// FUNCTION: fn_19814
bool CEffectPrim::PrimFloatingBubbles() {
  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    for (int bubble = 0; bubble <= 12; bubble += 4) {
      this->slots[index].height[bubble] += 1.0f;

      if (this->slots[index].height[bubble] < 10.0f) {
        this->slots[index].height[bubble + 1] += 25.0f;
      } else {
        this->slots[index].height[bubble + 1] -= 12.0f;

        if (this->slots[index].height[bubble + 1] < 12.0f) {
          this->slots[index].height[bubble] = 0.0f;
          this->slots[index].height[bubble + 1] = 0.0f;
          this->slots[index].height[bubble + 3] = static_cast<float>(ClampedRandom(360));
          this->slots[index].height[bubble + 2] = static_cast<float>(ClampedRandom(5));

          if (bubble == 0) {
            this->slots[index].vecBPre.y = static_cast<float>(-3 - ClampedRandom(8));
          } else if (bubble == 4) {
            this->slots[index].vecBNow.y = static_cast<float>(-3 - ClampedRandom(8));
          } else if (bubble == 8) {
            this->slots[index].vecTPre.y = static_cast<float>(-3 - ClampedRandom(8));
          } else {
            this->slots[index].vecTNow.y = static_cast<float>(-3 - ClampedRandom(8));
          }
        }
      }
    }

    if (this->master->parent) {
      this->slots[index].height[20] = static_cast<CGameActor*>(this->master->parent)->GetNameOffset();
    }
  }

  return true;
}

// OFFSET: 0x00BBEE90
// FUNCTION: fn_19815
bool CEffectPrim::PrimPulsingColumns() {
  int i;
  int ec;

  const CView* view = g_modeMgr.GetGameMode()->camera;

  if (this->slots[0].flag1[0] == PULSING_COLUMN_CAMERA_ALIGNED_WAVE) {
    this->slots[2].alphaT = static_cast<std::int16_t>(view->camera.yaw);
    this->slots[2].alphaT = 360 - this->slots[2].alphaT;
  }

  this->placement.position = this->master->placement.position;

  for (ec = 0; ec < 4; ec++) {
    if (this->slots[ec].life == 1) {
      this->slots[ec].process += 1;

      if (this->slots[ec].flag1[0] == PULSING_COLUMN_FAST_SPIN) {
        this->slots[ec].rotStart += ec + 8;
      } else if (this->slots[ec].flag1[0] == PULSING_COLUMN_SHORT_PULSE) {
        if (ec < 2) {
          this->slots[ec].rotStart += ec + 4;
        } else {
          this->slots[ec].rotStart += ec + 2;
        }
      } else if (this->slots[ec].flag1[0] == PULSING_COLUMN_SLOWER_SPIN) {
        this->slots[ec].rotStart += ec + 6;
      }

      if (this->slots[ec].rotStart >= 360) {
        this->slots[ec].rotStart -= 360;
      }

      if (this->slots[ec].process >= this->slots[ec].alphaT && this->slots[ec].alphaT >= 0) {
        this->slots[ec].alphaB -= 2;
        if (this->slots[ec].alphaB < 0) {
          this->slots[ec].alphaB = 0;
        }
      } else if (this->slots[ec].process < 16) {
        if (this->slots[ec].flag1[0] == PULSING_COLUMN_SHORT_PULSE) {
          this->slots[ec].alphaB += 3;
        } else if (this->slots[ec].flag1[0] == PULSING_COLUMN_SLOWER_SPIN) {
          this->slots[ec].alphaB += 2;
        } else {
          this->slots[ec].alphaB += 5;
        }

        if (this->slots[ec].alphaB > 180) {
          this->slots[ec].alphaB = 180;
        }
      }

      for (i = 0; i < 21; i++) {
        int sinLimit;
        if (this->slots[ec].flag1[i] == PULSING_COLUMN_WAVE || this->slots[ec].flag1[i] == PULSING_COLUMN_CAMERA_ALIGNED_WAVE) {
          sinLimit = i * 34;
          if (ec == 0) {
            sinLimit += this->slots[ec].process * 4;
          } else if (ec == 1) {
            sinLimit += this->slots[ec].process * 3;
          } else {
            sinLimit += this->slots[ec].process * 2;
          }
          sinLimit %= 360;

          this->slots[ec].height[i] = ((this->slots[ec].maxHeight * 0.75f) + (this->slots[ec].maxHeight * 0.25f * g_sinTable[sinLimit]));

          if (this->slots[ec].process <= 90) {
            this->slots[ec].height[i] *= g_sinTable[this->slots[ec].process];
          }

          if (this->slots[ec].height[i] < 0) {
            this->slots[ec].height[i] = 0;
          }
        } else if (this->slots[ec].flag1[i] == PULSING_COLUMN_FAST_SPIN || this->slots[ec].flag1[i] == PULSING_COLUMN_SLOWER_SPIN) {
          this->slots[ec].height[i] = this->slots[ec].maxHeight;
          if (this->slots[ec].process <= 90) {
            this->slots[ec].height[i] *= g_sinTable[this->slots[ec].process];
          }
        } else if (this->slots[ec].flag1[i] == PULSING_COLUMN_SHORT_PULSE) {
          this->slots[ec].height[i] = this->slots[ec].maxHeight;
          if (this->slots[ec].process <= 45) {
            this->slots[ec].height[i] *= g_sinTable[this->slots[ec].process * 4];
          } else {
            this->slots[ec].height[i] = 0;
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC0DF0
// FUNCTION: fn_19826
bool CEffectPrim::PrimRippleRings() {
  int i;
  int ec;

  this->placement.position = this->master->placement.position;

  for (ec = 0; ec < 3; ec++) {
    if (this->slots[ec].life == 1) {
      this->slots[ec].process += 1;
      if (ec == 0) {
        this->slots[3].process += 1;
      }

      if (this->slots[ec].process > 0) {
        if (this->slots[3].alphaT == 3) {
          this->slots[ec].distance -= 0.25f;

          if (this->slots[ec].distance < 7.0f) {
            if (this->slots[ec].distance < 0) {
              this->slots[ec].distance = 0;
            }

            this->slots[ec].alphaB -= 7;
            if (this->slots[ec].alphaB < 0) {
              this->slots[ec].alphaB = 0;

              if (this->slots[3].process > 1400) {
                this->slots[ec].life = 0;
              } else {
                this->slots[ec].process = 0;
                this->slots[ec].distance = 14.0f;
              }
            }
          }
        } else {
          this->slots[ec].distance += 0.5f;

          if (this->slots[ec].distance > 7.0f) {
            if (this->slots[3].alphaT == 4) {
              this->slots[ec].alphaB -= 5;
            } else if (this->slots[3].alphaT == 5) {
              this->slots[ec].alphaB -= 8;
            } else {
              this->slots[ec].alphaB -= 15;
            }

            if (this->slots[ec].alphaB < 0) {
              this->slots[ec].alphaB = 0;

              if (this->slots[3].process > 120 && (this->slots[3].alphaT == 1 || this->slots[3].alphaT == 4 || this->slots[3].alphaT == 5)) {
                this->slots[ec].life = 0;
              } else if (this->slots[3].process > 1400) {
                this->slots[ec].life = 0;
              } else {
                this->slots[ec].process = 0;
                this->slots[ec].distance = 0;
              }
            }
          }
        }

        if (this->slots[3].alphaT == 3) {
          if (this->slots[ec].process < 20) {
            this->slots[ec].alphaB += 12;

            if (this->slots[ec].alphaB > 240) {
              this->slots[ec].alphaB = 240;
            }
          }
        } else if (this->slots[3].alphaT == 4) {
          if (this->slots[ec].process < 10) {
            this->slots[ec].alphaB += 4;
            if (this->slots[ec].alphaB > 40) {
              this->slots[ec].alphaB = 40;
            }
          }
        } else if (this->slots[3].alphaT == 5) {
          if (this->slots[ec].process < 10) {
            this->slots[ec].alphaB += 24;
            if (this->slots[ec].alphaB > 120) {
              this->slots[ec].alphaB = 120;
            }
          }
        } else {
          if (this->slots[ec].process < 10) {
            this->slots[ec].alphaB += 24;
            if (this->slots[ec].alphaB > 240) {
              this->slots[ec].alphaB = 240;
            }
          }
        }

        for (i = 0; i < 21; i++) {
          this->slots[ec].height[i] = this->slots[ec].maxHeight;
          if (this->slots[ec].process <= 10) {
            this->slots[ec].height[i] *= g_sinTable[this->slots[ec].process * 9];
          }
        }
      }
    }
  }

  return true;
}

namespace {
  // INLINED
  __forceinline void FadeColumnHeight(CEffectPrim& prim, int index) {
    if (prim.slots[index].height[4] >= static_cast<float>(FADING_COLUMN_MOVE_SENSITIVE_BLUE) && prim.slots[index].process > 200 &&
        (prim.placement.position.x != prim.master->placement.position.x || prim.placement.position.z != prim.master->placement.position.z) &&
        prim.slots[index].alphaT > 2000) {
      prim.slots[index].alphaT = static_cast<std::int16_t>(prim.slots[index].process);
    }

    if (prim.slots[index].process > prim.slots[index].alphaT) {
      int angle;

      if (prim.slots[index].height[4] >= static_cast<float>(FADING_COLUMN_MOVE_SENSITIVE_BLUE)) {
        angle = (prim.slots[index].alphaT - prim.slots[index].process + 18) * 5;
      } else if (prim.slots[index].height[4] >= static_cast<float>(FADING_COLUMN_TIMED_BLUE)) {
        angle = prim.slots[index].alphaT - prim.slots[index].process + 90;
      } else if (prim.slots[index].height[4] == static_cast<float>(FADING_COLUMN_TALL_PALE_GREEN)) {
        angle = 2505 - prim.slots[index].process;
      } else {
        angle = 2475 - prim.slots[index].process;
      }

      if (angle > 90) {
        angle = 90;
      }

      if (angle < 0) {
        angle = 0;
      }

      prim.slots[index].height[2] = prim.slots[index].maxHeight * g_sinTable[angle];
    } else if (prim.slots[index].process < 90) {
      prim.slots[index].height[2] = prim.slots[index].maxHeight * g_sinTable[prim.slots[index].process];
    } else {
      prim.slots[index].height[2] = prim.slots[index].maxHeight;
    }
  }
}

// OFFSET: 0x00BC14F0
// FUNCTION: fn_19828
void CEffectPrim::PrimFadingColumns() {
  for (int index = 0; index < 2; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;
    if (this->slots[index].process > 29000) {
      this->slots[index].process = 29000;
    }
    if (this->slots[index].process <= 0) {
      continue;
    }

    FadeColumnHeight(*this, index);
  }

  for (int index = 2; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;
    if (this->slots[index].process > 29000) {
      this->slots[index].process = 29000;
    }
    if (this->slots[index].process <= 0) {
      continue;
    }

    this->slots[index].distance += 0.5f;

    if (this->slots[index].distance > this->slots[index].height[0] * 8.0f) {
      this->slots[index].distance -= this->slots[index].height[0] * 8.0f;
    }

    FadeColumnHeight(*this, index);
  }

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;
}

// OFFSET: 0x00BBCC20
// FUNCTION: fn_19801
void CEffectPrim::PrimAuraGlow() {
  FaceCamera(this->slots);
  FollowMaster(*this);

  for (int ec = 0; ec < 1; ++ec) {
    EffectPrimitiveSlot& slot = this->slots[ec];

    if (slot.life != 1) {
      continue;
    }

    if (++slot.process < 300) {
      const char kind = slot.flag1[4];

      if (kind == AURA_GLOW_WHITE_PULSE || kind == AURA_GLOW_OFFSET_WHITE_PULSE) {
        if (slot.process < 200) {
          slot.alphaB += 10;

          if (slot.alphaB >= 220) {
            slot.alphaB = 220;
          }
        } else {
          slot.alphaB -= 5;

          if (slot.alphaB < 0) {
            slot.alphaB = 0;
          }
        }
      } else if (kind == AURA_GLOW_OVERHEAD_WHITE) {
        slot.alphaB += 10;

        if (slot.alphaB >= 220) {
          slot.alphaB = 220;
        }
      } else if (kind == AURA_GLOW_PALE_BLUE_SLOW_FADE_IN) {
        ++slot.alphaB;
      } else if (kind == AURA_GLOW_SMALL_WHITE) {
        slot.alphaB += 5;

        if (slot.alphaB >= 200) {
          slot.alphaB = 200;
        }
      } else if (kind >= AURA_GLOW_SOFT_GREEN_REVERSE_SPIN && kind <= AURA_GLOW_STATIC_SOFT_GREEN) {
        slot.alphaB = 100;
      } else if (kind >= AURA_GLOW_GRAY_FORWARD_SPIN && kind <= AURA_GLOW_DARK_GRAY_REVERSE_SPIN) {
        slot.alphaB = 150;
      } else if (kind == AURA_GLOW_FAINT_WHITE) {
        slot.alphaB = 50;
      } else if (kind >= AURA_GLOW_GRAY_FORWARD_SPIN) {
        slot.alphaB = 250;
      }
    }

    const char kind = slot.flag1[4];

    if (kind == AURA_GLOW_EXPANDING_PALE_BLUE) {
      if (slot.process > 40) {
        const short alpha = static_cast<short>(slot.alphaB + (slot.process >= 62 ? -8 : 8));
        slot.alphaB = alpha;

        if (alpha > 0) {
          slot.distance += 0.7f;
        }
      }

      if (slot.process > 300 && slot.alphaB > 0) {
        --slot.alphaB;
      }
    } else if (kind == AURA_GLOW_SOFT_GREEN_REVERSE_SPIN || kind == AURA_GLOW_SMALL_SOFT_GREEN_REVERSE_SPIN) {
      if ((slot.process & 1) == 0) {
        --this->slots[ec].fullDisplayAngle;
      }

      if (this->slots[ec].fullDisplayAngle < 0) {
        this->slots[ec].fullDisplayAngle += 360;
      }
    } else if (kind < AURA_GLOW_SMALL_WHITE) {
      if (kind == AURA_GLOW_STATIC_SOFT_GREEN) {
        if (this->slots[ec].fullDisplayAngle < 0) {
          this->slots[ec].fullDisplayAngle += 360;
        }
      } else if (kind == AURA_GLOW_GRAY_FORWARD_SPIN || kind >= AURA_GLOW_LARGE_DARK_GRAY) {
        if ((slot.process & 1) == 0) {
          ++this->slots[ec].fullDisplayAngle;
        }

        if (this->slots[ec].fullDisplayAngle >= 360) {
          this->slots[ec].fullDisplayAngle -= 360;
        }
      } else if (kind == AURA_GLOW_GRAY_REVERSE_SPIN || kind == AURA_GLOW_DARK_GRAY_REVERSE_SPIN) {
        if ((slot.process & 1) == 0) {
          --this->slots[ec].fullDisplayAngle;
        }

        if (this->slots[ec].fullDisplayAngle < 0) {
          this->slots[ec].fullDisplayAngle += 360;
        }
      } else if (slot.process > 300 && slot.alphaB > 0) {
        --slot.alphaB;
      }
    }

    if (slot.alphaB >= 255) {
      slot.alphaB = 255;
    } else if (slot.alphaB < 0) {
      slot.alphaB = 0;
    }

    if (slot.flag1[4] < AURA_GLOW_STATIC_RAISED_GREEN) {
      slot.height[8] += 2.0f;
    }

    if (slot.height[8] >= 360.0f) {
      slot.height[8] -= 360.0f;
    }

    slot.vecBNow.y = this->placement.position.y - slot.height[15];
    slot.vecBNow.x = this->placement.position.x;
    slot.vecBNow.z = this->placement.position.z;
  }
}

// OFFSET: 0x00BC1080
// FUNCTION: fn_19827
void CEffectPrim::PrimBubbleSwirl() {
  FaceCamera(this->slots);

  const CRagEffect* master = this->master;
  RenderPlacement& placement = this->placement;
  placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].process > 0) {
        if (this->slots[ec].process > 3) {
          this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
          this->slots[ec + 3].distance = this->slots[ec + 2].distance;
          this->slots[ec + 3].height[8] = this->slots[ec + 2].height[8];
          this->slots[ec + 3].alphaB = this->slots[ec + 2].alphaB - 25;

          if (this->slots[ec + 3].alphaB < 0) {
            this->slots[ec + 3].alphaB = 0;
          }

          this->slots[ec + 3].vecBNow = this->slots[ec + 2].vecBNow;

          this->slots[ec + 3].fullDisplayAngle = this->slots[ec + 2].fullDisplayAngle;
          this->slots[ec + 3].flag1[0] = this->slots[ec + 2].flag1[0];
        }

        if (this->slots[ec].process > 2) {
          this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
          this->slots[ec + 2].distance = this->slots[ec + 1].distance;
          this->slots[ec + 2].height[8] = this->slots[ec + 1].height[8];
          this->slots[ec + 2].alphaB = this->slots[ec + 1].alphaB - 25;

          if (this->slots[ec + 2].alphaB < 0) {
            this->slots[ec + 2].alphaB = 0;
          }

          this->slots[ec + 2].vecBNow = this->slots[ec + 1].vecBNow;

          this->slots[ec + 2].fullDisplayAngle = this->slots[ec + 1].fullDisplayAngle;
          this->slots[ec + 2].flag1[0] = this->slots[ec + 1].flag1[0];
        }

        if (this->slots[ec].process > 1) {
          this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
          this->slots[ec + 1].distance = this->slots[ec].distance;
          this->slots[ec + 1].height[8] = this->slots[ec].height[8];
          this->slots[ec + 1].alphaB = this->slots[ec].alphaB - 100;

          if (this->slots[ec + 1].alphaB < 0) {
            this->slots[ec + 1].alphaB = 0;
          }

          this->slots[ec + 1].vecBNow = this->slots[ec].vecBNow;

          this->slots[ec + 1].fullDisplayAngle = this->slots[ec].fullDisplayAngle;
          this->slots[ec + 1].flag1[0] = this->slots[ec].flag1[0];
        }

        if (this->slots[ec].process <= 10) {
          this->slots[ec].alphaB += 20;
        }

        if (this->slots[ec].flag1[4] == 4) {
          this->slots[ec].fullDisplayAngle -= 15;

          if (this->slots[ec].fullDisplayAngle < 0) {
            this->slots[ec].fullDisplayAngle += 360;
          }

          this->slots[ec].vecBPre.y += this->slots[ec].height[1];
          this->slots[ec].vecBNow = this->slots[ec].vecBPre + placement.position;

          if (this->slots[ec].vecBPre.y >= -60.0f && this->slots[ec].fullDisplayAngle >= 250 && this->slots[ec].fullDisplayAngle <= 280) {
            this->slots[ec].flag1[4] = 0;
            CGameMode* mode = g_modeMgr.GetGameMode();
            mode->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
          }
        } else if (this->slots[ec].process <= 32) {
          if (this->slots[ec].flag1[4] == 0) {
            this->slots[ec].fullDisplayAngle -= 15;

            if (this->slots[ec].fullDisplayAngle < 0) {
              this->slots[ec].fullDisplayAngle += 360;
            }

            this->slots[ec].vecBPre.y += this->slots[ec].height[1];
          } else if (this->slots[ec].process <= 24) {
            this->slots[ec].fullDisplayAngle -= 15;

            if (this->slots[ec].fullDisplayAngle < 0) {
              this->slots[ec].fullDisplayAngle += 360;
            }

            this->slots[ec].vecBPre.y += this->slots[ec].height[1];
          }

          this->slots[ec].vecBNow = placement.position + this->slots[ec].vecBPre;
        } else {
          if (this->slots[ec].flag1[4] == 0 && this->slots[ec].process == 33) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            mode->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
          }

          this->slots[ec].alphaB -= 5;

          if (this->slots[ec].alphaB < 0) {
            this->slots[ec].alphaB = 0;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BC1B50
// FUNCTION: fn_19831
void CEffectPrim::PrimSTIN3() {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  EffectPrimitiveSlot* slots = this->slots;

  for (int index = 0; index < 1; ++index) {
    EffectPrimitiveSlot& slot = slots[index];

    if (slot.life != 1 || ++slot.process <= 0) {
      continue;
    }

    const CRenderObject* target;

    if (this->deltaPos.y == static_cast<float>(g_session.m_aid)) {
      target = static_cast<const CRenderObject*>(gameMode->scene->player);
    } else {
      target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->deltaPos.y));
    }

    if (target == nullptr && slot.flag1[1] < 10) {
      slot.flag1[1] = 20;

      if (slot.process == 1) {
        return;
      }
    }

    slot.riseAngle += 30;

    if (slot.riseAngle >= 360) {
      slot.riseAngle -= 360;
    }

    if (slot.process == 1) {
      this->Get_Angle(target->placement.position.x - this->placement.position.x, target->placement.position.z - this->placement.position.z, &slot.rotStart);

      if (slot.flag1[2] == 0) {
        slot.rotStart += 90;

        if (slot.rotStart >= 360) {
          slot.rotStart -= 360;
        }
      } else {
        slot.rotStart -= 90;

        if (slot.rotStart < 0) {
          slot.rotStart += 360;
        }
      }
    } else if (slot.process <= 20) {
      slot.alphaB += 15;

      if (slot.alphaB > 250) {
        slot.alphaB = 250;
      }
    } else if (slot.process > 140 || (slot.process > 90 && slot.flag1[4] == 1)) {
      slot.flag1[1] = 10;
    }

    if (slot.process > 5) {
      if (slot.flag1[1] == 0) {
        std::int16_t heading;
        this->Get_Angle(target->placement.position.x - slot.vecBNow.x, target->placement.position.z - slot.vecBNow.z, &heading);

        if (slot.rotStart < heading - 3 || slot.rotStart > heading + 3) {
          if (slot.flag1[2] == 0) {
            slot.rotStart -= 5;

            if (slot.rotStart < 0) {
              slot.rotStart += 360;
            }
          } else {
            slot.rotStart += 5;

            if (slot.rotStart >= 360) {
              slot.rotStart -= 360;
            }
          }
        }
      } else if (slot.flag1[1] == 10) {
        for (int fade = 0; fade < 4; ++fade) {
          slots[fade].alphaB -= 5;

          if (slots[fade].alphaB < 0) {
            slots[fade].alphaB = 0;
            slots[fade].life = 0;
          }
        }

        if (slot.flag1[2] == 0) {
          --slot.rotStart;

          if (slot.rotStart < 0) {
            slot.rotStart += 360;
          }
        } else {
          ++slot.rotStart;

          if (slot.rotStart >= 360) {
            slot.rotStart -= 360;
          }
        }
      } else if (slot.flag1[1] == 20) {
        std::int16_t heading;
        this->Get_Angle(this->placement.position.x - slot.vecBNow.x, this->placement.position.z - slot.vecBNow.z, &heading);

        if (slot.rotStart < heading - 3 || slot.rotStart > heading + 3) {
          if (slot.flag1[2] == 0) {
            slot.rotStart -= 5;

            if (slot.rotStart < 0) {
              slot.rotStart += 360;
            }
          } else {
            slot.rotStart += 5;

            if (slot.rotStart >= 360) {
              slot.rotStart -= 360;
            }
          }
        }

        if (slot.process > 50) {
          slot.flag1[1] = 10;
        }
      }
    }

    slot.vecBNow.x += slot.height[1] * g_cosTable[slot.rotStart];
    slot.vecBNow.z += slot.height[1] * g_sinTable[slot.rotStart];

    if (slot.process % 3 == 0) {
      for (int trail = 2; trail > -1; --trail) {
        slots[trail + 1].vecBNow = slots[trail].vecBNow;
        slots[trail + 1].alphaB = static_cast<std::int16_t>(slots[trail].alphaB * 0.8f);
        slots[trail + 1].riseAngle = slots[trail].riseAngle;
      }
    }
  }
}

// OFFSET: 0x00BBB410
// FUNCTION: fn_19794
bool CEffectPrim::PrimDriftingOrbs() {
  FaceCamera(this->slots);

  FollowMaster(*this);

  int ec = 0;
  if (this->slots[ec].life == 1) {
    ++this->slots[ec].process;

    if (this->slots[ec].process <= 200) {
      ++this->slots[ec].alphaB;
    }

    DriftSlotAngles(this->slots[ec], 3);

    if (this->slots[ec].flag1[0] != DRIFTING_ORB_STYLE_DEFAULT && this->slots[ec].flag1[0] < DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW) {
      if (this->slots[ec].flag1[0] >= DRIFTING_ORB_STYLE_FIRE) {
        switch (this->isChangeProcessed) {
        case DRIFTING_ORB_IDLE:
          if (this->slots[ec].process % (this->slots[ec].flag1[0] - 9) == 0) {
            this->slots[ec].height[6] += 1.0f;

            if (this->slots[ec].height[6] >= 360.0f) {
              this->slots[ec].height[6] -= 360.0f;
            }
          }

          this->slots[ec].distance = 6.0f;
          this->slots[ec].height[7] = -15.0f;
          break;
        case DRIFTING_ORB_DISPERSING:
          if (this->slots[ec].process % (this->slots[ec].flag1[0] - 9) == 0) {
            this->slots[ec].height[6] += 15.0f;

            if (this->slots[ec].height[6] >= 360.0f) {
              this->slots[ec].height[6] -= 360.0f;
            }
          }

          this->slots[ec].height[7] -= 0.1f;

          if (this->slots[ec].height[7] <= -30.0f) {
            this->slots[ec].height[7] = -30.0f;
          }

          this->slots[ec].distance += 0.02f;

          if (this->slots[ec].distance >= 10.0f) {
            this->slots[ec].distance = 10.0f;
          }
          break;
        }
      } else if (this->slots[ec].process % 2 == 0) {
        this->slots[ec].height[6] += 1.0f;

        if (this->slots[ec].height[6] >= 360.0f) {
          this->slots[ec].height[6] -= 360.0f;
        }
      }
    } else {
      this->slots[ec].height[6] += 1.0f;

      if (this->slots[ec].height[6] >= 360.0f) {
        this->slots[ec].height[6] -= 360.0f;
      }
    }

    if (this->slots[ec].height[10] == 1.0f) {
      this->slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->slots[ec].height[0])] * 0.7f;
      this->slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->slots[ec].height[2])] * 0.7f;
      this->slots[ec].vecBNow.y = g_sinTable[static_cast<int>(this->slots[ec].height[4])] * 0.7f;
      this->slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->slots[ec].height[6])] * 5.5f + this->slots[ec].vecBNow.x;
      this->slots[ec].vecBNow.z = g_cosTable[static_cast<int>(this->slots[ec].height[6])] * 5.5f + this->slots[ec].vecBNow.z;
    } else {
      if (this->slots[ec].flag1[0] == DRIFTING_ORB_STYLE_DEFAULT || this->slots[ec].flag1[0] >= DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW) {
        this->slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->slots[ec].height[0])];
        this->slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->slots[ec].height[2])];
        this->slots[ec].vecBNow.y = g_sinTable[static_cast<int>(this->slots[ec].height[4])];
      } else {
        this->slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->slots[ec].height[0])] * 0.5f;
        this->slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->slots[ec].height[2])] * 0.5f;
        this->slots[ec].vecBNow.y = g_sinTable[static_cast<int>(this->slots[ec].height[4])] * 0.5f;
      }

      this->slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->slots[ec].height[6])] * 7.0f + this->slots[ec].vecBNow.x;
      this->slots[ec].vecBNow.z = g_cosTable[static_cast<int>(this->slots[ec].height[6])] * 7.0f + this->slots[ec].vecBNow.z;
    }

    this->slots[ec].vecBNow.y = this->slots[ec].height[7] + this->slots[ec].vecBNow.y;
    this->slots[ec].height[8] += static_cast<float>(ClampedRandom(5) + 5);

    if (this->slots[ec].height[8] >= 360.0f) {
      this->slots[ec].height[8] -= 360.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BC4E70
// FUNCTION: fn_19846
void CEffectPrim::PrimFallingPetals() {
  FaceCamera(this->slots);

  int ec;

  for (ec=0;ec<4;ec++)
  {
    int i;
    if (this->slots[ec].life == 1)
    {
      for (i=0;i<16;i+=2)
      {
        if (this->slots[ec].height[i+1] > this->slots[ec].height[i])
        {
          this->slots[ec].height[i]+=1;
          if (this->slots[ec].height[i] > 359)
            this->slots[ec].height[i] = 359;
          if (this->slots[ec].height[i] > this->slots[ec].height[i+1])
            this->slots[ec].height[i+1] = SafeRandom(int(this->slots[ec].height[i]));
        }
        else
        {
          this->slots[ec].height[i]-=1;
          if (this->slots[ec].height[i] < 0)
            this->slots[ec].height[i] = 0;
          if (this->slots[ec].height[i] <= this->slots[ec].height[i+1])
            this->slots[ec].height[i+1] = 359 - SafeRandom(int(this->slots[ec].height[i]));
        }
      }

      if (this->slots[ec].vecBPre.y < 0)
      {
        this->slots[ec].vecBPre.x += 0.01f * g_sinTable[int(this->slots[ec].height[0])];
        this->slots[ec].vecBPre.z += 0.01f * g_sinTable[int(this->slots[ec].height[2])];

        if (this->slots[ec].vecBPre.y<-8)
        {
          if (this->slots[ec].flag1[12] == 0)
            this->slots[ec].vecBPre.x=SafeRandom(45)-22;
          else
            this->slots[ec].vecBPre.x=SafeRandom(25)-12;
          this->slots[ec].vecBPre.y=SafeRandom(30);
          this->slots[ec].vecBPre.z=SafeRandom(11)-5;
          if (this->slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->slots[ec].vecBPre.x;
            this->slots[ec].vecBPre.x = this->slots[ec].vecBPre.z;
            this->slots[ec].vecBPre.z = temp;
          }
        }
      }
      this->slots[ec].vecBPre.y -= this->slots[ec].maxHeight;

      if (this->slots[ec].vecBNow.y < 0)
      {
        this->slots[ec].vecBNow.x -= 0.01f * g_sinTable[int(this->slots[ec].height[4])];
        this->slots[ec].vecBNow.z -= 0.01f * g_sinTable[int(this->slots[ec].height[6])];

        if (this->slots[ec].vecBNow.y<-8)
        {
          if (this->slots[ec].flag1[12] == 0)
            this->slots[ec].vecBNow.x=SafeRandom(45)-22;
          else
            this->slots[ec].vecBNow.x=SafeRandom(25)-12;
          this->slots[ec].vecBNow.y=SafeRandom(30);
          this->slots[ec].vecBNow.z=SafeRandom(11)-5;
          if (this->slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->slots[ec].vecBNow.x;
            this->slots[ec].vecBNow.x = this->slots[ec].vecBNow.z;
            this->slots[ec].vecBNow.z = temp;
          }
        }
      }
      this->slots[ec].vecBNow.y -= this->slots[ec].maxHeight;

      if (this->slots[ec].vecTPre.y < 0)
      {
        this->slots[ec].vecTPre.x += 0.01f * g_sinTable[int(this->slots[ec].height[8])];
        this->slots[ec].vecTPre.z -= 0.01f * g_sinTable[int(this->slots[ec].height[10])];

        if (this->slots[ec].vecTPre.y<-8)
        {
          if (this->slots[ec].flag1[12] == 0)
            this->slots[ec].vecTPre.x=SafeRandom(45)-22;
          else
            this->slots[ec].vecTPre.x=SafeRandom(25)-12;
          this->slots[ec].vecTPre.y=SafeRandom(30);
          this->slots[ec].vecTPre.z=SafeRandom(11)-5;
          if (this->slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->slots[ec].vecTPre.x;
            this->slots[ec].vecTPre.x = this->slots[ec].vecTPre.z;
            this->slots[ec].vecTPre.z = temp;
          }
        }
      }
      this->slots[ec].vecTPre.y -= this->slots[ec].maxHeight;

      if (this->slots[ec].vecTNow.y < 0)
      {
        this->slots[ec].vecTNow.x -= 0.01f * g_sinTable[int(this->slots[ec].height[12])];
        this->slots[ec].vecTNow.z += 0.01f * g_sinTable[int(this->slots[ec].height[14])];

        if (this->slots[ec].vecTNow.y<-8)
        {
          if (this->slots[ec].flag1[12] == 0)
            this->slots[ec].vecTNow.x=SafeRandom(45)-22;
          else
            this->slots[ec].vecTNow.x=SafeRandom(25)-12;
          this->slots[ec].vecTNow.y=SafeRandom(30);
          this->slots[ec].vecTNow.z=SafeRandom(11)-5;
          if (this->slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->slots[ec].vecTNow.x;
            this->slots[ec].vecTNow.x = this->slots[ec].vecTNow.z;
            this->slots[ec].vecTNow.z = temp;
          }
        }
      }
      this->slots[ec].vecTNow.y -= this->slots[ec].maxHeight;
    }
  }
}

// OFFSET: 0x00BB4820
// FUNCTION: fn_19770
bool CEffectPrim::Move2DPrimitive() {
  EffectPrimitiveSlot& slot = this->slots[0];

  if (slot.life == 98) {
    slot.process = 999;
    const auto effect = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [&slot](const ActiveSkillEffect& entry) {
      return entry.id == static_cast<std::uint32_t>(slot.rotStart);
    });

    if (effect != g_activeSkillEffects.end()) {
      const std::uint32_t expiration = effect->expiration;
      const std::int64_t deadline = expiration;
      const DWORD now = timeGetTime();

      if (deadline > now || g_replayAnimationScaling != 0) {
        if (expiration == 0 || expiration == 999999) {
          slot.process = 999;
        } else {
          if (g_replayAnimationScaling != 0) {
            const int elapsed = Replay::Instance().elapsed;
            slot.process = static_cast<int>((deadline - elapsed) / 1000);
          } else {
            slot.process = static_cast<int>((deadline - now) / 1000);
          }
        }
      }
    }
  }

  if (this->changePoint == this->stateCnt) {
    constexpr float sentinel = 0.0001f;

    if (this->changeWidthSpeed != sentinel) {
      this->widthSpeed = this->changeWidthSpeed;
    }

    if (this->changeHeightSpeed != sentinel) {
      this->heightSpeed = this->changeHeightSpeed;
    }

    if (this->changeSpeed != sentinel) {
      this->speed = this->changeSpeed;
    }

    if (this->changeWidthAccel != sentinel) {
      this->widthAccel = this->changeWidthAccel;
    }

    if (this->changeHeightAccel != sentinel) {
      this->heightAccel = this->changeHeightAccel;
    }

    if (this->changeAccel != sentinel) {
      this->accel = this->changeAccel;
    }
  }

  if ((this->pattern & 4u) != 0) {
    this->placement.position.x = this->deltaPos2.x;
    this->placement.position.y = this->deltaPos2.y;
  } else {
    this->placement.position.x = this->master->tlvertX + this->deltaPos2.x;
    this->placement.position.y = this->master->tlvertY + this->deltaPos2.y;
  }

  this->speed += this->accel;
  this->rollSpeed += this->rollAccel;
  this->widthSpeed += this->widthAccel;
  this->heightSpeed += this->heightAccel;

  if ((this->pattern & 2u) != 0 && this->stateCnt >= this->chCnt) {
    this->widthAccel = 0.0f;
    this->widthSpeed = 0.0f;
    this->heightAccel = 0.0f;
    this->heightSpeed = 0.0f;
  }

  if ((this->pattern & 0x80u) != 0) {
    if (this->alphaSpeed < 0.0f) {
      if (this->alpha <= this->minAlpha) {
        this->alphaSpeed *= -1.0f;
      }
    } else if (this->alpha >= this->maxAlpha) {
      this->alphaSpeed *= -1.0f;
    }
  }

  const int directionX = static_cast<int>(this->longitude);
  this->roll += this->rollSpeed;
  this->widthSize += this->widthSpeed;
  this->heightSize += this->heightSpeed;
  const float nextX = ClientSine(directionX) * this->speed + this->deltaPos.x;
  const int direction = static_cast<int>(this->longitude);
  this->deltaPos.x = nextX;
  const float stepY = ClientCosine(direction) * this->speed;
  const float nextY = this->deltaPos.y - stepY;
  this->red += static_cast<unsigned>(this->redSpeed);
  this->placement.position.x = this->deltaPos.x + this->placement.position.x;
  this->green += static_cast<unsigned>(this->greenSpeed);
  this->blue += static_cast<unsigned>(this->blueSpeed);
  this->deltaPos.y = nextY;
  this->placement.position.y = nextY + this->placement.position.y;

  if (this->red > 255) {
    this->red = 0;
  } else if (this->red < 0) {
    this->red = 255;
  }

  if (this->green > 255) {
    this->green = 255;
  } else if (this->green < 0) {
    this->green = 0;
  }

  if (this->blue > 255) {
    this->blue = 255;
  } else if (this->blue < 0) {
    this->blue = 0;
  }

  if ((this->pattern & 8u) != 0 && this->stateCnt % this->chCnt == 0) {
    this->longitude = static_cast<float>(ClampedRandom(16)) + (this->longitude - 8.0f);
    this->chCnt = ClampedRandom(10) + 10;
  }

  this->ProcessAlpha();

  if (this->stateCnt % this->animSpeed == 0) {
    const int total = this->totalTexture;
    const auto next = this->render.curMotion + 1u;
    this->render.curMotion = next;

    if (this->repeatAnim == 0) {
      if (next == total) {
        return false;
      }
    } else {
      this->render.curMotion = static_cast<int>(next) % total;
    }
  }

  return true;
}

namespace {
  // INLINED
  __forceinline void MoveFloatingMote(
    EffectPrimitiveSlot& slot, vector3d& point, int angleX, int angleZ, char& counter, bool riseSubtractX, bool riseSubtractZ,
    bool subtractX, bool subtractZ
  ) {
    const char kind = slot.flag1[0];

    if (kind == GROUND_FOG_RISING_WHITE) {
      float height = point.y;

      if (height > -40.0f) {
        if (riseSubtractX) {
          point.x -= g_sinTable[static_cast<int>(slot.height[angleX])] * 0.1f;
        } else {
          point.x = g_sinTable[static_cast<int>(slot.height[angleX])] * 0.1f + point.x;
        }
        if (riseSubtractZ) {
          point.z -= g_sinTable[static_cast<int>(slot.height[angleZ])] * 0.1f;
        } else {
          point.z = g_sinTable[static_cast<int>(slot.height[angleZ])] * 0.1f + point.z;
        }
      }

      if (height > 0.0f) {
        point.x = 0.0f;
        point.z = 0.0f;
        height = -40.0f;
      }

      point.y = height + slot.maxHeight;
    } else if (kind == GROUND_FOG_RISING_SCATTERED) {
      float height = point.y;

      if (height > 0.0f) {
        point.x = static_cast<float>(ClampedRandom(35) - 17);
        point.z = 0.0f;
        height = -40.0f;
      }

      point.y = height + slot.maxHeight;
    } else if (kind == GROUND_FOG_HORIZONTAL_DRIFT) {
      if (subtractX) {
        point.x -= g_sinTable[static_cast<int>(slot.height[angleX])] * 0.1f;
      } else {
        point.x = g_sinTable[static_cast<int>(slot.height[angleX])] * 0.1f + point.x;
      }
      if (subtractZ) {
        point.z -= g_sinTable[static_cast<int>(slot.height[angleZ])] * 0.1f;
      } else {
        point.z = g_sinTable[static_cast<int>(slot.height[angleZ])] * 0.1f + point.z;
      }
      std::int16_t distance = static_cast<std::int16_t>(point.x);

      if (distance < 0) {
        distance = -distance;
      }

      if (distance < 10) {
        distance = static_cast<std::int16_t>(point.z);

        if (distance < 0) {
          distance = -distance;
        }
      }

      if (distance > 10) {
        counter += 5;

        if (counter >= 120) {
          counter = 0;
          point.x = 0.0f;
          point.z = 0.0f;
        }
      }
    } else {
      if (point.y < 0.0f) {
        if (subtractX) {
          point.x -= g_sinTable[static_cast<int>(slot.height[angleX])] * 0.15f;
        } else {
          point.x = g_sinTable[static_cast<int>(slot.height[angleX])] * 0.15f + point.x;
        }
        if (subtractZ) {
          point.z -= g_sinTable[static_cast<int>(slot.height[angleZ])] * 0.15f;
        } else {
          point.z = g_sinTable[static_cast<int>(slot.height[angleZ])] * 0.15f + point.z;
        }

        if (point.y < -30.0f) {
          if (kind == GROUND_FOG_GRAY_WANDERING_GHOST) {
            point.x = static_cast<float>(ClampedRandom(15) - 8);
            point.z = static_cast<float>(ClampedRandom(15) - 8);
          } else {
            point.x = 0.0f;
            point.z = 0.0f;
          }

          point.y = static_cast<float>(ClampedRandom(100));
        }
      }

      point.y -= slot.maxHeight;
    }
  }
}

// OFFSET: 0x00BB4F00
// FUNCTION: fn_19771
bool CEffectPrim::PrimFloatingMotes() {
  auto& slots = this->slots;
  FaceCamera(slots);

  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (slots[index].life != 1) {
      continue;
    }

    DriftSlotAngles(slots[index], 8, 3.0f, 2.0f);
    {
      const char kind = slots[index].flag1[0];

      if (kind == GROUND_FOG_RISING_WHITE) {
        float height = slots[index].vecBPre.y;

        if (height > -40.0f) {
          slots[index].vecBPre.x = g_sinTable[static_cast<int>(slots[index].height[0])] * 0.1f + slots[index].vecBPre.x;
          slots[index].vecBPre.z -= g_sinTable[static_cast<int>(slots[index].height[2])] * 0.1f;
        }

        if (height > 0.0f) {
          slots[index].vecBPre.x = 0.0f;
          slots[index].vecBPre.z = 0.0f;
          height = -40.0f;
        }

        slots[index].vecBPre.y = height + slots[index].maxHeight;
      } else if (kind == GROUND_FOG_RISING_SCATTERED) {
        float height = slots[index].vecBPre.y;

        if (height > 0.0f) {
          slots[index].vecBPre.x = static_cast<float>(ClampedRandom(35) - 17);
          slots[index].vecBPre.z = 0.0f;
          height = -40.0f;
        }

        slots[index].vecBPre.y = height + slots[index].maxHeight;
      } else if (kind == GROUND_FOG_HORIZONTAL_DRIFT) {
        slots[index].vecBPre.x = g_sinTable[static_cast<int>(slots[index].height[0])] * 0.1f + slots[index].vecBPre.x;
        slots[index].vecBPre.z = g_sinTable[static_cast<int>(slots[index].height[2])] * 0.1f + slots[index].vecBPre.z;
        std::int16_t distance = static_cast<std::int16_t>(slots[index].vecBPre.x);

        if (distance < 0) {
          distance = -distance;
        }

        if (distance < 10) {
          distance = static_cast<std::int16_t>(slots[index].vecBPre.z);

          if (distance < 0) {
            distance = -distance;
          }
        }

        if (distance > 10) {
          slots[index].flag1[1] += 5;

          if (slots[index].flag1[1] >= 120) {
            slots[index].flag1[1] = 0;
            slots[index].vecBPre.x = 0.0f;
            slots[index].vecBPre.z = 0.0f;
          }
        }
      } else {
        if (slots[index].vecBPre.y < 0.0f) {
          if (kind == GROUND_FOG_GRAY_WANDERING_GHOST) {
            slots[index].vecBPre.x = g_sinTable[static_cast<int>(slots[index].height[0])] * 0.15f + slots[index].vecBPre.x;
            slots[index].vecBPre.z = g_sinTable[static_cast<int>(slots[index].height[2])] * 0.15f + slots[index].vecBPre.z;
          } else {
            slots[index].vecBPre.x = g_sinTable[static_cast<int>(slots[index].height[0])] * 0.15f + slots[index].vecBPre.x;
            slots[index].vecBPre.z = g_sinTable[static_cast<int>(slots[index].height[2])] * 0.15f + slots[index].vecBPre.z;
          }

          if (kind == GROUND_FOG_GRAY_WANDERING_GHOST) {
            if (slots[index].vecBPre.y < -50.0f) {
              slots[index].vecBPre.x = static_cast<float>(ClampedRandom(15) - 8);
              slots[index].vecBPre.z = static_cast<float>(ClampedRandom(15) - 8);
              slots[index].vecBPre.y = static_cast<float>(ClampedRandom(100));
            }
          } else if (slots[index].vecBPre.y < -30.0f) {
            slots[index].vecBPre.x = 0.0f;
            slots[index].vecBPre.z = 0.0f;
            slots[index].vecBPre.y = static_cast<float>(ClampedRandom(100));
          }
        }
        slots[index].vecBPre.y -= slots[index].maxHeight;
      }
      }
    MoveFloatingMote(
      slots[index], slots[index].vecBNow, 4, 6, slots[index].flag1[2], false, true, true, true
    );
    MoveFloatingMote(
      slots[index], slots[index].vecTPre, 8, 10, slots[index].flag1[3], false, true, false, true
    );
    MoveFloatingMote(
      slots[index], slots[index].vecTNow, 12, 14, slots[index].flag1[4], true, false, true, false
    );
  }

  return true;
}

// OFFSET: 0x00BAE420
// FUNCTION: fn_48767
bool CEffectPrim::AnimTexture() {
  if (this->stateCnt % this->animSpeed == 0) {
    ++this->render.curMotion;
    const int total = this->totalTexture;

    if (this->repeatAnim == 0) {
      if (this->render.curMotion == total) {
        return false;
      }
    } else {
      this->render.curMotion %= total;
    }
  }

  return true;
}

// OFFSET: 0x00BB4690
// FUNCTION: fn_48770
void CEffectPrim::Prim2DCircle() {
  this->placement.position.x = this->master->tlvertX + this->deltaPos2.x;
  this->placement.position.y = this->master->tlvertY + this->deltaPos2.y;

  this->radiusSpeed += this->radiusAccel;

  this->radius += this->radiusSpeed;

  if (this->pattern & 1 || this->radius < this->innerSize) {
    this->size = this->radius;
  } else {
    this->size = this->innerSize;
  }

  ProcessAlpha();
}

// OFFSET: 0x00BB4710
// FUNCTION: fn_48769
void CEffectPrim::Prim2DFlash() {
  this->placement.position.x = this->master->tlvertX + this->deltaPos2.x;
  this->placement.position.y = this->master->tlvertY + this->deltaPos2.y;

  if ((this->pattern & 1u) != 0) {
    if (this->heightSize <= 0.0f) {
      this->heightSpeed = 0;
      this->heightAccel = 0;
    }
  }

  if (this->stateCnt == this->changePoint) {
    this->heightSpeed = this->changeHeightSpeed;
    this->longSpeed = this->changeSpeed;
    this->longAccel = this->changeAccel;
  }

  if (this->heightSize < 0.0f) {
    this->heightSize = 0;
    this->heightSpeed *= -1.0f;
  }

  this->longSpeed += this->longAccel;
  this->heightSpeed += this->heightAccel;
  this->longitude += this->longSpeed;
  this->heightSize += this->heightSpeed;
  this->arcAngle += this->widthSpeed;
  this->ProcessAlpha();
}

// OFFSET: 0x00BB4CC0
// FUNCTION: fn_48768
bool CEffectPrim::Prim2DTextureOrbit() {
  this->orgPos.x = this->master->tlvertX + this->deltaPos2.x;
  this->orgPos.y = this->master->tlvertY + this->deltaPos2.y;
  this->radiusSpeed = this->radiusAccel + this->radiusSpeed;
  this->longSpeed = this->longAccel + this->longSpeed;
  this->widthSpeed = this->widthAccel + this->widthSpeed;
  this->heightSpeed = this->heightAccel + this->heightSpeed;
  this->rollSpeed = this->rollAccel + this->rollSpeed;
  this->radius = this->radiusSpeed + this->radius;
  this->longitude = this->longSpeed + this->longitude;
  this->roll = this->rollSpeed + this->roll;
  this->widthSize = this->widthSpeed + this->widthSize;
  this->heightSize = this->heightSpeed + this->heightSize;
  this->placement.position.x = ClientSine(static_cast<int>(this->longitude)) * this->radius + this->orgPos.x;
  this->placement.position.y = this->orgPos.y - ClientCosine(static_cast<int>(this->longitude)) * this->radius;
  this->ProcessAlpha();

  if (!this->AnimTexture()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BB4E60
// FUNCTION: fn_48783
bool CEffectPrim::Prim3DAura() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 2; ++index) {
    this->slots[index].riseAngle += 3;

    if (this->slots[index].riseAngle >= 360) {
      this->slots[index].riseAngle -= 360;
    }
  }

  if (!this->AnimTexture()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BB5D30
// FUNCTION: fn_48774
bool CEffectPrim::Prim3DCasting2() {
  int sample;
  int index;
  int middle;
  int step;

  this->placement.position = this->master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (index == 0 || index == 2) {
        ++this->slots[index].rotStart;
      } else {
        this->slots[index].rotStart += 2;
      }

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].process >= this->duration - 20) {
        this->slots[index].alphaB -= 5;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      } else if (this->slots[index].process < 100) {
        ++this->slots[index].alphaB;

        if (this->slots[index].alphaB > 80) {
          this->slots[index].alphaB = 80;
        }
      }

      for (sample = 0; sample < 21; ++sample) {
        int limit;
        int angle;

        if (index < 2) {
          angle = (this->slots[index].process + index * 90) % 360;
        } else {
          angle = (this->slots[index].process * 2 + index * 90) % 360;
        }

        limit = 90 + (sample - middle) * step;

        this->slots[index].height[sample] = this->slots[index].maxHeight * g_sinTable[limit];
        this->slots[index].height[sample] += this->slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
      }
    }
  }

  return true;
}

// OFFSET: 0x00BB6E00
// FUNCTION: fn_48773
void CEffectPrim::Prim3DFlash() {
  this->placement.position.y = this->master->tlvertY + this->deltaPos2.y;
  this->placement.position.x = this->master->tlvertX + this->deltaPos2.x;

  if ((this->pattern & 1u) != 0) {
    if (this->heightSize <= 0.0f) {
      this->heightSpeed = 0;
      this->heightAccel = 0;
    }
  }

  if (this->stateCnt == this->changePoint) {
    this->heightSpeed = this->changeHeightSpeed;
    this->longSpeed = this->changeSpeed;
    this->longAccel = this->changeAccel;
  }

  if (this->heightSize < 0.0f) {
    this->heightSize = 0;
    this->heightSpeed *= -1.0f;
  }

  this->longSpeed += this->longAccel;
  this->heightSpeed += this->heightAccel;
  this->arcAngle += this->widthSpeed;
  this->longitude += this->longSpeed;
  this->heightSize += this->heightSpeed;
  this->ProcessAlpha();
}

// OFFSET: 0x00BB8450
// FUNCTION: fn_48771
void CEffectPrim::Prim3DQuadHorn2() {
  this->orgPos = this->master->placement.position + this->deltaPos2;

  if (this->stateCnt >= 550) {
    if (this->stateCnt == 550) {
      this->speed = this->changeSpeed;
      this->accel = this->changeAccel;
    }
  } else if (this->stateCnt % 6 == 2) {
    this->speed = this->changeSpeed;
    this->accel = this->changeAccel;
  } else if (this->stateCnt % 6 == 5) {
    this->speed = 1.18f;
    this->accel = 0.01f;
  }

  this->speed += this->accel;
  Forward(this->speed3d, this->speed, this->transform.values);
  this->deltaPos += this->speed3d;
  this->placement.position = this->deltaPos + this->orgPos;
  this->ProcessAlpha();
}

// OFFSET: 0x00BB89A0
// FUNCTION: fn_48772
void CEffectPrim::Prim3DSphere() {
  this->orgPos = this->master->placement.position + this->deltaPos2;
  this->placement.position = this->orgPos;
  this->radiusSpeed = this->radiusAccel + this->radiusSpeed;
  this->radius = this->radiusSpeed + this->radius;
  this->longitude = this->longSpeed + this->longitude;
  this->ProcessAlpha();
}

// OFFSET: 0x00BBA170
// FUNCTION: fn_48813
void CEffectPrim::PrimAirTexture() {
  int index;

  for (index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      if (this->slots[index].process < 50) {
        this->slots[index].distance += 0.1f;
      }

      if (this->slots[index].process <= 5) {
        this->slots[index].alphaB += 50;
      }

      if (this->slots[index].process > 5) {
        this->slots[index].alphaB -= 3;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      }
    }
  }
}

// OFFSET: 0x00BBA650
// FUNCTION: fn_48780
void CEffectPrim::PrimAttackEnergy2() {
  int index;
  int angle;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1 || ++this->slots[index].process <= 0) {
      continue;
    }

    if (this->slots[index].height[1] < 90.0f) {
      this->slots[index].height[1] += 1.0f;
      this->slots[index].alphaB += 10;

      if (this->slots[index].alphaB > 60) {
        this->slots[index].alphaB = 60;
      }
    } else {
      this->slots[index].alphaB = 10;
      this->slots[index].height[1] = 0;
    }

    if (this->slots[index].process > 30 && this->slots[index].alphaB >= (45 - this->slots[index].process) * 4) {
      this->slots[index].alphaB = static_cast<std::int16_t>((45 - this->slots[index].process) * 4);

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }

    this->slots[index].riseAngle += 1;

    if (this->slots[index].riseAngle >= 360) {
      this->slots[index].riseAngle -= 360;
    }

    this->slots[index].rotStart = static_cast<std::int16_t>(this->master->parent->render.angle + 180.0f);

    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }

    angle = this->slots[index].rotStart + 90;

    if (angle >= 360) {
      angle -= 360;
    }
    this->slots[index].vecTNow.x = g_cosTable[angle];
    this->slots[index].vecTNow.z = g_sinTable[angle];
  }
}

// OFFSET: 0x00BBA7E0
// FUNCTION: fn_48779
void CEffectPrim::PrimAttackEnergy() {
  int index;
  int angle;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process > 0) {
        if (index < 2) {
          this->slots[index].riseAngle += 1;
        } else {
          this->slots[index].riseAngle += 0;
        }

        if (this->slots[index].riseAngle >= 360) {
          this->slots[index].riseAngle -= 360;
        }

        this->slots[index].rotStart = static_cast<std::int16_t>(this->master->parent->render.angle + 180.0f);

        if (this->slots[index].rotStart >= 360) {
          this->slots[index].rotStart -= 360;
        }

        angle = this->slots[index].rotStart + 90;

        if (angle >= 360) {
          angle -= 360;
        }

        this->slots[index].vecTNow.x = g_cosTable[angle] * 5.0f;
        this->slots[index].vecTNow.z = g_sinTable[angle] * 5.0f;

        if (this->slots[index].alphaB < 40) {
          this->slots[index].alphaB += 5;
        }
      }
    }
  }
}

// OFFSET: 0x00BBA910
// FUNCTION: fn_48812
void CEffectPrim::PrimBash3D() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process <= 0) {
        continue;
      }

      if (this->slots[index].height[4] == 2.0f || this->slots[index].height[4] == 6.0f) {
        if (this->slots[index].process <= 10) {
          this->slots[index].alphaB += 10;
        } else if (this->slots[index].process > 11) {
          this->slots[index].alphaB -= 3;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        this->slots[index].distance = this->slots[index].distance + 3.0f;
      } else if (this->slots[index].height[4] == 3.0f) {
        if (this->slots[index].process <= 10) {
          this->slots[index].alphaB += 6;
        } else if (this->slots[index].process > 11) {
          --this->slots[index].alphaB;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        this->slots[index].distance = this->slots[index].distance + 3.0f;
      } else {
        if (this->slots[index].process <= 10) {
          this->slots[index].alphaB += 20;
        } else if (this->slots[index].process > 12) {
          this->slots[index].alphaB -= 15;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        this->slots[index].distance = this->slots[index].distance * 1.15f;
      }
    }
  }
}

// OFFSET: 0x00BBB900
// FUNCTION: fn_48815
void CEffectPrim::PrimCallZone() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process <= 10 && this->slots[index].alphaB < 100) {
        ++this->slots[index].alphaB;
      }
    }
  }
}

// OFFSET: 0x00BBBD90
// FUNCTION: fn_48810
bool CEffectPrim::PrimChimTo() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      this->deltaPos = this->slots[index].vecBPre;
    }
  }

  this->placement.position = this->deltaPos;

  if ((this->pattern & 0x20u) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->roll = this->render.angle - mode->camera->camera.yaw;
  }

  this->ProcessAlpha();
  this->ShiftSegment();

  if (!this->AnimMotion()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BBBF00
// FUNCTION: fn_48796
void CEffectPrim::PrimColorPanel() {
  int angle;

  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 4; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process > 0) {
        this->slots[index].fullDisplayAngle += 1;

        if (this->slots[index].fullDisplayAngle >= 360) {
          this->slots[index].fullDisplayAngle -= 360;
        }

        angle = this->slots[index].fullDisplayAngle;
        this->slots[index].maxHeight *= 1.02f;

        if (this->slots[index].maxHeight > 20.0f) {
          this->slots[index].alphaB -= 3;

          if (this->slots[index].alphaB <= 0) {
            if (this->slots[index].height[5] >= 2.0f) {
              if (this->slots[index].process > 300) {
                this->slots[index].alphaB = 0;
                this->slots[index].life = 0;
              } else {
                this->slots[index].maxHeight = 10.0f;
                this->slots[index].rotStart = SafeRandom(360);
                this->slots[index].alphaB = 100;
              }
            } else {
              this->slots[index].maxHeight = 10.0f;
              this->slots[index].rotStart = SafeRandom(360);
              this->slots[index].alphaB = 200;
            }
          }
        }

        this->slots[index].height[2] = this->slots[index].maxHeight * g_sinTable[angle] * 0.1f + this->slots[index].maxHeight * 0.9f;

        if (this->slots[index].height[2] < 0.0f) {
          this->slots[index].height[2] = 0.0f;
        }
      }
    }
  }
}

// OFFSET: 0x00BBC910
// FUNCTION: fn_48816
void CEffectPrim::PrimBladeTrail() {
  const CView* view = g_modeMgr.GetGameMode()->camera;
  this->slots[0].alphaT = static_cast<std::int16_t>(view->camera.yaw);
  this->slots[0].alphaT = 360 - this->slots[0].alphaT;

  this->slots[1].alphaT = static_cast<std::int16_t>(view->camera.pitch);
  this->slots[1].alphaT = 360 - this->slots[1].alphaT + 90;

  if (this->slots[1].alphaT >= 360) {
    this->slots[1].alphaT -= 360;
  }

  for (int index = 0; index < 4; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;
      this->slots[index].fullDisplayAngle += 1;

      if (this->slots[index].fullDisplayAngle >= 360) {
        this->slots[index].fullDisplayAngle -= 360;
      }

      if (this->slots[index].process < 10) {
        this->slots[index].alphaB += 25;
      } else if (this->slots[index].process > 40) {
        this->slots[index].alphaB -= 5;
      }

      if (this->slots[index].alphaB >= 255) {
        this->slots[index].alphaB = 255;
      } else if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BBC9F0
// FUNCTION: fn_48782
void CEffectPrim::PrimColorPaper() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;
      this->slots[index].riseAngle += 2;

      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }

      this->slots[index].vecBNow.y += this->slots[index].distance;

      if (this->slots[index].vecBNow.y > -10.0f) {
        this->slots[index].alphaB -= 10;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
          this->slots[index].fullDisplayAngle++;

          if (this->slots[index].fullDisplayAngle < 3) {
            this->slots[index].vecBNow.x = static_cast<float>(NonNegativeRandom(101) - 50);
            this->slots[index].vecBNow.z = static_cast<float>(NonNegativeRandom(101) - 50);
            this->slots[index].vecBNow.y = static_cast<float>(-NonNegativeRandom(50) - 110);
            this->slots[index].process = 0;
          }
        }
      } else if (this->slots[index].vecBNow.y > 0.0f) {
        this->slots[index].life = 0;
      }

      if (this->slots[index].process < 60) {
        this->slots[index].alphaB += 5;

        if (this->slots[index].alphaB > 250) {
          this->slots[index].alphaB = 250;
        }
      }
    }
  }
}

// OFFSET: 0x00BBD6E0
// FUNCTION: fn_48808
bool CEffectPrim::PrimFoot() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 1; ++index) {
    this->slots[index].process++;

    if (this->slots[index].process > 0) {
      if (this->slots[index].process % 2 >= 1) {
        this->slots[index].alphaB--;
      }

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }
  }

  return true;
}

// OFFSET: 0x00BBDAB0
// FUNCTION: fn_48786
void CEffectPrim::PrimGI1Heights() {
  int sample;
  int index;
  int middle;
  int step;

  this->placement.position = this->master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 0) {
      continue;
    }

    this->slots[index].distance += 0.07f;
    --this->slots[index].riseAngle;

    if (this->slots[index].riseAngle < 10) {
      this->slots[index].riseAngle = 10;
      this->slots[index].alphaB = 0;
    }

    if (this->slots[index].distance >= 4.0f) {
      this->slots[index].alphaB -= 3;

      if (this->slots[index].alphaB <= 0) {
        this->slots[index].alphaB = 0;

        if (this->slots[index].process < this->duration - 30) {
          this->slots[index].distance = 3.37f;

          if (this->slots[index].alphaT == 22) {
            this->slots[index].riseAngle = 64;
          } else {
            this->slots[index].riseAngle = 74;
          }
        }
      }
    } else if (this->slots[index].alphaT == 22) {
      this->slots[index].alphaB += 5;
    } else {
      this->slots[index].alphaB += 10;
    }

    for (sample = 0; sample < 21; ++sample) {
      int limit;
      int angle;

      if (index < 2) {
        angle = (this->slots[index].process + index * 90) % 360;
      } else {
        angle = (this->slots[index].process * 2 + index * 90) % 360;
      }

      limit = 90 + (sample - middle) * step;

      this->slots[index].height[sample] = this->slots[index].maxHeight;
      this->slots[index].height[sample] += this->slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
    }
  }
}

// OFFSET: 0x00BBDF50
// FUNCTION: fn_48787
void CEffectPrim::PrimGI4Heights() {
  int sample;
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;
      this->slots[index].distance += 0.04f;
      --this->slots[index].riseAngle;

      if (this->slots[index].riseAngle < 10) {
        this->slots[index].riseAngle = 10;
        this->slots[index].alphaB = 0;
      }

      if (this->slots[index].distance >= 2.5f) {
        this->slots[index].alphaB -= 2;

        if (this->slots[index].alphaB <= 0) {
          this->slots[index].alphaB = 0;
          this->slots[index].distance = 2.1399999f;
          this->slots[index].riseAngle = 74;
        }
      } else {
        this->slots[index].alphaB += 20;
      }

      for (sample = 0; sample < 21; ++sample) {
        int limit;
        int angle;

        if (index < 2) {
          angle = (this->slots[index].process + index * 90) % 360;
        } else {
          angle = (this->slots[index].process * 2 + index * 90) % 360;
        }

        limit = sample * 9;

        this->slots[index].height[sample] = this->slots[index].maxHeight;
        this->slots[index].height[sample] += this->slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
      }
    }
  }
}

// OFFSET: 0x00BBE0A0
// FUNCTION: fn_48788
void CEffectPrim::PrimGI5() {
  int sample;
  int index;
  int middle;
  int step;

  this->placement.position = this->master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;
      this->slots[index].alphaT++;

      if (this->slots[index].alphaT >= 360) {
        this->slots[index].alphaT -= 360;
      }

      this->slots[index].distance = 3.0f + g_sinTable[this->slots[index].alphaT];
      this->slots[index].rotStart += 3;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      for (sample = 0; sample < 21; ++sample) {
        int limit;
        int angle;

        if (index < 2) {
          angle = (this->slots[index].process + index * 90) % 360;
        } else {
          angle = (this->slots[index].process * 2 + index * 90) % 360;
        }

        limit = 90 + (sample - middle) * step;

        this->slots[index].height[sample] = this->slots[index].maxHeight * g_sinTable[limit];
        this->slots[index].height[sample] += this->slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
      }
    }
  }
}

// OFFSET: 0x00BBE1E0
// FUNCTION: fn_48789
void CEffectPrim::PrimGroundRing() {
  int sample;
  int index;
  int middle;
  int step;

  this->placement.position = this->master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;
    this->slots[index].distance += 0.04f;
    --this->slots[index].riseAngle;

    if (this->slots[index].riseAngle < 10) {
      this->slots[index].riseAngle = 10;
      this->slots[index].alphaB = 0;
    }

    if (this->slots[index].distance >= this->slots[index].vecTNow.x + 1.0f) {
      this->slots[index].alphaB -= 2;

      if (this->slots[index].alphaB <= 0) {
        this->slots[index].alphaB = 0;
        this->slots[index].distance = this->slots[index].vecTNow.x;
        this->slots[index].riseAngle = 74;
      }
    } else {
      this->slots[index].alphaB += 10;

      if (this->slots[index].alphaB > 200) {
        this->slots[index].alphaB = 200;
      }
    }

    for (sample = 0; sample < 21; ++sample) {
      int limit;
      int angle;

      if (index < 2) {
        angle = (this->slots[index].process + index * 90) % 360;
      } else {
        angle = (this->slots[index].process * 2 + index * 90) % 360;
      }

      limit = 90 + (sample - middle) * step;

      this->slots[index].height[sample] = this->slots[index].maxHeight;
      this->slots[index].height[sample] += this->slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
    }
  }
}

// OFFSET: 0x00BBE790
// FUNCTION: fn_48794
void CEffectPrim::PrimGrandCross2() {
  int middle;
  int index;

  middle = (21 - 1) / 2;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process >= 10) {
        --this->slots[index].alphaB;

        if (this->slots[index].alphaB <= 0) {
          this->slots[index].alphaB = 0;

          if (this->slots[index].process > 30) {
            this->slots[index].life = 0;
          }
        }
      } else {
        this->slots[index].alphaB += 9;
      }

      this->slots[index].height[1] += 0.005f;
      this->slots[index].height[0] += 0.005f;
      this->slots[index].height[2] = g_sinTable[this->slots[index].process] * this->slots[index].maxHeight;
    }
  }
}

// OFFSET: 0x00BBE820
// FUNCTION: fn_48814
void CEffectPrim::PrimGroundSample() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].rotStart++;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      this->slots[index].maxHeight = 1.5f + g_sinTable[this->slots[index].rotStart] * 0.5f;
    }
  }
}

// OFFSET: 0x00BBED80
// FUNCTION: fn_48778
void CEffectPrim::PrimHalfSphere() {
  int index;
  int angle;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    this->slots[index].process++;
    this->slots[index].rotStart = static_cast<std::int16_t>(this->master->parent->render.angle + 180.0f);

    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }

    angle = this->slots[index].rotStart + 90;

    if (angle >= 360) {
      angle -= 360;
    }

    this->slots[index].vecTNow.x = g_cosTable[angle] * 5.0f;
    this->slots[index].vecTNow.z = g_sinTable[angle] * 5.0f;

    if (this->slots[index].process <= 50 && this->slots[index].alphaB < 120) {
      this->slots[index].alphaB += 5;
    }
  }
}

// OFFSET: 0x00BBF1A0
// FUNCTION: fn_48805
bool CEffectPrim::PrimHermode() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 1; ++index) {
    if (this->slots[index].alphaB < 140) {
      this->slots[index].alphaB += 2;
    }

    this->slots[index].riseAngle += 1;

    if (this->slots[index].riseAngle >= 360) {
      this->slots[index].riseAngle -= 360;
    }

    this->slots[index].rotStart++;

    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }
  }

  return true;
}

// OFFSET: 0x00BBF230
// FUNCTION: fn_48777
void CEffectPrim::PrimHitLine3() {
  int index;
  int value;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process > 0) {
        if (this->slots[index].process > 35) {
          this->slots[index].alphaB -= 5;
        }
        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }

        this->slots[index].height[0] += 6.0f;
        if (this->slots[index].height[0] > 180.0f) {
          this->slots[index].height[0] = 180.0f;
        }

        for (value = static_cast<int>(this->slots[index].vecTNow.y); value >= 1; value--) {
          this->slots[index].height[value] = this->slots[index].height[value - 1];
          this->slots[index].flag1[value] = this->slots[index].flag1[value - 1];
        }

        this->slots[index].vecBNow = this->master->placement.position;
      }
    }
  }
}

// OFFSET: 0x00BBF330
// FUNCTION: fn_48776
void CEffectPrim::PrimHitLine() {
  int index;
  int value;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;

      if (this->slots[index].process > 0) {
        if (this->slots[index].process > 35) {
          this->slots[index].alphaB -= 5;
        }
        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }

        this->slots[index].height[0] += 8.0f;
        if (this->slots[index].height[0] > 180.0f) {
          this->slots[index].height[0] -= 180.0f;
          this->slots[index].flag1[0]++;
        }

        for (value = 20; value >= 1; value--) {
          this->slots[index].height[value] = this->slots[index].height[value - 1];
          this->slots[index].flag1[value] = this->slots[index].flag1[value - 1];
        }
      }
    }
  }
}

// OFFSET: 0x00BBF740
// FUNCTION: fn_48803
bool CEffectPrim::PrimLandProtector() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 2; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    if (this->slots[index].height[4] == 4.0f) {
      this->slots[index].rotStart += 6;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }
    } else if (this->slots[index].height[4] == 10.0f || this->slots[index].height[4] == 11.0f || this->slots[index].height[4] == 12.0f) {
      this->slots[index].rotStart += 3;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }
    }

    if (this->slots[index].height[4] == 2.0f) {
      ++this->slots[index].riseAngle;
    } else if (this->slots[index].height[4] == 10.0f || this->slots[index].height[4] == 11.0f || this->slots[index].height[4] == 12.0f) {
      if (this->slots[index].height[4] == 10.0f) {
        if (180 >= this->slots[index].rotStart) {
          this->slots[index].distance -= 0.3f;
        } else {
          this->slots[index].distance += 0.3f;
        }
      }
    } else {
      this->slots[index].riseAngle += 3;
    }

    if (this->slots[index].riseAngle >= 360) {
      this->slots[index].riseAngle -= 360;
    }
  }

  return true;
}

// OFFSET: 0x00BBF870
// FUNCTION: fn_48817
bool CEffectPrim::PrimGlowDisc() {
  if (this->slots[0].life != 1) {
    return true;
  }

  const CView* view = g_modeMgr.GetGameMode()->camera;
  this->slots[0].alphaT = static_cast<std::int16_t>(view->camera.yaw);
  this->slots[0].alphaT = 360 - this->slots[0].alphaT;

  this->slots[1].alphaT = static_cast<std::int16_t>(view->camera.pitch);
  this->slots[1].alphaT = 360 - this->slots[1].alphaT + 90;

  if (this->slots[1].alphaT >= 360) {
    this->slots[1].alphaT -= 360;
  }
  this->placement.position = this->master->placement.position;
  this->slots[0].process += 1;

  if (0.0f == this->slots[0].height[9]) {
    this->slots[0].alphaB += 4;

    if (this->slots[0].alphaB > 255) {
      this->slots[0].alphaB = 255;
      this->slots[0].height[9] = 1.0f;
    }
  } else {
    this->slots[0].alphaB -= 2;

    if (this->slots[0].alphaB < 0) {
      this->slots[0].alphaB = 0;
      this->slots[0].height[9] = 0;
    }
  }

  this->slots[0].vecBNow.x = g_sinTable[static_cast<int>(this->slots[0].height[0])];
  this->slots[0].vecBNow.z = g_sinTable[static_cast<int>(this->slots[0].height[2])];
  this->slots[0].vecBNow.y = g_sinTable[static_cast<int>(this->slots[0].height[4])];
  const int angle = static_cast<int>(this->slots[0].height[6]);
  this->slots[0].vecBNow.x = g_sinTable[angle] * 15.0f + this->slots[0].vecBNow.x;
  this->slots[0].vecBNow.z = g_cosTable[angle] * 15.0f + this->slots[0].vecBNow.z;
  this->slots[0].vecBNow.y = this->slots[0].vecBNow.y + this->slots[0].height[7];

  return true;
}

// OFFSET: 0x00BBF9F0
// FUNCTION: fn_48811
void CEffectPrim::PrimLightSphere() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life > 0) {
      this->slots[index].process++;

      if (this->slots[index].distance < 10.0f) {
        this->slots[index].distance *= 1.02f;
      }

      if (this->slots[index].process > 500) {
        if (this->slots[index].alphaB > 0) {
          this->slots[index].alphaB--;
        }
      }

      this->slots[index].fullDisplayAngle += this->slots[index].maxHeight;

      if (this->slots[index].fullDisplayAngle >= 360) {
        this->slots[index].fullDisplayAngle -= 360;
      }
    }
  }
}

// OFFSET: 0x00BBFC60
// FUNCTION: fn_48775
bool CEffectPrim::PrimMagnum2() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].riseAngle < 0) {
      this->slots[index].riseAngle = 0;
    }

    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }

    if (this->slots[index].process < 9) {
      if (this->slots[index].alphaT == 0) {
        this->slots[index].alphaB += 10;

        if (this->slots[index].alphaB > 80) {
          this->slots[index].alphaB = 80;
        }
      } else {
        this->slots[index].alphaB += 5;

        if (this->slots[index].alphaB > 40) {
          this->slots[index].alphaB = 40;
        }
      }
    } else {
      this->slots[index].alphaB -= 30;

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
        this->slots[index].life = 0;
      }
    }
  }

  return true;
}

// OFFSET: 0x00BBFD20
// FUNCTION: fn_48784
bool CEffectPrim::PrimMapMagicZone() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 1; ++index) {
    if (this->slots[index].height[4] == 14.0f) {
      this->slots[index].rotStart -= 1;

      if (this->slots[index].rotStart < 0) {
        this->slots[index].rotStart += 360;
      }
    } else {
      this->slots[index].rotStart += 1;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }
    }
  }

  if (!this->AnimTexture()) {
    return false;
  }

  return true;
}

// OFFSET: 0x00BC01D0
// FUNCTION: fn_48790
void CEffectPrim::PrimMapPillar() {
  int value;
  int index;
  int middle;
  int step;

  this->placement.position = this->master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;
      ++this->slots[index].rotStart;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].alphaT == 1 && this->slots[index].process > 250) {
        --this->slots[index].alphaB;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      }

      if (this->slots[index].process >= 800) {
        this->slots[index].maxHeight -= 1.0f;

        if (this->slots[index].maxHeight < 0.0f) {
          this->slots[index].maxHeight = 0;
        }
      }

      for (value = 0; value < 21; ++value) {
        if (this->slots[index].process < 200) {
          this->slots[index].height[value] = 0.0f;
        } else if (this->slots[index].process <= 290) {
          this->slots[index].height[value] = g_sinTable[this->slots[index].process - 200] * this->slots[index].maxHeight;
        } else {
          this->slots[index].height[value] = this->slots[index].maxHeight;
        }

        if (this->slots[index].height[value] < 0.0f) {
          this->slots[index].height[value] = 0;
        }
      }
    }
  }
}

// OFFSET: 0x00BC1470
// FUNCTION: fn_48792
void CEffectPrim::PrimRainbow() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life > 0) {
      ++this->slots[index].process;

      if (this->slots[index].process <= 180) {
        ++this->slots[index].alphaB;
        ++this->slots[index].rotStart;
      } else if (this->slots[index].process <= 360) {
        --this->slots[index].alphaB;
        ++this->slots[index].rotStart;
      }

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      } else if (this->slots[index].alphaB >= 250) {
        this->slots[index].alphaB = 250;
      }

      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }
    }
  }
}

// OFFSET: 0x00BC22F0
// FUNCTION: fn_48800
void CEffectPrim::PrimSTIN5() {
  int index;

  for (index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      if (this->slots[index].process > 0) {
        this->slots[index].riseAngle += 30;

        if (this->slots[index].riseAngle >= 360) {
          this->slots[index].riseAngle -= 360;
        }

        if (this->slots[index].process == 1) {
          const float x = this->deltaPos.x - this->placement.position.x;
          const float z = this->deltaPos.z - this->placement.position.z;
          this->Get_Angle(x, z, &this->slots[index].rotStart);
        } else if (this->slots[index].process <= 10) {
          this->slots[index].alphaB += 6;

          if (this->slots[index].alphaB > 60) {
            this->slots[index].alphaB = 60;
          }

          this->slots[index].height[1] *= 1.02f;
        } else {
          this->slots[index].alphaB -= 3;
          this->slots[index].height[1] *= 1.04f;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
            this->slots[index].life = 0;
          }
        }

        this->slots[index].vecBNow.x += this->slots[index].height[1] * g_cosTable[this->slots[index].rotStart];
        this->slots[index].vecBNow.z += this->slots[index].height[1] * g_sinTable[this->slots[index].rotStart];

        if (this->slots[index].process % 3 == 0) {
          for (int trail = 3; trail >= 1; --trail) {
            this->slots[trail].vecBNow = this->slots[trail - 1].vecBNow;
            this->slots[trail].alphaB = static_cast<std::int16_t>(this->slots[trail - 1].alphaB * 0.8f);
            this->slots[trail].riseAngle = this->slots[trail - 1].riseAngle;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BC24C0
// FUNCTION: fn_48799
void CEffectPrim::PrimSTIN() {
  int index;

  for (index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      if (this->slots[index].process > 0) {
        this->slots[index].riseAngle += 30;

        if (this->slots[index].riseAngle >= 360) {
          this->slots[index].riseAngle -= 360;
        }

        if (this->slots[index].process == 1) {
          const float x = this->deltaPos.x - this->placement.position.x;
          const float z = this->deltaPos.z - this->placement.position.z;
          this->Get_Angle(x, z, &this->slots[index].rotStart);
        } else if (this->slots[index].process <= 10) {
          this->slots[index].alphaB += 25;

          if (this->slots[index].alphaB > 250) {
            this->slots[index].alphaB = 250;
          }

          this->slots[index].height[1] *= 1.02f;
        } else {
          this->slots[index].alphaB -= 5;
          this->slots[index].height[1] *= 1.04f;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
            this->slots[index].life = 0;
          }
        }

        this->slots[index].vecBNow.x += this->slots[index].height[1] * g_cosTable[this->slots[index].rotStart];
        this->slots[index].vecBNow.z += this->slots[index].height[1] * g_sinTable[this->slots[index].rotStart];

        if (this->slots[index].process % 3 == 0) {
          for (int trail = 3; trail >= 1; --trail) {
            this->slots[trail].vecBNow = this->slots[trail - 1].vecBNow;
            this->slots[trail].alphaB = static_cast<std::int16_t>(this->slots[trail - 1].alphaB * 0.8f);
            this->slots[trail].riseAngle = this->slots[trail - 1].riseAngle;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BC3250
// FUNCTION: fn_48795
void CEffectPrim::PrimSlash1() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;
    this->slots[index].height[0] += 1.0f;

    if (this->slots[index].height[0] > 10.0f) {
      this->slots[index].alphaB -= 2;

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
        this->slots[index].life = 0;
      }
    }

    if (this->slots[index].flag1[0] == 1) {
      this->slots[index].distance += 1.0f;

      if (this->slots[index].maxHeight < 2.0f) {
        this->slots[index].maxHeight += 0.2f;
      }

      if (this->slots[index].process <= 5) {
        this->slots[index].alphaB += 5;
      }
    } else {
      this->slots[index].distance += 2.0f;

      if (this->slots[index].maxHeight < 4.0f) {
        this->slots[index].maxHeight += 0.4f;
      }

      if (this->slots[index].process <= 7) {
        this->slots[index].alphaB += 5;
      }
    }
  }
}

// OFFSET: 0x00BC3340
// FUNCTION: fn_48798
void CEffectPrim::PrimSoulBreaker2() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    const int process = this->slots[index].process++;

    if (this->slots[index].process <= 0) {
      continue;
    }

    if (process != 0) {
      if (process < 10) {
        this->slots[index].alphaB += 10;
        this->slots[index].height[1] *= 1.02f;
      } else {
        this->slots[index].alphaB -= 5;
        this->slots[index].height[1] *= 1.04f;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
          this->slots[index].life = 0;
        }
      }
    }

    this->slots[index].vecBNow.x += this->slots[index].height[1] * g_cosTable[this->slots[index].rotStart];
    this->slots[index].vecBNow.z += this->slots[index].height[1] * g_sinTable[this->slots[index].rotStart];
  }
}

// OFFSET: 0x00BC3410
// FUNCTION: fn_48797
void CEffectPrim::PrimSoulBreaker() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      const int process = this->slots[index].process++;

      if (this->slots[index].process <= 0) {
        continue;
      }

      if (process == 0) {
        this->Get_Angle(this->deltaPos.x - this->placement.position.x,
          this->deltaPos.z - this->placement.position.z, &this->slots[index].rotStart);

        if (this->slots[index].flag1[1] == 1) {
          int roll = rand() % 11;

          if (roll < 0) {
            roll = 0;
          }

          this->slots[index].rotStart += static_cast<std::int16_t>(roll - 5);
        } else {
          int roll = rand() % 31;

          if (roll < 0) {
            roll = 0;
          }

          this->slots[index].rotStart += static_cast<std::int16_t>(roll - 15);
        }

        if (this->slots[index].rotStart >= 360) {
          this->slots[index].rotStart -= 360;
        }

        if (this->slots[index].rotStart < 0) {
          this->slots[index].rotStart += 360;
        }
      } else if (process < 10) {
        this->slots[index].alphaB += 10;
        this->slots[index].height[1] *= 1.02f;
      } else {
        this->slots[index].alphaB -= 5;
        this->slots[index].height[1] *= 1.04f;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
          this->slots[index].life = 0;
        }
      }

      this->slots[index].vecBNow.x += this->slots[index].height[1] * g_cosTable[this->slots[index].rotStart];
      this->slots[index].vecBNow.z += this->slots[index].height[1] * g_sinTable[this->slots[index].rotStart];
    }
  }
}

// OFFSET: 0x00BC35A0
// FUNCTION: fn_48785
bool CEffectPrim::PrimSoulLinkLight() {
  int index;

  FaceCamera(this->slots);
  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    const int process = this->slots[index].process + 1;
    this->slots[index].process = process;

    if (process <= 0) {
      continue;
    }

    if (process <= 10) {
      this->slots[index].height[13] += 20.0f;
    } else if (process > 170) {
      this->slots[index].height[13] -= 5.0f;

      if (this->slots[index].height[13] < 0.0f) {
        this->slots[index].height[13] = 0.0f;
      }
    }

    float angle = static_cast<float>(process) / 10.0f / 3.0f + this->slots[index].vecTNow.x;
    this->slots[index].vecTNow.x = angle;

    if (angle >= 359.0f) {
      this->slots[index].vecTNow.x = 359.0f;
      angle = 359.0f;
    }

    this->slots[index].vecBPre.x = static_cast<int>(angle) / 6.0f - 30.0f;
    this->slots[index].vecBPre.y = -(g_sinTable[static_cast<int>(angle)] * 20.0f) - 40.0f;
    this->slots[index].vecBPre.z = 0.0f;
  }

  return true;
}

// OFFSET: 0x00BC3B60
// FUNCTION: fn_48781
void CEffectPrim::PrimSphereWind() {
  int index;

  this->placement.position = this->master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;
    this->slots[index].rotStart += this->slots[index].height[1];

    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }
  }
}

// OFFSET: 0x00BC45F0
// FUNCTION: fn_48793
void CEffectPrim::PrimTeleportation2() {
  int sample;
  int index;

  for (index = 0; index < 4; ++index) {
    int angle;

    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;
      this->slots[index].rotStart += 5 - index;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].process > 0) {
        if (this->slots[index].flag1[0] == 0) {
          angle = this->slots[index].process * 2;

          if (angle >= 180) {
            this->slots[index].flag1[0] = 1;
          } else if (angle >= 135) {
            this->slots[index].alphaB--;

            if (this->slots[index].alphaB < 0) {
              this->slots[index].alphaB = 0;
            }
          }

          this->slots[index].maxHeight = this->slots[index].flag1[1] * g_sinTable[angle];
        } else {
          this->slots[index].alphaB -= 10;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        for (sample = 0; sample < 21; ++sample) {
          int limit;
          if (index < 2) {
            angle = (this->slots[index].process + index * 90) % 360;
          } else {
            angle = (this->slots[index].process * 3 + index * 90) % 360;
          }

          limit = sample * 9;

          this->slots[index].height[sample] = this->slots[index].maxHeight;
          this->slots[index].height[sample] += this->slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
        }
      }
    }
  }
}

// OFFSET: 0x00BC4AF0
// FUNCTION: fn_48801
bool CEffectPrim::PrimTripleAttack() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life > 0) {
      this->slots[index].process++;

      if (this->slots[index].process > 0) {
        if (this->slots[index].height[4] == 5.0f) {
          if (this->slots[index].process <= 20) {
            this->slots[index].alphaB += 8;
          } else {
            this->slots[index].alphaB -= 2;

            if (this->slots[index].alphaB < 0) {
              this->slots[index].alphaB = 0;
            }
          }
        } else if (this->slots[index].process <= 5) {
          if (this->slots[index].height[4] == 2.0f) {
            this->slots[index].alphaB += 2;
          } else if (this->slots[index].height[4] == 3.0f) {
            this->slots[index].alphaB += 8;
          } else {
            this->slots[index].alphaB += 8;
          }
        } else {
          if (this->slots[index].height[4] == 2.0f) {
            this->slots[index].alphaB -= 1;
          } else if (this->slots[index].height[4] == 3.0f) {
            this->slots[index].alphaB -= 4;
          } else {
            this->slots[index].alphaB -= 4;
          }

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        this->slots[index].vecTNow.x = this->slots[index].vecBNow.x + this->slots[index].distance * g_cosTable[this->slots[index].rotStart];
        this->slots[index].vecTNow.z = this->slots[index].vecBNow.z + this->slots[index].distance * g_sinTable[this->slots[index].rotStart];
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC4E30
// FUNCTION: fn_48791
void CEffectPrim::PrimWaterFallTicks() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->slots[index].life > 0) {
      ++this->slots[index].process;
    }
  }
}

// OFFSET: 0x00BBE650
// FUNCTION: fn_48884
void CEffectPrim::PrimGIExplosion() {
  this->placement.position = this->master->placement.position;

  int middle = (21 - 1) / 2;
  int step = 90 / middle;

  for (int index = 0; index < 4; index++) {
    if (this->slots[index].life == 1) {
      this->slots[index].process++;

      this->slots[index].rotStart += 4;
      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].process <= 30) {
        this->slots[index].alphaB += 8;
        if (this->slots[index].alphaB > 160) {
          this->slots[index].alphaB = 160;
        }
      }
      this->slots[index].distance -= 0.2f;

      for (int value = 0; value < 21; value++) {
        if (this->slots[index].flag1[value] == 0) {
          int limit = 90 + ((value - middle) * step);

          if (this->slots[index].process <= 90) {
            this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[limit] * g_sinTable[this->slots[index].process];
          }

          if (this->slots[index].height[value] > this->slots[index].maxHeight * g_sinTable[limit]) {
            this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[limit];
            this->slots[index].flag1[value] = 1;
          }

          if (this->slots[index].height[value] < 0) {
            this->slots[index].height[value] = 0;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BB6F10
// FUNCTION: fn_51478
void CEffectPrim::Prim3DLine() {
  this->placement.position.y += 5.0f;
}

// OFFSET: 0x00BB8800
// FUNCTION: fn_51480
void CEffectPrim::Prim3DShineLight() {
  this->orgPos = this->master->placement.position + this->deltaPos2;
  this->speed += this->accel;
  Forward(this->speed3d, this->speed, this->transform.values);
  this->deltaPos += this->speed3d;
  this->placement.position = this->deltaPos + this->orgPos;

  if ((this->pattern & 1u) != 0 && this->stateCnt >= this->chCnt) {
    this->accel = 0;
    this->speed = 0;
  }

  this->ProcessAlpha();
}

// OFFSET: 0x00BB8A40
// FUNCTION: fn_51481
void CEffectPrim::Prim3DSpline() {
  this->orgPos = this->master->placement.position + this->deltaPos2;

  vector3d start;
  vector3d end;

  start.x = this->orgPos.x + (this->radius * ClientSine(static_cast<int>(this->longitude)));
  start.y = this->orgPos.y;
  start.z = this->orgPos.z - (this->radius * ClientCosine(static_cast<int>(this->longitude)));

  end.x = this->orgPos.x + (this->radius * ClientSine(static_cast<int>(this->longitude + this->longSpeed)));
  end.y = this->orgPos.y;
  end.z = this->orgPos.z - (this->radius * ClientCosine(static_cast<int>(this->longitude + this->longSpeed)));

  this->segPos[0].Set(start.x, start.y, start.z);
  this->segPos[1].Set(end.x, end.y + this->heightSpeed, end.z);
  this->segPos[2].Set(start.x, start.y - this->size, start.z);
  this->segPos[3].Set(end.x, end.y + this->heightSpeed - this->size, end.z);

  this->ProcessAlpha();
  this->ShiftSegment();
  this->longitude += this->longSpeed;
  this->deltaPos2.y += this->heightSpeed;
}

// OFFSET: 0x00BBB070
// FUNCTION: fn_51482
bool CEffectPrim::PrimBottomSpr() {
  FollowMaster(*this);

  for (int ec = 0; ec < 1; ++ec) {
    if (this->slots[ec].life == 1) {
      ++this->slots[ec].process;

      if (this->slots[ec].flag1[4] == 1) {
        FollowMaster(*this);
      } else {
        this->placement.position = this->slots[ec].vecBPre;
      }
    }
  }

  if ((this->pattern & 0x20) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->roll = this->render.angle - mode->camera->camera.yaw;
  }

  this->ProcessAlpha();
  this->ShiftSegment();
  return this->AnimMotion() != 0;
}

// OFFSET: 0x00BC1910
// FUNCTION: fn_51483
bool CEffectPrim::PrimSMA2() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      this->slots[index].process += 1;
      this->slots[index].rotStart += index + 3;

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].process >= this->duration - 40) {
        this->slots[index].alphaB -= 5;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      } else if (this->slots[index].process < 40) {
        this->slots[index].alphaB += 5;

        if (this->slots[index].alphaB > 180) {
          this->slots[index].alphaB = 180;
        }
      }

      if (this->deltaPos2.x > 50.0f) {
        if (this->slots[index].alphaB > 200.0f - (this->deltaPos2.x - 50.0f) * 5.0f) {
          this->slots[index].alphaB = static_cast<std::int16_t>(200.0f - (this->deltaPos2.x - 50.0f) * 5.0f);
        }

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      }

      for (int value = 0; value < 21; ++value) {
        if (this->slots[index].flag1[value] == 0) {
          if (this->slots[index].process <= 90) {
            this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[value * 9] * g_sinTable[this->slots[index].process];
          }

          if (this->slots[index].height[value] > this->slots[index].maxHeight * g_sinTable[value * 9]) {
            this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[value * 9];
            this->slots[index].flag1[value] = 1;
          }

          if (this->slots[index].height[value] < 0.0f) {
            this->slots[index].height[value] = 0;
          }
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BAE7D0
// FUNCTION: fn_19769
bool CEffectPrim::OnProcess() {
  if (this->master == nullptr) {
    return false;
  }

  switch (this->count) {
    case PP_2DTEXTURE:
      if (this->slots[0].life < 98 && g_updateTick == 0) {
        return true;
      }
      break;
    case PP_3DCROSSTEXTURE:
      if (this->slots[0].life != 99 && g_updateTick == 0) {
        return true;
      }
      break;
    case PP_3DCASTING:
    case PP_3DAURA:
    case PP_3DAURA_2:
    case PP_GI_1:
    case PP_CHOOKGI:
    case PP_GUMGANG:
    case PP_HEAL:
    case PP_ASURACASTING:
    case PP_DOUBLEGUMGANG:
    case PP_HALFSPHERE:
    case PP_ATTACKENERGY:
    case PP_ATTACKENERGY2:
    case PP_FLOWERCAST:
    case PP_SOULLINK:
    case PP_SOULPARTICLE:
    case PP_DRIFTING_SQUARES:
    case PP_RISING_FAN2:
    case PP_COLOR_PANEL:
    case PP_TWIN_FACING_SQUARES:
    case PP_BREATHING_WAVE:
    case PP_GROUND_ARC_STEP:
    case PP_DRIFTING_SPARKS:
    case PP_DRIFTING_RINGS:
    case PP_RISING_FAN:
    case PP_WAVE_HEIGHTS:
    case PP_SPIRAL_FADE:
    case PP_GROUND_ARC:
    case PP_TWIN_SPIN:
    case PP_GLOW_DISC:
    case PP_WAVE_HEIGHTS_SLOW: {
      this->placement.position = this->master->placement.position;
      if (g_updateTick == 0) {
        return true;
      }
      break;
    }
    default:
      if (g_updateTick == 0) {
        return true;
      }
      break;
  }

  switch (this->count) {
    case PP_2DTEXTURE:
    case PP_2DQUAD:
      if (!this->Move2DPrimitive()) {
        return false;
      }
      break;
    case PP_3DTEXTURE:
    case PP_3DCROSSTEXTURE:
      this->MoveEffectPrimitive();
      break;
    case PP_2DTEXTUREORBIT:
      if (!this->Prim2DTextureOrbit()) {
        return false;
      }
      break;
    case PP_2DFLASH:
      this->Prim2DFlash();
      break;
    case PP_2DCIRCLE:
      this->Prim2DCircle();
      break;
    case PP_3DPARTICLE:
      if (!this->Prim3DParticle()) {
        return false;
      }
      break;
    case PP_3D_SLOT_PARTICLE:
      if (!this->Prim3DSlotParticle()) {
        return false;
      }
      break;
    case PP_3DPARTICLEGRAVITY:
      if (!this->Prim3DParticleGravity()) {
        return false;
      }
      break;
    case PP_3DPARTICLEORBIT:
      if (!this->Prim3DParticleOrbit()) {
        return false;
      }
      break;
    case PP_3DPARTICLESPLINE:
      this->Prim3DParticleSpline();
      break;
    case PP_3DQUADHORN:
      this->AdvanceEffectPrimitive();
      break;
    case PP_3DQUADHORN2:
      this->Prim3DQuadHorn2();
      break;
    case PP_3DCIRCLE:
      this->Prim3DCircle();
      break;
    case PP_3DCYLINDER:
      this->Prim3DCylinder();
      break;
    case PP_3DSPHERE:
      this->Prim3DSphere();
      break;
    case PP_3DCYLINDERHALF:
      this->Prim3DCylinderHalf();
      break;
    case PP_3DFLASH:
      this->Prim3DFlash();
      break;
    case PP_3DSPLINE:
    case PP_3DSPIRAL: {
      this->orgPos = this->master->placement.position + this->deltaPos2;
      SplinePoint start;
      SplinePoint end;
      const int longitude = static_cast<int>(this->longitude);
      start.x = this->orgPos.x + this->radius * ClientSine(longitude);
      start.y = this->orgPos.y;
      start.z = this->orgPos.z - this->radius * ClientCosine(static_cast<int>(this->longitude));
      const int endLongitude = static_cast<int>(this->longitude + this->longSpeed);
      end.x = this->orgPos.x + this->radius * ClientSine(endLongitude);
      end.y = this->orgPos.y;
      end.z = this->orgPos.z - this->radius * ClientCosine(static_cast<int>(this->longitude + this->longSpeed));
      this->segPos[0] = {start.x, start.y, start.z};
      this->segPos[1] = {end.x, end.y + this->heightSpeed, end.z};
      this->segPos[2] = {start.x, start.y - this->size, start.z};
      this->segPos[3] = {end.x, end.y + this->heightSpeed - this->size, end.z};
      this->ProcessAlpha();
      this->ShiftSegment();
      this->longitude = this->longSpeed + this->longitude;
      this->deltaPos2.y += this->heightSpeed;
    } break;
    case PP_3DLINE:
      this->Prim3DLine();
      break;
    case PP_3DPARTICLE_NOMASTER:
      if (!this->Prim3DParticleNoMaster()) {
        return false;
      }
      break;
    case PP_3DTEXTURE_NOMASTER:
      if (!this->Prim3DTextureNoMaster()) {
        return false;
      }
      break;
    case PP_3DCASTING:
      this->UpdateStoneCurse();
      break;
    case PP_GROUND_ARC_STEP:
      this->PrimGI1();
      break;
    case PP_WAVE_HEIGHTS:
      this->PrimWaveHeights();
      break;
    case PP_GROUND_ARC:
      this->PrimGI4();
      break;
    case PP_WAVE_HEIGHTS_SLOW:
      this->PrimWaveHeightsSlow();
      break;
    case PP_3DCASTING_2:
      this->Prim3DCasting2();
      break;
    case PP_3DCASTING_3:
      this->UpdateFireWall();
      break;
    case PP_3DCASTING_4:
      this->Prim3DCasting4();
      break;
    case PP_3DCASTING_5:
      this->Prim3DCasting5();
      break;
    case PP_FLOWERCAST:
      this->PrimFlowerCast();
      break;
    case PP_ACIDDEMON:
      this->PrimAcidDemon();
      break;
    case PP_MAGNUM2:
      if (!this->PrimMagnum2()) {
        return false;
      }
      break;
    case PP_ASURACASTING:
      this->PrimAsuraCasting();
      break;
    case PP_RISING_FAN:
      this->PrimRisingFan();
      break;
    case PP_RISING_FAN2:
      this->PrimRisingFan2();
      break;
    case PP_HITLINE:
      this->PrimHitLine();
      break;
    case PP_HITLINE3:
      this->PrimHitLine3();
      break;
    case PP_STORMKICK:
      this->PrimSpinFade();
      break;
    case PP_ELECTRIC:
      this->PrimElectric();
      break;
    case PP_TRAIL_SHIFT:
      this->PrimTrailShift();
      break;
    case PP_ELECTRIC2:
      this->PrimElectric2();
      break;
    case PP_DRIFTING_RINGS:
      this->PrimDriftingRings();
      break;
    case PP_HEAL:
    case PP_HEAL_LOW:
      this->PrimPulsingColumns();
      break;
    case PP_GUARD:
      this->PrimGuard();
      break;
    case PP_HALFSPHERE:
      this->PrimHalfSphere();
      break;
    case PP_ATTACKENERGY:
      this->PrimAttackEnergy();
      break;
    case PP_ATTACKENERGY2:
      this->PrimAttackEnergy2();
      break;
    case PP_SAINTWING:
      this->PrimSaintWing();
      break;
    case PP_SPHEREWIND:
      this->PrimSphereWind();
      break;
    case PP_SPHEREWIND2:
      this->PrimSphereWind2();
      break;
    case PP_COLORPAPER:
      this->PrimColorPaper();
      break;
    case PP_WIND:
      this->PrimWind();
      break;
    case PP_PORTAL:
      this->PrimRippleRings();
      break;
    case PP_3DAURA:
      this->Prim3DAura();
      break;
    case PP_TWIN_SPIN:
      this->PrimTwinSpin();
      break;
    case PP_MAPMAGICZONE:
      this->PrimMapMagicZone();
      break;
    case PP_GROUNDSHAKE:
      this->PrimGrowFollow();
      break;
    case PP_3DAURA_2:
      this->PrimFloatingMotes();
      break;
    case PP_DRIFTING_SQUARES:
      this->PrimDriftingSquares();
      break;
    case PP_MAPPARTICLE:
      this->PrimMapParticle();
      break;
    case PP_3DAURA_3:
      this->PrimParticleSpread();
      break;
    case PP_SOULPARTICLE:
      this->PrimSoulParticle();
      break;
    case PP_WANDERING_FLAMES:
      this->PrimWanderingFlames();
      break;
    case PP_WANDERING_FLAMES2:
      this->PrimWanderingFlames2();
      break;
    case PP_ORBIT_FADE:
      this->PrimOrbitFade();
      break;
    case PP_SOULLINK:
      this->PrimSoulLinkLight();
      break;
    case PP_SPIRAL_FADE:
      this->PrimSpiralFade();
      break;
    case PP_PEONGUP:
      this->PrimPeongUp();
      break;
    case PP_PEONG:
      this->PrimPeong();
      break;
    case PP_FALLING_PETALS:
      this->PrimFallingPetals();
      break;
    case PP_FALLING_PETALS2:
      this->PrimFallingPetals2();
      break;
    case PP_GI_1:
      this->PrimGI1Heights();
      break;
    case PP_GI_2:
      this->PrimWaveSpin();
      break;
    case PP_GI_3:
      this->PrimGI3();
      break;
    case PP_GI_4:
      this->PrimGI4Heights();
      break;
    case PP_GI_5:
      this->PrimGI5();
      break;
    case PP_GROUND_RING:
      this->PrimGroundRing();
      break;
    case PP_BREATHING_WAVE:
      this->PrimBreathingWave();
      break;
    case PP_MAPPILLAR:
      this->PrimMapPillar();
      break;
    case PP_HEIGHT_RAMP:
      this->PrimHeightRamp();
      break;
    case PP_FOREST:
      this->PrimForest();
      break;
    case PP_BOBBING:
      this->PrimBobbing();
      break;
    case PP_WATERFALL:
      this->PrimWaterFallTicks();
      break;
    case PP_WATERFALL_PANELS:
      this->PrimWaterFall();
      break;
    case PP_RAINBOW:
      this->PrimRainbow();
      break;
    case PP_TELEPORTATION2:
      this->PrimTeleportation2();
      break;
    case PP_GRANDCROSS2:
      this->PrimGrandCross2();
      break;
    case PP_SLASH1:
      this->PrimSlash1();
      break;
    case PP_RECT_UP:
      this->PrimPulseRing();
      break;
    case PP_COLOR_PANEL:
      this->PrimColorPanel();
      break;
    case PP_RECT_UP2:
      this->PrimFadingColumns();
      break;
    case PP_INTIMIDATE:
      this->PrimIntimidate();
      break;
    case PP_TEIHIT1:
      this->PrimExpandPulse();
      break;
    case PP_SOULBREAKER:
      this->PrimSoulBreaker();
      break;
    case PP_SOULBREAKER2:
      this->PrimSoulBreaker2();
      break;
    case PP_STIN:
      this->PrimSTIN();
      break;
    case PP_STIN2:
      this->PrimSTIN3();
      break;
    case PP_STIN4:
      this->PrimSTIN4();
      break;
    case PP_STIN5:
      this->PrimSTIN5();
      break;
    case PP_SMA:
      this->PrimSMA();
      break;
    case PP_SMA2: {
      for (int index = 0; index < 4; ++index) {
        if (this->slots[index].life == 1) {
          this->slots[index].process += 1;
          this->slots[index].rotStart += index + 3;

          if (this->slots[index].rotStart >= 360) {
            this->slots[index].rotStart -= 360;
          }

          if (this->slots[index].process >= this->duration - 40) {
            this->slots[index].alphaB -= 5;

            if (this->slots[index].alphaB < 0) {
              this->slots[index].alphaB = 0;
            }
          } else if (this->slots[index].process < 40) {
            this->slots[index].alphaB += 5;

            if (this->slots[index].alphaB > 180) {
              this->slots[index].alphaB = 180;
            }
          }

          if (this->deltaPos2.x > 50.0f) {
            if (this->slots[index].alphaB > 200.0f - (this->deltaPos2.x - 50.0f) * 5.0f) {
              this->slots[index].alphaB = static_cast<std::int16_t>(200.0f - (this->deltaPos2.x - 50.0f) * 5.0f);
            }

            if (this->slots[index].alphaB < 0) {
              this->slots[index].alphaB = 0;
            }
          }

          for (int value = 0; value < 21; ++value) {
            if (this->slots[index].flag1[value] == 0) {
              if (this->slots[index].process <= 90) {
                this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[value * 9] * g_sinTable[this->slots[index].process];
              }

              if (this->slots[index].height[value] > this->slots[index].maxHeight * g_sinTable[value * 9]) {
                this->slots[index].height[value] = this->slots[index].maxHeight * g_sinTable[value * 9];
                this->slots[index].flag1[value] = 1;
              }

              if (this->slots[index].height[value] < 0.0f) {
                this->slots[index].height[value] = 0;
              }
            }
          }
        }
      }
    } break;
    case PP_CHOOKGI:
      if (!this->PrimDriftingOrbs()) {
        return false;
      }
      break;
    case PP_TWIN_FACING_SQUARES:
      if (!this->PrimCHOOKGI()) {
        return false;
      }
      break;
    case PP_DRIFTING_SPARKS:
      if (!this->PrimDriftingSparks()) {
        return false;
      }
      break;
    case PP_LINELINK:
      this->PrimLineLink();
      break;
    case PP_TRIPLEATTACK:
      this->PrimTripleAttack();
      break;
    case PP_CLOUD:
      this->PrimFieldFireflies();
      break;
    case PP_TWILIGHT:
      this->PrimTwilight();
      break;
    case PP_POKJUK:
      this->PrimPokJuk();
      break;
    case PP_GUMGANG:
    case PP_DOUBLEGUMGANG:
      this->PrimFloatingBubbles();
      break;
    case PP_LANDPROTECTOR:
      this->PrimLandProtector();
      break;
    case PP_TEXTURE_SPIN:
      this->PrimTextureSpin();
      break;
    case PP_GROUND_SQUARE_BLEND:
      this->FollowMasterAndTickSlots2();
      break;
    case PP_HERMODE:
      this->PrimHermode();
      break;
    case PP_FOOT:
      this->PrimFoot();
      break;
    case PP_SAKURA:
      this->PrimSakura();
      break;
    case PP_KOUENKA:
      this->PrimKouenka();
      break;
    case PP_CHIMTO:
      this->PrimChimTo();
      break;
    case PP_GHOST:
      this->PrimGhost();
      break;
    case PP_WANDERING_SLOTS:
      this->PrimWanderingSlots();
      break;
    case PP_SEGMENT_SPRITE_GLOW:
      this->PrimFadeAlpha();
      break;
    case PP_GROUND_SPRITE:
      this->FollowMasterAndAdvance();
      break;
    case PP_SUPERANGEL:
      this->PrimSuperAngel();
      break;
    case PP_LIGHTSPHERE:
      this->PrimLightSphere();
      break;
    case PP_SHIELDBOOMERANG:
      this->PrimShieldBoomerang();
      break;
    case PP_SHIELDBOOMERANG3:
      this->PrimShieldBoomerang3();
      break;
    case PP_TANJI2:
      this->PrimTanji2();
      break;
    case PP_PRESSURE:
      this->PrimBubbleSwirl();
      break;
    case PP_BUBBLE_DROP:
      this->PrimBubbleDrop();
      break;
    case PP_BASH3D:
      this->PrimBash3D();
      break;
    case PP_SPIRAL_COLLAPSE:
      this->PrimSpiralCollapse();
      break;
    case PP_FAN_SLICE:
      this->FollowMasterAndTickSlots();
      break;
    case PP_FAN_WEDGE:
      this->PrimTextureFrames();
      break;
    case PP_FRAME_SCROLL:
      this->PrimFrameScroll();
      break;
    case PP_CURVED_FAN_TRAIL:
      this->PrimScrollTexture();
      break;
    case PP_FOLDING_RIBBON:
      this->PrimFramePhase();
      break;
    case PP_FIRSTAID:
      this->PrimFirstAid();
      break;
    case PP_AIRTEXTURE:
      this->PrimAirTexture();
      break;
    case PP_THROWITEM:
      this->PrimThrowItem();
      break;
    case PP_CHEMICALPROTECTION:
      this->PrimChemical();
      break;
    case PP_CHEMICAL2:
      this->PrimChemical2();
      break;
    case PP_CHEMICAL3:
      this->PrimChemical3();
      break;
    case PP_BLADE_FINS:
      this->PrimFlashFade();
      break;
    case PP_GROUNDSAMPLE:
      this->PrimGroundSample();
      break;
    case PP_GI_EXPLOSION:
      this->PrimGIExplosion();
      break;
    case PP_CALLZONE:
      this->PrimCallZone();
      break;
    case PP_BLIND:
      this->PrimFadeInFollow();
      break;
    case PP_POISON:
    case PP_COLORED_FLASH:
      this->PrimPoison();
      break;
    case PP_TEIHIT2:
      this->PrimTeiHit2();
      break;
    case PP_PARTICLE_UP:
      this->PrimParticleUp();
      break;
    case PP_RANDOM_SPIN:
      this->PrimRandomSpin();
      break;
    case PP_BOTTOM:
      this->PrimBottom();
      break;
    case PP_HOVER_FOLLOW:
      this->PrimHoverFollow();
      break;
    case PP_EFFECTTEXTURE:
      this->PrimAuraGlow();
      break;
    case PP_GLOW_FOLLOW:
      this->PrimGlowFollow();
      break;
    case PP_EFFECTTEXTURE2:
      this->PrimEffectTexture2();
      break;
    case PP_RISE_FOLLOW:
      this->PrimRiseFollow();
      break;
    case PP_EFFECTTEXTURE_ANI:
      this->PrimEffectTexture_Ani();
      break;
    case PP_FRAME_FADE:
      this->PrimFrameFade();
      break;
    case PP_ANIMATED_FLASH:
      this->PrimAnimatedFlash();
      break;
    case PP_BLADE_TRAIL:
      this->PrimBladeTrail();
      break;
    case PP_BOTTOM2:
      this->PrimBottom2();
      break;
    case PP_BOTTOMOUT:
      this->PrimBottomOut();
      break;
    case PP_BOTTOMSPR: {
      EffectPrimitiveSlot& slot = this->slots[0];
      const vector3d& masterPosition = this->master->placement.position;
      this->placement.position = masterPosition;

      if (slot.life == 1) {
        ++slot.process;

        if (slot.flag1[4] == 1) {
          this->placement.position = masterPosition;
        } else {
          this->placement.position = slot.vecBPre;
        }
      }

      if ((this->pattern & 0x20) != 0) {
        CGameMode* mode = g_modeMgr.GetGameMode();
        this->roll = this->render.angle - mode->camera->camera.yaw;
      }

      this->ProcessAlpha();
      this->ShiftSegment();
      this->AnimMotion();
    } break;
    case PP_GLOW_DISC:
      this->PrimGlowDisc();
      break;
    default: {
      char text[128];
      std::sprintf(text, "Illegal Effect PrimitiveId %d", this->count);
      ShowErrorDialog(text, 0);
    } break;
    case PP_3DSHINELIGHT:
      break;
  }

  ++this->stateCnt;

  if (this->stateCnt > this->duration) {
    return false;
  }

  return true;
}
