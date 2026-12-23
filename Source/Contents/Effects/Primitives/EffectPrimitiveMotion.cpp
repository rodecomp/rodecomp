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
#include "Utility/Math/ScalarConversion.h"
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
  this->state.orgPos = {
    this->state.master->placement.position.x + this->state.deltaPos2.x, this->state.master->placement.position.y + this->state.deltaPos2.y,
    this->state.master->placement.position.z + this->state.deltaPos2.z
  };

  if (this->state.changePoint == this->state.stateCnt) {
    this->state.changePointReached = 1;

    if (this->state.changeWidthSpeed != 0.0001f) {
      this->state.widthSpeed = this->state.changeWidthSpeed;
    }

    if (this->state.changeHeightSpeed != 0.0001f) {
      this->state.heightSpeed = this->state.changeHeightSpeed;
    }

    if (this->state.changeSpeed != 0.0001f) {
      this->state.speed = this->state.changeSpeed;
    }

    if (this->state.changeWidthAccel != 0.0001f) {
      this->state.widthAccel = this->state.changeWidthAccel;
    }

    if (this->state.changeHeightAccel != 0.0001f) {
      this->state.heightAccel = this->state.changeHeightAccel;
    }

    if (this->state.changeAccel != 0.0001f) {
      this->state.accel = this->state.changeAccel;
    }

    if (this->state.changeSpeed3d.x != 0.0001f) {
      this->state.speed3d.x = this->state.changeSpeed3d.x;
    }

    if (this->state.changeSpeed3d.y != 0.0001f) {
      this->state.speed3d.y = this->state.changeSpeed3d.y;
    }

    if (this->state.changeSpeed3d.z != 0.0001f) {
      this->state.speed3d.z = this->state.changeSpeed3d.z;
    }

    this->state.changeWidthSpeed = 0.0001f;
    this->state.changeHeightSpeed = 0.0001f;
    this->state.changeSpeed = 0.0001f;
    this->state.changeWidthAccel = 0.0001f;
    this->state.changeHeightAccel = 0.0001f;
    this->state.changeAccel = 0.0001f;
    this->state.changeSpeed3d = {0.0001f, 0.0001f, 0.0001f};
    this->state.changeAccel3d = {0.0001f, 0.0001f, 0.0001f};
  }

  const vector3d& accel3d = this->state.deltaPosAccel;
  this->state.speed3d += accel3d;
  this->state.widthSpeed += this->state.widthAccel;
  this->state.heightSpeed += this->state.heightAccel;
  this->state.longSpeed += this->state.longAccel;
  this->state.latiSpeed += this->state.latiAccel;
  this->state.speed += this->state.accel;

  if ((this->state.pattern & 0x400u) != 0) {
    this->state.speed3d = {0.0f, 0.0f, 0.0f};
    Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
    this->state.deltaPos += this->state.speed3d;
  } else if ((this->state.pattern & 0x100u) != 0) {
    this->state.deltaPos += this->state.speed3d;
  } else {
    Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
    this->state.deltaPos += this->state.speed3d;
  }

  if ((this->state.pattern & 0x400u) != 0) {
    if (g_masterReachDistance >= this->CalcDist(this->state.master->deltaPos.x, this->state.master->deltaPos.z)) {
      this->state.masterReached = 1;
      return false;
    }

    this->state.longitude = this->render.angle;
  }

  this->placement.position = this->state.orgPos + this->state.deltaPos;
  this->state.widthSize += this->state.widthSpeed;
  this->state.heightSize += this->state.heightSpeed;
  this->state.longitude += this->state.longSpeed;
  this->state.latitude += this->state.latiSpeed;

  if (this->state.heightSize > this->state.maxHeightSize) {
    this->state.heightAccel = 0;
    this->state.heightSpeed = 0;
  }

  struct matrix& matrix = this->state.rotTransform;
  float yaw;

  if ((this->state.pattern & 0x200u) != 0) {
    matrix.MakeZRotation(g_modeMgr.GetGameMode()->camera->camera.pitch);
    yaw = this->render.angle;
  } else {
    if ((this->state.pattern & 0x40u) != 0) {
      CGameMode* const mode = g_modeMgr.GetGameMode();
      this->state.longitude = mode->camera->camera.yaw + g_cameraYawOffset;
      this->state.roll = mode->camera->camera.pitch;
      matrix.MakeXRotation(GetRadian(static_cast<int>(this->state.latitude)));
      matrix.AppendZRotation(GetRadian(static_cast<int>(this->state.roll)));
    } else {
      matrix.MakeZRotation(GetRadian(static_cast<int>(this->state.roll)));
      matrix.AppendXRotation(GetRadian(static_cast<int>(this->state.latitude)));
    }

    yaw = this->state.longitude;
  }

  const float radian = GetRadian(static_cast<int>(yaw));
  matrix.AppendYRotation(radian);

  if ((this->state.pattern & 2u) != 0) {
    this->state.v1 = this->state.chCnt / 10.0f;
    this->state.v2 = this->state.v1 + 1.0f;

    if (++this->state.chCnt == 10) {
      this->state.chCnt = 0;
    }
  }

  if ((this->state.pattern & 0x10u) != 0) {
    this->state.master->deltaPos = this->state.deltaPos2 + this->state.deltaPos;
  }

  if ((this->state.pattern & 4u) != 0 && this->placement.position.y > g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z)) {
    this->state.pattern &= ~4u;
    this->state.stateCnt = this->state.duration - 25;
    this->state.speed = 0;
    this->state.master->flag = 1;
  }

  const int frame = this->state.stateCnt;

  if ((this->state.pattern & 0x20u) != 0 && frame % static_cast<int>(this->state.type) == 0) {
    this->state.heightSpeed *= -1.0f;
  }

  if ((this->state.pattern & 0x800u) != 0 && (this->state.red == 254 || this->state.blue == 254 || this->state.green == 254)) {
    if (this->state.RGBCycleDelay != 0) {
      ++this->state.RGBCycleCnt;
    }

    if (this->state.RGBCycleDelay == this->state.RGBCycleCnt) {
      this->state.red += this->state.redSpeed;
      this->state.green += this->state.greenSpeed;
      this->state.blue += this->state.blueSpeed;
      this->state.RGBCycleCnt = 0;
    }
  } else {
    this->state.red += this->state.redSpeed;
    this->state.green += this->state.greenSpeed;
    this->state.blue += this->state.blueSpeed;
  }

  if ((this->state.pattern & 0x800u) != 0) {
    if (this->state.red > 254) {
      this->state.red = 0;
    } else if (this->state.red < 0) {
      this->state.red = 254;
    }

    if (this->state.green > 254) {
      this->state.green = 0;
    } else if (this->state.green < 0) {
      this->state.green = 254;
    }

    if (this->state.blue > 254) {
      this->state.blue = 0;
    } else if (this->state.blue < 0) {
      this->state.blue = 254;
    }
  } else {
    if (this->state.red > 255) {
      this->state.red = 0;
    } else if (this->state.red < 0) {
      this->state.red = 255;
    }

    if (this->state.green > 255) {
      this->state.green = 255;
    } else if (this->state.green < 0) {
      this->state.green = 0;
    }

    if (this->state.blue > 255) {
      this->state.blue = 255;
    } else if (this->state.blue < 0) {
      this->state.blue = 0;
    }
  }

  this->ProcessAlpha();

  if (this->state.stateCnt % this->state.animSpeed == 0) {
    const int next = this->render.curMotion + 1;
    this->render.curMotion = next;

    if (this->state.repeatAnim == 0) {
      if (next == this->state.totalTexture) {
        return false;
      }
    } else {
      this->render.curMotion = next % this->state.totalTexture;
    }
  }

  return true;
}

// OFFSET: 0x00BB6180
// FUNCTION: fn_19773
bool CEffectPrim::Prim3DCasting4() {
  this->placement.position = this->state.master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;

      this->state.slots[index].distance -= 0.05f;
      if (this->state.slots[index].distance <= 0.0f) {
        this->state.slots[index].distance = 10.0f;
        this->state.slots[index].alphaB = 0;
      }

      this->state.slots[index].riseAngle = static_cast<std::int16_t>(90.0f - this->state.slots[index].distance * 9.0f);
      this->state.slots[index].maxHeight = this->state.slots[index].distance;

      if (this->state.slots[index].process >= this->state.duration - 40) {
        this->state.slots[index].alphaB -= 3;
        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }
      } else if (this->state.slots[index].alphaB < 70) {
        this->state.slots[index].alphaB += 1;
      }

      for (int i = 0; i < 21; ++i) {
        if (this->state.slots[index].flag1[i] == 0) {
          this->state.slots[index].height[i] = this->state.slots[index].maxHeight;

          if (this->state.slots[index].height[i] < 0.0f) {
            this->state.slots[index].height[i] = 0.0f;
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
  this->placement.position = this->state.master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process++;

      this->state.slots[index].distance += 0.1f;

      if (this->state.slots[index].distance >= 13.0f) {
        this->state.slots[index].distance = 3.0f;
        this->state.slots[index].alphaB = 0;
        if (this->state.slots[index].process > 50) {
          this->state.slots[index].life = 0;
        }
      }
      this->state.slots[index].maxHeight = this->state.slots[index].distance - 3.0f;
      if (this->state.slots[index].maxHeight > 5.0f) {
        this->state.slots[index].maxHeight = 10.0f - this->state.slots[index].maxHeight;
        if (this->state.slots[index].alphaB > 0) {
          this->state.slots[index].alphaB -= 2;
        }
      } else {
        this->state.slots[index].alphaB += 2;
      }

      this->state.slots[index].maxHeight *= 2.0f;

      this->state.slots[index].riseAngle = static_cast<std::int16_t>(90.0f - (this->state.slots[index].distance - 3.0f) * 5.0f);

      for (int i = 0; i < 21; ++i) {
        if (this->state.slots[index].flag1[i] == 0) {
          this->state.slots[index].height[i] = this->state.slots[index].maxHeight;

          if (this->state.slots[index].height[i] < 0.0f) {
            this->state.slots[index].height[i] = 0.0f;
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
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

  this->state.speed += this->state.accel;
  this->state.heightSpeed += this->state.heightAccel;
  this->state.outerSpeed += this->state.outerAccel;
  this->state.innerSpeed += this->state.innerAccel;
  this->state.longSpeed += this->state.longAccel;
  this->state.latiSpeed += this->state.latiAccel;
  this->state.longitude += this->state.longSpeed;
  this->state.latitude += this->state.latiSpeed;

  this->state.transform.MakeXRotation(GetRadian(static_cast<int>(this->state.latitude)));
  this->state.transform.AppendYRotation(GetRadian(static_cast<int>(this->state.longitude)));

  Upward(this->state.speed3d, this->state.speed, this->state.transform.values);
  this->state.deltaPos += this->state.speed3d;

  this->placement.position = this->state.orgPos + this->state.deltaPos;

  this->state.longitude += this->state.longSpeed;
  this->state.outerSize += this->state.outerSpeed;
  this->state.innerSize += this->state.innerSpeed;
  this->state.heightSize += this->state.heightSpeed;

  if (this->state.heightSize > this->state.maxHeightSize) {
    this->state.heightSize = this->state.maxHeightSize;
  }

  if ((this->state.pattern & 1u) != 0) {
    if (this->state.stateCnt == this->state.fadeOutCnt) {
      this->state.outerSpeed = -(this->state.outerSize / static_cast<float>(this->state.duration - this->state.stateCnt + 1));
    }
  }

  this->ProcessAlpha();

  if (this->state.stateCnt % this->state.animSpeed == 0) {
    const int total = this->state.totalTexture;
    ++this->render.curMotion;

    if (this->state.repeatAnim == 0) {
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
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

  this->state.speed += this->state.accel;
  this->state.outerSpeed += this->state.outerAccel;
  this->state.innerSpeed += this->state.innerAccel;
  this->state.heightSpeed += this->state.heightAccel;

  this->state.transform.MakeXRotation(GetRadian(static_cast<int>(this->state.latitude)));
  this->state.transform.AppendYRotation(GetRadian(static_cast<int>(this->state.longitude)));

  Upward(this->state.speed3d, this->state.speed, this->state.transform.values);
  this->state.deltaPos += this->state.speed3d;

  this->placement.position = this->state.orgPos + this->state.deltaPos;

  this->state.longitude += this->state.longSpeed;
  this->state.outerSize += this->state.outerSpeed;
  this->state.innerSize += this->state.innerSpeed;
  this->state.heightSize += this->state.heightSpeed;

  if (this->state.heightSize > this->state.maxHeightSize) {
    this->state.heightSize = this->state.maxHeightSize;
  }

  if ((this->state.pattern & 1u) != 0) {
    if (this->state.stateCnt == this->state.fadeOutCnt) {
      this->state.outerSpeed = -(this->state.outerSize / static_cast<float>(this->state.duration - this->state.stateCnt + 1));
    }
  }

  this->ProcessAlpha();

  if (this->state.stateCnt % this->state.animSpeed == 0) {
    const int total = this->state.totalTexture;
    ++this->render.curMotion;

    if (this->state.repeatAnim == 0) {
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
  this->state.orgPos = {
    this->state.master->placement.position.x + this->state.deltaPos2.x, this->state.master->placement.position.y + this->state.deltaPos2.y,
    this->state.master->placement.position.z + this->state.deltaPos2.z
  };

  if (this->state.stateCnt == this->state.changePoint) {
    this->state.speed = this->state.changeSpeed;
    this->state.accel = this->state.changeAccel;
  }

  this->state.speed = this->state.accel + this->state.speed;
  Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
  this->state.deltaPos += this->state.speed3d;
  this->placement.position = this->state.deltaPos + this->state.orgPos;

  if ((this->state.pattern & 1u) != 0 && this->state.stateCnt == this->state.chCnt) {
    this->state.accel = 0;
    this->state.speed = 0;
  }

  if ((this->state.pattern & 2u) != 0) {
    if (this->state.stateCnt == this->state.duration - 30) {
      this->state.speed = this->state.changeSpeed3d.y;
      this->state.accel = this->state.changeAccel3d.y;
    }
  } else {
    this->ProcessAlpha();
  }
}

// OFFSET: 0x00BAE3A0
// FUNCTION: fn_19764
unsigned char CEffectPrim::AnimMotion() {
  CActRes* action = this->GetActRes();

  if (this->state.stateCnt % this->state.animSpeed != 0) {
    return true;
  }

  const unsigned animation = static_cast<unsigned>(this->render.previousAnimation);
  ++this->render.curMotion;

  if (this->state.repeatAnim == 0) {
    if ((this->state.pattern & 0x800u) != 0) {
      const unsigned frameCount = action->FrameCount(animation);
      if (this->render.curMotion == frameCount) {
        --this->render.curMotion;
      }
    } else if (this->render.curMotion == action->FrameCount(animation)) {
      return false;
    }
  } else {
    this->render.curMotion %= static_cast<int>(action->FrameCount(animation));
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

  this->placement.position = this->state.master->placement.position;

  middle = (21 - 1) / 2;
  m2 = 90 / middle;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.size == 3.0f && ec < 3) {
      ec = 3;
    }
    if (this->state.slots[ec].life == 1) {
      this->state.slots[ec].process += 1;

      if (ec < 3) {
        this->state.slots[ec].rotStart += ec + 3;
      }

      if (this->state.slots[ec].rotStart >= 360) {
        this->state.slots[ec].rotStart -= 360;
      }

      if (this->state.slots[ec].process >= this->state.duration - 40) {
        if (ec < 3) {
          this->state.slots[ec].alphaB -= 5;
          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
          }
        } else {
          this->state.slots[ec].alphaB -= 3;
          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
          }
        }
      } else if (this->state.slots[ec].process < 20) {
        if (ec == 3) {
          this->state.slots[ec].alphaB += 8;
          if (this->state.slots[ec].alphaB > 100) {
            this->state.slots[ec].alphaB = 100;
          }
        } else {
          this->state.slots[ec].alphaB += 10;
          if (this->state.slots[ec].alphaB > 180) {
            this->state.slots[ec].alphaB = 180;
          }
        }
      }

      if (ec < 3) {
        for (i = 0; i < 21; i++) {
          int sinLimit;

          if (this->state.slots[ec].flag1[i] == 0) {
            sinLimit = 90 + (i - middle) * m2;

            if (this->state.slots[ec].process <= 90) {
              this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->state.slots[ec].process];
            }

            if (this->state.slots[ec].height[i] > this->state.slots[ec].maxHeight * g_sinTable[sinLimit]) {
              this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight * g_sinTable[sinLimit];
              this->state.slots[ec].flag1[i] = 1;
            }

            if (this->state.slots[ec].height[i] < 0) {
              this->state.slots[ec].height[i] = 0;
            }
          }
        }
      } else {
        for (i = 0; i < 21; i++) {
          int sinLimit;

          if (this->state.slots[ec].flag1[i] == 0) {
            sinLimit = 90 + (i - middle) * m2;

            if (this->state.slots[ec].process <= 90) {
              this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->state.slots[ec].process];
            } else {
              this->state.slots[ec].flag1[i] = 1;
            }

            if (this->state.slots[ec].height[i] > this->state.slots[ec].maxHeight * g_sinTable[sinLimit]) {
              this->state.slots[ec].flag1[i] = 1;
            }

            if (this->state.slots[ec].height[i] < 0) {
              this->state.slots[ec].height[i] = 0;
            }
          } else {
            int pr;

            pr = this->state.slots[ec].process % 360;

            sinLimit = 90 + (i - middle) * m2;

            this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight * g_sinTable[sinLimit] * 0.55f;
            this->state.slots[ec].height[i] += this->state.slots[ec].maxHeight * g_sinTable[sinLimit] * 0.45f * g_sinTable[pr];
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

  this->placement.position = this->state.master->placement.position;

  middle = (21 - 1) / 2;
  m2 = 90 / middle;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.size == 3.0f && ec < 3) {
      ec = 3;
    }

    if (this->state.slots[ec].life == 1) {
      this->state.slots[ec].process += 1;

      if (ec < 3) {
        this->state.slots[ec].rotStart += ec + 3;
      }

      if (this->state.slots[ec].rotStart >= 360) {
        this->state.slots[ec].rotStart -= 360;
      }

      if (this->state.slots[ec].process >= this->state.duration - 40) {
        if (ec < 3) {
          this->state.slots[ec].alphaB -= 5;
          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
          }
        } else {
          this->state.slots[ec].alphaB -= 2;
          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
          }
        }
      } else if (this->state.slots[ec].process < 20) {
        if (this->state.slots[ec].alphaT != 1) {
          if (ec == 3) {
            this->state.slots[ec].alphaB += 8;
            if (this->state.slots[ec].alphaB > 60) {
              this->state.slots[ec].alphaB = 60;
            }
          } else {
            this->state.slots[ec].alphaB += 10;
            if (this->state.slots[ec].alphaB > 180) {
              this->state.slots[ec].alphaB = 180;
            }
          }
        }
      }

      for (i = 0; i < 21; i++) {
        int sinLimit;

        if (this->state.slots[ec].flag1[i] == 0) {
          sinLimit = 90 + (i - middle) * m2;

          if (this->state.slots[ec].process <= 90) {
            this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->state.slots[ec].process];
          }

          if (this->state.slots[ec].height[i] > this->state.slots[ec].maxHeight * g_sinTable[sinLimit]) {
            this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight * g_sinTable[sinLimit];
            this->state.slots[ec].flag1[i] = 1;
          }

          if (this->state.slots[ec].height[i] < 0) {
            this->state.slots[ec].height[i] = 0;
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
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

  if (this->state.changePoint == this->state.stateCnt) {
    this->state.radiusAccel = this->state.changeAccel;
    this->state.radiusSpeed = this->state.changeSpeed;
  }

  this->state.speed += this->state.accel;
  this->state.longSpeed += this->state.longAccel;
  this->state.radiusSpeed += this->state.radiusAccel;
  this->state.innerSpeed += this->state.innerAccel;
  this->state.longitude += this->state.longSpeed;
  this->state.radius += this->state.radiusSpeed;
  this->state.innerSize += this->state.innerSpeed;

  this->state.transform.MakeXRotation(GetRadian(static_cast<int>(this->state.latitude)));
  this->state.transform.AppendYRotation(GetRadian(static_cast<int>(this->state.longitude)));

  Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
  this->state.deltaPos += this->state.speed3d;
  this->placement.position = this->state.orgPos + this->state.deltaPos;

  if ((this->state.pattern & 1u) != 0 || this->state.radius < this->state.innerSize) {
    this->state.size = this->state.radius;
  } else {
    this->state.size = this->state.innerSize;
  }

  this->ProcessAlpha();
  this->ShiftSegment();
}

// OFFSET: 0x00BBAB10
// FUNCTION: fn_19790
void CEffectPrim::PrimBottom2() {
  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].height[0] == static_cast<float>(COLOR_PLANE_PALE_RED_ALPHA_BLEND)) {
        this->state.slots[ec].fullDisplayAngle += 4;

        if (this->state.slots[ec].fullDisplayAngle >= 360) {
          this->state.slots[ec].fullDisplayAngle -= 360;
        }

        this->state.slots[ec].maxHeight = 20.0f + 10.0f * g_sinTable[this->state.slots[ec].fullDisplayAngle];
      } else {
        this->state.slots[ec].fullDisplayAngle += 2;

        if (this->state.slots[ec].fullDisplayAngle >= 360) {
          this->state.slots[ec].fullDisplayAngle -= 360;
        }

        this->state.slots[ec].maxHeight = 20.0f + 10.0f * g_sinTable[this->state.slots[ec].fullDisplayAngle];
      }
    }
  }
}

// OFFSET: 0x00BBABC0
// FUNCTION: fn_19791
void CEffectPrim::PrimBottom() {
  int i;

  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].process % 6 == 0) {
        for (i = 3; i > 0; --i) {
          if (this->state.slots[i].life > 0) {
            this->state.slots[i].fullDisplayAngle = this->state.slots[i - 1].fullDisplayAngle;
            this->state.slots[i].distance = this->state.slots[i - 1].distance + 0.5f;
            this->state.slots[i].height[8] = this->state.slots[i - 1].height[8];
            this->state.slots[i].alphaB = this->state.slots[i - 1].alphaB - 50;

            if (this->state.slots[i].alphaB < 0) {
              this->state.slots[i].alphaB = 0;
            }

            this->state.slots[i].vecBNow = this->state.slots[i - 1].vecBNow;
            this->state.slots[i].fullDisplayAngle = this->state.slots[i - 1].fullDisplayAngle;
            this->state.slots[i].flag1[0] = this->state.slots[i - 1].flag1[0];
            this->state.slots[i].flag1[2] = FIELD_PANEL_REVERSED_BLUE;
            this->state.slots[i].height[7] = 0;
          }
        }
      }

      this->state.slots[ec].height[8] += 5.0f;

      if (this->state.slots[ec].height[8] >= 360.0f) {
        this->state.slots[ec].height[8] -= 360.0f;
      }

      this->state.slots[ec].rotStart += 1;

      if (this->state.slots[ec].rotStart >= 360) {
        this->state.slots[ec].rotStart -= 360;
      }

      this->state.slots[ec].vecBNow.x = this->placement.position.x;
      this->state.slots[ec].vecBNow.z = this->placement.position.z;
      this->state.slots[ec].vecBPre.y = this->placement.position.y - 6.0f;
      this->state.slots[ec].vecBNow.y = this->state.slots[ec].vecBPre.y + 3.0f * g_sinTable[this->state.slots[ec].rotStart];

      if (this->state.slots[ec].flag1[2] == FIELD_PANEL_REVERSED_WHITE) {
        this->state.slots[ec].fullDisplayAngle += 10;

        if (this->state.slots[ec].fullDisplayAngle >= 360) {
          this->state.slots[ec].fullDisplayAngle -= 360;
        }
      }
    }
  }
}

// OFFSET: 0x00BBAF30
// FUNCTION: fn_19792
void CEffectPrim::PrimBottomOut() {
  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process <= 10) {
      this->state.slots[index].alphaB += 25;
    } else {
      this->state.slots[index].alphaB -= 5;

      if (this->state.slots[index].alphaB <= 0) {
        this->state.slots[index].alphaB = 0;
        this->state.slots[index].process = 0;
        if (this->state.slots[index].flag1[1] == 0) {
          this->state.slots[index].vecBNow.y = this->placement.position.y;
        } else {
          this->state.slots[index].vecBNow.y = this->placement.position.y - 5.0f;
        }
      }

      this->state.slots[index].vecBNow.y -= 0.2f;
    }

    this->state.slots[index].height[8] += 5.0f;

    if (this->state.slots[index].height[8] >= 360.0f) {
      this->state.slots[index].height[8] -= 360.0f;
    }

    if (this->state.slots[index].flag1[1] == 1) {
      this->state.slots[index].fullDisplayAngle += 5;

      if (this->state.slots[index].fullDisplayAngle >= 360) {
        this->state.slots[index].fullDisplayAngle -= 360;
      }
    }
  }
}

// OFFSET: 0x00BBB120
// FUNCTION: fn_19793
void CEffectPrim::PrimBubbleDrop() {
  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].process > 0) {
        if (this->state.slots[ec].process > 3) {
          this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
          this->state.slots[ec + 3].distance = this->state.slots[ec + 2].distance;
          this->state.slots[ec + 3].height[8] = this->state.slots[ec + 2].height[8];
          this->state.slots[ec + 3].alphaB = this->state.slots[ec + 2].alphaB - 25;

          if (this->state.slots[ec + 3].alphaB < 0) {
            this->state.slots[ec + 3].alphaB = 0;
          }

          this->state.slots[ec + 3].vecBNow = this->state.slots[ec + 2].vecBNow;

          this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
          this->state.slots[ec + 3].flag1[0] = this->state.slots[ec + 2].flag1[0];
        }

        if (this->state.slots[ec].process > 2) {
          this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
          this->state.slots[ec + 2].distance = this->state.slots[ec + 1].distance;
          this->state.slots[ec + 2].height[8] = this->state.slots[ec + 1].height[8];
          this->state.slots[ec + 2].alphaB = this->state.slots[ec + 1].alphaB - 25;

          if (this->state.slots[ec + 2].alphaB < 0) {
            this->state.slots[ec + 2].alphaB = 0;
          }

          this->state.slots[ec + 2].vecBNow = this->state.slots[ec + 1].vecBNow;

          this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
          this->state.slots[ec + 2].flag1[0] = this->state.slots[ec + 1].flag1[0];
        }

        if (this->state.slots[ec].process > 1) {
          this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
          this->state.slots[ec + 1].distance = this->state.slots[ec].distance;
          this->state.slots[ec + 1].height[8] = this->state.slots[ec].height[8];
          this->state.slots[ec + 1].alphaB = this->state.slots[ec].alphaB - 100;

          if (this->state.slots[ec + 1].alphaB < 0) {
            this->state.slots[ec + 1].alphaB = 0;
          }

          this->state.slots[ec + 1].vecBNow = this->state.slots[ec].vecBNow;

          this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
          this->state.slots[ec + 1].flag1[0] = this->state.slots[ec].flag1[0];
        }

        if (this->state.slots[ec].process <= 10) {
          this->state.slots[ec].alphaB += 20;
        }

        if (this->state.slots[ec].process < this->state.slots[ec].flag1[4]) {
          this->state.slots[ec].fullDisplayAngle -= 15;

          if (this->state.slots[ec].fullDisplayAngle < 0) {
            this->state.slots[ec].fullDisplayAngle += 360;
          }

          this->state.slots[ec].vecBPre.y += this->state.slots[ec].height[1];
          this->state.slots[ec].vecBNow = this->placement.position + this->state.slots[ec].vecBPre;
        } else {
          this->state.slots[ec].alphaB -= 10;

          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BBB9D0
// FUNCTION: fn_19795
void CEffectPrim::PrimChemical2() {
  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->state.slots[index];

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
  FaceCamera(this->state.slots);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process <= 10) {
      if (this->state.slots[index].flag1[0] < 10) {
        this->state.slots[index].alphaB += 12;
      } else {
        this->state.slots[index].alphaB += 20;
      }
    }

    if (this->state.slots[index].flag1[0] >= 10) {
      this->state.slots[index].height[3] += 0.05f;
    }

    this->state.slots[index].height[1] += this->state.slots[index].height[3];

    if (this->state.slots[index].height[1] >= 200.0f) {
      this->state.slots[index].height[1] -= 200.0f;
    }

    if (this->state.slots[index].process > 20) {
      if (this->state.slots[index].flag1[0] < 10) {
        this->state.slots[index].alphaB -= 4;
      } else {
        this->state.slots[index].alphaB -= 2;
      }

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BBBC40
// FUNCTION: fn_19797
void CEffectPrim::PrimChemical() {
  FaceCamera(this->state.slots);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process++;
      if (this->state.slots[index].process <= 10) {
        this->state.slots[index].alphaB += 18;
      } else if (this->state.slots[index].process > 20) {
        this->state.slots[index].alphaB -= 15;
        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }
      }
    }
  }
}

// OFFSET: 0x00BBCB30
// FUNCTION: fn_19800
void CEffectPrim::PrimEffectTexture2() {
  FaceCamera(this->state.slots);

  for (int index = 0; index < 1; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].height[8] >= 360.0f) {
      this->state.slots[index].height[8] -= 360.0f;
    }

    if (this->state.slots[index].process <= 30) {
      this->state.slots[index].alphaB += 10;

      if (this->state.slots[index].alphaB > 255) {
        this->state.slots[index].alphaB = 255;
      }
    } else {
      this->state.slots[index].alphaB -= 3;

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
      }
    }

    this->state.slots[index].vecBNow.y = this->state.slots[index].vecBPre.y;
  }
}

// OFFSET: 0x00BBCF10
// FUNCTION: fn_19802
void CEffectPrim::PrimEffectTexture_Ani() {
  FaceCamera(this->state.slots);
  this->placement.position = this->state.master->placement.position;

  for (int index = 0; index < 1; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process++;

      const int frameTicks = this->state.slots[index].flag1[4] == 0 ? 8 : 6;

      if (this->state.slots[index].process % frameTicks == 0) {
        this->state.slots[index].flag1[0]++;

        if (this->state.slots[index].flag1[0] >= this->state.totalTexture) {
          this->state.slots[index].flag1[0] = 0;
        }
      }

      if (this->state.slots[index].alphaB >= 255) {
        this->state.slots[index].alphaB = 255;
      } else if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
      }

      this->state.slots[index].vecBNow.y = this->state.slots[index].vecBPre.y;
      this->state.slots[index].vecBNow.x = this->placement.position.x;
      this->state.slots[index].vecBNow.z = this->placement.position.z;
    }
  }
}

// OFFSET: 0x00BBD480
// FUNCTION: fn_19805
void CEffectPrim::PrimFirstAid() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  for (int ec = 0; ec < 1; ++ec) {
    EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1) {
      continue;
    }

    ++slot.process;
    slot.height[8] += 3.0f;

    if (slot.height[8] >= 360.0f) {
      slot.height[8] -= 360.0f;
    }

    if (slot.process <= 20) {
      slot.alphaB += 4;
    }

    if (slot.process > 100) {
      --slot.alphaB;

      if (slot.alphaB < 0) {
        slot.alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BBF3F0
// FUNCTION: fn_19816
void CEffectPrim::PrimIntimidate() {
  FaceCamera(this->state.slots);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process > 0) {
      this->state.slots[index].distance += this->state.slots[index].height[0];
    }

    if (this->state.slots[index].process <= 10 && this->state.slots[index].process > 0) {
      if (this->state.slots[index].flag1[0] == ORBIT_SQUARE_LIGHT_BLUE) {
        this->state.slots[index].alphaB += 15;
      } else {
        this->state.slots[index].alphaB += 25;
      }
    } else if (this->state.slots[index].process > 25) {
      this->state.slots[index].alphaB -= 7;

      if (this->state.slots[index].alphaB <= 0) {
        this->state.slots[index].alphaB = 0;
      }
    }

    if (this->state.slots[index].flag1[0] == ORBIT_SQUARE_FACING_PALE_RED) {
      this->state.slots[index].rotStart += 3;
    }

    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
    }

    if (this->state.slots[index].flag1[0] == ORBIT_SQUARE_FACING_PALE_RED) {
      this->state.slots[index].height[2] += 3.0f;
    } else {
      this->state.slots[index].height[2] += 5.0f;
    }

    if (this->state.slots[index].height[2] >= 360.0f) {
      this->state.slots[index].height[2] -= 360.0f;
    }
  }
}

// OFFSET: 0x00BC09F0
// FUNCTION: fn_19824
__declspec(noinline) void CEffectPrim::PrimPoison() {
  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->state.slots[index];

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
  this->placement.position = this->state.master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;

      if (this->state.slots[index].process <= 1) {
        this->state.slots[index].rotStart = static_cast<std::int16_t>(this->state.master->parent->render.angle + 270.0f);
      } else {
        if (this->state.slots[index].flag1[0] == 1) {
          this->state.slots[index].rotStart += 10;
        } else {
          this->state.slots[index].rotStart = static_cast<std::int16_t>(this->state.master->parent->render.angle + 270.0f);
        }
      }

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].process < 10) {
        if (this->state.slots[index].alphaB < 100) {
          this->state.slots[index].alphaB += 20;
        }
      } else if (this->state.slots[index].process > 26) {
        this->state.slots[index].height[0] += 0.1f;

        if (this->state.slots[index].alphaB > 0) {
          this->state.slots[index].alphaB -= 6;
        }

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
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

  this->placement.position = this->state.master->placement.position;

  for (int slot = 0; slot < 1; ++slot) {
    ++this->state.slots[slot].process;

    this->state.slots[slot].vecTNow = this->placement.position;
    this->state.slots[slot].vecTNow.y -= 8.0f;

    if (this->state.slots[slot].height[4] == 2.0f) {
      if (this->state.slots[slot].process > 40) {
        this->state.slots[slot].alphaB -= 3;

        if (this->state.slots[slot].alphaB < 0) {
          this->state.slots[slot].alphaB = 0;
        }
      } else if (this->state.slots[slot].process < 20) {
        this->state.slots[slot].alphaB += 6;
      }
    } else if (this->state.slots[slot].height[4] == g_masterReachDistance) {
      const int phase = this->state.slots[slot].process % 360;

      if (this->state.slots[slot].process <= 80) {
        ++this->state.slots[slot].alphaB;
      }

      this->state.slots[slot].maxHeight += g_sinTable[phase] * 0.005f;
    } else if (this->state.slots[slot].process % 10 < 5) {
      this->state.slots[slot].alphaB += 2;
    } else {
      this->state.slots[slot].alphaB -= 2;
    }

    if (this->state.slots[slot].height[0] > 0.0f) {
      if (this->state.slots[slot].height[0] == static_cast<float>(g_session.m_aid)) {
        target = static_cast<const CRenderObject*>(gameMode->scene->player);
      } else {
        target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->state.slots[slot].height[0]));
      }
    }

    if (target == nullptr) {
      this->state.slots[slot].life = 0;
      this->state.slots[slot].alphaB = 0;
    } else {
      this->state.slots[slot].vecTPre = target->placement.position;
      this->state.slots[slot].vecTPre.y -= 8.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BC1AA0
// FUNCTION: fn_19830
void CEffectPrim::PrimSMA() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process <= 0) {
      continue;
    }

    if (this->state.slots[index].process == 1) {
      const float x = this->state.deltaPos.x - this->placement.position.x;
      const float z = this->state.deltaPos.z - this->placement.position.z;
      this->Get_Angle(x, z, &this->state.slots[index].rotStart);
    }

    this->state.slots[index].vecBNow.x += this->state.slots[index].height[1] * g_cosTable[this->state.slots[index].rotStart];
    this->state.slots[index].vecBNow.z += this->state.slots[index].height[1] * g_sinTable[this->state.slots[index].rotStart];
  }
}

// OFFSET: 0x00BC2A60
// FUNCTION: fn_19835
void CEffectPrim::PrimShieldBoomerang3() {
  char ra;

  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].process > 0) {
        ra = 3;

        if (this->state.slots[ec].process % ra == 0) {
          if (this->state.slots[ec].process > 3) {
            this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
            this->state.slots[ec + 3].distance = this->state.slots[ec + 2].distance;
            this->state.slots[ec + 3].height[8] = this->state.slots[ec + 2].height[8];
            this->state.slots[ec + 3].alphaB = this->state.slots[ec + 2].alphaB - 25;

            if (this->state.slots[ec + 3].alphaB < 0) {
              this->state.slots[ec + 3].alphaB = 0;
            }

            this->state.slots[ec + 3].vecBNow = this->state.slots[ec + 2].vecBNow;

            this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
            this->state.slots[ec + 3].flag1[0] = this->state.slots[ec + 2].flag1[0];
          }

          if (this->state.slots[ec].process > 2) {
            this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
            this->state.slots[ec + 2].distance = this->state.slots[ec + 1].distance;
            this->state.slots[ec + 2].height[8] = this->state.slots[ec + 1].height[8];
            this->state.slots[ec + 2].alphaB = this->state.slots[ec + 1].alphaB - 25;

            if (this->state.slots[ec + 2].alphaB < 0) {
              this->state.slots[ec + 2].alphaB = 0;
            }

            this->state.slots[ec + 2].vecBNow = this->state.slots[ec + 1].vecBNow;

            this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
            this->state.slots[ec + 2].flag1[0] = this->state.slots[ec + 1].flag1[0];
          }

          if (this->state.slots[ec].process > 1) {
            this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
            this->state.slots[ec + 1].distance = this->state.slots[ec].distance;
            this->state.slots[ec + 1].height[8] = this->state.slots[ec].height[8];
            this->state.slots[ec + 1].alphaB = this->state.slots[ec].alphaB - 150;

            if (this->state.slots[ec + 1].alphaB < 0) {
              this->state.slots[ec + 1].alphaB = 0;
            }

            this->state.slots[ec + 1].vecBNow = this->state.slots[ec].vecBNow;

            this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
            this->state.slots[ec + 1].flag1[0] = this->state.slots[ec].flag1[0];
          }
        }

        this->state.slots[ec].fullDisplayAngle -= 15;

        if (this->state.slots[ec].fullDisplayAngle < 0) {
          this->state.slots[ec].fullDisplayAngle += 360;
        }

        if (this->state.slots[ec].process <= 5) {
          this->state.slots[ec].alphaB += 45;

          if (this->state.slots[ec].alphaB > 255) {
            this->state.slots[ec].alphaB = 255;
          }
        }

        if (this->state.slots[ec].process >= 15) {
          this->state.slots[ec].alphaB -= 10;

          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
          }
        }

        this->state.slots[ec].vecBNow.x += this->state.slots[ec].height[1] * g_cosTable[this->state.slots[ec].rotStart];
        this->state.slots[ec].vecBNow.z += this->state.slots[ec].height[1] * g_sinTable[this->state.slots[ec].rotStart];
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

  FaceCamera(this->state.slots);
  FollowMaster(*this);

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].process > 0) {
        if (this->state.slots[ec].flag1[2] == 1) {
          ra = 1;
        } else {
          ra = 3;
        }

        if (this->state.slots[ec].flag1[2] == 1) {
          if (this->state.slots[ec].process <= 10) {
            this->state.slots[ec].alphaB += 25;
          }

          if (this->state.slots[ec].alphaB >= 255) {
            this->state.slots[ec].alphaB = 255;
          }
        }

        if (this->state.slots[ec].process % ra == 0) {
          if (this->state.slots[ec].process > 3) {
            this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
            this->state.slots[ec + 3].distance = this->state.slots[ec + 2].distance;
            this->state.slots[ec + 3].height[8] = this->state.slots[ec + 2].height[8];
            this->state.slots[ec + 3].alphaB = this->state.slots[ec + 2].alphaB - 25;

            if (this->state.slots[ec + 3].alphaB < 0) {
              this->state.slots[ec + 3].alphaB = 0;
            }

            this->state.slots[ec + 3].vecBNow = this->state.slots[ec + 2].vecBNow;

            this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
            this->state.slots[ec + 3].flag1[0] = this->state.slots[ec + 2].flag1[0];
          }

          if (this->state.slots[ec].process > 2) {
            this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
            this->state.slots[ec + 2].distance = this->state.slots[ec + 1].distance;
            this->state.slots[ec + 2].height[8] = this->state.slots[ec + 1].height[8];
            this->state.slots[ec + 2].alphaB = this->state.slots[ec + 1].alphaB - 25;

            if (this->state.slots[ec + 2].alphaB < 0) {
              this->state.slots[ec + 2].alphaB = 0;
            }

            this->state.slots[ec + 2].vecBNow = this->state.slots[ec + 1].vecBNow;

            this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
            this->state.slots[ec + 2].flag1[0] = this->state.slots[ec + 1].flag1[0];
          }

          if (this->state.slots[ec].process > 1) {
            this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
            this->state.slots[ec + 1].distance = this->state.slots[ec].distance;
            this->state.slots[ec + 1].height[8] = this->state.slots[ec].height[8];
            this->state.slots[ec + 1].alphaB = this->state.slots[ec].alphaB - 150;

            if (this->state.slots[ec + 1].alphaB < 0) {
              this->state.slots[ec + 1].alphaB = 0;
            }

            this->state.slots[ec + 1].vecBNow = this->state.slots[ec].vecBNow;

            this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
            this->state.slots[ec + 1].flag1[0] = this->state.slots[ec].flag1[0];
          }
        }

        this->state.slots[ec].fullDisplayAngle -= 15;

        if (this->state.slots[ec].fullDisplayAngle < 0) {
          this->state.slots[ec].fullDisplayAngle += 360;
        }

        if (this->state.slots[ec].process == 1) {
          rx = this->state.deltaPos.x - this->state.slots[ec].vecBNow.x;
          rz = this->state.deltaPos.z - this->state.slots[ec].vecBNow.z;
          this->Get_Angle(rx, rz, &this->state.slots[ec].rotStart);
        }

        if (this->state.slots[ec].flag1[1] == 0) {
          if (this->state.slots[ec].maxHeight < this->state.slots[ec].height[1] * this->state.slots[ec].process) {
            if (this->state.slots[ec].flag1[2] == 1) {
              this->state.slots[ec].flag1[1] = 2;
              this->state.slots[ec].height[1] *= 3;

              if (ClampedRandom(2) == 0) {
                this->state.slots[ec].rotStart += ClampedRandom(45);

                if (this->state.slots[ec].rotStart >= 360) {
                  this->state.slots[ec].rotStart -= 360;
                }
              } else {
                this->state.slots[ec].rotStart -= ClampedRandom(45);

                if (this->state.slots[ec].rotStart < 0) {
                  this->state.slots[ec].rotStart += 360;
                }
              }
            } else {
              this->state.slots[ec].flag1[1] = 1;
            }
          }

          this->state.slots[ec].vecBNow.y += this->state.slots[ec].height[2];
        } else if (this->state.slots[ec].flag1[1] == 1) {
          rx = this->placement.position.x - this->state.slots[ec].vecBNow.x;
          rz = this->placement.position.z - this->state.slots[ec].vecBNow.z;
          this->Get_Angle(rx, rz, &angle);

          if (this->state.slots[ec].rotStart < angle - 4 || this->state.slots[ec].rotStart > angle + 4) {
            this->state.slots[ec].rotStart += 5;

            if (this->state.slots[ec].rotStart >= 360) {
              this->state.slots[ec].rotStart -= 360;
            }
          } else {
            this->state.slots[ec].flag1[1] = 2;
          }
        } else {
          this->state.slots[ec].alphaB -= 12;

          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
          }

          this->state.slots[ec].vecBNow.y -= this->state.slots[ec].height[2] * 1.0f;
        }

        this->state.slots[ec].vecBNow.x += this->state.slots[ec].height[1] * g_cosTable[this->state.slots[ec].rotStart];
        this->state.slots[ec].vecBNow.z += this->state.slots[ec].height[1] * g_sinTable[this->state.slots[ec].rotStart];
      }
    }
  }
}

// OFFSET: 0x00BBF520
// FUNCTION: fn_19817
bool CEffectPrim::PrimKouenka() {
  FollowMaster(*this);

  for (int index = 0; index < 1; ++index) {
    if (this->state.slots[index].life == 1) {
      for (int i = 0; i < 4; i += 2) {
        if (this->state.slots[index].height[i + 1] > this->state.slots[index].height[i]) {
          this->state.slots[index].height[i] += 3;

          if (this->state.slots[index].height[i] > 359) {
            this->state.slots[index].height[i] = 359;
          }

          if (this->state.slots[index].height[i] > this->state.slots[index].height[i + 1]) {
            this->state.slots[index].height[i + 1] = static_cast<float>(Random(static_cast<int>(this->state.slots[index].height[i])));
          }
        } else {
          this->state.slots[index].height[i] -= 2;

          if (this->state.slots[index].height[i] < 0) {
            this->state.slots[index].height[i] = 0;
          }

          if (this->state.slots[index].height[i] <= this->state.slots[index].height[i + 1]) {
            this->state.slots[index].height[i + 1] = static_cast<float>(359 - Random(static_cast<int>(this->state.slots[index].height[i])));
          }
        }
      }

      this->state.slots[index].vecBPre.y -= this->state.slots[index].maxHeight;
      this->state.alpha -= 3;

      if (this->state.alpha < 3) {
        this->state.alpha = 0;
      }

      this->state.slots[index].vecBPre.x += 0.15f * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
      this->state.slots[index].vecBPre.z += 0.15f * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];

      this->state.deltaPos = this->state.slots[index].vecBPre;
    }
  }

  this->placement.position = this->state.deltaPos;

  if ((this->state.pattern & 0x20) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    const float longitude = mode->camera->camera.yaw;
    this->state.roll = this->render.angle - longitude;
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
  this->placement.position.x = this->state.master->placement.position.x;
  this->placement.position.y = this->state.master->placement.position.y;
  this->placement.position.z = this->state.master->placement.position.z;

  EffectPrimitiveSlot& slot = this->state.slots[0];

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

    this->state.deltaPos = slot.vecBPre;
  }

  this->placement.position = this->state.deltaPos;

  if ((this->state.pattern & 0x20) != 0) {
    this->state.roll = this->render.angle - g_modeMgr.GetGameMode()->camera->camera.yaw;
  }

  this->ProcessAlpha();
  this->ShiftSegment();
  return this->AnimMotion();
}

// OFFSET: 0x00BC4410
// FUNCTION: fn_19843
void CEffectPrim::PrimTeiHit2() {
  FaceCamera(this->state.slots);
  this->placement.position = this->state.master->placement.position;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    ++this->state.slots[ec].process;

    if (this->state.slots[ec].process <= 0) {
      continue;
    }

    this->state.slots[ec].fullDisplayAngle -= 5;

    if (this->state.slots[ec].fullDisplayAngle < 0) {
      this->state.slots[ec].fullDisplayAngle += 360;
    }

    if (this->state.slots[ec].process == 1) {
      const float rx = this->state.deltaPos.x - this->placement.position.x;
      const float rz = this->state.deltaPos.z - this->placement.position.z;
      this->Get_Angle(rx, rz, &this->state.slots[ec].rotStart);
      this->state.slots[ec].rotStart += Random(60) - 30;

      if (this->state.slots[ec].rotStart >= 360) {
        this->state.slots[ec].rotStart -= 360;
      }

      if (this->state.slots[ec].rotStart < 0) {
        this->state.slots[ec].rotStart += 360;
      }
    } else if (this->state.slots[ec].process <= 10) {
      this->state.slots[ec].alphaB += 15;
    } else {
      this->state.slots[ec].alphaB -= 3;

      if (this->state.slots[ec].alphaB < 0) {
        this->state.slots[ec].alphaB = 0;
        this->state.slots[ec].life = 0;
      }
    }

    this->state.slots[ec].vecBNow.y += this->state.slots[ec].height[2];
    this->state.slots[ec].vecBNow.x += this->state.slots[ec].height[1] * g_cosTable[this->state.slots[ec].rotStart];
    this->state.slots[ec].vecBNow.z += this->state.slots[ec].height[1] * g_sinTable[this->state.slots[ec].rotStart];
  }
}

// OFFSET: 0x00BC3C70
// FUNCTION: fn_19840
__declspec(noinline) bool CEffectPrim::PrimSuperAngel() {
  this->placement.position.x = this->state.master->placement.position.x;
  this->placement.position.y = this->state.master->placement.position.y;
  this->placement.position.z = this->state.master->placement.position.z;

  if (this->state.slots[0].life == 1) {
    ++this->state.slots[0].process;
    this->state.slots[0].vecBNow.y -= 0.1f;
    this->state.slots[0].vecBPre = this->state.slots[0].vecBNow;
    this->state.deltaPos.x = this->state.slots[0].vecBPre.x;
    this->state.deltaPos.y = this->state.slots[0].vecBPre.y;
    this->state.deltaPos.z = this->state.slots[0].vecBPre.z;

    if (this->state.slots[0].process < 50) {
      if (this->state.slots[0].flag1[1] == 0) {
        if (this->state.slots[0].flag1[0] == 1) {
          if (this->state.alpha < 200.0f) {
            this->state.alpha += 5.0f;
          }
        } else if (this->state.slots[0].flag1[0] == 10) {
          if (this->state.alpha < 255.0f) {
            this->state.alpha += 10.0f;
          }

          if (this->state.alpha > 255.0f) {
            this->state.alpha = 255.0f;
          }
        } else if (this->state.slots[0].flag1[0] == 11) {
          this->state.alpha = 0.0f;
        } else if (this->state.slots[0].flag1[0] >= 2) {
          if (this->state.slots[0].process < 30 && this->state.alpha < 150.0f) {
            this->state.alpha += 5.0f;
          }
        } else if (this->state.alpha < 245.0f) {
          this->state.alpha += 5.0f;
        }
      } else if (this->state.alpha < static_cast<float>(40 - this->state.slots[0].flag1[1])) {
        this->state.alpha += 1.0f;
      }
    }

    if (this->state.slots[0].process > 30) {
      if (this->state.slots[0].flag1[0] == 0) {
        if (this->state.slots[0].process % 3 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 29) {
          this->render.curMotion = 29;
        }
      } else if (this->state.slots[0].flag1[0] == 1) {
        if (this->state.slots[0].process % 3 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 29) {
          this->render.curMotion = 29;
        }
      } else if (this->state.slots[0].flag1[0] == 10 || this->state.slots[0].flag1[0] == 11) {
        if (this->state.slots[0].process % 4 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 15) {
          this->render.curMotion = 15;
        }
      } else if (this->state.slots[0].flag1[0] >= 2) {
        if (this->state.slots[0].process % 3 == 0) {
          ++this->render.curMotion;
        }

        if (this->render.curMotion > 29) {
          this->render.curMotion = 29;
        }
      }
    }

    if (this->state.slots[0].flag1[0] == 0) {
      if (this->state.slots[0].process > 100) {
        this->state.alpha -= 4.0f;

        if (this->state.alpha < 0.0f) {
          this->state.alpha = 0.0f;
        }
      }
    } else if (this->state.slots[0].flag1[0] == 2) {
      if (this->state.slots[0].process > 30) {
        this->state.alpha -= 3.0f;

        if (this->state.alpha < 0.0f) {
          this->state.alpha = 0.0f;
        }
      }
    } else if (this->state.slots[0].flag1[0] == 3) {
      if (this->state.slots[0].process > 60) {
        this->state.alpha -= 3.0f;

        if (this->state.alpha < 0.0f) {
          this->state.alpha = 0.0f;
        }
      }
    } else if (this->state.slots[0].flag1[0] == 4) {
      if (this->state.slots[0].process > 70) {
        this->state.alpha -= 3.0f;

        if (this->state.alpha < 0.0f) {
          this->state.alpha = 0.0f;
        }
      }
    } else if (this->state.slots[0].flag1[0] == 10) {
      if (this->state.slots[0].process > 100) {
        this->state.alpha -= 6.0f;

        if (this->state.alpha < 0.0f) {
          this->state.alpha = 0.0f;
        }
      }
    } else if (this->state.slots[0].flag1[1] != 0) {
      if (this->state.slots[0].process > 75) {
        this->state.alpha -= 3.0f;

        if (this->state.alpha < 0.0f) {
          this->state.alpha = 0.0f;
        }
      }
    } else if (this->state.slots[0].process > 75) {
      this->state.alpha -= 6.0f;

      if (this->state.alpha < 0.0f) {
        this->state.alpha = 0.0f;
      }
    }
  }

  this->placement.position.x = this->state.deltaPos.x;
  this->placement.position.y = this->state.deltaPos.y;
  this->placement.position.z = this->state.deltaPos.z;
  this->ShiftSegment();
  return true;
}

// OFFSET: 0x00BC3FA0
// FUNCTION: fn_19841
void CEffectPrim::PrimTanji2() {
  float rx;
  float rz;
  char ra;

  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].process > 0) {
        if (this->state.slots[ec].flag1[2] == 1) {
          ra = 1;
        } else {
          ra = 3;
        }

        if (this->state.slots[ec].flag1[2] == 1) {
          if (this->state.slots[ec].process <= 10) {
            this->state.slots[ec].alphaB += 25;
          }

          if (this->state.slots[ec].alphaB >= 255) {
            this->state.slots[ec].alphaB = 255;
          }
        }

        if (this->state.slots[ec].process % ra == 0) {
          if (this->state.slots[ec].process > 3) {
            this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
            this->state.slots[ec + 3].distance = this->state.slots[ec + 2].distance;
            this->state.slots[ec + 3].height[8] = this->state.slots[ec + 2].height[8];
            this->state.slots[ec + 3].alphaB = this->state.slots[ec + 2].alphaB - 25;

            if (this->state.slots[ec + 3].alphaB < 0) {
              this->state.slots[ec + 3].alphaB = 0;
            }

            this->state.slots[ec + 3].vecBNow = this->state.slots[ec + 2].vecBNow;

            this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
            this->state.slots[ec + 3].flag1[0] = this->state.slots[ec + 2].flag1[0];
          }

          if (this->state.slots[ec].process > 2) {
            this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
            this->state.slots[ec + 2].distance = this->state.slots[ec + 1].distance;
            this->state.slots[ec + 2].height[8] = this->state.slots[ec + 1].height[8];
            this->state.slots[ec + 2].alphaB = this->state.slots[ec + 1].alphaB - 25;

            if (this->state.slots[ec + 2].alphaB < 0) {
              this->state.slots[ec + 2].alphaB = 0;
            }

            this->state.slots[ec + 2].vecBNow = this->state.slots[ec + 1].vecBNow;

            this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
            this->state.slots[ec + 2].flag1[0] = this->state.slots[ec + 1].flag1[0];
          }

          if (this->state.slots[ec].process > 1) {
            this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
            this->state.slots[ec + 1].distance = this->state.slots[ec].distance;
            this->state.slots[ec + 1].height[8] = this->state.slots[ec].height[8];
            this->state.slots[ec + 1].alphaB = this->state.slots[ec].alphaB - 150;

            if (this->state.slots[ec + 1].alphaB < 0) {
              this->state.slots[ec + 1].alphaB = 0;
            }

            this->state.slots[ec + 1].vecBNow = this->state.slots[ec].vecBNow;

            this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
            this->state.slots[ec + 1].flag1[0] = this->state.slots[ec].flag1[0];
          }
        }

        this->state.slots[ec].fullDisplayAngle -= 15;

        if (this->state.slots[ec].fullDisplayAngle < 0) {
          this->state.slots[ec].fullDisplayAngle += 360;
        }

        if (this->state.slots[ec].process == 1) {
          rx = this->state.deltaPos.x - this->state.slots[ec].vecBNow.x;
          rz = this->state.deltaPos.z - this->state.slots[ec].vecBNow.z;
          this->Get_Angle(rx, rz, &this->state.slots[ec].rotStart);
        }

        this->state.slots[ec].vecBNow.x += this->state.slots[ec].height[1] * g_cosTable[this->state.slots[ec].rotStart];
        this->state.slots[ec].vecBNow.z += this->state.slots[ec].height[1] * g_sinTable[this->state.slots[ec].rotStart];

        if (this->state.slots[ec].process % 4 == 0) {
          CRagEffect* effect = g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_AIRTEXTURE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);

          if (effect) {
            vector3d position = this->state.slots[ec].vecBNow;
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
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process <= 250) {
        if (this->state.slots[index].height[1] > this->state.alpha) {
          this->state.alpha += 1.0f;
        }
      }

      if (this->state.slots[index].process >= 2600) {
        int a;
        a = 360;
        a /= this->state.slots[index].flag1[0];

        if (this->state.slots[index].flag1[2] <= 1) {
          if (this->state.slots[index].process % a == 0) {
            ++this->state.slots[index].flag1[0];
          }

          this->state.slots[index].distance *= 1.002f;
        }

        if (this->state.slots[index].process % 15 == 0) {
          if (this->state.slots[index].flag1[2] == 2) {
            this->state.alpha -= 5.0f;
          } else {
            this->state.alpha -= 1.0f;
          }

          if (this->state.alpha < 0.0f) {
            this->state.alpha = 0.0f;
          }
        }
      }

      this->state.slots[index].riseAngle += 3;

      if (this->state.slots[index].riseAngle >= 360) {
        this->state.slots[index].riseAngle -= 360;
      }

      this->state.slots[index].rotStart += this->state.slots[index].flag1[0];

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      this->state.slots[index].vecBPre = this->state.slots[index].vecBNow;

      if (this->state.slots[index].flag1[2] == 2) {
        int doubled;
        doubled = this->state.slots[index].rotStart * 2;

        if (doubled >= 360) {
          doubled -= 360;
        }

        this->state.slots[index].vecBPre.x += this->state.slots[index].distance * g_cosTable[this->state.slots[index].rotStart];
        this->state.slots[index].vecBPre.z += this->state.slots[index].distance * g_sinTable[doubled];
      } else {
        this->state.slots[index].vecBPre.x += this->state.slots[index].distance * g_cosTable[this->state.slots[index].rotStart];
        this->state.slots[index].vecBPre.z += this->state.slots[index].distance * g_sinTable[this->state.slots[index].rotStart];
      }

      this->state.slots[index].vecBPre.y += this->state.slots[index].maxHeight * g_sinTable[this->state.slots[index].riseAngle];

      this->state.deltaPos = this->state.slots[index].vecBPre;

      CGameMode* mode = g_modeMgr.GetGameMode();
      const float longitude = mode->camera->camera.yaw;
      int a2;
      a2 = static_cast<int>(longitude);

      angle = this->state.slots[index].rotStart;
      angle = angle + a2;

      if (angle < 0) {
        angle += 360;
      }

      if (angle >= 360) {
        angle -= 360;
      }

      if (this->state.slots[index].flag1[2] == 0) {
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

  this->placement.position = this->state.deltaPos;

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

  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      float a;
      float b;

      ++this->state.slots[ec].process;

      if (this->state.slots[ec].process % 2 == 1) {
        if (this->state.slots[ec].process > 3) {
          this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
          this->state.slots[ec + 3].distance = this->state.slots[ec + 2].distance;
          this->state.slots[ec + 3].height[8] = this->state.slots[ec + 2].height[8];
          this->state.slots[ec + 3].alphaB = this->state.slots[ec + 2].alphaB - 25;

          if (this->state.slots[ec + 3].alphaB < 0) {
            this->state.slots[ec + 3].alphaB = 0;
          }

          this->state.slots[ec + 3].vecBNow = this->state.slots[ec + 2].vecBNow;

          this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
          this->state.slots[ec + 3].flag1[0] = this->state.slots[ec + 2].flag1[0];
        }

        if (this->state.slots[ec].process > 2) {
          this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
          this->state.slots[ec + 2].distance = this->state.slots[ec + 1].distance;
          this->state.slots[ec + 2].height[8] = this->state.slots[ec + 1].height[8];
          this->state.slots[ec + 2].alphaB = this->state.slots[ec + 1].alphaB - 25;

          if (this->state.slots[ec + 2].alphaB < 0) {
            this->state.slots[ec + 2].alphaB = 0;
          }

          this->state.slots[ec + 2].vecBNow = this->state.slots[ec + 1].vecBNow;

          this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
          this->state.slots[ec + 2].flag1[0] = this->state.slots[ec + 1].flag1[0];
        }

        if (this->state.slots[ec].process > 1) {
          this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
          this->state.slots[ec + 1].distance = this->state.slots[ec].distance;
          this->state.slots[ec + 1].height[8] = this->state.slots[ec].height[8];
          this->state.slots[ec + 1].alphaB = this->state.slots[ec].alphaB - 150;

          if (this->state.slots[ec + 1].alphaB < 0) {
            this->state.slots[ec + 1].alphaB = 0;
          }

          this->state.slots[ec + 1].vecBNow = this->state.slots[ec].vecBNow;

          this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
          this->state.slots[ec + 1].flag1[0] = this->state.slots[ec].flag1[0];
        }
      }

      if (this->state.slots[ec].flag1[2] == 15) {
        this->state.slots[ec].fullDisplayAngle += 45;
      } else {
        this->state.slots[ec].fullDisplayAngle += 10;
      }

      if (this->state.slots[ec].fullDisplayAngle >= 360) {
        this->state.slots[ec].fullDisplayAngle -= 360;
      }

      if (this->state.slots[ec].process == 1) {
        rx = this->state.deltaPos.x - this->state.slots[ec].vecBNow.x;
        rz = this->state.deltaPos.z - this->state.slots[ec].vecBNow.z;
        this->Get_Angle(rx, rz, &this->state.slots[ec].rotStart);
      }

      b = static_cast<float>(this->state.slots[ec].process);
      b /= static_cast<float>(this->state.slots[ec].flag1[1]);

      if (b > 1.05f) {
        this->state.slots[ec].alphaB -= 20;

        if (this->state.slots[ec].alphaB < 0) {
          this->state.slots[ec].alphaB = 0;
        }
      } else {
        int sinH;

        if (b > 1.0f) {
          b = 1.0f;
        }

        a = 180.0f * b;
        sinH = static_cast<int>(a);
        this->state.slots[ec].vecBPre.y += this->state.slots[ec].height[2];

        if (this->state.slots[ec].flag1[2] == 0) {
          this->state.slots[ec].vecBNow.y = this->state.slots[ec].vecBPre.y - g_sinTable[sinH] * 10.0f;
        } else if (this->state.slots[ec].flag1[2] == 15) {
          this->state.slots[ec].vecBNow.y = this->state.slots[ec].vecBPre.y - g_sinTable[sinH];
        } else {
          this->state.slots[ec].vecBNow.y = this->state.slots[ec].vecBPre.y - g_sinTable[sinH] * 30.0f;
        }

        this->state.slots[ec].vecBNow.x += this->state.slots[ec].height[1] * g_cosTable[this->state.slots[ec].rotStart];
        this->state.slots[ec].vecBNow.z += this->state.slots[ec].height[1] * g_sinTable[this->state.slots[ec].rotStart];
      }
    }
  }
}

// OFFSET: 0x00BC06B0
// FUNCTION: fn_19822
bool CEffectPrim::PrimPeong() {
  FaceCamera(this->state.slots);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process <= 0) {
      continue;
    }

    if (this->state.slots[index].process <= 90) {
      const float cosine = g_cosTable[this->state.slots[index].riseAngle];
      float sine = g_sinTable[this->state.slots[index].riseAngle];
      this->state.slots[index].vecBPre.x += cosine * this->state.slots[index].maxHeight;
      this->state.slots[index].vecBPre.z += sine * this->state.slots[index].maxHeight;

      int angle = this->state.slots[index].process * 2;

      if (angle >= 360) {
        angle -= 360;
      }

      sine = g_sinTable[angle];
      this->state.slots[index].vecBPre.y = this->state.slots[index].vecBNow.y - sine * this->state.slots[index].maxHeight * 50.0f;
    }

    if (this->state.slots[index].process <= 25) {
      this->state.slots[index].alphaB += 2;
    }

    if (this->state.slots[index].process > 70) {
      --this->state.slots[index].alphaB;
    }

    if (this->state.slots[index].alphaB < 0) {
      this->state.slots[index].alphaB = 0;
    }
  }

  return true;
}

// OFFSET: 0x00BBDE10
// FUNCTION: fn_19810
void CEffectPrim::PrimGI3() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;
      this->state.slots[index].distance -= 0.01f;

      if (this->state.slots[index].process >= 10) {
        this->state.slots[index].alphaB -= 1;

        if (this->state.slots[index].alphaB <= 0) {
          this->state.slots[index].alphaB = 0;

          if (this->state.slots[index].process > 30) {
            this->state.slots[index].life = 0;
          }

          this->state.slots[index].distance = 20.0f;
          this->state.slots[index].riseAngle = 81 + 9;
        }
      } else {
        this->state.slots[index].alphaB += 10;
      }

      for (int sample = 0; sample < 21; ++sample) {
        this->state.slots[index].height[sample] = this->state.slots[index].maxHeight * g_sinTable[this->state.slots[index].process];
      }
    }
  }
}

// OFFSET: 0x00BB6F30
// FUNCTION: fn_19779
bool CEffectPrim::Prim3DParticle() {
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

  const int frame = this->state.stateCnt;

  if (frame == this->state.changePoint) {
    this->state.speed3d = this->state.changeSpeed3d;
    this->state.deltaPosAccel = this->state.changeAccel3d;
  }

  this->state.speed += this->state.accel;
  this->state.sizeSpeed += this->state.sizeAccel;

  if ((this->state.pattern & 0x400u) != 0) {
    this->state.speed3d.x += this->state.deltaPosAccel.x;
    this->state.speed3d.y += this->state.deltaPosAccel.y;
    this->state.speed3d.z += this->state.deltaPosAccel.z;

    this->state.deltaPos += this->state.speed3d;
    this->state.roll += this->state.rollSpeed;
    this->state.size += this->state.sizeSpeed;
  } else if ((this->state.pattern & 1u) != 0 || frame > this->state.fadeInCnt) {
    Forward(this->state.speed3d, this->state.speed, this->state.transform.values);

    this->state.deltaPos += this->state.speed3d;
    this->state.roll += this->state.rollSpeed;
    this->state.size += this->state.sizeSpeed;
  }

  if ((this->state.pattern & 2u) != 0) {
    if (this->state.stateCnt % this->state.chCnt == 0) {
      this->state.chCnt = ClampedRandom(8) + 12;
      this->state.deltaPos3.x = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;
      this->state.deltaPos3.z = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;

      if (ClampedRandom(2) == 0) {
        this->state.deltaPos3.x *= -1.0f;
      }

      if (ClampedRandom(2) == 0) {
        this->state.deltaPos3.z *= -1.0f;
      }
    }

    this->state.deltaPos.x += this->state.deltaPos3.x;
  }

  if ((this->state.pattern & 4u) != 0) {
    if (this->state.stateCnt % this->state.chCnt == 0) {
      this->state.speed = static_cast<float>(ClampedRandom(35) + 15) / 100.0f;
      this->state.longitude = (this->state.longitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->state.latitude = (this->state.latitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->state.transform.MakeYRotation(GetRadian(static_cast<int>(this->state.longitude)));
      this->state.transform.AppendXRotation(GetRadian(static_cast<int>(this->state.latitude)));
      this->state.chCnt = ClampedRandom(10) + 5;
    }
  }

  if ((this->state.pattern & 8u) != 0) {
    if (this->state.stateCnt % this->state.chCnt == 0) {
      this->state.longitude = (this->state.longitude - 5.0f) + static_cast<float>(ClampedRandom(10));
      this->state.latitude = (this->state.latitude - 5.0f) + static_cast<float>(ClampedRandom(10));
      this->state.transform.MakeXRotation(GetRadian(static_cast<int>(this->state.latitude)));
      this->state.transform.AppendYRotation(GetRadian(static_cast<int>(this->state.longitude)));
      this->state.chCnt = ClampedRandom(15) + 5;
    }
  }

  this->placement.position = this->state.orgPos + this->state.deltaPos;

  if ((this->state.pattern & 0x100u) != 0) {
    if (this->CalcDist(this->state.master->deltaPos.x, this->state.master->deltaPos.z) <= 3.0f) {
      return false;
    }
  }

  if ((this->state.pattern & 0x20u) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->state.roll = this->render.angle - mode->camera->camera.yaw;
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

  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

  this->state.speed += this->state.accel;
  this->state.gravSpeed += this->state.gravAccel;
  this->state.speed = this->state.speed < 0.0f ? 0.0f : this->state.speed;

  Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
  this->state.deltaPos.x += this->state.speed3d.x;
  this->state.deltaPos.y += this->state.gravSpeed;
  this->state.deltaPos.z += this->state.speed3d.z;

  this->placement.position = this->state.orgPos + this->state.deltaPos;
  this->state.size += this->state.sizeSpeed;

  const float z = this->placement.position.z;
  if (this->state.gravSpeed > 0.0f && this->placement.position.y > mode->scene->terrain->Height(this->placement.position.x, z)) {
    this->state.gravSpeed /= -1.5f;

    if (this->state.playWaveType == 1) {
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
  vector3d origin = this->state.orgPos + this->state.deltaPos2;

  if (this->state.changePoint == this->state.stateCnt) {
    if (this->state.changeWidthSpeed != 0.0001f) {
      this->state.widthSpeed = this->state.changeWidthSpeed;
    }

    if (this->state.changeHeightSpeed != 0.0001f) {
      this->state.heightSpeed = this->state.changeHeightSpeed;
    }

    if (this->state.changeSpeed != 0.0001f) {
      this->state.speed = this->state.changeSpeed;
    }

    if (this->state.changeWidthAccel != 0.0001f) {
      this->state.widthAccel = this->state.changeWidthAccel;
    }

    if (this->state.changeHeightAccel != 0.0001f) {
      this->state.heightAccel = this->state.changeHeightAccel;
    }

    if (this->state.changeAccel != 0.0001f) {
      this->state.accel = this->state.changeAccel;
    }

    if (this->state.changeSpeed3d.x != 0.0001f) {
      this->state.speed3d.x = this->state.changeSpeed3d.x;
    }

    if (this->state.changeSpeed3d.y != 0.0001f) {
      this->state.speed3d.y = this->state.changeSpeed3d.y;
    }

    if (this->state.changeSpeed3d.z != 0.0001f) {
      this->state.speed3d.z = this->state.changeSpeed3d.z;
    }

    if (this->state.changeAccel3d.x != 0.0001f) {
      this->state.deltaPosAccel.x = this->state.changeAccel3d.x;
    }

    if (this->state.changeAccel3d.y != 0.0001f) {
      this->state.deltaPosAccel.y = this->state.changeAccel3d.y;
    }

    if (this->state.changeAccel3d.z != 0.0001f) {
      this->state.deltaPosAccel.z = this->state.changeAccel3d.z;
    }
  }

  this->state.speed3d += this->state.deltaPosAccel;

  this->state.widthSpeed += this->state.widthAccel;
  this->state.heightSpeed += this->state.heightAccel;
  this->state.longSpeed += this->state.longAccel;
  this->state.latiSpeed += this->state.latiAccel;

  this->state.speed += this->state.accel;

  if ((this->state.pattern & 0x400u) != 0) {
    this->state.speed3d = {0.0f, 0.0f, 0.0f};
    Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
    this->state.deltaPos += this->state.speed3d;
  } else if ((this->state.pattern & 0x100u) != 0) {
    this->state.deltaPos += this->state.speed3d;
  } else {
    Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
    this->state.deltaPos += this->state.speed3d;
  }

  if ((this->state.pattern & 0x400u) != 0) {
    if (g_masterReachDistance >= this->CalcDist(this->state.master->deltaPos.x, this->state.master->deltaPos.z)) {
      this->state.masterReached = 1;
      return false;
    }

    this->state.longitude = this->render.angle;
  }

  this->placement.position = origin + this->state.deltaPos;
  const float height = this->state.heightSize + this->state.heightSpeed;
  this->state.widthSize += this->state.widthSpeed;
  this->state.longitude += this->state.longSpeed;
  float& heightSize = this->state.heightSize;
  heightSize = height;
  this->state.latitude += this->state.latiSpeed;

  if (this->state.heightSize > this->state.maxHeightSize) {
    this->state.heightAccel = 0;
    this->state.heightSpeed = 0;
  }

  auto& rotation = this->state.rotTransform;
  float angle;

  if ((this->state.pattern & 0x200u) != 0) {
    const CView* view = g_modeMgr.GetGameMode()->camera;
    rotation.MakeZRotation(view->camera.pitch);
    angle = this->render.angle;
  } else {
    if ((this->state.pattern & 0x40u) != 0) {
      const CGameMode* mode = g_modeMgr.GetGameMode();
      this->state.longitude = mode->camera->camera.yaw + g_cameraYawOffset;
      this->state.roll = mode->camera->camera.pitch;
      rotation.MakeXRotation(GetRadian(static_cast<int>(this->state.latitude)));
      rotation.AppendZRotation(GetRadian(static_cast<int>(this->state.roll)));
    } else {
      rotation.MakeZRotation(GetRadian(static_cast<int>(this->state.roll)));
      rotation.AppendXRotation(GetRadian(static_cast<int>(this->state.latitude)));
    }

    angle = this->state.longitude;
  }

  const float yaw = GetRadian(static_cast<int>(angle));
  rotation.AppendYRotation(yaw);

  if ((this->state.pattern & 2u) != 0) {
    this->state.v1 = this->state.chCnt / 10.0f;
    this->state.v2 = this->state.v1 + 1.0f;

    if (++this->state.chCnt == 10) {
      this->state.chCnt = 0;
    }
  }

  if ((this->state.pattern & 0x10u) != 0) {
    this->state.master->deltaPos = this->state.deltaPos2 + this->state.deltaPos;
  }

  if ((this->state.pattern & 4u) != 0 && this->placement.position.y > g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z)) {
    this->state.pattern &= ~4u;
    int durationState[2] = {this->state.duration, this->state.duration - 25};
    const int& newStateCnt = durationState[1];
    this->state.stateCnt = newStateCnt;
    this->state.speed = 0;
    this->state.master->flag = 1;
  }

  if ((this->state.pattern & 0x20u) != 0 && this->state.stateCnt % static_cast<int>(this->state.type) == 0) {
    this->state.heightSpeed *= -1.0f;
  }

  if ((this->state.pattern & 0x800u) != 0 && (this->state.red == 254 || this->state.blue == 254 || this->state.green == 254)) {
    if (this->state.RGBCycleDelay != 0) {
      ++this->state.RGBCycleCnt;
    }

    if (this->state.RGBCycleDelay == this->state.RGBCycleCnt) {
      this->state.red += this->state.redSpeed;
      this->state.green += this->state.greenSpeed;
      this->state.blue += this->state.blueSpeed;
      this->state.RGBCycleCnt = 0;
    }
  } else {
    this->state.red += this->state.redSpeed;
    this->state.green += this->state.greenSpeed;
    this->state.blue += this->state.blueSpeed;
  }

  if ((this->state.pattern & 0x800u) != 0) {
    if (this->state.red > 254) {
      this->state.red = 0;
    } else if (this->state.red < 0) {
      this->state.red = 254;
    }

    if (this->state.green > 254) {
      this->state.green = 0;
    } else if (this->state.green < 0) {
      this->state.green = 254;
    }

    if (this->state.blue > 254) {
      this->state.blue = 0;
    } else if (this->state.blue < 0) {
      this->state.blue = 254;
    }
  } else {
    if (this->state.red > 255) {
      this->state.red = 0;
    } else if (this->state.red < 0) {
      this->state.red = 255;
    }

    if (this->state.green > 255) {
      this->state.green = 255;
    } else if (this->state.green < 0) {
      this->state.green = 0;
    }

    if (this->state.blue > 255) {
      this->state.blue = 255;
    } else if (this->state.blue < 0) {
      this->state.blue = 0;
    }
  }

  this->ProcessAlpha();

  if (this->state.stateCnt % this->state.animSpeed == 0) {
    const auto totalTexture = this->state.totalTexture;
    const auto next = this->render.curMotion + 1u;
    this->render.curMotion = next;

    if (this->state.repeatAnim == 0) {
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
  vector3d orgPos = this->state.orgPos + this->state.deltaPos2;

  const int frame = this->state.stateCnt;

  if (frame == this->state.changePoint) {
    this->state.speed3d.x = this->state.changeSpeed3d.x;
    this->state.speed3d.y = this->state.changeSpeed3d.y;
    this->state.speed3d.z = this->state.changeSpeed3d.z;
    this->state.deltaPosAccel.x = this->state.changeAccel3d.x;
    this->state.deltaPosAccel.y = this->state.changeAccel3d.y;
    this->state.deltaPosAccel.z = this->state.changeAccel3d.z;
  }

  this->state.speed += this->state.accel;
  this->state.sizeSpeed += this->state.sizeAccel;

  if ((this->state.pattern & 0x400u) != 0) {
    this->state.speed3d.x += this->state.deltaPosAccel.x;
    this->state.speed3d.y += this->state.deltaPosAccel.y;
    this->state.speed3d.z += this->state.deltaPosAccel.z;

    this->state.deltaPos += this->state.speed3d;
    this->state.roll += this->state.rollSpeed;
    this->state.size += this->state.sizeSpeed;
  } else if ((this->state.pattern & 1u) != 0 || frame > this->state.fadeInCnt) {
    Forward(this->state.speed3d, this->state.speed, this->state.transform.values);

    this->state.deltaPos += this->state.speed3d;
    this->state.roll += this->state.rollSpeed;
    this->state.size += this->state.sizeSpeed;
  }

  if ((this->state.pattern & 2u) != 0) {
    if (this->state.stateCnt % this->state.chCnt == 0) {
      this->state.chCnt = ClampedRandom(8) + 12;
      this->state.deltaPos3.x = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;
      this->state.deltaPos3.z = static_cast<float>(ClampedRandom(5) + 5) / 100.0f;

      if (ClampedRandom(2) == 0) {
        this->state.deltaPos3.x *= -1.0f;
      }

      if (ClampedRandom(2) == 0) {
        this->state.deltaPos3.z *= -1.0f;
      }
    }

    this->state.deltaPos.x += this->state.deltaPos3.x;
  }

  if ((this->state.pattern & 4u) != 0) {
    if (this->state.stateCnt % this->state.chCnt == 0) {
      this->state.speed = static_cast<float>(ClampedRandom(35) + 15) / 100.0f;
      this->state.longitude = (this->state.longitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->state.latitude = (this->state.latitude - 40.0f) + static_cast<float>(ClampedRandom(80));
      this->state.transform.MakeYRotation(GetRadian(static_cast<int>(this->state.longitude)));
      this->state.transform.AppendXRotation(GetRadian(static_cast<int>(this->state.latitude)));
      this->state.chCnt = ClampedRandom(10) + 5;
    }
  }

  if ((this->state.pattern & 8u) != 0) {
    if (this->state.stateCnt % this->state.chCnt == 0) {
      this->state.longitude = (this->state.longitude - g_fireflyModeFive) + static_cast<float>(ClampedRandom(10));
      this->state.latitude = (this->state.latitude - g_fireflyModeFive) + static_cast<float>(ClampedRandom(10));
      this->state.transform.MakeXRotation(GetRadian(static_cast<int>(this->state.latitude)));
      this->state.transform.AppendYRotation(GetRadian(static_cast<int>(this->state.longitude)));
      this->state.chCnt = ClampedRandom(15) + 5;
    }
  }

  this->placement.position = orgPos + this->state.deltaPos;

  if ((this->state.pattern & 0x20u) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->state.roll = this->render.angle - mode->camera->camera.yaw;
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
  this->state.orgPos = this->state.master->placement.position;

  this->state.radiusSpeed += this->state.radiusAccel;
  this->state.gravSpeed += this->state.gravAccel;
  this->state.longSpeed += this->state.longAccel;

  this->state.radius += this->state.radiusSpeed;
  this->state.longitude += this->state.longSpeed;
  this->state.deltaPos2.y += this->state.gravSpeed;
  this->state.orgPos += this->state.deltaPos2;
  this->state.roll += this->state.rollSpeed;

  if (this->state.stateCnt == this->state.changePoint) {
    this->state.gravSpeed = this->state.changeSpeed;
    this->state.gravAccel = this->state.changeAccel;
  }

  if (this->state.chRadiSpeed != 0) {
    int index = this->state.colorCycleIndex;
    const std::uint32_t count = static_cast<std::uint32_t>(this->state.chPoint.size());

    if (index < 0 || static_cast<std::uint32_t>(index) >= count) {
      this->state.colorCycleIndex = 0;
      index = 0;
    }

    if (static_cast<float>(this->state.stateCnt) == this->state.chPoint[index]) {
      this->state.radiusSpeed = this->state.chVal1[index];
      this->state.radiusAccel = this->state.chVal2[index];
      this->state.colorCycleIndex = index + 1;
    }
  }

  this->state.transform.MakeYRotation(GetRadian(static_cast<int>(this->state.longitude)));
  Forward(this->state.deltaPos, this->state.radius, this->state.transform.values);
  this->placement.position = this->state.orgPos + this->state.deltaPos;
  this->state.size += this->state.sizeSpeed;

  this->state.latitude += this->state.latiSpeed;
  this->state.transform.AppendZRotation(this->state.latitude);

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
  auto& rotation = this->state.rotTransform;
  const vector3d point = this->state.master->placement.position + this->state.deltaPos2;
  const int roll = static_cast<int>(this->state.roll);
  this->state.orgPos = point;

  this->state.speed += this->state.accel;
  this->state.latitude += this->state.latiSpeed;
  this->state.latiSpeed += this->state.latiAccel;
  this->state.gravSpeed += this->state.gravAccel;

  Forward(this->state.speed3d, this->state.speed - this->state.gravSpeed, this->state.transform.values);
  rotation.MakeTransform(this->state.rotAxis, GetRadian(roll));
  Lift(this->state.deltaPos3, this->state.latitude, rotation.values);

  this->state.size += this->state.sizeSpeed;
  this->state.deltaPos -= this->state.speed3d;
  this->placement.position = this->state.orgPos + this->state.deltaPos + this->state.deltaPos3;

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

  for (int index = this->state.numSegment - 1; index > 0; --index) {
    this->state.records[index].position = this->state.records[index - 1].position;
    this->state.records[index].corners[0] = this->state.records[index - 1].corners[0];
    this->state.records[index].corners[1] = this->state.records[index - 1].corners[1];
    this->state.records[index].corners[2] = this->state.records[index - 1].corners[2];
    this->state.records[index].corners[3] = this->state.records[index - 1].corners[3];
    this->state.records[index].radius = this->state.records[index - 1].radius;
    this->state.records[index].angle = this->state.records[index - 1].angle;
    std::memcpy(this->state.records[index].matrix, this->state.records[index - 1].matrix, sizeof(this->state.records[index].matrix));

    level = this->state.alpha / static_cast<float>(this->state.numSegment);
    this->state.records[index].alpha = this->state.alpha - static_cast<float>(index) * level;
    this->state.records[index].color = (static_cast<int>(this->state.records[index].alpha) << 24) + (static_cast<unsigned char>(this->state.red) << 16) +
                                        (static_cast<unsigned char>(this->state.green) << 8) + static_cast<unsigned char>(this->state.blue);

    level = this->state.size / static_cast<float>(this->state.numSegment);
    this->state.records[index].scale = this->state.size - static_cast<float>(index) * level / 2.0f;
  }

  this->state.records[0].position = this->placement.position;
  this->state.records[0].corners[0] = this->state.segPos[0];
  this->state.records[0].corners[1] = this->state.segPos[1];
  this->state.records[0].corners[2] = this->state.segPos[2];
  this->state.records[0].corners[3] = this->state.segPos[3];
  this->state.records[0].radius = this->state.radius;
  this->state.records[0].scale = this->state.size;
  this->state.records[0].angle = this->state.longitude;
  std::memcpy(this->state.records[0].matrix, this->state.transform.values, sizeof(this->state.records[0].matrix));
  this->state.records[0].alpha = this->state.alpha;
  this->state.records[0].color = (static_cast<int>(this->state.records[0].alpha) << 24) + (static_cast<unsigned char>(this->state.red) << 16) +
                                  (static_cast<unsigned char>(this->state.green) << 8) + static_cast<unsigned char>(this->state.blue);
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

// INLINED
static __forceinline void SpinDown(float& angle) {
  angle -= 1.0f;

  if (angle < 0.0f) {
    angle += 360.0f;
  }
}

// INLINED
static __forceinline void WaveSlotHeights(EffectPrimitiveSlot& slot, int index, float amplitude, const int& steps) {
  for (int value = 0; value < 21; ++value) {
    int phase;
    if (index * 45 < 90) {
      phase = (slot.process + index * 90) % steps;
    } else {
      phase = (slot.process + index * 45) * 2 % steps;
    }
    const float base = slot.maxHeight;
    slot.height[value] = base;
    slot.height[value] = g_sinTable[value * 9] * slot.maxHeight * amplitude * g_sinTable[phase] + base;
  }
}

// INLINED
static __forceinline void WaveSlotHeightsFixed(EffectPrimitiveState& state, EffectPrimitiveSlot& slot, int index, float amplitude) {
  for (int value = 0; value < 21; ++value) {
    int phase;
    if (index * 45 < 90) {
      phase = (slot.process + index * 90) % 360;
    } else {
      phase = (slot.process + index * 45) * 2 % 360;
    }
    const float base = slot.maxHeight;
    state.slots[index].height[value] = base;
    state.slots[index].height[value] = g_sinTable[value * 9] * slot.maxHeight * amplitude * g_sinTable[phase] + base;
  }
}

// OFFSET: 0x00BB9FA0
// FUNCTION: fn_19787
bool CEffectPrim::PrimAcidDemon() {
  this->placement.position = this->state.master->placement.position;

  const int middle = (21 - 1) / 2;
  const int m2 = 90 / middle;

  for (int ec = 0; ec < 4; ++ec) {
  auto& slots = this->state.slots;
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
  FaceCamera(this->state.slots);

  if (this->state.slots[0].flag1[4] == HALO_LAYER_FOLLOW_MASTER) {
    FollowMaster(*this);
  }

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    if (++this->state.slots[index].process <= 0) {
      continue;
    }

    if (this->state.slots[index].flag1[4] == HALO_LAYER_TIGHT_RAISED) {
      if (this->state.slots[index].process < 20) {
        this->state.slots[index].height[1] += 13.0f;

        if (this->state.slots[index].height[1] >= 33.0f) {
          this->state.slots[index].height[1] = 33.0f;
        }

        this->state.slots[index].height[2] += 13.0f;

        if (this->state.slots[index].height[2] >= 56.0f) {
          this->state.slots[index].height[2] = 56.0f;
        }

        this->state.slots[index].height[3] += 13.0f;

        if (this->state.slots[index].height[3] >= 79.0f) {
          this->state.slots[index].height[3] = 79.0f;
        }

        this->state.slots[index].height[4] += 13.0f;

        if (this->state.slots[index].height[4] >= 102.0f) {
          this->state.slots[index].height[4] = 102.0f;
        }

        this->state.slots[index].height[5] += 13.0f;

        if (this->state.slots[index].height[5] >= 125.0f) {
          this->state.slots[index].height[5] = 125.0f;
        }

        this->state.slots[index].height[6] += 13.0f;

        if (this->state.slots[index].height[6] >= 148.0f) {
          this->state.slots[index].height[6] = 148.0f;
        }

        this->state.slots[index].height[7] += 13.0f;

        if (this->state.slots[index].height[7] >= 171.0f) {
          this->state.slots[index].height[7] = 171.0f;
        }

        this->state.slots[index].height[8] += 13.0f;

        if (this->state.slots[index].height[8] >= 194.0f) {
          this->state.slots[index].height[8] = 194.0f;
        }

        this->state.slots[index].height[9] += 13.0f;

        if (this->state.slots[index].height[9] >= 217.0f) {
          this->state.slots[index].height[9] = 217.0f;
        }

        this->state.slots[index].height[10] += 13.0f;

        if (this->state.slots[index].height[10] >= 240.0f) {
          this->state.slots[index].height[10] = 240.0f;
        }
      } else {
        for (int value = 1; value < 9; ++value) {
          this->state.slots[index].height[value] -= 2.0f;

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0.0f;
          }
        }

        if (this->state.slots[index].process > 100) {
          ShrinkLast(this->state.slots[index], 9, 1.005f);
          ShrinkLast(this->state.slots[index], 10, 1.005f);
        }
      }

      continue;
    }

    if (this->state.slots[index].process < 20) {
        this->state.slots[index].height[1] += 13.0f;

        if (this->state.slots[index].height[1] >= 70.0f) {
          this->state.slots[index].height[1] = 70.0f;
        }

        this->state.slots[index].height[2] += 13.0f;

        if (this->state.slots[index].height[2] >= 90.0f) {
          this->state.slots[index].height[2] = 90.0f;
        }

        this->state.slots[index].height[3] += 13.0f;

        if (this->state.slots[index].height[3] >= 110.0f) {
          this->state.slots[index].height[3] = 110.0f;
        }

        this->state.slots[index].height[4] += 13.0f;

        if (this->state.slots[index].height[4] >= 130.0f) {
          this->state.slots[index].height[4] = 130.0f;
        }

        this->state.slots[index].height[5] += 13.0f;

        if (this->state.slots[index].height[5] >= 150.0f) {
          this->state.slots[index].height[5] = 150.0f;
        }

        this->state.slots[index].height[6] += 13.0f;

        if (this->state.slots[index].height[6] >= 170.0f) {
          this->state.slots[index].height[6] = 170.0f;
        }

        this->state.slots[index].height[7] += 13.0f;

        if (this->state.slots[index].height[7] >= 190.0f) {
          this->state.slots[index].height[7] = 190.0f;
        }

        this->state.slots[index].height[8] += 13.0f;

        if (this->state.slots[index].height[8] >= 210.0f) {
          this->state.slots[index].height[8] = 210.0f;
        }

        this->state.slots[index].height[9] += 13.0f;

        if (this->state.slots[index].height[9] >= 230.0f) {
          this->state.slots[index].height[9] = 230.0f;
        }

        this->state.slots[index].height[10] += 13.0f;

        if (this->state.slots[index].height[10] >= 250.0f) {
          this->state.slots[index].height[10] = 250.0f;
        }
    } else {
      for (int value = 1; value < 10; ++value) {
        this->state.slots[index].height[value] -= 5.0f;

        if (this->state.slots[index].height[value] < 0.0f) {
          this->state.slots[index].height[value] = 0.0f;
        }
      }

      if (this->state.slots[index].process > (this->state.slots[index].flag1[4] != HALO_LAYER_TIGHT_RAISED_QUICK_FADE ? 140 : 25)) {
        ShrinkLast(this->state.slots[index], 10, 1.01f);
      }
    }

    if (this->state.slots[index].process < 50 && this->state.slots[index].flag1[4] != HALO_LAYER_TIGHT_RAISED_QUICK_FADE) {
      this->state.slots[index].distance -= 0.1f;
    }
  }

  return true;
}

// OFFSET: 0x00BBD230
// FUNCTION: fn_48904
void CEffectPrim::PrimElectric() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    const int process = ++this->state.slots[index].process;

    if (process <= 0) {
      continue;
    }

    this->state.slots[index].distance += 0.4f;

    if (this->state.slots[index].distance > 15.0f) {
      this->state.slots[index].alphaB -= 2;
    }

    if (process <= 25) {
      const int roll = rand() % 4;
      this->state.slots[index].alphaB += static_cast<std::int16_t>((roll >= 0 ? roll : 0) + 5);
    }

    if (this->state.slots[index].alphaB < 0) {
      this->state.slots[index].alphaB = 0;
    }

    if (this->state.slots[index].process == 1) {
      auto& slots = this->state.slots;
      for (int step = 0; step < 21; ++step) {
        this->state.slots[index].height[0] += 9.0f;

        if (this->state.slots[index].height[0] > 180.0f) {
          this->state.slots[index].height[0] = 180.0f;
        } else {
          for (int value = static_cast<int>(this->state.slots[index].vecTNow.y); value >= 1; value--) {
            this->state.slots[index].height[value] = this->state.slots[index].height[value - 1];
            slots[index].flag1[value] = slots[index].flag1[value - 1];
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
    if (this->state.slots[index].life != 1) {
      continue;
    }

    if (++this->state.slots[index].process <= 0) {
      continue;
    }

    this->state.slots[index].distance += 0.6f;

    if (this->state.slots[index].process <= 10) {
      const int boost = std::rand() % 6;
      this->state.slots[index].alphaB += static_cast<std::int16_t>((boost >= 0 ? boost : 0) + 15);
    }

    if (this->state.slots[index].process > 20) {
      this->state.slots[index].alphaB -= 5;
    }

    if (this->state.slots[index].alphaB < 0) {
      this->state.slots[index].alphaB = 0;
    }

    if (this->state.slots[index].process == 1) {
      for (int step = 21; step != 0; --step) {
        this->state.slots[index].height[0] += 18.0f;

        if (this->state.slots[index].height[0] >= 360.0f) {
          this->state.slots[index].height[0] -= 360.0f;
          continue;
        }

        for (int value = static_cast<int>(this->state.slots[index].vecTNow.y); value >= 1; --value) {
          this->state.slots[index].height[value] = this->state.slots[index].height[value - 1];
        }
      }
    } else {
      for (int value = 0; static_cast<float>(value) <= this->state.slots[index].vecTNow.y; ++value) {
        this->state.slots[index].height[value] += 8.0f;

        if (this->state.slots[index].height[value] >= 360.0f) {
          this->state.slots[index].height[value] -= 360.0f;
        }

        if (this->state.slots[index].height[value] < 0.0f) {
          this->state.slots[index].height[value] += 360.0f;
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
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      const float sinwave = g_sinTable[(this->state.slots[index].process % 90) * 4] * 2.5f;
      this->state.slots[index].maxHeight = this->state.slots[index].vecTNow.y + sinwave;

      if (this->state.slots[index].riseAngle >= 360) {
        this->state.slots[index].riseAngle -= 360;
      }

      if (this->state.slots[index].riseAngle < 0) {
        this->state.slots[index].riseAngle += 360;
      }

      if (this->state.slots[index].process > 110) {
        this->state.slots[index].alphaB -= 1;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }
      } else if (this->state.slots[index].process < 20) {
        this->state.slots[index].alphaB += 5;

        if (this->state.slots[index].alphaB > 180) {
          this->state.slots[index].alphaB = 180;
        }
      }

      for (int value = 0; value < 21; ++value) {
        if (this->state.slots[index].flag1[value] == 0) {
          const int sinLimit = 90 + (value - middle) * m2;

          if (this->state.slots[index].process <= 90) {
            this->state.slots[index].height[value] = this->state.slots[index].maxHeight * g_sinTable[sinLimit] * g_sinTable[this->state.slots[index].process];
          } else {
            this->state.slots[index].height[value] = this->state.slots[index].maxHeight * g_sinTable[sinLimit];
          }

          if (this->state.slots[index].height[value] > this->state.slots[index].maxHeight * g_sinTable[sinLimit]) {
            this->state.slots[index].height[value] = this->state.slots[index].maxHeight * g_sinTable[sinLimit];
            this->state.slots[index].flag1[value] = 1;
          }

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0.0f;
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
    if (this->state.slots[index].life > 0) {
      this->state.slots[index].process++;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].flag1[0] == 13) {
        if (this->state.slots[index].process <= 40) {
          this->state.slots[index].alphaB += 1;
        }

        if (this->state.slots[index].alphaB <= 0) {
          this->state.slots[index].alphaB = 0;
        }
      } else if (this->state.slots[index].flag1[0] >= 11) {
        if (this->state.slots[index].process <= 40) {
          this->state.slots[index].alphaB += 1;
        } else if (this->state.slots[index].process > 140) {
          this->state.slots[index].alphaB -= 1;
        }

        if (this->state.slots[index].alphaB <= 0) {
          this->state.slots[index].alphaB = 0;
        }
      }

      if (index == 1 || index == 3) {
        phase = this->state.slots[index].process;
        phase %= 720;
        phase /= 2;

        this->state.slots[index].maxHeight = this->state.slots[index].height[0];
        this->state.slots[index].maxHeight += g_sinTable[phase] * 0.5f;
      }
    }
  }
}

// OFFSET: 0x00BBFDD0
// FUNCTION: fn_19819
bool CEffectPrim::PrimMapParticle() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      for (int value = 0; value < 4; value += 2) {
        if (this->state.slots[index].height[value + 1] > this->state.slots[index].height[value]) {
          this->state.slots[index].height[value] += 1.0f;

          if (this->state.slots[index].height[value] > 359.0f) {
            this->state.slots[index].height[value] = 359.0f;
          }

          if (this->state.slots[index].height[value] > this->state.slots[index].height[value + 1]) {
            this->state.slots[index].height[value + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->state.slots[index].height[value])));
          }
        } else {
          this->state.slots[index].height[value] -= 1.0f;

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0.0f;
          }

          if (this->state.slots[index].height[value] <= this->state.slots[index].height[value + 1]) {
            this->state.slots[index].height[value + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->state.slots[index].height[value])));
          }
        }
      }

      for (int value = 4; value < 8; ++value) {
        this->state.slots[index].height[value] -= 1.0f;

        if (this->state.slots[index].height[value] < 0.0f) {
          this->state.slots[index].height[value] += 360.0f;
        }
      }

      this->state.slots[index].vecBPre.x = g_sinTable[static_cast<int>(this->state.slots[index].height[4])] * 20.0f;
      this->state.slots[index].vecBPre.z = g_cosTable[static_cast<int>(this->state.slots[index].height[4])] * 20.0f;

      this->state.slots[index].vecBNow.x = g_sinTable[static_cast<int>(this->state.slots[index].height[5])] * 20.0f;
      this->state.slots[index].vecBNow.z = g_cosTable[static_cast<int>(this->state.slots[index].height[5])] * 20.0f;

      this->state.slots[index].vecTPre.x = g_sinTable[static_cast<int>(this->state.slots[index].height[6])] * 20.0f;
      this->state.slots[index].vecTPre.z = g_cosTable[static_cast<int>(this->state.slots[index].height[6])] * 20.0f;

      this->state.slots[index].vecTNow.x = g_sinTable[static_cast<int>(this->state.slots[index].height[7])] * 20.0f;
      this->state.slots[index].vecTNow.z = g_cosTable[static_cast<int>(this->state.slots[index].height[7])] * 20.0f;

      if (this->state.slots[index].vecBPre.y < 0.0f) {
        this->state.slots[index].vecBPre.x += 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
        this->state.slots[index].vecBPre.z += 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];
      }

      if (this->state.slots[index].vecBNow.y < 0.0f) {
        this->state.slots[index].vecBNow.x -= 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
        this->state.slots[index].vecBNow.z -= 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];
      }

      if (this->state.slots[index].vecTPre.y < 0.0f) {
        this->state.slots[index].vecTPre.x += 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
        this->state.slots[index].vecTPre.z -= 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];
      }

      if (this->state.slots[index].vecTNow.y < 0.0f) {
        this->state.slots[index].vecTNow.x -= 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
        this->state.slots[index].vecTNow.z += 2.5f * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC02F0
// FUNCTION: fn_19820
void CEffectPrim::PrimParticleSpread() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    float speed;

    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      speed = this->state.slots[index].maxHeight * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];
      this->state.slots[index].vecBPre.y -= speed;
      speed = this->state.slots[index].maxHeight * g_cosTable[static_cast<int>(this->state.slots[index].height[2])];
      this->state.slots[index].vecBPre.x += speed * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
      this->state.slots[index].vecBPre.z += speed * g_cosTable[static_cast<int>(this->state.slots[index].height[0])];

      speed = this->state.slots[index].maxHeight * g_sinTable[static_cast<int>(this->state.slots[index].height[6])];
      this->state.slots[index].vecBNow.y -= speed;
      speed = this->state.slots[index].maxHeight * g_cosTable[static_cast<int>(this->state.slots[index].height[6])];
      this->state.slots[index].vecBNow.x += speed * g_sinTable[static_cast<int>(this->state.slots[index].height[4])];
      this->state.slots[index].vecBNow.z += speed * g_cosTable[static_cast<int>(this->state.slots[index].height[4])];

      speed = this->state.slots[index].maxHeight * g_sinTable[static_cast<int>(this->state.slots[index].height[10])];
      this->state.slots[index].vecTPre.y -= speed;
      speed = this->state.slots[index].maxHeight * g_cosTable[static_cast<int>(this->state.slots[index].height[10])];
      this->state.slots[index].vecTPre.x += speed * g_sinTable[static_cast<int>(this->state.slots[index].height[8])];
      this->state.slots[index].vecTPre.z += speed * g_cosTable[static_cast<int>(this->state.slots[index].height[8])];

      if (this->state.slots[index].process > 25) {
        this->state.slots[index].maxHeight *= 0.9f;

        for (int value = 12; value < 15; ++value) {
          this->state.slots[index].height[value] -= 6.0f;

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0.0f;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BC0540
// FUNCTION: fn_19821
void CEffectPrim::PrimParticleUp() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  int index = 0;
  for (int flash = 36; flash > 8; flash -= 7, ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process <= 0) {
      continue;
    }

    this->state.slots[index].fullDisplayAngle -= 5;

    if (this->state.slots[index].fullDisplayAngle < 0) {
      this->state.slots[index].fullDisplayAngle += 360;
    }

    if (this->state.slots[index].process == 1) {
      this->state.slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
    } else if (this->state.slots[index].process <= 10) {
      this->state.slots[index].alphaB += 15;
    } else {
      if (this->state.slots[index].flag1[1] == 1) {
        if (this->state.slots[index].process == flash - 1 || this->state.slots[index].process == flash) {
          this->state.slots[index].flag1[0] = 1;
        } else {
          this->state.slots[index].flag1[0] = 0;
        }
      }

      this->state.slots[index].alphaB -= 3;

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
        this->state.slots[index].life = 0;
      }
    }

    this->state.slots[index].vecBNow.y -= this->state.slots[index].height[2];
    this->state.slots[index].vecBNow.x += this->state.slots[index].height[1] * g_cosTable[this->state.slots[index].rotStart];
    this->state.slots[index].vecBNow.z += this->state.slots[index].height[1] * g_sinTable[this->state.slots[index].rotStart];
  }
}

// OFFSET: 0x00BC07F0
// FUNCTION: fn_19823
bool CEffectPrim::PrimPeongUp() {
  FaceCamera(this->state.slots);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    if (++this->state.slots[index].process <= 0) {
      continue;
    }

    const std::int16_t alpha = static_cast<std::int16_t>(this->state.slots[index].alphaB + (this->state.slots[index].process >= 30 ? -2 : 5));
    this->state.slots[index].alphaB = alpha;

    if (alpha < 0) {
      this->state.slots[index].alphaB = 0;
    }

    DriftSlotAngles(this->state.slots[index], 2, 3.0f, 2.0f);

    float height = this->state.slots[index].vecBPre.y;

    if (height < 0.0f) {
      this->state.slots[index].vecBPre.x += g_sinTable[static_cast<int>(this->state.slots[index].height[0])] * 0.03f;
      this->state.slots[index].vecBPre.z += g_sinTable[static_cast<int>(this->state.slots[index].height[2])] * 0.03f;
    }

    this->state.slots[index].vecBPre.y = height - this->state.slots[index].maxHeight;
  }

  return true;
}

// OFFSET: 0x00BC0AE0
// FUNCTION: fn_19825
void CEffectPrim::PrimPokJuk() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  int trailPeriod = 3;
  int beatPeriod = 20;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process > 0) {
        if (this->state.slots[index].process % trailPeriod == 0) {
          this->state.slots[index].vecTPre = this->state.slots[index].vecTNow;
          this->state.slots[index].vecTNow = this->state.slots[index].vecBPre;
          this->state.slots[index].vecBPre = this->state.slots[index].vecBNow;
        }

        if (this->state.slots[index].process <= 160 + 20 + this->state.slots[index].flag1[2] && this->state.slots[index].process >= 160 + this->state.slots[index].flag1[2]) {
          char per;

          per = static_cast<char>(this->state.slots[index].process % beatPeriod);

          if (per == 15 || per == 19) {
            this->state.slots[index].flag1[3] = 1;
          } else if (per == 17) {
            this->state.slots[index].flag1[3] = 2;
          } else {
            this->state.slots[index].flag1[3] = 0;
          }
        } else {
          this->state.slots[index].flag1[3] = 0;
        }

        this->state.slots[index].rotStart += 5;

        if (this->state.slots[index].rotStart >= 360) {
          this->state.slots[index].rotStart -= 360;
        }

        if (this->state.slots[index].flag1[1] == 0) {
          this->state.slots[index].vecBNow.y -= 0.25f;

          if (this->state.slots[index].process > 154) {
            this->state.slots[index].flag1[1] = 1;
            this->state.slots[index].alphaB = 250;
          }
        } else if (this->state.slots[index].flag1[1] == 1) {
          float rx;
          float cs1;
          float sn1;

          sn1 = g_sinTable[this->state.slots[index].fullDisplayAngle];
          cs1 = g_cosTable[this->state.slots[index].fullDisplayAngle];

          this->state.slots[index].vecBNow.y += sn1 * this->state.slots[index].distance;

          rx = cs1 * this->state.slots[index].distance;

          cs1 = g_cosTable[this->state.slots[index].riseAngle];
          sn1 = g_sinTable[this->state.slots[index].riseAngle];

          this->state.slots[index].vecBNow.y += 0.02f;

          this->state.slots[index].vecBNow.x += cs1 * rx;
          this->state.slots[index].vecBNow.z += sn1 * rx;

          this->state.slots[index].distance *= 0.98f;
          this->state.slots[index].alphaB -= 1;

          if (ClampedRandom(2) == 0) {
            this->state.slots[index].alphaB -= 1;
          }

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        if (this->state.slots[index].process > 2000) {
          this->state.slots[index].process = 0;
          this->state.slots[index].flag1[1] = 0;
          this->state.slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
          this->state.slots[index].vecBNow = this->placement.position;
          this->state.slots[index].vecBNow.x -= 15.0f;
          this->state.slots[index].distance = 0.4f + static_cast<float>(ClampedRandom(100)) * 0.004f;
        }
      }
    }
  }
}

// OFFSET: 0x00BC1F80
// FUNCTION: fn_19832
void CEffectPrim::PrimSTIN4() {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  EffectPrimitiveSlot* slots = this->state.slots;

  for (int index = 0; index < 1; ++index) {
    EffectPrimitiveSlot& slot = slots[index];

    if (slot.life != 1 || ++slot.process <= 0) {
      continue;
    }

    const CRenderObject* target;

    if (this->state.deltaPos.y == static_cast<float>(g_session.m_aid)) {
      target = static_cast<const CRenderObject*>(gameMode->scene->player);
    } else {
      target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->state.deltaPos.y));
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
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;
    ++this->state.slots[index].riseAngle;

    if (this->state.slots[index].riseAngle >= 360) {
      this->state.slots[index].riseAngle -= 360;
    }

    this->state.slots[index].height[0] = -9.0f - static_cast<float>(this->state.slots[1].alphaT - 115) * 0.17f;
    this->state.slots[index].fullDisplayAngle = static_cast<std::int16_t>(static_cast<int>(g_sinTable[this->state.slots[index].riseAngle] * 20.0f + 20.0f));

    if (index == 0 || index == 2) {
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      this->state.slots[index].rotStart = static_cast<std::int16_t>(static_cast<int>(player->render.angle + 135.0f));
    } else if (index == 1 || index == 3) {
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      this->state.slots[index].rotStart = static_cast<std::int16_t>(static_cast<int>(player->render.angle + 45.0f));
    }
  }
}

// OFFSET: 0x00BC3720
// FUNCTION: fn_19837
bool CEffectPrim::PrimSoulParticle() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      for (int value = 0; value < 12; value += 2) {
        if (this->state.slots[index].height[value + 1] > this->state.slots[index].height[value]) {
          this->state.slots[index].height[value] += 3.0f;

          if (this->state.slots[index].height[value] > 359.0f) {
            this->state.slots[index].height[value] = 359.0f;
          }

          if (this->state.slots[index].height[value] > this->state.slots[index].height[value + 1]) {
            this->state.slots[index].height[value + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->state.slots[index].height[value])));
          }
        } else {
          this->state.slots[index].height[value] -= 2.0f;

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0.0f;
          }

          if (this->state.slots[index].height[value] <= this->state.slots[index].height[value + 1]) {
            this->state.slots[index].height[value + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->state.slots[index].height[value])));
          }
        }
      }

      for (int value = 12; value < 15; ++value) {
        if (this->state.slots[index].process < 10) {
          this->state.slots[index].height[value] += 20.0f;
        } else if (this->state.slots[index].process > 30) {
          this->state.slots[index].height[value] -= 3.0f;

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0.0f;
          }
        }
      }

      if (this->state.slots[index].vecBPre.y < 0.0f) {
        this->state.slots[index].vecBPre.x += this->state.slots[index].maxHeight * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
        this->state.slots[index].vecBPre.z += this->state.slots[index].maxHeight * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];
      }

      this->state.slots[index].vecBPre.y -= this->state.slots[index].maxHeight;

      if (this->state.slots[index].vecBNow.y < 0.0f) {
        this->state.slots[index].vecBNow.x -= this->state.slots[index].maxHeight * g_sinTable[static_cast<int>(this->state.slots[index].height[4])];
        this->state.slots[index].vecBNow.z -= this->state.slots[index].maxHeight * g_sinTable[static_cast<int>(this->state.slots[index].height[6])];
      }

      {
        const float y = this->state.slots[index].vecBNow.y;
        this->state.slots[index].vecBNow.y = y + this->state.slots[index].maxHeight;
      }

      if (this->state.slots[index].vecTPre.y < 0.0f) {
        this->state.slots[index].vecTPre.x += this->state.slots[index].maxHeight * 1.2f * g_sinTable[static_cast<int>(this->state.slots[index].height[8])];
        this->state.slots[index].vecTPre.z -= this->state.slots[index].maxHeight * 1.2f * g_sinTable[static_cast<int>(this->state.slots[index].height[10])];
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
    if (this->state.slots[index].life != 1) {
      continue;
    }

    const int process = this->state.slots[index].process + 1;
    this->state.slots[index].process = process;

    if (process <= 0) {
      continue;
    }

    if (process <= 25) {
      this->state.slots[index].alphaB += 2;
    } else if (process > 70) {
      this->state.slots[index].alphaB -= 2;
    }

    if (this->state.slots[index].alphaB < 0) {
      this->state.slots[index].alphaB = 0;
    }

    this->state.slots[index].distance *= 1.01f;
    ++this->state.slots[index].riseAngle;

    if (ClampedRandom(2) == 0) {
      ++this->state.slots[index].riseAngle;
    }

    if (this->state.slots[index].riseAngle >= 360) {
      this->state.slots[index].riseAngle -= 360;
    }

    this->state.slots[index].rotStart += this->state.slots[index].height[1];

    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
    }
  }
}

// OFFSET: 0x00BC4BF0
// FUNCTION: fn_19845
bool CEffectPrim::PrimTwilight() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process < 50) {
        this->state.slots[index].alphaB += 5;
      }

      if (this->state.slots[index].process > this->state.slots[index].rotStart) {
        this->state.slots[index].alphaB -= 5;
      }

      for (int i = 0; i < 4; i += 2) {
        if (this->state.slots[index].height[i + 1] > this->state.slots[index].height[i]) {
          this->state.slots[index].height[i] += 1.0f;

          if (this->state.slots[index].height[i] > 359.0f) {
            this->state.slots[index].height[i] = 359.0f;
          }

          if (this->state.slots[index].height[i] > this->state.slots[index].height[i + 1]) {
            this->state.slots[index].height[i + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->state.slots[index].height[i])));
          }
        } else {
          this->state.slots[index].height[i] -= 1.0f;

          if (this->state.slots[index].height[i] < 0.0f) {
            this->state.slots[index].height[i] = 0.0f;
          }

          if (this->state.slots[index].height[i] <= this->state.slots[index].height[i + 1]) {
            this->state.slots[index].height[i + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->state.slots[index].height[i])));
          }
        }
      }

      this->state.slots[index].vecBNow.x += 0.1f * g_sinTable[static_cast<int>(this->state.slots[index].height[0])];
      this->state.slots[index].vecBNow.z += 0.1f * g_sinTable[static_cast<int>(this->state.slots[index].height[2])];

      this->state.slots[index].height[8] += 1.0f;

      if (this->state.slots[index].height[8] >= 360.0f) {
        this->state.slots[index].height[8] -= 360.0f;
      }

      ++this->state.slots[index].fullDisplayAngle;

      if (this->state.slots[index].fullDisplayAngle >= 360) {
        this->state.slots[index].fullDisplayAngle -= 360;
      }
    }
  }

  return true;
}

// OFFSET: 0x00BC5440
// FUNCTION: fn_19847
__declspec(noinline) bool CEffectPrim::PrimWind() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process > 0) {
        this->state.slots[index].rotStart += 5;

        if (this->state.slots[index].rotStart >= 360) {
          this->state.slots[index].rotStart -= 360;
        }

        if (this->state.slots[index].alphaT == 2) {
          this->state.slots[index].fullDisplayAngle += 3;

          if (this->state.slots[index].fullDisplayAngle > 180) {
            this->state.slots[index].fullDisplayAngle = 180;
          }
        } else {
          this->state.slots[index].fullDisplayAngle += 3;

          if (this->state.slots[index].fullDisplayAngle > 120) {
            this->state.slots[index].fullDisplayAngle = 120;
          }
        }

        if (this->state.slots[index].alphaT == 1) {
          if (this->state.slots[index].process > 20) {
            this->state.slots[index].alphaB -= 2;

            if (this->state.slots[index].alphaB < 0) {
              this->state.slots[index].alphaB = 0;
            }
          }

          if (this->state.slots[index].process > 20) {
            this->state.slots[index].distance += 0.1f;
          }
        } else if (this->state.slots[index].alphaT == 2) {
          if (this->state.slots[index].process > 50) {
            this->state.slots[index].alphaB -= 1;

            if (this->state.slots[index].alphaB < 0) {
              this->state.slots[index].alphaB = 0;
            }
          }

          if (this->state.slots[index].process > 12) {
            this->state.slots[index].distance += 0.1f;
          }
        }

        if (this->state.slots[index].process > 1400) {
          if (this->state.slots[index].alphaT != 3) {
            this->state.slots[index].alphaB -= 3;
          }

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        if (this->state.slots[index].alphaT == 2) {
          if (this->state.slots[index].process < 12) {
            this->state.slots[index].alphaB += 1;
          }
        } else {
          if (this->state.slots[index].process < 12) {
            this->state.slots[index].alphaB += 10;

            if (this->state.slots[index].alphaB > 250) {
              this->state.slots[index].alphaB = 250;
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
  FaceCamera(this->state.slots);

  this->placement.position = this->state.master->placement.position;

  for (int ec = 0; ec < 4; ++ec) {
    float speed = 0.05f;
    ++this->state.slots[ec].process;
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    if (this->state.slots[ec].flag1[11] < 120) {
      ++this->state.slots[ec].flag1[11];
    }
    if (this->state.slots[ec].flag1[0] == DRIFTING_SQUARE_SINGLE_VERTICAL) {
      speed = 0.03f;
    } else {
      if (this->state.slots[ec].flag1[12] < 120) {
        ++this->state.slots[ec].flag1[12];
      }
      if (this->state.slots[ec].flag1[13] < 120) {
        ++this->state.slots[ec].flag1[13];
      }
      if (this->state.slots[ec].flag1[14] < 120) {
        ++this->state.slots[ec].flag1[14];
      }
    }

    DriftSlotAngles(this->state.slots[ec], 8, 3.0f, 2.0f);

    const char mode = this->state.slots[ec].flag1[0];
    if (mode == DRIFTING_SQUARE_SINGLE_VERTICAL) {
      this->state.slots[ec].vecBPre.y += g_sinTable[static_cast<int>(this->state.slots[ec].height[0])] * speed;
    } else {
      this->state.slots[ec].vecBPre.x += g_sinTable[static_cast<int>(this->state.slots[ec].height[0])] * speed;
      this->state.slots[ec].vecBPre.z += speed * g_sinTable[static_cast<int>(this->state.slots[ec].height[2])];
    }

    short reach = static_cast<short>(this->state.slots[ec].vecBPre.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->state.slots[ec].vecBPre.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if ((mode == DRIFTING_SQUARE_SINGLE_VERTICAL && this->state.slots[ec].process > 3000) || reach >= 30) {
      this->state.slots[ec].flag1[11] -= 2;
      if (this->state.slots[ec].flag1[11] <= 1) {
        if (mode == DRIFTING_SQUARE_SINGLE_VERTICAL) {
          this->state.slots[ec].process = 0;
          this->state.slots[ec].vecBPre.y = 0.0f;
          this->state.slots[ec].vecBPre.x = 0.0f;
          this->state.slots[ec].vecBPre.z = 0.0f;
        } else {
          this->state.slots[ec].vecBPre.x = static_cast<float>(std::rand() % 31 - 15);
          this->state.slots[ec].vecBPre.z = static_cast<float>(std::rand() % 31 - 15);
        }
      }
    } else {
      const int roll = mode == DRIFTING_SQUARE_SINGLE_VERTICAL ? std::rand() % 20 : std::rand() % 125;
      if (roll == 0 && this->state.slots[ec].flag1[11] > 100 && this->state.slots[ec].flag1[7] == 0) {
        this->state.slots[ec].flag1[7] = 1;
      }
      if (this->state.slots[ec].flag1[7] >= 1) {
        ++this->state.slots[ec].flag1[7];
        if (this->state.slots[ec].flag1[7] <= 90) {
          this->state.slots[ec].flag1[11] -= 6;
          if (this->state.slots[ec].flag1[11] < 0) {
            this->state.slots[ec].flag1[11] = 0;
          }
        } else if (this->state.slots[ec].flag1[7] < 120) {
          this->state.slots[ec].flag1[11] += 4;
          if (this->state.slots[ec].flag1[11] > 120) {
            this->state.slots[ec].flag1[11] = 120;
          }
        } else {
          this->state.slots[ec].flag1[7] = 0;
        }
      }
    }

    if (this->state.slots[ec].flag1[0] == DRIFTING_SQUARE_SINGLE_VERTICAL) {
      return true;
    }

    this->state.slots[ec].vecBNow.x -= speed * g_sinTable[static_cast<int>(this->state.slots[ec].height[4])];
    this->state.slots[ec].vecBNow.z -= speed * g_sinTable[static_cast<int>(this->state.slots[ec].height[6])];
    reach = static_cast<short>(this->state.slots[ec].vecBNow.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->state.slots[ec].vecBNow.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if (reach >= 30) {
      this->state.slots[ec].flag1[12] -= 2;
      if (this->state.slots[ec].flag1[12] <= 1) {
        this->state.slots[ec].vecBNow.x = static_cast<float>(std::rand() % 31 - 15);
        this->state.slots[ec].vecBNow.z = static_cast<float>(std::rand() % 31 - 15);
      }
    } else {
      if (std::rand() % 125 == 0 && this->state.slots[ec].flag1[12] > 100 && this->state.slots[ec].flag1[8] == 0) {
        this->state.slots[ec].flag1[8] = 1;
      }
      if (this->state.slots[ec].flag1[8] >= 1) {
        ++this->state.slots[ec].flag1[8];
        if (this->state.slots[ec].flag1[8] <= 90) {
          this->state.slots[ec].flag1[12] -= 6;
          if (this->state.slots[ec].flag1[12] < 0) {
            this->state.slots[ec].flag1[12] = 0;
          }
        } else if (this->state.slots[ec].flag1[8] < 120) {
          this->state.slots[ec].flag1[12] += 4;
          if (this->state.slots[ec].flag1[12] > 120) {
            this->state.slots[ec].flag1[12] = 120;
          }
        } else {
          this->state.slots[ec].flag1[8] = 0;
        }
      }
    }

    this->state.slots[ec].vecTPre.x += speed * g_sinTable[static_cast<int>(this->state.slots[ec].height[8])];
    this->state.slots[ec].vecTPre.z -= speed * g_sinTable[static_cast<int>(this->state.slots[ec].height[10])];
    reach = static_cast<short>(this->state.slots[ec].vecTPre.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->state.slots[ec].vecTPre.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if (reach > 30) {
      this->state.slots[ec].flag1[13] -= 2;
      if (this->state.slots[ec].flag1[13] <= 1) {
        this->state.slots[ec].vecTPre.x = static_cast<float>(std::rand() % 31 - 15);
        this->state.slots[ec].vecTPre.z = static_cast<float>(std::rand() % 31 - 15);
      }
    } else {
      if (std::rand() % 125 == 0 && this->state.slots[ec].flag1[13] > 100 && this->state.slots[ec].flag1[9] == 0) {
        this->state.slots[ec].flag1[9] = 1;
      }
      if (this->state.slots[ec].flag1[9] >= 1) {
        ++this->state.slots[ec].flag1[9];
        if (this->state.slots[ec].flag1[9] <= 90) {
          this->state.slots[ec].flag1[13] -= 6;
          if (this->state.slots[ec].flag1[13] < 0) {
            this->state.slots[ec].flag1[13] = 0;
          }
        } else if (this->state.slots[ec].flag1[9] < 120) {
          this->state.slots[ec].flag1[13] += 4;
          if (this->state.slots[ec].flag1[13] > 120) {
            this->state.slots[ec].flag1[13] = 120;
          }
        } else {
          this->state.slots[ec].flag1[9] = 0;
        }
      }
    }

    this->state.slots[ec].vecTNow.x -= speed * g_sinTable[static_cast<int>(this->state.slots[ec].height[12])];
    this->state.slots[ec].vecTNow.z += speed * g_sinTable[static_cast<int>(this->state.slots[ec].height[14])];
    reach = static_cast<short>(this->state.slots[ec].vecTNow.x);
    if (reach < 0) {
      reach = -reach;
    }
    if (reach < 30) {
      reach = static_cast<short>(this->state.slots[ec].vecTNow.z);
      if (reach < 0) {
        reach = -reach;
      }
    }
    if (reach > 30) {
      this->state.slots[ec].flag1[14] -= 2;
      if (this->state.slots[ec].flag1[14] <= 1) {
        this->state.slots[ec].vecTNow.x = static_cast<float>(std::rand() % 31 - 15);
        this->state.slots[ec].vecTNow.z = static_cast<float>(std::rand() % 31 - 15);
      }
    } else {
      if (std::rand() % 125 == 0 && this->state.slots[ec].flag1[14] > 100 && this->state.slots[ec].flag1[10] == 0) {
        this->state.slots[ec].flag1[10] = 1;
      }
      if (this->state.slots[ec].flag1[10] >= 1) {
        ++this->state.slots[ec].flag1[10];
        if (this->state.slots[ec].flag1[10] <= 90) {
          this->state.slots[ec].flag1[14] -= 6;
          if (this->state.slots[ec].flag1[14] < 0) {
            this->state.slots[ec].flag1[14] = 0;
          }
        } else if (this->state.slots[ec].flag1[10] < 120) {
          this->state.slots[ec].flag1[14] += 4;
          if (this->state.slots[ec].flag1[14] > 120) {
            this->state.slots[ec].flag1[14] = 120;
          }
        } else {
          this->state.slots[ec].flag1[10] = 0;
        }
      }
    }
  }

  return true;
}

// OFFSET: 0x00BBAA10
// FUNCTION: fn_19789
void CEffectPrim::PrimFadeInFollow() {
  FaceCamera(this->state.slots);
  this->placement.position = this->state.master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;
      if (this->state.slots[index].alphaB < 255) {
        ++this->state.slots[index].alphaB;
      }
    }
  }
}

// OFFSET: 0x00BBD390
// FUNCTION: fn_19804
void CEffectPrim::PrimAnimatedFlash() {
  FaceCamera(this->state.slots);

  for (int index = 0; index < 1; ++index) {
    EffectPrimitiveSlot& slot = this->state.slots[index];
    if (slot.life != 1) {
      continue;
    }

    const int process = slot.process + 1;
    slot.process = process;
    if (process % 4 == 0) {
      ++slot.flag1[0];
      if (slot.flag1[0] >= this->state.totalTexture) {
        slot.flag1[0] = 0;
      }
    }

    if (process < 30) {
      slot.alphaB += 10;
    } else if (process > 80) {
      slot.alphaB -= 3;
    }

    if (slot.alphaB >= 255) {
      slot.alphaB = 255;
    } else if (slot.alphaB < 0) {
      slot.alphaB = 0;
    }
  }
}

// OFFSET: 0x00BBBE40
// FUNCTION: fn_19798
void CEffectPrim::PrimBobbing() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life > 0) {
      this->state.slots[index].process++;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].flag1[0] == 11) {
        if (this->state.slots[index].process <= 40) {
          this->state.slots[index].alphaB += 1;
        } else if (this->state.slots[index].process > 140) {
          this->state.slots[index].alphaB -= 1;
        }

        if (this->state.slots[index].alphaB <= 0) {
          this->state.slots[index].alphaB = 0;
        }
      }

      int phase = this->state.slots[index].process;
      phase %= 360;
      this->state.slots[index].maxHeight = this->state.slots[index].height[0];
      this->state.slots[index].maxHeight += g_sinTable[phase] * 0.1f;
    }
  }
}

// OFFSET: 0x00BBE960
// FUNCTION: fn_19812
void CEffectPrim::PrimGrowFollow() {
  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life > 0) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process <= 0) {
        continue;
      }

      if (this->state.slots[index].process <= 10) {
        if (this->state.size == static_cast<float>(SIZED_SQUARE_FOREGROUND_BLUE)) {
          this->state.slots[index].alphaB += 6;
        } else {
          this->state.slots[index].alphaB += 2;
        }
      }

      this->state.slots[index].distance *= 1.07f;

      if (this->state.slots[index].process > 10 && --this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BC3BD0
// FUNCTION: fn_19839
void CEffectPrim::PrimSpinFade() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1 || ++this->state.slots[index].process <= 0) {
      continue;
    }

    const int turn = std::rand() % 3;
    this->state.slots[index].rotStart += (turn >= 0 ? turn : 0) + 3;
    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
    }

    if (this->state.slots[index].flag1[5] == 1) {
      if (this->state.slots[index].process > 120) {
        --this->state.slots[index].alphaB;
      }
    } else if (this->state.slots[index].flag1[5] != 10 && this->state.slots[index].process > 60) {
      --this->state.slots[index].alphaB;
    }

    if (this->state.slots[index].process <= 40) {
      ++this->state.slots[index].alphaB;
    }

    if (this->state.slots[index].alphaB < 0) {
      this->state.slots[index].alphaB = 0;
    }
  }
}

// OFFSET: 0x00BC4380
// FUNCTION: fn_19842
void CEffectPrim::PrimExpandPulse() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process > 0) {
      this->state.slots[index].distance = this->state.slots[index].height[0] + this->state.slots[index].distance;
    }

    if (this->state.slots[index].process >= 11 && this->state.slots[index].process <= 20) {
      if (this->state.slots[index].flag1[1] == 16) {
        this->state.slots[index].alphaB += 15;
      } else if (this->state.slots[index].flag1[1] == 24) {
        if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
          this->state.slots[index].alphaB += 8;
        } else {
          this->state.slots[index].alphaB += 15;
        }
      } else {
        this->state.slots[index].alphaB += 15;
      }
    } else {
      this->state.slots[index].alphaB -= 5;
      if (this->state.slots[index].alphaB <= 0) {
        this->state.slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BC17D0
// FUNCTION: fn_19829
void CEffectPrim::PrimPulseRing() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;

      if (this->state.slots[index].process > 0) {
        if (this->state.slots[index].height[3] == 0.0f) {
          this->state.slots[index].fullDisplayAngle += 1;
        } else {
          this->state.slots[index].fullDisplayAngle += 1;
        }

        if (this->state.slots[index].fullDisplayAngle >= 360) {
          this->state.slots[index].fullDisplayAngle -= 360;
        }

        const int angle = this->state.slots[index].fullDisplayAngle;

        if (this->state.slots[index].process > this->state.slots[index].alphaT) {
          this->state.slots[index].alphaB -= 2;

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        if (this->state.slots[index].height[3] == 0.0f) {
          this->state.slots[index].height[2] = this->state.slots[index].maxHeight * g_sinTable[angle] * 0.35f;
          this->state.slots[index].height[2] += this->state.slots[index].maxHeight * 0.65f;
        } else {
          this->state.slots[index].height[2] = this->state.slots[index].maxHeight * g_sinTable[angle] * 0.35f;
          this->state.slots[index].height[2] += this->state.slots[index].maxHeight * 0.65f;
        }

        if (this->state.slots[index].process < 90) {
          this->state.slots[index].height[2] *= g_sinTable[this->state.slots[index].process];
        }

        if (static_cast<float>(PULSE_RING_OSCILLATING_BLUE_CHANNEL) == this->state.slots[index].height[3]) {
          if (0.0f == this->state.slots[index].height[6]) {
            this->state.slots[index].height[5] += 1.0f;

            if (this->state.slots[index].height[5] > 200.0f) {
              this->state.slots[index].height[6] = 1.0f;
              this->state.slots[index].height[5] = 200.0f;
            }
          } else if (1.0f == this->state.slots[index].height[6]) {
            this->state.slots[index].height[5] -= 1.0f;

            if (this->state.slots[index].height[5] < 0.0f) {
              this->state.slots[index].height[6] = 0.0f;
              this->state.slots[index].height[5] = 0.0f;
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
    EffectPrimitiveSlot& slot = this->state.slots[index];

    if (slot.life != 1) {
      continue;
    }

    const int process = slot.process + 1;
    slot.process = process;
    if (this->state.accel != 99.0f) {
      slot.rotStart += 5;
    } else {
      slot.rotStart += 3;
    }

    if (slot.rotStart >= 360) {
      slot.rotStart -= 360;
    }

    slot.distance = Advanced(this->state.accel != 99.0f ? 0.3f : 0.1f, slot.distance);
    slot.riseAngle -= 1;
    if (this->state.accel != 99.0f) {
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
  FaceCamera(this->state.slots);
  this->placement.position = this->state.master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    if (this->state.slots[index].height[7] < static_cast<float>(FIELD_FIREFLY_MAP_CLOUD)) {
      ++this->state.slots[index].process;
      if (this->state.slots[index].flag1[2] == FIELD_PANEL_ANIMATED_WHITE && this->state.slots[index].process % 14 == 0) {
        ++this->state.slots[index].flag1[0];
        if (this->state.slots[index].flag1[0] > 5) {
          this->state.slots[index].flag1[0] = 0;
        }
      }

      if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_ALTITUDE_GATED_CLOUD)) {
        if (this->state.slots[index].process < 80 && this->placement.position.y < this->state.slots[index].height[6]) {
          this->state.slots[index].alphaB += 2;
        }
      } else if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_GROUND_LEVEL_CLOUD)) {
        if (this->state.slots[index].process < 80) {
          this->state.slots[index].alphaB += 2;
        }
      } else if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_TERRAIN_FOG)) {
        if (this->state.slots[index].process < 170) {
          ++this->state.slots[index].alphaB;
        }
      } else if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_LOW_SLOW_DARK_RED_CLOUD)) {
        if (this->state.slots[index].process < 80) {
          this->state.slots[index].alphaB += 2;
        }
      } else if (static_cast<float>(FIELD_FIREFLY_DARK_RED_CLOUD) == this->state.slots[index].height[7] || static_cast<float>(FIELD_FIREFLY_BLACK_CLOUD) == this->state.slots[index].height[7] ||
                 static_cast<float>(FIELD_FIREFLY_PALE_RED_CLOUD) == this->state.slots[index].height[7] || static_cast<float>(FIELD_FIREFLY_INDIGO_CLOUD) == this->state.slots[index].height[7]) {
        if (this->state.slots[index].process < 70) {
          ++this->state.slots[index].alphaB;
        }
      } else if (this->state.slots[index].process < 80) {
        this->state.slots[index].alphaB += 3;
      }

      if (this->state.slots[index].process > this->state.slots[index].rotStart && --this->state.slots[index].alphaB <= 0) {
        this->state.slots[index].process = 0;
        this->state.slots[index].alphaB = 0;

        vector3d& offset = this->state.slots[index].vecBNow;
        if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_ALTITUDE_GATED_CLOUD)) {
          if (this->placement.position.y > this->state.slots[index].height[6]) {
            this->state.slots[index].process = 300;
          }
          this->state.slots[index].vecBNow.x = static_cast<float>(ClampedRandom(300) - 150);
          this->state.slots[index].vecBNow.z = static_cast<float>(ClampedRandom(300) - 150);
        } else if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_GROUND_LEVEL_CLOUD)) {
          offset.x = static_cast<float>(ClampedRandom(300) - 150);
          offset.z = static_cast<float>(ClampedRandom(300) - 150);
        } else if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_LOW_SLOW_DARK_RED_CLOUD)) {
          offset.x = static_cast<float>(ClampedRandom(300) - 150);
          offset.z = static_cast<float>(ClampedRandom(300) - 150);
        } else if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_TERRAIN_FOG)) {
          offset.x = static_cast<float>(ClampedRandom(300) - 150);
          offset.z = static_cast<float>(ClampedRandom(300) - 150);
          const C3dAttr* grid = g_modeMgr.GetGameMode()->scene->terrain;
          const int sink = ClampedRandom(5);
          const auto& position = this->placement.position;
          offset.y = grid->Height(position.x + offset.x, position.z + offset.z) - 20.0f - static_cast<float>(sink);
        } else {
          offset.x = static_cast<float>(ClampedRandom(200) + 25);
          offset.z = static_cast<float>(ClampedRandom(200) + 25);
          if (g_modeMgr.GetGameMode()->MapName() == "ecl_fild01.rsw") {
            offset.x = static_cast<float>(ClampedRandom(400) + 25);
            offset.z = static_cast<float>(ClampedRandom(400) + 25);
          }
          if (ClampedRandom(2) == 0) {
            offset.x *= -1.0f;
          }
          if (ClampedRandom(2) == 0) {
            offset.z *= -1.0f;
          }
        }

        const auto& position = this->placement.position;
        offset.x = position.x + offset.x;
        offset.z = position.z + offset.z;
      }

      const std::size_t slotIndex = index;
      for (std::size_t axis = 0; axis < 4; axis += 2) {
        if (this->state.slots[slotIndex].height[axis + 1] > this->state.slots[slotIndex].height[axis]) {
          this->state.slots[slotIndex].height[axis] += 1.0f;

          if (this->state.slots[slotIndex].height[axis] > 359.0f) {
            this->state.slots[slotIndex].height[axis] = 359.0f;
          }

          if (this->state.slots[slotIndex].height[axis] > this->state.slots[slotIndex].height[axis + 1]) {
            this->state.slots[slotIndex].height[axis + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->state.slots[slotIndex].height[axis])));
          }
        } else {
          this->state.slots[slotIndex].height[axis] -= 1.0f;

          if (this->state.slots[slotIndex].height[axis] < 0.0f) {
            this->state.slots[slotIndex].height[axis] = 0.0f;
          }

          if (this->state.slots[slotIndex].height[axis] <= this->state.slots[slotIndex].height[axis + 1]) {
            this->state.slots[slotIndex].height[axis + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->state.slots[slotIndex].height[axis])));
          }
        }
      }

      if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_TERRAIN_FOG)) {
        this->state.slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->state.slots[index].height[0])] * 0.015f;
        this->state.slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->state.slots[index].height[2])] * 0.015f;
      } else if (this->state.slots[index].height[7] == g_effectIconRadius) {
        if (g_sinTable[static_cast<int>(this->state.slots[index].height[0])] > 0.0f) {
          this->state.slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->state.slots[index].height[0])] * 0.2f;
        } else {
          this->state.slots[index].vecBNow.x -= g_sinTable[static_cast<int>(this->state.slots[index].height[0])] * 0.2f;
        }
        this->state.slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->state.slots[index].height[2])] * 0.05f;
      } else if (this->state.slots[index].height[7] == static_cast<float>(FIELD_FIREFLY_LOW_SLOW_DARK_RED_CLOUD)) {
        this->state.slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->state.slots[index].height[0])] * 0.035f;
        this->state.slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->state.slots[index].height[2])] * 0.035f;
      } else {
        this->state.slots[index].vecBNow.x += g_sinTable[static_cast<int>(this->state.slots[index].height[0])] * 0.05f;
        this->state.slots[index].vecBNow.z += g_sinTable[static_cast<int>(this->state.slots[index].height[2])] * 0.05f;
      }
    }

    this->state.slots[index].height[8] += 1.0f;
    if (this->state.slots[index].height[8] >= 360.0f) {
      this->state.slots[index].height[8] -= 360.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BBD830
// FUNCTION: fn_19808
bool CEffectPrim::PrimRisingFan2() {
  FaceCamera(this->state.slots);

  if (this->state.slots[0].flag1[4] == RIPPLE_FOLLOW_MASTER) {
    const CRagEffect* master = this->state.master;
    this->placement.position = master->placement.position;
  }

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process <= 0) {
      continue;
    }

    if (this->state.slots[index].process < 20) {
      RaiseFanHeights(this->state.slots[index], 13.0f);
    } else {
      for (int step = 1; step < 10; ++step) {
        this->state.slots[index].height[step] -= 5.0f;

        if (this->state.slots[index].height[step] < 0.0f) {
          this->state.slots[index].height[step] = 0.0f;
        }
      }

      if (this->state.slots[index].process > 100) {
        this->state.slots[index].height[10] -= 5.0f;

        if (this->state.slots[index].height[10] > 0.0f) {
          this->state.slots[index].distance *= 1.01f;
        }

        if (this->state.slots[index].height[10] < 0.0f) {
          this->state.slots[index].height[10] = 0.0f;
        }
      }
    }

    this->state.slots[index].distance *= 1.01f;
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
  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    for (int bubble = 0; bubble <= 12; bubble += 4) {
      this->state.slots[index].height[bubble] += 1.0f;

      if (this->state.slots[index].height[bubble] < 10.0f) {
        this->state.slots[index].height[bubble + 1] += 25.0f;
      } else {
        this->state.slots[index].height[bubble + 1] -= 12.0f;

        if (this->state.slots[index].height[bubble + 1] < 12.0f) {
          this->state.slots[index].height[bubble] = 0.0f;
          this->state.slots[index].height[bubble + 1] = 0.0f;
          this->state.slots[index].height[bubble + 3] = static_cast<float>(ClampedRandom(360));
          this->state.slots[index].height[bubble + 2] = static_cast<float>(ClampedRandom(5));

          if (bubble == 0) {
            this->state.slots[index].vecBPre.y = static_cast<float>(-3 - ClampedRandom(8));
          } else if (bubble == 4) {
            this->state.slots[index].vecBNow.y = static_cast<float>(-3 - ClampedRandom(8));
          } else if (bubble == 8) {
            this->state.slots[index].vecTPre.y = static_cast<float>(-3 - ClampedRandom(8));
          } else {
            this->state.slots[index].vecTNow.y = static_cast<float>(-3 - ClampedRandom(8));
          }
        }
      }
    }

    if (this->state.master->parent) {
      this->state.slots[index].height[20] = static_cast<CGameActor*>(this->state.master->parent)->GetNameOffset();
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

  if (this->state.slots[0].flag1[0] == PULSING_COLUMN_CAMERA_ALIGNED_WAVE) {
    this->state.slots[2].alphaT = static_cast<std::int16_t>(view->camera.yaw);
    this->state.slots[2].alphaT = 360 - this->state.slots[2].alphaT;
  }

  this->placement.position = this->state.master->placement.position;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1) {
      this->state.slots[ec].process += 1;

      if (this->state.slots[ec].flag1[0] == PULSING_COLUMN_FAST_SPIN) {
        this->state.slots[ec].rotStart += ec + 8;
      } else if (this->state.slots[ec].flag1[0] == PULSING_COLUMN_SHORT_PULSE) {
        if (ec < 2) {
          this->state.slots[ec].rotStart += ec + 4;
        } else {
          this->state.slots[ec].rotStart += ec + 2;
        }
      } else if (this->state.slots[ec].flag1[0] == PULSING_COLUMN_SLOWER_SPIN) {
        this->state.slots[ec].rotStart += ec + 6;
      }

      if (this->state.slots[ec].rotStart >= 360) {
        this->state.slots[ec].rotStart -= 360;
      }

      if (this->state.slots[ec].process >= this->state.slots[ec].alphaT && this->state.slots[ec].alphaT >= 0) {
        this->state.slots[ec].alphaB -= 2;
        if (this->state.slots[ec].alphaB < 0) {
          this->state.slots[ec].alphaB = 0;
        }
      } else if (this->state.slots[ec].process < 16) {
        if (this->state.slots[ec].flag1[0] == PULSING_COLUMN_SHORT_PULSE) {
          this->state.slots[ec].alphaB += 3;
        } else if (this->state.slots[ec].flag1[0] == PULSING_COLUMN_SLOWER_SPIN) {
          this->state.slots[ec].alphaB += 2;
        } else {
          this->state.slots[ec].alphaB += 5;
        }

        if (this->state.slots[ec].alphaB > 180) {
          this->state.slots[ec].alphaB = 180;
        }
      }

      for (i = 0; i < 21; i++) {
        int sinLimit;
        if (this->state.slots[ec].flag1[i] == PULSING_COLUMN_WAVE || this->state.slots[ec].flag1[i] == PULSING_COLUMN_CAMERA_ALIGNED_WAVE) {
          sinLimit = i * 34;
          if (ec == 0) {
            sinLimit += this->state.slots[ec].process * 4;
          } else if (ec == 1) {
            sinLimit += this->state.slots[ec].process * 3;
          } else {
            sinLimit += this->state.slots[ec].process * 2;
          }
          sinLimit %= 360;

          this->state.slots[ec].height[i] = ((this->state.slots[ec].maxHeight * 0.75f) + (this->state.slots[ec].maxHeight * 0.25f * g_sinTable[sinLimit]));

          if (this->state.slots[ec].process <= 90) {
            this->state.slots[ec].height[i] *= g_sinTable[this->state.slots[ec].process];
          }

          if (this->state.slots[ec].height[i] < 0) {
            this->state.slots[ec].height[i] = 0;
          }
        } else if (this->state.slots[ec].flag1[i] == PULSING_COLUMN_FAST_SPIN || this->state.slots[ec].flag1[i] == PULSING_COLUMN_SLOWER_SPIN) {
          this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight;
          if (this->state.slots[ec].process <= 90) {
            this->state.slots[ec].height[i] *= g_sinTable[this->state.slots[ec].process];
          }
        } else if (this->state.slots[ec].flag1[i] == PULSING_COLUMN_SHORT_PULSE) {
          this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight;
          if (this->state.slots[ec].process <= 45) {
            this->state.slots[ec].height[i] *= g_sinTable[this->state.slots[ec].process * 4];
          } else {
            this->state.slots[ec].height[i] = 0;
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

  this->placement.position = this->state.master->placement.position;

  for (ec = 0; ec < 3; ec++) {
    if (this->state.slots[ec].life == 1) {
      this->state.slots[ec].process += 1;
      if (ec == 0) {
        this->state.slots[3].process += 1;
      }

      if (this->state.slots[ec].process > 0) {
        if (this->state.slots[3].alphaT == 3) {
          this->state.slots[ec].distance -= 0.25f;

          if (this->state.slots[ec].distance < 7.0f) {
            if (this->state.slots[ec].distance < 0) {
              this->state.slots[ec].distance = 0;
            }

            this->state.slots[ec].alphaB -= 7;
            if (this->state.slots[ec].alphaB < 0) {
              this->state.slots[ec].alphaB = 0;

              if (this->state.slots[3].process > 1400) {
                this->state.slots[ec].life = 0;
              } else {
                this->state.slots[ec].process = 0;
                this->state.slots[ec].distance = 14.0f;
              }
            }
          }
        } else {
          this->state.slots[ec].distance += 0.5f;

          if (this->state.slots[ec].distance > 7.0f) {
            if (this->state.slots[3].alphaT == 4) {
              this->state.slots[ec].alphaB -= 5;
            } else if (this->state.slots[3].alphaT == 5) {
              this->state.slots[ec].alphaB -= 8;
            } else {
              this->state.slots[ec].alphaB -= 15;
            }

            if (this->state.slots[ec].alphaB < 0) {
              this->state.slots[ec].alphaB = 0;

              if (this->state.slots[3].process > 120 && (this->state.slots[3].alphaT == 1 || this->state.slots[3].alphaT == 4 || this->state.slots[3].alphaT == 5)) {
                this->state.slots[ec].life = 0;
              } else if (this->state.slots[3].process > 1400) {
                this->state.slots[ec].life = 0;
              } else {
                this->state.slots[ec].process = 0;
                this->state.slots[ec].distance = 0;
              }
            }
          }
        }

        if (this->state.slots[3].alphaT == 3) {
          if (this->state.slots[ec].process < 20) {
            this->state.slots[ec].alphaB += 12;

            if (this->state.slots[ec].alphaB > 240) {
              this->state.slots[ec].alphaB = 240;
            }
          }
        } else if (this->state.slots[3].alphaT == 4) {
          if (this->state.slots[ec].process < 10) {
            this->state.slots[ec].alphaB += 4;
            if (this->state.slots[ec].alphaB > 40) {
              this->state.slots[ec].alphaB = 40;
            }
          }
        } else if (this->state.slots[3].alphaT == 5) {
          if (this->state.slots[ec].process < 10) {
            this->state.slots[ec].alphaB += 24;
            if (this->state.slots[ec].alphaB > 120) {
              this->state.slots[ec].alphaB = 120;
            }
          }
        } else {
          if (this->state.slots[ec].process < 10) {
            this->state.slots[ec].alphaB += 24;
            if (this->state.slots[ec].alphaB > 240) {
              this->state.slots[ec].alphaB = 240;
            }
          }
        }

        for (i = 0; i < 21; i++) {
          this->state.slots[ec].height[i] = this->state.slots[ec].maxHeight;
          if (this->state.slots[ec].process <= 10) {
            this->state.slots[ec].height[i] *= g_sinTable[this->state.slots[ec].process * 9];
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
    if (prim.state.slots[index].height[4] >= static_cast<float>(FADING_COLUMN_MOVE_SENSITIVE_BLUE) && prim.state.slots[index].process > 200 &&
        (prim.placement.position.x != prim.state.master->placement.position.x || prim.placement.position.z != prim.state.master->placement.position.z) &&
        prim.state.slots[index].alphaT > 2000) {
      prim.state.slots[index].alphaT = static_cast<std::int16_t>(prim.state.slots[index].process);
    }

    if (prim.state.slots[index].process > prim.state.slots[index].alphaT) {
      int angle;

      if (prim.state.slots[index].height[4] >= static_cast<float>(FADING_COLUMN_MOVE_SENSITIVE_BLUE)) {
        angle = (prim.state.slots[index].alphaT - prim.state.slots[index].process + 18) * 5;
      } else if (prim.state.slots[index].height[4] >= static_cast<float>(FADING_COLUMN_TIMED_BLUE)) {
        angle = prim.state.slots[index].alphaT - prim.state.slots[index].process + 90;
      } else if (prim.state.slots[index].height[4] == static_cast<float>(FADING_COLUMN_TALL_PALE_GREEN)) {
        angle = 2505 - prim.state.slots[index].process;
      } else {
        angle = 2475 - prim.state.slots[index].process;
      }

      if (angle > 90) {
        angle = 90;
      }

      if (angle < 0) {
        angle = 0;
      }

      prim.state.slots[index].height[2] = prim.state.slots[index].maxHeight * g_sinTable[angle];
    } else if (prim.state.slots[index].process < 90) {
      prim.state.slots[index].height[2] = prim.state.slots[index].maxHeight * g_sinTable[prim.state.slots[index].process];
    } else {
      prim.state.slots[index].height[2] = prim.state.slots[index].maxHeight;
    }
  }
}

// OFFSET: 0x00BC14F0
// FUNCTION: fn_19828
void CEffectPrim::PrimFadingColumns() {
  for (int index = 0; index < 2; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;
    if (this->state.slots[index].process > 29000) {
      this->state.slots[index].process = 29000;
    }
    if (this->state.slots[index].process <= 0) {
      continue;
    }

    FadeColumnHeight(*this, index);
  }

  for (int index = 2; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;
    if (this->state.slots[index].process > 29000) {
      this->state.slots[index].process = 29000;
    }
    if (this->state.slots[index].process <= 0) {
      continue;
    }

    this->state.slots[index].distance += 0.5f;

    if (this->state.slots[index].distance > this->state.slots[index].height[0] * 8.0f) {
      this->state.slots[index].distance -= this->state.slots[index].height[0] * 8.0f;
    }

    FadeColumnHeight(*this, index);
  }

  const CRagEffect* master = this->state.master;
  this->placement.position = master->placement.position;
}

// OFFSET: 0x00BBCC20
// FUNCTION: fn_19801
void CEffectPrim::PrimAuraGlow() {
  FaceCamera(this->state.slots);
  FollowMaster(*this);

  for (int ec = 0; ec < 1; ++ec) {
    EffectPrimitiveSlot& slot = this->state.slots[ec];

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
        --this->state.slots[ec].fullDisplayAngle;
      }

      if (this->state.slots[ec].fullDisplayAngle < 0) {
        this->state.slots[ec].fullDisplayAngle += 360;
      }
    } else if (kind < AURA_GLOW_SMALL_WHITE) {
      if (kind == AURA_GLOW_STATIC_SOFT_GREEN) {
        if (this->state.slots[ec].fullDisplayAngle < 0) {
          this->state.slots[ec].fullDisplayAngle += 360;
        }
      } else if (kind == AURA_GLOW_GRAY_FORWARD_SPIN || kind >= AURA_GLOW_LARGE_DARK_GRAY) {
        if ((slot.process & 1) == 0) {
          ++this->state.slots[ec].fullDisplayAngle;
        }

        if (this->state.slots[ec].fullDisplayAngle >= 360) {
          this->state.slots[ec].fullDisplayAngle -= 360;
        }
      } else if (kind == AURA_GLOW_GRAY_REVERSE_SPIN || kind == AURA_GLOW_DARK_GRAY_REVERSE_SPIN) {
        if ((slot.process & 1) == 0) {
          --this->state.slots[ec].fullDisplayAngle;
        }

        if (this->state.slots[ec].fullDisplayAngle < 0) {
          this->state.slots[ec].fullDisplayAngle += 360;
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
  FaceCamera(this->state.slots);

  const CRagEffect* master = this->state.master;
  RenderPlacement& placement = this->placement;
  placement.position = master->placement.position;

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].process > 0) {
        if (this->state.slots[ec].process > 3) {
          this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
          this->state.slots[ec + 3].distance = this->state.slots[ec + 2].distance;
          this->state.slots[ec + 3].height[8] = this->state.slots[ec + 2].height[8];
          this->state.slots[ec + 3].alphaB = this->state.slots[ec + 2].alphaB - 25;

          if (this->state.slots[ec + 3].alphaB < 0) {
            this->state.slots[ec + 3].alphaB = 0;
          }

          this->state.slots[ec + 3].vecBNow = this->state.slots[ec + 2].vecBNow;

          this->state.slots[ec + 3].fullDisplayAngle = this->state.slots[ec + 2].fullDisplayAngle;
          this->state.slots[ec + 3].flag1[0] = this->state.slots[ec + 2].flag1[0];
        }

        if (this->state.slots[ec].process > 2) {
          this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
          this->state.slots[ec + 2].distance = this->state.slots[ec + 1].distance;
          this->state.slots[ec + 2].height[8] = this->state.slots[ec + 1].height[8];
          this->state.slots[ec + 2].alphaB = this->state.slots[ec + 1].alphaB - 25;

          if (this->state.slots[ec + 2].alphaB < 0) {
            this->state.slots[ec + 2].alphaB = 0;
          }

          this->state.slots[ec + 2].vecBNow = this->state.slots[ec + 1].vecBNow;

          this->state.slots[ec + 2].fullDisplayAngle = this->state.slots[ec + 1].fullDisplayAngle;
          this->state.slots[ec + 2].flag1[0] = this->state.slots[ec + 1].flag1[0];
        }

        if (this->state.slots[ec].process > 1) {
          this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
          this->state.slots[ec + 1].distance = this->state.slots[ec].distance;
          this->state.slots[ec + 1].height[8] = this->state.slots[ec].height[8];
          this->state.slots[ec + 1].alphaB = this->state.slots[ec].alphaB - 100;

          if (this->state.slots[ec + 1].alphaB < 0) {
            this->state.slots[ec + 1].alphaB = 0;
          }

          this->state.slots[ec + 1].vecBNow = this->state.slots[ec].vecBNow;

          this->state.slots[ec + 1].fullDisplayAngle = this->state.slots[ec].fullDisplayAngle;
          this->state.slots[ec + 1].flag1[0] = this->state.slots[ec].flag1[0];
        }

        if (this->state.slots[ec].process <= 10) {
          this->state.slots[ec].alphaB += 20;
        }

        if (this->state.slots[ec].flag1[4] == 4) {
          this->state.slots[ec].fullDisplayAngle -= 15;

          if (this->state.slots[ec].fullDisplayAngle < 0) {
            this->state.slots[ec].fullDisplayAngle += 360;
          }

          this->state.slots[ec].vecBPre.y += this->state.slots[ec].height[1];
          this->state.slots[ec].vecBNow = placement.position + this->state.slots[ec].vecBPre;

          if (this->state.slots[ec].vecBPre.y >= -60.0f && this->state.slots[ec].fullDisplayAngle >= 250 && this->state.slots[ec].fullDisplayAngle <= 280) {
            this->state.slots[ec].flag1[4] = 0;
            CGameMode* mode = g_modeMgr.GetGameMode();
            mode->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
          }
        } else if (this->state.slots[ec].process <= 32) {
          if (this->state.slots[ec].flag1[4] == 0) {
            this->state.slots[ec].fullDisplayAngle -= 15;

            if (this->state.slots[ec].fullDisplayAngle < 0) {
              this->state.slots[ec].fullDisplayAngle += 360;
            }

            this->state.slots[ec].vecBPre.y += this->state.slots[ec].height[1];
          } else if (this->state.slots[ec].process <= 24) {
            this->state.slots[ec].fullDisplayAngle -= 15;

            if (this->state.slots[ec].fullDisplayAngle < 0) {
              this->state.slots[ec].fullDisplayAngle += 360;
            }

            this->state.slots[ec].vecBPre.y += this->state.slots[ec].height[1];
          }

          this->state.slots[ec].vecBNow = placement.position + this->state.slots[ec].vecBPre;
        } else {
          if (this->state.slots[ec].flag1[4] == 0 && this->state.slots[ec].process == 33) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            mode->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
          }

          this->state.slots[ec].alphaB -= 5;

          if (this->state.slots[ec].alphaB < 0) {
            this->state.slots[ec].alphaB = 0;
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
  EffectPrimitiveSlot* slots = this->state.slots;

  for (int index = 0; index < 1; ++index) {
    EffectPrimitiveSlot& slot = slots[index];

    if (slot.life != 1 || ++slot.process <= 0) {
      continue;
    }

    const CRenderObject* target;

    if (this->state.deltaPos.y == static_cast<float>(g_session.m_aid)) {
      target = static_cast<const CRenderObject*>(gameMode->scene->player);
    } else {
      target = gameMode->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->state.deltaPos.y));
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
  FaceCamera(this->state.slots);

  FollowMaster(*this);

  int ec = 0;
  if (this->state.slots[ec].life == 1) {
    ++this->state.slots[ec].process;

    if (this->state.slots[ec].process <= 200) {
      ++this->state.slots[ec].alphaB;
    }

    DriftSlotAngles(this->state.slots[ec], 3);

    if (this->state.slots[ec].flag1[0] != DRIFTING_ORB_STYLE_DEFAULT && this->state.slots[ec].flag1[0] < DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW) {
      if (this->state.slots[ec].flag1[0] >= DRIFTING_ORB_STYLE_FIRE) {
        switch (this->state.isChangeProcessed) {
        case DRIFTING_ORB_IDLE:
          if (this->state.slots[ec].process % (this->state.slots[ec].flag1[0] - 9) == 0) {
            this->state.slots[ec].height[6] += 1.0f;

            if (this->state.slots[ec].height[6] >= 360.0f) {
              this->state.slots[ec].height[6] -= 360.0f;
            }
          }

          this->state.slots[ec].distance = 6.0f;
          this->state.slots[ec].height[7] = -15.0f;
          break;
        case DRIFTING_ORB_DISPERSING:
          if (this->state.slots[ec].process % (this->state.slots[ec].flag1[0] - 9) == 0) {
            this->state.slots[ec].height[6] += 15.0f;

            if (this->state.slots[ec].height[6] >= 360.0f) {
              this->state.slots[ec].height[6] -= 360.0f;
            }
          }

          this->state.slots[ec].height[7] -= 0.1f;

          if (this->state.slots[ec].height[7] <= -30.0f) {
            this->state.slots[ec].height[7] = -30.0f;
          }

          this->state.slots[ec].distance += 0.02f;

          if (this->state.slots[ec].distance >= 10.0f) {
            this->state.slots[ec].distance = 10.0f;
          }
          break;
        }
      } else if (this->state.slots[ec].process % 2 == 0) {
        this->state.slots[ec].height[6] += 1.0f;

        if (this->state.slots[ec].height[6] >= 360.0f) {
          this->state.slots[ec].height[6] -= 360.0f;
        }
      }
    } else {
      this->state.slots[ec].height[6] += 1.0f;

      if (this->state.slots[ec].height[6] >= 360.0f) {
        this->state.slots[ec].height[6] -= 360.0f;
      }
    }

    if (this->state.slots[ec].height[10] == 1.0f) {
      this->state.slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->state.slots[ec].height[0])] * 0.7f;
      this->state.slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[2])] * 0.7f;
      this->state.slots[ec].vecBNow.y = g_sinTable[static_cast<int>(this->state.slots[ec].height[4])] * 0.7f;
      this->state.slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->state.slots[ec].height[6])] * 5.5f + this->state.slots[ec].vecBNow.x;
      this->state.slots[ec].vecBNow.z = g_cosTable[static_cast<int>(this->state.slots[ec].height[6])] * 5.5f + this->state.slots[ec].vecBNow.z;
    } else {
      if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_DEFAULT || this->state.slots[ec].flag1[0] >= DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW) {
        this->state.slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->state.slots[ec].height[0])];
        this->state.slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[2])];
        this->state.slots[ec].vecBNow.y = g_sinTable[static_cast<int>(this->state.slots[ec].height[4])];
      } else {
        this->state.slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->state.slots[ec].height[0])] * 0.5f;
        this->state.slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[2])] * 0.5f;
        this->state.slots[ec].vecBNow.y = g_sinTable[static_cast<int>(this->state.slots[ec].height[4])] * 0.5f;
      }

      this->state.slots[ec].vecBNow.x = g_sinTable[static_cast<int>(this->state.slots[ec].height[6])] * 7.0f + this->state.slots[ec].vecBNow.x;
      this->state.slots[ec].vecBNow.z = g_cosTable[static_cast<int>(this->state.slots[ec].height[6])] * 7.0f + this->state.slots[ec].vecBNow.z;
    }

    this->state.slots[ec].vecBNow.y = this->state.slots[ec].height[7] + this->state.slots[ec].vecBNow.y;
    this->state.slots[ec].height[8] += static_cast<float>(ClampedRandom(5) + 5);

    if (this->state.slots[ec].height[8] >= 360.0f) {
      this->state.slots[ec].height[8] -= 360.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BC4E70
// FUNCTION: fn_19846
void CEffectPrim::PrimFallingPetals() {
  FaceCamera(this->state.slots);

  int ec;

  for (ec=0;ec<4;ec++)
  {
    int i;
    if (this->state.slots[ec].life == 1)
    {
      for (i=0;i<16;i+=2)
      {
        if (this->state.slots[ec].height[i+1] > this->state.slots[ec].height[i])
        {
          this->state.slots[ec].height[i]+=1;
          if (this->state.slots[ec].height[i] > 359)
            this->state.slots[ec].height[i] = 359;
          if (this->state.slots[ec].height[i] > this->state.slots[ec].height[i+1])
            this->state.slots[ec].height[i+1] = SafeRandom(int(this->state.slots[ec].height[i]));
        }
        else
        {
          this->state.slots[ec].height[i]-=1;
          if (this->state.slots[ec].height[i] < 0)
            this->state.slots[ec].height[i] = 0;
          if (this->state.slots[ec].height[i] <= this->state.slots[ec].height[i+1])
            this->state.slots[ec].height[i+1] = 359 - SafeRandom(int(this->state.slots[ec].height[i]));
        }
      }

      if (this->state.slots[ec].vecBPre.y < 0)
      {
        this->state.slots[ec].vecBPre.x += 0.01f * g_sinTable[int(this->state.slots[ec].height[0])];
        this->state.slots[ec].vecBPre.z += 0.01f * g_sinTable[int(this->state.slots[ec].height[2])];

        if (this->state.slots[ec].vecBPre.y<-8)
        {
          if (this->state.slots[ec].flag1[12] == 0)
            this->state.slots[ec].vecBPre.x=SafeRandom(45)-22;
          else
            this->state.slots[ec].vecBPre.x=SafeRandom(25)-12;
          this->state.slots[ec].vecBPre.y=SafeRandom(30);
          this->state.slots[ec].vecBPre.z=SafeRandom(11)-5;
          if (this->state.slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->state.slots[ec].vecBPre.x;
            this->state.slots[ec].vecBPre.x = this->state.slots[ec].vecBPre.z;
            this->state.slots[ec].vecBPre.z = temp;
          }
        }
      }
      this->state.slots[ec].vecBPre.y -= this->state.slots[ec].maxHeight;

      if (this->state.slots[ec].vecBNow.y < 0)
      {
        this->state.slots[ec].vecBNow.x -= 0.01f * g_sinTable[int(this->state.slots[ec].height[4])];
        this->state.slots[ec].vecBNow.z -= 0.01f * g_sinTable[int(this->state.slots[ec].height[6])];

        if (this->state.slots[ec].vecBNow.y<-8)
        {
          if (this->state.slots[ec].flag1[12] == 0)
            this->state.slots[ec].vecBNow.x=SafeRandom(45)-22;
          else
            this->state.slots[ec].vecBNow.x=SafeRandom(25)-12;
          this->state.slots[ec].vecBNow.y=SafeRandom(30);
          this->state.slots[ec].vecBNow.z=SafeRandom(11)-5;
          if (this->state.slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->state.slots[ec].vecBNow.x;
            this->state.slots[ec].vecBNow.x = this->state.slots[ec].vecBNow.z;
            this->state.slots[ec].vecBNow.z = temp;
          }
        }
      }
      this->state.slots[ec].vecBNow.y -= this->state.slots[ec].maxHeight;

      if (this->state.slots[ec].vecTPre.y < 0)
      {
        this->state.slots[ec].vecTPre.x += 0.01f * g_sinTable[int(this->state.slots[ec].height[8])];
        this->state.slots[ec].vecTPre.z -= 0.01f * g_sinTable[int(this->state.slots[ec].height[10])];

        if (this->state.slots[ec].vecTPre.y<-8)
        {
          if (this->state.slots[ec].flag1[12] == 0)
            this->state.slots[ec].vecTPre.x=SafeRandom(45)-22;
          else
            this->state.slots[ec].vecTPre.x=SafeRandom(25)-12;
          this->state.slots[ec].vecTPre.y=SafeRandom(30);
          this->state.slots[ec].vecTPre.z=SafeRandom(11)-5;
          if (this->state.slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->state.slots[ec].vecTPre.x;
            this->state.slots[ec].vecTPre.x = this->state.slots[ec].vecTPre.z;
            this->state.slots[ec].vecTPre.z = temp;
          }
        }
      }
      this->state.slots[ec].vecTPre.y -= this->state.slots[ec].maxHeight;

      if (this->state.slots[ec].vecTNow.y < 0)
      {
        this->state.slots[ec].vecTNow.x -= 0.01f * g_sinTable[int(this->state.slots[ec].height[12])];
        this->state.slots[ec].vecTNow.z += 0.01f * g_sinTable[int(this->state.slots[ec].height[14])];

        if (this->state.slots[ec].vecTNow.y<-8)
        {
          if (this->state.slots[ec].flag1[12] == 0)
            this->state.slots[ec].vecTNow.x=SafeRandom(45)-22;
          else
            this->state.slots[ec].vecTNow.x=SafeRandom(25)-12;
          this->state.slots[ec].vecTNow.y=SafeRandom(30);
          this->state.slots[ec].vecTNow.z=SafeRandom(11)-5;
          if (this->state.slots[ec].flag1[11] == 1)
          {
            int temp;
            temp = this->state.slots[ec].vecTNow.x;
            this->state.slots[ec].vecTNow.x = this->state.slots[ec].vecTNow.z;
            this->state.slots[ec].vecTNow.z = temp;
          }
        }
      }
      this->state.slots[ec].vecTNow.y -= this->state.slots[ec].maxHeight;
    }
  }
}

// OFFSET: 0x00BB4820
// FUNCTION: fn_19770
bool CEffectPrim::Move2DPrimitive() {
  EffectPrimitiveSlot& slot = this->state.slots[0];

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
            const int elapsed = static_cast<int>(Replay::Instance().elapsed);
            slot.process = static_cast<int>((deadline - elapsed) / 1000);
          } else {
            slot.process = static_cast<int>((deadline - now) / 1000);
          }
        }
      }
    }
  }

  EffectPrimitiveState& particle = this->state;

  if (particle.changePoint == particle.stateCnt) {
    constexpr float sentinel = 0.0001f;

    if (particle.changeWidthSpeed != sentinel) {
      particle.widthSpeed = particle.changeWidthSpeed;
    }

    if (particle.changeHeightSpeed != sentinel) {
      particle.heightSpeed = particle.changeHeightSpeed;
    }

    if (particle.changeSpeed != sentinel) {
      particle.speed = particle.changeSpeed;
    }

    if (particle.changeWidthAccel != sentinel) {
      particle.widthAccel = particle.changeWidthAccel;
    }

    if (particle.changeHeightAccel != sentinel) {
      particle.heightAccel = particle.changeHeightAccel;
    }

    if (particle.changeAccel != sentinel) {
      particle.accel = particle.changeAccel;
    }
  }

  if ((this->state.pattern & 4u) != 0) {
    this->placement.position.x = this->state.deltaPos2.x;
    this->placement.position.y = this->state.deltaPos2.y;
  } else {
    this->placement.position.x = this->state.master->tlvertX + this->state.deltaPos2.x;
    this->placement.position.y = this->state.master->tlvertY + this->state.deltaPos2.y;
  }

  particle.speed = particle.accel + particle.speed;
  particle.rollSpeed = particle.rollAccel + particle.rollSpeed;
  particle.widthSpeed += particle.widthAccel;
  particle.heightSpeed = particle.heightAccel + particle.heightSpeed;

  if ((particle.pattern & 2u) != 0 && particle.stateCnt >= particle.chCnt) {
    particle.widthAccel = 0.0f;
    particle.widthSpeed = 0.0f;
    particle.heightAccel = 0.0f;
    particle.heightSpeed = 0.0f;
  }

  if ((particle.pattern & 0x80u) != 0) {
    if (particle.alphaSpeed < 0.0f) {
      if (particle.alpha <= particle.minAlpha) {
        particle.alphaSpeed *= -1.0f;
      }
    } else if (particle.alpha >= particle.maxAlpha) {
      particle.alphaSpeed *= -1.0f;
    }
  }

  const int directionX = static_cast<int>(this->state.longitude);
  this->state.roll = this->state.rollSpeed + this->state.roll;
  this->state.widthSize = this->state.widthSpeed + this->state.widthSize;
  this->state.heightSize = this->state.heightSpeed + this->state.heightSize;
  const float nextX = ClientSine(directionX) * this->state.speed + this->state.deltaPos.x;
  const int direction = static_cast<int>(this->state.longitude);
  this->state.deltaPos.x = nextX;
  const float stepY = ClientCosine(direction) * this->state.speed;
  const float nextY = this->state.deltaPos.y - stepY;
  this->state.red += static_cast<unsigned>(this->state.redSpeed);
  this->placement.position.x = this->state.deltaPos.x + this->placement.position.x;
  this->state.green += static_cast<unsigned>(this->state.greenSpeed);
  this->state.blue += static_cast<unsigned>(this->state.blueSpeed);
  this->state.deltaPos.y = nextY;
  this->placement.position.y = nextY + this->placement.position.y;

  if (this->state.red > 255) {
    this->state.red = 0;
  } else if (this->state.red < 0) {
    this->state.red = 255;
  }

  if (this->state.green > 255) {
    this->state.green = 255;
  } else if (this->state.green < 0) {
    this->state.green = 0;
  }

  if (this->state.blue > 255) {
    this->state.blue = 255;
  } else if (this->state.blue < 0) {
    this->state.blue = 0;
  }

  if ((particle.pattern & 8u) != 0 && particle.stateCnt % particle.chCnt == 0) {
    particle.longitude = static_cast<float>(ClampedRandom(16)) + (particle.longitude - 8.0f);
    particle.chCnt = ClampedRandom(10) + 10;
  }

  this->ProcessAlpha();

  if (particle.stateCnt % particle.animSpeed == 0) {
    const auto next = this->render.curMotion + 1u;
    const int total = particle.totalTexture;
    this->render.curMotion = next;

    if (particle.repeatAnim == 0) {
      if (next == particle.totalTexture) {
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
    bool subtractX, bool subtractZ, bool leading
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

        if (leading) {
          if (kind == GROUND_FOG_GRAY_WANDERING_GHOST) {
            if (point.y < -50.0f) {
              point.x = static_cast<float>(ClampedRandom(15) - 8);
              point.z = static_cast<float>(ClampedRandom(15) - 8);
              point.y = static_cast<float>(ClampedRandom(100));
            }
          } else if (point.y < -30.0f) {
            point.x = 0.0f;
            point.z = 0.0f;
            point.y = static_cast<float>(ClampedRandom(100));
          }
        } else if (point.y < -30.0f) {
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
  auto& slots = this->state.slots;
  FaceCamera(slots);

  const CRagEffect* master = this->state.master;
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
      slots[index], slots[index].vecBNow, 4, 6, slots[index].flag1[2], false, true, true, true,
      false
    );
    MoveFloatingMote(
      slots[index], slots[index].vecTPre, 8, 10, slots[index].flag1[3], false, true, false,
      true, false
    );
    MoveFloatingMote(
      slots[index], slots[index].vecTNow, 12, 14, slots[index].flag1[4], true, false, true,
      false, false
    );
  }

  return true;
}

// OFFSET: 0x00BAE420
// FUNCTION: fn_48767
bool CEffectPrim::AnimTexture() {
  if (this->state.stateCnt % this->state.animSpeed == 0) {
    ++this->render.curMotion;
    const int total = this->state.totalTexture;

    if (this->state.repeatAnim == 0) {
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
  float x = this->state.deltaPos2.x;
  x += this->state.master->tlvertX;
  this->placement.position.x = x;
  float y = this->state.deltaPos2.y;
  y += this->state.master->tlvertY;
  this->placement.position.y = y;
  this->state.radiusSpeed = this->state.radiusAccel + this->state.radiusSpeed;
  this->state.radius = this->state.radiusSpeed + this->state.radius;

  if ((this->state.pattern & 1u) != 0 || this->state.radius < this->state.innerSize) {
    this->state.size = this->state.radius;
  } else {
    this->state.size = this->state.innerSize;
  }

  this->ProcessAlpha();
}

// OFFSET: 0x00BB4710
// FUNCTION: fn_48769
void CEffectPrim::Prim2DFlash() {
  this->placement.position.x = this->state.master->tlvertX + this->state.deltaPos2.x;
  this->placement.position.y = this->state.master->tlvertY + this->state.deltaPos2.y;

  if ((this->state.pattern & 1u) != 0) {
    if (this->state.heightSize <= 0.0f) {
      this->state.heightSpeed = 0;
      this->state.heightAccel = 0;
    }
  }

  if (this->state.stateCnt == this->state.changePoint) {
    this->state.heightSpeed = this->state.changeHeightSpeed;
    this->state.longSpeed = this->state.changeSpeed;
    this->state.longAccel = this->state.changeAccel;
  }

  if (this->state.heightSize < 0.0f) {
    this->state.heightSize = 0;
    this->state.heightSpeed *= -1.0f;
  }

  this->state.longSpeed += this->state.longAccel;
  this->state.heightSpeed += this->state.heightAccel;
  this->state.longitude += this->state.longSpeed;
  this->state.heightSize += this->state.heightSpeed;
  this->state.arcAngle += this->state.widthSpeed;
  this->ProcessAlpha();
}

// OFFSET: 0x00BB4CC0
// FUNCTION: fn_48768
bool CEffectPrim::Prim2DTextureOrbit() {
  this->state.orgPos.x = this->state.master->tlvertX + this->state.deltaPos2.x;
  this->state.orgPos.y = this->state.master->tlvertY + this->state.deltaPos2.y;
  this->state.radiusSpeed = this->state.radiusAccel + this->state.radiusSpeed;
  this->state.longSpeed = this->state.longAccel + this->state.longSpeed;
  this->state.widthSpeed = this->state.widthAccel + this->state.widthSpeed;
  this->state.heightSpeed = this->state.heightAccel + this->state.heightSpeed;
  this->state.rollSpeed = this->state.rollAccel + this->state.rollSpeed;
  this->state.radius = this->state.radiusSpeed + this->state.radius;
  this->state.longitude = this->state.longSpeed + this->state.longitude;
  this->state.roll = this->state.rollSpeed + this->state.roll;
  this->state.widthSize = this->state.widthSpeed + this->state.widthSize;
  this->state.heightSize = this->state.heightSpeed + this->state.heightSize;
  this->placement.position.x = ClientSine(static_cast<int>(this->state.longitude)) * this->state.radius + this->state.orgPos.x;
  this->placement.position.y = this->state.orgPos.y - ClientCosine(static_cast<int>(this->state.longitude)) * this->state.radius;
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

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 2; ++index) {
    this->state.slots[index].riseAngle += 3;

    if (this->state.slots[index].riseAngle >= 360) {
      this->state.slots[index].riseAngle -= 360;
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

  this->placement.position = this->state.master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (index == 0 || index == 2) {
        ++this->state.slots[index].rotStart;
      } else {
        this->state.slots[index].rotStart += 2;
      }

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].process >= this->state.duration - 20) {
        this->state.slots[index].alphaB -= 5;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }
      } else if (this->state.slots[index].process < 100) {
        ++this->state.slots[index].alphaB;

        if (this->state.slots[index].alphaB > 80) {
          this->state.slots[index].alphaB = 80;
        }
      }

      for (sample = 0; sample < 21; ++sample) {
        int limit;
        int angle;

        if (index < 2) {
          angle = (this->state.slots[index].process + index * 90) % 360;
        } else {
          angle = (this->state.slots[index].process * 2 + index * 90) % 360;
        }

        limit = 90 + (sample - middle) * step;

        this->state.slots[index].height[sample] = this->state.slots[index].maxHeight * g_sinTable[limit];
        this->state.slots[index].height[sample] += this->state.slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
      }
    }
  }

  return true;
}

// OFFSET: 0x00BB6E00
// FUNCTION: fn_48773
void CEffectPrim::Prim3DFlash() {
  this->placement.position.y = this->state.master->tlvertY + this->state.deltaPos2.y;
  this->placement.position.x = this->state.master->tlvertX + this->state.deltaPos2.x;

  if ((this->state.pattern & 1u) != 0) {
    if (this->state.heightSize <= 0.0f) {
      this->state.heightSpeed = 0;
      this->state.heightAccel = 0;
    }
  }

  if (this->state.stateCnt == this->state.changePoint) {
    this->state.heightSpeed = this->state.changeHeightSpeed;
    this->state.longSpeed = this->state.changeSpeed;
    this->state.longAccel = this->state.changeAccel;
  }

  if (this->state.heightSize < 0.0f) {
    this->state.heightSize = 0;
    this->state.heightSpeed *= -1.0f;
  }

  this->state.longSpeed += this->state.longAccel;
  this->state.heightSpeed += this->state.heightAccel;
  this->state.arcAngle += this->state.widthSpeed;
  this->state.longitude += this->state.longSpeed;
  this->state.heightSize += this->state.heightSpeed;
  this->ProcessAlpha();
}

// OFFSET: 0x00BB8450
// FUNCTION: fn_48771
void CEffectPrim::Prim3DQuadHorn2() {
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

  if (this->state.stateCnt >= 550) {
    if (this->state.stateCnt == 550) {
      this->state.speed = this->state.changeSpeed;
      this->state.accel = this->state.changeAccel;
    }
  } else if (this->state.stateCnt % 6 == 2) {
    this->state.speed = this->state.changeSpeed;
    this->state.accel = this->state.changeAccel;
  } else if (this->state.stateCnt % 6 == 5) {
    this->state.speed = 1.18f;
    this->state.accel = 0.01f;
  }

  this->state.speed += this->state.accel;
  Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
  this->state.deltaPos += this->state.speed3d;
  this->placement.position = this->state.orgPos + this->state.deltaPos;
  this->ProcessAlpha();
}

// OFFSET: 0x00BB89A0
// FUNCTION: fn_48772
void CEffectPrim::Prim3DSphere() {
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;
  this->placement.position = this->state.orgPos;
  this->state.radiusSpeed = this->state.radiusAccel + this->state.radiusSpeed;
  this->state.radius = this->state.radiusSpeed + this->state.radius;
  this->state.longitude = this->state.longSpeed + this->state.longitude;
  this->ProcessAlpha();
}

// OFFSET: 0x00BBA170
// FUNCTION: fn_48813
void CEffectPrim::PrimAirTexture() {
  int index;

  for (index = 0; index < 1; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process++;

      if (this->state.slots[index].process < 50) {
        this->state.slots[index].distance += 0.1f;
      }

      if (this->state.slots[index].process <= 5) {
        this->state.slots[index].alphaB += 50;
      }

      if (this->state.slots[index].process > 5) {
        this->state.slots[index].alphaB -= 3;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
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

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1 || ++this->state.slots[index].process <= 0) {
      continue;
    }

    if (this->state.slots[index].height[1] < 90.0f) {
      this->state.slots[index].height[1] += 1.0f;
      this->state.slots[index].alphaB += 10;

      if (this->state.slots[index].alphaB > 60) {
        this->state.slots[index].alphaB = 60;
      }
    } else {
      this->state.slots[index].alphaB = 10;
      this->state.slots[index].height[1] = 0;
    }

    if (this->state.slots[index].process > 30 && this->state.slots[index].alphaB >= (45 - this->state.slots[index].process) * 4) {
      this->state.slots[index].alphaB = static_cast<std::int16_t>((45 - this->state.slots[index].process) * 4);

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
      }
    }

    this->state.slots[index].riseAngle += 1;

    if (this->state.slots[index].riseAngle >= 360) {
      this->state.slots[index].riseAngle -= 360;
    }

    this->state.slots[index].rotStart = static_cast<std::int16_t>(this->state.master->parent->render.angle + 180.0f);

    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
    }

    angle = this->state.slots[index].rotStart + 90;

    if (angle >= 360) {
      angle -= 360;
    }
    this->state.slots[index].vecTNow.x = g_cosTable[angle];
    this->state.slots[index].vecTNow.z = g_sinTable[angle];
  }
}

// OFFSET: 0x00BBA7E0
// FUNCTION: fn_48779
void CEffectPrim::PrimAttackEnergy() {
  int index;
  int angle;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;

      if (this->state.slots[index].process > 0) {
        if (index < 2) {
          this->state.slots[index].riseAngle += 1;
        } else {
          this->state.slots[index].riseAngle += 0;
        }

        if (this->state.slots[index].riseAngle >= 360) {
          this->state.slots[index].riseAngle -= 360;
        }

        this->state.slots[index].rotStart = static_cast<std::int16_t>(this->state.master->parent->render.angle + 180.0f);

        if (this->state.slots[index].rotStart >= 360) {
          this->state.slots[index].rotStart -= 360;
        }

        angle = this->state.slots[index].rotStart + 90;

        if (angle >= 360) {
          angle -= 360;
        }

        this->state.slots[index].vecTNow.x = g_cosTable[angle] * 5.0f;
        this->state.slots[index].vecTNow.z = g_sinTable[angle] * 5.0f;

        if (this->state.slots[index].alphaB < 40) {
          this->state.slots[index].alphaB += 5;
        }
      }
    }
  }
}

// OFFSET: 0x00BBA910
// FUNCTION: fn_48812
void CEffectPrim::PrimBash3D() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process <= 0) {
        continue;
      }

      if (this->state.slots[index].height[4] == 2.0f || this->state.slots[index].height[4] == 6.0f) {
        if (this->state.slots[index].process <= 10) {
          this->state.slots[index].alphaB += 10;
        } else if (this->state.slots[index].process > 11) {
          this->state.slots[index].alphaB -= 3;

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        this->state.slots[index].distance = this->state.slots[index].distance + 3.0f;
      } else if (this->state.slots[index].height[4] == 3.0f) {
        if (this->state.slots[index].process <= 10) {
          this->state.slots[index].alphaB += 6;
        } else if (this->state.slots[index].process > 11) {
          --this->state.slots[index].alphaB;

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        this->state.slots[index].distance = this->state.slots[index].distance + 3.0f;
      } else {
        if (this->state.slots[index].process <= 10) {
          this->state.slots[index].alphaB += 20;
        } else if (this->state.slots[index].process > 12) {
          this->state.slots[index].alphaB -= 15;

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        this->state.slots[index].distance = this->state.slots[index].distance * 1.15f;
      }
    }
  }
}

// OFFSET: 0x00BBB900
// FUNCTION: fn_48815
void CEffectPrim::PrimCallZone() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process <= 10 && this->state.slots[index].alphaB < 100) {
        ++this->state.slots[index].alphaB;
      }
    }
  }
}

// OFFSET: 0x00BBBD90
// FUNCTION: fn_48810
bool CEffectPrim::PrimChimTo() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 1; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.deltaPos = this->state.slots[index].vecBPre;
    }
  }

  this->placement.position = this->state.deltaPos;

  if ((this->state.pattern & 0x20u) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->state.roll = this->render.angle - mode->camera->camera.yaw;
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
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1 || ++this->state.slots[index].process <= 0) {
      continue;
    }

    ++this->state.slots[index].fullDisplayAngle;

    if (this->state.slots[index].fullDisplayAngle >= 360) {
      this->state.slots[index].fullDisplayAngle -= 360;
    }

    const int angle = this->state.slots[index].fullDisplayAngle;
    this->state.slots[index].maxHeight *= 1.02f;

    if (this->state.slots[index].maxHeight > 20.0f) {
      this->state.slots[index].alphaB -= 3;

      if (this->state.slots[index].alphaB <= 0) {
        if (this->state.slots[index].height[5] >= 2.0f) {
          if (this->state.slots[index].process > 300) {
            this->state.slots[index].alphaB = 0;
            this->state.slots[index].life = 0;
          } else {
            this->state.slots[index].maxHeight = 10.0f;
            this->state.slots[index].rotStart = static_cast<std::int16_t>(NonNegativeRandom(360));
            this->state.slots[index].alphaB = 100;
          }
        } else {
          this->state.slots[index].maxHeight = 10.0f;
          this->state.slots[index].rotStart = static_cast<std::int16_t>(NonNegativeRandom(360));
          this->state.slots[index].alphaB = 200;
        }
      }
    }

    this->state.slots[index].height[2] = this->state.slots[index].maxHeight * g_sinTable[angle] * 0.1f + this->state.slots[index].maxHeight * 0.9f;

    if (this->state.slots[index].height[2] < 0.0f) {
      this->state.slots[index].height[2] = 0;
    }
  }
}

// OFFSET: 0x00BBC910
// FUNCTION: fn_48816
void CEffectPrim::PrimBladeTrail() {
  int index;

  FaceCamera(this->state.slots);

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;
      ++this->state.slots[index].fullDisplayAngle;

      if (this->state.slots[index].fullDisplayAngle >= 360) {
        this->state.slots[index].fullDisplayAngle -= 360;
      }

      if (this->state.slots[index].process < 10) {
        this->state.slots[index].alphaB += 25;
      } else if (this->state.slots[index].process > 40) {
        this->state.slots[index].alphaB -= 5;
      }

      if (this->state.slots[index].alphaB >= 255) {
        this->state.slots[index].alphaB = 255;
      } else if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BBC9F0
// FUNCTION: fn_48782
void CEffectPrim::PrimColorPaper() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;
      this->state.slots[index].riseAngle += 2;

      if (this->state.slots[index].riseAngle >= 360) {
        this->state.slots[index].riseAngle -= 360;
      }

      this->state.slots[index].vecBNow.y += this->state.slots[index].distance;

      if (this->state.slots[index].vecBNow.y > -10.0f) {
        this->state.slots[index].alphaB -= 10;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
          this->state.slots[index].fullDisplayAngle++;

          if (this->state.slots[index].fullDisplayAngle < 3) {
            this->state.slots[index].vecBNow.x = static_cast<float>(NonNegativeRandom(101) - 50);
            this->state.slots[index].vecBNow.z = static_cast<float>(NonNegativeRandom(101) - 50);
            this->state.slots[index].vecBNow.y = static_cast<float>(-NonNegativeRandom(50) - 110);
            this->state.slots[index].process = 0;
          }
        }
      } else if (this->state.slots[index].vecBNow.y > 0.0f) {
        this->state.slots[index].life = 0;
      }

      if (this->state.slots[index].process < 60) {
        this->state.slots[index].alphaB += 5;

        if (this->state.slots[index].alphaB > 250) {
          this->state.slots[index].alphaB = 250;
        }
      }
    }
  }
}

// OFFSET: 0x00BBD6E0
// FUNCTION: fn_48808
bool CEffectPrim::PrimFoot() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 1; ++index) {
    this->state.slots[index].process++;

    if (this->state.slots[index].process > 0) {
      if (this->state.slots[index].process % 2 >= 1) {
        this->state.slots[index].alphaB--;
      }

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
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

  this->placement.position = this->state.master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].process <= 0) {
      continue;
    }

    this->state.slots[index].distance += 0.07f;
    --this->state.slots[index].riseAngle;

    if (this->state.slots[index].riseAngle < 10) {
      this->state.slots[index].riseAngle = 10;
      this->state.slots[index].alphaB = 0;
    }

    if (this->state.slots[index].distance >= 4.0f) {
      this->state.slots[index].alphaB -= 3;

      if (this->state.slots[index].alphaB <= 0) {
        this->state.slots[index].alphaB = 0;

        if (this->state.slots[index].process < this->state.duration - 30) {
          this->state.slots[index].distance = 3.37f;

          if (this->state.slots[index].alphaT == 22) {
            this->state.slots[index].riseAngle = 64;
          } else {
            this->state.slots[index].riseAngle = 74;
          }
        }
      }
    } else if (this->state.slots[index].alphaT == 22) {
      this->state.slots[index].alphaB += 5;
    } else {
      this->state.slots[index].alphaB += 10;
    }

    for (sample = 0; sample < 21; ++sample) {
      int limit;
      int angle;

      if (index < 2) {
        angle = (this->state.slots[index].process + index * 90) % 360;
      } else {
        angle = (this->state.slots[index].process * 2 + index * 90) % 360;
      }

      limit = 90 + (sample - middle) * step;

      this->state.slots[index].height[sample] = this->state.slots[index].maxHeight;
      this->state.slots[index].height[sample] += this->state.slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
    }
  }
}

// OFFSET: 0x00BBDF50
// FUNCTION: fn_48787
void CEffectPrim::PrimGI4Heights() {
  int sample;
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;
      this->state.slots[index].distance += 0.04f;
      --this->state.slots[index].riseAngle;

      if (this->state.slots[index].riseAngle < 10) {
        this->state.slots[index].riseAngle = 10;
        this->state.slots[index].alphaB = 0;
      }

      if (this->state.slots[index].distance >= 2.5f) {
        this->state.slots[index].alphaB -= 2;

        if (this->state.slots[index].alphaB <= 0) {
          this->state.slots[index].alphaB = 0;
          this->state.slots[index].distance = 2.1399999f;
          this->state.slots[index].riseAngle = 74;
        }
      } else {
        this->state.slots[index].alphaB += 20;
      }

      for (sample = 0; sample < 21; ++sample) {
        int limit;
        int angle;

        if (index < 2) {
          angle = (this->state.slots[index].process + index * 90) % 360;
        } else {
          angle = (this->state.slots[index].process * 2 + index * 90) % 360;
        }

        limit = sample * 9;

        this->state.slots[index].height[sample] = this->state.slots[index].maxHeight;
        this->state.slots[index].height[sample] += this->state.slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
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

  this->placement.position = this->state.master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;
      this->state.slots[index].alphaT++;

      if (this->state.slots[index].alphaT >= 360) {
        this->state.slots[index].alphaT -= 360;
      }

      this->state.slots[index].distance = 3.0f + g_sinTable[this->state.slots[index].alphaT];
      this->state.slots[index].rotStart += 3;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      for (sample = 0; sample < 21; ++sample) {
        int limit;
        int angle;

        if (index < 2) {
          angle = (this->state.slots[index].process + index * 90) % 360;
        } else {
          angle = (this->state.slots[index].process * 2 + index * 90) % 360;
        }

        limit = 90 + (sample - middle) * step;

        this->state.slots[index].height[sample] = this->state.slots[index].maxHeight * g_sinTable[limit];
        this->state.slots[index].height[sample] += this->state.slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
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

  this->placement.position = this->state.master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;
    this->state.slots[index].distance += 0.04f;
    --this->state.slots[index].riseAngle;

    if (this->state.slots[index].riseAngle < 10) {
      this->state.slots[index].riseAngle = 10;
      this->state.slots[index].alphaB = 0;
    }

    if (this->state.slots[index].distance >= this->state.slots[index].vecTNow.x + 1.0f) {
      this->state.slots[index].alphaB -= 2;

      if (this->state.slots[index].alphaB <= 0) {
        this->state.slots[index].alphaB = 0;
        this->state.slots[index].distance = this->state.slots[index].vecTNow.x;
        this->state.slots[index].riseAngle = 74;
      }
    } else {
      this->state.slots[index].alphaB += 10;

      if (this->state.slots[index].alphaB > 200) {
        this->state.slots[index].alphaB = 200;
      }
    }

    for (sample = 0; sample < 21; ++sample) {
      int limit;
      int angle;

      if (index < 2) {
        angle = (this->state.slots[index].process + index * 90) % 360;
      } else {
        angle = (this->state.slots[index].process * 2 + index * 90) % 360;
      }

      limit = 90 + (sample - middle) * step;

      this->state.slots[index].height[sample] = this->state.slots[index].maxHeight;
      this->state.slots[index].height[sample] += this->state.slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
    }
  }
}

// OFFSET: 0x00BBE790
// FUNCTION: fn_48794
void CEffectPrim::PrimGrandCross2() {
  int middle;
  int step;
  int index;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process >= 10) {
        --this->state.slots[index].alphaB;

        if (this->state.slots[index].alphaB <= 0) {
          this->state.slots[index].alphaB = 0;

          if (this->state.slots[index].process > 30) {
            this->state.slots[index].life = 0;
          }
        }
      } else {
        this->state.slots[index].alphaB += 9;
      }

      this->state.slots[index].height[1] += 0.005f;
      this->state.slots[index].height[0] += 0.005f;
      this->state.slots[index].height[2] = g_sinTable[this->state.slots[index].process] * this->state.slots[index].maxHeight;
    }
  }
}

// OFFSET: 0x00BBE820
// FUNCTION: fn_48814
void CEffectPrim::PrimGroundSample() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].rotStart++;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      this->state.slots[index].maxHeight = 1.5f + g_sinTable[this->state.slots[index].rotStart] * 0.5f;
    }
  }
}

// OFFSET: 0x00BBED80
// FUNCTION: fn_48778
void CEffectPrim::PrimHalfSphere() {
  int index;
  int angle;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    this->state.slots[index].process++;
    this->state.slots[index].rotStart = static_cast<std::int16_t>(this->state.master->parent->render.angle + 180.0f);

    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
    }

    angle = this->state.slots[index].rotStart + 90;

    if (angle >= 360) {
      angle -= 360;
    }

    this->state.slots[index].vecTNow.x = g_cosTable[angle] * 5.0f;
    this->state.slots[index].vecTNow.z = g_sinTable[angle] * 5.0f;

    if (this->state.slots[index].process <= 50 && this->state.slots[index].alphaB < 120) {
      this->state.slots[index].alphaB += 5;
    }
  }
}

// OFFSET: 0x00BBF1A0
// FUNCTION: fn_48805
bool CEffectPrim::PrimHermode() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 1; ++index) {
    if (this->state.slots[index].alphaB < 140) {
      this->state.slots[index].alphaB += 2;
    }

    this->state.slots[index].riseAngle += 1;

    if (this->state.slots[index].riseAngle >= 360) {
      this->state.slots[index].riseAngle -= 360;
    }

    this->state.slots[index].rotStart++;

    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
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
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;

      if (this->state.slots[index].process > 0) {
        if (this->state.slots[index].process > 35) {
          this->state.slots[index].alphaB -= 5;
        }
        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }

        this->state.slots[index].height[0] += 6.0f;
        if (this->state.slots[index].height[0] > 180.0f) {
          this->state.slots[index].height[0] = 180.0f;
        }

        for (value = static_cast<int>(this->state.slots[index].vecTNow.y); value >= 1; value--) {
          this->state.slots[index].height[value] = this->state.slots[index].height[value - 1];
          this->state.slots[index].flag1[value] = this->state.slots[index].flag1[value - 1];
        }

        this->state.slots[index].vecBNow = this->state.master->placement.position;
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
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;

      if (this->state.slots[index].process > 0) {
        if (this->state.slots[index].process > 35) {
          this->state.slots[index].alphaB -= 5;
        }
        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }

        this->state.slots[index].height[0] += 8.0f;
        if (this->state.slots[index].height[0] > 180.0f) {
          this->state.slots[index].height[0] -= 180.0f;
          this->state.slots[index].flag1[0]++;
        }

        for (value = 20; value >= 1; value--) {
          this->state.slots[index].height[value] = this->state.slots[index].height[value - 1];
          this->state.slots[index].flag1[value] = this->state.slots[index].flag1[value - 1];
        }
      }
    }
  }
}

// OFFSET: 0x00BBF740
// FUNCTION: fn_48803
bool CEffectPrim::PrimLandProtector() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 2; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    if (this->state.slots[index].height[4] == 4.0f) {
      this->state.slots[index].rotStart += 6;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }
    } else if (this->state.slots[index].height[4] == 10.0f || this->state.slots[index].height[4] == 11.0f || this->state.slots[index].height[4] == 12.0f) {
      this->state.slots[index].rotStart += 3;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }
    }

    if (this->state.slots[index].height[4] == 2.0f) {
      ++this->state.slots[index].riseAngle;
    } else if (this->state.slots[index].height[4] == 10.0f || this->state.slots[index].height[4] == 11.0f || this->state.slots[index].height[4] == 12.0f) {
      if (this->state.slots[index].height[4] == 10.0f) {
        if (180 >= this->state.slots[index].rotStart) {
          this->state.slots[index].distance -= 0.3f;
        } else {
          this->state.slots[index].distance += 0.3f;
        }
      }
    } else {
      this->state.slots[index].riseAngle += 3;
    }

    if (this->state.slots[index].riseAngle >= 360) {
      this->state.slots[index].riseAngle -= 360;
    }
  }

  return true;
}

// OFFSET: 0x00BBF870
// FUNCTION: fn_48817
bool CEffectPrim::PrimGlowDisc() {
  if (this->state.slots[0].life != 1) {
    return true;
  }

  FaceCamera(this->state.slots);
  this->placement.position = this->state.master->placement.position;
  ++this->state.slots[0].process;

  if (0.0f == this->state.slots[0].height[9]) {
    this->state.slots[0].alphaB += 4;

    if (this->state.slots[0].alphaB > 255) {
      this->state.slots[0].alphaB = 255;
      this->state.slots[0].height[9] = 1.0f;
    }
  } else {
    this->state.slots[0].alphaB -= 2;

    if (this->state.slots[0].alphaB < 0) {
      this->state.slots[0].alphaB = 0;
      this->state.slots[0].height[9] = 0;
    }
  }

  this->state.slots[0].vecBNow.x = g_sinTable[static_cast<int>(this->state.slots[0].height[0])];
  this->state.slots[0].vecBNow.z = g_sinTable[static_cast<int>(this->state.slots[0].height[2])];
  this->state.slots[0].vecBNow.y = g_sinTable[static_cast<int>(this->state.slots[0].height[4])];
  const int angle = static_cast<int>(this->state.slots[0].height[6]);
  this->state.slots[0].vecBNow.x = g_sinTable[angle] * 15.0f + this->state.slots[0].vecBNow.x;
  this->state.slots[0].vecBNow.z = g_cosTable[angle] * 15.0f + this->state.slots[0].vecBNow.z;
  this->state.slots[0].vecBNow.y = this->state.slots[0].vecBNow.y + this->state.slots[0].height[7];

  return true;
}

// OFFSET: 0x00BBF9F0
// FUNCTION: fn_48811
void CEffectPrim::PrimLightSphere() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life > 0) {
      this->state.slots[index].process++;

      if (this->state.slots[index].distance < 10.0f) {
        this->state.slots[index].distance *= 1.02f;
      }

      if (this->state.slots[index].process > 500) {
        if (this->state.slots[index].alphaB > 0) {
          this->state.slots[index].alphaB--;
        }
      }

      this->state.slots[index].fullDisplayAngle += this->state.slots[index].maxHeight;

      if (this->state.slots[index].fullDisplayAngle >= 360) {
        this->state.slots[index].fullDisplayAngle -= 360;
      }
    }
  }
}

// OFFSET: 0x00BBFC60
// FUNCTION: fn_48775
bool CEffectPrim::PrimMagnum2() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;

    if (this->state.slots[index].riseAngle < 0) {
      this->state.slots[index].riseAngle = 0;
    }

    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
    }

    if (this->state.slots[index].process < 9) {
      if (this->state.slots[index].alphaT == 0) {
        this->state.slots[index].alphaB += 10;

        if (this->state.slots[index].alphaB > 80) {
          this->state.slots[index].alphaB = 80;
        }
      } else {
        this->state.slots[index].alphaB += 5;

        if (this->state.slots[index].alphaB > 40) {
          this->state.slots[index].alphaB = 40;
        }
      }
    } else {
      this->state.slots[index].alphaB -= 30;

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
        this->state.slots[index].life = 0;
      }
    }
  }

  return true;
}

// OFFSET: 0x00BBFD20
// FUNCTION: fn_48784
bool CEffectPrim::PrimMapMagicZone() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 1; ++index) {
    if (this->state.slots[index].height[4] == 14.0f) {
      this->state.slots[index].rotStart -= 1;

      if (this->state.slots[index].rotStart < 0) {
        this->state.slots[index].rotStart += 360;
      }
    } else {
      this->state.slots[index].rotStart += 1;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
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

  this->placement.position = this->state.master->placement.position;

  middle = (21 - 1) / 2;
  step = 90 / middle;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      ++this->state.slots[index].process;
      ++this->state.slots[index].rotStart;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].alphaT == 1 && this->state.slots[index].process > 250) {
        --this->state.slots[index].alphaB;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }
      }

      if (this->state.slots[index].process >= 800) {
        this->state.slots[index].maxHeight -= 1.0f;

        if (this->state.slots[index].maxHeight < 0.0f) {
          this->state.slots[index].maxHeight = 0;
        }
      }

      for (value = 0; value < 21; ++value) {
        if (this->state.slots[index].process < 200) {
          this->state.slots[index].height[value] = 0.0f;
        } else if (this->state.slots[index].process <= 290) {
          this->state.slots[index].height[value] = g_sinTable[this->state.slots[index].process - 200] * this->state.slots[index].maxHeight;
        } else {
          this->state.slots[index].height[value] = this->state.slots[index].maxHeight;
        }

        if (this->state.slots[index].height[value] < 0.0f) {
          this->state.slots[index].height[value] = 0;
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
    if (this->state.slots[index].life > 0) {
      ++this->state.slots[index].process;

      if (this->state.slots[index].process <= 180) {
        ++this->state.slots[index].alphaB;
        ++this->state.slots[index].rotStart;
      } else if (this->state.slots[index].process <= 360) {
        --this->state.slots[index].alphaB;
        ++this->state.slots[index].rotStart;
      }

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
      } else if (this->state.slots[index].alphaB >= 250) {
        this->state.slots[index].alphaB = 250;
      }

      if (this->state.slots[index].riseAngle >= 360) {
        this->state.slots[index].riseAngle -= 360;
      }
    }
  }
}

// OFFSET: 0x00BC22F0
// FUNCTION: fn_48800
void CEffectPrim::PrimSTIN5() {
  int index;

  for (index = 0; index < 1; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process++;

      if (this->state.slots[index].process > 0) {
        this->state.slots[index].riseAngle += 30;

        if (this->state.slots[index].riseAngle >= 360) {
          this->state.slots[index].riseAngle -= 360;
        }

        if (this->state.slots[index].process == 1) {
          const float x = this->state.deltaPos.x - this->placement.position.x;
          const float z = this->state.deltaPos.z - this->placement.position.z;
          this->Get_Angle(x, z, &this->state.slots[index].rotStart);
        } else if (this->state.slots[index].process <= 10) {
          this->state.slots[index].alphaB += 6;

          if (this->state.slots[index].alphaB > 60) {
            this->state.slots[index].alphaB = 60;
          }

          this->state.slots[index].height[1] *= 1.02f;
        } else {
          this->state.slots[index].alphaB -= 3;
          this->state.slots[index].height[1] *= 1.04f;

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
            this->state.slots[index].life = 0;
          }
        }

        this->state.slots[index].vecBNow.x += this->state.slots[index].height[1] * g_cosTable[this->state.slots[index].rotStart];
        this->state.slots[index].vecBNow.z += this->state.slots[index].height[1] * g_sinTable[this->state.slots[index].rotStart];

        if (this->state.slots[index].process % 3 == 0) {
          for (int trail = 3; trail >= 1; --trail) {
            this->state.slots[trail].vecBNow = this->state.slots[trail - 1].vecBNow;
            this->state.slots[trail].alphaB = static_cast<std::int16_t>(this->state.slots[trail - 1].alphaB * 0.8f);
            this->state.slots[trail].riseAngle = this->state.slots[trail - 1].riseAngle;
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
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process++;

      if (this->state.slots[index].process > 0) {
        this->state.slots[index].riseAngle += 30;

        if (this->state.slots[index].riseAngle >= 360) {
          this->state.slots[index].riseAngle -= 360;
        }

        if (this->state.slots[index].process == 1) {
          const float x = this->state.deltaPos.x - this->placement.position.x;
          const float z = this->state.deltaPos.z - this->placement.position.z;
          this->Get_Angle(x, z, &this->state.slots[index].rotStart);
        } else if (this->state.slots[index].process <= 10) {
          this->state.slots[index].alphaB += 25;

          if (this->state.slots[index].alphaB > 250) {
            this->state.slots[index].alphaB = 250;
          }

          this->state.slots[index].height[1] *= 1.02f;
        } else {
          this->state.slots[index].alphaB -= 5;
          this->state.slots[index].height[1] *= 1.04f;

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
            this->state.slots[index].life = 0;
          }
        }

        this->state.slots[index].vecBNow.x += this->state.slots[index].height[1] * g_cosTable[this->state.slots[index].rotStart];
        this->state.slots[index].vecBNow.z += this->state.slots[index].height[1] * g_sinTable[this->state.slots[index].rotStart];

        if (this->state.slots[index].process % 3 == 0) {
          for (int trail = 3; trail >= 1; --trail) {
            this->state.slots[trail].vecBNow = this->state.slots[trail - 1].vecBNow;
            this->state.slots[trail].alphaB = static_cast<std::int16_t>(this->state.slots[trail - 1].alphaB * 0.8f);
            this->state.slots[trail].riseAngle = this->state.slots[trail - 1].riseAngle;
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

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;
    this->state.slots[index].height[0] += 1.0f;

    if (this->state.slots[index].height[0] > 10.0f) {
      this->state.slots[index].alphaB -= 2;

      if (this->state.slots[index].alphaB < 0) {
        this->state.slots[index].alphaB = 0;
        this->state.slots[index].life = 0;
      }
    }

    if (this->state.slots[index].flag1[0] == 1) {
      this->state.slots[index].distance += 1.0f;

      if (this->state.slots[index].maxHeight < 2.0f) {
        this->state.slots[index].maxHeight += 0.2f;
      }

      if (this->state.slots[index].process <= 5) {
        this->state.slots[index].alphaB += 5;
      }
    } else {
      this->state.slots[index].distance += 2.0f;

      if (this->state.slots[index].maxHeight < 4.0f) {
        this->state.slots[index].maxHeight += 0.4f;
      }

      if (this->state.slots[index].process <= 7) {
        this->state.slots[index].alphaB += 5;
      }
    }
  }
}

// OFFSET: 0x00BC3340
// FUNCTION: fn_48798
void CEffectPrim::PrimSoulBreaker2() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    const int process = this->state.slots[index].process++;

    if (this->state.slots[index].process <= 0) {
      continue;
    }

    if (process != 0) {
      if (process < 10) {
        this->state.slots[index].alphaB += 10;
        this->state.slots[index].height[1] *= 1.02f;
      } else {
        this->state.slots[index].alphaB -= 5;
        this->state.slots[index].height[1] *= 1.04f;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
          this->state.slots[index].life = 0;
        }
      }
    }

    this->state.slots[index].vecBNow.x += this->state.slots[index].height[1] * g_cosTable[this->state.slots[index].rotStart];
    this->state.slots[index].vecBNow.z += this->state.slots[index].height[1] * g_sinTable[this->state.slots[index].rotStart];
  }
}

// OFFSET: 0x00BC3410
// FUNCTION: fn_48797
void CEffectPrim::PrimSoulBreaker() {
  int index;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      const int process = this->state.slots[index].process++;

      if (this->state.slots[index].process <= 0) {
        continue;
      }

      if (process == 0) {
        this->Get_Angle(this->state.deltaPos.x - this->placement.position.x,
          this->state.deltaPos.z - this->placement.position.z, &this->state.slots[index].rotStart);

        if (this->state.slots[index].flag1[1] == 1) {
          int roll = rand() % 11;

          if (roll < 0) {
            roll = 0;
          }

          this->state.slots[index].rotStart += static_cast<std::int16_t>(roll - 5);
        } else {
          int roll = rand() % 31;

          if (roll < 0) {
            roll = 0;
          }

          this->state.slots[index].rotStart += static_cast<std::int16_t>(roll - 15);
        }

        if (this->state.slots[index].rotStart >= 360) {
          this->state.slots[index].rotStart -= 360;
        }

        if (this->state.slots[index].rotStart < 0) {
          this->state.slots[index].rotStart += 360;
        }
      } else if (process < 10) {
        this->state.slots[index].alphaB += 10;
        this->state.slots[index].height[1] *= 1.02f;
      } else {
        this->state.slots[index].alphaB -= 5;
        this->state.slots[index].height[1] *= 1.04f;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
          this->state.slots[index].life = 0;
        }
      }

      this->state.slots[index].vecBNow.x += this->state.slots[index].height[1] * g_cosTable[this->state.slots[index].rotStart];
      this->state.slots[index].vecBNow.z += this->state.slots[index].height[1] * g_sinTable[this->state.slots[index].rotStart];
    }
  }
}

// OFFSET: 0x00BC35A0
// FUNCTION: fn_48785
bool CEffectPrim::PrimSoulLinkLight() {
  int index;

  FaceCamera(this->state.slots);
  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    const int process = this->state.slots[index].process + 1;
    this->state.slots[index].process = process;

    if (process <= 0) {
      continue;
    }

    if (process <= 10) {
      this->state.slots[index].height[13] += 20.0f;
    } else if (process > 170) {
      this->state.slots[index].height[13] -= 5.0f;

      if (this->state.slots[index].height[13] < 0.0f) {
        this->state.slots[index].height[13] = 0.0f;
      }
    }

    float angle = static_cast<float>(process) / 10.0f / 3.0f + this->state.slots[index].vecTNow.x;
    this->state.slots[index].vecTNow.x = angle;

    if (angle >= 359.0f) {
      this->state.slots[index].vecTNow.x = 359.0f;
      angle = 359.0f;
    }

    this->state.slots[index].vecBPre.x = static_cast<int>(angle) / 6.0f - 30.0f;
    this->state.slots[index].vecBPre.y = -(g_sinTable[static_cast<int>(angle)] * 20.0f) - 40.0f;
    this->state.slots[index].vecBPre.z = 0.0f;
  }

  return true;
}

// OFFSET: 0x00BC3B60
// FUNCTION: fn_48781
void CEffectPrim::PrimSphereWind() {
  int index;

  this->placement.position = this->state.master->placement.position;

  for (index = 0; index < 4; ++index) {
    if (this->state.slots[index].life != 1) {
      continue;
    }

    ++this->state.slots[index].process;
    this->state.slots[index].rotStart += this->state.slots[index].height[1];

    if (this->state.slots[index].rotStart >= 360) {
      this->state.slots[index].rotStart -= 360;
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

    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;
      this->state.slots[index].rotStart += 5 - index;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].process > 0) {
        if (this->state.slots[index].flag1[0] == 0) {
          angle = this->state.slots[index].process * 2;

          if (angle >= 180) {
            this->state.slots[index].flag1[0] = 1;
          } else if (angle >= 135) {
            this->state.slots[index].alphaB--;

            if (this->state.slots[index].alphaB < 0) {
              this->state.slots[index].alphaB = 0;
            }
          }

          this->state.slots[index].maxHeight = this->state.slots[index].flag1[1] * g_sinTable[angle];
        } else {
          this->state.slots[index].alphaB -= 10;

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        for (sample = 0; sample < 21; ++sample) {
          int limit;
          if (index < 2) {
            angle = (this->state.slots[index].process + index * 90) % 360;
          } else {
            angle = (this->state.slots[index].process * 3 + index * 90) % 360;
          }

          limit = sample * 9;

          this->state.slots[index].height[sample] = this->state.slots[index].maxHeight;
          this->state.slots[index].height[sample] += this->state.slots[index].maxHeight * g_sinTable[limit] * 0.3f * g_sinTable[angle];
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
    if (this->state.slots[index].life > 0) {
      this->state.slots[index].process++;

      if (this->state.slots[index].process > 0) {
        if (this->state.slots[index].height[4] == 5.0f) {
          if (this->state.slots[index].process <= 20) {
            this->state.slots[index].alphaB += 8;
          } else {
            this->state.slots[index].alphaB -= 2;

            if (this->state.slots[index].alphaB < 0) {
              this->state.slots[index].alphaB = 0;
            }
          }
        } else if (this->state.slots[index].process <= 5) {
          if (this->state.slots[index].height[4] == 2.0f) {
            this->state.slots[index].alphaB += 2;
          } else if (this->state.slots[index].height[4] == 3.0f) {
            this->state.slots[index].alphaB += 8;
          } else {
            this->state.slots[index].alphaB += 8;
          }
        } else {
          if (this->state.slots[index].height[4] == 2.0f) {
            this->state.slots[index].alphaB -= 1;
          } else if (this->state.slots[index].height[4] == 3.0f) {
            this->state.slots[index].alphaB -= 4;
          } else {
            this->state.slots[index].alphaB -= 4;
          }

          if (this->state.slots[index].alphaB < 0) {
            this->state.slots[index].alphaB = 0;
          }
        }

        this->state.slots[index].vecTNow.x = this->state.slots[index].vecBNow.x + this->state.slots[index].distance * g_cosTable[this->state.slots[index].rotStart];
        this->state.slots[index].vecTNow.z = this->state.slots[index].vecBNow.z + this->state.slots[index].distance * g_sinTable[this->state.slots[index].rotStart];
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
    if (this->state.slots[index].life > 0) {
      ++this->state.slots[index].process;
    }
  }
}

// OFFSET: 0x00BBE650
// FUNCTION: fn_48884
void CEffectPrim::PrimGIExplosion() {
  this->placement.position = this->state.master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process++;
      this->state.slots[index].rotStart += 4;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].process <= 30) {
        this->state.slots[index].alphaB += 8;

        if (this->state.slots[index].alphaB > 160) {
          this->state.slots[index].alphaB = 160;
        }
      }

      this->state.slots[index].distance -= 0.2f;

      for (int value = 0; value < 21; ++value) {
        if (this->state.slots[index].flag1[value] == 0) {
          const float& maxHeight = this->state.slots[index].maxHeight;
          if (this->state.slots[index].process <= 90) {
            this->state.slots[index].height[value] = g_sinTable[value * 9] * maxHeight * g_sinTable[this->state.slots[index].process];
          }

          if (this->state.slots[index].height[value] > g_sinTable[value * 9] * maxHeight) {
            this->state.slots[index].height[value] = g_sinTable[value * 9] * maxHeight;
            this->state.slots[index].flag1[value] = 1;
          }

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0;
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
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;
  this->state.speed += this->state.accel;
  Forward(this->state.speed3d, this->state.speed, this->state.transform.values);
  this->state.deltaPos += this->state.speed3d;
  this->placement.position = this->state.deltaPos + this->state.orgPos;

  if ((this->state.pattern & 1u) != 0 && this->state.stateCnt >= this->state.chCnt) {
    this->state.accel = 0;
    this->state.speed = 0;
  }

  this->ProcessAlpha();
}

// OFFSET: 0x00BB8A40
// FUNCTION: fn_51481
void CEffectPrim::Prim3DSpline() {
  this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

  vector3d start;
  vector3d end;

  start.x = this->state.orgPos.x + (this->state.radius * ClientSine(static_cast<int>(this->state.longitude)));
  start.y = this->state.orgPos.y;
  start.z = this->state.orgPos.z - (this->state.radius * ClientCosine(static_cast<int>(this->state.longitude)));

  end.x = this->state.orgPos.x + (this->state.radius * ClientSine(static_cast<int>(this->state.longitude + this->state.longSpeed)));
  end.y = this->state.orgPos.y;
  end.z = this->state.orgPos.z - (this->state.radius * ClientCosine(static_cast<int>(this->state.longitude + this->state.longSpeed)));

  this->state.segPos[0].Set(start.x, start.y, start.z);
  this->state.segPos[1].Set(end.x, end.y + this->state.heightSpeed, end.z);
  this->state.segPos[2].Set(start.x, start.y - this->state.size, start.z);
  this->state.segPos[3].Set(end.x, end.y + this->state.heightSpeed - this->state.size, end.z);

  this->ProcessAlpha();
  this->ShiftSegment();
  this->state.longitude += this->state.longSpeed;
  this->state.deltaPos2.y += this->state.heightSpeed;
}

// OFFSET: 0x00BBB070
// FUNCTION: fn_51482
bool CEffectPrim::PrimBottomSpr() {
  FollowMaster(*this);

  for (int ec = 0; ec < 1; ++ec) {
    if (this->state.slots[ec].life == 1) {
      ++this->state.slots[ec].process;

      if (this->state.slots[ec].flag1[4] == 1) {
        FollowMaster(*this);
      } else {
        this->placement.position = this->state.slots[ec].vecBPre;
      }
    }
  }

  if ((this->state.pattern & 0x20) != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->state.roll = this->render.angle - mode->camera->camera.yaw;
  }

  this->ProcessAlpha();
  this->ShiftSegment();
  return this->AnimMotion() != 0;
}

// OFFSET: 0x00BC1910
// FUNCTION: fn_51483
bool CEffectPrim::PrimSMA2() {
  for (int index = 0; index < 4; ++index) {
    if (this->state.slots[index].life == 1) {
      this->state.slots[index].process += 1;
      this->state.slots[index].rotStart += index + 3;

      if (this->state.slots[index].rotStart >= 360) {
        this->state.slots[index].rotStart -= 360;
      }

      if (this->state.slots[index].process >= this->state.duration - 40) {
        this->state.slots[index].alphaB -= 5;

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }
      } else if (this->state.slots[index].process < 40) {
        this->state.slots[index].alphaB += 5;

        if (this->state.slots[index].alphaB > 180) {
          this->state.slots[index].alphaB = 180;
        }
      }

      if (this->state.deltaPos2.x > 50.0f) {
        if (this->state.slots[index].alphaB > 200.0f - (this->state.deltaPos2.x - 50.0f) * 5.0f) {
          this->state.slots[index].alphaB = static_cast<std::int16_t>(200.0f - (this->state.deltaPos2.x - 50.0f) * 5.0f);
        }

        if (this->state.slots[index].alphaB < 0) {
          this->state.slots[index].alphaB = 0;
        }
      }

      for (int value = 0; value < 21; ++value) {
        if (this->state.slots[index].flag1[value] == 0) {
          if (this->state.slots[index].process <= 90) {
            this->state.slots[index].height[value] = this->state.slots[index].maxHeight * g_sinTable[value * 9] * g_sinTable[this->state.slots[index].process];
          }

          if (this->state.slots[index].height[value] > this->state.slots[index].maxHeight * g_sinTable[value * 9]) {
            this->state.slots[index].height[value] = this->state.slots[index].maxHeight * g_sinTable[value * 9];
            this->state.slots[index].flag1[value] = 1;
          }

          if (this->state.slots[index].height[value] < 0.0f) {
            this->state.slots[index].height[value] = 0;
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
  CRagEffect* const mp = this->state.master;
  if (mp == nullptr) {
    return false;
  }

  switch (this->state.count) {
    case PP_2DTEXTURE:
      if (this->state.slots[0].life < 98 && g_updateTick == 0) {
        return true;
      }
      break;
    case PP_3DCROSSTEXTURE:
      if (this->state.slots[0].life != 99 && g_updateTick == 0) {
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
    case PP_WAVE_HEIGHTS_SLOW:
      this->placement.position = this->state.master->placement.position;
      if (g_updateTick == 0) {
        return true;
      }
      break;
    default:
      if (g_updateTick == 0) {
        return true;
      }
      break;
  }

  switch (this->state.count) {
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
      this->state.orgPos = this->state.master->placement.position + this->state.deltaPos2;

      const float x0 = ClientSine(static_cast<int>(this->state.longitude)) * this->state.radius + this->state.orgPos.x;
      const float y0 = this->state.orgPos.y;
      const float z0 = this->state.orgPos.z - ClientCosine(static_cast<int>(this->state.longitude)) * this->state.radius;
      const float x1 =
        ClientSine(static_cast<int>(this->state.longitude + this->state.longSpeed)) * this->state.radius + this->state.orgPos.x;
      const float y1 = this->state.orgPos.y;
      const float z1 =
        this->state.orgPos.z - ClientCosine(static_cast<int>(this->state.longitude + this->state.longSpeed)) * this->state.radius;

      this->state.segPos[0] = {x0, y0, z0};
      this->state.segPos[1] = {x1, y1 + this->state.heightSpeed, z1};
      this->state.segPos[2] = {x0, y0 - this->state.size, z0};
      this->state.segPos[3] = {x1, (y1 + this->state.heightSpeed) - this->state.size, z1};
      this->ProcessAlpha();
      this->ShiftSegment();
      this->state.longitude = this->state.longSpeed + this->state.longitude;
      this->state.deltaPos2.y += this->state.heightSpeed;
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
      this->PrimMagnum2();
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
        if (this->state.slots[index].life == 1) {
          this->state.slots[index].process += 1;
          this->state.slots[index].rotStart += index + 3;

          if (this->state.slots[index].rotStart >= 360) {
            this->state.slots[index].rotStart -= 360;
          }

          if (this->state.slots[index].process >= this->state.duration - 40) {
            this->state.slots[index].alphaB -= 5;

            if (this->state.slots[index].alphaB < 0) {
              this->state.slots[index].alphaB = 0;
            }
          } else if (this->state.slots[index].process < 40) {
            this->state.slots[index].alphaB += 5;

            if (this->state.slots[index].alphaB > 180) {
              this->state.slots[index].alphaB = 180;
            }
          }

          if (this->state.deltaPos2.x > 50.0f) {
            if (this->state.slots[index].alphaB > 200.0f - (this->state.deltaPos2.x - 50.0f) * 5.0f) {
              this->state.slots[index].alphaB = static_cast<std::int16_t>(200.0f - (this->state.deltaPos2.x - 50.0f) * 5.0f);
            }

            if (this->state.slots[index].alphaB < 0) {
              this->state.slots[index].alphaB = 0;
            }
          }

          for (int value = 0; value < 21; ++value) {
            if (this->state.slots[index].flag1[value] == 0) {
              if (this->state.slots[index].process <= 90) {
                this->state.slots[index].height[value] = this->state.slots[index].maxHeight * g_sinTable[value * 9] * g_sinTable[this->state.slots[index].process];
              }

              if (this->state.slots[index].height[value] > this->state.slots[index].maxHeight * g_sinTable[value * 9]) {
                this->state.slots[index].height[value] = this->state.slots[index].maxHeight * g_sinTable[value * 9];
                this->state.slots[index].flag1[value] = 1;
              }

              if (this->state.slots[index].height[value] < 0.0f) {
                this->state.slots[index].height[value] = 0;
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
      EffectPrimitiveSlot& slot = this->state.slots[0];
      const vector3d& masterPosition = this->state.master->placement.position;
      this->placement.position = masterPosition;

      if (slot.life == 1) {
        ++slot.process;

        if (slot.flag1[4] == 1) {
          this->placement.position = masterPosition;
        } else {
          this->placement.position = slot.vecBPre;
        }
      }

      if ((this->state.pattern & 0x20) != 0) {
        CGameMode* mode = g_modeMgr.GetGameMode();
        this->state.roll = this->render.angle - mode->camera->camera.yaw;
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
      std::sprintf(text, "Illegal Effect PrimitiveId %d", this->state.count);
      ShowErrorDialog(text, 0);
    } break;
    case PP_3DSHINELIGHT:
      break;
  }

  ++this->state.stateCnt;

  if (this->state.stateCnt > this->state.duration) {
    return false;
  }

  return true;
}
