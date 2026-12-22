#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UIMINIMAPWND_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UIMINIMAPWND_H

#include "UI/Window/UIFrameWnd.h"

#include <map>
#include <vector>

class UIBitmapButton;
class UIButton;
class UICheckBox;
class UIHeadsprButton;
struct MiniMapWndInfo;

struct MiniMapMark {
  // INLINED
  MiniMapMark& operator=(const MiniMapMark& other) {
    this->x = other.x;
    this->y = other.y;
    return *this;
  }

  /* 0000 */ int x;
  /* 0004 */ int y;
};

class UIMiniMapWnd : public UIFrameWnd {
public:
  UIMiniMapWnd();
  ~UIMiniMapWnd() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void ResetCursor(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void AddTownMarks();
  int LoadMemos();
  void ResetMemos();
  int SaveMemos();
  void FitMapToWindow();
  int MapToWindowX(float x, int halfWidth) const;
  int MapToWindowY(float y, int halfHeight) const;
  void UpdatePlayerHead();
  void UpdateTownButtons();
  void UpdateQuestButtons();

  /* 00B4 */ MiniMapWndInfo* m_saved;
  /* 00B8 */ float scale;
  /* 00BC */ float originX;
  /* 00C0 */ float originY;
  /* 00C4 */ UIBitmapButton* memoButtons[20];
  /* 0114 */ int memoCount;
  /* 0118 */ unsigned char dragging;
  /* 0119 */ unsigned char padding_0119[0x3];
  /* 011C */ UICheckBox* questCheckBox;
  /* 0120 */ UICheckBox* townCheckBox;
  /* 0124 */ UICheckBox* guildCheckBox;
  /* 0128 */ UIHeadsprButton* m_playerHead;
  /* 012C */ UIWindow* bossButton;
  /* 0130 */ std::map<int, UIBitmapButton*> townButtons;
  /* 0138 */ std::map<int, UIBitmapButton*> questButtons;
  /* 0140 */ std::map<int, std::pair<int, int>> questMarks;
  /* 0148 */ std::vector<MiniMapMark> marks[3];
};

#endif
