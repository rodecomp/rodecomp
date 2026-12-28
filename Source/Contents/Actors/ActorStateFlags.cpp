#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"

// OFFSET: 0x00AF7AA0
// FUNCTION: fn_51988
std::string ActorStateName(int state) {
  switch (state) {
  case ST_STAND:
    return OBFUSCATE_KEY_TEXT("ST_STAND", 0xC70319B5EB61598FULL);
  case ST_MOVE:
    return OBFUSCATE_KEY_TEXT("ST_MOVE", 0x271B45771F83DD9FULL);
  case ST_ATTACK:
    return OBFUSCATE_KEY_TEXT("ST_ATTACK", 0x8783C33941E15117ULL);
  case ST_DEAD:
    return OBFUSCATE_KEY_TEXT("ST_DEAD", 0xD5A78DB38D8DAFABULL);
  case ST_DAMAGE:
    return OBFUSCATE_KEY_TEXT("ST_DAMAGE", 0x0399459DAF454F0FULL);
  case ST_PICKUP:
    return OBFUSCATE_KEY_TEXT("ST_PICKUP", 0xFFABE3D5D1BBEF73ULL);
  case ST_SKILL:
    return OBFUSCATE_KEY_TEXT("ST_SKILL", 0xA597A7E7492B39D5ULL);
  case ST_BEGIN_SKILL:
    return OBFUSCATE_KEY_TEXT("ST_BEGIN_SKILL", 0x49D33529F1556333ULL);
  case ST_ATTACK2:
    return OBFUSCATE_KEY_TEXT("ST_ATTACK2", 0x792FFD1325418FB5ULL);
  case ST_ATTACKWAIT:
    return OBFUSCATE_KEY_TEXT("ST_ATTACKWAIT", 0xF15F8785CDE369BFULL);
  default:
    return std::to_string(state);
  }
}

// OFFSET: 0x00DF96E0
// FUNCTION: fn_23522
bool HasFalcon(std::uint32_t flags) {
  return (flags & OPTION_FALCON) != 0;
}

// OFFSET: 0x00DF96F0
// FUNCTION: fn_23523
bool HasFalconChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_FALCON) != 0;
}

// OFFSET: 0x00DF9710
// FUNCTION: fn_23524
bool IsHiding(std::uint32_t flags) {
  return (flags & OPTION_HIDE) != 0;
}

// OFFSET: 0x00DF9740
// FUNCTION: fn_23526
bool IsRidingPeco(std::uint32_t flags) {
  return (flags & OPTION_RIDING) != 0;
}

// OFFSET: 0x00DF9770
// FUNCTION: fn_23528
bool IsRidingBrownDragon(std::uint32_t flags) {
  return (flags & OPTION_DRAGON2) != 0;
}

// OFFSET: 0x00DF97A0
// FUNCTION: fn_23530
bool IsRidingGrayDragon(std::uint32_t flags) {
  return (flags & OPTION_DRAGON3) != 0;
}

// OFFSET: 0x00DF97D0
// FUNCTION: fn_23532
bool IsRidingBlueDragon(std::uint32_t flags) {
  return (flags & OPTION_DRAGON4) != 0;
}

// OFFSET: 0x00DF9800
// FUNCTION: fn_23534
bool IsRidingRedDragon(std::uint32_t flags) {
  return (flags & OPTION_DRAGON5) != 0;
}

// OFFSET: 0x00DF9830
// FUNCTION: fn_23536
bool IsRidingGreenDragon(std::uint32_t flags) {
  return (flags & OPTION_DRAGON1) != 0;
}

// OFFSET: 0x00DF9870
// FUNCTION: fn_23539
bool IsHanbokDress(std::uint32_t flags) {
  return (flags & OPTION_HANBOK) != 0;
}

// OFFSET: 0x00DF98E0
// FUNCTION: fn_23543
bool IsWeddingDress(std::uint32_t flags) {
  return (flags & OPTION_WEDDING) != 0;
}

// OFFSET: 0x00DF9900
// FUNCTION: fn_23545
bool IsOktoberfestDress(std::uint32_t flags) {
  return (flags & OPTION_OKTOBERFEST) != 0;
}

// OFFSET: 0x00DF99A0
// FUNCTION: fn_23551
bool IsXmasDress(std::uint32_t flags) {
  return (flags & OPTION_XMAS) != 0;
}

// OFFSET: 0x00DF9A00
// FUNCTION: fn_23556
bool IsStarUnion(std::uint32_t flags) {
  return (flags & OPTION_FLYING) != 0;
}

// OFFSET: 0x00DF9A30
// FUNCTION: fn_23558
bool IsSummerDress(std::uint32_t flags) {
  return (flags & OPTION_SUMMER) != 0;
}

// OFFSET: 0x00DF9A70
// FUNCTION: fn_23559
bool IsRidingWarg(std::uint32_t flags) {
  return (flags & OPTION_WUGRIDER) != 0;
}

// OFFSET: 0x00DF9720
// FUNCTION: fn_23525
bool IsHidingChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_HIDE) != 0;
}

// OFFSET: 0x00DF9750
// FUNCTION: fn_23527
bool IsRidingPecoChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_RIDING) != 0;
}

// OFFSET: 0x00DF9780
// FUNCTION: fn_23529
bool IsRidingBrownDragonChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_DRAGON2) != 0;
}

// OFFSET: 0x00DF97B0
// FUNCTION: fn_23531
bool IsRidingGrayDragonChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_DRAGON3) != 0;
}

// OFFSET: 0x00DF97E0
// FUNCTION: fn_23533
bool IsRidingBlueDragonChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_DRAGON4) != 0;
}

// OFFSET: 0x00DF9810
// FUNCTION: fn_23535
bool IsRidingRedDragonChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_DRAGON5) != 0;
}

// OFFSET: 0x00DF9840
// FUNCTION: fn_23537
bool IsRidingGreenDragonChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_DRAGON1) != 0;
}

// OFFSET: 0x00DF9860
// FUNCTION: fn_23538
bool IsChaseWalking(std::uint32_t flags) {
  return (flags & OPTION_CHASEWALK) != 0;
}

// OFFSET: 0x00DF9880
// FUNCTION: fn_23540
bool IsCloaking(std::uint32_t flags) {
  return (flags & OPTION_CLOAK) != 0;
}

// OFFSET: 0x00DF9890
// FUNCTION: fn_23541
bool IsCloakingChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_CLOAK) != 0;
}

// OFFSET: 0x00DF98B0
// FUNCTION: fn_23542
bool IsRidingMadogear(std::uint32_t flags) {
  return (flags & OPTION_MADOGEAR) != 0;
}

// OFFSET: 0x00DF98F0
// FUNCTION: fn_23544
bool StateFlagsClear(std::uint32_t flags) {
  return flags == 0;
}

// OFFSET: 0x00DF9910
// FUNCTION: fn_23546
bool IsOrcish(std::uint32_t flags) {
  return (flags & OPTION_ORCISH) != 0;
}

// OFFSET: 0x00DF9940
// FUNCTION: fn_23547
bool HasWarg(std::uint32_t flags) {
  return (flags & OPTION_WUG) != 0;
}

// OFFSET: 0x00DF9950
// FUNCTION: fn_23548
bool HasWargChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_WUG) != 0;
}

// OFFSET: 0x00DF9970
// FUNCTION: fn_23549
bool IsRuwachActive(std::uint32_t flags) {
  return (flags & OPTION_RUWACH) != 0;
}

// OFFSET: 0x00DF9980
// FUNCTION: fn_23550
bool IsRuwachActiveChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_RUWACH) != 0;
}

// OFFSET: 0x00DF99B0
// FUNCTION: fn_23552
bool IsSightActive(std::uint32_t flags) {
  return (flags & OPTION_SIGHT) != 0;
}

// OFFSET: 0x00DF99C0
// FUNCTION: fn_23553
bool IsSightActiveChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_SIGHT) != 0;
}

// OFFSET: 0x00DF99D0
// FUNCTION: fn_23554
bool IsInvisible(std::uint32_t flags) {
  return (flags & OPTION_INVISIBLE) != 0;
}

// OFFSET: 0x00DF99E0
// FUNCTION: fn_23555
bool IsInvisibleChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_INVISIBLE) != 0;
}

// OFFSET: 0x00DF9A10
// FUNCTION: fn_23557
bool IsStarUnionChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_FLYING) != 0;
}

// OFFSET: 0x00DF9A80
// FUNCTION: fn_23560
bool IsRidingWargChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_WUGRIDER) != 0;
}

// OFFSET: 0x00DF98C0
// FUNCTION: fn_46704
bool IsRidingMadogearChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_MADOGEAR) != 0;
}

// OFFSET: 0x00DF9920
// FUNCTION: fn_46705
bool IsOrcishChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_ORCISH) != 0;
}

// OFFSET: 0x00DF9A40
// FUNCTION: fn_46706
bool IsTransformed(std::uint32_t flags) {
  return (flags & OPTION_TRANSFORM) != 0;
}

// OFFSET: 0x00DF9A50
// FUNCTION: fn_46707
bool IsTransformedChanged(std::uint32_t previous, std::uint32_t current) {
  return ((previous ^ current) & OPTION_TRANSFORM) != 0;
}
