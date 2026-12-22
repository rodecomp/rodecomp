#ifndef RAGNAROK_SOURCE_UI_ACHIEVEMENT_UIACHWND_H
#define RAGNAROK_SOURCE_UI_ACHIEVEMENT_UIACHWND_H

#include "Contents/Achievement/AchievementMgr.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowManagerWindows.h"

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

class CBitmapRes;
class UIBitmapButton;
class UITextButton;

class UIAchScrollBar : public UIScrollBar {
public:
  UIAchScrollBar();
  ~UIAchScrollBar() override;

  void Paint() override;
};

class UICustomGageBar : public UIWindow {
public:
  __declspec(noinline) UICustomGageBar();
  ~UICustomGageBar() override;

  /* 007C */ int value;
  /* 0080 */ int maximum;
  /* 0084 */ std::string text;
  /* 009C */ std::uint32_t barColor;
  /* 00A0 */ std::uint32_t backgroundColor;
  /* 00A4 */ std::uint32_t outerBorderColor;
  /* 00A8 */ std::uint32_t innerBorderColor;

  // INLINED
  void SetValue(int newValue) { this->value = newValue; }
  // INLINED
  void SetMaximum(int newMaximum) { this->maximum = newMaximum; }

  void Create(int width, int height, int newValue, int newMaximum);
  void Paint() override;
  void OnMouseHover(int x, int y) override;
};

class UIAchListWnd : public UIWindow {
public:
  UIAchListWnd();
  ~UIAchListWnd() override;

  /* 007C */ UIAchScrollBar* scrollBar;
  /* 0080 */ UIButton** buttons;
  /* 0084 */ int rowHeight;
  /* 0088 */ int rowCount;
  /* 008C */ int firstRow;
  /* 0090 */ int selectedIndex;
  /* 0094 */ int scrollBarWidth;
  /* 0098 */ unsigned char scrollable;
  /* 009C */ int listState;
  /* 00A0 */ std::vector<int> ids;
  /* 00AC */ std::map<int, AchievementInfo>* achievementList;

  void Create(int width, int height, int rows);
  void SelectAchievement(int index);
  bool HitTestRow(int x, int y, int* row);
  void SelectAchievementById(int id);
  __declspec(noinline) void SetAchievements(std::map<int, AchievementInfo>* achievements, int mode);
  __declspec(noinline) void UpdateScroll();

  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
};

struct UIAchTabGroup {
  /* 0000 */ std::string name;
  /* 0018 */ std::map<int, std::string> subs;

  // OFFSET: 0x007B2FE0
  // FUNCTION: fn_48592
  ~UIAchTabGroup() = default;
};

class UIAchTab : public UIWindow {
public:
  // OFFSET: 0x007B20D0
  // FUNCTION: fn_46517
  UIAchTab()
      : UIWindow(0), selectedGroup(-1), selectedSub(-1), fontHeight(0), hoverGroup(0), hoverSub(0) {
    this->scrollBar = nullptr;
    this->scrollable = 0;
    this->scrollBarX = 13;
    this->visibleSubs = 3;
    this->fontHeight = 12;
    this->scrollPos = 0;
  }

  ~UIAchTab() override;

  /* 007C */ int selectedGroup;
  /* 0080 */ int selectedSub;
  /* 0084 */ int tabWidth;
  /* 0088 */ int groupHeight;
  /* 008C */ int subHeight;
  /* 0090 */ int fontHeight;
  /* 0094 */ int hoverGroup;
  /* 0098 */ int hoverSub;
  /* 009C */ std::uint32_t selectedGroupColor;
  /* 00A0 */ std::uint32_t groupColor;
  /* 00A4 */ std::uint32_t selectedSubColor;
  /* 00A8 */ std::uint32_t subColor;
  /* 00AC */ unsigned char tabState;
  /* 00B0 */ std::map<int, UIAchTabGroup> groups;
  /* 00B8 */ UIAchScrollBar* scrollBar;
  /* 00BC */ int scrollPos;
  /* 00C0 */ int scrollBarX;
  /* 00C4 */ int visibleSubs;
  /* 00C8 */ unsigned char scrollable;

  // INLINED
  void Select(int group, int sub) {
    this->selectedGroup = group;
    this->selectedSub = sub;
    this->Invalidate();
  }

  // INLINED
  int SubCount(int group) {
    return static_cast<int>(this->groups[group].subs.size());
  }

  void ClearGroups();
  void Create(int tabWidth, int groupHeight, int subHeight, unsigned char tabState, std::uint32_t selectedGroupColor, std::uint32_t groupColor,
              std::uint32_t selectedSubColor, std::uint32_t subColor);
  void DrawGroup(int group);
  void NotifySelection(int group, int sub);
  std::string Label(int group, int sub);
  __declspec(noinline) bool HitTestTab(int x, int y, int* a, int* b);
  __declspec(noinline) void UpdateScrollBar();
  void Refresh();
  void SetLabel(const char* text, int group, int sub);

  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
};

class UIAchTV : public UITextViewer {
public:
  // OFFSET: 0x007B2050
  // FUNCTION: fn_46516
  UIAchTV() : selectionDisabled(0), textColor(0), outlineColor(0), underline(0) {
  }
  ~UIAchTV() override;

  /* 00EC */ unsigned char selectionDisabled;
  /* 00F0 */ std::uint32_t textColor;
  /* 00F4 */ std::uint32_t outlineColor;
  /* 00F8 */ unsigned char underline;

  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void Clear() override;
};

class UIToolTipBitmapWnd : public UIWindow {
public:
  UIToolTipBitmapWnd();
  ~UIToolTipBitmapWnd() override;

  /* 007C */ std::string tooltip;
  /* 0094 */ CBitmapRes* bitmap;
  /* 0098 */ std::string bitmapName;
  /* 00B0 */ int itemId;
  /* 00B4 */ int iconX;
  /* 00B8 */ int iconY;

  __forceinline void DrawItem(int itemId, int x, int y);
  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;

  void Set(const char* name, const char* text, int item);

};

class UIAchViewWnd : public UIWindow {
public:
  UIAchViewWnd();
  ~UIAchViewWnd() override;

  /* 007C */ UIBitmapButton* receiveButton;
  /* 0080 */ UIAchTV* description;
  /* 0084 */ UIAchTV* conditions[10];
  /* 00AC */ UICustomGageBar* gauges[10];
  /* 00D4 */ UIToolTipBitmapWnd* rewards[3];
  /* 00E0 */ int achievementId;
  /* 00E4 */ AchievementInfo* info;

  __declspec(noinline) void UpdateInfo();

  // OFFSET: 0x007B8C00
  // FUNCTION: fn_46518
  void SetAchievement(int id, AchievementInfo* achievement) {
    this->achievementId = id;
    this->info = achievement;
    this->UpdateInfo();
  }

  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
};

class UIAchUpperWnd : public UIWindow {
public:
  UIAchUpperWnd();
  ~UIAchUpperWnd() override;
  void SetCompletionCounts(int completed, int total);
  void SetLevelPoints(int points, int total);

  /* 007C */ std::string title;
  /* 0094 */ int achievementPoints;
  /* 0098 */ int nextLevelPoints;
  /* 009C */ int completedCount;
  /* 00A0 */ int achievementCount;
  /* 00A4 */ UICustomGageBar* levelGauge;
  /* 00A8 */ UICustomGageBar* completionGauge;
  /* 00AC */ UIWindow* buttons[2];
  /* 00B4 */ int selected;

  // INLINED
  void SetTitle(std::string text) {
    this->title = text;
  }

  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
};

class UIAchSummaryWnd : public UIWindow {
public:
  UIAchSummaryWnd();
  ~UIAchSummaryWnd() override;

  /* 007C */ int visibleCount;
  /* 0080 */ std::vector<UICustomGageBar*> gauges;
  /* 008C */ std::vector<std::pair<int, AchievementInfo>> recent;
  /* 0098 */ UITextButton* buttons[2];

  int GaugeValue(int index) const;
  __declspec(noinline) void UpdateInfo();
  int GaugeMaximum(int index);

  void Show(int visible) override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
};

class UIAchievementWnd : public UIFrameWnd {
public:
  UIAchievementWnd();
  ~UIAchievementWnd() override;

  /* 00B4 */ UIAchUpperWnd* upper;
  /* 00B8 */ UIAchTab* tab;
  /* 00BC */ UIAchListWnd* list;
  /* 00C0 */ UIAchViewWnd* view;
  /* 00C4 */ UIAchSummaryWnd* summary;
  /* 00C8 */ int group;
  /* 00CC */ int sub;
  /* 00D0 */ std::map<int, AchievementInfo> achievements;

  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  void CreateTab();
  void SetTabLabel(int messageId, int group, int sub, bool always);
  void SelectAchievement(int id);
  __declspec(noinline) void SelectTab(int group, int sub);
};

struct AchTracingWndInfo;

class UIAchTracingWnd : public UIFrameWnd {
public:
  /* 00B4 */ AchTracingWndInfo* info;
  /* 00B8 */ UITextButton* toggleButtons[3];
  /* 00C4 */ UITextButton* openButtons[3];

  UIAchTracingWnd();
  ~UIAchTracingWnd() override;
  bool IsTransmitMouseInput() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
};

#endif
