#ifndef RAGNAROK_SOURCE_CONTENTS_ACTORS_RESOURCES_EQUIPMENTRESOURCEMGR_H
#define RAGNAROK_SOURCE_CONTENTS_ACTORS_RESOURCES_EQUIPMENTRESOURCEMGR_H

#include <string>
#include <vector>

// VTABLE: vt_01791
class EquipmentResourceMgr {
public:
  static bool Create();
  static void Destroy();

  /* 0004 */ bool m_initialized;
  /* 0008 */ std::vector<std::string> resourceNamesA;
  /* 0014 */ std::vector<std::string> resourceNamesB;
  /* 0020 */ std::vector<std::string> resourceNamesC;

  EquipmentResourceMgr();

  // OFFSET: 0x00BA9770
  // FUNCTION: fn_52928
  virtual ~EquipmentResourceMgr() {
    this->Clear();
  }

  bool Init();
  void Clear();
  std::string GetBodyRacePrefix(int job);
  std::string GetBodyRaceName(int job);
  std::string GetRobeName(int robe, int);
  std::string GetAccessoryName(int id, int);
  std::string GetBodyJobName(int job, int);
  std::string GetSexName(int sex, int);
  std::string GetWeaponName(int weapon, int);
  std::string GetImfName(int job, int);
  std::string GetBodyResourceName(int type, int job, int sex, int costumeJob, int costume);
  std::string GetBodyImfName(int job, int sex, int, int costumeJob);
  std::string GetRaceBodyResourceName(int type, int raceJob, int job, int sex, int costumeJob);
  std::string GetBodyPalName(int job, int sex, int palette, int costumeJob, int costume, int);
  std::string GetRobeSprName(int robe, int);
  std::string GetRobeResourceName(int type, int job, int sex, int robe, unsigned char riding, int unused, int costumeJob);
  std::string GetShieldResourceName(int type, int job, int sex, int shield, int costumeJob);
  std::string GetHeadName(int type, int job, int sex, int* head);
  std::string GetHeadPalName(int head, int job, int sex, int palette);
  std::string GetWeaponResourceName(int type, int job, int sex, int weapon, int weaponItem, int costume);
  std::string GetAccessoryResourceName(int type, int job, int sex, int head, int accessory);
  std::string GetNamedAccessoryResourceName(int type, int sex, std::string accessoryName);
  std::string GetWeaponEffectResourceName(int type, int job, int sex, int weapon, int weaponItem, int effect, int costume);
};

static_assert(sizeof(EquipmentResourceMgr) == 0x2C);

extern EquipmentResourceMgr* g_equipmentResourceMgr;
extern const char* g_equipmentResourceExtensions[2];

#endif
