#include "Client/Session/Session.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Jobs/JobNames.h"

// OFFSET: 0x00E2F770
// FUNCTION: fn_45609
int CSession::GetJobMountType(int job) {
  if (this->GetRidingJob(this->BaseJob(job)) == job) {
    return 1;
  }

  switch (job) {
  case JT_CHICKEN:
  case JT_CHICKEN2:
  case JT_CHICKEN_H:
  case JT_CHICKEN2_H:
  case JT_CHICKEN_B:
  case JT_CHICKEN2_B:
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN_H:
  case JT_RUNE_CHICKEN_B:
  case JT_ROYAL_CHICKEN:
  case JT_ROYAL_CHICKEN_H:
  case JT_ROYAL_CHICKEN_B:
  case JT_WOLF_RANGER:
  case JT_WOLF_RANGER_H:
  case JT_WOLF_RANGER_B:
  case JT_WOLF_WINDHAWK:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    return 2;
  default:
    return 0;
  }
}

// OFFSET: 0x00E31360
// FUNCTION: fn_48996
int CSession::GetChickenJob(int job) {
  switch (job) {
  case JT_KNIGHT:
    return JT_CHICKEN;
  case JT_CRUSADER:
    return JT_CHICKEN2;
  case JT_KNIGHT_H:
    return JT_CHICKEN_H;
  case JT_RUNE_KNIGHT:
    return JT_RUNE_CHICKEN;
  case JT_RUNE_KNIGHT_H:
    return JT_RUNE_CHICKEN_H;
  case JT_RUNE_KNIGHT_B:
    return JT_RUNE_CHICKEN_B;
  case JT_DRAGON_KNIGHT:
    return JT_DRAGON_KNIGHT_CHICKEN;
  case JT_ROYAL_GUARD:
    return JT_ROYAL_CHICKEN;
  case JT_ROYAL_GUARD_H:
    return JT_ROYAL_CHICKEN_H;
  case JT_ROYAL_GUARD_B:
    return JT_ROYAL_CHICKEN_B;
  case JT_IMPERIAL_GUARD:
    return JT_IMPERIAL_GUARD_CHICKEN;
  case JT_RANGER:
    return JT_WOLF_RANGER;
  case JT_RANGER_H:
    return JT_WOLF_RANGER_H;
  case JT_RANGER_B:
    return JT_WOLF_RANGER_B;
  case JT_WINDHAWK:
    return JT_WOLF_WINDHAWK;
  case JT_CRUSADER_H:
    return JT_CHICKEN2_H;
  case JT_KNIGHT_B:
    return JT_CHICKEN_B;
  case JT_CRUSADER_B:
    return JT_CHICKEN2_B;
  }

  return job;
}

// OFFSET: 0x00E31580
// FUNCTION: fn_51987
int CSession::GetHighJobOf2nd(int job) {
  switch (job) {
  case JT_RUNE_KNIGHT_2ND:
    return JT_RUNE_KNIGHT_H;
  case JT_MECHANIC_2ND:
    return JT_MECHANIC_H;
  case JT_GUILLOTINE_CROSS_2ND:
    return JT_GUILLOTINE_CROSS_H;
  case JT_WARLOCK_2ND:
    return JT_WARLOCK_H;
  case JT_ARCHBISHOP_2ND:
    return JT_ARCHBISHOP_H;
  case JT_RANGER_2ND:
    return JT_RANGER_H;
  case JT_ROYAL_GUARD_2ND:
    return JT_ROYAL_GUARD_H;
  case JT_GENETIC_2ND:
    return JT_GENETIC_H;
  case JT_SHADOW_CHASER_2ND:
    return JT_SHADOW_CHASER_H;
  case JT_SORCERER_2ND:
    return JT_SORCERER_H;
  case JT_SURA_2ND:
    return JT_SURA_H;
  case JT_MINSTREL_2ND:
    return JT_MINSTREL_H;
  case JT_WANDERER_2ND:
    return JT_WANDERER_H;
  }

  return job;
}

// OFFSET: 0x00E2EE70
// FUNCTION: fn_24152
int CSession::GetSpriteJob(int job, int costumeJob, bool spriteIndex) {
  switch (job) {
  case JT_MARRIED:
  case JT_SANTA:
  case JT_SUMMER:
  case JT_HANBOK:
  case JT_OKTOBERFEST:
  case JT_SUMMER2:
    return job;
  }

  const int mount = g_session.GetJobMountType(job);

  switch (costumeJob) {
  case JT_RUNE_KNIGHT_2ND:
    costumeJob = JT_RUNE_KNIGHT_H;
    break;
  case JT_MECHANIC_2ND:
    costumeJob = JT_MECHANIC_H;
    break;
  case JT_GUILLOTINE_CROSS_2ND:
    costumeJob = JT_GUILLOTINE_CROSS_H;
    break;
  case JT_WARLOCK_2ND:
    costumeJob = JT_WARLOCK_H;
    break;
  case JT_ARCHBISHOP_2ND:
    costumeJob = JT_ARCHBISHOP_H;
    break;
  case JT_RANGER_2ND:
    costumeJob = JT_RANGER_H;
    break;
  case JT_ROYAL_GUARD_2ND:
    costumeJob = JT_ROYAL_GUARD_H;
    break;
  case JT_GENETIC_2ND:
    costumeJob = JT_GENETIC_H;
    break;
  case JT_SHADOW_CHASER_2ND:
    costumeJob = JT_SHADOW_CHASER_H;
    break;
  case JT_SORCERER_2ND:
    costumeJob = JT_SORCERER_H;
    break;
  case JT_SURA_2ND:
    costumeJob = JT_SURA_H;
    break;
  case JT_MINSTREL_2ND:
    costumeJob = JT_MINSTREL_H;
    break;
  case JT_WANDERER_2ND:
    costumeJob = JT_WANDERER_H;
    break;
  }

  if (mount == 1) {
    costumeJob = g_session.GetRidingJob(costumeJob);
  } else if (mount == 2) {
    costumeJob = g_session.GetChickenJob(costumeJob);
  } else {
    if (job == JT_MADOGEAR || job == JT_MADOGEAR_H || job == JT_MADOGEAR_B || job == JT_MEISTER_MADOGEAR) {
      switch (costumeJob) {
      case JT_MECHANIC:
        costumeJob = JT_MADOGEAR;
        break;
      case JT_MECHANIC_H:
        costumeJob = JT_MADOGEAR_H;
        break;
      case JT_MECHANIC_B:
        costumeJob = JT_MADOGEAR_B;
        break;
      case JT_MEISTER:
        costumeJob = JT_MEISTER_MADOGEAR;
        break;
      }
    }

    if (job == JT_WEREWOLF || job == JT_WERERAPTOR) {
      costumeJob = job;
    }
  }

  if (spriteIndex == true && costumeJob > JOB_SPRITE_INDEX_OFFSET) {
    costumeJob -= JOB_SPRITE_INDEX_OFFSET;
  }

  return costumeJob;
}
