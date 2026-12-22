#include "Contents/Actors/Resources/BodyResources.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Contents/Jobs/JobId.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <cstddef>
#include <cstdint>
#include <string>

// OFFSET: 0x00E281B0
// FUNCTION: fn_23949
template <>
inline EncryptedName<14, 0xB5F3F779237315F3ULL>::EncryptedName(const char (&source)[14]) : m_encrypted(true) {
  for (std::uint64_t index = 0; index < 14; ++index) {
    this->m_text[index] = source[index];
  }
}

// OFFSET: 0x00E3D300
// FUNCTION: fn_24186
bool CSession::IsSecondJob(int job) {
  return job >= JT_RUNE_KNIGHT_2ND && job < JT_SECOND_JOB_END;
}

// OFFSET: 0x00E0A3A0
// FUNCTION: fn_23795
__declspec(noinline) std::string CSession::GetBodyJobName(int job) {
  return this->m_bodyJobNames[job];
}

// INLINED
static std::string SexNameOf(int sex) {
  return g_session.GetSexName(sex);
}

// INLINED
static std::string ImfNameOf(int job) {
  return g_session.GetImfName(job);
}

// INLINED
static std::string BodyJobNameOf(int job) {
  return g_session.GetBodyJobName(job);
}

// OFFSET: 0x00BAB570
// FUNCTION: fn_50923
std::string EquipmentResourceMgr::GetImfName(int job, int) {
  return g_session.GetImfName(job);
}

// OFFSET: 0x00BAB5D0
// FUNCTION: fn_19752
std::string EquipmentResourceMgr::GetBodyImfName(int job, int sex, int, int costumeJob) {
  const int spriteJob = g_session.GetSpriteJob(job, costumeJob, true);
  std::string sexName("");
  std::string jobName("");
  std::string result("");

  {
    const std::string& name = SexNameOf(sex);
    sexName = name;
  }
  {
    const std::string& name = ImfNameOf(spriteJob);
    jobName = name;
  }
  result = static_cast<const std::string&>(FormatOwnedString("%s_%s.imf", jobName.c_str(), sexName.c_str()));

  return result;
}

// OFFSET: 0x00BAB850
// FUNCTION: fn_19753
std::string EquipmentResourceMgr::GetBodyResourceName(int type, int job, int sex, int costumeJob, int costume) {
  std::string result("");
  std::string sexName("");
  std::string jobName("");

  const bool secondJob = g_session.IsSecondJob(costumeJob);
  const int spriteJob = g_session.GetSpriteJob(job, costumeJob, true);
  {
    const std::string& name = SexNameOf(sex);
    sexName = name;
  }
  {
    const std::string& name = BodyJobNameOf(spriteJob);
    jobName = name;
  }

  if (secondJob == true) {
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob + JOB_SPRITE_INDEX_OFFSET)) +
             static_cast<const std::string&>(FormatOwnedString("\\몸통\\%s\\costume_%d\\%s_%s_%d.%s", sexName.c_str(), 1, jobName.c_str(), sexName.c_str(), 1, g_equipmentResourceExtensions[type]));
  } else {
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob + JOB_SPRITE_INDEX_OFFSET)) +
             static_cast<const std::string&>(FormatOwnedString("\\몸통\\%s\\%s_%s.%s", sexName.c_str(), jobName.c_str(), sexName.c_str(), g_equipmentResourceExtensions[type]));
  }

  if (costume == MADOGEAR_TYPE_ARMOR) {
    std::size_t found = result.rfind("마도기어_");
    if (found != std::string::npos) {
      result.replace(found, 9, "마도아머_", 9);
    }

    found = result.rfind("MEISTER_MADOGEAR1");
    if (found != std::string::npos) {
      result.replace(found, 17, "MEISTER_MADOGEAR2", 17);
    }
  }

  return result;
}

// OFFSET: 0x00BABD70
// FUNCTION: fn_50919
std::string EquipmentResourceMgr::GetAccessoryName(int id, int) {
  return g_session.GetAccessoryName(id);
}

// OFFSET: 0x00BABDD0
// FUNCTION: fn_50920
std::string EquipmentResourceMgr::GetBodyJobName(int job, int) {
  return g_session.GetBodyJobName(job);
}

// OFFSET: 0x00BABE30
// FUNCTION: fn_50921
std::string EquipmentResourceMgr::GetSexName(int sex, int) {
  return g_session.GetSexName(sex);
}

// OFFSET: 0x00BABE90
// FUNCTION: fn_50922
std::string EquipmentResourceMgr::GetWeaponName(int weapon, int) {
  return g_session.GetWeaponName(weapon);
}

// OFFSET: 0x00BABEF0
// FUNCTION: fn_19754
std::string EquipmentResourceMgr::GetBodyRacePrefix(int job) {
  if (g_session.IsDoramJob(job) == true) {
    return "도람족";
  }
  return "인간족";
}

// OFFSET: 0x00DCAA60
// FUNCTION: fn_23046
EncryptedName<14, 0xB5F3F779237315F3ULL>& MagicianBodyPath1() {
  OBFUSCATE_STRING_BODY("마법사\\마법사", 0xB5F3F779237315F3ULL);
}

// OFFSET: 0x00DCC480
// FUNCTION: fn_46760
EncryptedName<14, 0x5FFD7FABB5D1EF57ULL>& AcolyteBodyPath3Encrypted() {
  OBFUSCATE_ARRAY_BODY("성직자\\성직자", 0x5FFD7FABB5D1EF57ULL, char);
}

// OFFSET: 0x00DD6490
// FUNCTION: fn_23270
EncryptedName<6, 0x2F3D75DFCF678FF3ULL>& DruidJobName1() {
  OBFUSCATE_STRING_BODY("DRUID", 0x2F3D75DFCF678FF3ULL);
}

// OFFSET: 0x00DD6560
// FUNCTION: fn_23271
EncryptedName<6, 0x3BBB5F0F8F216F31ULL>& DruidJobName2() {
  OBFUSCATE_STRING_BODY("DRUID", 0x3BBB5F0F8F216F31ULL);
}

// OFFSET: 0x00DD6630
// FUNCTION: fn_23272
EncryptedName<7, 0x6F9D21B96D71C1FFULL>& KarnosJobName1() {
  OBFUSCATE_STRING_BODY("KARNOS", 0x6F9D21B96D71C1FFULL);
}

// OFFSET: 0x00DD6700
// FUNCTION: fn_23273
EncryptedName<7, 0xED730315539785C7ULL>& KarnosJobName2() {
  OBFUSCATE_STRING_BODY("KARNOS", 0xED730315539785C7ULL);
}

// OFFSET: 0x00DD67D0
// FUNCTION: fn_23274
EncryptedName<7, 0x8F61434F0F79DDD7ULL>& AliteaJobName1() {
  OBFUSCATE_STRING_BODY("ALITEA", 0x8F61434F0F79DDD7ULL);
}

// OFFSET: 0x00DD68A0
// FUNCTION: fn_23275
EncryptedName<9, 0xA5C5D1A3B9457B53ULL>& WerewolfJobName1() {
  OBFUSCATE_STRING_BODY("WEREWOLF", 0xA5C5D1A3B9457B53ULL);
}

// OFFSET: 0x00DD6A40
// FUNCTION: fn_23277
EncryptedName<13, 0x4B670715D543C1C3ULL>& DruidRidingName() {
  OBFUSCATE_STRING_BODY("DRUID_RIDING", 0x4B670715D543C1C3ULL);
}

// OFFSET: 0x00DD6B10
// FUNCTION: fn_23278
EncryptedName<14, 0x7155E5EF0DFB0D03ULL>& KarnosRidingName() {
  OBFUSCATE_STRING_BODY("KARNOS_RIDING", 0x7155E5EF0DFB0D03ULL);
}

// OFFSET: 0x00DD6BE0
// FUNCTION: fn_23279
EncryptedName<14, 0x4B1D078937DB892BULL>& AliteaRidingName() {
  OBFUSCATE_STRING_BODY("ALITEA_RIDING", 0x4B1D078937DB892BULL);
}

// OFFSET: 0x00DD6970
// FUNCTION: fn_23276
EncryptedName<11, 0x61F59D5D41E76519ULL>& WereRaptorJobName1() {
  OBFUSCATE_STRING_BODY("WERERAPTOR", 0x61F59D5D41E76519ULL);
}
