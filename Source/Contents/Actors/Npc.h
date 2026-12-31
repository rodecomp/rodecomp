#ifndef RAGNAROK_SOURCE_CONTENTS_ACTORS_NPC_H
#define RAGNAROK_SOURCE_CONTENTS_ACTORS_NPC_H

#include "Contents/Actors/GameActor.h"

class UIPcGage;
class UIPlayerGage;

class CNpc : public CGameActor {
public:
  CNpc();
  ~CNpc() override;
  bool OnProcess() override;
  void SendMsg(
    CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
  ) override;
  void Render(int argument) override;
  void SetState(int state, bool unused) override;
  void RegisterPos() override;
  void UnRegisterPos() override;
  void SetSprAct(int job, int value, int unused) override;
  void SetSprJob(int value) override;
  void SetSprHead(int value) override;
  void SetSprWeapon(std::int64_t weapon) override;
  void SetSprAccessoryBottom(int value) override;
  void SetImfFileName() override;

  void UpdateGaugeWindows();
  void CloseGaugeWindows();
  void UpdateQuestMarker();
  void LaunchPeriodicEffect();
  void UpdateSummonAlpha();
  bool IsSummon() const;
  void Init();

  /* 0410 */ float boundsLeft;
  /* 0414 */ float boundsTop;
  /* 0418 */ float boundsRight;
  /* 041C */ float boundsBottom;
  /* 0420 */ int npcState;
  /* 0424 */ std::uint32_t effectTick;
  /* 0428 */ int appearanceInitialized;
  /* 042C */ UIPlayerGage* playerGaugeWindow;
  /* 0430 */ UIPcGage* pcGaugeWindow;
  /* 0434 */ CGameObject* attachedEffect;
  union {
    /* 0438 */ int packedQuestMarker;
    /* 0438 */ std::int16_t questMarkerTypeAndIcon[2];
  };
  /* 043C */ int padding_043C;
};

class CCharacterRender;

class CCharacterNpc : public CNpc {
public:
  CCharacterNpc();
  ~CCharacterNpc() override;
  void SendMsg(
    CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
  ) override;
  void Render(int argument) override;
  void SetSprJob(int value) override;

  /* 0440 */ CCharacterRender* characterRender;
};

class CHalluNPC : public CNpc {
public:
  explicit CHalluNPC(CGameActor* source);
  ~CHalluNPC() override;
  void CleanUp();
  void Init();
  bool OnProcess() override;
  void SendMsg(
    CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
  ) override;
  void Render(int argument) override;

  /* 0440 */ float hallucinationOffset;
  /* 0444 */ std::uint32_t fadeStep;
  /* 0448 */ int padding_0448;
  /* 044C */ int padding_044C;
  /* 0450 */ int padding_0450;
  /* 0454 */ std::uint32_t processCount;
};

class CHalluPlant : public CNpc {
public:
  CHalluPlant();
  ~CHalluPlant() override;
  void CleanUp();
  void Init();
  bool OnProcess() override;
  void SendMsg(
    CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
  ) override;
  void Render(int argument) override;

  /* 0440 */ std::uint32_t processCount;
  /* 0444 */ int padding_0444;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CNpc) == 0x440);
static_assert(sizeof(CCharacterNpc) == 0x448);
static_assert(sizeof(CHalluNPC) == 0x458);
static_assert(sizeof(CHalluPlant) == 0x448);
static_assert(offsetof(CNpc, playerGaugeWindow) == 0x42C);
static_assert(offsetof(CNpc, effectTick) == 0x424);
static_assert(offsetof(CNpc, attachedEffect) == 0x434);
static_assert(offsetof(CNpc, packedQuestMarker) == 0x438);
static_assert(offsetof(CCharacterNpc, characterRender) == 0x440);
static_assert(offsetof(CHalluNPC, fadeStep) == 0x444);
static_assert(offsetof(CHalluNPC, processCount) == 0x454);
static_assert(offsetof(CHalluPlant, processCount) == 0x440);
#endif

#endif
