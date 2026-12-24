#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/SpriteEffect.h"
#include "Render/Primitives/RenderQueues.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/World/World.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Cipher/XorBytes.h"

#include <cstdint>

namespace {

}

// OFFSET: 0x00B78840
// FUNCTION: fn_19194
CSpriteEffect::CSpriteEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00B788C0
// FUNCTION: fn_46249
CSpriteEffect::~CSpriteEffect() {
}

// INLINED
static void TransformToView(vector3d& result, const vector3d& v, const float* view) {
  const float y = v.y;
  const float x = v.x;
  const float z = v.z;

  result.x = y * view[3];
  result.x += x * view[0];
  result.x += z * view[6];
  result.x += view[9];
  result.y = y * view[4];
  result.y += x * view[1];
  result.y += z * view[7];
  result.y += view[10];
  result.z = y * view[5];
  result.z += x * view[2];
  result.z += z * view[8];
  result.z += view[11];
}

// INLINED
static void MatrixMult(vector3d& result, const vector3d& v, const float* m) {
  result.x = v.y * m[3];
  result.x += v.x * m[0];
  result.x += v.z * m[6];
  result.x += m[9];
  result.y = v.x * m[1];
  result.y += v.y * m[4];
  result.y += v.z * m[7];
  result.y += m[10];
  result.z = v.x * m[2];
  result.z += v.y * m[5];
  result.z += v.z * m[8];
  result.z += m[11];
}

// OFFSET: 0x00B789A0
// FUNCTION: fn_52021
void CSpriteEffect::SetScreenOffset(CSpriteParticle* particle, float offsetX, float offsetY) {
  if (FindRenderObject(this->actor)) {
    const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
    const float* inverse = g_modeMgr.GetGameMode()->camera->frame.inverse.values;
    vector3d position = this->positionVector;
    vector3d viewPosition;
    TransformToView(viewPosition, position, view);
    viewPosition.x += offsetX;
    viewPosition.y -= offsetY;
    MatrixMult(position, viewPosition, inverse);
    particle->position = position;
  }
}

// OFFSET: 0x00B78B00
// FUNCTION: fn_19196
void CSpriteEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B78B40
// FUNCTION: fn_19197
void CSpriteEffect::Open() {
  CSpriteParticle* particle = static_cast<CSpriteParticle*>(CreateSpriteParticle(&this->positionVector, 0x200));
  if (!particle) {
    return;
  }

  particle->effectId = this->id;
  int* indices = &particle->groupIndex;
  indices[1] = 1;
  indices[2] = 0;
  indices[0] = 1;
  this->SetupParticle(particle);
  particle->actorId = this->actor;
  this->particles.push_back(particle);
}

// OFFSET: 0x00B78BC0
// FUNCTION: fn_19198
void CSpriteEffect::SetupParticle(CSpriteParticle* particle) {
  if (!particle) {
    return;
  }

  particle->renderOptions |= 0x200;
  particle->frameDelay = 2.0f;
  particle->alpha = 255;
  this->effectLifetime = 100;

  switch (this->id) {
  case EF_GROUND_EXPLOSION:
    particle->SetSprite("이팩트\\m_ef03.spr");
    particle->SetAction("이팩트\\m_ef03.act");
    particle->frameDelay = 4.0f;
    particle->scale = 1.5f;
    break;
  case EF_BAKURETSU_HADOU:
    particle->SetSprite("이팩트\\bakuretsu_hadou\\bakuretsu_hadou.spr");
    particle->SetAction("이팩트\\bakuretsu_hadou\\bakuretsu_hadou.act");
    particle->renderOptions |= 0x200;
    particle->depthOffset = 0.0003f;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    particle->loopMode = MT_LOOP;
    particle->frameDelay = 8.0f;
    break;
  case EF_POPCORN:
    particle->SetSprite("이팩트\\EF_POPCORN\\EF_POPCORN.spr");
    particle->SetAction("이팩트\\EF_POPCORN\\EF_POPCORN.act");
    particle->loopMode = MT_ONETIME;
    particle->depthOffset = 0.0003f;
    particle->frameDelay = 8.0f;
    break;
  case EF_IMMUNE_PROPERTY_NOTHING:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_NOTHING.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_NOTHING.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_WATER:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_WATER.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_WATER.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_GROUND:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_GROUND.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_GROUND.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_FIRE:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_FIRE.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_FIRE.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_WIND:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_WIND.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_WIND.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_POISON:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_POISON.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_POISON.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_SAINT:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_SAINT.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_SAINT.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_DARKNESS:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_DARKNESS.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_DARKNESS.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_TELEKINESIS:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_TELEKINESIS.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_TELEKINESIS.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_IMMUNE_PROPERTY_UNDEAD:
    particle->SetSprite("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_UNDEAD.spr");
    particle->SetAction("이팩트\\EF_IMMUNE_PROPERTY\\EF_IMMUNE_PROPERTY_UNDEAD.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    break;
  case EF_RANDOM_OPT_YELLOW:
    particle->SetSprite("이팩트\\random_opt_spr\\yellow.spr");
    particle->SetAction("이팩트\\random_opt_spr\\yellow.act");
    particle->loopMode = MT_LOOP;
    particle->frameDelay = 4.0f;
    break;
  case EF_SUBJECT_AURA_1211:
  case EF_SUBJECT_AURA_1212:
  case EF_SUBJECT_AURA_1213:
    particle->SetSprite("이팩트\\subject_aura\\subject_aura.spr");
    particle->SetAction("이팩트\\subject_aura\\subject_aura.act");
    particle->frameDelay = 8.0f;
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.0003f;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    if (this->id == EF_SUBJECT_AURA_1212) {
      particle->animation = 0;
    } else if (this->id == EF_SUBJECT_AURA_1213) {
      particle->animation = 1;
    } else if (this->id == EF_SUBJECT_AURA_1211) {
      particle->animation = 2;
    }
    break;
  case EF_BOOK_OF_DIMENSION:
    particle->SetSprite("이팩트\\book_of_dimension\\book_of_dimension.spr");
    particle->SetAction("이팩트\\book_of_dimension\\book_of_dimension.act");
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_BOOK_OF_CREATINGSTAR:
    particle->SetSprite("이팩트\\book_of_creatingstar\\book_of_creatingstar.spr");
    particle->SetAction("이팩트\\book_of_creatingstar\\book_of_creatingstar.act");
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_CURSE_EXPLOSION:
    particle->SetSprite("이팩트\\curse_explosion\\curse_explosion.spr");
    particle->SetAction("이팩트\\curse_explosion\\curse_explosion.act");
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_SOUL_REAPER:
    particle->SetSprite("이팩트\\soul_reaper\\soul_reaper.spr");
    particle->SetAction("이팩트\\soul_reaper\\soul_reaper.act");
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_SOUL_SHADOW:
    particle->SetSprite("이팩트\\soul_shadow\\soul_shadow.spr");
    particle->SetAction("이팩트\\soul_shadow\\soul_shadow.act");
    particle->depthOffset = 0.0003f;
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_SOUL_FAIRY:
    particle->SetSprite("이팩트\\soul_fairy\\soul_fairy.spr");
    particle->SetAction("이팩트\\soul_fairy\\soul_fairy.act");
    particle->depthOffset = 0.0003f;
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_SOUL_FALCON:
    particle->SetSprite("이팩트\\soul_falcon\\soul_falcon.spr");
    particle->SetAction("이팩트\\soul_falcon\\soul_falcon.act");
    particle->depthOffset = 0.0003f;
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_SOUL_EXPLOSION:
    particle->SetSprite("이팩트\\soul_explosion\\soul_explosion.spr");
    particle->SetAction("이팩트\\soul_explosion\\soul_explosion.act");
    particle->depthOffset = 0.0003f;
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_ONETIME;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_VALKYRIE_WING:
    particle->SetSprite("이팩트\\valkyrie_wing\\valkyrie_wing.spr");
    particle->SetAction("이팩트\\valkyrie_wing\\valkyrie_wing.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.001f;
    particle->frameDelay = 6.0f;
    particle->flags = RSF_ALPHA | RSF_DEPTH_SORTED;
    break;
  case EF_C_AMDARAIS_EFFECT:
    particle->SetSprite("이팩트\\c_amdarais_effect.spr");
    particle->SetAction("이팩트\\c_amdarais_effect.act");
    particle->depthOffset = 0.0001f;
    particle->frameDelay = 6.0f;
    particle->loopMode = MT_LOOP;
    particle->flags = RSF_ALPHA;
    break;
  case EF_BLACKBUBBLE_SMALL:
    particle->SetSprite("이팩트\\black_bubble\\small\\blackbubble_small.spr");
    particle->SetAction("이팩트\\black_bubble\\small\\blackbubble_small.act");
    particle->depthOffset = 0.0001f;
    particle->frameDelay = 6.0f;
    particle->loopMode = MT_LOOP;
    particle->flags = RSF_ALPHA;
    break;
  case EF_BLACKBUBBLE_MIDIUM:
    particle->SetSprite("이팩트\\black_bubble\\midium\\blackbubble_midium.spr");
    particle->SetAction("이팩트\\black_bubble\\midium\\blackbubble_midium.act");
    particle->depthOffset = 0.0001f;
    particle->frameDelay = 6.0f;
    particle->loopMode = MT_LOOP;
    particle->flags = RSF_ALPHA;
    break;
  case EF_BLACKBUBBLE_LARGE:
    particle->SetSprite("이팩트\\black_bubble\\large\\blackbubble_large.spr");
    particle->SetAction("이팩트\\black_bubble\\large\\blackbubble_large.act");
    particle->depthOffset = 0.0001f;
    particle->frameDelay = 6.0f;
    particle->loopMode = MT_LOOP;
    particle->flags = RSF_ALPHA;
    break;
  case EF_SERPENT_SHADOW:
    particle->SetSprite("이팩트\\Serpent_Shadow\\Serpent_Shadow.spr");
    particle->SetAction("이팩트\\Serpent_Shadow\\Serpent_Shadow.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.001f;
    particle->frameDelay = 4.0f;
    particle->flags = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    break;
  case EF_VIOLEN_HIT:
    particle->SetSprite("몬스터\\violen_hit.spr");
    particle->SetAction("몬스터\\violen_hit.act");
    particle->loopMode = MT_ONETIME;
    particle->depthOffset = 0.001f;
    particle->frameDelay = 4.0f;
    break;
  case EF_C_AURA_OF_GHOST_S:
    particle->SetSprite("이팩트\\C_Aura_Of_Ghost_S\\C_Aura_Of_Ghost_S.spr");
    particle->SetAction("이팩트\\C_Aura_Of_Ghost_S\\C_Aura_Of_Ghost_S.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.001f;
    particle->frameDelay = 4.0f;
    break;
  case EF_C_GUIDE_OF_DEAD_TEXT:
    particle->SetSprite("이팩트\\C_Guide_Of_Dead_Text\\C_Guide_Of_Dead_Text.spr");
    particle->SetAction("이팩트\\C_Guide_Of_Dead_Text\\C_Guide_Of_Dead_Text.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.001f;
    particle->frameDelay = 12.0f;
    break;
  case EF_C_MEDJED_TEXT:
    particle->SetSprite("이팩트\\C_Medjed_Text\\C_Medjed_Text.spr");
    particle->SetAction("이팩트\\C_Medjed_Text\\C_Medjed_Text.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.001f;
    particle->frameDelay = 12.0f;
    break;
  case EF_ATQUE_POENITENTIA:
    particle->SetSprite("이팩트\\Atque_Poenitentia\\Atque_Poenitentia.spr");
    particle->SetAction("이팩트\\Atque_Poenitentia\\Atque_Poenitentia.act");
    particle->loopMode = MT_LOOP;
    particle->depthOffset = 0.001f;
    particle->frameDelay = 4.0f;
    particle->flags = RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_TOPMOST;
    break;
  case EF_PERM_FROST_OBLIVION:
    particle->SetSprite("이팩트\\Perm_Frost_Oblivion\\Perm_Frost_Oblivion.spr");
    particle->SetAction("이팩트\\Perm_Frost_Oblivion\\Perm_Frost_Oblivion.act");
    particle->depthOffset = 0.001f;
    particle->frameDelay = 4.0f;
    particle->loopMode = MT_LOOP;
    particle->flags = RSF_ALPHA;
    break;
  case EF_S_BEELZEBUB_WING:
    particle->SetSprite("이팩트\\S_Beelzebub_Wing\\S_Beelzebub_Wing.spr");
    particle->SetAction("이팩트\\S_Beelzebub_Wing\\S_Beelzebub_Wing.act");
    particle->flags = RSF_ALPHA;
    particle->depthOffset = 0.0015f;
    particle->loopMode = MT_LOOP;
    particle->frameDelay = 8.0f;
    break;
  case EF_C_2025ROSFESTA: {
    particle->SetSprite(OBFUSCATE_SOURCE_TEXT("이팩트\\C_2025RosFesta.spr", 0xDB27CB557D038759ULL));

    particle->SetAction(OBFUSCATE_SOURCE_TEXT("이팩트\\C_2025RosFesta.act", 0x51BB39B763BBBD8DULL));
    particle->depthOffset = 0.0015f;
    particle->flags = RSF_ALPHA;
    particle->loopMode = MT_LOOP;
    particle->frameDelay = 8.0f;
    break;
  }
  }
}

// OFFSET: 0x00B79C40
// FUNCTION: fn_19201
void CSpriteEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CSpriteParticle* particle = *it;
    if (particle->elapsedFrames > 0) {
      particle->Draw(1);
    }
  }
}

// INLINED
static __forceinline bool IsParticleActive(const CSpriteParticle* particle) {
  if (0.0f == particle->life) {
    return true;
  }
  return particle->life * 60.0f > static_cast<float>(particle->elapsedFrames);
}

// OFFSET: 0x00B79520
// FUNCTION: fn_19199
bool CSpriteEffect::IsAlive() {
  switch (this->id) {
  case EF_GROUND_EXPLOSION:
    return !this->IsFinished();
  case EF_RANDOM_OPT_YELLOW: {
    if (this->actor == 0) {
      return false;
    }

    if (!g_modeMgr.GetGameMode()) {
      return false;
    }

    CWorld* scene = g_modeMgr.GetGameMode()->scene;
    if (!scene) {
      return false;
    }

    if (scene->GetItemByAID(this->actor)) {
      return true;
    }

    return false;
  }
  case EF_BAKURETSU_HADOU:
  case EF_IMMUNE_PROPERTY_NOTHING:
  case EF_IMMUNE_PROPERTY_WATER:
  case EF_IMMUNE_PROPERTY_GROUND:
  case EF_IMMUNE_PROPERTY_FIRE:
  case EF_IMMUNE_PROPERTY_WIND:
  case EF_IMMUNE_PROPERTY_POISON:
  case EF_IMMUNE_PROPERTY_SAINT:
  case EF_IMMUNE_PROPERTY_DARKNESS:
  case EF_IMMUNE_PROPERTY_TELEKINESIS:
  case EF_IMMUNE_PROPERTY_UNDEAD:
  case EF_SUBJECT_AURA_1211:
  case EF_SUBJECT_AURA_1212:
  case EF_SUBJECT_AURA_1213:
  case EF_VALKYRIE_WING:
  case EF_C_AMDARAIS_EFFECT:
  case EF_BLACKBUBBLE_SMALL:
  case EF_BLACKBUBBLE_MIDIUM:
  case EF_BLACKBUBBLE_LARGE:
  case EF_SERPENT_SHADOW:
  case EF_C_AURA_OF_GHOST_S:
  case EF_ATQUE_POENITENTIA:
  case EF_PERM_FROST_OBLIVION:
  case EF_C_GUIDE_OF_DEAD_TEXT:
  case EF_C_MEDJED_TEXT:
  case EF_C_2025ROSFESTA:
  case EF_S_BEELZEBUB_WING:
    return this->ActorExists();
  }

  for (CSpriteParticle* particle : this->particles) {
    if (IsParticleActive(particle)) {
      return true;
    }
  }

  return false;
}

// INLINED
static void SetOffsetPosition(vector3d& position, const float* origin, const vector3d& offset) {
  position = vector3d{origin[0] + offset.x, origin[1] + offset.y, origin[2] + offset.z};
}

// OFFSET: 0x00B79780
// FUNCTION: fn_19200
void CSpriteEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CSpriteParticle* particle = *it;
    ++particle->elapsedFrames;

    switch (this->id) {
    case EF_BAKURETSU_HADOU: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      int height = 8;
      if (actor) {
        height = static_cast<int>(actor->GetNameOffset() + 8.0f);
      }

      const vector3d offset = {0.0f, -static_cast<float>(height), 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_POPCORN: {
      particle->position = vector3d{this->positionVector.x + 0.0f, this->positionVector.y - 10.0f, this->positionVector.z + 0.0f};
      break;
    }
    case EF_RANDOM_OPT_YELLOW: {
      particle->position = vector3d{this->positionVector.x + 0.0f, this->positionVector.y - 10.0f, this->positionVector.z + 0.0f};
      break;
    }
    case EF_IMMUNE_PROPERTY_NOTHING:
    case EF_IMMUNE_PROPERTY_WATER:
    case EF_IMMUNE_PROPERTY_GROUND:
    case EF_IMMUNE_PROPERTY_FIRE:
    case EF_IMMUNE_PROPERTY_WIND:
    case EF_IMMUNE_PROPERTY_POISON:
    case EF_IMMUNE_PROPERTY_SAINT:
    case EF_IMMUNE_PROPERTY_DARKNESS:
    case EF_IMMUNE_PROPERTY_TELEKINESIS:
    case EF_IMMUNE_PROPERTY_UNDEAD: {
      int height = 25;
      if (CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor))) {
        height = static_cast<int>(actor->GetNameOffset() + 25.0f);
      }

      const vector3d offset = {0.0f, -static_cast<float>(height), 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_SUBJECT_AURA_1211:
    case EF_SUBJECT_AURA_1212:
    case EF_SUBJECT_AURA_1213: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      if (!actor) {
        break;
      }

      const int height = static_cast<int>(actor->GetNameOffset() + 8.0f);
      const vector3d offset = {0.0f, static_cast<float>(-height), 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_VALKYRIE_WING: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      if (!actor) {
        break;
      }

      const int height = static_cast<int>(actor->GetNameOffset() + g_masterReachDistance);
      const vector3d offset = {0.0f, static_cast<float>(-height), 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_SERPENT_SHADOW:
    case EF_C_AURA_OF_GHOST_S: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      if (!actor) {
        break;
      }

      const int height = static_cast<int>(actor->GetNameOffset());
      const vector3d offset = {0.0f, static_cast<float>(-height), 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_C_GUIDE_OF_DEAD_TEXT: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      if (!actor) {
        break;
      }

      const vector3d offset = {0.0f, -actor->GetNameOffset(), 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_C_MEDJED_TEXT: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      if (!actor) {
        break;
      }

      const vector3d offset = {0.0f, -actor->GetNameOffset(), 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_ATQUE_POENITENTIA: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      if (!actor) {
        break;
      }

      const float height = actor->GetNameOffset();
      const float lift = height + (g_session.IsDoramJob(actor->GetEffectiveJob(-1)) ? 13.7f : 17.0f);
      const vector3d offset = {0.0f, -lift, 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_PERM_FROST_OBLIVION: {
      CGameActor* actor = static_cast<CGameActor*>(FindRenderObject(this->actor));
      if (!actor) {
        break;
      }

      const float lift = g_session.IsDoramJob(actor->GetEffectiveJob(-1)) ? 2.2f : 0.4f;
      const vector3d offset = {0.0f, -lift, 0.0f};
      SetOffsetPosition(particle->position, this->position, offset);
      break;
    }
    case EF_S_BEELZEBUB_WING:
      particle->applyActorExtentLift = {true, true};
      particle->screenOffsetY = -105.0f;
      particle->screenOffsetX = 0.0f;
      particle->position = this->positionVector;
      break;
    case EF_C_2025ROSFESTA:
      particle->applyActorExtentLift = {true, true};
      particle->screenOffsetY = 0.0f;
      particle->screenOffsetX = 0.0f;
      particle->position = this->positionVector;
      break;
    default:
      particle->position = this->positionVector;
      break;
    }
  }
}
