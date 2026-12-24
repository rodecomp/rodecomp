#include "Client/Session/Session.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Jobs/JobInheritance.h"

#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

// OFFSET: 0x00DDE3D0
// FUNCTION: fn_23395
const char* CSession::GetHitWaveName(int job) {
  bool hasJobWave = true;
  if ((job >= JT_MAX_BASIC && job < JT_MON_BEGIN) || job < JT_NOVICE) {
    hasJobWave = false;
  } else if ((job > JT_MON_BEGIN && job < JT_MONSTER_LAST) || (job >= JT_EXTENDED_JOB_NAME_START && job < JT_EXTENDED_JOB_NAME_END)) {
    hasJobWave = false;
  }

  if (hasJobWave) {
    const std::vector<std::string>& jobWaves = this->m_jobHitWaves;
    if (job > JOB_SPRITE_INDEX_OFFSET) {
      const std::string* wave = jobWaves.data() + job - JOB_SPRITE_INDEX_OFFSET;
      return wave->c_str();
    }
    const std::string* wave = jobWaves.data() + job;
    return wave->c_str();
  }

  return this->GetWeaponHitWaveName(-1);
}

// OFFSET: 0x00DE3680
// FUNCTION: fn_23481
const char* CSession::GetWeaponHitWaveName(int weapon) {
  const int realWeapon = g_session.GetRealWeaponId(weapon);
  if (realWeapon == -1) {
    const int roll = std::rand() % 4;
    switch (roll >= 0 ? roll : 0) {
    case 0:
      return "_enemy_hit_normal1.wav";
    case 1:
      return "_enemy_hit_normal2.wav";
    case 2:
      return "_enemy_hit_normal3.wav";
    case 3:
      return "_enemy_hit_normal4.wav";
    }
  }

  const std::string* weaponWaves = this->m_weaponHitWaves.data();
  if (this->m_weaponHitWaves.empty() || this->m_weaponHitWaves.size() <= static_cast<unsigned int>(realWeapon)) {
    return nullptr;
  }

  if (this->GetDisplayJob() == JT_TAEKWON) {
    return weaponWaves[realWeapon].c_str();
  }

  if (this->GetDisplayJob() == JT_TAEKWON_B) {
    return weaponWaves[realWeapon].c_str();
  }

  if (realWeapon == 0) {
    const int roll = std::rand() % 4;
    switch (roll >= 0 ? roll : 0) {
    case 0:
      return "_hit_fist1.wav";
    case 1:
      return "_hit_fist2.wav";
    case 2:
      return "_hit_fist3.wav";
    case 3:
      return "_hit_fist4.wav";
    }
  }

  return this->m_weaponHitWaves[realWeapon].c_str();
}

// OFFSET: 0x00DE5BD0
// FUNCTION: fn_23494
void CSession::InitJobHitWaveName() {
  std::vector<std::string>& jobWaves = this->m_jobHitWaves;
  jobWaves.clear();
  jobWaves.resize(28053, "player_clothes.wav");
  jobWaves[JT_NOVICE] = "player_clothes.wav";
  jobWaves[JT_GUNSLINGER] = "player_wooden_male.wav";
  jobWaves[JT_NINJA] = "player_wooden_male.wav";
  jobWaves[JT_MERCHANT] = "player_clothes.wav";
  jobWaves[JT_ACOLYTE] = "player_clothes.wav";
  jobWaves[JT_MAGICIAN] = "player_clothes.wav";
  jobWaves[JT_BLACKSMITH] = "player_clothes.wav";
  jobWaves[JT_PRIEST] = "player_clothes.wav";
  jobWaves[JT_WIZARD] = "player_clothes.wav";
  jobWaves[JT_ARCHER] = "player_wooden_male.wav";
  jobWaves[JT_THIEF] = "player_wooden_male.wav";
  jobWaves[JT_HUNTER] = "player_wooden_male.wav";
  jobWaves[JT_ASSASSIN] = "player_wooden_male.wav";
  jobWaves[JT_SWORDMAN] = "player_metal.wav";
  jobWaves[JT_KNIGHT] = "player_metal.wav";
  jobWaves[JT_SAGE] = "player_clothes.wav";
  jobWaves[JT_BARD] = "player_wooden_male.wav";
  jobWaves[JT_DANCER] = "player_wooden_male.wav";
  jobWaves[JT_ROGUE] = "player_wooden_male.wav";
  jobWaves[JT_CRUSADER] = "player_metal.wav";
  jobWaves[JT_MONK] = "player_metal.wav";
  jobWaves[JT_ALCHEMIST] = "player_clothes.wav";
  jobWaves[JT_SUPERNOVICE] = "player_clothes.wav";
  jobWaves[JT_NOVICE_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MERCHANT_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_ACOLYTE_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MAGICIAN_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_BLACKSMITH_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MECHANIC - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MECHANIC_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_PRIEST_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_ARCHBISHOP - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_ARCHBISHOP_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_WIZARD_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_WARLOCK - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_WARLOCK_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_ARCHER_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_THIEF_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_HUNTER_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_RANGER - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_RANGER_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_ASSASSIN_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_GUILLOTINE_CROSS - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_GUILLOTINE_CROSS_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_SWORDMAN_H - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_KNIGHT_H - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_RUNE_KNIGHT - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_RUNE_KNIGHT_H - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SAGE_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SORCERER - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SORCERER_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_BARD_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_DANCER_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_MINSTREL - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_WANDERER - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_MINSTREL_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_WANDERER_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_ROGUE_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_SHADOW_CHASER - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_SHADOW_CHASER_H - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_CRUSADER_H - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_ROYAL_GUARD - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_ROYAL_GUARD_H - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_MONK_H - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SURA - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SURA_H - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_ALCHEMIST_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_GENETIC - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_GENETIC_H - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_NOVICE_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MERCHANT_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_ACOLYTE_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MAGICIAN_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_BLACKSMITH_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_PRIEST_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_WIZARD_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_ARCHER_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_THIEF_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_HUNTER_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_ASSASSIN_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_SWORDMAN_B - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_KNIGHT_B - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_GANGSI - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_DEATHKNIGHT - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_COLLECTOR - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SAGE_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_BARD_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_DANCER_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_ROGUE_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_CRUSADER_B - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_MONK_B - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_ALCHEMIST_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SUPERNOVICE_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_TAEKWON - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_STAR - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_STAR2 - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_LINKER - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SUPERNOVICE2 - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SUPERNOVICE2_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_KAGEROU - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_OBORO - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_NINJA_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_KAGEROU_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_OBORO_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_TAEKWON_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_STAR_B - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_STAR2_B - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_LINKER_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_GUNSLINGER_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_REBELLION_B - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_STAR_EMPEROR - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SOUL_REAPER - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_STAR_EMPEROR_B - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SOUL_REAPER_B - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_DRAGON_KNIGHT - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SHADOW_CROSS - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_IMPERIAL_GUARD - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_ABYSS_CHASER - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_WINDHAWK - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_TROUBADOUR - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_TROUVERE - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_ARCH_MAGE - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_ELEMENTAL_MASTER - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_CARDINAL - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_INQUISITOR - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_BIOLO - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MEISTER - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_MEISTER_MADOGEAR - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_DRAGON_KNIGHT - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_DRAGON_KNIGHT_CHICKEN - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_IMPERIAL_GUARD - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_IMPERIAL_GUARD_CHICKEN - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SKY_EMPEROR - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SKY_EMPEROR2 - JOB_SPRITE_INDEX_OFFSET] = "player_metal.wav";
  jobWaves[JT_SOUL_ASCETIC - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SHINKIRO - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_SHIRANUI - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_NIGHT_WATCH - JOB_SPRITE_INDEX_OFFSET] = "player_wooden_male.wav";
  jobWaves[JT_HYPER_NOVICE - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
  jobWaves[JT_SPIRIT_HANDLER - JOB_SPRITE_INDEX_OFFSET] = "player_clothes.wav";
}
