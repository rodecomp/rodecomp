#ifndef RAGNAROK_SOURCE_CONTENTS_CASHEMOTION_CASHEMOTIONACTIONS_H
#define RAGNAROK_SOURCE_CONTENTS_CASHEMOTION_CASHEMOTIONACTIONS_H

class ICashEmotionAction {
public:
  virtual ~ICashEmotionAction();
  virtual bool Execute(int packId, int argument) = 0;

  bool ExecuteNamed(const char* name);
};

class CCashEmotionAction_Play : public ICashEmotionAction {
public:
  __declspec(noinline) CCashEmotionAction_Play();
  ~CCashEmotionAction_Play() override;
  bool Execute(int packId, int emotionId) override;
  void RefreshSpecialEmotions();

protected:
  /* 0004 */ int m_diceEmotion;
  /* 0008 */ int m_yutEmotion;
};

class CCashEmotionAction_Register : public ICashEmotionAction {
public:
  // INLINED
  CCashEmotionAction_Register() {
  }
  ~CCashEmotionAction_Register() override;
  bool Execute(int packId, int emotionId) override;
};

class CCashEmotionAction_SelectedUnPurchasedPack : public ICashEmotionAction {
public:
  // INLINED
  CCashEmotionAction_SelectedUnPurchasedPack() {
  }
  ~CCashEmotionAction_SelectedUnPurchasedPack() override;
  bool Execute(int packId, int argument) override;
};

#endif
