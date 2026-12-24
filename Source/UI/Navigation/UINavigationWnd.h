#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UINAVIGATIONWND_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UINAVIGATIONWND_H

#include "UI/Window/UIFrameWnd.h"

#include <string>
#include <vector>

class UIWindowMgr;
class CActRes;
class CSprRes;
struct NaviCell;
struct NaviRouteLine;
class UIBitmapButton;
class UIButton;
class UICheckBox;
class UIComboBoxDefWnd;
class UIEditCtrl;
class UIListBoxNavi;
class UIResizer;



struct NavigationWindowInfo;

class UINavigationWnd : public UIFrameWnd {
public:
  UINavigationWnd();
  ~UINavigationWnd() override;
  void SetSearchLineColor(int line, std::uint32_t color);
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void LayoutTabs();
  void ApplyMinimized();
  void SetHeight(int height);
  __declspec(noinline) void RefreshHeaderTexts(int mode);
  void RefreshRouteList();
  std::string MobAmountText(int flag);
  void FillSearchResults();
  bool LoadRoute(int index);
  bool ClearRouteFiles();
  void ResetRouteColors();
  void AnimatePreview();
  void RestoreSearch();

protected:
  void DrawRouteLabels(int activeLabel);
  void DrawRoutePoints(int x, int y, float size);
  bool DrawPlayerMarker(int x, int y, float size);

  /* 00B4 */ UIWindow* m_closeButton;
  /* 00B8 */ UIButton* m_minimizeButton;
  /* 00BC */ std::string m_title;
  /* 00D4 */ std::string m_subtitle;
  /* 00EC */ UIComboBoxDefWnd* m_searchType;
  /* 00F0 */ UIEditCtrl* m_searchEdit;
  /* 00F4 */ UIListBoxNavi* m_searchPanel;
  /* 00F8 */ UIListBoxNavi* m_routePanel;
  union {
    /* 00FC */ UIBitmapButton* m_buttons[6];
    struct {
      /* 00FC */ UIWindow* m_searchButton;
      /* 0100 */ UIWindow* m_startButton;
      /* 0104 */ UIWindow* m_routeFooter;
      /* 0108 */ UIWindow* m_searchFooter;
      /* 010C */ UIWindow* m_systemChangeButton;
      /* 0110 */ UIWindow* m_folderButton;
    };
  };
  /* 0114 */ UICheckBox* m_allowGates;
  /* 0118 */ UICheckBox* m_includeObjects;
  /* 011C */ UICheckBox* m_allowWarps;
  /* 0120 */ UIBitmapButton* m_helpButton;
  /* 0124 */ NavigationWindowInfo* m_saved;
  /* 0128 */ UIResizer* m_resizer;
  /* 012C */ std::vector<std::string> m_routeFiles;

};

#endif
