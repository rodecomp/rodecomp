#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotionHelpers.h"

#include <cstdlib>
#include "Client/Mode/CGameMode.h"

// INLINED
static void TickLiveSlots(EffectPrimitiveSlot* slots) {
  for (int index = 0; index < 4; ++index) {
    if (slots[index].life == 1) {
      ++slots[index].process;
    }
  }
}

namespace {
  // INLINED
  template <typename Retarget>
  inline void StepTowardAngle(float& angle, float target, float step, Retarget retarget) {
    const float difference = angle - target;

    if (difference < 180.0f && difference >= 0.0f) {
      angle -= step;

      if (angle <= target) {
        retarget();
      }
    } else if (difference < -180.0f) {
      angle -= step;

      if (angle <= target - 360.0f) {
        retarget();
      }
    } else {
      angle += step;

      if (angle >= target) {
        retarget();
      }
    }
  }

  // INLINED
  inline void WrapAngle(float& angle) {
    if (angle < 0.0f) {
      angle += 360.0f;
    }

    if (angle >= 360.0f) {
      angle -= 360.0f;
    }
  }

  // INLINED
  inline void MoveWanderingSlot(EffectPrimitiveSlot& slot) {
    const float* angles = slot.height;
    const float speed = slot.maxHeight;
    slot.vecBPre.x += speed * g_cosTable[static_cast<int>(angles[2])];
    slot.vecBPre.z += speed * g_sinTable[static_cast<int>(angles[2])];
    slot.vecBPre.y -= speed * g_sinTable[static_cast<int>(angles[4])];
    slot.vecBNow.x += speed * g_cosTable[static_cast<int>(angles[7])];
    slot.vecBNow.z += speed * g_sinTable[static_cast<int>(angles[7])];
    slot.vecBNow.y += speed * g_sinTable[static_cast<int>(angles[9])];
  }
}

// OFFSET: 0x00BEBC40
// FUNCTION: fn_19971
void CEffectPrim::PrimWaterFall() {
  constexpr int slotCount = sizeof(this->slots) / sizeof(this->slots[0]);
  for (int index = 0; index < slotCount; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life > 0) {
      ++slot.process;
    }
  }
}

// OFFSET: 0x00BEB020
// FUNCTION: fn_19966
unsigned char CEffectPrim::FollowMasterAndAdvance() {
  FollowMaster(*this);
  return this->AnimMotion();
}

// OFFSET: 0x00BE9560
// FUNCTION: fn_19952
void CEffectPrim::FollowMasterAndTickSlots() {
  FollowMaster(*this);
  TickLiveSlots(this->slots);
}

// OFFSET: 0x00BE8770
// FUNCTION: fn_19944
bool CEffectPrim::FollowMasterAndTickSlots2() {
  FollowMaster(*this);
  TickLiveSlots(this->slots);
  return true;
}

// OFFSET: 0x00BE7820
// FUNCTION: fn_19938
void CEffectPrim::PrimGI4() {
  FollowMaster(*this);

  const int middle = (21 - 1) / 2;
  const int m2 = 90 / middle;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process > 0) {
        this->slots[index].distance += 0.07f;

        this->slots[index].riseAngle -= 1;

        if (this->slots[index].riseAngle < 10) {
          this->slots[index].riseAngle = 10;
          this->slots[index].alphaB = 0;
        }

        if (this->slots[index].distance >= 3.5f) {
          this->slots[index].alphaB -= 3;

          if (this->slots[index].alphaB <= 0) {
            this->slots[index].alphaB = 0;

            this->slots[index].distance = 3.5f - 0.63f;
            this->slots[index].riseAngle = 65 + 9;
          }
        } else {
          this->slots[index].alphaB += 10;
        }

        for (int value = 0; value < 21; ++value) {
          int pr;

          if (index < 2) {
            pr = (this->slots[index].process + index * 90) % 360;
          } else {
            pr = (this->slots[index].process * 2 + index * 90) % 360;
          }

          const int sinLimit = 90 + (value - middle) * m2;

          this->slots[index].height[value] = this->slots[index].maxHeight;
          this->slots[index].height[value] += this->slots[index].maxHeight * g_sinTable[sinLimit] * 0.15f * g_sinTable[pr];
        }
      }
    }
  }
}

// OFFSET: 0x00BE7AD0
// FUNCTION: fn_19940
void CEffectPrim::PrimGI1() {
  FollowMaster(*this);

  const int middle = (21 - 1) / 2;
  const int m2 = 90 / middle;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process > 0) {
        this->slots[index].distance += 0.07f;

        this->slots[index].riseAngle -= 1;

        if (this->slots[index].riseAngle < 10) {
          this->slots[index].riseAngle = 10;
          this->slots[index].alphaB = 0;
        }

        if (this->slots[index].distance >= 4.0f) {
          this->slots[index].alphaB -= 3;

          if (this->slots[index].alphaB <= 0) {
            this->slots[index].alphaB = 0;

            if (this->slots[index].process < this->duration - 30) {
              this->slots[index].distance = 4.0f - 0.63f;
              this->slots[index].riseAngle = 65 + 9;
            }
          }
        } else {
          this->slots[index].alphaB += 10;
        }

        for (int value = 0; value < 21; ++value) {
          int pr;

          if (index < 2) {
            pr = (this->slots[index].process + index * 90) % 360;
          } else {
            pr = (this->slots[index].process * 2 + index * 90) % 360;
          }

          const int sinLimit = 90 + (value - middle) * m2;

          this->slots[index].height[value] = this->slots[index].maxHeight;
          this->slots[index].height[value] += this->slots[index].maxHeight * g_sinTable[sinLimit] * 0.3f * g_sinTable[pr];
        }
      }
    }
  }
}

// OFFSET: 0x00BE8900
// FUNCTION: fn_19946
bool CEffectPrim::PrimCHOOKGI() {
  FaceCamera<39>(this->slots);
  FollowMaster(*this);

  int ec = 0;
  if (this->slots[ec].life == 1) {
    ++this->slots[ec].process;

    if (this->slots[ec].process <= 100) {
      this->slots[ec].alphaB += 2;

      if (this->slots[ec].alphaB > 255) {
        this->slots[ec].alphaB = 255;
      }
    }

    for (int value = 0; value < 6; value += 2) {
      if (this->slots[ec].height[value + 1] > this->slots[ec].height[value]) {
        this->slots[ec].height[value] += 1.0f;

        if (this->slots[ec].height[value] > 359.0f) {
          this->slots[ec].height[value] = 359.0f;
        }

        if (this->slots[ec].height[value] > this->slots[ec].height[value + 1]) {
          this->slots[ec].height[value + 1] = static_cast<float>(SafeRandom(static_cast<int>(this->slots[ec].height[value])));
        }
      } else {
        this->slots[ec].height[value] -= 1.0f;

        if (this->slots[ec].height[value] < 0.0f) {
          this->slots[ec].height[value] = 0.0f;
        }

        if (this->slots[ec].height[value] <= this->slots[ec].height[value + 1]) {
          this->slots[ec].height[value + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(this->slots[ec].height[value])));
        }
      }
    }

    if (this->slots[ec].flag1[0] == 0) {
      this->slots[ec].height[6] += 1.0f;

      if (this->slots[ec].height[6] >= 360.0f) {
        this->slots[ec].height[6] -= 360.0f;
      }
    } else if (this->slots[ec].flag1[0] >= 10) {
      if (this->slots[ec].process % (this->slots[ec].flag1[0] - 9) == 0) {
        this->slots[ec].height[6] += 1.0f;

        if (this->slots[ec].height[6] >= 360.0f) {
          this->slots[ec].height[6] -= 360.0f;
        }
      }
    } else {
      if (this->slots[ec].process % 2 == 0) {
        this->slots[ec].height[6] += 1.0f;

        if (this->slots[ec].height[6] >= 360.0f) {
          this->slots[ec].height[6] -= 360.0f;
        }
      }
    }

    if (this->slots[ec].height[10] == 1.0f) {
      this->slots[ec].vecBNow.x = 0.7f * g_sinTable[static_cast<int>(this->slots[ec].height[0])];
      this->slots[ec].vecBNow.z = 0.7f * g_sinTable[static_cast<int>(this->slots[ec].height[2])];
      this->slots[ec].vecBNow.y = 0.7f * g_sinTable[static_cast<int>(this->slots[ec].height[4])];

      this->slots[ec].vecBNow.x += 5.5f * g_sinTable[static_cast<int>(this->slots[ec].height[6])];
      this->slots[ec].vecBNow.z += 5.5f * g_cosTable[static_cast<int>(this->slots[ec].height[6])];
    } else {
      if (this->slots[ec].flag1[0] == 0) {
        this->slots[ec].vecBNow.x = 1.0f * g_sinTable[static_cast<int>(this->slots[ec].height[0])];
        this->slots[ec].vecBNow.z = 1.0f * g_sinTable[static_cast<int>(this->slots[ec].height[2])];
        this->slots[ec].vecBNow.y = 1.0f * g_sinTable[static_cast<int>(this->slots[ec].height[4])];
      } else {
        this->slots[ec].vecBNow.x = 0.5f * g_sinTable[static_cast<int>(this->slots[ec].height[0])];
        this->slots[ec].vecBNow.z = 0.5f * g_sinTable[static_cast<int>(this->slots[ec].height[2])];
        this->slots[ec].vecBNow.y = 0.5f * g_sinTable[static_cast<int>(this->slots[ec].height[4])];
      }

      this->slots[ec].vecBNow.x += 7.0f * g_sinTable[static_cast<int>(this->slots[ec].height[6])];
      this->slots[ec].vecBNow.z += 7.0f * g_cosTable[static_cast<int>(this->slots[ec].height[6])];
    }

    this->slots[ec].vecBNow.y += this->slots[ec].height[7];

    float& spin = this->slots[ec].height[8];
    spin += static_cast<float>(5 + ClampedRandom(5));

    if (spin >= 360.0f) {
      spin -= 360.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BE8680
// FUNCTION: fn_19943
bool CEffectPrim::PrimTextureSpin() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    const int process = this->slots[index].process + 1;
    this->slots[index].process = process;

    if (this->slots[index].height[2] == 0.0f) {
      this->slots[index].rotStart += 6;
      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }
      this->slots[index].riseAngle += 3;
      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }
    }

    if (process % 4 == 0) {
      this->slots[index].height[1] += 1.0f;
    }

    const float frames = static_cast<float>(this->totalTexture);
    if (this->slots[index].height[1] >= frames) {
      this->slots[index].height[1] -= frames;
    }
  }

  return true;
}

// OFFSET: 0x00BE9490
// FUNCTION: fn_19951
void CEffectPrim::PrimScrollTexture() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1 || ++slot.process <= 0) {
      continue;
    }

    slot.alphaB += 2;
    if (slot.alphaB > 255) {
      slot.alphaB = 255;
    }

    slot.height[1] += 1.0f;
    if (slot.height[1] >= this->totalTexture) {
      slot.height[1] = 0.0f;
    }

    slot.distance -= 0.66f;
    slot.height[10] -= 1.0f;
    if (slot.distance < 0.0f) {
      slot.distance += slot.maxHeight;
    }
    if (slot.height[10] < 0.0f) {
      slot.height[10] += slot.maxHeight;
    }
  }
}

// OFFSET: 0x00BE95C0
// FUNCTION: fn_19953
void CEffectPrim::PrimFrameFade() {
  FaceCamera<40>(this->slots);

  int frameDelay = 3;
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    if (++this->slots[index].process % frameDelay == 0) {
      ++this->slots[index].flag1[0];
      const int frames = this->totalTexture;
      if (this->slots[index].flag1[0] >= frames) {
        this->slots[index].flag1[0] = static_cast<char>(frames - 1);
        this->slots[index].alphaB -= 15;
      }
    }

    if (this->slots[index].alphaB >= 255) {
      this->slots[index].alphaB = 255;
    } else if (this->slots[index].alphaB < 0) {
      this->slots[index].alphaB = 0;
    }
  }
}

// OFFSET: 0x00BEB3E0
// FUNCTION: fn_19969
void CEffectPrim::PrimRiseFollow() {
  FaceCamera<41>(this->slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1 || ++this->slots[index].process <= 0) {
      continue;
    }

    this->slots[index].rotStart += 5;
    if (this->slots[index].rotStart > 100) {
      this->slots[index].alphaB -= 2;
      this->slots[index].rotStart = 100;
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

// OFFSET: 0x00BE99A0
// FUNCTION: fn_19956
void CEffectPrim::PrimRandomSpin() {
  FaceCamera<42>(this->slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    const int process = slot.process + 1;
    slot.process = process;
    if (process <= 0) {
      continue;
    }

    slot.fullDisplayAngle -= 10;
    if (slot.fullDisplayAngle < 0) {
      slot.fullDisplayAngle += 360;
    }

    if (process == 1) {
      const int angle = std::rand() % 360;
      slot.rotStart = static_cast<std::int16_t>(angle >= 0 ? angle : 0);
    } else if (process <= 10) {
      slot.alphaB += 10;
    } else if (process > 100 && --slot.alphaB < 0) {
      slot.alphaB = 0;
      slot.life = 0;
    }
  }
}

// OFFSET: 0x00BEA220
// FUNCTION: fn_19961
void CEffectPrim::PrimHeightRamp() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    const int process = this->slots[index].process + 1;
    this->slots[index].process = process;
    this->slots[index].rotStart += 1;
    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }

    if (process >= 125) {
      this->slots[index].alphaB -= 15;
      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
      this->slots[index].maxHeight -= 5.0f;
      if (this->slots[index].maxHeight < 0.0f) {
        this->slots[index].maxHeight = 0.0f;
      }
    }

    for (int i = 0; i < 21; ++i) {
      if (this->slots[index].process < 100) {
        this->slots[index].height[i] = 0.0f;
      } else if (this->slots[index].process <= 115) {
        this->slots[index].height[i] = g_sinTable[6 * this->slots[index].process - 600] * this->slots[index].maxHeight;
      } else {
        this->slots[index].height[i] = this->slots[index].maxHeight;
      }

      if (this->slots[index].height[i] < 0.0f) {
        this->slots[index].height[i] = 0.0f;
      }
    }
  }
}

// OFFSET: 0x00BE7600
// FUNCTION: fn_19935
bool CEffectPrim::IsPartyVisible() {
  if (this->master) {
    return this->master->PartyEffectVisible();
  }

  return false;
}

// OFFSET: 0x00BE7620
// FUNCTION: fn_19936
bool CEffectPrim::PrimTwinSpin() {
  FollowMaster(*this);

  ++this->slots[0].process;
  this->slots[0].riseAngle += 3;

  if (this->slots[0].riseAngle >= 360) {
    this->slots[0].riseAngle -= 360;
  }

  if (this->slots[0].process > this->duration - 25) {
    this->slots[0].alphaB -= 8;

    if (this->slots[0].alphaB < 0) {
      this->slots[0].alphaB = 0;
    }
  }

  ++this->slots[1].process;
  this->slots[1].riseAngle += 3;

  if (this->slots[1].riseAngle >= 360) {
    this->slots[1].riseAngle -= 360;
  }

  if (this->slots[1].process > this->duration - 25) {
    this->slots[1].alphaB -= 8;

    if (this->slots[1].alphaB < 0) {
      this->slots[1].alphaB = 0;
    }
  }

  return true;
}

// OFFSET: 0x00BE90C0
// FUNCTION: fn_19948
void CEffectPrim::PrimFlashFade() {
  FaceCamera<43>(this->slots);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    ++slot.process;

    if (slot.process <= 15) {
      slot.alphaB += 13;
      if (slot.alphaB > 255) {
        slot.alphaB = 255;
      }
    } else if (slot.process > 20) {
      slot.alphaB -= 3;
      if (slot.alphaB < 0) {
        slot.life = 0;
        slot.alphaB = 0;
      }
    }
  }
}

// OFFSET: 0x00BEB330
// FUNCTION: fn_19968
bool CEffectPrim::PrimFadeAlpha() {
  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    ++slot.process;

    if (slot.process < 50) {
      this->alpha += 5.0f;
      if (this->alpha > 150.0f) {
        this->alpha = 150.0f;
      }
    } else if (slot.process > this->duration - 50) {
      this->alpha -= 5.0f;
      if (this->alpha < 0.0f) {
        this->alpha = 0.0f;
      }
    }
  }

  this->ProcessAlpha();
  this->ShiftSegment();
  return this->AnimMotion();
}

// OFFSET: 0x00BE92B0
// FUNCTION: fn_19950
void CEffectPrim::PrimFrameScroll() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1 || ++slot.process <= 0) {
      continue;
    }

    slot.height[1] += 1.0f;
    if (slot.height[1] >= this->totalTexture) {
      slot.height[1] = 0.0f;
    }

    slot.distance -= 1.0f;
    if (slot.distance < 0.0f) {
      slot.distance += slot.maxHeight;
    }
  }
}

// OFFSET: 0x00BEA310
// FUNCTION: fn_19962
void CEffectPrim::PrimFramePhase() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1 || ++slot.process <= 0) {
      continue;
    }

    slot.height[1] += 1.0f;
    if (slot.height[1] >= this->totalTexture) {
      slot.height[1] = 0.0f;
    }

    slot.height[9] = slot.height[2] + slot.height[9];
    if (slot.height[9] >= 1.0f) {
      slot.height[9] -= 1.0f;
    }
  }
}

// OFFSET: 0x00BE9CE0
// FUNCTION: fn_19958
void CEffectPrim::PrimTrailShift() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;
    this->slots[index].vecBNow = this->placement.position;
    this->slots[index].vecBNow.y -= 10.0f;

    if (this->slots[index].process <= 0) {
      continue;
    }

    const int delay = index * 10;
    if (this->slots[index].alphaT == 1) {
      if (this->slots[index].process > delay) {
        this->slots[index].riseAngle += 2;
      }
      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }
    } else {
      if (this->slots[index].process > delay) {
        this->slots[index].riseAngle -= 2;
      }
      if (this->slots[index].riseAngle < 0) {
        this->slots[index].riseAngle += 360;
      }
    }

    if (this->slots[index].process > 60) {
      this->slots[index].alphaB -= 6;
      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }
    if (this->slots[index].alphaB < 0) {
      this->slots[index].alphaB = 0;
    }

    if (this->slots[index].process == 1) {
      for (int step = 0; step < 21; ++step) {
        this->slots[index].height[0] += 9.0f;
        if (this->slots[index].height[0] > 180.0f) {
          this->slots[index].height[0] = 180.0f;
          continue;
        }

        for (int point = static_cast<int>(this->slots[index].vecTNow.y); point >= 1; --point) {
          this->slots[index].height[point] = this->slots[index].height[point - 1];
          this->slots[index].flag1[point] = this->slots[index].flag1[point - 1];
        }
      }
    }
  }
}

// OFFSET: 0x00BE75D0
// FUNCTION: fn_19934
void CEffectPrim::ScaleByMaster(float& scale) const {
  if (this->master && this->master->parent && this->count == PP_3DPARTICLE) {
    this->master->parent->ScaleByFadePulse(scale);
  }
}

// OFFSET: 0x00BE87D0
// FUNCTION: fn_19945
void CEffectPrim::PrimHoverFollow() {
  FaceCamera<44>(this->slots);
  this->placement.position = this->master->placement.position;

  for (int index = 0; index < 1; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      this->slots[index].height[8] += 5.0f;
      if (this->slots[index].height[8] >= 360.0f) {
        this->slots[index].height[8] -= 360.0f;
      }

      ++this->slots[index].rotStart;
      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      this->slots[index].vecBNow.x = this->placement.position.x;
      this->slots[index].vecBNow.z = this->placement.position.z;
      this->slots[index].vecBPre.y = this->placement.position.y - 6.0f;
      this->slots[index].vecBNow.y = g_sinTable[this->slots[index].rotStart] * 3.0f + this->slots[index].vecBPre.y;
    }
  }
}

// OFFSET: 0x00BE9690
// FUNCTION: fn_19954
void CEffectPrim::PrimGlowFollow() {
  CEffectPrim& prim = *this;
  FaceCamera<45>(prim.slots);
  this->placement.position = prim.master->placement.position;

  if (prim.slots[0].life != 1) {
    return;
  }

  const char kind = prim.slots[0].flag1[4];
  if (++prim.slots[0].process < 30) {
    if (kind == GLOW_FOLLOW_BRIGHT_PALE_GREEN) {
      prim.slots[0].alphaB += 8;
    }
    if (kind != GLOW_FOLLOW_BRIGHT_PALE_GREEN) {
      prim.slots[0].alphaB += 3;
      if (prim.slots[0].alphaB >= 60) {
        prim.slots[0].alphaB = 60;
      }
    }
  }

  if (prim.slots[0].alphaB >= 255) {
    prim.slots[0].alphaB = 255;
  } else if (prim.slots[0].alphaB < 0) {
    prim.slots[0].alphaB = 0;
  }

  prim.slots[0].height[8] += 1.0f;
  if (prim.slots[0].height[8] >= 360.0f) {
    prim.slots[0].height[8] -= 360.0f;
  }

  prim.slots[0].vecBNow.y = prim.slots[0].vecBPre.y;
  prim.slots[0].vecBNow.x = this->placement.position.x;
  prim.slots[0].vecBNow.z = this->placement.position.z;
}

// OFFSET: 0x00BEA100
// FUNCTION: fn_19960
bool CEffectPrim::PrimOrbitFade() {
  FaceCamera<46>(this->slots);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    if (++this->slots[index].process < 10) {
      this->slots[index].alphaB += 25;
    }
    if (this->slots[index].alphaB >= 255) {
      this->slots[index].alphaB = 255;
    }

    if (this->slots[index].vecBNow.y >= 0.0f) {
      this->slots[index].alphaB -= 15;
    } else {
      this->slots[index].vecBNow.y += this->slots[index].maxHeight;
    }

    const short angle = this->slots[index].fullDisplayAngle;
    this->slots[index].vecBNow.x = this->slots[index].height[0] * g_cosTable[angle];
    this->slots[index].vecBNow.z = this->slots[index].height[0] * g_sinTable[angle];

    if (this->slots[index].alphaB < 0) {
      this->slots[index].alphaB = 0;
      this->slots[index].life = 0;
    }

    if (angle >= 360) {
      this->slots[index].fullDisplayAngle = static_cast<std::int16_t>(angle - 360);
    }
  }

  return true;
}

// OFFSET: 0x00BE76E0
// FUNCTION: fn_19937
void CEffectPrim::PrimWaveHeights() {
  FollowMaster(*this);

  const int middle = (21 - 1) / 2;
  const int m2 = 90 / middle;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process > 0) {
        this->slots[index].rotStart += 3;

        if (this->slots[index].rotStart >= 360) {
          this->slots[index].rotStart -= 360;
        }

        if (this->slots[index].process < 30) {
          this->slots[index].alphaB += 3;

          if (this->slots[index].alphaB > 100) {
            this->slots[index].alphaB = 100;
          }
        }

        if (this->slots[index].process > this->duration - 46) {
          this->slots[index].alphaB -= 2;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        for (int value = 0; value < 21; ++value) {
          int pr;

          if (index < 2) {
            pr = (this->slots[index].process + index * 90) % 360;
          } else {
            pr = (this->slots[index].process * 2 + index * 90) % 360;
          }

          const int sinLimit = 90 + (value - middle) * m2;

          this->slots[index].height[value] = this->slots[index].maxHeight;
          float wave = g_sinTable[sinLimit];
          wave *= this->slots[index].maxHeight;
          this->slots[index].height[value] += wave * 0.3f * g_sinTable[pr];
        }
      }
    }
  }
}

// OFFSET: 0x00BE7970
// FUNCTION: fn_19939
void CEffectPrim::PrimWaveHeightsSlow() {
  FollowMaster(*this);

  const int middle = (21 - 1) / 2;
  const int m2 = 90 / middle;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      ++this->slots[index].process;

      if (this->slots[index].process > 0) {
        this->slots[index].rotStart += 1;

        if (this->slots[index].rotStart >= 360) {
          this->slots[index].rotStart -= 360;
        }

        if (this->slots[index].process < 30) {
          this->slots[index].alphaB += 5;
          int limit = 150;
          if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
            limit = 80;
          }

          if (this->slots[index].alphaB > limit) {
            this->slots[index].alphaB = static_cast<std::int16_t>(limit);
          }
        }

        if (this->slots[index].process > this->duration - 46) {
          this->slots[index].alphaB -= 4;

          if (this->slots[index].alphaB < 0) {
            this->slots[index].alphaB = 0;
          }
        }

        for (int value = 0; value < 21; ++value) {
          int pr;

          if (index < 2) {
            pr = (this->slots[index].process + index * 90) % 360;
          } else {
            pr = (this->slots[index].process * 2 + index * 90) % 360;
          }

          const int sinLimit = 90 + (value - middle) * m2;

          const float base = this->slots[index].maxHeight;
          this->slots[index].height[value] = base;
          this->slots[index].height[value] = g_sinTable[sinLimit] * this->slots[index].maxHeight * 0.3f * g_sinTable[pr] + base;
        }
      }
    }
  }
}

// OFFSET: 0x00BE9170
// FUNCTION: fn_19949
void CEffectPrim::PrimTextureFrames() {
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life == 1 && ++slot.process > 0) {
      slot.height[1] += 1.0f;
      if (slot.height[1] >= this->totalTexture) {
        slot.height[1] = 0.0f;
      }
    }
  }
}

// OFFSET: 0x00BE97D0
// FUNCTION: fn_19955
void CEffectPrim::PrimBreathingWave() {
  FollowMaster(*this);

  int period = 100;
  int steps = 360;
  int phase = 0;
  for (int index = 0; index < 4; ++index, phase += 90) {
    if (this->slots[index].life != 1) {
      continue;
    }

    const int cycle = ++this->slots[index].process % period;
    if (cycle == 0) {
      this->size = 4.0f;
    } else if (cycle == 25) {
      this->size = 6.0f;
    } else if (cycle == 50) {
      this->size = 7.0f;
    } else if (cycle == 75) {
      this->size = 8.0f;
    }

    const int process = this->slots[index].process;
    if (process <= 0) {
      continue;
    }

    --this->slots[index].riseAngle;
    this->slots[index].distance += 0.07f;
    if (this->slots[index].riseAngle < 10) {
      this->slots[index].riseAngle = 10;
      this->slots[index].alphaB = 0;
    }

    if (this->slots[index].distance >= 4.0f) {
      this->slots[index].alphaB -= 3;
      if (this->slots[index].alphaB <= 0) {
        this->slots[index].alphaB = 0;
        if (process < this->duration - 30) {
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

    for (int point = 0; point < 21; ++point) {
      int angle;
      if (index < 2) {
        angle = (this->slots[index].process + phase) % steps;
      } else {
        angle = ((this->slots[index].process + index * 45) * 2) % steps;
      }
      this->slots[index].height[point] = this->slots[index].maxHeight;
      this->slots[index].height[point] += this->slots[index].maxHeight * g_sinTable[9 * point] * 0.3f * g_sinTable[angle];
    }
  }
}

// OFFSET: 0x00BE9AA0
// FUNCTION: fn_19957
bool CEffectPrim::PrimDriftingRings() {
  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    if (++slot.process <= 0) {
      continue;
    }
    const int process = slot.process;

    const std::int16_t angle = slot.rotStart;
    std::int16_t heading = static_cast<std::int16_t>(angle + 345);
    if (heading >= 360) {
      heading -= 360;
    }
    slot.vecTNow.x += g_cosTable[heading];
    slot.vecTNow.z += g_sinTable[heading];
    if (angle >= 360) {
      slot.rotStart = static_cast<std::int16_t>(angle - 360);
    }

    if (process < 10) {
      slot.alphaB += 25;
      int limit = 250;
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        limit = 125;
      }
      if (slot.alphaB > limit) {
        slot.alphaB = static_cast<std::int16_t>(limit);
      }
    } else {
      slot.alphaB -= 10;
      if (slot.alphaB < 0) {
        slot.riseAngle -= 20;
        slot.alphaB = 0;
        slot.process = 0;
        slot.distance -= 0.4f;
        if (slot.riseAngle <= 40) {
          slot.riseAngle = 40;
          slot.life = 0;
        }
      }
    }

    for (int point = 0; point < 21; ++point) {
      float scale = 1.0f;
      for (int step = 0; step < 6; ++step) {
        if (point == step || point == 20 - step) {
          scale = 0.4f + 0.1f * step;
        }
      }

      slot.height[point] = scale * slot.maxHeight;
      if (slot.process <= 15) {
        slot.height[point] *= g_sinTable[6 * slot.process];
      }
      if (slot.height[point] < 0.0f) {
        slot.height[point] = 0.0f;
      }
    }
  }

  return true;
}

// OFFSET: 0x00BEAE20
// FUNCTION: fn_19965
bool CEffectPrim::PrimSpiralFade() {
  FaceCamera<47>(this->slots);
  FollowMaster(*this);

  for (int index = 0; index < 4; ++index) {
    EffectPrimitiveSlot& slot = this->slots[index];

    if (slot.life != 1) {
      continue;
    }

    ++slot.process;
    if (slot.process <= 0) {
      continue;
    }

    const char mode = slot.flag1[0];
    if (slot.process <= 10) {
      slot.height[13] += 20.0f;
    } else if (mode >= SPIRAL_FADE_REVERSED_EARLY_FADE) {
      if (slot.process > 90) {
        slot.height[13] -= 5.0f;
        if (slot.height[13] < 0.0f) {
          slot.height[13] = 0.0f;
        }
      }
    } else if (slot.process > 270) {
      slot.height[13] -= 5.0f;
      if (slot.height[13] < 0.0f) {
        slot.height[13] = 0.0f;
      }
    }

    slot.vecTNow.x += 0.05f;
    const int radius = static_cast<int>(slot.vecTNow.x);
    int phase = slot.process;
    phase %= 60;
    if (mode == SPIRAL_FADE_REVERSED_EARLY_FADE) {
      phase = 60 - phase;
    }
    slot.vecBPre.x = static_cast<float>(radius) * g_sinTable[6 * phase];
    slot.vecBPre.y = -25.0f;
    slot.vecBPre.z = static_cast<float>(radius) * g_cosTable[6 * phase];
  }

  return true;
}

// OFFSET: 0x00BE7C40
// FUNCTION: fn_19941
bool CEffectPrim::Prim3DSlotParticle() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life == 1) {
      const float step = this->slots[index].height[0];
      this->slots[index].vecBNow.x += step * g_cosTable[this->slots[index].rotStart];
      this->slots[index].vecBNow.z += step * g_sinTable[this->slots[index].rotStart];
    }
  }

  const vector3d& delta = this->deltaPos2;
  this->orgPos = this->master->placement.position + delta;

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
    this->speed3d.MatrixMult(vector3d(0.0f, 0.0f, this->speed), this->transform);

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

  const vector3d& offset = this->deltaPos;
  this->placement.position = this->orgPos + offset;

  if ((this->pattern & 0x100u) != 0 && 3.0f >= this->CalcDist(this->master->deltaPos.x, this->master->deltaPos.z)) {
    return false;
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

// OFFSET: 0x00BE9EA0
// FUNCTION: fn_19959
void CEffectPrim::PrimSpiralCollapse() {
  const CRagEffect* master = this->master;
  this->placement.position = master->placement.position;

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].process <= 0) {
      continue;
    }

    if (this->slots[index].process < 20) {
      this->slots[index].alphaB += 5;

      if (this->slots[index].alphaB > 255) {
        this->slots[index].alphaB = 255;
      }
    }

    vector3d& pos = this->slots[index].vecBNow;
    const float length = SquareRoot(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z);

    if (this->slots[index].flag1[0] == 0 && length < 12.0f) {
      this->slots[index].flag1[0] = 1;
      this->slots[index].flag1[1] = 0;
    }

    if (this->slots[index].flag1[0] == 1) {
      this->slots[index].riseAngle += 9;

      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      ++this->slots[index].flag1[1];

      if (this->slots[index].flag1[1] >= 10) {
        this->slots[index].flag1[0] = 2;
      }

      this->slots[index].alphaB -= 2;
      this->slots[index].distance *= 0.99f;

      if (this->slots[index].alphaB < 0) {
        this->slots[index].alphaB = 0;
      }
    }

    if (this->slots[index].flag1[0] == 2) {
      this->slots[index].riseAngle -= 3;

      if (this->slots[index].riseAngle < 0) {
        this->slots[index].riseAngle += 360;
      }

      if (this->slots[index].riseAngle >= 360) {
        this->slots[index].riseAngle -= 360;
      }

      this->slots[index].rotStart += 1;

      if (this->slots[index].rotStart < 0) {
        this->slots[index].rotStart += 360;
      }

      if (this->slots[index].rotStart >= 360) {
        this->slots[index].rotStart -= 360;
      }

      if (this->slots[index].process > 300) {
        this->slots[index].alphaB -= 1;
        this->slots[index].distance *= 0.99f;

        if (this->slots[index].alphaB < 0) {
          this->slots[index].alphaB = 0;
        }
      }
    }

    vector3d delta;
    const float riseCos = g_cosTable[this->slots[index].riseAngle];
    const float riseSin = g_sinTable[this->slots[index].riseAngle];
    const float horizontal = riseCos * this->slots[index].height[1];
    delta.z = riseSin * this->slots[index].height[1];
    const float spinCos = g_cosTable[this->slots[index].rotStart];
    const float spinSin = g_sinTable[this->slots[index].rotStart];
    delta.x = spinCos * horizontal;
    delta.y = spinSin * horizontal + 0.0f;
    pos -= delta;
  }
}

// OFFSET: 0x00BEB040
// FUNCTION: fn_19967
bool CEffectPrim::PrimWanderingSlots() {
  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    ++this->slots[index].process;

    if (this->slots[index].riseAngle >= 360) {
      this->slots[index].riseAngle -= 360;
    }

    if (this->slots[index].rotStart >= 360) {
      this->slots[index].rotStart -= 360;
    }

    if (this->slots[index].process < 30) {
      if (this->slots[index].flag1[0] == 2) {
        this->alpha += 3.0f;

        if (this->alpha > 100.0f) {
          this->alpha = 100.0f;
        }
      } else {
        this->alpha += 1.0f;

        if (this->alpha > 10.0f) {
          this->alpha = 10.0f;
        }
      }
    } else if (this->slots[index].process > this->duration - 30) {
      this->alpha -= 3.0f;

      if (this->alpha < 0.0f) {
        this->alpha = 0.0f;
      }
    }

    for (int axis = 0; axis < 6; ++axis) {
      float& angle = this->slots[index].height[axis];
      float& target = this->slots[index].height[axis + 6];

      if (target > angle) {
        angle += 2.0f;

        if (angle >= target) {
          target = static_cast<float>(rand() % 360);
        }

        if (angle >= 360.0f) {
          angle -= 360.0f;
        }
      } else {
        angle -= 2.0f;

        if (angle <= target) {
          target = static_cast<float>(rand() % 360);
        }

        if (angle < 0.0f) {
          angle += 360.0f;
        }
      }
    }

    const float distance = this->slots[index].distance;
    this->slots[index].vecBPre.x += distance * g_cosTable[static_cast<int>(this->slots[index].height[0])];
    this->slots[index].vecBPre.y += distance * g_sinTable[static_cast<int>(this->slots[index].height[1])];
    this->slots[index].vecBNow.x -= distance * g_cosTable[static_cast<int>(this->slots[index].height[2])];
    this->slots[index].vecBNow.y += distance * g_sinTable[static_cast<int>(this->slots[index].height[3])];
    this->slots[index].vecTPre.x -= distance * g_cosTable[static_cast<int>(this->slots[index].height[4])];
    this->slots[index].vecTPre.y -= distance * g_sinTable[static_cast<int>(this->slots[index].height[5])];
    g_modeMgr.GetGameMode();
  }

  this->ProcessAlpha();
  this->ShiftSegment();
  return this->AnimMotion();
}

// OFFSET: 0x00BE83F0
// FUNCTION: fn_19942
bool CEffectPrim::PrimRisingFan() {
  FaceCamera<48>(this->slots);

  if (this->slots[0].flag1[4] == HALO_LAYER_FOLLOW_MASTER) {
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
      RaiseFanHeights(this->slots[index], 10.0f);
    } else {
      for (int step = 1; step < 10; ++step) {
        this->slots[index].height[step] -= 4.0f;

        if (this->slots[index].height[step] < 0.0f) {
          this->slots[index].height[step] = 0.0f;
        }
      }

      if ((this->slots[index].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW ||
           this->slots[index].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) && this->slots[index].process > 90) {
        this->slots[index].height[10] -= 5.0f;

        if (this->slots[index].height[10] > 0.0f) {
          this->slots[index].distance *= 1.01f;
        }

        if (this->slots[index].height[10] < 0.0f) {
          this->slots[index].height[10] = 0.0f;
        }
      }
    }

    if (this->slots[index].process < 50) {
      this->slots[index].distance -= 0.2f;
    }
  }

  return true;
}

// OFFSET: 0x00BE8CE0
// FUNCTION: fn_19947
bool CEffectPrim::PrimDriftingSparks() {
  FaceCamera<49>(this->slots);
  FollowMaster(*this);

  EffectPrimitiveSlot& slot = this->slots[0];

  if (slot.life != 1) {
    return true;
  }

  ++slot.process;

  if (slot.process <= 200) {
    ++slot.alphaB;
  }

  for (int axis = 0; axis < 3 * 2; axis += 2) {
    if (slot.height[axis + 1] > slot.height[axis]) {
      slot.height[axis] += 1.0f;
      if (slot.height[axis] > 359.0f) {
        slot.height[axis] = 359.0f;
      }
      if (slot.height[axis] > slot.height[axis + 1]) {
        slot.height[axis + 1] = static_cast<float>(SafeRandom(static_cast<int>(slot.height[axis])));
      }
    } else {
      slot.height[axis] -= 1.0f;
      if (slot.height[axis] < 0.0f) {
        slot.height[axis] = 0.0f;
      }
      if (slot.height[axis] <= slot.height[axis + 1]) {
        slot.height[axis + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(slot.height[axis])));
      }
    }
  }

  if ((slot.process & 1) == 0) {
    slot.height[6] += 1.0f;

    if (slot.height[6] >= 360.0f) {
      slot.height[6] -= 360.0f;
    }
  }

  if (slot.flag1[0] == 0) {
    slot.vecBNow.x = g_sinTable[static_cast<int>(slot.height[0])];
    slot.vecBNow.z = g_sinTable[static_cast<int>(slot.height[2])];
    slot.vecBNow.y = g_sinTable[static_cast<int>(slot.height[4])];
  } else {
    slot.vecBNow.x = g_sinTable[static_cast<int>(slot.height[0])] * 0.5f;
    slot.vecBNow.z = g_sinTable[static_cast<int>(slot.height[2])] * 0.5f;
    slot.vecBNow.y = g_sinTable[static_cast<int>(slot.height[4])] * 0.5f;
  }

  slot.vecBNow.x = g_sinTable[static_cast<int>(slot.height[6])] * 7.0f + slot.vecBNow.x;
  slot.vecBNow.z = g_cosTable[static_cast<int>(slot.height[6])] * 7.0f + slot.vecBNow.z;
  slot.vecBNow.y = slot.height[7] + slot.vecBNow.y;
  slot.height[8] += static_cast<float>(ClampedRandom(5) + 5);

  if (slot.height[8] >= 360.0f) {
    slot.height[8] -= 360.0f;
  }

  for (int index = 0; index < 4; ++index) {
    if (index != 0) {
      ++this->slots[index].process;
    }

    if (this->slots[index].process <= 0) {
      continue;
    }

    ++this->slots[index].fullDisplayAngle;

    if (this->slots[index].fullDisplayAngle >= 360) {
      this->slots[index].fullDisplayAngle -= 360;
    }

    const std::int16_t angle = this->slots[index].fullDisplayAngle;

    this->slots[index].maxHeight *= 1.02f;

    if (this->slots[index].maxHeight > 6.0f) {
      this->slots[index].riseAngle -= 3;

      if (this->slots[index].riseAngle <= 0) {
        this->slots[index].maxHeight = 3.0f;
        this->slots[index].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
        this->slots[index].riseAngle = 200;
      }
    }

    this->slots[index].height[12] = this->slots[index].maxHeight * g_sinTable[angle] * 0.1f + this->slots[index].maxHeight * 0.9f;

    if (this->slots[index].height[12] < 0.0f) {
      this->slots[index].height[12] = 0.0f;
    }
  }

  return true;
}

// OFFSET: 0x00BEA4F0
// FUNCTION: fn_19963
bool CEffectPrim::PrimWanderingFlames() {
  EffectPrimitiveSlot* slots = this->slots;
  FaceCamera<50>(slots);

  EffectPrimitiveSlot* slot = slots;
  for (int index = 0; index < 4; ++index, ++slot) {
    if (slot->life != 1) {
      continue;
    }

    ++slot->process;

    for (int pair = 0; pair < 2; ++pair) {
      float* values = &slot->height[pair * 5 + 1];

      StepTowardAngle(values[1], values[0], 2.0f, [values] {
        values[0] = values[-1] - 45.0f + static_cast<float>(rand() % 91);
      });

      StepTowardAngle(values[3], values[2], 1.0f, [values] {
        values[2] = static_cast<float>(rand() % 11 + 175);
      });
    }

    for (int angle = 0; angle < 10; ++angle) {
      WrapAngle(slot->height[angle]);
    }

    for (int fade = 12; fade < 14; ++fade) {
      if (slot->process < 10) {
        slots[index].height[fade] += 25.0f;

        if (slots[index].height[fade] >= 255.0f) {
          slots[index].height[fade] = 255.0f;
        }
      } else if (slot->process > 20) {
        slots[index].height[fade] -= 3.0f;

        if (slots[index].height[fade] < 0.0f) {
          slot->life = 0;
          slots[index].height[fade] = 0.0f;
        }
      }
    }

    MoveWanderingSlot(*slot);
  }

  return true;
}

// OFFSET: 0x00BEA990
// FUNCTION: fn_19964
bool CEffectPrim::PrimWanderingFlames2() {
  EffectPrimitiveSlot* slots = this->slots;
  FaceCamera<51>(slots);

  EffectPrimitiveSlot* slot = slots;
  for (int index = 0; index < 4; ++index, ++slot) {
    if (slot->life != 1) {
      continue;
    }

    ++slot->process;

    for (int pair = 0; pair < 2; ++pair) {
      float* values = &slot->height[pair * 5 + 1];

      StepTowardAngle(values[1], values[0], 2.0f, [values] {
        values[0] = static_cast<float>(rand() % 360) + values[-1];
      });

      StepTowardAngle(values[3], values[2], 1.0f, [values] {
        values[2] = static_cast<float>(rand() % 11 + 175);
      });
    }

    for (int angle = 0; angle < 10; ++angle) {
      WrapAngle(slot->height[angle]);
    }

    for (int fade = 12; fade < 14; ++fade) {
      if (slot->process < 50) {
        slots[index].height[fade] += 25.0f;

        if (slots[index].height[fade] >= 255.0f) {
          slots[index].height[fade] = 255.0f;
        }
      } else if (slot->process > 60) {
        slots[index].height[fade] -= 3.0f;

        if (slots[index].height[fade] < 0.0f) {
          slot->life = 0;
          slots[index].height[fade] = 0.0f;
        }
      }
    }

    MoveWanderingSlot(*slot);
  }

  return true;
}

// OFFSET: 0x00BEB4D0
// FUNCTION: fn_19970
void CEffectPrim::PrimFallingPetals2() {
  FaceCamera<52>(this->slots);

  for (int index = 0; index < 4; ++index) {
    if (this->slots[index].life != 1) {
      continue;
    }

    const std::int16_t angle = this->slots[index].fullDisplayAngle;
    const float scale = static_cast<float>(this->slots[index].riseAngle) / 10.0f;
    DriftSlotAngles(this->slots[index], 8);

    if (this->slots[index].vecBPre.y < 0.0f) {
      this->slots[index].vecBPre.x = g_sinTable[static_cast<int>(this->slots[index].height[0])] * 0.01f + this->slots[index].vecBPre.x;
      this->slots[index].vecBPre.z = g_sinTable[static_cast<int>(this->slots[index].height[2])] * 0.01f + this->slots[index].vecBPre.z;

      if (this->slots[index].vecBPre.y < scale * -8.0f) {
        if (this->slots[index].flag1[12] == 0) {
          this->slots[index].vecBPre.x = static_cast<float>(ClampedRandom(45) - 22);
        } else {
          this->slots[index].vecBPre.x = static_cast<float>(ClampedRandom(25) - 12);
        }

        this->slots[index].vecBPre.y = static_cast<float>(ClampedRandom(30));
        this->slots[index].vecBPre.z = static_cast<float>(ClampedRandom(11) - 5);
        this->slots[index].vecBPre.x *= scale;
        this->slots[index].vecBPre.z *= scale;
        this->slots[index].vecBPre.y *= scale;

        const float x = this->slots[index].vecBPre.x;
        const float cosine = g_cosTable[angle];
        const float sine = g_sinTable[angle];
        const float rotatedZFromX = x * sine;
        this->slots[index].vecBPre.x = cosine * x - this->slots[index].vecBPre.z * sine;
        this->slots[index].vecBPre.z = rotatedZFromX + cosine * this->slots[index].vecBPre.z;
      }
    }

    this->slots[index].vecBPre.y -= this->slots[index].maxHeight;

    if (this->slots[index].vecBNow.y < 0.0f) {
      this->slots[index].vecBNow.x -= g_sinTable[static_cast<int>(this->slots[index].height[4])] * 0.01f;
      this->slots[index].vecBNow.z -= g_sinTable[static_cast<int>(this->slots[index].height[6])] * 0.01f;

      if (this->slots[index].vecBNow.y < scale * -8.0f) {
        this->slots[index].vecBNow.x = static_cast<float>(ClampedRandom(45) - 22);

        this->slots[index].vecBNow.y = static_cast<float>(ClampedRandom(30));
        this->slots[index].vecBNow.z = static_cast<float>(ClampedRandom(11) - 5);
        this->slots[index].vecBNow.x *= scale;
        this->slots[index].vecBNow.z *= scale;
        this->slots[index].vecBNow.y *= scale;

        const float x = this->slots[index].vecBNow.x;
        const float cosine = g_cosTable[angle];
        const float sine = g_sinTable[angle];
        const float rotatedZFromX = x * sine;
        this->slots[index].vecBNow.x = cosine * x - this->slots[index].vecBNow.z * sine;
        this->slots[index].vecBNow.z = rotatedZFromX + cosine * this->slots[index].vecBNow.z;
      }
    }

    this->slots[index].vecBNow.y -= this->slots[index].maxHeight;

    if (this->slots[index].vecTPre.y < 0.0f) {
      this->slots[index].vecTPre.x = g_sinTable[static_cast<int>(this->slots[index].height[8])] * 0.01f + this->slots[index].vecTPre.x;
      this->slots[index].vecTPre.z -= g_sinTable[static_cast<int>(this->slots[index].height[10])] * 0.01f;

      if (this->slots[index].vecTPre.y < scale * -8.0f) {
        this->slots[index].vecTPre.x = static_cast<float>(ClampedRandom(45) - 22);

        this->slots[index].vecTPre.y = static_cast<float>(ClampedRandom(30));
        this->slots[index].vecTPre.z = static_cast<float>(ClampedRandom(11) - 5);
        this->slots[index].vecTPre.x *= scale;
        this->slots[index].vecTPre.z *= scale;
        this->slots[index].vecTPre.y *= scale;

        const float x = this->slots[index].vecTPre.x;
        const float cosine = g_cosTable[angle];
        const float sine = g_sinTable[angle];
        const float rotatedXFromZ = this->slots[index].vecTPre.z * sine;
        this->slots[index].vecTPre.x = x * cosine - rotatedXFromZ;
        this->slots[index].vecTPre.z = sine * x + cosine * this->slots[index].vecTPre.z;
      }
    }

    this->slots[index].vecTPre.y -= this->slots[index].maxHeight;

    if (this->slots[index].vecTNow.y < 0.0f) {
      this->slots[index].vecTNow.x -= g_sinTable[static_cast<int>(this->slots[index].height[12])] * 0.01f;
      this->slots[index].vecTNow.z = g_sinTable[static_cast<int>(this->slots[index].height[14])] * 0.01f + this->slots[index].vecTNow.z;

      if (this->slots[index].vecTNow.y < scale * -8.0f) {
        this->slots[index].vecTNow.x = static_cast<float>(ClampedRandom(45) - 22);

        this->slots[index].vecTNow.y = static_cast<float>(ClampedRandom(30));
        this->slots[index].vecTNow.z = static_cast<float>(ClampedRandom(11) - 5);
        this->slots[index].vecTNow.x *= scale;
        this->slots[index].vecTNow.z *= scale;
        this->slots[index].vecTNow.y *= scale;

        const float x = this->slots[index].vecTNow.x;
        const float z = this->slots[index].vecTNow.z;
        const float cosine = g_cosTable[angle];
        const float sine = g_sinTable[angle];
        const float rotatedZFromZ = cosine * z;
        this->slots[index].vecTNow.x = cosine * x - sine * z;
        this->slots[index].vecTNow.z = x * sine + rotatedZFromZ;
      }
    }

    this->slots[index].vecTNow.y -= this->slots[index].maxHeight;
  }
}

// OFFSET: 0x00BB8610
// FUNCTION: fn_19784
void CEffectPrim::AdvanceEffectPrimitive() {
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

// OFFSET: 0x00BC09F0
// FUNCTION: fn_19824
void CEffectPrim::PrimPoison() {
  FaceCamera<53>(this->slots);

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
