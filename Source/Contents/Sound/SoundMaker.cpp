#include "Client/Mode/ModeMessage.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Sound/SoundMaker.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Network/Packets/NoticeEnums.h"
#include "Client/Mode/GameModeEnums.h"

#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/EffectActors.h"
#include "Contents/Actors/GndRiser.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Contents/Actors/Npc.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Effects/Core/MsgEffect.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Pet/PetEnums.h"
#include "Contents/Monster/EnemyMonsterTalk.h"
#include "Contents/Sound/SoundMgr.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/World/World.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/World/WorldResource.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Utility/Math/AffineMatrix.h"
#include <cstring>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <windows.h>
#include <timeapi.h>

namespace {
  enum PetSpriteActionBase : int {
    PET_SPRITE_ACTION_PERFORMANCE1 = 40,
    PET_SPRITE_ACTION_PERFORMANCE2 = 48,
    PET_SPRITE_ACTION_PERFORMANCE3 = 56,
    PET_SPRITE_ACTION_PERFORMANCE_SPECIAL = 64,
  };
}

// OFFSET: 0x00DA1190
// FUNCTION: fn_22354
CCorpse::CCorpse() {
  this->Init();
}

// OFFSET: 0x00DA2CF0
// FUNCTION: fn_46665
inline void CBlowEffect::LoadSpriteAndAction() {
  this->SetSpriteName("이팩트\\이팩트.spr");
  this->SetActionName("이팩트\\이팩트.act");
  this->render.animation = 0;
}

// OFFSET: 0x00DA0DE0
// FUNCTION: fn_22352
CBlowEffect::CBlowEffect() {
  this->LoadSpriteAndAction();
}

// OFFSET: 0x00DA1210
// FUNCTION: fn_22355
CGndRiser::CGndRiser() {
}

// OFFSET: 0x00DA2000
// FUNCTION: fn_49392
// OFFSET: 0x00DA24C0
// FUNCTION: fn_22368
CGndRiser::~CGndRiser() {
  this->ResetGroundRise();
}

// OFFSET: 0x00DA1270
// FUNCTION: fn_22356
CHalluNPC::CHalluNPC(CGameActor* source) {
  this->Init();
  this->SetSexBit(source->sex);
  this->SetActorJob(source->GetEffectiveJob(-1));
  this->isRiding = source->isRiding;
  this->SetMonsterTransformJob(source->GetMonsterTransformJob());
  this->placement.position = source->placement.position;
  this->render.distanceScale = source->render.distanceScale;
  this->render.spriteOffsetX = source->render.spriteOffsetX;
  this->render.scale = source->render.scale;
  this->render.animation = source->render.animation;
  this->render.previousAnimation = source->render.previousAnimation;
  this->render.curMotion = source->render.curMotion;
  this->SetActionName(source->GetActName());
  this->render.flatDepth = source->render.flatDepth;
  this->render.depthLayer = source->render.depthLayer;
  this->render.isLieOnGround = source->render.isLieOnGround;
  this->render.isSingleColor = source->render.isSingleColor;
  this->render.spriteAngle = source->render.spriteAngle;
  this->render.bodyPalette = 0;
  this->stateFlags = source->GetStateFlags();
  this->SetSprAct(source->GetEffectiveJob(-1), source->sex, 0);
  this->guildId = source->GetGdid();
  this->render.accountId = 0;
  this->hallucinationOffset = 0.0f;
  this->processCount = 0;
  this->fadeStep = 0x10000000;
  this->modelReady = true;
}

// OFFSET: 0x00DA1AF0
// FUNCTION: fn_22359
CHalluPlant::CHalluPlant() {
  this->Init();
  this->SetSexBit(0);
  this->SetActorJob(JT_BLUE_PLANT);
  this->isRiding = 0;
  this->SetMonsterTransformJob(-1);
  this->placement.position = vector3d{0.0f, 0.0f, 0.0f};
  this->render.distanceScale = 1.0f;
  this->render.spriteOffsetX = 0;
  this->render.scale = 1.0f;
  this->render.animation = 0;
  this->render.previousAnimation = 4;
  this->render.curMotion = 0;
  this->SetActionName("sprite\\몬스터\\blue_plant.act");
  this->render.flatDepth = 0;
  this->render.depthLayer = 0;
  this->render.isLieOnGround = false;
  this->render.isSingleColor = false;
  this->render.spriteAngle = 0;
  this->render.bodyPalette = 0;
  this->stateFlags = 0;
  this->SetSprAct(this->GetEffectiveJob(-1), this->sex, 0);
  this->guildId = 0;
  this->render.accountId = 0;
  this->processCount = 0;
  this->modelReady = true;
}

// OFFSET: 0x00DA1CB0
// FUNCTION: fn_22360
CMasterChaser::CMasterChaser() {
  this->chaseState = 0;
}

// OFFSET: 0x00DA1D10
// FUNCTION: fn_22361
CNpc::CNpc() {
  this->Init();
}

// OFFSET: 0x00DA1DB0
// FUNCTION: fn_22362
CNumEffect::CNumEffect() {
  this->Init();
}

// OFFSET: 0x00DA1E30
// FUNCTION: fn_22363
CSoundMaker::CSoundMaker() {
  this->Init();
}

// OFFSET: 0x00DA2C80
// FUNCTION: fn_46664
inline void CNpc::CloseGaugeWindows() {
  if (this->playerGaugeWindow) {
    g_windowMgr.Schedule(this->playerGaugeWindow);
    this->playerGaugeWindow = nullptr;
  }

  if (this->pcGaugeWindow) {
    g_windowMgr.Schedule(this->pcGaugeWindow);
    this->pcGaugeWindow = nullptr;
  }
}

// OFFSET: 0x00DA2220
// FUNCTION: fn_22364
CNpc::~CNpc() {
  this->CloseGaugeWindows();
}

// OFFSET: 0x00DA1F10
// FUNCTION: fn_49275
// OFFSET: 0x00DA2370
// FUNCTION: fn_22365
CBlowEffect::~CBlowEffect() = default;

// OFFSET: 0x00DA1F60
// FUNCTION: fn_49276
// OFFSET: 0x00DA23E0
// FUNCTION: fn_22366
CBlurPC::~CBlurPC() = default;

// OFFSET: 0x00DA2090
// FUNCTION: fn_49278
// OFFSET: 0x00DA2560
// FUNCTION: fn_22369
CHalluNPC::~CHalluNPC() = default;

// OFFSET: 0x00DA20E0
// FUNCTION: fn_49280
// OFFSET: 0x00DA25D0
// FUNCTION: fn_22370
CHalluPC2::~CHalluPC2() = default;

// OFFSET: 0x00DA2130
// FUNCTION: fn_49279
// OFFSET: 0x00DA2640
// FUNCTION: fn_22371
CHalluPC::~CHalluPC() = default;

// OFFSET: 0x00DA2180
// FUNCTION: fn_49281
// OFFSET: 0x00DA26B0
// FUNCTION: fn_22372
CHalluPlant::~CHalluPlant() = default;

// OFFSET: 0x00DA2310
// FUNCTION: fn_49284
// OFFSET: 0x00DA2830
// FUNCTION: fn_22376
CSoundMaker::~CSoundMaker() = default;

// OFFSET: 0x00DA1FB0
// FUNCTION: fn_49277
// OFFSET: 0x00DA2450
// FUNCTION: fn_22367
CCorpse::~CCorpse() = default;

// OFFSET: 0x00DA21D0
// FUNCTION: fn_49282
// OFFSET: 0x00DA2720
// FUNCTION: fn_22373
CMasterChaser::~CMasterChaser() = default;

// OFFSET: 0x00DA22C0
// FUNCTION: fn_49283
// OFFSET: 0x00DA27C0
// FUNCTION: fn_22375
CNumEffect::~CNumEffect() = default;

// OFFSET: 0x00DA3340
// FUNCTION: fn_22403
bool CHalluPlant::OnProcess() {
  return ++this->processCount <= 60;
}

// OFFSET: 0x00DA3980
// FUNCTION: fn_22405
bool CNumEffect::OnProcess() {
  const float elapsed = this->GetElapsedFrames();
  this->render.previousAnimation = this->render.animation;
  this->placement.position.y = this->baseHeight - elapsed * 0.18f;
  this->SetColor(static_cast<int>(255.0f - (elapsed + elapsed)), -1, -1, -1);

  if (this->render.scale > 1.0f) {
    this->render.scale = this->baseScale - elapsed * 0.24f;
  } else if (this->render.scale < 1.0f) {
    this->render.scale = 1.0f;
  }

  if (elapsed > 120.0f) {
    return false;
  }
  return true;
}

// OFFSET: 0x00DA3A60
// FUNCTION: fn_22406
bool CSoundMaker::OnProcess() {
  if (this->width == 0) {
    return true;
  }

  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  if (!player) {
    return true;
  }

  const float distance = this->CalcDist(player->placement.position.x, player->placement.position.z);
  if (distance - (this->radius + this->range) > 130.0f) {
    return true;
  }

  const float deltaX = player->placement.position.x - this->placement.position.x;
  const float deltaZ = player->placement.position.z - this->placement.position.z;
  float signX = 1.0f, signZ = 1.0f;
  if (deltaX >= 0.0f && deltaZ >= 0.0f) {
    signX = 1.0f;
    signZ = 1.0f;
  } else if (deltaX < 0.0f && deltaZ >= 0.0f) {
    signX = -1.0f;
    signZ = 1.0f;
  } else if (deltaX < 0.0f && deltaZ < 0.0f) {
    signX = -1.0f;
    signZ = -1.0f;
  } else if (deltaX >= 0.0f && deltaZ < 0.0f) {
    signX = 1.0f;
    signZ = -1.0f;
  }

  const float slope = deltaZ / std::max(0.001f, deltaX);
  float offsetX;
  float offsetZ;
  if (static_cast<float>(this->height / this->width) >= std::fabs(slope)) {
    offsetX = static_cast<float>(this->width) * signX * 0.5f;
    offsetZ = slope * offsetX;
  } else {
    offsetZ = static_cast<float>(this->height) * signZ * 0.5f;
    offsetX = offsetZ / std::max(0.001f, slope);
  }

  const float x = this->placement.position.x + offsetX;
  const float z = this->placement.position.z + offsetZ;
  const float playerDistance = player->CalcDist(x, z);
  if (playerDistance - this->range > 75.0f || this->file.empty()) {
    return true;
  }

  if (timeGetTime() > this->lastTick + this->cycle) {
    this->lastTick = timeGetTime();
    g_soundMgr->PlayWave(
      this->file.c_str(), x - player->placement.position.x, 0.0f, z - player->placement.position.z, static_cast<int>(this->range),
      static_cast<int>(this->range / 6.0f), this->volume, 0);
  }
  return true;
}

// OFFSET: 0x00DA2AF0
// FUNCTION: fn_22378
int CPc::GetBodyCostume() {
  return this->bodyCostume;
}

// OFFSET: 0x00DA2B00
// FUNCTION: fn_22379
float* CPc::GetExtent(float* extent) const {
  extent[0] = this->extentRight - this->extentLeft;
  extent[1] = this->extentBottom - this->extentTop;
  return extent;
}

// OFFSET: 0x00DA2FA0
// FUNCTION: fn_22397
bool CBlurPC::OnProcess() {
  CWorld* scene = g_modeMgr.GetGameMode()->scene;
  if (scene) {
    const CRenderObject* owner = scene->GetGameActorByAidIncludeMe(this->render.accountId);
    if (owner && 0 != (owner->render.flags & 0x10)) {
      this->render.flags = 0x10;
      this->render.shrinkPhase = 45;
    }
  }

  if (this->render.color >= this->fadeStep) {
    this->render.color -= this->fadeStep;
    return true;
  }

  return false;
}

// OFFSET: 0x00DA3240
// FUNCTION: fn_22401
bool CHalluPC2::OnProcess() {
  CWorld* scene = g_modeMgr.GetGameMode()->scene;
  if (scene) {
    const CRenderObject* owner = scene->GetGameActorByAidIncludeMe(this->render.accountId);
    if (owner && 0 != (owner->render.flags & 0x10)) {
      this->render.flags = 0x10;
      this->render.shrinkPhase = 45;
    }
  }

  ++this->processCount;
  if (this->render.color >= this->fadeStep) {
    this->render.color -= this->fadeStep;
    return true;
  }

  return false;
}

// OFFSET: 0x00DA4100
// FUNCTION: fn_22410
void CCorpse::Render(int argument) {
  if (this->render.visible) {
    this->DrawShadow(argument, this->render.scale);
    this->DrawSprite(argument, false, this->spriteOffset);
  }
}

// OFFSET: 0x00DA44B0
// FUNCTION: fn_22415
void CHalluPlant::Render(int argument) {
  this->DrawSprite(argument, true, 0.0f);
}

// OFFSET: 0x00DA2B40
// FUNCTION: fn_22380
bool CPc::IsArrowEffectSuppressed() {
  return this->arrowEffectSuppressed;
}

// OFFSET: 0x00DA2B50
// FUNCTION: fn_22381
int CPc::GetMadogearType() {
  return this->madogearType;
}

// OFFSET: 0x00DA2B60
// FUNCTION: fn_22382
int CPc::GetGid() {
  return this->gid;
}

// OFFSET: 0x00DA2B70
// FUNCTION: fn_22383
std::int64_t CPc::GetWeapon() {
  return this->weaponPair;
}

// OFFSET: 0x00DA2B80
// FUNCTION: fn_51640
bool CNpc::IsSummon() const {
  switch (this->objectType) {
    case NPC_PET_TYPE:
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      return true;
  }

  return false;
}

// OFFSET: 0x00DA2BC0
// FUNCTION: fn_22384
void Nullsub492() {
}

// OFFSET: 0x00DA2BD0
// FUNCTION: fn_22385
void Nullsub493() {
}

// OFFSET: 0x00DA2BE0
// FUNCTION: fn_22386
void Nullsub494() {
}

// OFFSET: 0x00DA2BF0
// FUNCTION: fn_51643
void CGndRiser::ResetGroundRise() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode) {
    mode->scene->ground->SetGndRiseAmount(0.0f, this->screenX, this->screenY);
  }
}

// OFFSET: 0x00DA2C30
// FUNCTION: fn_22387
void Nullsub495() {
}

// OFFSET: 0x00DA2C40
// FUNCTION: fn_22388
void Nullsub496() {
}

// OFFSET: 0x00DA2C50
// FUNCTION: fn_22389
void Nullsub497() {
}

// OFFSET: 0x00DA2C60
// FUNCTION: fn_22390
void Nullsub498() {
}

// OFFSET: 0x00DA2C70
// FUNCTION: fn_22391
void Nullsub499() {
}

// OFFSET: 0x00DA2CD0
// FUNCTION: fn_22392
void Nullsub500() {
}

// OFFSET: 0x00DA2CE0
// FUNCTION: fn_22393
void Nullsub501() {
}

// OFFSET: 0x00DA2D20
// FUNCTION: fn_51646
void CBlurPC::Init() {
  this->render.visible = 1;
  this->render.shadowVisible = 0;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00DA2D40
// FUNCTION: fn_51650
void CCorpse::Init() {
  this->render.visible = 1;
  this->render.isLieOnGround = true;
  this->spriteOffset = 0.0f;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00DA2D70
// FUNCTION: fn_22394
void Nullsub502() {
}

// OFFSET: 0x00DA2D80
// FUNCTION: fn_51655
void CHalluNPC::Init() {
  this->render.visible = 1;
  this->render.shadowVisible = 0;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00DA2DA0
// FUNCTION: fn_51664
void CHalluPC2::Init() {
  this->render.visible = 1;
  this->render.shadowVisible = 0;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00DA2DC0
// FUNCTION: fn_51669
void CHalluPC::Init() {
  this->render.visible = 1;
  this->render.shadowVisible = 0;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00DA2DE0
// FUNCTION: fn_51672
void CHalluPlant::Init() {
  this->render.visible = 1;
  this->render.shadowVisible = 0;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00DA2E00
// FUNCTION: fn_22395
void CMasterChaser::ClearChaseState() {
  this->chaseState = 0;
}

// OFFSET: 0x00DA2E10
// FUNCTION: fn_51676
void CNpc::Init() {
  this->playerGaugeWindow = nullptr;
  this->pcGaugeWindow = nullptr;
  this->npcState = 0;
  this->effectTick = timeGetTime();
  this->appearanceInitialized = 0;
  this->attachedEffect = nullptr;
  this->attachedEffectId = QTYPE_NONE;
}

// OFFSET: 0x00DA2E60
// FUNCTION: fn_51678
void CNumEffect::Init() {
  this->SetSpriteName("이팩트\\숫자.spr");
  this->SetActionName("이팩트\\숫자.act");
  this->render.animation = 0;
  this->render.flatDepth = 1;
}

// OFFSET: 0x00DA2E90
// FUNCTION: fn_51802
void CSoundMaker::Init() {
  this->file = "";
  this->volume = 100.0f;
  this->range = 1.0f;
  this->width = 3;
  this->height = 3;
  this->radius = SquareRoot(18.0f);
  this->lastTick = timeGetTime() - 4000u;
}

// OFFSET: 0x00DA3F50
// FUNCTION: fn_22408
void CNpc::RegisterPos() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  int column;
  int row;
  mode->WorldCell(this->placement.position.x, this->placement.position.z, column, row);

  switch (this->GetEffectiveJob(-1)) {
    case JT_WARPNPC:
    case JT_HIDDEN_NPC:
    case JT_HIDDEN_WARP_NPC:
      break;
    default:
      mode->SendMsg(MM_ADDREGISTERPOS, this->render.accountId, column, row, 0);
      break;
  }
}

// OFFSET: 0x00DA61C0
// FUNCTION: fn_22434
void CNpc::UnRegisterPos() {
  switch (this->GetEffectiveJob(-1)) {
    case JT_WARPNPC:
    case JT_EFFECTLAUNCHER:
    case JT_HIDDEN_NPC:
    case JT_HIDDEN_WARP_NPC:
      break;
    default:
      g_modeMgr.GetGameMode()->SendMsg(MM_DELETEREGISTERPOS, this->render.accountId, 0, 0, 0);
      break;
  }
}

// OFFSET: 0x00DA5800
// FUNCTION: fn_22429
void CPc::SetArrowEffectSuppressed(bool value) {
  this->arrowEffectSuppressed = value;
}

// OFFSET: 0x00DA5810
// FUNCTION: fn_22430
void CPc::SetMadogearType(int value) {
  this->madogearType = value;
}

// OFFSET: 0x00DA4150
// FUNCTION: fn_22411
void CGndRiser::Render(int) {
}

// OFFSET: 0x00DA30B0
// FUNCTION: fn_22399
bool CGndRiser::OnProcess() {
  const float frame = this->GetElapsedFrames();
  if (frame > static_cast<float>(this->lifetime)) {
    return false;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode) {
    const float half = static_cast<float>(this->lifetime / 2);
    auto* scene = mode->scene;
    if (frame > half) {
      const float rise = frame - half;
      const float span = static_cast<float>(this->lifetime) * g_depthAverageHalf;
      const float alpha = (rise * rise - span * span) / 25.0f;
      scene->ground->SetGndRiseAmount(alpha, this->screenX, this->screenY);
    } else {
      const float alpha = -frame * frame / 25.0f;
      scene->ground->SetGndRiseAmount(alpha, this->screenX, this->screenY);
    }
  }

  return true;
}

// OFFSET: 0x00DA4960
// FUNCTION: fn_22417
void CSoundMaker::Render(int) {
}

// OFFSET: 0x00DA4970
// FUNCTION: fn_22418
void CBlowEffect::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  if (message != AM_SETPOS) {
    CRenderObject::SendMsg(sender, message, b, c, d, e, 0, 0);
    return;
  }

  const float* position = reinterpret_cast<const float*>(b);
  this->placement.position.x = position[0];
  this->placement.position.y = position[1];
  this->placement.position.z = position[2];
  this->render.visible = 1;
  this->render.color = c ? 0xFFFF0000u : 0xFFFFFFFFu;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00DA4A00
// FUNCTION: fn_22419
void CBlurPC::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
    switch (message) {
      case BM_RGB:
        this->SetColor(180, static_cast<int>(b), static_cast<int>(c), static_cast<int>(d));
        this->fadeStep = 0x8000000;
        return;
      case BM_ALPHA:
        this->render.color &= (static_cast<std::uint32_t>(b) << 24) + 0x00FFFFFFu;
        this->fadeStep = static_cast<std::uint32_t>(c) << 24;
        return;
      case BM_MOTIONY: {
        float motionY;
        std::memcpy(&motionY, &b, sizeof(motionY));
        this->motionY = motionY;
        return;
      }
      case BM_MOTION_FREEZE:
        this->render.isMotionFreezed = 1;
        return;
    }

  CPc::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA4AD0
// FUNCTION: fn_22420
void CCorpse::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  CRenderObject::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA4B10
// FUNCTION: fn_22421
void CGndRiser::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  if (message == AM_SETPOS) {
    const float* position = reinterpret_cast<const float*>(b);
    this->placement.position.x = position[0];
    this->placement.position.y = position[1];
    this->placement.position.z = position[2];
    this->render.visible = 0;
    this->render.motionStartTime = timeGetTime();
    this->lifetime = 30;

    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode) {
      mode->WorldCell(this->placement.position.x, this->placement.position.z, this->screenX, this->screenY);
      this->screenX /= 2;
      this->screenY /= 2;
    }
    return;
  }

  CAbleToMakeEffect::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA4BF0
// FUNCTION: fn_22422
void CHalluNPC::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
    switch (message) {
      case BM_RGB:
        this->SetColor(180, static_cast<int>(b), static_cast<int>(c), static_cast<int>(d));
        this->fadeStep = 0x8000000;
        return;
      case BM_ALPHA:
        this->render.color &= (static_cast<std::uint32_t>(b) << 24) + 0x00FFFFFFu;
        this->fadeStep = static_cast<std::uint32_t>(c) << 24;
        return;
      case BM_MOTIONY: {
        float offset;
        std::memcpy(&offset, &b, sizeof(offset));
        this->hallucinationOffset = offset;
        return;
      }
      case BM_MOTION_FREEZE:
        this->render.isMotionFreezed = 1;
        return;
    }

  CNpc::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA4CC0
// FUNCTION: fn_22423
void CHalluPC2::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
    switch (message) {
      case BM_RGB:
        this->SetColor(180, 255, 55, 55);
        this->fadeStep = 0x8000000;
        return;
      case BM_ALPHA:
        this->render.color &= (static_cast<std::uint32_t>(b) << 24) + 0x00FFFFFFu;
        this->fadeStep = static_cast<std::uint32_t>(c) << 24;
        return;
      case BM_MOTIONY: {
        float motionY;
        std::memcpy(&motionY, &b, sizeof(motionY));
        this->motionY = motionY;
        return;
      }
      case BM_MOTION_FREEZE:
        this->render.isMotionFreezed = 1;
        return;
    }

  CPc::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA4D90
// FUNCTION: fn_22424
void CHalluPC::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
    switch (message) {
      case BM_RGB:
        this->SetColor(180, static_cast<int>(b), static_cast<int>(c), static_cast<int>(d));
        this->fadeStep = 0x8000000;
        return;
      case BM_ALPHA:
        this->render.color &= (static_cast<std::uint32_t>(b) << 24) + 0x00FFFFFFu;
        this->fadeStep = static_cast<std::uint32_t>(c) << 24;
        return;
      case BM_MOTIONY: {
        float motionY;
        std::memcpy(&motionY, &b, sizeof(motionY));
        this->motionY = motionY;
        return;
      }
      case BM_MOTION_FREEZE:
        this->render.isMotionFreezed = 1;
        return;
    }

  CPc::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA4E60
// FUNCTION: fn_22425
void CHalluPlant::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  switch (message) {
    case BM_RGB:
      this->SetColor(180, static_cast<int>(b), static_cast<int>(c), static_cast<int>(d));
      return;
    case BM_ALPHA:
      this->render.color &= (static_cast<std::uint32_t>(b) << 24) + 0x00FFFFFFu;
      return;
    case BM_MOTION_FREEZE:
      this->render.isMotionFreezed = 1;
      return;
  }

  CNpc::SendMsg(sender, message, b, c, d, e, 0, 0);
}
struct NpcAppearInfo {
  /* 0000 */ int aid;
  /* 0004 */ int job;
  /* 0008 */ int padding_0008[22];
  /* 0060 */ int guildId;
  /* 0064 */ int guildVersion;
  /* 0068 */ int padding_0068[3];
  /* 0074 */ int ownerId;
};

// OFFSET: 0x00DA4EF0
// FUNCTION: fn_22426
void CNpc::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  if (message == 4) {
    CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    const NpcAppearInfo* info = reinterpret_cast<const NpcAppearInfo*>(b);
    switch (this->objectType) {
      case NPC_HO_TYPE:
      case NPC_MERSOL_TYPE:
      case NPC_ELEMENTAL_TYPE:
      case NPC_ABR_TYPE:
      case NPC_BIONIC_TYPE:
        this->ownerAid = info->ownerId;
        break;
    }
    this->render.visible = g_session.IsVisibleJob(info->job);
    this->SetGuildInfo(info->guildId, info->guildVersion);
    return;
  }

  if (message == AM_UPDATEGAGE) {
    if (g_session.IsCompanionAid(this->render.accountId)) {
      if (this->playerGaugeWindow == nullptr) {
        this->playerGaugeWindow = new UIPlayerGage();
        switch (this->objectType) {
          case NPC_HO_TYPE: {
            this->playerGaugeWindow->SetFirstValues(
              [] { return static_cast<std::int64_t>(g_session.m_homunHp); },
              [] { return static_cast<std::int64_t>(g_session.m_homunMaxHp); }
            );
            this->playerGaugeWindow->SetSecondValues(
              [] { return static_cast<std::int64_t>(g_session.m_homunSp); },
              [] { return static_cast<std::int64_t>(g_session.homunMaxSp); }
            );
            this->playerGaugeWindow->SetThirdValues(
              [] { return static_cast<std::int64_t>(g_session.homunHunger); },
              [] { return static_cast<std::int64_t>(g_session.homunMaxHunger); }
            );
            this->playerGaugeWindow->SetSize(60, 13);
            this->playerGaugeWindow->actorKind = NPC_HO_TYPE;
            break;
          }
          case NPC_PET_TYPE: {
            this->playerGaugeWindow->SetThirdValues(
              [] { return static_cast<std::int64_t>(g_session.petHunger); },
              [] { return static_cast<std::int64_t>(g_session.m_petMaxHunger); }
            );
            this->playerGaugeWindow->SetSize(60, 5);
            this->playerGaugeWindow->actorKind = NPC_PET_TYPE;
            break;
          }
          case NPC_MERSOL_TYPE: {
            this->playerGaugeWindow->SetFirstValues(
              [] { return static_cast<std::int64_t>(g_session.m_mercenaryHp); },
              [] { return static_cast<std::int64_t>(g_session.m_mercenaryMaxHp); }
            );
            this->playerGaugeWindow->SetSecondValues(
              [] { return static_cast<std::int64_t>(g_session.m_mercenarySp); },
              [] { return static_cast<std::int64_t>(g_session.m_mercenaryMaxSp); }
            );
            this->playerGaugeWindow->SetSize(60, 9);
            break;
          }
          case NPC_ELEMENTAL_TYPE: {
            this->playerGaugeWindow->SetFirstValues(
              [] { return static_cast<std::int64_t>(g_session.elementalHp); },
              [] { return static_cast<std::int64_t>(g_session.elementalMaxHp); }
            );
            this->playerGaugeWindow->SetSecondValues(
              [] { return static_cast<std::int64_t>(g_session.elementalSp); },
              [] { return static_cast<std::int64_t>(g_session.elementalMaxSp); }
            );
            this->playerGaugeWindow->SetSize(60, 9);
            break;
          }
          case NPC_ABR_TYPE: {
            this->playerGaugeWindow->SetFirstValues(
              [this] { return g_session.FindSummonHp(this->render.accountId); },
              [this] { return g_session.FindSummonMaxHp(this->render.accountId); }
            );
            this->playerGaugeWindow->SetSize(60, 5);
            this->playerGaugeWindow->actorKind = NPC_ABR_TYPE;
            break;
          }
          case NPC_BIONIC_TYPE: {
            this->playerGaugeWindow->SetFirstValues(
              [this] { return g_session.FindSummonHp(this->render.accountId); },
              [this] { return g_session.FindSummonMaxHp(this->render.accountId); }
            );
            this->playerGaugeWindow->SetSize(60, 5);
            this->playerGaugeWindow->actorKind = NPC_BIONIC_TYPE;
            break;
          }
        }
        g_windowMgr.AddRenderedFront(this->playerGaugeWindow);
        if (this->playerGaugeWindow == nullptr) {
          return;
        }
      }
      this->playerGaugeWindow->Move(
        this->render.screenX - 30, this->render.screenY + ScaleByScreenHeight(12)
      );
      return;
    }

    if (this->objectType == NPC_ABR_TYPE || this->objectType == NPC_BIONIC_TYPE) {
      return;
    }

    if (this->pcGaugeWindow == nullptr) {
      this->pcGaugeWindow = new UIPcGage();
      this->pcGaugeWindow->SetSize(60, 5);
      g_windowMgr.AddRenderedFront(this->pcGaugeWindow);
      if (this->pcGaugeWindow == nullptr) {
        return;
      }
    }
    this->pcGaugeWindow->SetValues(static_cast<int>(b), static_cast<int>(c));
    this->pcGaugeWindow->SetLimits(0, 0);
    const int y = this->render.screenY + ScaleByScreenHeight(12);
    this->pcGaugeWindow->Move(this->render.screenX - 30, y);
    return;
  }
  CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA5610
// FUNCTION: fn_22427
void CNumEffect::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  if (message == AM_SETPOS) {
    const float* position = reinterpret_cast<const float*>(b);
    float* target = &this->placement.position.x;
    target[0] = position[0];
    target[1] = position[1];
    target[2] = position[2];
    this->render.visible = 1;
    this->placement.position.y -= 12.0f;
    this->baseHeight = this->placement.position.y;

    const int motion = static_cast<int>(c);
    this->render.curMotion = motion;
    if (motion > 9 || motion < 0) {
      this->render.curMotion = 0;
    }

    this->render.spriteOffsetX = static_cast<int>(d);
    this->render.scale = 5.0f;
    this->baseScale = 5.0f;
    this->render.motionStartTime = timeGetTime();
    return;
  }

  if (message == AM_SETMASTERGID) {
    return;
  }

  CRenderObject::SendMsg(sender, message, b, c, d, e, 0, 0);
}

// OFFSET: 0x00DA56E0
// FUNCTION: fn_22428
void CSoundMaker::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  if (message != AM_SETPOS) {
    CRenderObject::SendMsg(sender, message, b, c, d, e, 0, 0);
    return;
  }

  const WorldSoundRecord& sound = *reinterpret_cast<const WorldSoundRecord*>(b);
  this->file = sound.file;
  this->volume = sound.volume;
  this->width = sound.width;
  this->height = sound.height;
  this->range = sound.range;
  this->placement.position = sound.position;
  this->radius = SquareRoot(static_cast<float>(this->width * this->width + this->height * this->height));
  this->cycle = static_cast<std::int64_t>(sound.cycle * 1000.0f);
  this->lastTick = timeGetTime() - this->cycle;
}

// OFFSET: 0x00DA5820
// FUNCTION: fn_22431
void CNpc::SetSprAct(int job, int value, int) {
  char name[64];
  this->SetActorJob(job);
  this->SetSexBit(value);
  this->render.bodyPalette = 0;
  if (g_session.IsGuildMemberCharacter(this->GetEffectiveJob(-1), name)) {
    this->render.bodyPalette = 1;
    this->objectName = name;
  }
}

// OFFSET: 0x00DA58A0
// FUNCTION: fn_22432
void CNpc::SetSprJob(int job) {
  char spriteName[128];
  char actionName[128];

  this->render.spriteJob = 0;
  this->render.shadowScale = g_session.GetNpcLocationRadius(job, false);
  if (g_session.IsNpcJob(job) == true) {
    this->render.spriteJob = job;
    std::sprintf(spriteName, "NPC\\%s.spr", g_session.GetJobName(job, -1));
    std::sprintf(actionName, "NPC\\%s.act", g_session.GetJobName(job, -1));
  } else if (job >= JT_MER_ARCHER01 && job <= JT_MER_SWORDMAN10) {
    std::sprintf(spriteName, "인간족\\몸통\\%s.spr", g_session.GetJobName(job, -1));
    std::sprintf(actionName, "인간족\\몸통\\%s.act", g_session.GetJobName(job, -1));
  } else if (job >= JT_MER_LIF && job <= JT_MER_ELEANOR) {
    std::sprintf(spriteName, "homun\\%s.spr", g_session.GetJobName(job, -1));
    std::sprintf(actionName, "homun\\%s.act", g_session.GetJobName(job, -1));
  } else {
    this->render.spriteJob = job;
    std::sprintf(spriteName, "몬스터\\%s.spr", g_session.GetJobName(job, -1));
    std::sprintf(actionName, "몬스터\\%s.act", g_session.GetJobName(job, -1));
  }

  this->SetSpriteName(spriteName);
  this->SetActionName(actionName);
}

// OFFSET: 0x00DA31B0
// FUNCTION: fn_22400
bool CHalluNPC::OnProcess() {
  ++this->processCount;
  if (this->render.color >= this->fadeStep) {
    if (this->processCount == 110) {
      this->LaunchEffect(EF_HALLUTIME, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->processCount > 105 && (this->processCount & 3) == 0) {
      this->render.color -= this->fadeStep;
    }
    return true;
  }

  return false;
}

// OFFSET: 0x00DA32B0
// FUNCTION: fn_22402
bool CHalluPC::OnProcess() {
  ++this->processCount;
  if (this->render.color >= this->fadeStep) {
    if (this->processCount == 110) {
      this->LaunchEffect(EF_HALLUTIME, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->processCount > 105 && (this->processCount & 3) == 0) {
      this->render.color -= this->fadeStep;
    }
    return true;
  }

  return false;
}

// OFFSET: 0x00DA3010
// FUNCTION: fn_22398
bool CCorpse::OnProcess() {
  const float elapsed = this->GetElapsedFrames();
  this->render.previousAnimation = this->Get8Dir(this->render.angle) + this->render.animation;
  this->render.curMotion = this->GetActRes()->FrameCount(this->render.previousAnimation) - 1;
  this->SetColor(static_cast<int>(255.0f - elapsed), -1, -1, -1);
  return !(elapsed >= 255.0f);
}

// OFFSET: 0x00DA4160
// FUNCTION: fn_22412
void CHalluNPC::Render(int argument) {
  const float* matrix = reinterpret_cast<const float*>(argument);
  if (IsCloaking(this->stateFlags) || IsInvisible(this->stateFlags) || IsHiding(this->stateFlags)) {
    return;
  }

  rand();
  rand();
  rand();
  rand();

  if (this->GetEffectiveJob(-1) >= JT_MER_ARCHER01 && this->GetEffectiveJob(-1) <= JT_MER_SWORDMAN10) {
    if (this->render.visible) {
      if ((this->render.color & 0xFF000000) == 0xFF000000) {
        this->DrawShadow(argument, this->render.scale);
      }
      if (this->render.enabled) {
        this->RenderMercenary(matrix, this->GetEffectiveJob(-1));
      } else {
        this->UpdateTlvertex(matrix);
      }
    } else {
      this->UpdateTlvertex(matrix);
    }
    return;
  }

  if (this->render.visible) {
    if (this->render.state != ST_SIT && this->render.state != ST_DEAD) {
      this->DrawShadow(argument, this->render.scale);
    }
    if (this->render.enabled) {
      this->DrawSprite(argument, g_session.IsMonsterClass(this->GetEffectiveJob(-1)), 0.0f);
    } else {
      this->UpdateTlvertex(matrix);
    }
  } else {
    this->UpdateTlvertex(matrix);
  }
}

// OFFSET: 0x00DA44D0
// FUNCTION: fn_22416
void CNpc::Render(int argument) {
  const float* matrix = reinterpret_cast<const float*>(argument);
  switch (this->GetEffectiveJob(-1)) {
    case JT_HIDDEN_NPC: {
      float x;
      float y;
      float reciprocalDepth;
      g_renderer->ProjectViewport(&this->placement.position.x, matrix, &x, &y, &reciprocalDepth);
      CRenderer* renderer = g_renderer;
      const float distance = renderer->ScaleDistance(reciprocalDepth);
      const float scale = distance / g_heightScale;
      this->render.distanceScale = scale;

      const float halfWidth = static_cast<float>(this->xSize / 2);
      const float halfHeight = static_cast<float>(this->ySize / 2);
      float bounds[5];
      bounds[0] = x - halfWidth * renderer->viewport.uiScaleX * scale;
      bounds[1] = y - halfHeight * renderer->viewport.uiScaleY * scale;
      bounds[2] = halfWidth * renderer->viewport.uiScaleX * scale + x;
      bounds[3] = y;
      bounds[4] = reciprocalDepth;
      this->SetRenderInfo(bounds, x, y);
      return;
    }
    case JT_WARPNPC: {
      if (!this->render.enabled) {
        break;
      }

      float x;
      float y;
      float reciprocalDepth;
      g_renderer->ProjectViewport(&this->placement.position.x, matrix, &x, &y, &reciprocalDepth);
      CRenderer* renderer = g_renderer;
      const float distance = renderer->ScaleDistance(reciprocalDepth);
      const float scale = distance / g_heightScale;
      this->render.distanceScale = scale;

      float bounds[5];
      bounds[0] = x - renderer->viewport.uiScaleX * 50.0f * scale;
      bounds[1] = y - renderer->viewport.uiScaleY * 50.0f * scale;
      bounds[2] = renderer->viewport.uiScaleX * 50.0f * scale + x;
      bounds[3] = renderer->viewport.uiScaleY * 50.0f * scale + y;
      bounds[4] = reciprocalDepth;
      this->SetRenderInfo(bounds, x, y);

      if (!g_serviceOptions.Get(TT_EFFECT_ON_OFF)) {
        this->DrawShadow(argument, this->render.scale * 3.0f);
      }
      return;
    }
    case JT_EFFECTLAUNCHER:
    case JT_HIDDEN_WARP_NPC:
      return;
    default:
      if (this->GetEffectiveJob(-1) < JT_MER_ARCHER01 || this->GetEffectiveJob(-1) > JT_MER_SWORDMAN10) {
        for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
          if (effect.id == EFST_CLAIRVOYANCE) {
            if (this->objectType == NPC_MOB_TYPE && (!this->render.visible || !this->render.enabled)) {
              this->SetColor(-1, 0, 0, 0);
              const int job = this->GetEffectiveJob(-1);
              bool monster;
              if ((job > JT_MON_BEGIN && job < JT_MONSTER_LAST) ||
                  (job >= JT_EXTENDED_JOB_NAME_START && job < JT_EXTENDED_JOB_NAME_END)) {
                monster = true;
              } else {
                monster = false;
              }
              this->DrawSprite(argument, monster, 0.0f);
              return;
            }
            break;
          }
        }

        if (!this->render.visible) {
          return;
        }
        if ((this->render.color & 0xFF000000) == 0xFF000000) {
          this->DrawShadow(argument, this->render.scale);
        }
        if (this->render.enabled) {
          this->DrawSprite(argument, g_session.IsMonsterClass(this->GetEffectiveJob(-1)), 0.0f);
          return;
        }
      } else {
        if (!this->render.visible) {
          return;
        }
        if ((this->render.color & 0xFF000000) == 0xFF000000) {
          this->DrawShadow(argument, this->render.scale);
        }
        if (this->render.enabled) {
          this->RenderMercenary(matrix, this->GetEffectiveJob(-1));
        } else {
          this->UpdateTlvertex(matrix);
        }
        return;
      }
      break;
  }
  this->UpdateTlvertex(matrix);
}

// OFFSET: 0x00DA2F00
// FUNCTION: fn_22396
bool CBlowEffect::OnProcess() {
  const float frame = this->GetElapsedFrames();
  this->render.previousAnimation = this->render.animation;
  const int frameCount = this->GetActRes()->FrameCount(this->render.previousAnimation);
  this->render.curMotion = static_cast<int>(frame / this->render.speed) % frameCount;
  this->PlayFrameSounds();
  if (frame / this->render.speed / static_cast<float>(frameCount) >= 1.0f) {
    return false;
  }
  return true;
}

// OFFSET: 0x00DA3DF0
// FUNCTION: fn_22407
void CNpc::UpdateBubblePositions() {
  if (this->playerGaugeWindow) {
    this->playerGaugeWindow->Move(
      this->render.screenX - 30,
      static_cast<int>(
        static_cast<float>(ScaleByScreenHeight(12)) * this->render.distanceScale + static_cast<float>(this->render.screenY)
      )
    );
    this->playerGaugeWindow->Invalidate();
  }

  if (this->pcGaugeWindow) {
    this->pcGaugeWindow->Move(
      this->render.screenX - 30,
      static_cast<int>(
        static_cast<float>(ScaleByScreenHeight(12)) * this->render.distanceScale + static_cast<float>(this->render.screenY)
      )
    );
    this->pcGaugeWindow->Invalidate();
  }

  this->UpdateHpGauge();
}

// INLINED
static std::string PaletteNameOf(CPc* source) {
  return source->headPaletteName;
}

// OFFSET: 0x00DA1470
// FUNCTION: fn_22357
CHalluPC2::CHalluPC2(CPc* source) {
  this->sourcePc = source;
  this->Init();
  this->SetSexBit(source->sex);
  this->SetActorJob(source->GetEffectiveJob(-1));
  this->SetShapeShift(source->GetShapeShift());
  this->SetRiding(source->isRiding);
  this->SetMonsterTransformJob(source->GetMonsterTransformJob());
  this->placement.position = source->placement.position;
  this->render.distanceScale = source->render.distanceScale;
  this->render.spriteOffsetX = source->render.spriteOffsetX;
  this->render.scale = source->render.scale;
  this->render.animation = source->render.animation;
  this->render.previousAnimation = source->render.previousAnimation;
  this->render.curMotion = source->render.curMotion;
  this->SetActionName(source->GetActName());
  this->render.flatDepth = source->render.flatDepth;
  this->render.depthLayer = source->render.depthLayer;
  this->render.isLieOnGround = source->render.isLieOnGround;
  this->render.isSingleColor = source->render.isSingleColor;
  this->render.spriteAngle = source->render.spriteAngle;
  this->render.bodyPalette = 0;
  this->headPalette = source->headPalette;
  this->stateFlags = source->GetStateFlags();
  this->headPaletteName = PaletteNameOf(source);
  this->LoadEquipSprites(source->GetEquipSpriteNames());
  this->LoadEquipActions(source->GetEquipActionNames());
  this->imfName = source->imfName;
  this->guildId = source->GetGdid();
  this->render.accountId = source->render.accountId;
  this->motionY = 0.0f;
  this->processCount = 0;
  this->fadeStep = 0x10000000;
  this->render.bodyPalette = source->render.bodyPalette;
  this->objectName = source->objectName;
  this->robe = 0;
  this->accessory = 0;
  this->accessory2 = 0;
  this->accessory3 = 0;
}

// OFFSET: 0x00DA0E60
// FUNCTION: fn_22353
CBlurPC::CBlurPC(CPc* source) {
  this->blurSource = source;
  this->Init();
  this->SetSexBit(source->sex);
  this->SetActorJob(source->GetEffectiveJob(-1));
  this->SetShapeShift(source->GetShapeShift());
  this->SetRiding(source->isRiding);
  this->SetMonsterTransformJob(source->GetMonsterTransformJob());
  this->placement.position = source->placement.position;
  this->render.distanceScale = source->render.distanceScale;
  this->render.spriteOffsetX = source->render.spriteOffsetX;
  this->render.scale = source->render.scale;
  this->render.animation = source->render.animation;
  this->render.previousAnimation = source->render.previousAnimation;
  this->render.curMotion = source->render.curMotion;
  this->SetActionName(source->GetActName());
  this->render.flatDepth = source->render.flatDepth;
  this->render.depthLayer = source->render.depthLayer;
  this->render.isLieOnGround = source->render.isLieOnGround;
  this->render.isSingleColor = source->render.isSingleColor;
  this->render.spriteAngle = source->render.spriteAngle;
  this->render.bodyPalette = 0;
  this->headPalette = source->headPalette;
  this->stateFlags = source->GetStateFlags();
  this->headPaletteName = PaletteNameOf(source);
  this->LoadEquipSprites(source->GetEquipSpriteNames());
  this->LoadEquipActions(source->GetEquipActionNames());
  this->imfName = source->imfName;
  this->guildId = source->GetGdid();
  this->render.accountId = source->render.accountId;
  this->motionY = 0.0f;
  this->fadeStep = 0x10000000;
  this->render.bodyPalette = source->render.bodyPalette;
  this->objectName = source->objectName;
  this->robe = 0;
  this->accessory = 0;
  this->accessory2 = 0;
  this->accessory3 = 0;
}

// OFFSET: 0x00DA17A0
// FUNCTION: fn_22358
CHalluPC::CHalluPC(CPc* source) {
  this->sourcePc = source;
  this->Init();
  this->SetSexBit(source->sex);
  this->SetActorJob(source->GetEffectiveJob(-1));
  this->SetShapeShift(source->GetShapeShift());
  this->SetRiding(source->isRiding);
  this->SetMonsterTransformJob(source->GetMonsterTransformJob());
  this->placement.position = source->placement.position;
  this->render.distanceScale = source->render.distanceScale;
  this->render.spriteOffsetX = source->render.spriteOffsetX;
  this->render.scale = source->render.scale;
  this->render.animation = source->render.animation;
  this->render.previousAnimation = source->render.previousAnimation;
  this->render.curMotion = source->render.curMotion;
  this->SetActionName(source->GetActName());
  this->render.flatDepth = source->render.flatDepth;
  this->render.depthLayer = source->render.depthLayer;
  this->render.isLieOnGround = source->render.isLieOnGround;
  this->render.isSingleColor = source->render.isSingleColor;
  this->render.spriteAngle = source->render.spriteAngle;
  this->render.bodyPalette = 0;
  this->headPalette = source->headPalette;
  this->stateFlags = source->GetStateFlags();
  this->headPaletteName = PaletteNameOf(source);
  this->LoadEquipSprites(source->GetEquipSpriteNames());
  this->LoadEquipActions(source->GetEquipActionNames());
  this->imfName = source->imfName;
  this->guildId = source->GetGdid();
  this->render.accountId = source->render.accountId;
  this->motionY = 0.0f;
  this->processCount = 0;
  this->fadeStep = 0x10000000;
  this->render.bodyPalette = source->render.bodyPalette;
  this->objectName = source->objectName;
  this->modelReady = true;
  this->SetBodyCostume(source->GetBodyCostume(), 1);
  this->robe = 0;
  this->accessory = 0;
  this->accessory2 = 0;
  this->accessory3 = 0;
}

// OFFSET: 0x00DA28B0
// FUNCTION: fn_22377
void CNpc::UpdateMinimapMarker() {
  if (g_session.IsAllyActor(this->render.accountId, this->GetEffectiveJob(-1)) != 1) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  MinimapMarker* marker = mode->FindMinimapMarker(this->render.accountId);
  if (marker && marker->effectType != QTYPE_NONE) {
    if (this->attachedEffect && marker->effectType == this->minimapMarkerCell[0] && marker->questIconId == this->minimapMarkerCell[1]) {
      return;
    }
    if (this->attachedEffect) {
      this->attachedEffect->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->attachedEffect = nullptr;
      this->minimapMarkerCell[0] = QTYPE_NONE;
      this->minimapMarkerCell[1] = 0;
    }

    CMsgEffect* effect = mode->SpawnMsgEffect(
      (6 > marker->effectType ? MAKETYPE_QUEST_MARKER_0 : MAKETYPE_QUEST_MARKER_6 - 6) + marker->effectType,
      &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->attachedEffect = effect;
    this->minimapMarkerCell[0] = marker->effectType;
    this->minimapMarkerCell[1] = marker->questIconId;
    return;
  }

  if (this->attachedEffect) {
    this->attachedEffect->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
    this->attachedEffect = nullptr;
    this->minimapMarkerCell[0] = QTYPE_NONE;
    this->minimapMarkerCell[1] = 0;
  }
}

// OFFSET: 0x00DA3EE0
// FUNCTION: fn_50925
void CNpc::LaunchPeriodicEffect() {
  const int interval = this->xSize * 1000;
  if (timeGetTime() > this->effectTick + interval) {
    this->effectTick = timeGetTime();
    this->LaunchEffect(this->moveSpeed, vector3d(), 0.0f);
  }
}

// OFFSET: 0x00DA3CB0
// FUNCTION: fn_50926
void CNpc::UpdateSummonAlpha() {
  if (this->IsSummon()) {
    const int alpha = g_serviceOptions.Get(TT_HIDE_SUMMON_ON_OFF) ? 0x3A : this->render.colorChannels.alpha;
    this->SetColor(alpha, this->render.colorChannels.red, this->render.colorChannels.green, this->render.colorChannels.blue);
  }
}

// OFFSET: 0x00DA3360
// FUNCTION: fn_22404
bool CNpc::OnProcess() {
  if (!this->UpdateFadeOut()) {
    return false;
  }

  if (this->render.isSingleColor == true && timeGetTime() > this->render.started + 100) {
    this->render.overrideColor = 0xFFFF0000;
    this->render.isSingleColor = false;
  }

  bool result = true;
  switch (this->GetEffectiveJob(-1)) {
    case JT_WARPNPC:
    case JT_HIDDEN_WARP_NPC:
      break;
    case JT_HIDDEN_NPC:
      this->ProcessDamageMessages();
      this->UpdateGaugePositions();
      result = this->ProcessState();
      break;
    case JT_EFFECTLAUNCHER:
      this->LaunchPeriodicEffect();
      break;
    default:
      this->ProcessBodyState();
      this->UpdateStateEffects();
      this->ProcessDamageMessages();
      if (this->render.color != 0xFFFFFFFF) {
        this->ModifyArgb(8, 8, 8, 8);
      }
      this->UpdateGaugePositions();
      result = this->ProcessState();
      break;
  }

  if (this->objectType != NPC_PET_TYPE) {
    this->PlayFrameSounds();
  }

  if (g_session.IsHomunAid(this->render.accountId)) {
    if (this->homunAI) {
      if (this->homunAI->state) {
        this->homunAI->Process(this->render.accountId);
      } else {
        if (g_serviceOptions.Get(TT_HOMUN_USERAI_ON_OFF)) {
          WIN32_FIND_DATAA findData;
          HANDLE find = FindFirstFileA(".\\AI\\USER_AI", &findData);
          if (find == INVALID_HANDLE_VALUE) {
            CreateDirectoryA(".\\AI\\USER_AI", nullptr);
          }
          FindClose(find);
          CopyFileA(".\\AI\\AI.lua", ".\\AI\\USER_AI\\AI.lua", TRUE);
          this->homunAI->Load(".\\AI\\USER_AI\\AI.lua");
        } else {
          this->homunAI->Load(".\\AI\\AI.lua");
        }
        this->SendMsg(nullptr, AM_UPDATEGAGE, 0, 0, 0, 0, 0, 0);
      }
    } else {
      this->homunAI = new CMercenaryAI(0);
    }
  }

  if (g_session.IsMercenaryAid(this->render.accountId)) {
    if (this->merAI) {
      if (this->merAI->state) {
        this->merAI->Process(this->render.accountId);
      } else {
        if (g_serviceOptions.Get(TT_MER_USERAI_ON_OFF)) {
          WIN32_FIND_DATAA findData;
          HANDLE find = FindFirstFileA(".\\AI\\USER_AI", &findData);
          if (find == INVALID_HANDLE_VALUE) {
            CreateDirectoryA(".\\AI\\USER_AI", nullptr);
          }
          FindClose(find);
          CopyFileA(".\\AI\\AI_M.lua", ".\\AI\\USER_AI\\AI_M.lua", TRUE);
          this->merAI->Load(".\\AI\\USER_AI\\AI_M.lua");
        } else {
          this->merAI->Load(".\\AI\\AI_M.lua");
        }
        this->SendMsg(nullptr, AM_UPDATEGAGE, 0, 0, 0, 0, 0, 0);
      }
    } else {
      this->merAI = new CMercenaryAI(1);
    }
  }

  if (g_session.IsPetAid(this->render.accountId)) {
    this->SendMsg(nullptr, AM_UPDATEGAGE, 0, 0, 0, 0, 0, 0);
  }

  this->UpdateBubblePositions();

  if (g_session.homunAlive && g_session.homunEnemyGid == this->render.accountId) {
    this->SendMsg(nullptr, AM_MAKE_CURSOR_EFFECT, 0, 0, 0, 0, 0, 0);
  } else if (g_session.mercenaryAlive && g_session.mercenaryEnemyGid == this->render.accountId) {
    this->SendMsg(nullptr, AM_MAKE_CURSOR_EFFECT, 0, 0, 0, 0, 0, 0);
  } else {
    this->SendMsg(nullptr, AM_DELETE_CURSOR_EFFECT, 0, 0, 0, 0, 0, 0);
  }

  this->UpdateMinimapMarker();

  this->UpdateSummonAlpha();

  return result;
}

// OFFSET: 0x00DA3FD0
// FUNCTION: fn_22409
void CBlurPC::Render(int argument) {
  const float* matrix = reinterpret_cast<const float*>(argument);
  if (IsCloaking(this->stateFlags) || IsInvisible(this->stateFlags) || IsHiding(this->stateFlags)) {
    return;
  }

  rand();
  rand();
  rand();
  rand();

  if (this->render.visible) {
    if (g_serviceType == ServiceTaiwan && IsAdminAccount(this->render.accountId) && this->render.accountId != g_session.m_aid) {
      return;
    }

    if (this->render.state != ST_SIT && this->render.state != ST_DEAD) {
      this->DrawShadow(argument, this->render.scale);
    }
    if (this->render.enabled) {
      if (IsObfuscatedMessage(this->render.accountId)) {
        this->RenderOverlaySprite(matrix, 1);
        return;
      }

      if (this->renderWithoutLayer != 0) {
        this->DrawSprite(argument, false, 0.0f);
        return;
      }

      this->DrawLayers(matrix, 1, 2);
    } else {
      this->UpdateTlvertex(matrix);
    }
  } else {
    this->UpdateTlvertex(matrix);
  }
}

// OFFSET: 0x00DA42C0
// FUNCTION: fn_22413
void CHalluPC2::Render(int argument) {
  const float* matrix = reinterpret_cast<const float*>(argument);
  if (IsCloaking(this->stateFlags) || IsInvisible(this->stateFlags) || IsHiding(this->stateFlags)) {
    return;
  }

  rand();
  rand();
  rand();
  rand();

  if (this->render.visible) {
    if (this->render.enabled) {
      this->DrawLayers(matrix, 1, 1);
    } else {
      this->UpdateTlvertex(matrix);
    }
  } else {
    this->UpdateTlvertex(matrix);
  }
}

// OFFSET: 0x00DA4340
// FUNCTION: fn_22414
void CHalluPC::Render(int argument) {
  const float* matrix = reinterpret_cast<const float*>(argument);
  CWorld* scene = g_modeMgr.GetGameMode()->scene;
  if (scene) {
    CRenderObject* source = scene->GetGameActorByAidIncludeMe(this->render.accountId);
    if (source && 0 != (source->render.flags & 0x10)) {
      this->render.flags = 0x10;
      this->render.shrinkPhase = 45;
    }
  }

  if (IsCloaking(this->stateFlags) || IsInvisible(this->stateFlags) || IsHiding(this->stateFlags)) {
    return;
  }

  rand();
  rand();
  rand();
  rand();

  if (this->render.visible) {
    if (g_serviceType == ServiceTaiwan && IsAdminAccount(this->render.accountId) && this->render.accountId != g_session.m_aid) {
      return;
    }

    if (this->render.state != ST_SIT && this->render.state != ST_DEAD) {
      this->DrawShadow(argument, this->render.scale);
    }
    if (this->render.enabled) {
      if (IsObfuscatedMessage(this->render.accountId)) {
        this->RenderOverlaySprite(matrix, 1);
        return;
      }

      if (this->renderWithoutLayer != 0) {
        this->DrawSprite(argument, false, 0.0f);
        return;
      }

      this->DrawLayers(matrix, 1, 0);
    } else {
      this->UpdateTlvertex(matrix);
    }
  } else {
    this->UpdateTlvertex(matrix);
  }
}

// OFFSET: 0x00DA59B0
// FUNCTION: fn_22433
void CNpc::SetState(int state, bool) {
  if (state == -1) {
    return;
  }

  switch (this->GetEffectiveJob(-1)) {
    case JT_HIDDEN_NPC:
      this->xSize *= 2;
      this->ySize *= 2;
      break;
    case JT_EFFECTLAUNCHER:
      this->placement.position.y -= static_cast<float>(this->ySize * 5);
      break;
    case JT_WARPNPC: {
      if (this->ySize <= 10) {
        this->ySize = 10;
      }
      if (this->xSize <= 10) {
        this->xSize = 10;
      }
      this->boundsLeft = this->placement.position.x - static_cast<float>(this->xSize / 2);
      this->boundsTop = this->placement.position.z - static_cast<float>(this->ySize / 2);
      this->boundsRight = this->placement.position.x + static_cast<float>(this->xSize / 2);
      this->boundsBottom = this->placement.position.z + static_cast<float>(this->ySize / 2);
      if (this->appearanceInitialized == 0 && this->render.enabled) {
        this->appearanceInitialized = 1;
        this->LaunchEffect(EF_WARPZONE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case JT_HIDDEN_WARP_NPC:
      break;
    default: {
      bool isDisguised = false;
      CGameActor* actor = g_session.FindGameActor(this->render.accountId);
      if (actor && actor->objectType == NPC_DISGUISED_TYPE) {
        isDisguised = true;
      }
      if (g_session.IsAllyActor(this->render.accountId, this->GetEffectiveJob(-1)) == 1 && this->GetEffectiveJob(-1) != JT_MOB_TOMB &&
          !isDisguised) {
        this->SetAction(MONSTER_SPRITE_ACTION_STAND, 4, MT_LOOP);
        this->RegisterPos();
        break;
      }

      if (this->render.state == ST_DAMAGE) {
        this->placement.position.x = this->damageDest.x;
        this->placement.position.z = this->damageDest.z;
      }

      switch (state) {
        case ST_STAND:
          this->render.isLieOnGround = false;
          this->render.trackBounds = 1;
          this->SetAction(MONSTER_SPRITE_ACTION_STAND, 4, MT_LOOP);
          if (this->pkModeOrPetPerformance != PET_PERFORMANCE_NONE) {
            int emotion;
            int hungerLevel = g_session.GetPetHungryState(g_session.petHunger);
            switch (this->pkModeOrPetPerformance) {
              case PET_PERFORMANCE1:
                emotion = g_session.GetPetEmotionNumber(this->GetEffectiveJob(-1), 7, hungerLevel);
                this->SetAction(PET_SPRITE_ACTION_PERFORMANCE1, 4, MT_ONETIME);
                break;
              case PET_PERFORMANCE2:
                emotion = g_session.GetPetEmotionNumber(this->GetEffectiveJob(-1), 8, hungerLevel);
                this->SetAction(PET_SPRITE_ACTION_PERFORMANCE2, 4, MT_ONETIME);
                break;
              case PET_PERFORMANCE3:
                emotion = g_session.GetPetEmotionNumber(this->GetEffectiveJob(-1), 9, hungerLevel);
                this->SetAction(PET_SPRITE_ACTION_PERFORMANCE3, 4, MT_ONETIME);
                break;
              case PET_PERFORMANCE_S:
                emotion = g_session.GetPetEmotionNumber(this->GetEffectiveJob(-1), 5, hungerLevel);
                this->SetAction(PET_SPRITE_ACTION_PERFORMANCE_SPECIAL, 4, MT_ONETIME);
                break;
              default:
                this->SetAction(PET_SPRITE_ACTION_PERFORMANCE1, 4, MT_ONETIME);
                break;
            }
            if (this->render.accountId == g_session.petGid) {
              g_modeMgr.GetGameMode()->SendMsg(MM_PET_ACT, emotion, 0, 0, 0);
            }
            this->pkModeOrPetPerformance = PET_PERFORMANCE_NONE;
            this->render.isMotionFinished = false;
          } else {
            if (this->render.state != ST_STAND) {
              this->petEmotionStartTick = timeGetTime();
            }
            if (g_session.moveHomunEnemy) {
              g_session.homunEnemyX = 0;
              g_session.homunEnemyY = 0;
              g_session.moveHomunEnemy = 0;
            }
            if (g_session.moveMercenaryEnemy) {
              g_session.mercenaryEnemyX = 0;
              g_session.mercenaryEnemyY = 0;
              g_session.moveMercenaryEnemy = 0;
            }
          }
          this->RegisterPos();
          break;
        case ST_MOVE:
          if (this->bodyState != OPT1_STONE && this->bodyState != OPT1_FREEZE) {
            this->render.isMotionFreezed = false;
          }
          if (this->GetEffectiveJob(-1) >= JT_MER_ARCHER01 && this->GetEffectiveJob(-1) <= JT_MER_SWORDMAN10) {
            this->SetAction(SPRITE_ACTION_MOVE, 6, MT_LOOP);
          } else {
            this->SetAction(MONSTER_SPRITE_ACTION_MOVE, 4, MT_LOOP);
          }
          this->UnRegisterPos();
          break;
        case ST_SKILL:
          switch (this->objectType) {
            case NPC_MERSOL_TYPE:
              this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
              break;
            case NPC_HO_TYPE:
            case NPC_ELEMENTAL_TYPE:
            case NPC_ABR_TYPE:
            case NPC_BIONIC_TYPE:
              this->SetAction(MONSTER_SPRITE_ACTION_SKILL, 4, MT_ONETIME);
              break;
          }
          if (this->GetEffectiveJob(-1) >= JT_MER_ARCHER01 && this->GetEffectiveJob(-1) <= JT_MER_SWORDMAN10) {
            this->SetAction(SPRITE_ACTION_SKILL, 6, MT_ONETIME);
          }
          break;
        case ST_ATTACK:
          if (this->bodyState != OPT1_STONE && this->bodyState != OPT1_FREEZE) {
            this->render.isMotionFreezed = false;
          }
          if (this->objectType == NPC_HO_TYPE) {
            if (this->GetEffectiveJob(-1) == JT_MER_ELEANOR) {
              this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
            } else if (std::rand() % 2) {
              this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
            } else {
              this->SetAction(MONSTER_SPRITE_ACTION_ATTACK2, 4, MT_ONETIME);
            }
          } else if (this->GetEffectiveJob(-1) >= JT_MER_ARCHER01 && this->GetEffectiveJob(-1) <= JT_MER_SWORDMAN10) {
            this->SetAction(SPRITE_ACTION_ATTACK, 3, MT_ONETIME);
          } else {
            this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
          }
          this->attackMotion = static_cast<float>(this->GetAttackMotion());
          this->RegisterPos();
          this->LaunchAttackProjectile(this->hitTargetAid, this->render.speed * this->attackMotion);
          break;
        case ST_DAMAGE:
          if (this->render.frameSequenceActive != 0 || this->render.animationSequenceActive != 0 || this->render.timedSequenceActive != 0) {
            return;
          }
          if (this->GetEffectiveJob(-1) >= JT_MER_ARCHER01 && this->GetEffectiveJob(-1) <= JT_MER_SWORDMAN10) {
            this->SetAction(SPRITE_ACTION_DAMAGE, 5, MT_ONETIME);
            break;
          }
          if (this->render.previousAnimation < 40) {
            this->SetAction(MONSTER_SPRITE_ACTION_DAMAGE, 4, MT_ONETIME);
            this->RegisterPos();
            break;
          }
          this->ProcessMotion();
          return;
        case ST_DEAD:
          this->render.frameSequenceActive = 0;
          this->render.animationSequenceActive = 0;
          this->render.timedSequenceActive = 0;
          this->render.isMotionFreezed = false;
          if (this->bodyState == OPT1_FREEZE) {
            this->SendMsg(nullptr, AM_DELETE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
            this->SendMsg(nullptr, AM_MAKE_ICEBREAKE_FFECT, 0, 0, 0, 0, 0, 0);
          }
          this->render.isLieOnGround = true;
          this->render.isMotionFreezed = false;
          this->render.trackBounds = 0;
          if (this->GetEffectiveJob(-1) >= JT_MER_ARCHER01 && this->GetEffectiveJob(-1) <= JT_MER_SWORDMAN10) {
            this->SetAction(SPRITE_ACTION_DEAD, 4, MT_ONETIME);
            this->UnRegisterPos();
          } else {
            this->SetAction(MONSTER_SPRITE_ACTION_DEAD, 8, MT_ONETIME);
            this->UnRegisterPos();
          }
          break;
        case ST_SLEEP:
          if (this->bodyState == OPT1_FREEZE) {
            this->SendMsg(nullptr, AM_DELETE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
            this->SendMsg(nullptr, AM_MAKE_ICEBREAKE_FFECT, 0, 0, 0, 0, 0, 0);
          }
          this->render.isLieOnGround = false;
          this->render.isMotionFinished = true;
          this->render.isMotionFreezed = true;
          this->SetAction(MONSTER_SPRITE_ACTION_STAND, 8, MT_ONETIME);
          break;
      }
      break;
    }
  }

  this->render.previousAnimation = this->render.animation + this->Get8Dir(this->render.angle);
  this->render.state = state;
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00E19090
// FUNCTION: fn_23834
const char* CSession::GetStateName(int event) {
  switch (event) {
  case MONSTER_TALK_ATTACK:
    return "attack";
  case MONSTER_TALK_CAST_SKILL:
    return "castskill";
  case MONSTER_TALK_USE_SKILL:
    return "useskill";
  case MONSTER_TALK_SKILL_ATTACKED:
    return "skillattacked";
  case MONSTER_TALK_HP_50:
    return "hp50";
  case MONSTER_TALK_HP_25:
    return "hp25";
  case MONSTER_TALK_DEAD:
    return "dead";
  default:
    return nullptr;
  }
}

// OFFSET: 0x00E30A50
// FUNCTION: fn_24169
int CSession::DefaultRenderBackend() {
  const int value = this->m_hotkeyScript->GlobalInteger("RenderSystemDefault");
  int result = 0;
  if (value > 0) {
    result = value;
  }
  return result;
}
