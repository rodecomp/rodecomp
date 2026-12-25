#ifndef RAGNAROK_SOURCE_UI_QUEST_UIRENEWQUESTWND_H
#define RAGNAROK_SOURCE_UI_QUEST_UIRENEWQUESTWND_H

#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/UIScrollWnd.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

enum RenewQuestRowId : int {
  RENEWQUEST_ROW_1 = 389,
  RENEWQUEST_ROW_2 = 390,
  RENEWQUEST_ROW_3 = 391,
  RENEWQUEST_ROW_4 = 392,
  RENEWQUEST_ROW_5 = 393,
  RENEWQUEST_ROW_6 = 394,
  RENEWQUEST_ROW_7 = 395,
  RENEWQUEST_ROW_8 = 396,
  RENEWQUEST_ROW_9 = 397,
};

class CActRes;
class CSprRes;
class UIBitmapButton;
class UICheckBox;
class UIStaticBitmap;
class UIStaticText;
class UITab;

class UINpcSprWnd : public UIWindow {
public:
  __declspec(noinline) UINpcSprWnd();
  ~UINpcSprWnd() override;
  void Paint() override;
  void ResetCursor(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  void SetSprite(int width, int height, std::string name);
  __declspec(noinline) void SetDestination(std::string mapName, int x, int y);

  /* 007C */ std::string m_mapName;
  /* 0094 */ CActRes* m_action;
  /* 0098 */ CSprRes* m_sprite;
  /* 009C */ int m_destinationX;
  /* 00A0 */ int m_destinationY;
};

class UIOngoingQuestScrollWnd : public UIScrollWnd {
public:
  __declspec(noinline) UIOngoingQuestScrollWnd(int width, int height);
  ~UIOngoingQuestScrollWnd() override;
  void Create(int width, int height);
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnWheel(int delta) override;

  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3,
              std::intptr_t argument4) override;

  void RefreshHuntTexts();
  void SetQuest(unsigned long questId);

  /* 00B0 */ std::vector<UIStaticText*> m_huntTexts;
  /* 00BC */ unsigned long m_questId;
  /* 00C0 */ int m_lineHeight;
};

class UIRecommededQuestScrollWnd : public UIScrollWnd {
public:
  __declspec(noinline) UIRecommededQuestScrollWnd(int width, int height);
  ~UIRecommededQuestScrollWnd() override;
  void Create(int width, int height);
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnWheel(int delta) override;

  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3,
              std::intptr_t argument4) override;

  void SetQuest(unsigned long questId);

  /* 00B0 */ int m_questId;
  /* 00B4 */ int m_lineHeight;
};

class UIRenewDetailQuestInfoWnd : public UIFrameWnd {
public:
  UIRenewDetailQuestInfoWnd();
  ~UIRenewDetailQuestInfoWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;

  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3,
              std::intptr_t argument4) override;

  void SetQuest(unsigned long questId, bool recommended);

  /* 00B4 */ UIOngoingQuestScrollWnd* m_ongoingWnd;
  /* 00B8 */ UIRecommededQuestScrollWnd* m_recommendedWnd;
  /* 00BC */ UIBitmapButton* m_closeButton;
  /* 00C0 */ unsigned long m_questId;
  /* 00C4 */ std::string m_timeText;
  /* 00DC */ std::string m_imageName;
  /* 00F4 */ bool m_recommended;
};

class UIRenewQuestScrollBar : public UIScrollBar {
public:
  __declspec(noinline) UIRenewQuestScrollBar();
  ~UIRenewQuestScrollBar() override;
  // INLINED
  explicit UIRenewQuestScrollBar(int) : UIScrollBar() {
    this->arrowLength = 3;
    this->thickness = 7;
  }
  void Paint() override;
};

struct RenewQuestRowControls {
  /* 0000 */ UICheckBox* checkBoxes[9];
  /* 0024 */ UICheckBox* lockBoxes[9];
  /* 0048 */ UIStaticBitmap* icons[9];
};

class UIRenewQuestWnd : public UIFrameWnd {
public:
  UIRenewQuestWnd();
  ~UIRenewQuestWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3,
              std::intptr_t argument4) override;
  void RefreshRows();
  void UpdateScroll();
  void RefreshQuestLists(int type, unsigned long questId);
  bool RowAt(int x, int y, unsigned int& row);

  /* 00B4 */ UITab* m_tabs;
  /* 00B8 */ UIRenewQuestScrollBar* m_scrollBar;
  /* 00BC */ UICheckBox* m_optionCheckBox;
  /* 00C0 */ UIBitmapButton* m_closeButton;
  /* 00C4 */ RenewQuestRowControls m_rows;
  /* 0130 */ int m_tab;
  /* 0134 */ int m_scroll;
  /* 0138 */ int m_selected;
  /* 013C */ bool m_scrollable;
  /* 0140 */ int m_pressed;
  /* 0144 */ std::vector<unsigned long> m_questIds[4];
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UIRecommededQuestScrollWnd, m_questId) == 0xB0);
static_assert(sizeof(UIRecommededQuestScrollWnd) == 0xB8);
static_assert(sizeof(UIRenewQuestScrollBar) == sizeof(UIScrollBar));
static_assert(offsetof(RenewQuestRowControls, lockBoxes) == 0x24);
static_assert(offsetof(RenewQuestRowControls, icons) == 0x48);
static_assert(sizeof(RenewQuestRowControls) == 0x6C);
#endif

#endif
