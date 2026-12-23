#ifndef RAGNAROK_SOURCE_UI_GAMESETTINGS_UIHOTKEYWND_H
#define RAGNAROK_SOURCE_UI_GAMESETTINGS_UIHOTKEYWND_H

#include "Contents/Hotkeys/HotkeyInfo.h"
#include "UI/Window/UIFrameWnd.h"

#include <array>
#include <cstdint>
#include <map>

class UIBalloonText;
class UIBitmapButton;
class UIButton;
class UICheckBox;
class UITabControl;
class UIWindow;

enum HotkeyAssignmentMode : int {
  HOTKEY_ASSIGN_ACCEPT = 0,
  HOTKEY_ASSIGN_IGNORE = 1,
  HOTKEY_ASSIGN_INCOMPLETE = 2,
  HOTKEY_ASSIGN_INVALID = 3,
  HOTKEY_ASSIGN_CHECK_CONFLICT = 4,
};

class UIHotKeyWnd : public UIFrameWnd {
public:
  struct HotkeyEntry {
    int index;
    HotkeyInfo info;

    HotkeyEntry(int index, const HotkeyInfo& info) : index(index), info(info) {
    }
  };

  UIHotKeyWnd();
  ~UIHotKeyWnd() override;
  void OnCreate(int width, int height) override;
  void OnLBtnDown(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  int RowFromPoint(int x, int y);
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void UpdatePageButtons();
  void SaveHotkeys();
  void SetHotkey(int tab, int index, HotkeyInfo info);
  HotkeyEntry GetHotkey(int tab, int index, bool resolve);
  void OnMouseHover(int x, int y) override;
  void ReloadHotkeys();
  bool AssignSelectedHotkey(int mode);
  int ValidateSpecialHotkeyMode(int mode);
  int CheckHotkeyConflict();
  void EndRollingCutterOption(int skillId1, int skillId2);

  /* 00B4 */ int m_selectedRow;
  /* 00B8 */ int m_rowsPerPage;
  /* 00BC */ int m_titleHeight;
  /* 00C0 */ int m_buttonBarHeight;
  /* 00C4 */ int m_tabHeight;
  /* 00C8 */ int m_horizontalMargin;
  /* 00CC */ int m_verticalMargin;
  /* 00D0 */ int m_rowHeight;
  /* 00D4 */ int m_keyColumnWidth;
  /* 00D8 */ int m_descriptionColumnWidth;
  /* 00DC */ std::array<std::map<int, HotkeyInfo>, 4> hotkeys;
  /* 00FC */ UIBalloonText* m_balloon;
  /* 0100 */ UITabControl* m_tabs;
  /* 0104 */ int m_tab;
  /* 0108 */ UICheckBox* m_optionCheckBox;
  /* 010C */ int m_page;
  /* 0110 */ int m_pageCount;
  /* 0114 */ unsigned char m_paged;
  /* 0115 */ unsigned char padding_0115[0x3];
  /* 0118 */ UIBitmapButton* m_prevButton;
  /* 011C */ UIBitmapButton* m_nextButton;
};

#endif
