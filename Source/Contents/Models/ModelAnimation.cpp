#include "Contents/Models/ModelAnimation.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Render/Projection/RenderProjection.h"

#include <cmath>
#include <cstring>

// OFFSET: 0x00540370
// FUNCTION: fn_01721
void LegacyPositionTrack::Sample(int frame, matrix& output) const {
  const std::vector<ModelPositionKey>& keys = *this;
  const unsigned count = keys.size();

  if (count == 0) {
    output.Identity();
    return;
  }

  if (count == 1) {
    output.MakeTranslate(keys[0].x, keys[0].y, keys[0].z);
    return;
  }

  bool found = false;
  unsigned next = 1;

  for (; next < count; ++next) {
    if (keys[next].frame > frame) {
      found = true;
      break;
    }
  }

  if (!found) {
    return;
  }

  const auto& a = keys[next - 1];
  const auto& b = keys[next];
  const float amount = static_cast<float>(frame - a.frame) / static_cast<float>(b.frame - a.frame);
  const float previous = static_cast<float>(1.0 - static_cast<double>(amount));
  const vector3d position{previous * a.x + amount * b.x, previous * a.y + amount * b.y, previous * a.z + amount * b.z};
  output.MakeTranslate(position.x, position.y, position.z);
}

// OFFSET: 0x00540670
// FUNCTION: fn_01723
void LegacyRotationTrack::Sample(int frame, matrix& output) const {
  const std::vector<ModelRotationKey>& keys = *this;
  const unsigned count = keys.size();

  if (count == 0) {
    std::memcpy(output.values, g_identityMatrix, sizeof(g_identityMatrix));
    return;
  }

  if (count == 1) {
    output.MakeRotation(keys[0]);
    return;
  }

  bool found = false;
  unsigned next = 1;

  for (; next < count; ++next) {
    if (keys[next].frame > frame) {
      found = true;
      break;
    }
  }

  if (!found) {
    return;
  }

  const auto& a = keys[next - 1];
  const auto& b = keys[next];

  if (a.w == 1.0f && b.w == 1.0f) {
    std::memcpy(output.values, g_identityMatrix, sizeof(g_identityMatrix));
    return;
  }

  ModelRotationKey result;

  if (next == 0) {
    result.Interpolate(0.0f, keys[0], keys[1], 0);
    output.MakeRotation(result);
  } else {
    const float amount = static_cast<float>((frame - a.frame)) / static_cast<float>((b.frame - a.frame));
    result.Interpolate(amount, a, b, 0);
    output.MakeRotation(result);
  }
}

// OFFSET: 0x00540BF0
// FUNCTION: fn_01725
void LegacyScaleTrack::Sample(int, matrix& output) const {
  const std::vector<ModelScaleKey>& keys = *this;
  const unsigned count = keys.size();

  if (count == 0) {
    std::memcpy(output.values, g_identityMatrix, sizeof(g_identityMatrix));
  } else if (count == 1) {
    output.SetScale(keys[0].scaleX, keys[0].scaleY, keys[0].scaleZ);
  }
}

// OFFSET: 0x00540C60
// FUNCTION: fn_01726
void ModelScaleTrack::Sample(float frame, matrix& output) const {
  const std::vector<ModelRotationKey>& keys = *this;
  const unsigned count = keys.size();

  if (count == 0) {
    std::memcpy(output.values, g_identityMatrix, sizeof(g_identityMatrix));
    return;
  }

  if (count - 1 == 0) {
    output.SetScale(keys[0].x, keys[0].y, keys[0].z);
    return;
  }

  const auto& last = keys[count - 1];

  if (frame >= static_cast<float>(last.frame)) {
    output.SetScale(last.x, last.y, last.z);
    return;
  }

  matrix scale;
  std::memcpy(scale.values, g_identityMatrix, sizeof(g_identityMatrix));
  ModelRotationKey first;
  first.frame = 0;
  first.z = 1.0f;
  first.x = 1.0f;
  first.y = 1.0f;
  first.w = 1.0f;
  ModelRotationKey second = first;

  for (unsigned next = 0; next < count; ++next) {
    if (static_cast<float>(keys[next].frame) > frame) {
      if (next == 0) {
        second = keys[0];
      } else {
        first = keys[next - 1];
        second = keys[next];
      }

      break;
    }
  }

  float amount = 0.0f;

  if (second.frame != first.frame) {
    amount = (frame - static_cast<float>(first.frame)) / static_cast<float>((second.frame - first.frame));
  }

  const vector3d factors{
    first.x * (1.0f - amount) + second.x * amount, first.y * (1.0f - amount) + second.y * amount,
    first.z * (1.0f - amount) + second.z * amount
  };
  scale.SetScale(factors.x, factors.y, factors.z);
  output = scale;
}

// OFFSET: 0x005404A0
// FUNCTION: fn_01722
void ModelPositionTrack::Sample(float frame, const matrix& base, matrix& output) const {
  const std::vector<ModelRotationKey>& keys = *this;
  const unsigned count = keys.size();

  if (count == 0) {
    output.values[9] = base.values[9];
    output.values[10] = base.values[10];
    output.values[11] = base.values[11];
    return;
  }

  if (count == 1) {
    output.values[9] = keys[0].x;
    output.values[10] = keys[0].y;
    output.values[11] = keys[0].z;
    return;
  }

  if (frame >= static_cast<float>(keys[count - 1].frame)) {
    output.values[9] = keys[count - 1].x;
    output.values[10] = keys[keys.size() - 1].y;
    output.values[11] = keys[keys.size() - 1].z;
    return;
  }

  ModelRotationKey first;
  ModelRotationKey second;

  for (unsigned next = 0; next < count; ++next) {
    if (static_cast<float>(keys[next].frame) > frame) {
      if (next == 0) {
        ModelRotationKey start;
        start.frame = 0;
        start.x = base.values[9];
        start.y = base.values[10];
        start.z = base.values[11];
        first = start;
        second = keys[0];
      } else {
        first = keys[next - 1];
        second = keys[next];
      }

      break;
    }
  }

  const float amount = (frame - static_cast<float>(first.frame)) / static_cast<float>((second.frame - first.frame));
  const float previous = 1.0f - amount;

  const vector3d position{
    second.x * amount + first.x * previous, second.y * amount + first.y * previous,
    second.z * amount + first.z * previous
  };

  output.values[9] = position.x;
  output.values[10] = position.y;
  output.values[11] = position.z;
}

// INLINED
static __forceinline void SampleRotation(const std::vector<ModelRotationKey>& keys, unsigned count, float frame, const matrix& base, matrix& rotation) {
  ModelRotationKey a{0, 0, 0, 0, 1};
  ModelRotationKey b{0, 0, 0, 0, 1};

  for (unsigned next = 0; next < count; ++next) {
    if (static_cast<float>(keys[next].frame) > frame) {
      if (next == 0) {
        a = base.GetRotation();
        a.frame = 0;
        b = keys[0];
      } else {
        a = keys[next - 1];
        b = keys[next];
      }

      break;
    }
  }

  float amount = 0.0f;

  if (b.frame != a.frame) {
    amount = (frame - static_cast<float>(a.frame)) / static_cast<float>((b.frame - a.frame));
  }

  {
    ModelRotationKey result{0, 0, 0, 0, 1};
    float dot = a.x * b.x;
    dot += a.y * b.y;
    dot += a.z * b.z;
    dot += a.w * b.w;

    if (dot < 0.0f) {
      a.x = -a.x;
      a.y = -a.y;
      a.z = -a.z;
      a.w = -a.w;
      dot = -dot;
    }

    float firstWeight;

    if (dot > -0.95f) {
      firstWeight = g_projectionDepthNumerator - amount;

      if (!(dot > 0.95f)) {
        const float angle = static_cast<float>(std::acos(static_cast<double>(dot)));
        const float denominator = ClientSin(angle);
        firstWeight = ClientSin(firstWeight * angle) / denominator;
        amount = ClientSin(angle * amount) / denominator;
      }
    } else {
      b.x = -a.y;
      b.y = a.x;
      b.z = -a.w;
      b.w = a.z;
      firstWeight = ClientSin((g_depthAverageHalf - amount) * 3.141592f);
      amount = ClientSin(amount * 3.141592f);
    }

    result.x = b.x * amount + a.x * firstWeight;
    result.z = b.z * amount + a.z * firstWeight;
    result.y = b.y * amount + a.y * firstWeight;
    result.w = b.w * amount + a.w * firstWeight;
    rotation.MakeRotation(result);
  }
}

// OFFSET: 0x005407A0
// FUNCTION: fn_01724
void ModelRotationTrack::Sample(float frame, const matrix& base, matrix& output) const {
  const std::vector<ModelRotationKey>& keys = *this;
  matrix rotation;
  std::memcpy(rotation.values, g_identityMatrix, sizeof(g_identityMatrix));
  const unsigned count = keys.size();

  if (count == 0) {
    rotation = base;
  } else if (count == 1) {
    rotation.MakeRotation(keys[0]);
  } else if (frame >= static_cast<float>(keys[count - 1].frame)) {
    rotation.MakeRotation(keys[count - 1]);
  } else {
    SampleRotation(keys, count, frame, base, rotation);
  }

  matrix previous = output;
  output.Compose(previous, rotation);
}
