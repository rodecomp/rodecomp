#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECT_H

#include "Contents/Effects/Core/RagEffectState.h"
#include "Contents/Actors/RenderObject.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <cstdint>
#include <string>

enum TexturedClassChangeKind : char {
  TCC_HAMICASTLE = 0,
  TCC_HAMIBLOOD = 1,
  TCC_ITEM_THUNDER = 2,
  TCC_ITEM_CLOUD = 3,
  TCC_ITEM_CURSE = 4,
  TCC_ITEM_ZZZ = 5,
  TCC_ITEM_RAIN = 6,
  TCC_M01 = 7,
  TCC_M02 = 8,
  TCC_M03 = 9,
  TCC_M04 = 10,
  TCC_M05 = 11,
  TCC_M06 = 12,
  TCC_M07 = 13,
  TCC_HAPGYEOK = 14,
  TCC_KIRIKAGE = 15,
  TCC_TATAMI = 16,
  TCC_KASUMIKIRI = 17,
  TCC_ISSEN = 18,
  TCC_KAEN = 19,
  TCC_DESPERADO = 20,
  TCC_LIGHTNING_S = 21,
  TCC_BLIND_S = 22,
  TCC_POISON_S = 23,
  TCC_FREEZING_S = 24,
  TCC_FLARE_S = 25,
  TCC_RAPIDSHOWER = 26,
  TCC_MAGICALBULLET = 27,
  TCC_SPREADATTACK = 28,
  TCC_TRACKING = 29,
  TCC_TRIPLEACTION = 30,
  TCC_NPC_EARTHQUAKE = 31,
  TCC_POK_LOVE = 32,
  TCC_POK_WHITE = 33,
  TCC_POK_VALEN = 34,
  TCC_POK_BIRTH = 35,
  TCC_POK_CHRISTMAS = 36,
  TCC_ITEM318 = 37,
  TCC_SPR_MASH = 38,
  TCC_SPR_SOULE = 39,
  TCC_NORMAL_TRAP = 50,
  TCC_MAIZE_TRAP = 51,
  TCC_COBALT_TRAP = 52,
  TCC_MAGENTA_TRAP = 53,
  TCC_VERDURE_TRAP = 54,
  TCC_STONERING = 60,
  TCC_WALLOFTHORN = 61,
  TCC_IFRIT = 62,
  TCC_MAVKA_BULLET = 63,
  TCC_VACUUM_ACTION0 = 64,
  TCC_VACUUM_ACTION4 = 65,
  TCC_EL_GUST = 70,
  TCC_EL_BLAST = 71,
  TCC_EL_AQUAPLAY = 72,
  TCC_EL_UPHEAVAL = 73,
  TCC_EL_WILD_STORM = 74,
  TCC_EL_CHILLY_AIR = 75,
  TCC_EL_CURSED_SOIL = 76,
  TCC_EL_COOLER = 77,
  TCC_EL_TROPIC = 78,
  TCC_EL_PYROTECHNIC = 79,
  TCC_EL_PETROLOGY = 80,
  TCC_EL_HEATER = 81,
  TCC_SILENT_BREEZE = 82,
  TCC_MAGMA_FLOW = 83,
  TCC_ICEMINE = 84,
  TCC_ICEMINE_1 = 85,
  TCC_RK_DRAGONBREATH_WATER = 86,
  TCC_NPC_WIDEWEB = 87,
  TCC_NPC_BURNT = 88,
  TCC_SU_LUNATIC_CARROT_BEAT = 90,
  TCC_POK_THUNDER = 91,
  TCC_BLACK_THUNDER = 94,
  TCC_BLACK_THUNDER_DARK = 95,
  TCC_ANGEL_MAGIC_CIRCLE = 96,
  TCC_ANIMAL_MAGIC_CIRCLE = 97,
  TCC_DEVIL_MAGIC_CIRCLE = 98,
  TCC_DRAGON_MAGIC_CIRCLE = 99,
  TCC_FISH_MAGIC_CIRCLE = 100,
  TCC_HUMAN_MAGIC_CIRCLE = 101,
  TCC_INSECT_MAGIC_CIRCLE = 102,
  TCC_NOTHING_MAGIC_CIRCLE = 103,
  TCC_PLANT_MAGIC_CIRCLE = 104,
  TCC_UNDEAD_MAGIC_CIRCLE = 105,
};

struct EffectActor;
class TextureCache;
struct CEffectPrim;
struct matrix;

struct CRagEffect : CRenderObject {
  CRagEffect();
  ~CRagEffect() override;
  bool OnProcess() override;

  CEffectPrim* LaunchEffectPrim(int type, vector3d deltaPos);

  void InitEZ2STRFrame();
  void SpawnBlurAfterimage();
  void SpawnHallucinationOnce();
  void SpawnHallucinationTrail();
  void SpawnActorHallucination();
  __declspec(noinline) void SpawnPaleBlur();
  __declspec(noinline) void SpawnLightBlur();
  bool ProcessEZ2STR(float x, float y, float z);
  bool Benedictio();
  bool BlastMineExplosion();
  bool FirePillar();
  bool FirePillarImpact();
  bool Gloria();
  bool Impositio();
  bool Envenom();
  bool KyrieEleison();
  bool LexAeterna();
  bool Magnus();
  bool MaximizePower();
  bool MeteorStorm();
  bool Provoke();
  bool RefineFailed();
  bool RefineSuccess();
  bool SkidTrap();
  bool Suffragium();
  bool Offertorium();
  bool FullThrottle();
  bool Angelus();
  bool AutoCounter();
  bool ClaymoreTrap();
  bool Cure();
  bool FreezingTrap();
  bool IllusionDoping();
  bool Magnificat();
  bool Mvp();
  bool WeaponPerfection();
  bool PoisonReact2();
  bool Recovery();
  bool Resurrection();
  bool LuxAnima();
  bool Sanctuary();
  bool ElementalShield();
  bool SpringTrap();
  bool FlashCombo();
  bool Thunderstorm();
  __declspec(noinline) void Fireworks();
  bool EZ2STROnlyEffect();
  bool ProcessEZ2STRC153A0();
  bool ProcessEZ2STRC3CC40();
  bool ProcessEZ2STRC3FE00();
  __declspec(noinline) bool ProcessEZ2STRC65300();
  bool ProcessEZ2STRC15990();
  bool ProcessEZ2STRC159D0();
  __declspec(noinline) bool ShieldCharge();
  void GrimToothAtk();
  void PoisonDrip();
  void Snow();
  void Entry();
  bool CartRevolution();
  void BowlingBash();
  void SonicBlowHit();
  void Exit();
  void Warp();
  __declspec(noinline) void PotionPillar(float heightSpeed, int duration);
  bool Potion_Berserk();
  __declspec(noinline) void AttackEnergy2(const char* name);
  bool LexDivina();
  void RemoveTrap();
  void Sphere();
  bool Aspersio();
  void Blessing();
  void Bottom();
  void BloodDrain();
  void FireBall();
  void FireSparks();
  void BeginAsura(char kind);
  void SkyCloud(char kind);
  void TexturedClassChange(char kind);
  void FrostDiver(char type);
  void GrimTooth();
  void Hit4();
  void IceWall();
  void IncAgiDex();
  void IncAgility();
  void SoulStrike(char F1);
  void SpearBmr();
  void SprayPond();
  void WaterBall2();
  void Yufitel(char F1);
  void AirTexture(const char* name);
  void EnergyDrain2();
  void TexturedOrbitDust(const char* name, char rise, char kind);
  void WeddingBurst(const char* name, char silent);
  void ThunderFreeze(int unused);
  bool PartyEffectVisible();
  void RenderAniClip(EZeffectClip* clip, const EZeffectTransform* transform, int count, const matrix& view);
  void LineStreakTextured(std::int16_t kind, const char* name);
  void TexturedTumble(const char* name, char unused);
  void PokBurst();
  void TexturedComet(const char* name, char kind);
  void WhiteSpray(char kind);
  void BlueRingStack();
  void ElectricArc(char kind, std::int16_t);
  void TexturedCrossStaged(const char* name, char level);
  void TexturedShieldThrow(const char* name);
  void LineStreakKind(std::int16_t kind);
  void LineStreak(std::int16_t kind);
  void TexturedScatterArc(const char* name, std::int16_t angle, char phase);
  void TexturedLateDrop(const char* name);
  void TexturedGlow(const char* name, char size);
  void TexturedCrossKind(const char* name, char level);
  __declspec(noinline) void ThunderSparks();
  void SonicWave(char sonic);
  void TexturedSlashLevel(const char* name, char kind);
  void TexturedRain(const char* name, char kind);
  void TexturedCrossFade(const char* name);
  void TexturedCrossLevel(const char* name, char level);
  void TexturedCross(const char* name, char kind);
  void TexturedOrbit(const char* name);
  void TexturedSlashCross(const char* name);
  void TexturedHalo(const char* name, char kind);
  void TexturedFlare(const char* name, char size, float, float);
  void TexturedSwirl(unsigned char clockwise, const char* name);
  __declspec(noinline) void TexturedBeams(const char* name, char flag);
  void TexturedSlashWave(const char* name, char kind);
  void HealRingSparkle(const char* name, char type);
  void TexturedSprayKind(const char* name, float spin, char kind);
  void TexturedSparkle(const char* name);
  void TexturedColumn(const char* name, char kind);
  void KyrieGuard(const char* name, char kind);
  void TexturedSlam(const char* name, std::int16_t kind, char unused);
  void BubbleSpiral(std::int16_t angle, const char* unused, char flag);
  void BubbleSpiralKind(std::int16_t angle, const char* unused, char kind);
  void FeatherRing(const char* name, std::int16_t angle, char large);
  void FeatherBurst(const char* name, std::int16_t angle, char unused);
  __declspec(noinline) void SlashFan(std::int16_t reverse);
  void TexturedLevelRing(const char* name, int process, char level);
  void TexturedSpray(const char* name);
  void TexturedMark(const char* name, char kind);
  void TexturedSlashFan(const char* name);
  void TrackCloud(char kind);
  void TrackTargetWide();
  void TrackTarget();
  void TexturedQuadSpin(const char* name, char phase, char kind);
  void TexturedFourRing(const char* name, char kind);
  void TexturedSkillIcon(const char* name, std::int16_t level, std::int16_t mode);
  void TexturedDoubleRing(const char* name, char level);
  __declspec(noinline) void WaterBall();
  void BlackMaximize(const char* name);
  __declspec(noinline) void TexturedPair(const char* name);
  __declspec(noinline) void PurpleSlash(int angle);
  void TexturedDrop(const char* name, char flag);
  __declspec(noinline) void TexturedDualSpin(const char* first, const char* second, int unused);
  __declspec(noinline) void TexturedScatterLow(const char* name, char flag);
  __declspec(noinline) void TexturedScatter(const char* name, char flag);
  __declspec(noinline) void TexturedSpiralFade(const char* name, int unused1, int unused2);
  __declspec(noinline) void TexturedSpiralTall(const char* name, int unused1, int unused2);
  __declspec(noinline) void TexturedSpiralSmall(const char* name, int unused1, int unused2);
  void TexturedBeam(char flag, const char* name);
  void ColoredFlash(unsigned char flag, unsigned char red, unsigned char green, unsigned char blue);
  __declspec(noinline) void TexturedSpin(const char* name);
  __declspec(noinline) void TexturedSpiral(const char* name, int unused1, int unused2);
  __declspec(noinline) void TexturedRise(const char* name, char large);
  __declspec(noinline) void TexturedBurst(const char* name);
  __declspec(noinline) void RingStack(char white);
  void TexturedPulse(const char* name);
  void ShockwaveRing(std::int16_t angle);
  __declspec(noinline) void GROUNDSAMPLE();
  __declspec(noinline) void CALLZONE(const char* name);
  __declspec(noinline) bool JobLvUp50_2(short angle);
  bool RunStop(short angle);
  void SMA(char flag);
  __declspec(noinline) bool JobLvUp50(int angle);
  __declspec(noinline) void Map_Pika(const char* name);
  __declspec(noinline) void SaintWing(const char* name);
  __declspec(noinline) void FirstAid();
  void GRANDCROSS2(char flag);
  void Magnum2(const char* name);
  void Map_MagicZone(const char* name, char type);
  __declspec(noinline) void Demonstration();
  void NpcStop(char type);
  __declspec(noinline) void Bubble_Drop();
  void Ghost(char type);
  void Bottom_Out(const char* name, char kind);
  __declspec(noinline) void RingSpinBurst();
  __declspec(noinline) void POISON(char flag);
  __declspec(noinline) void Rainbow(const char* name, int unused);
  __declspec(noinline) void BLIND(char flag);
  __declspec(noinline) void TexturedTwinSpin(const char* name, char kind);
  void TexturedScatterSphere(const char* name, char flag, int unused);
  __declspec(noinline) void DigitalSpace(int effectId);
  void TexturedFloatingDust(const char* name, int unused);
  void Mavka(char flag);
  void TexturedFanSweep(const char* name, char wide);
  void RisingSparkles(char colorMode);
  void TexturedSpreadFlat(const char* name, char kind);
  void WhiteRingRippleSized(char size);
  void VioletRingCloud(char type);
  void WhiteRingRipple(char size);
  void TexturedSpread(const char* name, char kind);
  void TexturedTumbleOrb(const char* name, char flag);
  void ElectricFan(const char* name, std::int16_t fade);
  void SnowFall(const char* name, char kind);
  void TexturedDoubleSpiral(const char* name, int unused1, int unused2);
  void BubbleFanSweep(const char* name, char rising);
  void TexturedTripleOrbit(const char* name);
  void TexturedRisingOrbs(const char* name, char kind);
  void TexturedForkBolt(const char* name, char flag);
  void MonsterSpriteBurst(char kind);
  void TexturedDescendingRings(const char* name, char flag);
  __declspec(noinline) void TexturedQuadSpiral(const char* name);
  void TexturedRisingPillar(const char* name, char unused);
  void CloudBurst();
  bool AgilityChange(char increase, const std::string& textureName);
  void CloudSpread();
  void FrostSplash(int, int);
  void WaterBubble(int);
  __declspec(noinline) void AssassinCloakingClear();
  void TintedRisingSparkles(char);
  void SpriteRing(char kind);
  void RocketPunch();
  void GreenRocketPunch();
  void TexturedQuadRing(std::int16_t baseAlpha, const char* name, char kind);
  void TexturedTwinkleRing(const char* name, char level);
  void TetraVortexPillar(char kind);
  void BlueFireballVolley();
  void PaleFireballVolley();
  __declspec(noinline) void TeleportRings(const char* name, std::int16_t level);
  void AlphaCenterStream();
  void CloudDrift();
  __declspec(noinline) void NotifyGameMode(char value);
  void ScatterItemIcons(char kind);
  void Vallentine(char kind);
  void TexturedSpinShards(const char* name, char kind);
  void HealCloudRings();
  void WhiteLightSparkle(char kind);
  void FrostScatter(char swapAxes, char narrow);
  void AlphaDownRipples(const char* name, char kind);
  __declspec(noinline) bool Concentration();
  __declspec(noinline) bool FirePillarBomb();
  bool ProcessEZ2STRAtTarget();
  __declspec(noinline) bool TwoHandQuicken();
  __declspec(noinline) void SageMagicRod();
  void SakuraFireArrow();
  void TorchDustRing(const char* name, char kind, std::int16_t angle);
  void BeginSpellSwirl(int, const char*, char alpha);
  void SevereRainstormCylinder(int, const char*, char alpha, float distance);
  __declspec(noinline) void AssassinCloaking();
  bool ProcessEZ2STRRaised();
  void LockOnMarker();
  void MagnumBreak();
  void NapalmFragments();
  void StoneCurseRing();
  void SnowDrift(char flag);
  void ElectricRingEarly(char kind, std::int16_t angle);
  void ElectricRing(char kind, std::int16_t angle);
  void ElectricRingLate(char kind, std::int16_t angle);
  void WhiteSparks(char kind);
  void AlphaCenterTrail();
  void Waterfall(const char* name, char flag, char tall, char variant);
  void YufitelHit(char kind);
  __declspec(noinline) void TexturedPulseKind(const char* name, char kind);
  void EarthSpike(char type);
  void Sightrasher();
  void RingBurstSparks();
  void FireArrow();
  void BlitzBeat();
  bool GlassWall();
  void Portal();
  void TANJI2();
  void TEIHIT2();
  void ShieldBoomerang3(const char* name);
  void ParticleTime(const char* name, char kind);
  void ThrowItem(const char* name, char kind);
  __declspec(noinline) void Bottom_Music(const char* name, char kind);
  void IceArrow();
  void Flasher();
  void SuperAngel(char type, int dummy = 0);
  void WarpZone();
  void Enhance();
  void HealSP();
  void Cloud11Burst(char kind);
  void White02Burst(char kind);
  void GrandCrossRings(short angle, char kind);
  void WaterfallSheets(char first, char second, char third);
  void EmpShockBurst(const char* name, char flag);
  void TexturedMagicRing(const char* name, char kind);
  void TexturedBlueRing(const char* name);
  void SonicSlashFan(char kind);
  void IncAgilityCenter(char kind);
  void RingRedPulse(const char* name, float x, float z);
  void LineStreakLayered(short kind);
  void SuperSlashFan(char count, char value);
  void SuperSlashSpread(char count, char value);
  void TexturedStorm2(const char* name, char kind);
  void TorchRedRing(char kind);
  void TexturedSlashAir(const char* name, char size, char phase);
  void Aqua();
  void Banjjakii();
  void Barrier();
  void BeginSpell2();
  void BeginSpell3();
  void BeginSpell4();
  void BeginSpell5();
  void BeginSpell6();
  void BeginSpell7();
  void BeginSpell();
  void BeginSpell8();
  void BeginSpell9();
  void BeginSpellEarthDrive();
  void DragonSmoke();
  void Thunderstorm2();
  void ChangeCold();
  void ChangeDark();
  void ChangeEarth();
  void ChangeFire();
  void ChangeFlame();
  void ChangeHoly();
  void ChangePoison();
  void ChangeWind();
  void Cone();
  void CurseAttack();
  void DarkBreath();
  bool FireHit();
  void FireIvy();
  void FireSplashHit();
  bool Lord();
  void Party();
  void PoisonHit();
  bool Potion_Con();
  bool Potion_();
  bool Quagmire();
  void ReadyPortal();
  bool RepairWeapon();
  void Revive();
  void Ruwach();
  bool ShockWave();
  void Smoke();
  void SonicBlow();
  bool Splasher();
  bool SuiExplosion();
  void Teleportation();
  void TopRank();
  void Torch();
  void VenomDust2();
  bool VenomDust();
  void Bash();
  void Bottom2();
  bool Coin();
  void ColdHit();
  void DecAgility();
  void EnchantPoison2();
  void Endure();
  void FrostDiver2();
  void HasteUp();
  void Hit1();
  void Hit2(int option);
  void Hit3();
  void HitDark();
  bool Signum();
  void Steal();
  void TurnUndead();
  void WaterBallBurst();

  void ErasePrimitiveRange(std::list<EffectPrimitiveState*>::iterator* out, std::list<EffectPrimitiveState*>::iterator first, std::list<EffectPrimitiveState*>::iterator last);
  void RedParticleSpray(int count);
  void Hit5();
  void Hit6();
  void StoneWall();
  void ShadedFireballVolley();
  void BlueRingWave();
  bool GlassWallRising(const char* name);
  void QuadRingStack(const char* name);
  void QuadRingStackSized(const char* name, char kind);
  void TripleRingStack(const char* name, char large);
  void WideTripleRingStack(const char* name);
  void BeginAsura2(int);
  void WhiteSparkStreak(char kind);
  void WhiteSparkRing(char kind);
  void WhiteLightTrail(const char* name, char kind);
  void ElementalOrbit(char kind);
  void WhiteRingWave();
  void Detoxication();
  void PoisonAttack(char flag);
  __declspec(noinline) void StoneSpike();
  void Maple();
  void Sakura();
  void CHIMTO(char flag);
  void TANJI();
  void Gravitation();
  __declspec(noinline) void ForestLight(const char* name, char flag);
  void SandScatter();
  void Sight();
  void AlphaCenterRise();
  bool Potion_Awakening();
  void StatusIconColumn();
  bool StormGust();
  void TexturedSkillAura(char type);
  __declspec(noinline) void TexturedMagicRing(char type);
  void TexturedRisingRing(const char* name);
  bool TexturedRisingRingStages(const char* name, char level);
  void TexturedGroundRing(const char* name, char flag, float unused1, float unused2);
  void TexturedQuadRingSized(std::int16_t baseAlpha, const char* name, char kind);
  __declspec(noinline) void WhiteYellowRings();
  __declspec(noinline) void BlueSpellRings();
  __declspec(noinline) void WhiteSpellRings();
  __declspec(noinline) void TexturedSpellRings(const char* name);
  __declspec(noinline) void BlackSpellRings(char silent);
  void TexturedFireWall(const char* name, int unused);
  __declspec(noinline) void TeleportSpiral(const char* name);
  void TexturedAura(const char* name, char kind);
  void PortalRings();
  void HealBurst(const char* name, char flag);
  void RisingPokOrbs(const char* name, char kind);
  void FreezingCircle(char kind);
  void TorchDust(char kind);

  void Render(int argument) override;
  std::uint32_t GetStateFlags() override;
  virtual bool OnProcess2();
  virtual bool OnProcess3();
  virtual void SendMsg(CGameObject* sender, std::int64_t message, std::int64_t first, std::int64_t second, std::int64_t third);
  virtual void Init(EffectActor* parent, int id, vector3d deltaPos);
  void LoadScene(const char* name);
  virtual int GetDuration();
  void Sight2();
  bool KingsGrace();
  void BubbleSpiralPair();
  void BeginSpellFireRing();
  void Escape();
  bool ShockWave2();
  void TerrainVenomDust();
  void TerrainMagicCircle();
  void ElementalOrbitSquares(char kind);
  virtual void SetStateDuration(int duration);

  /* 0138 */ EffectActor* parent;
  /* 013C */ float param[4];
  /* 014C */ float longitude;
  /* 0150 */ float latitude;
  /* 0154 */ float tlvertX;
  /* 0158 */ float tlvertY;
  /* 015C */ float tlvertZ;
  /* 0160 */ std::uint32_t defZ;
  /* 0164 */ std::uint32_t isDirection;
  /* 0168 */ int type;
  /* 016C */ int level;
  /* 0170 */ std::uint32_t flag;
  /* 0174 */ int count;
  /* 0178 */ std::int32_t stateCnt;
  /* 017C */ int duration;
  /* 0180 */ vector3d deltaPos{0.0f, 0.0f, 0.0f};
  /* 018C */ vector3d deltaPos2{0.0f, 0.0f, 0.0f};
  /* 0198 */ vector3d deltaPos3{0.0f, 0.0f, 0.0f};
  /* 01A4 */ std::list<CEffectPrim*> primList;
  /* 01AC */ RagEffectSegment objSeg[20];
  /* 07EC */ CRes* resource;
  /* 07F0 */ EZeffectData* resourceData;
  /* 07F4 */ EZeffectTransform transforms[128];
  /* 41F4 */ RagEffectFace vertices[512];
  /* 119F4 */ int currentLayer;
  /* 119F8 */ int endLayer;
  /* 119FC */ bool layerDrawn[128];
  /* 11A7C */ int currentKey[128];
  /* 11C7C */ int loopCount;
  /* 11C80 */ int loopLimit;
  /* 11C84 */ CEffectPrim* lastPrim;
  /* 11C88 */ std::int32_t colorChannels[4];
  /* 11C98 */ unsigned char forceRender;
  /* 11C99 */ unsigned char padding_11C99[3];
  /* 11C9C */ std::uint32_t tag;
  /* 11CA0 */ unsigned char visibilityFlags;
  /* 11CA1 */ unsigned char padding_11CA1[7];
};


#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CRagEffect) == 0x11CA8);
static_assert(offsetof(CRagEffect, parent) == 0x138);
static_assert(offsetof(CRagEffect, primList) == 0x1A4);
static_assert(offsetof(CRagEffect, objSeg) == 0x1AC);
static_assert(offsetof(CRagEffect, transforms) == 0x7F4);
static_assert(offsetof(CRagEffect, loopLimit) == 0x11C80);
#endif

#endif
