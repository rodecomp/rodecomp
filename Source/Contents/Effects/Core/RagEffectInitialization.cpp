#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Core/RagEffectState.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Resource/Effects/EZeffectResource.h"
#include "Resource/ResourceMgr.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Render/Textures/TextureCache.h"
#include "Render/Projection/RenderProjection.h"

#include <algorithm>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// INLINED
static inline void PlayEffectWaveAt(const CRagEffect& effect, const char* name, float height) {
  const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
  g_soundMgr->PlayWave(name, effect.placement.position.x - player.x, height, effect.placement.position.z - player.z, 250, 40, 1.0f, 0);
}

// INLINED
static int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}

// INLINED
static int ClampedRandomAtZero(int range) {
  const int value = rand() % range;
  if (value < 0) {
    return 0;
  }
  return value;
}

// INLINED
static std::list<CGameObject*>& WorldObjects() {
  return g_modeMgr.GetGameMode()->scene->objects;
}

// INLINED
static inline void SendAfterimageColor(CGameObject& target, CRagEffect& sender, const vector3d& color) {
  const int red = static_cast<int>(color.x);
  const int green = static_cast<int>(color.y);
  const int blue = static_cast<int>(color.z);
  target.SendMsg(&sender, 0, red, green, blue, 0, 0, 0);
}

// INLINED
static void CopyVector(vector3d& to, const vector3d& from) {
  to = from;
}

// OFFSET: 0x00C1C2D0
// FUNCTION: fn_20074
void CRagEffect::Init(CAbleToMakeEffect* parent, int id, vector3d deltaPos) {
  this->type = id;
  this->parent = parent;
  this->placement.position = parent->placement.position;
  this->longitude = parent->render.angle;
  this->SetStateDuration(EffectLifetime(this->type));
  this->deltaPos = deltaPos;
  char name[64];
  std::sprintf(name, "");
  switch (this->type) {
  case EF_ANGELUS:
  case EF_WEWISH:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "jong_mini.str" : "Angelus.str");
    break;
  case EF_WINDHIT:
    std::sprintf(name, "WindHit%d.str", std::ranges::max(std::rand() % 3, 0) + 1);
    break;
  case EF_COIN:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "memor_min.str" : "Maemor.str");
    break;
  case EF_FIREWALL:
    std::sprintf(name, "Firewall%d.str", std::ranges::max(std::rand() % 2, 0) + 1);
    break;
  case EF_THUNDERSTORM:
    std::sprintf(name, "ThunderStorm.str");
    break;
  case EF_LIGHTBOLT:
    std::sprintf(name, "Lightning.str");
    break;
  case EF_SIGNUM:
    std::sprintf(name, "Cross.str");
    break;
  case EF_ARROWSHOT:
    std::sprintf(name, "ArrowShot.str");
    break;
  case EF_INVENOM:
    std::sprintf(name, "Invenom.str");
    break;
  case EF_CURE:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "cure_min.str" : "Cure.str");
    break;
  case EF_PROVOKE:
    std::sprintf(name, "Provoke.str");
    break;
  case EF_MVP:
    std::sprintf(name, "Mvp.str");
    break;
  case EF_SKIDTRAP:
    std::sprintf(name, "SkidTrap.str");
    break;
  case EF_GLORIA:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "gloria_min.str" : "Gloria.str");
    break;
  case EF_MAGNIFICAT:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "magnificat_min.str" : "Magnificat.str");
    break;
  case EF_RESURRECTION:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "resurrection_min.str" : "Resurrection.str");
    break;
  case EF_RECOVERY:
    std::sprintf(name, "Recovery.str");
    break;
  case EF_SANCTUARY:
    std::sprintf(name, "Sanctuary.str");
    break;
  case EF_IMPOSITIO:
    std::sprintf(name, "Impositio.str");
    break;
  case EF_LEXAETERNA:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "lexaeterna_min.str" : "LexAeterna.str");
    break;
  case EF_ASPERSIO:
    std::sprintf(name, "Aspersio.str");
    break;
  case EF_LEXDIVINA:
    std::sprintf(name, "LexDivina.str");
    break;
  case EF_SUFFRAGIUM:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "suffragium_min.str" : "Suffragium.str");
    break;
  case EF_STORMGUST:
    std::sprintf(name, "StormGust.str");
    break;
  case EF_LORD:
    std::sprintf(name, "Lord.str");
    break;
  case EF_BENEDICTIO:
    std::sprintf(name, "Benedictio.str");
    break;
  case EF_METEORSTORM:
    std::sprintf(name, "Meteor%d.str", std::ranges::max(std::rand() % 3, 0) + 1);
    break;
  case EF_QUAGMIRE:
    std::sprintf(name, "Quagmire.str");
    break;
  case EF_FIREPILLAR:
    std::sprintf(name, "FirePillar.str");
    break;
  case EF_FIREPILLARBOMB:
    std::sprintf(name, "FirePillarBomb.str");
    break;
  case EF_REPAIRWEAPON:
    std::sprintf(name, "RepairWeapon.str");
    break;
  case EF_CRASHEARTH:
    std::sprintf(name, "CrashEarth.str");
    break;
  case EF_PERFECTION:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "WeaponPerfection_min.str" : "WeaponPerfection.str");
    break;
  case EF_MAXPOWER:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "maximize_min.str" : "MaximizePower.str");
    break;
  case EF_BLASTMINEBOMB:
    std::sprintf(name, "BlastMine.str");
    break;
  case EF_CLAYMORE:
    std::sprintf(name, "Claymore.str");
    break;
  case EF_FREEZING:
    std::sprintf(name, "Freezing.str");
    break;
  case EF_SPRINGTRAP:
    std::sprintf(name, "Spring.str");
    break;
  case EF_BUBBLE:
    std::sprintf(name, "Bubble%d.str", std::ranges::max(std::rand() % 4, 0) + 1);
    break;
  case EF_GASPUSH:
    std::sprintf(name, "GasPush.str");
    break;
  case EF_KYRIE:
    std::sprintf(name, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0 ? "kyrie_min.str" : "Kyrie.str");
    break;
  case EF_MAGNUS:
    std::sprintf(name, "Magnus.str");
    break;
  case EF_VENOMDUST:
    std::sprintf(name, "VenomDust.str");
    break;
  case EF_POISONREACT:
    std::sprintf(name, "PoisonReact_1st.str");
    break;
  case EF_POISONREACT2:
    std::sprintf(name, "PoisonReact.str");
    break;
  case EF_AUTOCOUNTER:
    std::sprintf(name, "AutoCounter.str");
    break;
  case EF_SPLASHER:
    std::sprintf(name, "VenomSplasher.str");
    break;
  case EF_FREEZE:
    std::sprintf(name, "Freeze.str");
    break;
  case EF_FREEZED:
    std::sprintf(name, "Freezed.str");
    break;
  case EF_ICECRASH:
    std::sprintf(name, "IceCrash.str");
    break;
  case EF_SANDMAN:
    std::sprintf(name, "SandMan.str");
    break;
  case EF_PNEUMA:
    std::sprintf(name, "Pneuma%d.str", std::ranges::max(std::rand() % 3, 0) + 1);
    break;
  case EF_SONICBLOW2:
    std::sprintf(name, "SonicBlow.str");
    break;
  case EF_BRANDISHSPEAR:
    std::sprintf(name, "Brandish.str");
    break;
  case EF_BRANDISH2:
    std::sprintf(name, "Brandish2.str");
    break;
  case EF_SHOCKWAVE:
    std::sprintf(name, "ShockWave.str");
    break;
  case EF_SHOCKWAVEHIT:
    std::sprintf(name, "ShockWaveHit.str");
    break;
  case EF_EARTHHIT:
    std::sprintf(name, "EarthHit.str");
    break;
  case EF_PIERCESELF:
    std::sprintf(name, "Pierce.str");
    break;
  case EF_BOWLINGSELF:
    std::sprintf(name, "Bowling.str");
    break;
  case EF_SPEARSTABSELF:
    std::sprintf(name, "SpearStab.str");
    break;
  case EF_SPEARBMRSELF:
    std::sprintf(name, "SpearBoomerang.str");
    break;
  case EF_HOLYHIT:
    std::sprintf(name, "HolyHit.str");
    break;
  case EF_REFINEOK:
    std::sprintf(name, "bs_RefineSuccess.str");
    break;
  case EF_REFINEFAIL:
    std::sprintf(name, "bs_RefineFailed.str");
    break;
  case EF_PHARMACY_OK:
    std::sprintf(name, "p_success.str");
    break;
  case EF_PHARMACY_FAIL:
    std::sprintf(name, "p_failed.str");
    break;
  case EF_JOBCHANGE:
    std::sprintf(name, "JobChange.str");
    break;
  case EF_LVUP:
    std::sprintf(name, "LevelUP.str");
    break;
  case EF_GLASSWALL:
  case EF_GLASSWALL2:
    std::sprintf(name, "SafetyWall.str");
    break;
  case EF_TAMINGSUCCESS:
    std::sprintf(name, "TamingSuccess.str");
    break;
  case EF_TAMINGFAILED:
    std::sprintf(name, "TamingFailed.str");
    break;
  case EF_ENERGYCOAT:
    std::sprintf(name, "EnergyCoat.str");
    break;
  case EF_CARTREVOLUTION:
    std::sprintf(name, "CartRevolution.str");
    break;
  case EF_SUI_EXPLOSION:
    std::sprintf(name, "sui_explosion.str");
    break;
  case EF_MENTALBREAK:
    std::sprintf(name, "MentalBreak.str");
    break;
  case EF_MAGICALATTHIT:
    std::sprintf(name, "magical.str");
    break;
  case EF_SUICIDE:
    std::sprintf(name, "suicide.str");
    break;
  case EF_COMBOATTACK1:
    std::sprintf(name, "yunta_1.str");
    break;
  case EF_COMBOATTACK2:
    std::sprintf(name, "yunta_2.str");
    break;
  case EF_COMBOATTACK3:
    std::sprintf(name, "yunta_3.str");
    break;
  case EF_COMBOATTACK4:
    std::sprintf(name, "yunta_4.str");
    break;
  case EF_COMBOATTACK5:
    std::sprintf(name, "yunta_5.str");
    break;
  case EF_GUIDEDATTACK:
    std::sprintf(name, "homing.str");
    break;
  case EF_POISONATTACK:
    std::sprintf(name, "poison.str");
    break;
  case EF_SILENCEATTACK:
    std::sprintf(name, "silence.str");
    break;
  case EF_STUNATTACK:
    std::sprintf(name, "stun.str");
    break;
  case EF_SLEEPATTACK:
    std::sprintf(name, "sleep.str");
    break;
  case EF_STONECURSE:
  case EF_PETRIFYATTACK:
    std::sprintf(name, "StoneCurse.str");
    break;
  case EF_PONG:
    std::sprintf(name, "Pong%d.str", std::ranges::max(std::rand() % 3, 0) + 1);
    break;
  case EF_POTION1:
    std::sprintf(name, "빨간포션.str");
    break;
  case EF_POTION2:
    std::sprintf(name, "주홍포션.str");
    break;
  case EF_POTION3:
    std::sprintf(name, "노란포션.str");
    break;
  case EF_POTION4:
    std::sprintf(name, "하얀포션.str");
    break;
  case EF_POTION5:
    std::sprintf(name, "파란포션.str");
    break;
  case EF_POTION6:
    std::sprintf(name, "초록포션.str");
    break;
  case EF_POTION7:
    std::sprintf(name, "fruit.str");
    break;
  case EF_POTION8:
    std::sprintf(name, "fruit_.str");
    break;
  case EF_DEFFENDER:
    std::sprintf(name, "Deffender.str");
    break;
  case EF_KEEPING:
    std::sprintf(name, "Keeping.str");
    break;
  case EF_POTION_CON:
    std::sprintf(name, "집중.str");
    break;
  case EF_POTION_:
    std::sprintf(name, "각성.str");
    break;
  case EF_SPELLBREAKER:
    std::sprintf(name, "spell.str");
    break;
  case EF_DISPELL:
    std::sprintf(name, "디스펠.str");
    break;
  case EF_MAGICROD:
    std::sprintf(name, "매직로드.str");
    break;
  case EF_HOLYCROSS:
    std::sprintf(name, "holy_cross.str");
    break;
  case EF_CHAINCOMBO:
    std::sprintf(name, "연환.str");
    break;
  case EF_STEALCOIN:
    std::sprintf(name, "steal_coin.str");
    break;
  case EF_STRIPWEAPON:
    std::sprintf(name, "strip_weapon.str");
    break;
  case EF_STRIPSHIELD:
    std::sprintf(name, "strip_shield.str");
    break;
  case EF_STRIPARMOR:
    std::sprintf(name, "strip_armor.str");
    break;
  case EF_STRIPHELM:
    std::sprintf(name, "strip_helm.str");
    break;
  case EF_SHIELDCHARGE:
    std::sprintf(name, "shield_charge.str");
    break;
  case EF_DEVOTION:
    std::sprintf(name, "devotion.str");
    break;
  case EF_PROVIDENCE:
    std::sprintf(name, "providence.str");
    break;
  case EF_FLAMELAUNCHER:
    std::sprintf(name, "enc_fire.str");
    break;
  case EF_FROSTWEAPON:
    std::sprintf(name, "enc_ice.str");
    break;
  case EF_LIGHTNINGLOADER:
    std::sprintf(name, "enc_wind.str");
    break;
  case EF_SEISMICWEAPON:
    std::sprintf(name, "enc_earth.str");
    break;
  case EF_LOUD:
    std::sprintf(name, "loud.str");
    break;
  case EF_SLOWPOISON:
    std::sprintf(name, "slowp.str");
    break;
  case EF_JOBLVUP:
  case EF_JOBLVUP50:
    std::sprintf(name, "JobLvUP.str");
    break;
  case EF_ANGEL:
    std::sprintf(name, "angel.str");
    break;
  case EF_MAPAE:
    std::sprintf(name, "mapae.str");
    break;
  case EF_FIREHIT:
  case EF_FIREHIT2:
    std::sprintf(name, "FireHit%d.str", std::ranges::max(std::rand() % 3, 0) + 1);
    break;
  case EF_HFLIMOON1:
    std::sprintf(name, "moonlight_1.str");
    break;
  case EF_HFLIMOON2:
    std::sprintf(name, "moonlight_2.str");
    break;
  case EF_HFLIMOON3:
    std::sprintf(name, "moonlight_3.str");
    break;
  case EF_HO_UP:
    std::sprintf(name, "h_levelup.str");
    break;
  case EF_ASSUMPTIO2:
    std::sprintf(name, "asum.str");
    break;
  case EF_MELTDOWN:
    std::sprintf(name, "melt.str");
    break;
  case EF_MOCHI:
    std::sprintf(name, "찹쌀떡.str");
    break;
  case EF_CARTBOOST:
    std::sprintf(name, "cart.str");
    break;
  case EF_REJECTSWORD:
    std::sprintf(name, "sword.str");
    break;
  case EF_SOULBURN:
    std::sprintf(name, "소울번.str");
    break;
  case EF_SOULCHANGE:
    std::sprintf(name, "사람효과.str");
    break;
  case EF_TWOHANDQUICKEN:
  case EF_SPEARQUICKEN:
  case EF_LKCONCENTRATION:
    std::sprintf(name, "TwoHand.str");
    break;
  case EF_LAMADAN:
    std::sprintf(name, "ramadan.str");
    break;
  case EF_HAMIDEFENCE:
    std::sprintf(name, "defense.str");
    break;
  case EF_FOOD01:
    std::sprintf(name, "food_str.str");
    break;
  case EF_FOOD02:
    std::sprintf(name, "food_int.str");
    break;
  case EF_FOOD03:
    std::sprintf(name, "food_vit.str");
    break;
  case EF_FOOD04:
    std::sprintf(name, "food_agi.str");
    break;
  case EF_FOOD05:
    std::sprintf(name, "food_dex.str");
    break;
  case EF_FOOD06:
    std::sprintf(name, "food_luk.str");
    break;
  case EF_COOKING_OK:
    std::sprintf(name, "cook_suc.str");
    break;
  case EF_COOKING_FAIL:
    std::sprintf(name, "cook_fail.str");
    break;
  case EF_ITEMPOKJUK:
  case EF_HAPGYEOK:
    std::sprintf(name, "itempokjuk.str");
    break;
  case EF_BAKU:
    std::sprintf(name, "fire dragon.str");
    break;

  case EF_CRASHAXE:
    std::sprintf(name, "powerswing.str");
    break;
  case EF_CONCENTRATION:
  case EF_CONCENTRATION2:
    std::sprintf(name, "Concentration.str");
    break;
  case EF_POTION_BERSERK:
  case EF_POTION_BERSERK2:
    std::sprintf(name, "버서크.str");
    break;
  case EF_TRACKCASTING:
    std::sprintf(name, "트랙킹.str");
    break;
  case EF_BULLSEYE:
    std::sprintf(name, "불스아이.str");
    break;
  case EF_HYOUSYOURAKU:
    std::sprintf(name, "icy.str");
    break;
  case EF_BLEEDING:
    std::sprintf(name, "wideb.str");
    break;
  case EF_DRAGONFEAR:
  case EF_WIDECONFUSE:
    std::sprintf(name, "dfear.str");
    break;
  case EF_CRITICALWOUND:
    std::sprintf(name, "cwound.str");
    break;
  case EF_FLOWERLEAF:
    std::sprintf(name, "flower_leaf.str");
    break;
  case EF_ITEM315:
    std::sprintf(name, "mobile_ef02.str");
    break;
  case EF_ITEM316:
    std::sprintf(name, "mobile_ef01.str");
    break;
  case EF_ITEM317:
    std::sprintf(name, "mobile_ef03.str");
    break;
  case EF_STORM_MIN:
    std::sprintf(name, "storm_min.str");
    break;
  case EF_POK_JAP:
    std::sprintf(name, "pokjuk_jap.str");
    break;
  case EF_ADO_STR:
    std::sprintf(name, "ado.str");
    break;
  case EF_IGN_STR:
    std::sprintf(name, "이그니션브레이크.str");
    break;
  case EF_CRIMSON_STR:
    std::sprintf(name, "crimson_r.str");
    break;
  case EF_HELL_STR:
    std::sprintf(name, "hell_in.str");
    break;
  case EF_DHOWL_STR:
    std::sprintf(name, "dragon_h.str");
    break;
  case EF_CHAINL_STR:
    std::sprintf(name, "chainlight.str");
    break;
  case EF_AIMED_STR:
    std::sprintf(name, "aimed.str");
    break;
  case EF_ARROWSTORM_STR:
    std::sprintf(name, "arrowstorm.str");
    break;
  case EF_LAULAMUS_STR:
    std::sprintf(name, "laulamus.str");
    break;
  case EF_LAUAGNUS_STR:
    std::sprintf(name, "lauagnus.str");
    break;
  case EF_MILSHIELD_STR:
    std::sprintf(name, "mil_shield.str");
    break;
  case EF_ENERVATION:
    std::sprintf(name, "enervation.str");
    break;
  case EF_ENERVATION2:
    std::sprintf(name, "groomy.str");
    break;
  case EF_ENERVATION3:
    std::sprintf(name, "ignorance.str");
    break;
  case EF_ENERVATION4:
    std::sprintf(name, "laziness.str");
    break;
  case EF_ENERVATION5:
    std::sprintf(name, "unlucky.str");
    break;
  case EF_ENERVATION6:
    std::sprintf(name, "weakness.str");
    break;
  case EF_FIREWALL2:
    std::sprintf(name, "Firewall_per.str");
    break;
  case EF_SONIC_CLAW:
    std::sprintf(name, "sonic_claw.str");
    break;
  case EF_TINDER_BREAKER:
    std::sprintf(name, "tinder.str");
    break;
  case EF_MIDNIGHT_FRENZY:
    std::sprintf(name, "mid_frenzy.str");
    break;
  case EF_ERASER_CUTTER:
    std::sprintf(name, "eraser_cutter.str");
    break;
  case EF_LAVA_SLIDE:
    std::sprintf(name, "lava_slide.str");
    break;
  case EF_POISON_MIST:
    std::sprintf(name, "poison_mist.str");
    break;
  case EF_SHOCKWAVE2:
    std::sprintf(name, "hunter_shockwave_blue.str");
    break;
  case EF_VOLCANIC_ASH:
    std::sprintf(name, "vash00.str");
    break;
  case EF_2011RWC:
    std::sprintf(name, "rwc2011.str");
    break;
  case EF_2011RWC2:
    std::sprintf(name, "rwc2011_2.str");
    break;
  case EF_NO100_FIRECRACKER:
    std::sprintf(name, "100.str");
    break;
  case EF_RUN_MAKE_OK:
    std::sprintf(name, "rune_success.str");
    break;
  case EF_RUN_MAKE_FAILURE:
    std::sprintf(name, "rune_fail.str");
    break;
  case EF_MIRESULT_MAKE_OK:
    std::sprintf(name, "changematerial_su.str");
    break;
  case EF_MIRESULT_MAKE_FAIL:
    std::sprintf(name, "changematerial_fa.str");
    break;
  case EF_ALL_RAY_OF_PROTECTION:
    std::sprintf(name, "Guardian.str");
    break;
  case EF_VENOMFOG:
    std::sprintf(name, "bubble%d_1.str", std::ranges::max(std::rand() % 4, 0) + 1);
    break;
  case EF_DUSTSTORM:
    std::sprintf(name, "dust.str");
    this->loopLimit = 10;
    break;
  case EF_DANCE_BLADE_ATK:
    std::sprintf(name, "dancingblade.str");
    break;
  case EF_INVINCIBLEOFF2:
    std::sprintf(name, "INVINCIBLEOFF2.str");
    break;
  case EF_DEVIL:
  case EF_DEATHSUMMON:
    std::sprintf(name, "devil.str");
    break;
  case EF_GC_DARKCROW:
    std::sprintf(name, "gc_darkcrow.str");
    this->loopLimit = 9999;
    break;
  case EF_ALL_FULL_THROTTLE:
    std::sprintf(name, "all_full_throttle.str");
    break;
  case EF_SR_FLASHCOMBO:
    std::sprintf(name, "sr_flashcombo.str");
    break;
  case EF_RK_LUXANIMA:
    std::sprintf(name, "rk_luxanima.str");
    break;
  case EF_SO_ELEMENTAL_SHIELD:
    std::sprintf(name, "so_elemental_shield.str");
    break;
  case EF_AB_OFFERTORIUM:
    std::sprintf(name, "AB_OFFERTORIUM.str");
    break;
  case EF_AB_OFFERTORIUM_RING:
    std::sprintf(name, "AB_OFFERTORIUM_ring.str");
    this->loopLimit = 9999;
    break;
  case EF_WL_TELEKINESIS_INTENSE:
    std::sprintf(name, "WL_TELEKINESIS_INTENSE.str");
    this->loopLimit = 9999;
    break;
  case EF_GN_ILLUSIONDOPING:
    std::sprintf(name, "GN_ILLUSIONDOPING.str");
    break;
  case EF_NC_MAGMA_ERUPTION:
    std::sprintf(name, "NC_MAGMA_ERUPTION.str");
    this->loopLimit = 9999;
    break;
  case EF_NPC_CHILL:
    std::sprintf(name, "chill.str");
    this->loopLimit = 9999;
    break;
  default:
    break;
  }

  if (std::strlen(name) != 0) {
    this->LoadScene(name);
  }
}

// OFFSET: 0x00C1E4D0
// FUNCTION: fn_49241
void CRagEffect::LoadScene(const char* name) {
  this->resource = ResourceMgr::Instance().Load(name);

  if (this->resource) {
    this->resource->Lock();

    auto* resource = static_cast<CEZeffectRes*>(this->resource);
    this->resourceData = &resource->data;
    this->endLayer = this->resourceData->clipCount;

    if (this->resourceData->clips[0].frameCount == 0) {
      --this->endLayer;
    }
  }
}

// OFFSET: 0x00C67970
// FUNCTION: fn_20281
void CRagEffect::TeleportRings(const char* name, std::int16_t level) {
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  PlayEffectWaveAt(*this, "effect\\EF_Teleportation.wav", 0.0f);
  this->lastPrim = this->LaunchEffectPrim(PP_TELEPORTATION2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_SOFT_BLUE;

  int slot = 0;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = static_cast<float>(level * 60) + 100.0f;
  this->lastPrim->slots[slot].rotStart = 180;
  this->lastPrim->slots[slot].alphaB = 100;
  this->lastPrim->slots[slot].distance = 1.5f - static_cast<float>(level * 2);
  this->lastPrim->slots[slot].riseAngle = 90;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  slot = 1;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = static_cast<float>(level * 60) + 70.0f;
  this->lastPrim->slots[slot].rotStart = 270;
  this->lastPrim->slots[slot].alphaB = 80;
  this->lastPrim->slots[slot].distance = 3.0f - static_cast<float>(level * 2);
  this->lastPrim->slots[slot].riseAngle = 89;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  slot = 2;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = static_cast<float>(level * 60) + 40.0f;
  this->lastPrim->slots[slot].rotStart = 0;
  this->lastPrim->slots[slot].alphaB = 60;
  this->lastPrim->slots[slot].distance = 4.0f - static_cast<float>(level * 2);
  this->lastPrim->slots[slot].riseAngle = 88;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  slot = 3;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = static_cast<float>(level * 60) + 15.0f;
  this->lastPrim->slots[slot].rotStart = 90;
  this->lastPrim->slots[slot].alphaB = 40;
  this->lastPrim->slots[slot].distance = 5.0f - static_cast<float>(level * 2);
  this->lastPrim->slots[slot].riseAngle = 87;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 21; ++j) {
      this->lastPrim->slots[i].height[j] = 0.0f;
    }

    this->lastPrim->slots[i].flag1[0] = 0;
    this->lastPrim->slots[i].flag1[1] = static_cast<char>(this->lastPrim->slots[i].maxHeight);
  }
}

// OFFSET: 0x00C45B90
// FUNCTION: fn_20151
void CRagEffect::Bottom_Music(const char* name, char kind) {
  this->placement.position = this->parent->placement.position;
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_BOTTOM, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

  if (kind == 5) {
    const int pick = ClampedRandom(3);
    if (pick == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\레드젬스톤.bmp", 0, false, true, false);
    } else if (pick == 1) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\블루젬스톤.bmp", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\옐로우젬스톤.bmp", 0, false, true, false);
    }
  } else if (kind == 2) {
    const int pick = ClampedRandom(2);
    if (pick == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\melody_a.bmp", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\melody_b.bmp", 0, false, true, false);
    }
  } else if (kind == 8) {
    const int pick = ClampedRandom(8);
    if (pick == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_01.bmp", 0, false, true, false);
    } else if (pick == 1) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_02.bmp", 0, false, true, false);
    } else if (pick == 2) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_03.bmp", 0, false, true, false);
    } else if (pick == 3) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_04.bmp", 0, false, true, false);
    } else if (pick == 4) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_05.bmp", 0, false, true, false);
    } else if (pick == 5) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_06.bmp", 0, false, true, false);
    } else if (pick == 6) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_07.bmp", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\spell_08.bmp", 0, false, true, false);
    }
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  }

  this->lastPrim->size = 0.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;

  if (kind == 1) {
    this->lastPrim->slots[0].distance = 5.0f;
  } else if (kind == 4) {
    this->lastPrim->slots[0].distance = 15.0f;
  } else if (kind == 6) {
    this->lastPrim->slots[0].distance = 8.0f;
  } else if (kind == 9) {
    this->lastPrim->slots[0].distance = 1.5f;
  } else {
    this->lastPrim->slots[0].distance = 3.0f;
  }

  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 200;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBPre.y = this->placement.position.y - 6.0f;
  this->lastPrim->slots[0].rotStart = ClampedRandom(360);
  this->lastPrim->slots[0].fullDisplayAngle = 45;
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_REVERSED_BLUE;
  this->lastPrim->slots[0].height[7] = 0.0f;

  if (kind == 4) {
    this->lastPrim->slots[0].height[9] = 10.0f;
    return;
  }

  if (kind == 2) {
    this->lastPrim->slots[1].life = 1;
    this->lastPrim->slots[1].alphaB = 0;
    this->lastPrim->slots[2].life = 1;
    this->lastPrim->slots[2].alphaB = 0;
    this->lastPrim->slots[3].life = 1;
    this->lastPrim->slots[3].alphaB = 0;
    return;
  }

  if (kind == 3) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_MUTED_YELLOW;
    return;
  }

  if (kind == 5 || kind == 6) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_REVERSED_WHITE_ALPHA_BLEND;
  } else if (kind == 7) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_REVERSED_WHITE;
  } else if (kind == 9) {
    this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_SELECTED_TINT;
    this->lastPrim->slots[0].flag1[3] = FIELD_PANEL_TINT_WHITE_ADDITIVE;
  }
}

// OFFSET: 0x00C18090
// FUNCTION: fn_20062
void CRagEffect::StoneSpike() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt(*this, "effect\\wizard_earthspike.wav", 0.0f);
  g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
  this->duration += 50;

  for (int z = -10; z < 15; z += 5) {
    for (int x = -10; x < 15; x += 5) {
      this->lastPrim = this->LaunchEffectPrim(PP_3DQUADHORN, vector3d{0.0f, 0.0f, 0.0f});
      this->lastPrim->duration = ClampedRandom(30) + this->duration - 10;
      this->lastPrim->pattern = 1;
      this->lastPrim->pattern |= 2u;
      const int heading = ClampedRandom(360);
      rand();
      ClientSine(heading);
      ClientCosine(heading);
      const int heightRand = ClampedRandom(60);
      this->lastPrim->deltaPos2 = {static_cast<float>(x), 10.0f, static_cast<float>(z)};
      this->lastPrim->size = static_cast<float>(ClampedRandom(50) + 300) / 100.0f;
      this->lastPrim->heightSize = static_cast<float>(heightRand + 1) / 10.0f + 9.0f;
      this->lastPrim->longitude = static_cast<float>(ClampedRandom(360));
      this->lastPrim->latitude = static_cast<float>(ClampedRandom(20) + 80);
      this->lastPrim->transform.MakeXRotation(GetRadian(static_cast<int>(this->lastPrim->latitude)));
      this->lastPrim->transform.AppendYRotation(GetRadian(static_cast<int>(this->lastPrim->longitude)));
      CEffectPrim& stone = *this->lastPrim;
      stone.rotTransform = stone.transform;
      this->lastPrim->changeSpeedY = -1.0f;
      this->lastPrim->changeAccelY = -0.01f;
      this->lastPrim->speed = 1.0f;
      this->lastPrim->accel = 0.01f;
      this->lastPrim->changePoint = 11;
      this->lastPrim->changeSpeed = -1.2f;
      this->lastPrim->changeAccel = 0.0f;
      this->lastPrim->chCnt = 14;
      this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\stone.bmp", 0, false, true, false);
    }
  }
}

// OFFSET: 0x00C60240
// FUNCTION: fn_20243
void CRagEffect::TexturedMagicRing(char type) {
  int i;
  if (this->stateCnt == 0) {
    g_modeMgr.GetGameMode();
    this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];

    if (type == 3) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_red.tga", 0, false, true, false);
      this->lastPrim->size = TEI_RECT_ROSE_PINK;
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_violet.tga", 0, false, true, false);
      this->lastPrim->size = TEI_RECT_SOFT_BLUE;
    }

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 80.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 7.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    if (type == 1) {
      this->lastPrim->slots[slot].alphaT = -1;
    } else {
      this->lastPrim->slots[slot].alphaT = 1400;
    }
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 3;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 80.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 5.5f;
    this->lastPrim->slots[slot].riseAngle = 90;
    if (type == 1) {
      this->lastPrim->slots[slot].alphaT = -1;
    } else {
      this->lastPrim->slots[slot].alphaT = 1400;
    }
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 3;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 360;
    this->lastPrim->slots[slot].maxHeight = 80.0f;
    this->lastPrim->slots[slot].rotStart = static_cast<std::int16_t>(ClampedRandomAtZero(360));
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 4.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    if (type == 1) {
      this->lastPrim->slots[slot].alphaT = -1;
    } else {
      this->lastPrim->slots[slot].alphaT = 1400;
    }
    this->lastPrim->slots[slot].vecBNow.y = 0.0f;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 0.0f;
      this->lastPrim->slots[slot].flag1[i] = 3;
    }

    this->lastPrim->slots[3].life = 0;
  }

  if (this->stateCnt == 2) {
    this->lastPrim = this->LaunchEffectPrim(PP_WIND, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\cloud11.tga", 0, false, true, false);
    if (type == 3) {
      this->lastPrim->size = TEI_RECT_ROSE_PINK;
    } else {
      this->lastPrim->size = TEI_RECT_SOFT_BLUE;
    }

    int slot = 0;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].maxHeight = 2.5f;
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 13.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 3;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 1;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].maxHeight = 5.0f;
    this->lastPrim->slots[slot].rotStart = 90;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].distance = 11.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 3;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 2;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].maxHeight = 7.5f;
    this->lastPrim->slots[slot].rotStart = 180;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].alphaT = 3;
    this->lastPrim->slots[slot].distance = 9.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }

    slot = 3;
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].fullDisplayAngle = 30;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].maxHeight = 10.0f;
    this->lastPrim->slots[slot].rotStart = 270;
    this->lastPrim->slots[slot].distance = 8.0f;
    this->lastPrim->slots[slot].riseAngle = 90;
    this->lastPrim->slots[slot].alphaT = 3;
    for (i = 0; i < 21; ++i) {
      this->lastPrim->slots[slot].height[i] = 1.5f;
      this->lastPrim->slots[slot].flag1[i] = 0;
    }
  }
}

// OFFSET: 0x00C50220
// FUNCTION: fn_20184
void CRagEffect::TeleportSpiral(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position.x = parent.placement.position.x;
  this->placement.position.y = parent.placement.position.y;
  this->placement.position.z = parent.placement.position.z;

  if (this->stateCnt != 0) {
    return;
  }

  PlayEffectWaveAt(*this, "effect\\EF_Teleportation.wav", 0.0f);

  this->lastPrim = this->LaunchEffectPrim(PP_HEAL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_SOFT_BLUE;

  int slot = 3;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 20.0f;
  this->lastPrim->slots[slot].rotStart = 0;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 2.4f;
  this->lastPrim->slots[slot].riseAngle = 84;
  this->lastPrim->slots[slot].alphaT = 60;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }

  slot = 2;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 45.0f;
  this->lastPrim->slots[slot].rotStart = 90;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 2.2f;
  this->lastPrim->slots[slot].riseAngle = 86;
  this->lastPrim->slots[slot].alphaT = 60;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }

  slot = 1;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 70.0f;
  this->lastPrim->slots[slot].rotStart = 180;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 2.0f;
  this->lastPrim->slots[slot].riseAngle = 88;
  this->lastPrim->slots[slot].alphaT = 60;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }

  slot = 0;
  this->lastPrim->slots[slot].life = 1;
  this->lastPrim->slots[slot].process = 0;
  this->lastPrim->slots[slot].fullDisplayAngle = 360;
  this->lastPrim->slots[slot].maxHeight = 180.0f;
  this->lastPrim->slots[slot].rotStart = 270;
  this->lastPrim->slots[slot].alphaB = 0;
  this->lastPrim->slots[slot].distance = 1.8f;
  this->lastPrim->slots[slot].riseAngle = 90;
  this->lastPrim->slots[slot].alphaT = 58;
  this->lastPrim->slots[slot].vecBNow.y = 0.0f;

  for (int height = 0; height < 21; ++height) {
    this->lastPrim->slots[slot].height[height] = 0.0f;
    this->lastPrim->slots[slot].flag1[height] = 0;
  }
}



// OFFSET: 0x00C73480
// FUNCTION: fn_20326
bool CRagEffect::ShieldCharge() {
  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C65300
// FUNCTION: fn_20267
bool CRagEffect::ProcessEZ2STRC65300() {
  return this->ProcessEZ2STR(0.0f, 0.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C5EFA0
// FUNCTION: fn_20241
void CRagEffect::Fireworks() {
  if (this->stateCnt == 300) {
    g_soundMgr->PlayWave("effect\\폭죽.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  if (this->stateCnt > 2300) {
    this->stateCnt = 299;
  }
}

// OFFSET: 0x00C410A0
// FUNCTION: fn_20133
void CRagEffect::AttackEnergy2(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0 && this->stateCnt != 4) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ATTACKENERGY2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_SOFT_BLUE;

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = 8.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].distance = 8.0f;
    this->lastPrim->slots[index].fullDisplayAngle = 360;
    this->lastPrim->slots[index].height[0] = 10.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 45);
    this->lastPrim->slots[index].height[1] = static_cast<float>(index * 22);
  }
}

// OFFSET: 0x00C36530
// FUNCTION: fn_20092
void CRagEffect::PotionPillar(float heightSpeed, int duration) {
  this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = duration;
  this->lastPrim->outerSize = 4.5f;
  this->lastPrim->innerSize = 4.5f;
  this->lastPrim->heightSize = 10.0f;
  this->lastPrim->heightSpeed = heightSpeed;
  this->lastPrim->heightAccel = 0.01f;
  this->lastPrim->alpha = 0.0f;
  this->lastPrim->maxAlpha = 90.0f;
  this->lastPrim->alphaSpeed = this->lastPrim->maxAlpha / 20.0f;
  this->lastPrim->fadeOutCnt = this->lastPrim->duration - 10;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\alpha_down.tga", 0, false, true, false);
}

// OFFSET: 0x00C52370
// FUNCTION: fn_20193
void CRagEffect::GROUNDSAMPLE() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_GROUNDSAMPLE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_target.tga", 0, false, true, false);
    this->lastPrim->slots[0].life = 0;
    this->lastPrim->slots[1].life = 0;
    this->lastPrim->slots[2].life = 0;
    this->lastPrim->slots[3].life = 0;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].rotStart = 0;
  }
}

// OFFSET: 0x00C475C0
// FUNCTION: fn_20157
void CRagEffect::CALLZONE(const char* name) {
  if (this->stateCnt == 100) {
    CopyVector(this->placement.position, this->parent->placement.position);
    this->lastPrim = this->LaunchEffectPrim(PP_CALLZONE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 1;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->placement.position.y -= 10.0f;
    this->lastPrim->slots[0].life = 0;
    this->lastPrim->slots[1].life = 0;
    this->lastPrim->slots[2].life = 0;
    this->lastPrim->slots[3].life = 0;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].process = 0;
    this->lastPrim->slots[0].distance = 8.0f;
    this->lastPrim->slots[0].alphaB = 0;
    this->lastPrim->slots[0].fullDisplayAngle = 360;
  }
}

// OFFSET: 0x00C59490
// FUNCTION: fn_20212
bool CRagEffect::JobLvUp50_2(short angle) {
  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_SLASH1, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_blue.tga", 0, false, true, false);
  this->lastPrim->size = 4.0f;

  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;
    this->lastPrim->slots[i].maxHeight = 1.5f;
    this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(i * 90 + angle);
    this->lastPrim->slots[i].alphaB = 0;
    this->lastPrim->slots[i].distance = 2.0f;
    this->lastPrim->slots[i].height[0] = 1.0f;
    this->lastPrim->slots[i].flag1[0] = 0;
  }

  return true;
}

// OFFSET: 0x00C592E0
// FUNCTION: fn_20211
bool CRagEffect::JobLvUp50(int angle) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 5) {
    this->lastPrim = this->LaunchEffectPrim(PP_SLASH1, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_green.tga", 0, false, true, false);
    this->lastPrim->size = 9.0f;

    for (int i = 0; i < 4; ++i) {
      this->lastPrim->slots[i].life = 1;
      this->lastPrim->slots[i].process = 0;
      this->lastPrim->slots[i].maxHeight = 2.0f;
      this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(i * 90 + angle);
      this->lastPrim->slots[i].alphaB = 0;
      this->lastPrim->slots[i].distance = 2.0f;
      this->lastPrim->slots[i].height[0] = 1.0f;
      this->lastPrim->slots[i].flag1[0] = 0;
    }
  }

  if (angle == 0) {
    if (!this->ProcessEZ2STR(0.0f, -80.0f, 0.0f)) {
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00C5CA50
// FUNCTION: fn_20229
void CRagEffect::Map_Pika(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DAURA, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = 0;
    this->lastPrim->renderFlag |= RSF_ALPHA;
    this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->size = 4.0f;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[1].life = 1;
    this->lastPrim->slots[2].life = 0;
    this->lastPrim->slots[3].life = 0;
    this->lastPrim->slots[0].distance = 46.0f;
    this->lastPrim->slots[1].distance = 46.0f;
    this->lastPrim->slots[0].riseAngle = 0;
    this->lastPrim->slots[1].riseAngle = 180;
    this->lastPrim->slots[0].alphaB = 25;
    this->lastPrim->slots[1].alphaB = 25;
    this->lastPrim->slots[0].height[0] = -1.0f;
    this->lastPrim->slots[1].height[0] = -1.0f;
  }
}

// OFFSET: 0x00C5D390
// FUNCTION: fn_20233
void CRagEffect::POISON(char flag) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 99999998) {
    this->stateCnt = 0;
    this->duration = 99999999;
  } else if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_POISON, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag |= 0x200u;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  if (flag == 0) {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\poison_f.bmp", 0, false, true, false);
  } else {
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);
  }
  this->placement.position.y -= 9.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 30.0f;
  this->lastPrim->slots[0].maxHeight = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].flag1[10] = flag;
}

// OFFSET: 0x00C61A80
// FUNCTION: fn_20248
void CRagEffect::Rainbow(const char* name, int unused) {
  if (this->stateCnt == 0) {
    const CView* camera = g_modeMgr.GetGameMode()->camera;
    CopyVector(this->placement.position, this->parent->placement.position);
    this->lastPrim = this->LaunchEffectPrim(PP_RAINBOW, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 1;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
    this->lastPrim->slots[0].alphaT = static_cast<std::int16_t>(camera->camera.yaw);
    this->lastPrim->slots[0].alphaT = static_cast<std::int16_t>(360 - this->lastPrim->slots[0].alphaT);
    this->lastPrim->slots[0].life = 0;
    this->lastPrim->slots[1].life = 0;
    this->lastPrim->slots[2].life = 0;
    this->lastPrim->slots[3].life = 0;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].process = 0;
    this->lastPrim->slots[0].alphaB = 0;
    this->lastPrim->slots[0].distance = 50.0f;
    this->lastPrim->slots[0].fullDisplayAngle = 180;
    this->lastPrim->slots[0].rotStart = 0;
    this->lastPrim->slots[0].riseAngle = this->lastPrim->slots[0].alphaT;
  }
}

// OFFSET: 0x00C423D0
// FUNCTION: fn_20138
void CRagEffect::BLIND(char flag) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_BLIND, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->renderFlag |= 0x200u;
    this->lastPrim->duration = this->duration;
    this->lastPrim->totalTexture = 2;
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    this->lastPrim->textures[0] = g_texMgr.Load("effect\\fullb.tga", 0, false, true, false);
    this->lastPrim->textures[1] = g_texMgr.Load("effect\\white02.bmp", 0, false, true, false);
    this->placement.position.y -= 9.0f;
    this->lastPrim->slots[0].life = 0;
    this->lastPrim->slots[1].life = 0;
    this->lastPrim->slots[2].life = 0;
    this->lastPrim->slots[3].life = 0;
    this->lastPrim->slots[0].life = 1;
    this->lastPrim->slots[0].process = 0;

    if (flag == 0) {
      this->lastPrim->slots[0].distance = 65.0f;
      this->lastPrim->slots[0].flag1[0] = 0;
    } else {
      this->lastPrim->slots[0].distance = 140.0f - static_cast<float>(flag * 10);
      this->lastPrim->slots[0].flag1[0] = 1;
    }

    this->lastPrim->slots[0].alphaB = 0;
  }
}

// OFFSET: 0x00C14FE0
// FUNCTION: fn_20048
void CRagEffect::RingStack(char white) {
  if (this->stateCnt != 0) {
    return;
  }

  for (int i = 0; i < 3; ++i) {
    this->lastPrim = this->LaunchEffectPrim(PP_3DCYLINDER, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;
    this->lastPrim->longSpeed = -3.0f;
    this->lastPrim->outerSize = static_cast<float>(i + 4);
    this->lastPrim->innerSize = static_cast<float>(i + 1 + 1.5);
    this->lastPrim->heightSize = static_cast<float>((6 - 2 * i) * (4 - i) + 1) + 2.5f;
    this->lastPrim->rollSpeed = -0.5f;
    this->lastPrim->alpha = static_cast<float>(this->stateCnt * -7 + 240);
    this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
    if (white == 0) {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\magic_red.tga", 0, false, true, false);
    } else {
      this->lastPrim->textures[0] = g_texMgr.Load("effect\\ring_white.tga", 0, false, true, false);
    }
  }
}

// OFFSET: 0x00C41280
// FUNCTION: fn_20134
void CRagEffect::TexturedBurst(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_ATTACKENERGY, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_ICE_WHITE_CROPPED;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].maxHeight = 8.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].distance = 8.0f;
    this->lastPrim->slots[index].fullDisplayAngle = 360;
    this->lastPrim->slots[index].height[0] = 20.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(index * 45);
  }
}

// OFFSET: 0x00C515A0
// FUNCTION: fn_20188
void CRagEffect::TexturedRise(const char* name, char large) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FOOT, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  if (large == 1) {
    this->lastPrim->size = 100.0f;
  } else {
    this->lastPrim->size = 0.0f;
  }
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].process = 0;
  if (large == 1) {
    this->lastPrim->slots[0].distance = 6.0f;
  } else {
    this->lastPrim->slots[0].distance = 5.0f;
  }
  this->lastPrim->slots[0].riseAngle = 0;
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(this->deltaPos.x);
  this->lastPrim->slots[0].alphaB = 150;
  this->lastPrim->slots[0].height[0] = -0.2f;
}

// OFFSET: 0x00C70F10
// FUNCTION: fn_20317
void CRagEffect::TexturedSpiral(const char* name, int, int) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt > 2) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FAN_SLICE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = 100.0f;
    this->lastPrim->slots[index].alphaB = 255;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>((this->stateCnt * 4 + index) * 30);
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].height[0] = -5.0f;
  }
}

// OFFSET: 0x00C45050
// FUNCTION: fn_20147
void CRagEffect::TexturedSpin(const char* name) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_HERMODE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 5.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].distance = 1.6f;
  this->lastPrim->slots[0].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].height[0] = -12.0f;
  this->lastPrim->slots[0].flag1[0] = static_cast<char>(ClampedRandom(31));
}

// OFFSET: 0x00C70980
// FUNCTION: fn_20314
void CRagEffect::TexturedSpiralSmall(const char* name, int, int) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt > 2) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FAN_WEDGE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int slot;
  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 0;
  }

  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].distance = 50.0f;
    this->lastPrim->slots[slot].alphaB = 255;
    this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>((this->stateCnt * 4 + slot) * 30);
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].height[0] = -5.0f;
    this->lastPrim->slots[slot].height[1] = 0.0f;
  }
}

// OFFSET: 0x00C70B50
// FUNCTION: fn_20315
void CRagEffect::TexturedSpiralTall(const char* name, int, int) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt > 2) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_FRAME_SCROLL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int slot;
  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 0;
  }

  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].distance = 100.0f;
    this->lastPrim->slots[slot].maxHeight = 15.0f;
    this->lastPrim->slots[slot].alphaB = 255;
    this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>((this->stateCnt * 4 + slot) * 30);
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].height[0] = -5.0f;
    this->lastPrim->slots[slot].height[1] = 0.0f;
  }
}

// OFFSET: 0x00C70D30
// FUNCTION: fn_20316
void CRagEffect::TexturedSpiralFade(const char* name, int, int) {
  const vector3d& origin = this->parent->placement.position;
  this->placement.position = origin;

  if (this->stateCnt > 2) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CURVED_FAN_TRAIL, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int slot;
  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 0;
  }

  for (slot = 0; slot < 4; ++slot) {
    this->lastPrim->slots[slot].life = 1;
    this->lastPrim->slots[slot].process = 0;
    this->lastPrim->slots[slot].distance = 0.0f;
    this->lastPrim->slots[slot].height[10] = 0.0f;
    this->lastPrim->slots[slot].maxHeight = 15.0f;
    this->lastPrim->slots[slot].alphaB = 0;
    this->lastPrim->slots[slot].riseAngle = static_cast<std::int16_t>((this->stateCnt * 4 + slot) * 30);
    this->lastPrim->slots[slot].rotStart = 0;
    this->lastPrim->slots[slot].height[0] = -5.0f;
    this->lastPrim->slots[slot].height[1] = 0.0f;
  }
}

// OFFSET: 0x00C672B0
// FUNCTION: fn_20278
void CRagEffect::TexturedScatter(const char* name, char flag) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TEIHIT1, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->placement.position.y -= 9.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = -10 - ClampedRandom(25);
    this->lastPrim->slots[index].distance = -10.0f;
    this->lastPrim->slots[index].height[0] = 3.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].height[1] = 0.7f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].flag1[0] = flag;
    this->lastPrim->slots[index].flag1[1] = 24;
  }
}

// OFFSET: 0x00C67780
// FUNCTION: fn_20280
void CRagEffect::TexturedScatterLow(const char* name, char flag) {
  if (this->stateCnt != 0) {
    return;
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_TEIHIT1, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->placement.position.y -= 9.0f;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = -20 - ClampedRandom(10);
    this->lastPrim->slots[index].distance = -10.0f;
    this->lastPrim->slots[index].height[0] = 2.0f;
    this->lastPrim->slots[index].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
    this->lastPrim->slots[index].height[1] = 1.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].flag1[0] = flag;
    this->lastPrim->slots[index].flag1[1] = 16;
  }
}

// OFFSET: 0x00C6E6F0
// FUNCTION: fn_20303
void CRagEffect::TexturedDualSpin(const char* first, const char* second, int) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GROUND_SQUARE_BLEND, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 2;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(first, 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load(second, 0, false, true, false);
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[0].process = 0;

  const float distance = this->param[0];
  if (distance < 5.0f) {
    this->lastPrim->slots[0].distance = 20.0f;
  } else {
    this->lastPrim->slots[0].distance = distance;
  }

  const float rotation = this->param[1];
  this->lastPrim->slots[0].rotStart = static_cast<std::int16_t>(rotation < 0.0f || rotation >= 360.0f ? 45 : static_cast<int>(rotation));
  this->lastPrim->slots[0].riseAngle = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].height[0] = -2.0f;
  this->lastPrim->slots[0].height[1] = 0.0f;
}

// OFFSET: 0x00C65330
// FUNCTION: fn_20268
void CRagEffect::PurpleSlash(int angle) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SOULBREAKER2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\purpleslash.tga", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  const int offset = ClampedRandom(6);

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = index - 28 - offset;
    this->lastPrim->slots[index].distance = 20.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].vecBNow.x = this->placement.position.x;
    this->lastPrim->slots[index].vecBNow.z = this->placement.position.z;
    this->lastPrim->slots[index].vecBNow.y = static_cast<float>(ClampedRandom(5)) + (this->placement.position.y - 10.0f);
    this->lastPrim->slots[index].rotStart = angle;
    this->lastPrim->slots[index].height[1] = 0.8f;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = 0;
  }
}

// OFFSET: 0x00C647D0
// FUNCTION: fn_20262
void CRagEffect::TexturedPair(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_SAINTWING, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 4.0f;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 10.0f;
  this->lastPrim->slots[0].distance = 2.0f;
  this->lastPrim->slots[0].height[0] = -8.0f;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].fullDisplayAngle = 0;
  this->lastPrim->slots[0].alphaB = 200;
  this->lastPrim->slots[0].riseAngle = 0;
  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[1].maxHeight = 10.0f;
  this->lastPrim->slots[1].distance = 2.0f;
  this->lastPrim->slots[1].height[0] = -8.0f;
  this->lastPrim->slots[1].rotStart = 0;
  this->lastPrim->slots[1].fullDisplayAngle = 0;
  this->lastPrim->slots[1].alphaB = 200;
  this->lastPrim->slots[1].riseAngle = 0;
}

// OFFSET: 0x00C3FBD0
// FUNCTION: fn_20122
void CRagEffect::WaterBall() {
  switch (this->stateCnt) {
  case 0:
    PlayEffectWaveAt(*this, "effect\\wizard_waterball_chulung.wav", 0.0f);
    break;
  }

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_3DTEXTURE, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->pattern = 0x40;
  this->lastPrim->pattern |= 0x100;
  this->lastPrim->renderFlag |= RSF_ADDITIVE;
  this->lastPrim->repeatAnim = 1;
  this->lastPrim->widthSize = 3.5f;
  this->lastPrim->heightSize = 3.5f;
  this->lastPrim->speed3d.y = -(25.0f / static_cast<float>(this->lastPrim->duration));
  this->lastPrim->deltaPos2.y = -5.0f;
  this->lastPrim->animSpeed = 5;
  this->lastPrim->totalTexture = 3;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\water_out_a.bmp", 0, false, true, false);
  this->lastPrim->textures[1] = g_texMgr.Load("effect\\water_out_b.bmp", 0, false, true, false);
  this->lastPrim->textures[2] = g_texMgr.Load("effect\\water_out_c.bmp", 0, false, true, false);
}

// OFFSET: 0x00C47740
// FUNCTION: fn_20158
void CRagEffect::SlashFan(std::int16_t reverse) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 40) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_CHEMICAL2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag |= RSF_NO_DEPTH;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\slash01.tga", 0, false, true, false);
  this->placement.position.y -= 9.0f;
  for (int i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].distance = 100.0f;
    this->lastPrim->slots[index].maxHeight = 1.0f;
    if (reverse == 0) {
      this->lastPrim->slots[index].height[0] = -15.0f - static_cast<float>(index) * 2.5f;
    } else {
      this->lastPrim->slots[index].height[0] = static_cast<float>(index) * 2.5f + 15.0f;
    }
    this->lastPrim->Get_Angle(
      this->deltaPos.x - this->placement.position.x, this->deltaPos.z - this->placement.position.z, &this->lastPrim->slots[index].riseAngle
    );

    if (this->lastPrim->slots[index].riseAngle >= 360) {
      this->lastPrim->slots[index].riseAngle -= 360;
    }

    this->lastPrim->slots[index].alphaB = 0;
  }
}

// OFFSET: 0x00C48C90
// FUNCTION: fn_20164
void CRagEffect::TexturedBeams(const char* name, char flag) {
  if (this->stateCnt != 0) {
    return;
  }

  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;
  this->lastPrim = this->LaunchEffectPrim(PP_BOBBING, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int index;
  for (index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 0;
  }

  for (index = 0; index < 3; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = 0;
    this->lastPrim->slots[index].alphaB = 30;
    this->lastPrim->slots[index].distance = 0.0f;
    this->lastPrim->slots[index].maxHeight = static_cast<float>(index) * 0.5f + 3.0f;
    this->lastPrim->slots[index].height[0] = this->lastPrim->slots[index].maxHeight;
    this->lastPrim->slots[index].rotStart = static_cast<std::int16_t>(index * 25);
    this->lastPrim->slots[index].vecTNow = this->placement.position;
    this->deltaPos = this->placement.position;
    this->deltaPos.y -= 40.0f;
    this->lastPrim->slots[index].vecTPre = this->deltaPos;
    this->lastPrim->slots[index].flag1[0] = flag;
  }
}

// OFFSET: 0x00C44940
// FUNCTION: fn_20144
void CRagEffect::SaintWing(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_RISING_FAN2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->totalTexture = 1;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 0;
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  for (int ec = 0; ec < 1; ++ec) {
    this->lastPrim->slots[ec].life = 1;
    this->lastPrim->slots[ec].process = 0;
    this->lastPrim->slots[ec].distance = 24.0f;
    this->lastPrim->slots[ec].alphaB = 0;
    this->lastPrim->slots[ec].height[0] = 0.0f;
    this->lastPrim->slots[ec].flag1[0] = 0;
    this->lastPrim->slots[ec].flag1[4] = 1;
    for (int i = 0; i < 20; ++i) {
      this->lastPrim->slots[ec].height[i + 1] = 0.0f;
    }
  }
}

// OFFSET: 0x00C50E30
// FUNCTION: fn_20186
void CRagEffect::FirstAid() {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
  g_soundMgr->PlayWave(
    "_heal_effect.wav", this->placement.position.x - player->placement.position.x, 150.0f, this->placement.position.z - player->placement.position.z, 250, 40,
    1.0f, 0
  );

  this->lastPrim = this->LaunchEffectPrim(PP_FIRSTAID, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\pikapika2.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 10.0f;
  this->lastPrim->slots[0].height[8] = 0.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].vecBNow.x = this->placement.position.x;
  this->lastPrim->slots[0].vecBNow.z = this->placement.position.z;
  this->lastPrim->slots[0].vecBNow.y = this->placement.position.y - 12.0f;
  this->lastPrim->slots[0].height[6] = 0.02f;
  this->lastPrim->slots[0].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_PALE_BLUE;
  this->lastPrim->slots[0].height[8] = static_cast<float>(ClampedRandom(360));
  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 0;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C5D0B0
// FUNCTION: fn_20232
void CRagEffect::ThunderSparks() {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_PARTICLE_UP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\thunder_center.bmp", 0, false, true, false);
  this->lastPrim->size = 0.0f;
  CRenderObject& primRender = *this->lastPrim;
  primRender.placement.position = this->placement.position;

  for (int index = 0; index < 4; ++index) {
    this->lastPrim->slots[index].life = 1;
    this->lastPrim->slots[index].process = ClampedRandom(10) - 10;
    this->lastPrim->slots[index].distance = static_cast<float>(ClampedRandom(16)) * 0.03f + 0.1f;
    this->lastPrim->slots[index].height[8] = 0.0f;
    this->lastPrim->slots[index].alphaB = 0;
    this->lastPrim->slots[index].vecBNow.x = (static_cast<float>(ClampedRandom(9)) + this->placement.position.x) - 4.0f;
    this->lastPrim->slots[index].vecBNow.z = (static_cast<float>(ClampedRandom(9)) + this->placement.position.z) - 4.0f;
    this->lastPrim->slots[index].vecBNow.y = this->placement.position.y;
    this->lastPrim->slots[index].rotStart = 0;
    this->lastPrim->slots[index].height[1] = static_cast<float>(ClampedRandom(10)) * 0.01f;
    this->lastPrim->slots[index].height[2] = static_cast<float>(ClampedRandom(40)) * 0.01f + 0.2f;
    this->lastPrim->slots[index].fullDisplayAngle = 0;
    this->lastPrim->slots[index].flag1[0] = 0;
    this->lastPrim->slots[index].flag1[1] = 0;
    this->lastPrim->slots[index].flag1[2] = FIELD_PANEL_PALE_YELLOW;
    this->lastPrim->slots[index].height[7] = 0.0f;
  }
}

// OFFSET: 0x00C74BD0
// FUNCTION: fn_20335
void CRagEffect::TexturedTwinSpin(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_TWIN_SPIN, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= RSF_ALPHA;
  this->lastPrim->renderFlag |= RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  if (kind == 1) {
    this->lastPrim->size = 15.0f;
  } else if (kind == 2) {
    this->lastPrim->size = 17.0f;
  } else if (kind == 3) {
    this->lastPrim->size = 18.0f;
  } else {
    this->lastPrim->size = 4.0f;
  }

  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
  float& distance = this->lastPrim->slots[0].distance;
  if (kind == 3) {
    distance = 24.0f;
  } else {
    distance = 15.0f;
  }
  this->lastPrim->slots[1].distance = this->lastPrim->slots[0].distance;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[1].process = 0;
  this->lastPrim->slots[0].riseAngle = 0;
  this->lastPrim->slots[1].riseAngle = 180;
  this->lastPrim->slots[0].alphaB = 200;
  this->lastPrim->slots[1].alphaB = 200;
  this->lastPrim->slots[0].height[0] = -1.0f;
  this->lastPrim->slots[1].height[0] = -1.0f;
}

// OFFSET: 0x00C77B80
// FUNCTION: fn_20347
void CRagEffect::DigitalSpace(int effectId) {
  if (this->parent) {
    const CRenderObject& parent = *this->parent;
    this->placement.position = parent.placement.position;
  }

  if (this->stateCnt == 0) {
    this->lastPrim = this->LaunchEffectPrim(PP_GROUND_SPRITE, vector3d{0.0f, 0.0f, 0.0f});
    this->lastPrim->duration = this->duration;

    if (effectId == EF_SOUL_REAPER_COLLECT) {
      this->lastPrim->SetSpriteName("이팩트\\digital_space\\digital_space.spr");
      this->lastPrim->SetActionName("이팩트\\digital_space\\digital_space.act");
      this->lastPrim->render.previousAnimation = 0;
      this->lastPrim->repeatAnim = 1;
      this->lastPrim->animSpeed = 8;
      this->lastPrim->renderFlag = RSF_ALPHA | RSF_TOPMOST | RSF_NO_DEPTH;
      this->lastPrim->pattern |= 0x200;
    }
  }

  if (this->parent && this->lastPrim) {
    this->lastPrim->spriteLift = this->parent->hover.offset;
  }

  if (this->parent && this->lastPrim) {
    this->lastPrim->alpha = static_cast<float>(this->parent->hover.translucentOther[0] ? 70 : 255);
  }

  if (this->stateCnt == this->duration - 1) {
    this->stateCnt = 0;
    this->lastPrim->stateCnt = 0;
  }
}

// OFFSET: 0x00C79CD0
// FUNCTION: fn_20354
void CRagEffect::TexturedQuadSpiral(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_GI_2, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = TEI_RECT_WHITE_ALPHA_BLEND;

  for (long long i = 0; i < 4; ++i) {
    this->lastPrim->slots[static_cast<int>(i)].life = 1;
    this->lastPrim->slots[static_cast<int>(i)].process = 0;
    this->lastPrim->slots[static_cast<int>(i)].fullDisplayAngle = 360;
    this->lastPrim->slots[static_cast<int>(i)].maxHeight = 25.0f;
    this->lastPrim->slots[static_cast<int>(i)].riseAngle = 80;
    this->lastPrim->slots[static_cast<int>(i)].rotStart = static_cast<std::int16_t>(i * 90);
    this->lastPrim->slots[static_cast<int>(i)].alphaB = 0;
    this->lastPrim->slots[static_cast<int>(i)].alphaT = 5;
    this->lastPrim->slots[static_cast<int>(i)].distance = static_cast<float>(i) + 1.0f;
    this->lastPrim->slots[static_cast<int>(i)].vecBNow.y = 0.0f;
    this->lastPrim->accel = 99.0f;
    for (long long j = 0; j < 21; ++j) {
      this->lastPrim->slots[static_cast<int>(i)].height[j] = 0.0f;
      this->lastPrim->slots[static_cast<int>(i)].flag1[j] = 0;
    }
  }
}

// OFFSET: 0x00C708F0
// FUNCTION: fn_20313
void CRagEffect::AssassinCloakingClear() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt(*this, "effect\\assasin_cloaking.wav", 0.0f);
  }

  this->parent->SetColor(50, 0, 0, 0);
  this->render.shadowVisible = 0;
}

// OFFSET: 0x00C68AF0
// FUNCTION: fn_20285
void CRagEffect::NotifyGameMode(char value) {
  if (this->stateCnt == 0) {
    g_modeMgr.currentMode->SendMsg(MM_SONG_TALK, value, 0, 0, 0);
  }
}

// OFFSET: 0x00C0F1C0
// FUNCTION: fn_20029
bool CRagEffect::Concentration() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt(*this, "effect\\ac_concentration.wav", 0.0f);
  }

  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C0F470
// FUNCTION: fn_20030
bool CRagEffect::FirePillarBomb() {
  if (this->stateCnt == 30) {
    PlayEffectWaveAt(*this, "effect\\wizard_fire_pillar_b.wav", 0.0f);
  }

  if (this->stateCnt == 35) {
    g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
  }

  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C3E6C0
// FUNCTION: fn_20117
bool CRagEffect::TwoHandQuicken() {
  if (this->stateCnt == 0) {
    this->duration = 9999;
    PlayEffectWaveAt(*this, "effect\\knight_twohandquicken.wav", 0.0f);
  }

  return this->ProcessEZ2STR(0.0f, -80.0f, 0.0f) ? true : false;
}

// OFFSET: 0x00C5B8B0
// FUNCTION: fn_20222
void CRagEffect::SageMagicRod() {
  if (this->stateCnt == 0) {
    const CRenderObject& parent = *this->parent;
    this->placement.position = parent.placement.position;
    PlayEffectWaveAt(*this, "effect\\sage_magic rod.wav", 0.0f);
  }
}

// OFFSET: 0x00C0E790
// FUNCTION: fn_20026
void CRagEffect::AssassinCloaking() {
  if (this->stateCnt == 0) {
    PlayEffectWaveAt(*this, "effect\\assasin_cloaking.wav", 0.0f);
  }

  this->parent->SetColor(50, -1, -1, -1);
  this->render.shadowVisible = 0;
}

// OFFSET: 0x00C457B0
// FUNCTION: fn_20150
void CRagEffect::TexturedPulseKind(const char* name, char kind) {
  const CRenderObject& parent = *this->parent;
  this->placement.position = parent.placement.position;

  if (this->stateCnt != 0) {
    return;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_RECT_UP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = 0;
  this->lastPrim->renderFlag |= 1u;
  this->lastPrim->renderFlag |= 5u;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);
  this->lastPrim->size = 1.0f;
  int type = kind;
  for (int ec = 0; ec < 1; ++ec) {
    this->lastPrim->slots[ec].life = 1;
    this->lastPrim->slots[ec].process = 0;
    this->lastPrim->slots[ec].fullDisplayAngle = static_cast<std::int16_t>(ClampedRandom(360));

    if (kind == 0) {
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) != 0) {
        this->lastPrim->slots[ec].maxHeight = g_projectionDepthOffset;
      } else {
        this->lastPrim->slots[ec].maxHeight = g_effectHoverBaseAlpha;
      }
    } else if (kind == 1) {
      this->lastPrim->slots[ec].maxHeight = 16.0f;
    } else if (kind == 2) {
      this->lastPrim->slots[ec].maxHeight = 32.0f;
    } else if (kind == 3) {
      this->lastPrim->slots[ec].maxHeight = 16.0f;
    } else if (kind == 4) {
      this->lastPrim->slots[ec].maxHeight = 16.0f;
    }
    this->lastPrim->slots[ec].rotStart = 0;
    if (kind == 0) {
      this->lastPrim->slots[ec].alphaB = 30;
      this->lastPrim->slots[ec].alphaT = 864;
    } else if (kind == 1) {
      this->lastPrim->slots[ec].alphaB = 120;
      this->lastPrim->slots[ec].alphaT = 1880;
    } else if (kind == 2) {
      this->lastPrim->slots[ec].alphaB = 30;
      this->lastPrim->slots[ec].alphaT = 29999;
    } else if (kind == 4) {
      this->lastPrim->slots[ec].alphaB = 120;
      this->lastPrim->slots[ec].alphaT = 1880;
    }
    if (kind == 0) {
      this->lastPrim->slots[ec].height[0] = 5.0f;
      this->lastPrim->slots[ec].height[1] = 5.0f;
      this->lastPrim->slots[ec].height[2] = 0.0f;
      this->lastPrim->slots[ec].height[3] = static_cast<float>(type);
    } else if (kind == 4) {
      this->lastPrim->slots[ec].height[0] = 2.5f;
      this->lastPrim->slots[ec].height[1] = 2.5f;
      this->lastPrim->slots[ec].height[2] = 0.0f;
      this->lastPrim->slots[ec].height[3] = static_cast<float>(type);
      this->lastPrim->slots[ec].height[4] = static_cast<float>(ClampedRandom(50));
    } else {
      this->lastPrim->slots[ec].height[0] = 2.5f;
      this->lastPrim->slots[ec].height[1] = 2.5f;
      this->lastPrim->slots[ec].height[2] = 0.0f;
      this->lastPrim->slots[ec].height[3] = static_cast<float>(type);
    }
    this->lastPrim->slots[ec].height[5] = 0.0f;
    this->lastPrim->slots[ec].height[6] = 0.0f;
  }

  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C4AD80
// FUNCTION: fn_20172
void CRagEffect::Demonstration() {
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_BOTTOMSPR, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 0.0f;
  this->lastPrim->size = 1.2f;
  CopyVector(this->lastPrim->slots[0].vecBPre, this->placement.position);
  this->lastPrim->slots[0].vecBPre.y -= 1.0f;
  this->lastPrim->slots[0].flag1[4] = 0;
  this->lastPrim->alpha = 200.0f;

  this->lastPrim->SetSpriteName("이팩트\\데몬스트레이션.spr");
  this->lastPrim->SetActionName("이팩트\\데몬스트레이션.act");

  this->lastPrim->animSpeed = 4;
  this->lastPrim->SetAction(0, 16, 0);
  this->lastPrim->InitSegment();

  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C47380
// FUNCTION: fn_20156
void CRagEffect::Bubble_Drop() {
  CopyVector(this->placement.position, this->parent->placement.position);
  if (this->stateCnt != 0) {
    return;
  }

  float count = this->param[0];
  if (count <= 1.0f) {
    count = 50.0f;
  }

  this->lastPrim = this->LaunchEffectPrim(PP_BUBBLE_DROP, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load("effect\\썬더스톰파티클.tga", 0, false, true, false);

  this->lastPrim->size = 0.0f;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].distance = 1.0f;
  this->lastPrim->slots[0].alphaB = 0;
  this->lastPrim->slots[0].vecBPre.x = 0.0f;
  this->lastPrim->slots[0].vecBPre.z = 0.0f;
  this->lastPrim->slots[0].vecBPre.y = -count;
  this->lastPrim->slots[0].rotStart = 0;
  this->lastPrim->slots[0].height[1] = 1.0f;
  this->lastPrim->slots[0].fullDisplayAngle = static_cast<short>(ClampedRandom(360));
  this->lastPrim->slots[0].flag1[0] = 0;
  this->lastPrim->slots[0].flag1[2] = FIELD_PANEL_REVERSED_BLUE;
  this->lastPrim->slots[0].flag1[4] = static_cast<char>(count);

  this->lastPrim->slots[1].life = 1;
  this->lastPrim->slots[1].alphaB = 0;
  this->lastPrim->slots[2].life = 1;
  this->lastPrim->slots[2].alphaB = 0;
  this->lastPrim->slots[3].life = 1;
  this->lastPrim->slots[3].alphaB = 0;
}

// OFFSET: 0x00C46290
// FUNCTION: fn_48487
void CRagEffect::RingSpinBurst() {
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_BOTTOMSPR, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->duration = this->duration;
  this->lastPrim->slots[0].life = 1;
  this->lastPrim->slots[0].process = 0;
  this->lastPrim->slots[0].maxHeight = 0.0f;
  this->lastPrim->size = 1.5f;
  CopyVector(this->lastPrim->slots[0].vecBPre, this->placement.position);
  this->lastPrim->slots[0].vecBPre.y -= 5.0f;
  this->lastPrim->slots[0].flag1[4] = 0;
  this->lastPrim->alpha = 250.0f;

  this->lastPrim->SetSpriteName("이팩트\\ring.spr");
  this->lastPrim->SetActionName("이팩트\\ring.act");

  this->lastPrim->animSpeed = 4;
  this->lastPrim->SetAction(0, 16, 0);
  this->lastPrim->InitSegment();

  this->lastPrim->slots[1].life = 0;
  this->lastPrim->slots[2].life = 0;
  this->lastPrim->slots[3].life = 0;
}

// OFFSET: 0x00C5BC90
// FUNCTION: fn_20224
void CRagEffect::SpawnPaleBlur() {
  this->placement.position.x = 155.0f;
  this->placement.position.z = 255.0f;
  this->placement.position.y = 155.0f;
  this->parent->SetColor(-1, 155, 155, 255);
  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  } else if (this->stateCnt % 20 != 0) {
    return;
  }

  CBlurPC* blur = new CBlurPC(static_cast<CPc*>(this->parent));
  SendAfterimageColor(*blur, *this, this->placement.position);
  WorldObjects().push_back(blur);
}

// OFFSET: 0x00C5BDB0
// FUNCTION: fn_20225
void CRagEffect::SpawnLightBlur() {
  this->placement.position.x = 225.0f;
  this->placement.position.z = 255.0f;
  this->placement.position.y = 225.0f;
  this->parent->SetColor(-1, 225, 225, 255);
  if (this->stateCnt == 9998) {
    this->stateCnt = 0;
  } else if (this->stateCnt % 10 != 0) {
    return;
  }

  CBlurPC* blur = new CBlurPC(static_cast<CPc*>(this->parent));
  SendAfterimageColor(*blur, *this, this->placement.position);
  WorldObjects().push_back(blur);
}

// OFFSET: 0x00C51740
// FUNCTION: fn_20189
void CRagEffect::ForestLight(const char* name, char flag) {
  if (this->stateCnt != 0) {
    return;
  }

  CopyVector(this->placement.position, this->parent->placement.position);
  this->lastPrim = this->LaunchEffectPrim(PP_FOREST, vector3d{0.0f, 0.0f, 0.0f});
  this->lastPrim->renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  this->lastPrim->duration = this->duration;
  this->lastPrim->textures = new CTexture*[this->lastPrim->totalTexture];
  this->lastPrim->textures[0] = g_texMgr.Load(name, 0, false, true, false);

  int i;
  for (i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 0;
  }

  for (i = 0; i < 4; ++i) {
    this->lastPrim->slots[i].life = 1;
    this->lastPrim->slots[i].process = 0;

    if (flag == 2 || flag == 12 || flag == 13) {
      this->lastPrim->slots[i].alphaB = 30;
    } else if (flag == 10) {
      this->lastPrim->slots[i].alphaB = 25;
    } else if (flag == 11) {
      this->lastPrim->slots[i].alphaB = 0;
    } else {
      this->lastPrim->slots[i].alphaB = 40;
    }

    this->lastPrim->slots[i].distance = 0.0f;

    if (i == 3) {
      this->lastPrim->slots[3].process = 180;

      if (flag == 1 || flag == 11) {
        this->lastPrim->slots[3].maxHeight = 4.0f;
      } else if (flag == 2 || flag == 12 || flag == 13) {
        this->lastPrim->slots[3].maxHeight = 1.0f;
      } else {
        this->lastPrim->slots[3].maxHeight = 2.0f;
      }
    } else if (flag == 1 || flag == 11) {
      this->lastPrim->slots[i].maxHeight = static_cast<float>(i * 2) + 4.0f;
    } else if (flag == 2 || flag == 12 || flag == 13) {
      this->lastPrim->slots[i].maxHeight = static_cast<float>(i) * 0.5f + 1.0f;
    } else {
      this->lastPrim->slots[i].maxHeight = static_cast<float>(i) + 2.0f;
    }

    this->lastPrim->slots[i].height[0] = this->lastPrim->slots[i].maxHeight;
    this->lastPrim->slots[i].rotStart = static_cast<std::int16_t>(i * 25);
    this->lastPrim->slots[i].vecTNow = this->placement.position;
    this->deltaPos = this->placement.position;

    if (flag == 10) {
      this->deltaPos.y -= 60.0f;
      this->deltaPos.x -= 15.0f;
      this->deltaPos.z -= 15.0f;
    } else {
      this->deltaPos.y -= 300.0f;
      this->deltaPos.x -= 70.0f;
      this->deltaPos.z -= 70.0f;
    }

    this->lastPrim->slots[i].vecTPre = this->deltaPos;
    this->lastPrim->slots[i].flag1[0] = flag;
  }
}


// OFFSET: 0x00C41420
// FUNCTION: fn_20135
void CRagEffect::WhiteYellowRings() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 22);
    this->TexturedQuadRingSized(25, "effect\\ring_yellow.tga", 22);
  }
}

// OFFSET: 0x00C44B70
// FUNCTION: fn_20145
void CRagEffect::BlueSpellRings() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
    g_soundMgr->PlayWave(
      "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
    this->TexturedQuadRingSized(45, "effect\\ring_blue.tga", 5);
    this->TexturedQuadRingSized(25, "effect\\ring_blue.tga", 5);
  }
}

// OFFSET: 0x00C73B40
// FUNCTION: fn_20329
void CRagEffect::WhiteSpellRings() {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
    g_soundMgr->PlayWave(
      "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, -100.0f,
      this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0
    );
    this->TexturedQuadRingSized(45, "effect\\ring_white.tga", 15);
    this->TexturedQuadRingSized(25, "effect\\ring_white.tga", 15);
  }
}

// OFFSET: 0x00C4A5A0
// FUNCTION: fn_20169
void CRagEffect::TexturedSpellRings(const char* name) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    PlayEffectWaveAt(*this, "effect\\EF_BeginSpell.wav", 0.0f);
    this->TexturedQuadRingSized(45, name, 3);
    this->TexturedQuadRingSized(25, name, 3);
  }
}

// OFFSET: 0x00C4ACC0
// FUNCTION: fn_20171
void CRagEffect::BlackSpellRings(char silent) {
  CopyVector(this->placement.position, this->parent->placement.position);

  if (this->stateCnt == 0) {
    if (silent == 0) {
      const auto* player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player);
      g_soundMgr->PlayWave(
        "effect\\EF_BeginSpell.wav", this->placement.position.x - player->placement.position.x, 0.0f, this->placement.position.z - player->placement.position.z,
        250, 40, 1.0f, 0
      );
    }

    this->TexturedQuadRingSized(45, "effect\\ring_black.tga", 6);
    this->TexturedQuadRingSized(25, "effect\\ring_black.tga", 6);
  }
}
