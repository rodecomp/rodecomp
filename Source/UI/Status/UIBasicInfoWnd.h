#ifndef RAGNAROK_SOURCE_UI_STATUS_UIBASICINFOWND_H
#define RAGNAROK_SOURCE_UI_STATUS_UIBASICINFOWND_H

#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Window/UIFrameWnd.h"

class UIStaticText;
class UIBarGraphPlayer;
class UIBarGraphPlayerAP;
class UIINT64BarGraph;

enum BasicInfoButtonId : int {
  BASICINFO_BUTTON_CHATROOM = 214,
  BASICINFO_BUTTON_CLOSE_ALL = 222,
  BASICINFO_BUTTON_MERCHANT = 247,
  BASICINFO_BUTTON_GUILD = 373,
};

class UIBasicInfoWnd : public UIFrameWnd {
public:
  UIBasicInfoWnd();
  ~UIBasicInfoWnd() override;
  bool NeedsFrameRefresh() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  void Paint() override;

  void SetHeight(int height);
  void RefreshLayout();
  void DrawHighTier();
  void DrawExpanded();
  void DrawCollapsed();

  /* 00B4 */ int collapsedHeight;
  /* 00B8 */ int expandedHeight;
  /* 00BC */ unsigned char mode;
  /* 00BD */ unsigned char padding_00BD[0x3];
  /* 00C0 */ UIStaticText* nameText;
  /* 00C4 */ BasicInfoWndInfo* saved;
  /* 00C8 */ unsigned char padding_00C8[0x20];
  /* 00E8 */ UIBarGraphPlayer* hpBar;
  /* 00EC */ UIBarGraphPlayer* spBar;
  /* 00F0 */ UIINT64BarGraph* baseExpBar;
  /* 00F4 */ UIINT64BarGraph* jobExpBar;
  /* 00F8 */ int layoutOffset;
  /* 00FC */ UIBarGraphPlayerAP* apBar;
  /* 0100 */ int normalOffset;
  /* 0104 */ int normalCollapsedHeight;
  /* 0108 */ int normalExpandedHeight;
  /* 010C */ int extendedOffset;
  /* 0110 */ int extendedCollapsedHeight;
  /* 0114 */ int extendedExpandedHeight;
};

#endif
