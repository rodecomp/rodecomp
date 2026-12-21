#include "Contents/Effects/Skills/ArrowEffect.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Effects/Primitives/EffectPrim.h"

#include "Client/Mode/ModeMgr.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Render/Projection/RenderProjection.h"

#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x00E4A1A0
// FUNCTION: fn_24250
CArrowEffect::CArrowEffect() : startPos({0.0f, 0.0f, 0.0f}), velocity({0.0f, 0.0f, 0.0f}), targetPos({0.0f, 0.0f, 0.0f}) {
  this->Reset();
}

// OFFSET: 0x00E4A850
// FUNCTION: fn_49388
// OFFSET: 0x00E4AB10
// FUNCTION: fn_24260
CArrowEffect::~CArrowEffect() = default;

// OFFSET: 0x00E4BA20
// FUNCTION: fn_24277
void CArrowEffect::Reset() {
  this->render.animation = 0;
  this->startPos = this->placement.position;
  this->startFrame = 0.0f;
  this->velocity.x = 0.0f;
  this->velocity.y = 0.0f;
  this->velocity.z = 0.0f;
  this->render.curMotion = 0;
  this->frameCount = 0;
}

// OFFSET: 0x00E4BE60
// FUNCTION: fn_24280
__declspec(safebuffers) bool CArrowEffect::OnProcess() {
  float frame = static_cast<float>(static_cast<double>(timeGetTime() - this->render.motionStartTime) / 24.0);
  if (this->startFrame > frame) {
    return true;
  }

  if (this->render.visible == 0) {
    this->render.visible = 1;

    vector3d target;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    if (this->targetAid != 0) {
      if (!this->GetTargetPos(this->targetAid, target)) {
        target = this->targetPos;
      }
    } else {
      target = this->targetPos;
    }

    target.y -= g_projectionDepthOffset;
    vector3d delta{target.x - this->placement.position.x, target.y - this->placement.position.y, target.z - this->placement.position.z};
    this->velocity.x = delta.x;
    this->velocity.y = delta.y;
    this->velocity.z = delta.z;
    this->velocity *= 0.125f;

    float distance = this->CalcDist(target.x, target.y, target.z);
    if (distance < 40.0f) {
      this->speedScale = 40.0f / distance;
      this->velocity *= this->speedScale;
    }

    this->Face(target.x, target.z);

    const vector3d direction{target.x - this->placement.position.x, target.y - this->placement.position.y, target.z - this->placement.position.z};
    float inverse = 1.0f / SquareRoot(direction.y * direction.y + direction.x * direction.x + direction.z * direction.z);
    this->placement.position.x += inverse * direction.x * 2.5f;
    this->placement.position.y += inverse * direction.y * 2.5f;
    this->placement.position.z += inverse * direction.z * 2.5f;
  }

  frame -= this->startFrame;
  ++this->frameCount;
  this->render.previousAnimation = this->render.animation;
  if (this->frameCount > 8) {
    ++this->render.curMotion;
    if (this->render.curMotion >= static_cast<int>(this->GetActRes()->FrameCount(this->render.previousAnimation))) {
      this->render.curMotion = static_cast<int>(this->GetActRes()->FrameCount(this->render.previousAnimation)) - 1;
    }
  }

  this->render.spriteAngle = this->GetDir(this->render.angle);
  g_modeMgr.GetGameMode();
  this->placement.position.x = frame * this->velocity.x + this->startPos.x;
  this->placement.position.y = frame * this->velocity.y + this->startPos.y;
  this->placement.position.z = frame * this->velocity.z + this->startPos.z;
  if (frame > 8.0f / this->speedScale) {
    return false;
  }

  return true;
}

// OFFSET: 0x00E50500
// FUNCTION: fn_24295
void CArrowEffect::SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) {
  if (message == AM_SETPOS) {
    const char* sprite;
    const char* action;
    switch (static_cast<std::int64_t>(static_cast<std::uint64_t>(e))) {
      case JT_PARASITE:
      case JT_G_PARASITE:
        action = "몬스터\\PARASITE_BULLET.act";
        sprite = "몬스터\\PARASITE_BULLET.spr";
        break;

      case JT_LIVE_PEACH_TREE:
      case JT_G_LIVE_PEACH_TREE:
        action = "몬스터\\PEACH_TREE_BULLET.act";
        sprite = "몬스터\\PEACH_TREE_BULLET.spr";
        break;

      case JT_EVIL_CLOUD_HERMIT:
      case JT_G_EVIL_CLOUD_HERMIT:
        action = "몬스터\\GINSENG_BULLET.act";
        sprite = "몬스터\\GINSENG_BULLET.spr";
        break;

      case JT_STONE_SHOOTER:
      case JT_ILL_STONE_SHOOTER:
        action = "몬스터\\STONE_SHOOTER_BULLET.act";
        sprite = "몬스터\\STONE_SHOOTER_BULLET.spr";
        break;

      case JT_WOOTAN_SHOOTER:
      case JT_ILL_WOOTAN_SHOOTER:
      case JT_G_ILL_WOOTAN_SHOOTER:
        action = "몬스터\\WOOTAN_SHOOTER_BULLET.act";
        sprite = "몬스터\\WOOTAN_SHOOTER_BULLET.spr";
        break;

      case JT_POTON_CANON:
        action = "몬스터\\CANON_BULLET.act";
        sprite = "몬스터\\CANON_BULLET.spr";
        break;

      case JT_POTON_CANON_1:
        action = "몬스터\\CANON_BULLET_1.act";
        sprite = "몬스터\\CANON_BULLET_1.spr";
        break;

      case JT_POTON_CANON_2:
        action = "몬스터\\CANON_BULLET_2.act";
        sprite = "몬스터\\CANON_BULLET_2.spr";
        break;

      case JT_POTON_CANON_3:
        action = "몬스터\\CANON_BULLET_3.act";
        sprite = "몬스터\\CANON_BULLET_3.spr";
        break;

      case JT_LADY_TANEE:
        action = "몬스터\\LADY_TANEE_BULLET.act";
        sprite = "몬스터\\LADY_TANEE_BULLET.spr";
        break;

      case JT_RAGGED_ZOMBIE:
        action = "몬스터\\RAGGED_ZOMBIE_BULLET.act";
        sprite = "몬스터\\RAGGED_ZOMBIE_BULLET.spr";
        break;

      case JT_PHYLLA:
        action = "몬스터\\LADY_TANEE_BULLET.act";
        sprite = "몬스터\\LADY_TANEE_BULLET.spr";
        break;

      case JT_PETAL:
        action = "몬스터\\PETAL_BULLET.act";
        sprite = "몬스터\\PETAL_BULLET.spr";
        break;

      case JT_MG_CORRUPTION_ROOT:
        action = "몬스터\\MG_CORRUPTION_ROOT_BULLET.act";
        sprite = "몬스터\\MG_CORRUPTION_ROOT_BULLET.spr";
        break;

      case JT_E_MD_NYAILO:
        action = "몬스터\\e_nyailo_ammo.act";
        sprite = "몬스터\\e_nyailo_ammo.spr";
        break;

      case JT_TRIBE_DORAM:
      case JT_DO_SUMMONER:
      case JT_DO_CART_SUMMONER:
      case JT_DO_SUMMONER_B:
      case JT_DO_CART_SUMMONER_B:
      case JT_SPIRIT_HANDLER:
      case JT_SPIRIT_HANDLER_RIDING:
        action = "몬스터\\su_soulattack.act";
        sprite = "몬스터\\su_soulattack.spr";
        break;

      case JT_MD_C_CORRUPTION_ROOT:
        action = "몬스터\\mg_corruption_root_bullet.act";
        sprite = "몬스터\\mg_corruption_root_bullet.spr";
        break;

      case JT_SUMMON_HELLTREE:
        action = "몬스터\\SUMMON_HELLTREE_FRUIT.act";
        sprite = "몬스터\\SUMMON_HELLTREE_FRUIT.spr";
        break;

      case JT_EP19_LIMACINA:
      case JT_G_EP19_LIMACINA:
        action = "몬스터\\EP19_LIMACINA_BULLET.act";
        sprite = "몬스터\\EP19_LIMACINA_BULLET.spr";
        break;

      case JT_EP20_MELIBE_ICESLUG:
        action = "몬스터\\phylla_bullet.act";
        sprite = "몬스터\\phylla_bullet.spr";
        break;

      case JT_EP20_RGAN_WARLOCK:
      case JT_G_EP20_RGAN_WARLOCK:
        action = "몬스터\\canon_bullet_3.act";
        sprite = "몬스터\\canon_bullet_3.spr";
        break;

      case JT_MD_PRI_RIGEL_AC:
      case JT_MD_PRI_RIGEL_ACS:
        action = "몬스터\\RIGEL_BULLET.act";
        sprite = "몬스터\\RIGEL_BULLET.spr";
        break;

      case JT_RAYDRIC_ARCHER_H:
      case JT_MD_C_RAYDRIC_ARCHER:
      case JT_MD_C_RAY_ARCHER_G:
        action = "몬스터\\skel_archer_arrow.act";
        sprite = "몬스터\\skel_archer_arrow.spr";
        break;

      default:
        action = "몬스터\\skel_archer_arrow.act";
        sprite = "몬스터\\skel_archer_arrow.spr";
        break;
    }

    this->SetSpriteName(sprite);
    this->SetActionName(action);
    this->speedScale = 1.0f;
    this->placement.position = *reinterpret_cast<const vector3d*>(static_cast<std::intptr_t>(b));
    this->placement.position.y -= 10.0f;
    this->startPos = this->placement.position;
    this->targetAid = static_cast<std::uint32_t>(c);
    this->render.visible = 0;
    this->GetTargetPos(static_cast<std::uint32_t>(c), this->targetPos);
    this->render.motionStartTime = timeGetTime();
  } else if (message == AM_SETPOS2) {
    this->SetSpriteName("몬스터\\skel_archer_arrow.spr");
    this->SetActionName("몬스터\\skel_archer_arrow.act");
    this->speedScale = 1.0f;
    this->placement.position = *reinterpret_cast<const vector3d*>(static_cast<std::intptr_t>(b));
    this->placement.position.y -= 10.0f;
    this->startPos = this->placement.position;
    this->targetPos = *reinterpret_cast<const vector3d*>(static_cast<std::intptr_t>(c));
    this->targetPos.y -= 10.0f;
    this->render.visible = 0;
    this->targetAid = 0;
    this->render.motionStartTime = timeGetTime();
  } else {
    this->CRenderObject::SendMsg(sender, message, b, c, d, e, 0, 0);
    return;
  }

  if (d != 0) {
    this->startFrame = *reinterpret_cast<const float*>(d);
  }
}
