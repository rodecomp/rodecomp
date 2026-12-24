#ifndef RAGNAROK_SOURCE_CONTENTS_ACTORS_ACTORENTRY_H
#define RAGNAROK_SOURCE_CONTENTS_ACTORS_ACTORENTRY_H

#include <cstddef>
#include <cstdint>

struct ActorStandEntry {
  // OFFSET: 0x00D042F0
  // FUNCTION: fn_21558
  ActorStandEntry()
      : job(0), sex(0), cellX(0), cellY(0), direction(0), speed(0), xSize(0), ySize(0), weapon(0), secondaryWeapon(0), accessory(0), state(0),
        bodyState(0), healthState(0), stateFlags(0), pkMode(0), shield(0), accessory2(0), accessory3(0), headPalette(0), bodyPalette(0), headDir(0),
        guildId(0), guildVersion(0), honor(0), virtue(0), robe(0), gid(0), bodyCostume(0) {
  }

  /* 0000 */ std::uint32_t aid;
  /* 0004 */ int job;
  /* 0008 */ int sex;
  /* 000C */ int cellX;
  /* 0010 */ int cellY;
  /* 0014 */ int direction;
  /* 0018 */ int speed;
  /* 001C */ int xSize;
  /* 0020 */ int ySize;
  /* 0024 */ int head;
  union {
    /* 0028 */ std::int64_t weaponLook;
    struct {
      /* 0028 */ int weapon;
      /* 002C */ int secondaryWeapon;
    };
  };
  /* 0030 */ int accessory;
  /* 0034 */ int state;
  /* 0038 */ int bodyState;
  /* 003C */ int healthState;
  /* 0040 */ std::uint32_t stateFlags;
  /* 0044 */ int pkMode;
  /* 0048 */ int shield;
  /* 004C */ int accessory2;
  /* 0050 */ int accessory3;
  /* 0054 */ int headPalette;
  /* 0058 */ int bodyPalette;
  /* 005C */ int headDir;
  /* 0060 */ int guildId;
  /* 0064 */ int guildVersion;
  /* 0068 */ int honor;
  /* 006C */ int virtue;
  /* 0070 */ int robe;
  /* 0074 */ int gid;
  /* 0078 */ int bodyCostume;
};

struct ActorMoveEntry {
  ActorMoveEntry() {}

  /* 0000 */ std::uint32_t aid;
  /* 0004 */ int job;
  /* 0008 */ int sex;
  /* 000C */ std::uint32_t moveStartTick;
  /* 0010 */ int startX;
  /* 0014 */ int startY;
  /* 0018 */ int startSubX;
  /* 001C */ int startSubY;
  /* 0020 */ int destX;
  /* 0024 */ int destY;
  /* 0028 */ int speed;
  /* 002C */ int head;
  union {
    /* 0030 */ std::int64_t weaponLook;
    struct {
      /* 0030 */ int weapon;
      /* 0034 */ int secondaryWeapon;
    };
  };
  /* 0038 */ int accessory;
  /* 003C */ int bodyState;
  /* 0040 */ int healthState;
  /* 0044 */ std::uint32_t stateFlags;
  /* 0048 */ int pkMode;
  /* 004C */ int shield;
  /* 0050 */ int accessory2;
  /* 0054 */ int accessory3;
  /* 0058 */ int headPalette;
  /* 005C */ int bodyPalette;
  /* 0060 */ int headDir;
  /* 0064 */ int guildId;
  /* 0068 */ int guildVersion;
  /* 006C */ int honor;
  /* 0070 */ int virtue;
  /* 0074 */ int robe;
  /* 0078 */ int gid;
  /* 007C */ int bodyCostume;
};

struct ItemFallEntry {
  /* 0000 */ char itemId[0x20];
  /* 0020 */ std::uint32_t aid;
  /* 0024 */ int column;
  /* 0028 */ int row;
  /* 002C */ int subColumn;
  /* 0030 */ int subRow;
  /* 0034 */ int falling;
  /* 0038 */ int count;
  /* 003C */ unsigned char identified;
  /* 003E */ std::uint16_t type;
  /* 0040 */ unsigned char showEffect;
  /* 0042 */ std::uint16_t grade;
};

static_assert(offsetof(ActorStandEntry, weaponLook) == 0x28);
static_assert(offsetof(ActorStandEntry, shield) == 0x48);
static_assert(sizeof(ActorStandEntry) == 0x80);
static_assert(sizeof(ActorMoveEntry) == 0x80);
static_assert(sizeof(ItemFallEntry) == 0x44);

#endif
