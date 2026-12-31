#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECT_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECT_H

#include "Contents/Effects/Core/RagEffectState.h"
#include "Contents/Actors/RenderObject.h"

#include <list>

enum PlaySpriteKind : char {
  PSK_HAMICASTLE = 0,
  PSK_HAMIBLOOD = 1,
  PSK_ITEM_THUNDER = 2,
  PSK_ITEM_CLOUD = 3,
  PSK_ITEM_CURSE = 4,
  PSK_ITEM_ZZZ = 5,
  PSK_ITEM_RAIN = 6,
  PSK_M01 = 7,
  PSK_M02 = 8,
  PSK_M03 = 9,
  PSK_M04 = 10,
  PSK_M05 = 11,
  PSK_M06 = 12,
  PSK_M07 = 13,
  PSK_HAPGYEOK = 14,
  PSK_KIRIKAGE = 15,
  PSK_TATAMI = 16,
  PSK_KASUMIKIRI = 17,
  PSK_ISSEN = 18,
  PSK_KAEN = 19,
  PSK_DESPERADO = 20,
  PSK_LIGHTNING_S = 21,
  PSK_BLIND_S = 22,
  PSK_POISON_S = 23,
  PSK_FREEZING_S = 24,
  PSK_FLARE_S = 25,
  PSK_RAPIDSHOWER = 26,
  PSK_MAGICALBULLET = 27,
  PSK_SPREADATTACK = 28,
  PSK_TRACKING = 29,
  PSK_TRIPLEACTION = 30,
  PSK_NPC_EARTHQUAKE = 31,
  PSK_POK_LOVE = 32,
  PSK_POK_WHITE = 33,
  PSK_POK_VALEN = 34,
  PSK_POK_BIRTH = 35,
  PSK_POK_CHRISTMAS = 36,
  PSK_ITEM318 = 37,
  PSK_SPR_MASH = 38,
  PSK_SPR_SOULE = 39,
  PSK_NORMAL_TRAP = 50,
  PSK_MAIZE_TRAP = 51,
  PSK_COBALT_TRAP = 52,
  PSK_MAGENTA_TRAP = 53,
  PSK_VERDURE_TRAP = 54,
  PSK_STONERING = 60,
  PSK_WALLOFTHORN = 61,
  PSK_IFRIT = 62,
  PSK_MAVKA_BULLET = 63,
  PSK_VACUUM_ACTION0 = 64,
  PSK_VACUUM_ACTION4 = 65,
  PSK_EL_GUST = 70,
  PSK_EL_BLAST = 71,
  PSK_EL_AQUAPLAY = 72,
  PSK_EL_UPHEAVAL = 73,
  PSK_EL_WILD_STORM = 74,
  PSK_EL_CHILLY_AIR = 75,
  PSK_EL_CURSED_SOIL = 76,
  PSK_EL_COOLER = 77,
  PSK_EL_TROPIC = 78,
  PSK_EL_PYROTECHNIC = 79,
  PSK_EL_PETROLOGY = 80,
  PSK_EL_HEATER = 81,
  PSK_SILENT_BREEZE = 82,
  PSK_MAGMA_FLOW = 83,
  PSK_ICEMINE = 84,
  PSK_ICEMINE_1 = 85,
  PSK_RK_DRAGONBREATH_WATER = 86,
  PSK_NPC_WIDEWEB = 87,
  PSK_NPC_BURNT = 88,
  PSK_SU_LUNATIC_CARROT_BEAT = 90,
  PSK_POK_THUNDER = 91,
  PSK_BLACK_THUNDER = 94,
  PSK_BLACK_THUNDER_DARK = 95,
  PSK_ANGEL_MAGIC_CIRCLE = 96,
  PSK_ANIMAL_MAGIC_CIRCLE = 97,
  PSK_DEVIL_MAGIC_CIRCLE = 98,
  PSK_DRAGON_MAGIC_CIRCLE = 99,
  PSK_FISH_MAGIC_CIRCLE = 100,
  PSK_HUMAN_MAGIC_CIRCLE = 101,
  PSK_INSECT_MAGIC_CIRCLE = 102,
  PSK_NOTHING_MAGIC_CIRCLE = 103,
  PSK_PLANT_MAGIC_CIRCLE = 104,
  PSK_UNDEAD_MAGIC_CIRCLE = 105,
};

class CAbleToMakeEffect;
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
  void SpawnPaleBlur();
  void SpawnLightBlur();
  bool ProcessEZ2STR(float x, float y, float z);
  bool Benedictio();
  void BlastMine();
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
  void FireworksSound();
  bool EZ2STROnlyEffect();
  bool FireWall();
  bool StoneCurse();
  bool ProcessEZ2STRAtFeet();
  bool ShieldCharge();
  bool Freeze();
  bool Freezed();
  bool FireWall2();
  void GrimToothAtk();
  void PoisonDrip();
  void Snow();
  void Entry();
  bool CartRevolution();
  void BowlingBash();
  void SonicBlowHit();
  void Exit();
  void Warp();
  void PotionPillar(float heightSpeed, int duration);
  bool Potion_Berserk();
  void AttackEnergy2(const char* name);
  bool LexDivina();
  void RemoveTrap();
  void Sphere();
  bool Aspersio();
  void Blessing();
  void Bottom();
  void EnergyDrain();
  void FireBall();
  void FireFly();
  void BeginAsura(char kind);
  void SkyCloud(char kind);
  void PlaySprite(char kind);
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
  void Map_Particle(const char* name, char rise, char kind);
  void ColorPaper(const char* name, char silent);
  void ChookGi_N(int unused);
  bool IsEffectVisible();
  void RenderAniClip(EZeffectClip* clip, const EZeffectTransform* transform, int count, const matrix& view);
  void LineStreakTextured(std::int16_t kind, const char* name);
  void CartTermination(const char* name, char unused);
  void PokBurst();
  void SMA3(const char* name, char kind);
  void Intimidate(char kind);
  void SMA_Black2();
  void Electric2(char kind, std::int16_t);
  void MapPillar(const char* name, char level);
  void TexturedShieldThrow(const char* name);
  void Chemical3S(std::int16_t kind);
  void LineStreak(std::int16_t kind);
  void Peong(const char* name, std::int16_t angle, char phase);
  void TexturedLateDrop(const char* name);
  void BottomLightShaft(const char* name, char size);
  void LightFunnel(const char* name, char level);
  void SprinkleSand();
  void SoulBreaker(char sonic);
  void Stin2(const char* name, char kind);
  void FallingObject(const char* name, char kind);
  void GI_Explosion(const char* name);
  void GumGang2(const char* name, char level);
  void Providence(const char* name, char kind);
  void SoulLink(const char* name);
  void Stin5(const char* name);
  void GroundPicture(const char* name, char kind);
  void BottomElementalField(const char* name, char size, float, float);
  void TexturedSwirl(unsigned char clockwise, const char* name);
  void CircleLight(const char* name, char flag);
  void Stin4(const char* name, char kind);
  void HealRingSparkle(const char* name, char type);
  void RG_Coin2(const char* name, float spin, char kind);
  void LightSphere(const char* name);
  void EpiclesisTree(const char* name, char kind);
  void KyrieGuard(const char* name, char kind);
  void HaloPicture(const char* name, std::int16_t kind, char unused);
  void BeginSpell_150(std::int16_t angle, const char* unused, char flag);
  void BeginSpell_N1(std::int16_t angle, const char* unused, char kind);
  void SphereWind(const char* name, std::int16_t angle, char large);
  void Baby(const char* name, std::int16_t angle, char unused);
  void Chemical2(std::int16_t reverse);
  void GroundShockWave(const char* name, int process, char level);
  void RG_Coin(const char* name);
  void Whirlwind(const char* name, char kind);
  void Stin(const char* name);
  void LineLink(char kind);
  void LineLink3();
  void LineLink2();
  void Bash3D(const char* name, char phase, char kind);
  void SquareLightWalls(const char* name, char kind);
  void TexturedSkillIcon(const char* name, std::int16_t level, std::int16_t mode);
  void Level99GroundGlow(const char* name, char level);
  void WaterBall();
  void Guard2(const char* name);
  void SaintWing(const char* name);
  void SoulBreaker2(int angle);
  void BottomReverb(const char* name, char flag);
  void WaterFade(const char* first, const char* second, int unused);
  void TEIHIT3(const char* name, char flag);
  void TEIHIT1(const char* name, char flag);
  void DQ9_Charge4(const char* name, int unused1, int unused2);
  void DQ9_Charge3(const char* name, int unused1, int unused2);
  void DQ9_Charge2(const char* name, int unused1, int unused2);
  void Chemical_V(char flag, const char* name);
  void ColoredFlash(unsigned char flag, unsigned char red, unsigned char green, unsigned char blue);
  void Bottom_Hermode(const char* name);
  void DQ9_Charge(const char* name, int unused1, int unused2);
  void Foot(const char* name, char large);
  void AttackEnergy(const char* name);
  void FirePillarOn(char white);
  void HalfSphere(const char* name);
  void ChemicalProtection(std::int16_t angle);
  void GROUNDSAMPLE();
  void CALLZONE(const char* name);
  bool Kaizel(short angle);
  bool RunStop(short angle);
  void SMA(char flag);
  bool JobLvUp50(int angle);
  void Map_Pika(const char* name);
  void FrostMysty(const char* name);
  void FirstAid();
  void GRANDCROSS2(char flag);
  void Magnum2(const char* name);
  void Map_MagicZone(const char* name, char type);
  void Demonstration();
  void NpcStop(char type);
  void Bubble_Drop();
  void Ghost(char type);
  void Bottom_Out(const char* name, char kind);
  void RingSpinBurst();
  void POISON(char flag);
  void Rainbow(const char* name, int unused);
  void BLIND(char flag);
  void BeginSpell_N2(const char* name, char kind);
  void PrimeCharge(const char* name, char flag, int unused);
  void DigitalSpace(int effectId);
  void RainParticle(const char* name, int unused);
  void Mavka(char flag);
  void NewSonicWave(const char* name, char wide);
  void RisingSparkles(char colorMode);
  void LightBeams(const char* name, char kind);
  void GroundRipplesTinted(char color);
  void Portal2(char type);
  void GroundRipples(char colorMode);
  void TetraVortexBeams(const char* name, char kind);
  void LinkParticle(const char* name, char flag);
  void InfraredScan(const char* name, std::int16_t direction);
  void FrostMistySnow(const char* name, char kind);
  void SelfScroll(const char* name, int unused1, int unused2);
  void BubbleFanSweep(const char* name, char rising);
  void GradiusLaser(const char* name);
  void TexturedRisingOrbs(const char* name, char kind);
  void FlyingNotes(const char* name, char flag);
  void MonsterSpriteBurst(char kind);
  void Stretch(const char* name, char flag);
  void TheOneFighterRises(const char* name);
  void GThunder(const char* name, char unused);
  void TripleAttack4();
  bool StatusChange(char increase, const std::string& textureName);
  void DarkPiercing();
  void WaterSmoke(int, int);
  void WaterfallAni(int);
  void ShadowForm();
  void Enervation(char);
  void SprLightPrint(char kind);
  void RocketPunch();
  void GreenRocketPunch();
  void CastingWall(std::int16_t baseAlpha, const char* name, char kind);
  void CirclePower2(const char* name, char level);
  void TetraVortexPillar(char kind);
  void FireBall4();
  void FireBall5();
  void Teleportation2(const char* name, std::int16_t level);
  void TripleAttack3();
  void TripleAttack();
  void SayRandomLine(char value);
  void Twilight(char kind);
  void Vallentine(char kind);
  void WanderingNotes(const char* name, char kind);
  void Wind();
  void YellowFly(char kind);
  void WaterfallSpray(char swapAxes, char narrow);
  void WarpZone2(const char* name, char kind);
  bool Concentration();
  bool CrashEarth();
  bool Suicide();
  bool TwoHandQuicken();
  void SageMagicRod();
  void Kouenka();
  void Bottom_Ani(const char* name, char kind, std::int16_t angle);
  void BeginSpellSwirl(int, const char*, char alpha);
  void SevereRainstormCylinder(int, const char*, char alpha, float distance);
  void AssassinCloaking();
  bool LightBolt();
  void LockOnMarker();
  void MagnumBreak();
  void NapalmBeat();
  void OverThrust();
  void ColdThrow(char flag);
  void Electric3(char kind, std::int16_t angle);
  void Electric4(char kind, std::int16_t angle);
  void Electric(char kind, std::int16_t angle);
  void HitLine(char kind);
  void TripleAttack2();
  void Waterfall(const char* name, char flag, char narrow, char variant);
  void YufitelHit(char kind);
  void TexturedPulseKind(const char* name, char kind);
  void EarthSpike(char type);
  void Sightrasher();
  void Pierce();
  void FireArrow();
  void BlitzBeat();
  bool GlassWall();
  void Portal();
  void TANJI2();
  void TEIHIT2();
  void ShieldBoomerang3(const char* name);
  void ParticleUp(const char* name, char kind);
  void ThrowItem(const char* name, char kind);
  void Bottom_Music(const char* name, char kind);
  void IceArrow();
  void Flasher();
  void SuperAngel(char type, int dummy = 0);
  void WarpZone();
  void Enhance();
  void HealSP();
  void TurningClouds(char kind);
  void HitLine4(char kind);
  void GrandCrossRings(short angle, char kind);
  void WaterfallSheets(char first, char second, char third);
  void CirclePower(const char* name, char flag);
  void SongAreaSheets(const char* name, char kind);
  void SMA2(const char* name);
  void EnergyDrain3(char kind);
  void AgiUp(char kind);
  void HeartCastingPillar(const char* name, float x, float z);
  void Chemical3(short kind);
  void GumGang(char count, char value);
  void DoubleGumGang(char count, char value);
  void SoulLight(const char* name, char kind);
  void FireThrow(char kind);
  void FlowerCast(const char* name, char size, char phase);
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
  void BeginSpellEarthGrave();
  void BeginSpellRingYellow();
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
  bool Potion_Awakening();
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

  void BloodDrain(int count);
  void Hit5();
  void Hit6();
  void StoneWall();
  void FireBall2();
  void ReadyPortal2();
  bool GlassWallRising(const char* name);
  void GuardWall(const char* name);
  void QuadRingStackSized(const char* name, char kind);
  void Level99(const char* name, char green);
  void Map_MagicZoneRings(const char* name);
  void SoulLinkWords(int);
  void HitLine3(char kind);
  void HitLine5(char kind);
  void PeongUp(const char* name, char kind);
  void ChookGi(char kind);
  void GlassWallRipples();
  void Detoxication();
  void PoisonAttack(char flag);
  void HeavensDrive();
  void Maple();
  void Sakura();
  void CHIMTO(char flag);
  void TANJI();
  void Gravitation();
  void ForestLight(const char* name, char flag);
  void SandWind();
  void Sight();
  void SummonSlave();
  bool Potion_Berserk2();
  void StatusIconColumn();
  bool StormGust();
  void TexturedSkillAura(char type);
  void BigPortal(char type);
  void BlackDevil(const char* name);
  bool GlassWall3(const char* name, char level);
  void WaterBarrier(const char* name, char flag, float unused1, float unused2);
  void TexturedQuadRingSized(std::int16_t baseAlpha, const char* name, char kind);
  void AuraBlade();
  void BlueSpellRings();
  void GreenSpellRings();
  void PinkSpellRings(const char* name);
  void BlackSpellRings(char silent);
  void AcidDemon(const char* name, int unused);
  void Exit2(const char* name);
  void FacingTexture(const char* name, char kind);
  void Entry2();
  void HealBurst(const char* name, char flag);
  void RisingPokOrbs(const char* name, char kind);
  void FloatingMotes(char kind);
  void TorchDust(char kind);

  void Render(int argument) override;
  std::uint32_t GetStateFlags() override;
  virtual bool OnProcess2();
  virtual bool OnProcess3();
  virtual void SendMsg(CGameObject* sender, std::int64_t message, std::int64_t first, std::int64_t second, std::int64_t third);
  virtual void Init(CAbleToMakeEffect* parent, int id, vector3d deltaPos);
  void LoadStrFile(const char* name);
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

  /* 0138 */ CRenderObject* parent;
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
  /* 0170 */ int flag;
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
  /* 11C9C */ int tag;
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
