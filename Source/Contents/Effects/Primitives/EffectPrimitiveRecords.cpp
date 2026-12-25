#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Actors/RenderObjectState.h"

#include <cstring>

// OFFSET: 0x00BAE670
// FUNCTION: fn_19768
void CEffectPrim::InitSegment() {
  constexpr int colorChannelBits = 8;
  for (int index = 0; index < this->numSegment; ++index) {
    EffectPrimitiveRecord& record = this->records[index];
    record.position = this->placement.position;
    for (int corner = 0; corner < 4; ++corner) {
      record.corners[corner].x = this->segPos[corner].x;
      record.corners[corner].y = this->segPos[corner].y;
      record.corners[corner].z = this->segPos[corner].z;
    }
    record.radius = this->radius;
    record.scale = this->size;
    record.angle = this->longitude;
    std::memcpy(record.matrix, this->transform.values, sizeof(record.matrix));
    record.alpha = this->alpha;
    record.red = this->red;
    record.green = this->green;
    record.blue = this->blue;

    const int alpha = static_cast<int>(this->alpha);
    record.color = static_cast<unsigned char>(this->blue) +
                   ((static_cast<unsigned char>(this->green) +
                     ((static_cast<unsigned char>(this->red) + (static_cast<std::uint32_t>(alpha) << colorChannelBits)) << colorChannelBits))
                    << colorChannelBits);
  }
}
