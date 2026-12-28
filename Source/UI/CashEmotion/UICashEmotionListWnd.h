#ifndef RAGNAROK_SOURCE_UI_CASHEMOTION_UICASHEMOTIONLISTWND_H
#define RAGNAROK_SOURCE_UI_CASHEMOTION_UICASHEMOTIONLISTWND_H

#include "Contents/UserData/NormalItemSlots.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/CashEmotion/UICashEmotionPackDerived.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/UIScrollWnd.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstdint>
#include <list>
#include <map>
#include <string>
#include <utility>
#include <vector>

class Timestamp;
class UICashEmotionPack_Search;
class UIBitmapButton;
class UIEditCtrl;
class UIStaticText;

enum CashEmotionSearchPackKind : char {
  CASH_EMOTION_SEARCH_PACK_BASIC = 1,
  CASH_EMOTION_SEARCH_PACK_OWNED = 2,
  CASH_EMOTION_SEARCH_PACK_UNOWNED = 3,
};

class UICashEmotionScrollBar : public UIScrollBar {
public:
  explicit UICashEmotionScrollBar();
  ~UICashEmotionScrollBar() override;

  void Paint() override;

  void SetDisabled(bool disabled);

protected:
  /* 00B4 */ bool m_disabled;
};

class UICashEmotionScrollWnd : public UIScrollWnd {
public:
  UICashEmotionScrollWnd(int width, int height, unsigned char cached);
  ~UICashEmotionScrollWnd() override;
  void OnCreate(int width, int height) override;
  void UpdateScrollRange() override;

  void Create(int width, int height);
  void AddChild(UIWindow* child);
  void UpdateScrollBars();
};

class UICashEmotionListChildWnd_Abstract : public UICashEmotionScrollWnd {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Abstract(int width, int height, unsigned char cached);
  // OFFSET: 0x007C3800
  // FUNCTION: fn_52466
  ~UICashEmotionListChildWnd_Abstract() override {
  }
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  virtual void Refresh(const char* filter) = 0;
  virtual const char* Filter() = 0;
};

class UICashEmotionListChildWnd_Basic : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Basic(int width, int height, unsigned char cached);
  ~UICashEmotionListChildWnd_Basic() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);

protected:
  /* 00B0 */ std::vector<UICashEmotionPiece*> m_items;
  /* 00BC */ ICashEmotionAction* m_selectAction;
  /* 00C0 */ ICashEmotionAction* m_playAction;
};

class UICashEmotionListChildWnd_Purchase : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Purchase(int width, int height);
  ~UICashEmotionListChildWnd_Purchase() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);
  UICashEmotionPack* FindPack(std::list<UICashEmotionPack*>& packs, int packId);
  void UpdateExpiry(int packId, Timestamp* expiry);

protected:
  /* 00B0 */ std::vector<UICashEmotionPack*> m_items;
  /* 00BC */ ICashEmotionAction* playAction;
  /* 00C0 */ std::string m_filter;
};

class UICashEmotionListChildWnd_Search : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_Search(int width, int height);
  ~UICashEmotionListChildWnd_Search() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);
  void AddResults(char type, const std::vector<std::pair<int, int>>& results, int& y);

protected:
  /* 00B0 */ std::vector<UICashEmotionPack_Search*> m_items;
  /* 00BC */ ICashEmotionAction* m_action;
  /* 00C0 */ std::string m_filter;
};

class UICashEmotionListChildWnd_UnPurchased : public UICashEmotionListChildWnd_Abstract {
public:
  __declspec(noinline) UICashEmotionListChildWnd_UnPurchased(int width, int height);
  ~UICashEmotionListChildWnd_UnPurchased() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Refresh(const char* filter) override;
  const char* Filter() override;

  void Create(int width, int height);
  UICashEmotionPack_Unpurchase* FindPack(std::list<UICashEmotionPack_Unpurchase*>& packs, int packId);
  void UpdateExpiry(int packId, Timestamp* expiry);
  void SelectPack(int packId);

protected:
  /* 00B0 */ std::vector<UICashEmotionPack_Unpurchase*> m_items;
  /* 00BC */ std::string m_filter;
};

class UICashEmotionListWnd : public UIFrameWnd {
public:
  UICashEmotionListWnd();
  ~UICashEmotionListWnd() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  UIBitmapButton* CreateButton(int x, int y, int width, int height, int id, const char* format, bool hasDisabled);
  void RefreshCurrentList();
  void ShowPack(int packId);
  int SendPurchaseRequest();
  void RefreshPackLists();
  void ResetLists();
  int SetPeriod(int packId);
  void SetTab(char tab);
  void SelectTab(char tab);
  void StartExpirySchedule();
  void UpdateExpiry(int packId, Timestamp* expiry);
  void RefreshSelection();
  void RestartExpirySchedule();

  void SetSearchDisabled(bool disabled);
  const char* SearchText();
  void SetSearchText(const char* text);
  void EnableBuyButton(int enabled);
  void StopExpirySchedule();
  void UpdateSaleExpiry(int packId, Timestamp* expiry);

protected:
  /* 00B4 */ CashEmotionListWndInfo* m_placement;
  /* 00B8 */ UICashEmotionListChildWnd_Basic* m_basicList;
  /* 00BC */ UICashEmotionListChildWnd_Purchase* m_purchaseList;
  /* 00C0 */ UICashEmotionListChildWnd_UnPurchased* m_unpurchasedList;
  /* 00C4 */ UICashEmotionListChildWnd_Search* m_searchList;
  /* 00C8 */ std::map<char, UIWindow*> m_tabs;
  /* 00D0 */ char m_tab;
  /* 00D4 */ UIBitmapButton* m_backButton;
  /* 00D8 */ UIEditCtrl* m_searchEdit;
  /* 00DC */ UIBitmapButton* m_searchButton;
  /* 00E0 */ UIBitmapButton* m_shortcutButton;
  /* 00E4 */ UIBitmapButton* m_buyButton;
  /* 00E8 */ UICashEmotionListChildWnd_Abstract* m_currentList;
  /* 00EC */ UIStaticText* m_period;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(UICashEmotionListWnd) == 0xF0);
#endif

#endif
