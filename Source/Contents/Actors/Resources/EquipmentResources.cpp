#include "Client/Session/Session.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Contents/Jobs/JobId.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/FormatString.h"

#include <cstddef>
#include <new>
#include <string>

// INLINED
static __forceinline const std::string SexNameOf(int sex) {
  return g_session.GetSexName(sex);
}

// INLINED
static __forceinline const std::string BodyJobNameOf(int job) {
  return g_session.GetBodyJobName(job);
}

// INLINED
static __forceinline const std::string AccessoryNameOf(int accessory) {
  return g_session.GetAccessoryName(accessory);
}

// OFFSET: 0x00BA96D0
// FUNCTION: fn_46529
CUIResourceMgr::CUIResourceMgr() {
  this->m_initialized = this->Init();
}

// OFFSET: 0x00BA9950
// FUNCTION: fn_19742
bool CUIResourceMgr::Init() {
  return true;
}

// OFFSET: 0x00BA9960
// FUNCTION: fn_19743
bool CUIResourceMgr::Create() {
  if (g_equipmentResourceMgr) {
    return false;
  }

  g_equipmentResourceMgr = new (std::nothrow) CUIResourceMgr();
  if (!g_equipmentResourceMgr) {
    return false;
  }

  if (!g_equipmentResourceMgr->m_initialized) {
    delete g_equipmentResourceMgr;
    g_equipmentResourceMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00BA9A60
// FUNCTION: fn_19744
void CUIResourceMgr::Clear() {
  this->resourceNamesA.clear();
  this->resourceNamesB.clear();
  this->resourceNamesC.clear();
}

// OFFSET: 0x00BA9AD0
// FUNCTION: fn_19745
void CUIResourceMgr::Destroy() {
  if (g_equipmentResourceMgr) {
    delete g_equipmentResourceMgr;
    g_equipmentResourceMgr = nullptr;
  }
}

// OFFSET: 0x00BA9AF0
// FUNCTION: fn_19746
std::string CUIResourceMgr::GetAccessoryResourceName(int type, int job, int sex, int head, int accessory) {
  if (accessory == 0) {
    return "";
  }

  std::string path = "";
  std::string sexName = "";
  std::string headName = "";
  std::string accessoryName = "";

  if (sex == SEX_MALE) {
    headName = g_session.m_humanMaleHeadNames[head];
  } else if (sex == SEX_FEMALE) {
    headName = g_session.m_humanFemaleHeadNames[head];
  }

  sexName = SexNameOf(sex);
  accessoryName = AccessoryNameOf(accessory);

  if (accessoryName.size() == 0) {
    return "";
  }

  if (g_session.IsDoramJob(job) == true) {
    path.assign(
      static_cast<const std::string&>(
        FormatOwnedString("악세사리\\%s_doram\\%s%s.%s", sexName.c_str(), sexName.c_str(), accessoryName.c_str(), g_equipmentResourceExtensions[type])
      )
    );

    if (ResourceMgr::Instance().Exists(path.c_str()) == true) {
      return path;
    }
  }

  path.assign(
    static_cast<const std::string&>(
      FormatOwnedString("악세사리\\%s\\%s%s.%s", sexName.c_str(), sexName.c_str(), accessoryName.c_str(), g_equipmentResourceExtensions[type])
    )
  );
  return path;
}

// OFFSET: 0x00BAA110
// FUNCTION: fn_19747
std::string CUIResourceMgr::GetNamedAccessoryResourceName(int type, int sex, std::string accessoryName) {
  std::string path = "";
  std::string sexName = "";

  sexName = SexNameOf(sex);
  path = static_cast<const std::string&>(
    FormatOwnedString("sprite\\악세사리\\%s\\%s%s.%s", sexName.c_str(), sexName.c_str(), accessoryName.c_str(), g_equipmentResourceExtensions[type])
  );
  return path;
}

// OFFSET: 0x00BAA2E0
// FUNCTION: fn_19748
std::string CUIResourceMgr::GetBodyPalName(int job, int sex, int palette, int costumeJob, int costume, int) {
  const int style = g_session.GetBodyStyle(job, palette, costumeJob);
  const bool secondJob = g_session.IsSecondJob(costumeJob);
  int spriteJob = g_session.GetSpriteJob(job, costumeJob, false);
  if (spriteJob > JOB_SPRITE_INDEX_OFFSET) {
    spriteJob -= JOB_SPRITE_INDEX_OFFSET;
  }

  std::string result = "";
  std::string sexName = "";

  sexName = SexNameOf(sex);

  if (g_session.IsDoramJob(job) == true) {
    const int raceJob = job;
    if (secondJob == true) {
      result = static_cast<const std::string&>(FormatOwnedString("%s\\body\\costume_%d\\%s_%s_%d_%d.pal", this->GetBodyRacePrefix(raceJob).c_str(), 1, g_session.m_palJobNames[spriteJob],
                                 sexName.c_str(), style, 1));
    } else {
      result = static_cast<const std::string&>(
        FormatOwnedString("%s\\body\\%s_%s_%d.pal", this->GetBodyRacePrefix(raceJob).c_str(), g_session.m_palJobNames[spriteJob], sexName.c_str(), style)
      );
    }
  } else {
    if (secondJob == true) {
      result =
        static_cast<const std::string&>(FormatOwnedString("몸\\costume_%d\\%s_%s_%d_%d.pal", 1, g_session.m_palJobNames[spriteJob], sexName.c_str(), style, 1));
    } else {
      result = static_cast<const std::string&>(FormatOwnedString("몸\\%s_%s_%d.pal", g_session.m_palJobNames[spriteJob], sexName.c_str(), style));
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
  }

  return result;
}

// OFFSET: 0x00BAA670
// FUNCTION: fn_19749
std::string CUIResourceMgr::GetRaceBodyResourceName(int type, int raceJob, int job, int sex, int costumeJob) {
  std::string result;
  std::string sexName;
  std::string jobName;

  sexName = SexNameOf(sex);
  const bool secondJob = g_session.IsSecondJob(costumeJob);
  const int spriteJob = g_session.GetSpriteJob(job, costumeJob, true);
  jobName = BodyJobNameOf(spriteJob);

  if (secondJob == true) {
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(raceJob)) +
             static_cast<const std::string&>(FormatOwnedString("\\몸통\\%s\\costume_%d\\%s_%s_%d.%s", sexName.c_str(), 1, jobName.c_str(), sexName.c_str(), 1,
                               g_equipmentResourceExtensions[type]));
  } else {
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(raceJob)) +
             static_cast<const std::string&>(
               FormatOwnedString("\\몸통\\%s\\%s_%s.%s", sexName.c_str(), jobName.c_str(), sexName.c_str(), g_equipmentResourceExtensions[type])
             );
  }

  return result;
}

// OFFSET: 0x00BAAB10
// FUNCTION: fn_19750
std::string CUIResourceMgr::GetHeadPalName(int head, int job, int sex, int palette) {
  int headIndex = head;
  std::string result = "";
  std::string sexName = "";
  std::string headName = "";

  if (g_session.IsDoramJob(job) == true) {
    if (headIndex < 1 || headIndex >= 11) {
      headIndex = 10;
    }

    if (sex == SEX_MALE) {
      headName = g_session.m_doramMaleHeadNames[headIndex];
    } else if (sex == SEX_FEMALE) {
      headName = g_session.m_doramFemaleHeadNames[headIndex];
    }

    if (!ResourceMgr::Instance().Exists(result.c_str())) {
      sexName = SexNameOf(sex);
      result = static_cast<const std::string&>(
        FormatOwnedString("%s\\머리\\머리%s_%s_%d.pal", this->GetBodyRacePrefix(job).c_str(), headName.c_str(), sexName.c_str(), palette)
      );
    }

    return result;
  } else {
    g_session.NormalizeHead(&headIndex, job);

    if (sex == SEX_MALE) {
      headName = g_session.m_humanMaleHeadNames[headIndex];
    } else if (sex == SEX_FEMALE) {
      headName = g_session.m_humanFemaleHeadNames[headIndex];
    }

    sexName = SexNameOf(sex);
    result = static_cast<const std::string&>(FormatOwnedString("머리\\머리%s_%s_%d.pal", headName.c_str(), sexName.c_str(), palette));
    return result;
  }
}

// OFFSET: 0x00DDBA70
// FUNCTION: fn_23357
std::string CSession::GetAccessoryActName(int job, int sex, int head, int accessory) {
  return g_equipmentResourceMgr->GetAccessoryResourceName(0, job, sex, head, accessory);
}

// OFFSET: 0x00DDBAE0
// FUNCTION: fn_23358
std::string CSession::GetAccessorySprName(int job, int sex, int head, int accessory) {
  return g_equipmentResourceMgr->GetAccessoryResourceName(1, job, sex, head, accessory);
}

// OFFSET: 0x00DE0C50
// FUNCTION: fn_23468
std::string CSession::GetShieldActName(int job, int sex, int shield, int costumeJob) {
  return g_equipmentResourceMgr->GetShieldResourceName(0, job, sex, shield, costumeJob);
}

// OFFSET: 0x00DE0CC0
// FUNCTION: fn_23469
std::string CSession::GetShieldSprName(int job, int sex, int shield, int costumeJob) {
  return g_equipmentResourceMgr->GetShieldResourceName(1, job, sex, shield, costumeJob);
}

// OFFSET: 0x00E0A2C0
// FUNCTION: fn_23794
std::string CSession::GetAccessoryName(int id) {
  if (id < 0 || this->m_accessoryNames.size() <= id) {
    return "_병아리모자";
  }
  return this->m_accessoryNames[id];
}
