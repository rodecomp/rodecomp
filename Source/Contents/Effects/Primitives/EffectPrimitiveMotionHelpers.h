#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_PRIMITIVES_EFFECTPRIMITIVEMOTIONHELPERS_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_PRIMITIVES_EFFECTPRIMITIVEMOTIONHELPERS_H

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"

#include <cstdlib>

namespace {
  // INLINED
  inline float Longitude(const CView* view) {
    return view->camera.yaw;
  }

  // INLINED
  inline float Latitude(const CView* view) {
    return view->camera.pitch;
  }

  // INLINED
  __forceinline int ClampedRandom(int range) {
    const int value = rand() % range;
    return value >= 0 ? value : 0;
  }

  // INLINED
  void Forward(vector3d& out, float distance, const float* matrix) {
    const vector3d point{0.0f, 0.0f, distance};
    out.x = ((matrix[3] * point.y + matrix[0] * point.x) + point.z * matrix[6]) + matrix[9];
    out.y = ((matrix[4] * point.y + matrix[1] * point.x) + point.z * matrix[7]) + matrix[10];
    out.z = ((matrix[5] * point.y + matrix[2] * point.x) + point.z * matrix[8]) + matrix[11];
  }

  // INLINED
  __forceinline void FaceCamera(EffectPrimitiveSlot* slots) {
    const CView* view = g_modeMgr.GetGameMode()->camera;
    slots[0].alphaT = static_cast<std::int16_t>(Longitude(view));
    slots[0].alphaT = 360 - slots[0].alphaT;

    slots[1].alphaT = static_cast<std::int16_t>(Latitude(view));
    slots[1].alphaT = 360 - slots[1].alphaT + 90;

    if (slots[1].alphaT >= 360) {
      slots[1].alphaT -= 360;
    }
  }

  // INLINED
  __forceinline void FollowMaster(CEffectPrim& particle) {
    const CRagEffect* master = particle.master;
    particle.placement.position = master->placement.position;
  }

  // INLINED
  __forceinline int SafeRandom(int range) {
    if (range == 0) {
      return 0;
    }

    int value = rand() % range;
    if (value < 0) {
      value = 0;
    }

    return value;
  }

  // INLINED
  __forceinline void DriftSlotAngles(EffectPrimitiveSlot& slot, int count, float rise = 1.0f, float fall = 1.0f) {
    for (int axis = 0; axis < count * 2; axis += 2) {
      if (slot.height[axis + 1] > slot.height[axis]) {
        slot.height[axis] += rise;

        if (slot.height[axis] > 359.0f) {
          slot.height[axis] = 359.0f;
        }

        if (slot.height[axis] > slot.height[axis + 1]) {
          slot.height[axis + 1] = static_cast<float>(SafeRandom(static_cast<int>(slot.height[axis])));
        }
      } else {
        slot.height[axis] -= fall;

        if (slot.height[axis] < 0.0f) {
          slot.height[axis] = 0.0f;
        }

        if (slot.height[axis] <= slot.height[axis + 1]) {
          slot.height[axis + 1] = static_cast<float>(359 - SafeRandom(static_cast<int>(slot.height[axis])));
        }
      }
    }
  }

  // INLINED
  __forceinline void RaiseFanHeights(EffectPrimitiveSlot& slot, float step) {
    slot.height[1] += step;

    if (slot.height[1] >= 70.0f) {
      slot.height[1] = 70.0f;
    }

    slot.height[2] += step;

    if (slot.height[2] >= 90.0f) {
      slot.height[2] = 90.0f;
    }

    slot.height[3] += step;

    if (slot.height[3] >= 110.0f) {
      slot.height[3] = 110.0f;
    }

    slot.height[4] += step;

    if (slot.height[4] >= 130.0f) {
      slot.height[4] = 130.0f;
    }

    slot.height[5] += step;

    if (slot.height[5] >= 150.0f) {
      slot.height[5] = 150.0f;
    }

    slot.height[6] += step;

    if (slot.height[6] >= 170.0f) {
      slot.height[6] = 170.0f;
    }

    slot.height[7] += step;

    if (slot.height[7] >= 190.0f) {
      slot.height[7] = 190.0f;
    }

    slot.height[8] += step;

    if (slot.height[8] >= 210.0f) {
      slot.height[8] = 210.0f;
    }

    slot.height[9] += step;

    if (slot.height[9] >= 230.0f) {
      slot.height[9] = 230.0f;
    }

    slot.height[10] += step;

    if (slot.height[10] >= 250.0f) {
      slot.height[10] = 250.0f;
    }
  }
}

#endif
