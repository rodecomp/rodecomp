#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_MONSTERSKILLEFFECTS_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_SKILLS_MONSTERSKILLEFFECTS_H

#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Particles/Particle.h"

#include <cstddef>
#include <list>
#include <map>
#include <string>
#include <utility>
#include <vector>

class CParticle;
class CEZ2STRParticle;
class CSpriteParticle;
class CRenderObject;

struct EffectOffset : vector3d {
  // INLINED
  EffectOffset() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
  }

  using vector3d::operator=;
};

class CCrimsonArrowEffect : public CEffect {
public:
  CCrimsonArrowEffect();
  ~CCrimsonArrowEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;

  /* 00CC */ CEZ2STRParticle* emitter;
};

class CRootTwistEffect : public CEffect {
public:
  CRootTwistEffect();
  ~CRootTwistEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void InitEvents() override;
  void Close() override;

  /* 00CC */ std::vector<CSpriteParticle*> emitters;
};

class CSpriteMableEffect : public CEffect {
public:
  CSpriteMableEffect();
  ~CSpriteMableEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;

  /* 00CC */ std::vector<CSpriteParticle*> emitters;
};

class CStemSpearEffect : public CEffect {
public:
  CStemSpearEffect();
  ~CStemSpearEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;

  /* 00CC */ std::vector<CSpriteParticle*> emitters;
};

class CSvgSpiritEffect : public CEffect {
public:
  CSvgSpiritEffect();
  ~CSvgSpiritEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;

  /* 00CC */ CSpriteParticle* emitter;
};

class CTunaPartyEffect : public CEffect {
public:
  CTunaPartyEffect();
  ~CTunaPartyEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;

  /* 00CC */ std::vector<CSpriteParticle*> emitters;
};

class CCurseOfCubeEffect : public CEffect {
public:
  CCurseOfCubeEffect();
  ~CCurseOfCubeEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void UpdateParticle(CEZ2STRParticle* emitter);
  virtual void SpawnStart();
  virtual void SpawnLoop();
  virtual void SpawnShock();
  void Restart();

  /* 00CC */ std::vector<CEZ2STRParticle*> emitters;
  /* 00D8 */ int spawnPhase;
  /* 00DC */ float viewOffsetX;
  /* 00E0 */ float viewOffsetY;
  /* 00E4 */ float viewOffsetZ;
};

class CWarningPlaneEffect : public CEffect {
public:
  CWarningPlaneEffect();
  ~CWarningPlaneEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void AddPlane(vector3d position);
  void ProcessEmitter(CParticle* particle);
  void RenderEmitter(CParticle* particle);

  /* 00CC */ std::vector<CParticle*> emitters;
  /* 00D8 */ unsigned char fadingIn;
  /* 00D9 */ unsigned char padding_00D9[3];
  /* 00DC */ unsigned int expireTime;
};

class CCylinderEffect : public CEffect {
public:
  CCylinderEffect();
  ~CCylinderEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void SpawnParticles();
  __forceinline void RenderParticle(CParticle* particle);
  void UpdateParticle(CParticle* particle);

  /* 00CC */ unsigned int startTime;
  /* 00D0 */ std::vector<CParticle*> emitters;
};

class CDancingKnifeEffect : public CEffect {
public:
  CDancingKnifeEffect();
  ~CDancingKnifeEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void SpawnFirstStrike();
  void SpawnSecondStrike();
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ std::vector<CEZ2STRParticle*> emitters;
  /* 00D8 */ std::vector<CEZ2STRParticle*> secondStrikeEmitters;
  /* 00E4 */ unsigned char secondStrike;
  /* 00E5 */ unsigned char padding_00E5[3];
};

class CEternalSlashAttackEffect : public CEffect {
public:
  CEternalSlashAttackEffect();
  ~CEternalSlashAttackEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void RenderEmitter(CEZ2STRParticle* emitter);
  void ProcessEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ std::vector<CEZ2STRParticle*> emitters;
};

class CEternalSlashCountEffect : public CEffect {
public:
  CEternalSlashCountEffect();
  ~CEternalSlashCountEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;

  /* 00CC */ CEZ2STRParticle* emitter;
};

class CFallenAngelEffect : public CEffect {
public:
  CFallenAngelEffect();
  ~CFallenAngelEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void SetPosition(vector3d position);
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ CEZ2STRParticle* emitter;
  /* 00D0 */ float startX;
  /* 00D4 */ float startY;
  /* 00D8 */ float startZ;
};

class CFloralFlareRoad : public CEffect {
public:
  CFloralFlareRoad();
  ~CFloralFlareRoad() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ CEZ2STRParticle* emitter;
  /* 00D0 */ std::vector<CEZ2STRParticle*> emitters;
};

class CFootprintEffect : public CEffect {
public:
  CFootprintEffect();
  ~CFootprintEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  bool IsVisible() override;
  void Close() override;
  CParticle* SpawnFootprint();

  /* 00CC */ std::list<CParticle*> emitters;
  /* 00D4 */ std::pair<std::string, std::string> textures;
  /* 0104 */ int padding_0104;
  /* 0108 */ double stepDistance;
  /* 0110 */ unsigned char leftFoot;
  /* 0111 */ unsigned char padding_0111[3];
  /* 0114 */ vector3d lastPosition;
  /* 0120 */ float lastGroundHeight;
  /* 0124 */ int padding_0124;
};

class CFootprintStrEffect : public CEffect {
public:
  CFootprintStrEffect();
  ~CFootprintStrEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  bool IsVisible() override;
  void Close() override;
  vector3d GetFootPosition();
  CEZ2STRParticle* CreateBottomEmitter(vector3d position);
  CEZ2STRParticle* CreateTopEmitter(vector3d position);
  void SpawnFootprint();
  bool ProcessEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ std::list<CEZ2STRParticle*> emitters;
  /* 00D4 */ std::list<CEZ2STRParticle*> topEmitters;
  /* 00DC */ std::pair<std::string, std::string> bottomFiles;
  /* 010C */ std::pair<std::string, std::string> topFiles;
  /* 0140 */ double bottomScale;
  /* 0148 */ double topScale;
  /* 0150 */ double topHeight;
  /* 0158 */ double stepDistance;
  /* 0160 */ double footGap;
  /* 0168 */ unsigned char adjustAngle;
  /* 0169 */ unsigned char leftFoot;
  /* 016C */ vector3d lastPosition;
};

enum AbyssParticlePhase : int {
  ABYSS_PARTICLE_INACTIVE = 0,
  ABYSS_PARTICLE_CREATE = 1,
  ABYSS_PARTICLE_LOOP = 2,
  ABYSS_PARTICLE_DIE = 3,
};

class CFromTheAbyssEffect : public CEffect {
public:
  struct AbyssParticle {
    // INLINED
    AbyssParticle() : kind(0), emitter(nullptr) {}

    // INLINED
    template <class Kind, class Emitter>
    AbyssParticle& operator=(std::pair<Kind, Emitter>&& state) {
      kind = std::forward<Kind>(state.first);
      emitter = std::forward<Emitter>(state.second);
      return *this;
    }

    /* 0000 */ int kind;
    /* 0004 */ CEZ2STRParticle* emitter;
  };

  struct AbyssWave {
    // INLINED
    AbyssWave() : scale(0.0f) {}

    // INLINED
    AbyssWave(const float& scale, const vector3d& offset) : scale(scale), offset(offset) {}

    /* 0000 */ float scale;
    /* 0004 */ vector3d offset;
  };

  CFromTheAbyssEffect();
  ~CFromTheAbyssEffect() override;
  void CreateBall(long long index);
  void KillBall(long long index);
  void LoopBall(const long long& index, CEZ2STRParticle* previous);
  void UpdateNewBall(const long long& index, CEZ2STRParticle* emitter);
  void UpdateDyingBall(const long long& index, CEZ2STRParticle* emitter);
  void UpdateParticle(std::pair<long long, AbyssParticle> particle);
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void SetLevel(long long level);
  void OnProcess() override;
  void Open() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ unsigned char padding_00CC[4];
  /* 00D0 */ long long maxLevel;
  /* 00D8 */ long long level;
  /* 00E0 */ std::map<long long, AbyssWave> waves;
  /* 00E8 */ std::map<long long, AbyssParticle> particles;
};

class CParticle;

enum FullScreenEffectQuadrant : int {
  FULL_SCREEN_EFFECT_TOP_LEFT = 0,
  FULL_SCREEN_EFFECT_TOP_RIGHT = 1,
  FULL_SCREEN_EFFECT_BOTTOM_LEFT = 2,
  FULL_SCREEN_EFFECT_BOTTOM_RIGHT = 3,
};

class CFullScreenEffect : public CEffect {
public:
  CFullScreenEffect();
  ~CFullScreenEffect() override;
  void Open() override;
  void Render() override;
  bool IsAlive() override;
  void RenderParticle(CParticle* particle);
  void Close() override;

  /* 00CC */ std::vector<CParticle*> particles;
  /* 00D8 */ unsigned char loaded;
  /* 00D9 */ unsigned char padding_00D9[3];
};

class CPetitioEffect : public CEffect {
public:
  CPetitioEffect();
  ~CPetitioEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ std::vector<CEZ2STRParticle*> emitters;
};

class CPneumaticusProcellaEffect : public CEffect {
public:
  CPneumaticusProcellaEffect();
  ~CPneumaticusProcellaEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  double Scale() const;

  /* 00CC */ CEZ2STRParticle* emitter;
  /* 00D0 */ std::vector<CEZ2STRParticle*> emitters;
};

class CRandomHitEffect : public CEffect {
public:
  CRandomHitEffect();
  ~CRandomHitEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;

  /* 00CC */ bool active;
  /* 00CD */ unsigned char padding_00CD[3];
  /* 00D0 */ CEZ2STRParticle* emitter;
};

class CRandomOptEffect : public CEffect {
public:
  CRandomOptEffect();
  ~CRandomOptEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void SetColor(short red, short green, short blue) override;
  void SetParticleTexture(std::string name) override;
  void Close() override;
  void Init();
  void UpdateRingVertices(CParticle* particle);
  void UpdateParticle(CParticle* particle);
  void RenderParticle(CParticle* particle);

  /* 00CC */ EffectOffset offsets[2];
  /* 00E4 */ std::vector<CParticle*> particles;
};

class CRichsCoinEffect : public CEffect {
public:
  CRichsCoinEffect();
  ~CRichsCoinEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void OpenLights(int count);
  void RenderParticle(CParticle* particle);
  void ProcessCoin(CParticle* coin);
  void ProcessParticle(CParticle* particle);

  /* 00CC */ std::vector<CParticle*> particles;
  /* 00D8 */ std::vector<CParticle*> coins;
  /* 00E4 */ int coinCount;
};

class CSavageImpactEffect : public CEffect {
public:
  CSavageImpactEffect();
  ~CSavageImpactEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ CEZ2STRParticle* emitter;
  /* 00D0 */ vector3d offset;
};

class CServantWeaponEffect : public CEffect {
public:
  CServantWeaponEffect();
  ~CServantWeaponEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void SetShoot(int column);
  void SetPhantomShot(long long column);
  void SetSignShot(int column);
  void SetLoop(int column);
  void AddWeapon();
  void Shoot(int skill);
  int WeaponCount();
  bool UpdateEmitter(CEZ2STRParticle*& emitter, int column);
  void UpdateShot(int column);
  void ProcessEmitter(CEZ2STRParticle* emitter, unsigned int column);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ EffectOffset offsets[5];
  /* 0108 */ CEZ2STRParticle* emitters[3][5];
};

class CServantWeaponNewEffect : public CEffect {
public:
  CServantWeaponNewEffect();
  ~CServantWeaponNewEffect() override;
  bool IsAlive() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  void OrbitEmitter(CEZ2STRParticle* emitter);
  void AddWeapon();
  CEZ2STRParticle* CreateShot(float angle, int skill);
  CEZ2STRParticle* CreateCast(float angle);
  CEZ2STRParticle* CreateLoop(float angle);
  void Shoot(int skill);

  /* 00CC */ std::list<CEZ2STRParticle*> emitters;
  /* 00D4 */ std::list<CEZ2STRParticle*> trails;
};

class CSevereRainStorm : public CEffect {
public:
  CSevereRainStorm();
  ~CSevereRainStorm() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void Close() override;
  bool IsAlive() override;

  void FollowOwner(CEZ2STRParticle* emitter);
  void SpawnParticles();
  void SpawnCrossRain();
  void SpawnCrossRainDrop();
  void SpawnDiamondStorm();
  void SpawnGrenades();
  void SpawnBombardHits();
  void SpawnCrystalRain();
  void SpawnSevereRain();
  __declspec(noinline) void SpawnTwinklingGalaxy(int index);
  void SpawnStarCannon();
  void SpawnGalaxyStar();
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ std::list<CEZ2STRParticle*> emitters;
  /* 00D4 */ int elapsedFrames;
};

class CGaleStorm : public CEffect {
public:
  CGaleStorm();
  ~CGaleStorm() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void SpawnArrow();
  void SpawnStorm();
  void SpawnEmitters();
  void ProcessEmitter(CEZ2STRParticle* emitter);
  void RenderEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ std::vector<CEZ2STRParticle*> emitters;
  union {
    struct {
      /* 00D8 */ int countLow;
      /* 00DC */ int countHigh;
    };
    /* 00D8 */ long long count;
  };
};

class CJupitelThunderHit : public CEffect {
public:
  CJupitelThunderHit();
  ~CJupitelThunderHit() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void SpawnHit();
  void SpawnSpark();
  void ProcessEmitter(CParticle* particle);
  void ProcessHitEmitter(CParticle* particle);
  void RenderEmitter(CParticle* particle);
  void RenderHitEmitter(CParticle* particle);

  /* 00CC */ std::vector<CParticle*> emitters;
  /* 00D8 */ std::vector<CParticle*> hitEmitters;
  /* 00E4 */ std::vector<std::string> textures;
};

class CNewCloudKillEffect : public CEffect {
public:
  CNewCloudKillEffect();
  ~CNewCloudKillEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void CreateMistParticles();
  void CreateCircleParticle();
  void CreateCloudParticles();
  void CreateLightningParticle();
  void CreateSmokeParticles();
  void ResetMistParticle(CParticle* particle);
  void ResetCircleParticle(CParticle* particle);
  void ResetCloudParticle(CParticle* particle);
  void ResetLightning(CParticle* particle);
  void ResetSmokeParticle(CParticle* particle);
  void UpdateMistParticle(CParticle* particle);
  void UpdateCircleParticle(CParticle* particle);
  void UpdateCloudParticle(CParticle* particle);
  void UpdateLightningParticle(CParticle* particle);
  void UpdateSmokeParticle(CParticle* particle);
  void RenderCircleParticle(CParticle* particle);
  void RenderCloudParticle(CParticle* particle);
  void RenderSmokeParticle(CParticle* particle);
  void RenderLightningParticle(CParticle* particle);
  void RenderMistParticle(CParticle* particle);
  // INLINED
  void UpdateLightningParticleForProcess(CParticle* particle);

  /* 00CC */ std::list<CParticle*> circleEmitters;
  /* 00D4 */ std::list<CParticle*> cloudEmitters;
  /* 00DC */ std::list<CParticle*> smokeEmitters;
  /* 00E4 */ std::list<CParticle*> lightningEmitters;
  /* 00EC */ std::list<CParticle*> mistEmitters;
  /* 00F4 */ std::uint32_t circleResetTime;
  /* 00F8 */ std::uint32_t cloudResetTime;
};

// VTABLE: vt_01909
class CItemDropEffect : public CEffect {
public:
  CItemDropEffect();
  ~CItemDropEffect() override;
  void Open() override;
  void OnProcess() override;
  void Render() override;
  void DebugDumpRenderInfo(CRenderObject* object);
  bool IsAlive() override;
  void Close() override;
  void InitEvents() override;
  void OpenEmitters();
  void UpdatePosition();

  /* 00CC */ int padding_00CC;
  /* 00D0 */ int emitterCount;
  /* 00D4 */ std::vector<CEZ2STRParticle*> emitters;
  /* 00E0 */ std::string soundPath;
  /* 00F8 */ std::string soundName;
  /* 0110 */ vector3d position;
};

// VTABLE: vt_01908
class CHawkVumerangEffect : public CEffect {
public:
  CHawkVumerangEffect();
  ~CHawkVumerangEffect() override;
  void Open() override;
  void Render() override;
  bool IsAlive() override;
  void Close() override;
  void OnProcess() override;
  void RenderEmitter(CEZ2STRParticle* emitter);
  void ProcessEmitter(CEZ2STRParticle* emitter);

  /* 00CC */ std::list<CEZ2STRParticle*> emitters;
  /* 00D4 */ std::list<CEZ2STRParticle*> finishedEmitters;
  /* 00DC */ int padding_00DC;
  union {
    struct {
      /* 00E0 */ int countLow;
      /* 00E4 */ int countHigh;
    };
    /* 00E0 */ long long count;
  };
  /* 00E8 */ double angularRange;
  /* 00F0 */ vector3d orbitOffset;
  /* 00FC */ unsigned int startTime;
  /* 0100 */ vector3d targetPosition;
  /* 010C */ vector3d originPosition;
  /* 0118 */ vector3d orbitCenter;
  /* 0124 */ int padding_0124;
  /* 0128 */ double orbitRadius;
  /* 0130 */ double startAngle;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CCrimsonArrowEffect, emitter) == 0xCC);
static_assert(sizeof(CRootTwistEffect) == 0xD8);
static_assert(sizeof(CSvgSpiritEffect) == 0xD0);
static_assert(offsetof(CWarningPlaneEffect, expireTime) == 0xDC);
static_assert(offsetof(CCylinderEffect, emitters) == 0xD0);
static_assert(sizeof(CDancingKnifeEffect) == 0xE8);
static_assert(sizeof(CEternalSlashAttackEffect) == 0xD8);
static_assert(sizeof(CEternalSlashCountEffect) == 0xD0);
static_assert(sizeof(CFallenAngelEffect) == 0xDC);
static_assert(sizeof(CFromTheAbyssEffect) == 0xF0);
static_assert(offsetof(CFromTheAbyssEffect, waves) == 0xE0);
static_assert(offsetof(CFromTheAbyssEffect, particles) == 0xE8);
static_assert(sizeof(CFloralFlareRoad) == 0xDC);
static_assert(offsetof(CFootprintEffect, stepDistance) == 0x108);
static_assert(offsetof(CFootprintEffect, lastPosition) == 0x114);
static_assert(sizeof(CFootprintEffect) == 0x128);
static_assert(sizeof(CFootprintStrEffect) == 0x178);
static_assert(offsetof(CFootprintStrEffect, bottomFiles) == 0xDC);
static_assert(offsetof(CFootprintStrEffect, topFiles) == 0x10C);
static_assert(offsetof(CFootprintStrEffect, bottomScale) == 0x140);
static_assert(offsetof(CFootprintStrEffect, lastPosition) == 0x16C);
static_assert(offsetof(CFullScreenEffect, loaded) == 0xD8);
static_assert(sizeof(CFullScreenEffect) == 0xDC);
static_assert(sizeof(CPetitioEffect) == 0xD8);
static_assert(sizeof(CPneumaticusProcellaEffect) == 0xDC);
static_assert(sizeof(CRandomHitEffect) == 0xD4);
static_assert(sizeof(CRandomOptEffect) == 0xF0);
static_assert(sizeof(CRichsCoinEffect) == 0xE8);
static_assert(sizeof(CSavageImpactEffect) == 0xDC);
static_assert(sizeof(CServantWeaponEffect) == 0x144);
static_assert(sizeof(CServantWeaponNewEffect) == 0xDC);
static_assert(sizeof(CSevereRainStorm) == 0xD8);
static_assert(sizeof(CGaleStorm) == 0xE0);
static_assert(offsetof(CGaleStorm, countLow) == 0xD8);
static_assert(sizeof(CJupitelThunderHit) == 0xF0);
static_assert(offsetof(CJupitelThunderHit, textures) == 0xE4);
static_assert(sizeof(CNewCloudKillEffect) == 0xFC);
static_assert(offsetof(CNewCloudKillEffect, circleResetTime) == 0xF4);
static_assert(offsetof(CItemDropEffect, emitters) == 0xD4);
static_assert(offsetof(CItemDropEffect, position) == 0x110);
static_assert(sizeof(CItemDropEffect) == 0x11C);
static_assert(offsetof(CHawkVumerangEffect, finishedEmitters) == 0xD4);
static_assert(offsetof(CHawkVumerangEffect, targetPosition) == 0x100);
static_assert(offsetof(CHawkVumerangEffect, startAngle) == 0x130);
static_assert(sizeof(CHawkVumerangEffect) == 0x138);
#endif

#endif
