#include "Client/Session/Session.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Resource/ResourceMgr.h"
#include "Script/LuaScript.h"
#include "Utility/Text/FormatString.h"

#include <string>

// INLINED
static std::string SexNameOf(int sex) {
  return g_session.GetSexName(sex);
}

// INLINED
static std::string WeaponNameOf(int weapon) {
  return g_session.GetWeaponName(weapon);
}

// OFFSET: 0x00BACEE0
// FUNCTION: fn_19758
std::string CUIResourceMgr::GetWeaponEffectResourceName(int type, int job, int sex, int weapon, int weaponItem, int effect, int costume) {
  std::string result("");
  std::string jobName("");
  std::string sexName("");
  std::string weaponName("");
  const char* const effects[] = {"_검광", "_발광"};

  const int spriteJob = g_session.GetSpriteJob(job > JT_MAX_BASIC ? job + JOB_SPRITE_INDEX_OFFSET : job, costume, true);
  jobName = g_session.m_jobSpriteNames[spriteJob];
  {
    const std::string& name = SexNameOf(sex);
    sexName = name;
  }
  {
    const std::string& name = WeaponNameOf(weapon);
    weaponName = name;
  }

  const char* const suffix = effects[effect];
  if (weaponItem == -1) {
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob)) +
             static_cast<const std::string&>(
               FormatOwnedString("\\%s_%s%s%s.%s", jobName.c_str(), sexName.c_str(), weaponName.c_str(), suffix, g_equipmentResourceExtensions[type])
             );
  } else {
    const char* const className = g_session.GetWeaponClassName(weaponItem);
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob)) +
             static_cast<const std::string&>(
               FormatOwnedString("\\%s_%s%s%s.%s", jobName.c_str(), sexName.c_str(), className, suffix, g_equipmentResourceExtensions[type])
             );
  }

  return result;
}

// OFFSET: 0x00BAD420
// FUNCTION: fn_19759
std::string CUIResourceMgr::GetWeaponResourceName(int type, int job, int sex, int weapon, int weaponItem, int costume) {
  std::string result("");
  std::string jobName("");
  std::string sexName("");
  std::string weaponName("");

  const int spriteJob = g_session.GetSpriteJob(job > JT_MAX_BASIC ? job + JOB_SPRITE_INDEX_OFFSET : job, costume, true);
  jobName = g_session.m_jobSpriteNames[spriteJob];
  {
    const std::string& name = SexNameOf(sex);
    sexName = name;
  }

  if (weaponItem == -1) {
    {
      const std::string& name = WeaponNameOf(weapon);
      weaponName = name;
    }
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob)) +
             static_cast<const std::string&>(
               FormatOwnedString("\\%s_%s%s.%s", jobName.c_str(), sexName.c_str(), weaponName.c_str(), g_equipmentResourceExtensions[type])
             );
  } else {
    const char* const className = g_session.GetWeaponClassName(weaponItem);
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob + JOB_SPRITE_INDEX_OFFSET)) +
      static_cast<const std::string&>(FormatOwnedString("\\%s_%s%s.%s", jobName.c_str(), sexName.c_str(), className, g_equipmentResourceExtensions[type]));
  }

  return result;
}
