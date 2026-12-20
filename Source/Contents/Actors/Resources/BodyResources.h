#ifndef RAGNAROK_SOURCE_CONTENTS_ACTORS_RESOURCES_BODYRESOURCES_H
#define RAGNAROK_SOURCE_CONTENTS_ACTORS_RESOURCES_BODYRESOURCES_H

#include "Utility/Cipher/EncryptedName.h"

template <>
inline EncryptedName<14, 0xB5F3F779237315F3ULL>::EncryptedName(const char (&source)[14]);

EncryptedName<14, 0xB5F3F779237315F3ULL>& MagicianBodyPath1();
EncryptedName<14, 0x5FFD7FABB5D1EF57ULL>& AcolyteBodyPath3Encrypted();
EncryptedName<6, 0x2F3D75DFCF678FF3ULL>& DruidJobName1();
EncryptedName<6, 0x3BBB5F0F8F216F31ULL>& DruidJobName2();
EncryptedName<7, 0x6F9D21B96D71C1FFULL>& KarnosJobName1();
EncryptedName<7, 0xED730315539785C7ULL>& KarnosJobName2();
EncryptedName<7, 0x8F61434F0F79DDD7ULL>& AliteaJobName1();
EncryptedName<9, 0xA5C5D1A3B9457B53ULL>& WerewolfJobName1();
EncryptedName<11, 0x61F59D5D41E76519ULL>& WereRaptorJobName1();
EncryptedName<13, 0x4B670715D543C1C3ULL>& DruidRidingName();
EncryptedName<14, 0x7155E5EF0DFB0D03ULL>& KarnosRidingName();
EncryptedName<14, 0x4B1D078937DB892BULL>& AliteaRidingName();

#endif
