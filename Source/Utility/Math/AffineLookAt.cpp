#include "Utility/Math/AffineMatrix.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/Vector3d.h"

#include <bit>
#include <cmath>
#include <cstring>
#include <immintrin.h>

namespace {
  // INLINED
  __forceinline float LengthRoot(volatile float value) {
    value = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));
    return value;
  }
}

// OFFSET: 0x00555110
// FUNCTION: fn_02033
void matrix::LookAt(const float* origin, const float* target, const float* up) {
  this->Identity();
  vector3d forward{target[0] - origin[0], target[1] - origin[1], target[2] - origin[2]};
  const float forwardLength = LengthRoot((forward.y * forward.y + forward.x * forward.x) + forward.z * forward.z);
  const float numerator = g_projectionDepthNumerator;
  forward *= numerator / forwardLength;

  vector3d right{
    forward.z * up[1] - forward.y * up[2],
    forward.x * up[2] - forward.z * up[0],
    forward.y * up[0] - forward.x * up[1]
  };
  const float sideLength = LengthRoot((right.y * right.y + right.x * right.x) + right.z * right.z);
  right *= numerator / sideLength;

  vector3d cameraUp{
    right.z * forward.y - right.y * forward.z,
    right.x * forward.z - right.z * forward.x,
    right.y * forward.x - right.x * forward.y
  };
  const float upLength = LengthRoot((cameraUp.y * cameraUp.y + cameraUp.x * cameraUp.x) + cameraUp.z * cameraUp.z);
  cameraUp *= numerator / upLength;

  this->values[2] = forward.x;
  this->values[0] = right.x;
  this->values[7] = cameraUp.z;
  this->values[5] = forward.y;
  this->values[1] = cameraUp.x;
  this->values[3] = right.y;
  this->values[6] = right.z;
  this->values[4] = cameraUp.y;
  this->values[8] = forward.z;

  this->values[9] = -((right.x * origin[0] + right.y * origin[1]) + right.z * origin[2]);
  this->values[10] = -((cameraUp.x * origin[0] + cameraUp.y * origin[1]) + cameraUp.z * origin[2]);
  this->values[11] = -((forward.x * origin[0] + forward.y * origin[1]) + forward.z * origin[2]);
}
