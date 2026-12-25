#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/World/World.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"

#include <cstring>
#include <windows.h>

// OFFSET: 0x00BAE0D0
// FUNCTION: fn_46546
EffectPrimitiveRecord::EffectPrimitiveRecord() = default;

// OFFSET: 0x00BAE170
// FUNCTION: fn_19762
EffectPrimitiveSlot::EffectPrimitiveSlot() {
  this->vecBNow = {0, 0, 0};
  this->vecTNow = {0, 0, 0};
  this->vecBPre = {0, 0, 0};
  this->vecTPre = {0, 0, 0};
}

// OFFSET: 0x00BAD940
// FUNCTION: fn_19761
CEffectPrim::CEffectPrim() {
  this->playWaveType = 0;
  this->playWaveName = 0;
  this->type = 0;
  this->count = PP_2DTEXTURE;
  this->pattern = 0;
  this->renderFlag = 1;
  this->masterReached = 0;
  this->alphaSpeedCycle = 0;
  this->alphaCycle = 0;
  this->chRadiSpeed = 0;
  this->isDisappear = 0;
  this->changePointReached = 0;
  this->master = nullptr;
  this->chCnt = 0;
  this->colorCycleIndex = 0;
  this->stateCnt = 0;
  this->radius = 0;
  this->minRadius = 0;
  this->arcAngle = 36.0f;
  this->render.angle = 0;
  this->validAngle = 180;
  this->size = 1.0f;
  this->innerSize = 0;
  this->outerSize = 0;
  this->widthSize = 0.0f;
  this->heightSize = 0.0f;
  this->maxHeightSize = 100.0f;
  this->speed = 0.0f;
  this->sizeSpeed = 0.0f;
  this->radiusSpeed = 0.0f;
  this->outerSpeed = 0;
  this->innerSpeed = 0;
  this->longSpeed = 0;
  this->latiSpeed = 0;
  this->rollSpeed = 0;
  this->widthSpeed = 0.0f;
  this->heightSpeed = 0.0f;
  this->alphaSpeed = 0.0f;
  this->gravSpeed = 0;
  this->accel = 0.0f;
  this->sizeAccel = 0;
  this->radiusAccel = 0.0f;
  this->gravAccel = 0;
  this->longAccel = 0;
  this->latiAccel = 0;
  this->rollAccel = 0;
  this->outerAccel = 0;
  this->innerAccel = 0;
  this->widthAccel = 0;
  this->heightAccel = 0;
  this->red = 255;
  this->green = 255;
  this->blue = 255;
  this->redSpeed = 0;
  this->greenSpeed = 0;
  this->blueSpeed = 0;
  this->changePoint = -1;
  this->changeWidthSpeed = 0.0001f;
  this->changeHeightSpeed = 0.0001f;
  this->changeSpeed = 0.0001f;
  this->changeSpeedX = 0;
  this->changeSpeedY = 0;
  this->changeSpeedZ = 0;
  this->changeAccelX = 0;
  this->changeAccelY = 0;
  this->changeAccelZ = 0;
  this->changeWidthAccel = 0.0001f;
  this->changeHeightAccel = 0.0001f;
  this->changeAccel = 0.0001f;
  this->RGBCycleCnt = 0;
  this->RGBCycleDelay = 0;
  this->commonPattern = 0;
  this->speed3d.Set(0, 0, 0);
  this->deltaPos = {0, 0, 0};
  this->deltaPos2 = {0, 0, 0};
  this->deltaPos3.Set(0, 0, 0);
  this->deltaPosAccel.Set(0, 0, 0);
  this->longitude = 0;
  this->latitude = 0;
  this->roll = 0.0f;
  this->duration = 100;
  this->fadeInCnt = -1;
  this->fadeOutCnt = -1;
  this->argb = -1;
  this->alpha = 254.0f;
  this->alphaDelta = 1.0f;
  this->maxAlpha = 254.0f;
  this->minAlpha = 0;
  this->repeatAnim = 1;
  this->numSegment = 1;
  this->animSpeed = 4;
  this->render.previousAnimation = 0;
  this->render.curMotion = 0;
  this->totalTexture = 1;
  this->v1 = 0;
  this->u1Bits = 0;
  this->v2 = 1.0f;
  this->u2 = 1.0f;

  std::memcpy(&this->transform, g_identityMatrix, sizeof(g_identityMatrix));
  std::memcpy(&this->rotTransform, g_identityMatrix, sizeof(g_identityMatrix));
  this->useRenderFlag[0] = 0;
  SecureZeroMemory(this->slots, sizeof(this->slots));
  this->spriteLift = 0;
}

// OFFSET: 0x00BE6FC0
// FUNCTION: fn_19930
void CEffectPrim::HandleMasterMessage(CGameObject*, int message, int a, int, int, int, int, int, int) {
  if (message == 0x18 && a == 0) {
    this->master = nullptr;
  }
}

// OFFSET: 0x00C1DE70
// FUNCTION: fn_20076
CEffectPrim* CRagEffect::LaunchEffectPrim(int type, vector3d deltaPos) {
  auto* particle = new CEffectPrim();
  if (!particle) {
    return nullptr;
  }

  particle->Initialize(*this, type, deltaPos);
  this->primList.push_back(particle);
  CGameMode* mode = g_modeMgr.GetGameMode();
  mode->scene->objects.push_back(particle);

  return particle;
}
