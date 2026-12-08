#ifndef RAGNAROK_SOURCE_UI_ACCEPTANCE_UIJOINPARTYACCEPTWND_H
#define RAGNAROK_SOURCE_UI_ACCEPTANCE_UIJOINPARTYACCEPTWND_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Window/UIFrameWnd.h"

class UITextViewer;
struct NormalItemSlotWindow;
struct ExchangeAcceptWndInfo;

class UIChooseSellBuyWnd : public UIFrameWnd {
public:
  UIChooseSellBuyWnd();
  ~UIChooseSellBuyWnd();
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  std::vector<unsigned char> GetReplayData() override;

  /* 00B4 */ std::uint32_t identity;
  /* 00B8 */ UITextViewer* viewer;

protected:
  void AddChoice(const char* name, int id, int x, int y);
  void CreateViewer(int width, int height);
};

// OFFSET: 0x008CA690
// FUNCTION: fn_48604
inline UIChooseSellBuyWnd::~UIChooseSellBuyWnd() {
}

class UIExchangeAcceptWnd : public UIChooseSellBuyWnd {
public:
  UIExchangeAcceptWnd();
  ~UIExchangeAcceptWnd() override;
  void OnCreate(int width, int height) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void StoreInfo() override;
  std::vector<unsigned char> GetReplayData() override;

  /* 00BC */ ExchangeAcceptWndInfo* saved;
};

class UIJoinPartyAcceptWnd : public UIExchangeAcceptWnd {
public:
  UIJoinPartyAcceptWnd();
  ~UIJoinPartyAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  std::vector<unsigned char> GetReplayData() override;
};

class UIAllyGuildAcceptWnd : public UIExchangeAcceptWnd {
public:
  UIAllyGuildAcceptWnd();
  ~UIAllyGuildAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
};

class UIBabyAcceptWnd2 : public UIExchangeAcceptWnd {
public:
  UIBabyAcceptWnd2();
  ~UIBabyAcceptWnd2() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  std::vector<unsigned char> GetReplayData() override;
};

class UIBabyAcceptWnd : public UIExchangeAcceptWnd {
public:
  UIBabyAcceptWnd();
  ~UIBabyAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  std::vector<unsigned char> GetReplayData() override;
};

class UICoupleAcceptWnd : public UIExchangeAcceptWnd {
public:
  UICoupleAcceptWnd();
  ~UICoupleAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
};

class UIJoinFriendAcceptWnd : public UIExchangeAcceptWnd {
public:
  UIJoinFriendAcceptWnd();
  ~UIJoinFriendAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  std::vector<unsigned char> GetReplayData() override;

  /* 00C0 */ int m_accountId;
  /* 00C4 */ int m_characterId;
};

class UIJoinGuildAcceptWnd : public UIExchangeAcceptWnd {
public:
  UIJoinGuildAcceptWnd();
  ~UIJoinGuildAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  std::vector<unsigned char> GetReplayData() override;
};

class UIMixAcceptWnd : public UIExchangeAcceptWnd {
public:
  UIMixAcceptWnd();
  ~UIMixAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  /* 00C0 */ unsigned char m_kind;
};

class UIStarPlaceAcceptWnd : public UIExchangeAcceptWnd {
public:
  UIStarPlaceAcceptWnd();
  ~UIStarPlaceAcceptWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  std::vector<unsigned char> GetReplayData() override;

  /* 00C0 */ char m_place;
};

class UIYourItemWnd : public UIExchangeAcceptWnd {
public:
  UIYourItemWnd();
  ~UIYourItemWnd() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  /* 00C0 */ int m_index;
  /* 00C4 */ int m_location;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(UIChooseSellBuyWnd) == 0xBC);
static_assert(sizeof(UIExchangeAcceptWnd) == 0xC0);
static_assert(sizeof(UIJoinPartyAcceptWnd) == 0xC0);
#endif

#endif
