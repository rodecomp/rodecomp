#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Actors/RenderObjectState.h"
#include "Utility/Math/AffineMatrix.h"

#include <cstdlib>
#include <cstring>

// INLINED
CEffectPrim::~CEffectPrim() {
  if (this->master) {
    this->master->SendMsg(this, AM_CHILD_DEAD, 0, 0, 0);
  }

  if (this->textures) {
    delete[] this->textures;
  }
}

// OFFSET: 0x00BAE460
// FUNCTION: fn_19765
void CEffectPrim::GetColorOverride(unsigned char* red, unsigned char* green, unsigned char* blue) {
  if (this->master->colorChannels[0] != -1) {
    *red = static_cast<unsigned char>(this->master->colorChannels[0]);
  }

  if (this->master->colorChannels[1] != -1) {
    *green = static_cast<unsigned char>(this->master->colorChannels[1]);
  }

  if (this->master->colorChannels[2] != -1) {
    *blue = static_cast<unsigned char>(this->master->colorChannels[2]);
  }
}

// OFFSET: 0x00BAE5D0
// FUNCTION: fn_19767
void CEffectPrim::Initialize(CRagEffect& master, int type, vector3d deltaPos) {
  this->master = &master;
  this->count = type;
  this->deltaPos.x = deltaPos.x + this->deltaPos.x;
  this->deltaPos.y = deltaPos.y + this->deltaPos.y;
  this->deltaPos.z = deltaPos.z + this->deltaPos.z;
  this->orgPos = master.placement.position;
  this->placement.position = this->orgPos;
  this->isChangeProcessed = 0;
}
