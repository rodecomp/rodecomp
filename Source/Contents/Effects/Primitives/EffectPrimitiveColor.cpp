#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Core/RagEffect.h"

// INLINED
static __forceinline void LimitAlpha(CEffectPrim& primitive) {
  if ((primitive.pattern & 0x80u) != 0) {
    if (primitive.alphaSpeed < 0.0f) {
      if (primitive.alpha <= primitive.minAlpha) {
        primitive.alphaSpeed *= -1.0f;
      }
    } else if (primitive.alpha >= primitive.maxAlpha) {
      primitive.alphaSpeed *= -1.0f;
    }
  }

  if (primitive.isDisappear == 0 && primitive.duration - primitive.stateCnt > primitive.master->duration - primitive.master->stateCnt + 1) {
    primitive.isDisappear = 1;
    primitive.pattern &= ~0x80u;
    primitive.alphaSpeed = -(primitive.alpha / static_cast<float>(primitive.master->duration - primitive.master->stateCnt));
  }
}

// OFFSET: 0x00BC5E00
// FUNCTION: fn_19849
void CEffectPrim::ProcessAlpha() {
  constexpr std::uint32_t colorChannelRadix = 256u;
  std::uint32_t pattern;
  const float& speedRef = this->alphaSpeed;

  if (this->alphaCycle != 0) {
    int index = this->colorCycleIndex;

    if (index < 0 || static_cast<std::uint32_t>(index) > this->chPoint.size() - 1) {
      this->colorCycleIndex = 0;
      index = 0;
    }

    if (static_cast<float>(this->stateCnt) == this->chPoint[index]) {
      this->alpha = this->chVal1[index];
      this->maxAlpha = this->chVal2[index];
      this->colorCycleIndex = index + 1;
    }

    LimitAlpha(*this);
    pattern = this->pattern;
  } else {
    if (this->alphaSpeedCycle != 0) {
      int index = this->colorCycleIndex;

      if (index < 0 || static_cast<std::uint32_t>(index) >= this->chPoint.size()) {
        this->colorCycleIndex = 0;
        index = 0;
      }

      if (static_cast<float>(this->stateCnt) == this->chPoint[index]) {
        this->alphaSpeed = this->chVal1[index];
        this->colorCycleIndex = index + 1;
      }
    }

    LimitAlpha(*this);
    pattern = this->pattern;
  }

  if (this->stateCnt == this->fadeOutCnt) {
    this->pattern = pattern & ~0x80u;
    this->alphaSpeed = -(this->alpha / static_cast<float>(this->duration - this->stateCnt)) * this->alphaDelta;
  }

  const float sum = speedRef + this->alpha;
  auto& minAlphaRef = this->minAlpha;
  const float minimum = minAlphaRef > sum ? minAlphaRef : sum;
  const float bounded = this->maxAlpha < minimum ? this->maxAlpha : minimum;
  this->alpha = bounded;
  const int alpha = static_cast<int>(bounded);
  const auto color =
    ((alpha * colorChannelRadix + static_cast<unsigned char>(this->red)) * colorChannelRadix + static_cast<unsigned char>(this->green)) * colorChannelRadix +
    static_cast<unsigned char>(this->blue);
  this->argb = color;
}
