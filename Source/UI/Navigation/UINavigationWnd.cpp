#include "UI/Navigation/UINavigationWnd.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"

#include "Client/Application/Launcher.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "File/FileEnumeration.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Navigation/UIListBoxNavi.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Window/UIResizer.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <string>

namespace {
  enum NavigationRouteListMode : int {
    NAVIGATION_ROUTE_LIST_MODE_SHOW_ROUTE = 2,
  };
}

// OFFSET: 0x00911620
// FUNCTION: fn_45713
UINavigationWnd::UINavigationWnd() : UIFrameWnd(0) {
  g_navigationManager.hideWindow = false;
}

// OFFSET: 0x00921A70
// FUNCTION: fn_12643
void UINavigationWnd::OnCreate(int width, int height) {
  this->m_searchPanel = new UIListBoxNavi();
  this->m_searchPanel->SetSize(215, 96);
  this->m_searchPanel->backgroundRed = 210;
  this->m_searchPanel->backgroundGreen = 210;
  this->m_searchPanel->backgroundBlue = 210;
  this->m_searchPanel->SetId(ID_SELECT_ITEM);
  this->m_searchPanel->Move(-1000, -1000);
  this->AddChild(this->m_searchPanel);

  this->m_routePanel = new UIListBoxNavi();
  this->m_routePanel->SetSize(215, 96);
  this->m_routePanel->backgroundRed = 210;
  this->m_routePanel->backgroundGreen = 210;
  this->m_routePanel->backgroundBlue = 210;
  this->m_routePanel->SetId(NAVI_SEARCH_LIST);
  this->m_routePanel->Move(-1000, -1000);
  this->m_routePanel->SetDefaultLineColor(0x1414F0);
  this->AddChild(this->m_routePanel);

  std::string base = "유저인터페이스\\";

  this->m_resizer = new UIResizer();
  this->m_resizer->SetSize(14, 14);
  this->m_resizer->SetDirection(RESIZE_BOTTOM_RIGHT);
  this->m_resizer->SetBitmapName((base + "btn_resize.bmp").c_str());
  this->m_resizer->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->m_resizer->Move(-1000, -1000);
  this->AddChild(this->m_resizer);

  std::string path = base;
  path += "navigation_interface\\";

  const char* tooltips[6] = {
    LookupMessage(MSI_NAVIGATION_SEARCH),     LookupMessage(MSI_NAVIGATION_TARGETGO),   LookupMessage(MSI_NAVIGATION_ROUTEINFO),
    LookupMessage(MSI_NAVIGATION_SEARCHINFO), LookupMessage(MSI_NAVIGATION_VIEWCHANGE), LookupMessage(MSI_NAVIGATION_LIGHTCHANGE),
  };
  const char* names[6] = {"NaviSearch", "NaviStart", "NaviRoute", "NaviList", "Navisyschange2", "navifolder"};
  const int ids[6] = {ID_SEARCH, ID_OK, ID_BUTTON1, ID_BUTTON2, ID_CHARGE, NAVI_BUTTON_DATA};

  for (int index = 0; index < 6; ++index) {
    this->m_buttons[index] = new UIBitmapButton();
    this->m_buttons[index]->SetBitmap((path + names[index] + "_A.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_buttons[index]->SetBitmap((path + names[index] + "_B.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_buttons[index]->SetBitmap((path + names[index] + "_C.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_buttons[index]->SetSize(this->m_buttons[index]->BitmapWidth(), this->m_buttons[index]->BitmapHeight());
    this->m_buttons[index]->Move(-1000, -1000);
    this->m_buttons[index]->SetId(ids[index]);
    this->m_buttons[index]->SetTooltip(tooltips[index]);
    this->AddChild(this->m_buttons[index]);
  }

  this->m_closeButton = this->AddCloseButton(LookupMessage(MSI_NAVIGATION_END), 0);
  this->m_minimizeButton = this->AddMinimizeButton("", 0);

  this->m_helpButton = new UIBitmapButton();
  this->m_helpButton->SetBitmap((path + "NaviHelp_off.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->m_helpButton->SetBitmap((path + "NaviHelp_on.bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->m_helpButton->SetBitmap((path + "NaviHelp_on.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  this->m_helpButton->SetSize(this->m_helpButton->BitmapWidth(), this->m_helpButton->BitmapHeight());
  this->m_helpButton->Move(this->geometry.width - 42, 3);
  this->m_helpButton->SetId(ID_HELP);
  this->m_helpButton->SetTooltip(LookupMessage(MSI_NAVIGATION_HELP));
  this->AddChild(this->m_helpButton);

  this->m_searchType = new UIComboBoxDefWnd();
  this->m_searchType->dropdownHeight = 67;
  this->m_searchType->SetSize(56, 18);
  this->m_searchType->Move(-1000, -1000);
  this->m_searchType->SetBorderColor(100, 100, 100);
  this->m_searchType->SetColor(232, 232, 232);
  this->AddChild(this->m_searchType);
  this->m_searchType->AddOption(LookupMessage(MSI_NAVIGATION_ALL), 0);
  this->m_searchType->AddOption(LookupMessage(MSI_NAVIGATION_MAP), 0);
  this->m_searchType->AddOption(LookupMessage(MSI_NAVIGATION_NPC), 0);
  this->m_searchType->AddOption(LookupMessage(MSI_NAVIGATION_MOB), 0);

  this->m_searchEdit = new UIEditCtrl();
  this->m_searchEdit->SetSize(226, 18);
  this->m_searchEdit->Move(-1000, -1000);
  this->m_searchEdit->maximum = 60;
  this->m_searchEdit->Background(232, 232, 232);
  this->m_searchEdit->Border(200, 100, 100);
  this->m_searchEdit->flat = 0;
  UIEditCtrl* edit = this->m_searchEdit;
  const char* tooltip = LookupMessage(MSI_NAVIGATION_SETSTRING);
  if (tooltip) {
    edit->tooltip = std::string_view(tooltip);
  }
  this->AddChild(this->m_searchEdit);
  if (g_replayAnimationScaling) {
    UIEditCtrl* searchEdit = this->m_searchEdit;
    searchEdit->disabled = 1;
    searchEdit->Invalidate();
  }

  this->m_includeObjects = new UICheckBox();
  this->m_includeObjects->SetSize(this->TextWidth(LookupMessage(MSI_NAVIGATION_SCROLL), 10, 0, 12, 0, 0), 12);
  path = base;
  this->m_includeObjects->SetImages((path + "checkbox_1.bmp").c_str(), (path + "checkbox_0.bmp").c_str(), LookupMessage(MSI_NAVIGATION_SCROLL));
  this->m_includeObjects->Move(-1000, -1000);
  this->m_includeObjects->SetChecked(g_navigationManager.includeObjects);
  this->m_includeObjects->SetTooltip(LookupMessage(MSI_NAVIGATION_USESCROLL));
  this->AddChild(this->m_includeObjects);

  this->m_allowGates = new UICheckBox();
  this->m_allowGates->SetSize(this->TextWidth(LookupMessage(MSI_NAVIGATION_SERVICE), 10, 0, 12, 0, 0), 12);
  path = base;
  this->m_allowGates->SetImages((path + "checkbox_1.bmp").c_str(), (path + "checkbox_0.bmp").c_str(), LookupMessage(MSI_NAVIGATION_SERVICE));
  this->m_allowGates->Move(-1000, -1000);
  this->m_allowGates->SetChecked(g_navigationManager.allowGates);
  this->m_allowGates->SetTooltip(LookupMessage(MSI_NAVIGATION_USESERVICE));
  this->AddChild(this->m_allowGates);

  this->m_allowWarps = new UICheckBox();
  this->m_allowWarps->SetSize(this->TextWidth(LookupMessage(MSI_NAVIGATION_PLANE), 10, 0, 12, 0, 0), 12);
  path = base;
  this->m_allowWarps->SetImages((path + "checkbox_1.bmp").c_str(), (path + "checkbox_0.bmp").c_str(), LookupMessage(MSI_NAVIGATION_PLANE));
  this->m_allowWarps->Move(-1000, -1000);
  this->m_allowWarps->SetChecked(g_navigationManager.allowWarps);
  this->m_allowWarps->SetTooltip(LookupMessage(MSI_NAVIGATION_USEPLANE));
  this->AddChild(this->m_allowWarps);
}

// OFFSET: 0x00931390
// FUNCTION: fn_12702
void UINavigationWnd::OnLBtnUp(int x, int y) {
  if (x >= 8 && x <= 134 && y >= 39 && y <= 165) {
    this->SendMsg(this, UM_COMMAND, NAVI_BUTTON_VIEW_CHANGE, 0, 0, 0);
  }
  this->UIFrameWnd::OnLBtnUp(x, y);
}

// OFFSET: 0x0093DAB0
// FUNCTION: fn_12770
void UINavigationWnd::LayoutTabs() {
  this->m_searchPanel->Move(-1000, -1000);
  this->m_routePanel->Move(-1000, -1000);
  this->m_routeFooter->Move(-1000, -1000);
  this->m_searchFooter->Move(-1000, -1000);

  const int x = this->geometry.width - 222;
  if (!g_navigationManager.expandedMap) {
    UIWindow* footer;
    if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_ROUTE) {
      this->m_routePanel->Move(x, 37);
      this->m_routePanel->Invalidate();
      footer = this->m_searchFooter;
    } else {
      this->m_searchPanel->Move(x, 37);
      this->m_searchPanel->Invalidate();
      footer = this->m_routeFooter;
    }
    footer->Move(x, this->geometry.height - 41);
  }

  this->Invalidate();
}

// OFFSET: 0x0093DB80
// FUNCTION: fn_12771
void UINavigationWnd::RefreshHeaderTexts(int mode) {
  if (g_navigationManager.expandedMap) {
    if (mode == NAVIGATION_VIEW_ROUTE) {
      char text[260];
      char saved[260];
      std::memset(text, 0, sizeof(text));
      std::memset(saved, 0, sizeof(saved));
      if (g_navigationManager.SavedTargetText(saved, sizeof(saved))) {
        std::sprintf(text, ">>%s", saved);
      } else {
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGETUNKNOWN));
      }
      this->m_title.assign(LookupMessage(MSI_NAVIGATION_GOING));
      this->m_subtitle.assign(text);
    } else {
      this->m_title.assign(LookupMessage(MSI_NAVIGATION_SEARCHING));
      this->m_subtitle.assign(LookupMessage(MSI_NAVIGATION_UN));
    }
  } else {
    this->m_title.assign(LookupMessage(MSI_NAVIGATION_NAVI));
    this->m_subtitle.assign(LookupMessage(MSI_NAVIGATION_UN));
  }

  this->Invalidate();
}

// OFFSET: 0x0093DD20
// FUNCTION: fn_12772
void UIRoMapWnd::RefreshWorldMapMarks() {
  g_worldViewMgr.ClearMarks();
  if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE) {
    std::string name;
    for (int index = 0; index < g_navigationManager.NodeCount(); ++index) {
      CNavi_Link* node = g_navigationManager.GetNode(index);
      if (node) {
        name.assign(node->GetInfo()->GetName());
        name += ".rsw";
        g_worldViewMgr.AddMark(name.c_str());
      }
    }

    name.assign(g_navigationManager.GetDestinationInfo()->GetName());
    name += ".rsw";
    g_worldViewMgr.AddMark(name.c_str());
    this->Invalidate();
  }
}

// OFFSET: 0x0093DED0
// FUNCTION: fn_12773
void UIRoMapWnd::RefreshWorldMapSelection() {
  this->Invalidate();
  std::string name = g_navigationManager.GetCurrentTargetName();
  if (!name.empty()) {
    name.append(".rsw", 4);
    g_worldViewMgr.SelectField(name.c_str());
  } else {
    g_worldViewMgr.ResetSelection();
  }
}

// OFFSET: 0x0093DF80
// FUNCTION: fn_12774
void UIRoMapWnd::RefreshWorldMapLevels() {
  g_worldViewMgr.ClearLevels();
  const int count = g_navigationManager.StateCount();
  if (count > 0) {
    std::string name;
    for (int index = 0; index < count; ++index) {
      int distance = 0;
      name = g_navigationManager.StateMapName(index, &distance);
      if (!name.empty()) {
        name += ".rsw";
        g_worldViewMgr.AddLevel(name.c_str(), distance);
      }
    }
    this->Invalidate();
  }
}

// OFFSET: 0x00916E90
// FUNCTION: fn_51847
void UINavigationWnd::AnimatePreview() {
  // GLOBAL: gl_30430
  static int s_lastPreviewTime;
  if (!g_navigationManager.expandedMap && g_navigationManager.previewType == NAVIGATION_PREVIEW_OBJECT) {
    const int now = timeGetTime() % 1000;
    const int elapsed = now - s_lastPreviewTime;
    if (elapsed > 100) {
      s_lastPreviewTime = now;
      this->Invalidate();
    } else if (elapsed < 0) {
      s_lastPreviewTime = 0;
    }
  }
}

// OFFSET: 0x00916F30
// FUNCTION: fn_51377
void UINavigationWnd::ResetRouteColors() {
  this->m_routePanel->ResetLineColors();
  this->m_routePanel->Invalidate();
}

// OFFSET: 0x0093E150
// FUNCTION: fn_12775
void UINavigationWnd::RefreshRouteList() {
  this->m_routePanel->Clear();
  this->ResetRouteColors();

  const int nodeCount = g_navigationManager.NodeCount();
  if (g_navigationManager.viewMode != NAVIGATION_ROUTE_LIST_MODE_SHOW_ROUTE) {
    return;
  }

  NavigationTarget target = g_navigationManager.GetSavedTarget();
  if (!target.object) {
    return;
  }

  this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NAVIGATION_RESULTINFO)), 0, 0);
  char text[100];
  std::memset(text, 0, sizeof(text));
  std::sprintf(text, LookupMessage(MSI_NAVIGATION_LENGTH), g_navigationManager.GetRouteResult(), nodeCount);
  this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);

  int lineOffset;
  if (target.type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* npc = static_cast<CNavi_Object*>(target.object);
    std::memset(text, 0, sizeof(text));
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGETMAP_S_S), npc->GetInfo()->GetTitle(), npc->GetInfo()->GetName());
    this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);

    std::memset(text, 0, sizeof(text));
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGET_S_D_D), npc->GetName(), npc->GetCell().first, npc->GetCell().second);
    this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);
    lineOffset = 5;
  } else if (target.type == NAVIGATION_TARGET_MOB) {
    CNavi_Object* mob = static_cast<CNavi_Object*>(target.object);
    std::memset(text, 0, sizeof(text));
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGETMAP_S_S), mob->GetInfo()->GetTitle(), mob->GetInfo()->GetName());
    this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);

    {
      std::string kind;
      kind = LookupMessage(mob->GetType() == NAVIGATION_OBJECT_BOSS_MOB ? MSI_NAVIGATION_BOSS : MSI_NAVIGATION_NORMAL);
      std::memset(text, 0, sizeof(text));
      std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGET_S_S), mob->GetName(), kind.c_str());
      this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);
    }
    lineOffset = 5;
  } else if (target.type == NAVIGATION_TARGET_MAP) {
    CNaviInfo* map = static_cast<CNaviInfo*>(target.object);
    std::memset(text, 0, sizeof(text));
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGETMAP_S_S), map->GetTitle(), map->GetName());
    this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);
    lineOffset = 4;
  } else if (target.type == NAVIGATION_TARGET_CELL) {
    CNaviInfo* map = static_cast<CNaviInfo*>(target.object);
    std::memset(text, 0, sizeof(text));
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGETMAP_S_S), map->GetTitle(), map->GetName());
    this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);

    std::memset(text, 0, sizeof(text));
    std::sprintf(
      text, LookupMessage(MSI_NAVIGATION_TARGET_D_D), g_navigationManager.GetDestinationCell().first, g_navigationManager.GetDestinationCell().second
    );
    this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);
    lineOffset = 5;
  } else {
    return;
  }

  this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NAVIGATION_GOINFO)), 0, 0);
  this->m_routePanel->SetLineOffset(lineOffset);

  CNavi_Link* previous = nullptr;
  for (int index = 0; index < nodeCount; ++index) {
    std::memset(text, 0, 64);
    CNavi_Link* node = g_navigationManager.GetNode(index);
    if (index == 0) {
      if (node->GetType() == NAVIGATION_OBJECT_SCROLL) {
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_ITEM_S_S), index, node->GetName(), node->GetLinkedName());
      } else {
        int column = 0;
        int row = 0;
        g_navigationManager.PlayerCell(&column, &row);
        std::sprintf(
          text, LookupMessage(MSI_NAVIGATION_D_S_D_D_D_D), index, node->GetInfo()->GetName(), column, row, node->GetCell().first, node->GetCell().second
        );
      }
    } else {
      std::sprintf(
        text,
        LookupMessage(MSI_NAVIGATION_D_S_D_D_D_D),
        index,
        node->GetInfo()->GetName(),
        previous->GetLinkedCell().first,
        previous->GetLinkedCell().second,
        node->GetCell().first,
        node->GetCell().second
      );
    }
    previous = node;
    this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);
  }

  const int savedType = g_navigationManager.GetSavedTarget().type;
  std::string destination = g_navigationManager.GetDestinationInfo()->GetName();
  int startX;
  int startY;
  int destinationX;
  int destinationY;
  if (nodeCount == 0) {
    g_navigationManager.PlayerCell(&startX, &startY);
    destinationX = g_navigationManager.GetDestinationCell().first;
    destinationY = g_navigationManager.GetDestinationCell().second;
  } else {
    startX = previous->GetLinkedCell().first;
    startY = previous->GetLinkedCell().second;
    destinationX = g_navigationManager.GetDestinationCell().first;
    destinationY = g_navigationManager.GetDestinationCell().second;
  }

  if (savedType == NAVIGATION_TARGET_NPC || savedType == NAVIGATION_TARGET_CELL) {
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_E_D_S_D_D_D_D), nodeCount, destination.c_str(), startX, startY, destinationX, destinationY);
  } else {
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_E_D_S), nodeCount, destination.c_str());
  }
  this->SendMsg(nullptr, UM_ADDITEM, NAVI_SEARCH_LIST, reinterpret_cast<std::intptr_t>(text), 0, 0);

  if (g_navigationManager.GetSelectedNode() == -1) {
    if (g_navigationManager.GetRouteFlag()) {
      this->m_routePanel->SetLineColor(nodeCount, 1);
      this->m_routePanel->Invalidate();
    }
  } else {
    const int selected = g_navigationManager.GetSelectedNode();
    this->m_routePanel->SetLineColor(selected, 1);
    this->m_routePanel->Invalidate();
  }
}

// OFFSET: 0x00933E10
// FUNCTION: fn_52256
void UINavigationWnd::SetHeight(int height) {
  const int raised = height >= 338 ? height : 338;
  this->m_saved->height = raised > 338 ? 338 : raised;
  this->ApplyMinimized();
}

// OFFSET: 0x0093EB60
// FUNCTION: fn_12776
void UINavigationWnd::ApplyMinimized() {
  if (g_navigationManager.expandedMap) {
    this->Resize(134, 61);
    int x = this->geometry.x;
    int y = this->geometry.y;
    if (g_renderer->viewport.width - 272 <= x) {
      x = g_renderer->viewport.width - this->geometry.width;
    }
    x = std::ranges::max(x, 0);
    if (g_renderer->viewport.height - 338 <= y) {
      y = g_renderer->viewport.height - this->geometry.height;
    }
    this->Move(x, std::ranges::max(y, 0));

    this->m_resizer->Move(-1000, -1000);
    this->m_helpButton->Move(this->geometry.width - 42, 3);
    this->m_closeButton->Move(this->geometry.width - 14, 3);
    this->m_minimizeButton->Move(this->geometry.width - 28, 3);
    this->m_minimizeButton->SetTooltip(LookupMessage(MSI_NAVIGATION_BASE));

    for (int index = 0; index < 6; ++index) {
      this->m_buttons[index]->Move(-1000, -1000);
    }
    this->LayoutTabs();

    this->m_searchType->Move(-1000, -1000);
    this->m_allowGates->Move(-1000, -1000);
    this->m_includeObjects->Move(-1000, -1000);
    this->m_allowWarps->Move(-1000, -1000);
    this->m_searchEdit->Move(-1000, -1000);
  } else {
    if (this->m_saved->expanded) {
      this->m_saved->width = 272;
      this->m_searchEdit->Resize(226, 18);
    } else {
      this->m_saved->width = 228;
      this->m_searchEdit->Resize(182, 18);
    }
    this->Resize(this->m_saved->width, this->m_saved->height);

    int x = this->geometry.x;
    int y = this->geometry.y;
    if (g_renderer->viewport.width - this->m_saved->width <= x) {
      x = g_renderer->viewport.width - this->m_saved->width;
    }
    if (g_renderer->viewport.height - this->m_saved->height <= y) {
      y = g_renderer->viewport.height - this->m_saved->height;
    }
    this->Move(std::ranges::max(x, 0), std::ranges::max(y, 0));

    this->m_searchPanel->Resize(215, this->geometry.height - 78);
    this->m_routePanel->Resize(215, this->geometry.height - 78);
    this->m_resizer->Move(this->geometry.width - 14, this->geometry.height - 14);
    this->m_helpButton->Move(this->geometry.width - 42, 3);
    this->m_closeButton->Move(this->geometry.width - 14, 3);
    this->m_minimizeButton->Move(this->geometry.width - 28, 3);
    this->m_minimizeButton->SetTooltip(LookupMessage(MSI_NAVIGATION_MINI));

    int buttonX[6];
    int buttonY[6];
    buttonX[2] = -1000;
    buttonX[3] = -1000;
    buttonX[1] = this->geometry.width - 77;
    buttonY[0] = 18;
    buttonX[4] = this->geometry.width - 224;
    buttonY[1] = this->geometry.height - 37;
    buttonY[4] = this->geometry.height - 22;
    buttonX[0] = this->geometry.width - 66;
    buttonY[2] = -1000;
    buttonY[3] = -1000;
    buttonX[5] = this->geometry.width - 31;
    buttonY[5] = 18;
    for (int index = 0; index < 6; ++index) {
      this->m_buttons[index]->Move(buttonX[index], buttonY[index]);
    }
    this->LayoutTabs();

    this->m_searchType->Move(6, 18);
    this->m_allowGates->Move(this->geometry.width - 136, this->geometry.height - 37);
    this->m_includeObjects->Move(this->geometry.width - 186, this->geometry.height - 37);
    this->m_allowWarps->Move(this->geometry.width - 136, this->geometry.height - 21);
    this->m_searchEdit->Move(65, 18);
  }
}

// OFFSET: 0x00940E20
// FUNCTION: fn_12781
void UINavigationWnd::StoreInfo() {
  if (this->m_saved) {
    this->m_saved->width = this->geometry.width;
    this->m_saved->height = this->geometry.height;
    const int maxX = g_renderer->viewport.width - (!this->m_saved->expanded ? 228 : 272);
    if (maxX < this->geometry.x) {
      this->geometry.x = maxX;
    }
    if (this->geometry.x < 0) {
      this->geometry.x = 0;
    }
    this->m_saved->x = this->geometry.x;
    const int maxY = g_renderer->viewport.height - 338;
    if (maxY < this->geometry.y) {
      this->geometry.y = maxY;
    }
    if (this->geometry.y < 0) {
      this->geometry.y = 0;
    }
    this->m_saved->y = this->geometry.y;
  }
}

// OFFSET: 0x0091B600
// FUNCTION: fn_45670
void UINavigationWnd::DrawRoutePoints(int x, int y, float size) {
  const float scale = size * 0.0078125f;
  const auto pointEnd = g_navigationManager.cells.end();
  for (auto pointIt = g_navigationManager.cells.begin(); pointIt != pointEnd; ++pointIt) {
    const NaviCell& point = *pointIt;
    this->FillRegion(static_cast<int>(point.x * scale + x), static_cast<int>(point.y * scale + y), 2, 2, 0x00F0F00A);
  }
}

// OFFSET: 0x0091B6A0
// FUNCTION: fn_45671
bool UINavigationWnd::DrawPlayerMarker(int x, int y, float size) {
  int cellX = 0;
  int cellY = 0;
  if (g_navigationManager.PlayerCell(&cellX, &cellY)) {
    NaviCell view;
    g_navigationManager.MapCellToView(&view, g_session.m_navigationPlayerMap, cellX, cellY, size);
    this->FillRegion(view.x + x - 1, view.y + y - 1, 3, 3, 0xFF);
    this->FillRegion(view.x + x, view.y + y, 1, 1, 0xFFFF);
    return true;
  }
  return false;
}

// OFFSET: 0x00941060
// FUNCTION: fn_45699
void UINavigationWnd::DrawRouteLabels(int activeLabel) {
  const int labelCount = static_cast<int>(g_navigationManager.routeLines.size());
  for (int index = 0; index < labelCount; ++index) {
    const auto& line = g_navigationManager.routeLines[index];
    if (activeLabel == line.kind) {
      const int x = line.position.first;
      const int y = line.position.second;
      this->DrawTextAt(x + 1, y + 1, line.text.c_str(), 0, 0, 12, 0x1E1E1E, 0, 0);
      this->DrawTextAt(x, y, g_navigationManager.routeLines[index].text.c_str(), 0, 0, 12, 0xE6E6E6, 0, 0);
    }
  }
}

// OFFSET: 0x0092CEF0
// FUNCTION: fn_12668
void UINavigationWnd::Paint() {
  this->DrawTitleBar(true, this->m_title.c_str(), 0);
  this->DrawPanelBackground(17, 0, "");
  if (g_navigationManager.expandedMap) {
    this->DrawTextAt(6, 20, this->m_subtitle.c_str(), 0, 0, 12, 0, 0, 0);
    return;
  }

  if (!this->m_saved->expanded) {
    return;
  }

  int mapCellX = g_navigationManager.previewCell.first;
  int mapCellY = g_navigationManager.previewCell.second;
  const int targetType = g_navigationManager.GetCurrentTarget().type;
  int size = 128;
  this->FillRegion(6, 37, 130, 130, 0x646464);

  if (g_navigationManager.previewType == NAVIGATION_PREVIEW_OBJECT) {
    int markerSize = size;
    if (targetType == NAVIGATION_TARGET_NPC) {
      markerSize = size - 61;
      size = 58;
      if (mapCellX > -1 && mapCellY > -1) {
        mapCellX = static_cast<int>(static_cast<float>(mapCellX) * 0.453125f);
        mapCellY = static_cast<int>(static_cast<float>(mapCellY) * 0.453125f);
      }
    } else if (targetType == NAVIGATION_TARGET_MOB) {
      size = 32;
    }
    this->DrawActionSprite(g_navigationManager.previewSprite, g_navigationManager.previewAction, 7, 38, markerSize, 128, 0x5dc, true, nullptr);
  }

  const int mapX = 135 - size;
  const int mapY = 166 - size;
  this->FillRegion(mapX, mapY, size, size, 0);
  if (g_navigationManager.previewTexture != nullptr) {
    const float scale = static_cast<float>(size) / static_cast<float>(g_navigationManager.previewTexture->Width());
    this->geometry.surface->DrawScaledSurface(
      mapX, mapY, size, size, g_navigationManager.previewTexture, g_navigationManager.previewTexture->Width(), g_navigationManager.previewTexture->Height(),
      scale, scale, 0xFFFFFFFFu, false, 0, 0, 0, 0
    );
  }

  bool drawCrosshair = true;
  if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE) {
    if (g_navigationManager.IsCurrentTarget(g_session.m_navigationPlayerMap)) {
      if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_ROUTE) {
        drawCrosshair = false;
      }
      this->DrawRoutePoints(mapX, mapY, static_cast<float>(size));
      this->DrawPlayerMarker(mapX, mapY, static_cast<float>(size));
    }
  }

  if (mapCellX >= 0 && mapCellY >= 0) {
    if (drawCrosshair) {
      this->FillRegion(mapX, mapY + mapCellY - 1, size, 2, 0x1414C8);
      this->FillRegion(mapX + mapCellX - 1, mapY, 2, size, 0x1414C8);
    }
    this->FillRegion(mapX + mapCellX - 2, mapY + mapCellY - 2, 4, 4, 0xFF);
    this->FillRegion(mapX + mapCellX - 1, mapY + mapCellY - 1, 2, 2, 0xFFFF);
  }

  this->DrawRouteLabels(g_navigationManager.previewType);
}

// INLINED
static int NavigateTo(const NavigationTarget& target) {
  return g_navigationManager.Navigate(target.cell);
}

// OFFSET: 0x00935A00
// FUNCTION: fn_12749
int UINavigationWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3,
                             std::intptr_t argument4) {
  switch (message) {
  case UM_SETINFO:
    this->m_saved = reinterpret_cast<NavigationWindowInfo*>(argument1);
    this->m_saved->Clamp();
    this->Move(this->m_saved->x, this->m_saved->y);
    this->Invalidate();
    return 0;
  case UM_COMMAND:
    if (argument1 != ID_SELECT_ITEM && argument1 != NAVI_SEARCH_LIST) {
      this->RecordResponse(static_cast<int>(argument1), argument2, argument3, argument4);
    }

    switch (argument1) {
    case ID_OK: {
      this->Invalidate();
      int result = g_navigationManager.SaveCurrentTarget();
      if (result == NAVIGATION_RESULT_SUCCESS) {
        result = NavigateTo(g_navigationManager.GetSavedTarget());
        if (result >= NAVIGATION_RESULT_SUCCESS) {
          this->SendMsg(this, UM_COMMAND, ID_BUTTON1, 0, 0, 0);
          this->RefreshRouteList();
          if (g_windowMgr.roMapWnd) {
            g_windowMgr.roMapWnd->RefreshWorldMapMarks();
          }
        }
      }
      g_navigationManager.ShowRouteResult(result, NAVIGATION_RESULT_DISPLAY_CHAT);
      return 0;
    }
    case ID_SEARCH:
      if (this->m_searchEdit->Length() != 0) {
        g_navigationManager.searchText = this->m_searchEdit->Text();
        g_navigationManager.RefreshSearch();
        this->SendMsg(this, UM_COMMAND, ID_BUTTON2, 0, 0, 0);
        if (g_windowMgr.roMapWnd) {
          g_windowMgr.roMapWnd->RefreshWorldMapLevels();
          return 0;
        }
      }
      break;
    case ID_SELECT_ITEM:
      if (g_replayAnimationScaling == 0) {
        argument2 = this->m_searchPanel->selected;
      }
      if (argument2 != -1) {
        this->RecordResponse(static_cast<int>(argument1), argument2, argument3, argument4);
        const int index = static_cast<int>(argument2) - this->m_searchPanel->LineOffset();
        if (index >= 0 && g_navigationManager.SelectState(index)) {
          if (g_windowMgr.roMapWnd) {
            g_windowMgr.roMapWnd->RefreshWorldMapSelection();
          }
          this->Invalidate();
          break;
        }
      }
      break;
    case NAVI_BUTTON_VIEW_CHANGE:
      if (!g_navigationManager.expandedMap && this->m_saved->expanded) {
        const int targetType = g_navigationManager.GetCurrentTarget().type;
        if (targetType != NAVIGATION_TARGET_MAP && targetType != NAVIGATION_TARGET_ROUTE_NODE && targetType != NAVIGATION_TARGET_CELL) {
          if (g_navigationManager.previewType == NAVIGATION_PREVIEW_MAP) {
            g_navigationManager.previewType = NAVIGATION_PREVIEW_OBJECT;
            this->Invalidate();
            return 0;
          }
          if (g_navigationManager.previewType == NAVIGATION_PREVIEW_OBJECT) {
            g_navigationManager.previewType = NAVIGATION_PREVIEW_MAP;
          }
          this->Invalidate();
          return 0;
        }
      }
      break;
    case ID_CHARGE:
      this->m_saved->expanded = !this->m_saved->expanded;
      this->ApplyMinimized();
      this->Invalidate();
      return 0;
    case ID_MINI:
      g_navigationManager.expandedMap = !g_navigationManager.expandedMap;
      this->ApplyMinimized();
      this->RefreshHeaderTexts(g_navigationManager.viewMode);
      if (g_navigationManager.expandedMap && g_windowMgr.roMapWnd) {
        g_windowMgr.roMapWnd->UpdateNavigationButtons();
        return 0;
      }
      break;
    case ID_CLOSE:
      if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE) {
        const int response = g_windowMgr.Confirm(LookupMessage(MSI_NAVIGATION_GOEXIT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0);
        if (response != 0xBB) {
          break;
        }
        g_navigationManager.SetViewMode(NAVIGATION_VIEW_INACTIVE);
      }
      g_worldViewMgr.ClearMarks();
      g_worldViewMgr.ClearLevels();
      g_worldViewMgr.ResetSelection();
      g_navigationManager.Reset(true);
      g_navigationManager.expandedMap = false;
      g_navigationManager.hideWindow = false;
      if (g_windowMgr.roMapWnd) {
        g_navigationManager.expandedMap = true;
        g_windowMgr.roMapWnd->UpdateNavigationButtons();
        return 0;
      }
      g_windowMgr.Schedule(this);
      g_windowMgr.navigationWnd = nullptr;
      return 0;
    case ID_BUTTON1:
      g_navigationManager.displayMode = NAVIGATION_DISPLAY_ROUTE;
      this->LayoutTabs();
      return 0;
    case ID_BUTTON2:
      g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
      this->LayoutTabs();
      return 0;
    case NAVI_BUTTON_DATA: {
      if (g_windowMgr.comboBoxWnd) {
        g_windowMgr.CloseWindow(WID_COMBOBOXWND);
      }

      this->ClearRouteFiles();

      const std::string directory = FormatOwnedString("%s\\Navigationdata\\", g_applicationDirectory);
      EnumerateFileNames(this->m_routeFiles, directory.c_str(), "*.txt");
      const int count = static_cast<int>(this->m_routeFiles.size());
      if (count != 0) {
        UIWindow* historyWindow = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
        for (std::vector<std::string>::iterator it = this->m_routeFiles.begin(); it != this->m_routeFiles.end(); ++it) {
          historyWindow->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(it->c_str()), 0, 0, 0);
        }

        const int height = (std::min)(160, count * 16);
        historyWindow->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
        historyWindow->Resize(160, height);
        historyWindow->SendMsg(nullptr, UM_SET_CALLER_WID, WID_NAVIGATIONV4WND, 0, 0, 0);

        int x = this->geometry.width - 165;
        int y = 36;
        this->ToScreen(x, y);
        historyWindow->Move(x, y);
      }
      return 0;
    }
    case ID_CHECK:
      if (sender == this->m_allowGates) {
        g_navigationManager.allowGates = argument2 != 0;
        return 0;
      }
      if (sender == this->m_includeObjects) {
        g_navigationManager.includeObjects = argument2 != 0;
        return 0;
      }
      if (sender == this->m_allowWarps) {
        g_navigationManager.allowWarps = argument2 != 0;
        return 0;
      }
      break;
    case ID_HELP:
      if (!g_windowMgr.CloseWindow(WID_NAVIGATIONHELPWND)) {
        g_windowMgr.EnsureWindow(WID_NAVIGATIONHELPWND);
        return 0;
      }
      break;
    case NAVI_SEARCH_LIST:
      if (g_replayAnimationScaling == 0) {
        argument2 = this->m_routePanel->selected;
      }
      if (argument2 != -1) {
        this->RecordResponse(NAVI_SEARCH_LIST, argument2, argument3, argument4);
        if (g_navigationManager.SelectTarget(static_cast<int>(argument2) - this->m_routePanel->LineOffset())) {
          if (g_windowMgr.roMapWnd) {
            g_windowMgr.roMapWnd->RefreshWorldMapSelection();
          }
          this->Invalidate();
          return 0;
        }
      }
      break;
    default:
      break;
    }
    break;
  case UM_COMBOBOX_SELECTED:
    if (this->m_searchType == sender) {
      g_navigationManager.searchType = static_cast<int>(argument1);
      this->Invalidate();
      if (g_replayAnimationScaling != 0) {
        this->m_searchType->SendMsg(nullptr, UM_CHANGEMSG, argument1, 0, 0, 0);
        return 0;
      }
      break;
    }
    if (g_replayAnimationScaling == 0) {
      this->LoadRoute(static_cast<int>(argument1));
      return 0;
    }
    break;
  case UM_ADDITEM:
    switch (argument1) {
    case ID_SELECT_ITEM:
      this->m_searchPanel->AddLine(reinterpret_cast<const char*>(argument2));
      break;
    case NAVI_SEARCH_LIST:
      this->m_routePanel->AddLine(reinterpret_cast<const char*>(argument2));
      break;
    }
  case UM_DEFPUSH:
    if (this->m_searchEdit == sender && this->m_searchEdit->Length() > 0) {
      this->SendMsg(this->m_searchEdit, UM_COMMAND, ID_SEARCH, 0, 0, 0);
      return 0;
    }
  case UM_RESIZE:
    if (argument1 == 7) {
      this->SetHeight(argument3);
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x0091E810
// FUNCTION: fn_49060
std::string UINavigationWnd::MobAmountText(int flag) {
  std::string kind = "없음";
  if (flag > 99) {
    kind.assign(std::string_view(LookupMessage(MSI_NAVIGATION_NUM1)));
  } else if (flag > 49) {
    kind.assign(std::string_view(LookupMessage(MSI_NAVIGATION_NUM2)));
  } else if (unsigned(flag) - 20u <= 29u) {
    kind.assign(std::string_view(LookupMessage(MSI_NAVIGATION_NUM3)));
  } else if (unsigned(flag) - 5u <= 14u) {
    kind.assign(std::string_view(LookupMessage(MSI_NAVIGATION_NUM4)));
  } else if (unsigned(flag) - 1u <= 3u) {
    kind.assign(std::string_view(LookupMessage(MSI_NAVIGATION_NUM5)));
  }
  return kind;
}

// OFFSET: 0x0091EB10
// FUNCTION: fn_51011
void UINavigationWnd::RestoreSearch() {
  this->m_searchEdit->SetText(g_navigationManager.searchText.c_str());
  this->m_searchType->Select(g_navigationManager.searchType);
  this->FillSearchResults();
  this->RefreshRouteList();
  if (g_navigationManager.viewMode == NAVIGATION_VIEW_INACTIVE) {
    g_navigationManager.SetViewMode(NAVIGATION_VIEW_SEARCH);
  }
  this->RefreshHeaderTexts(g_navigationManager.viewMode);
  this->ApplyMinimized();
  g_navigationManager.LoadTargetPreview();
  this->Invalidate();
}

// OFFSET: 0x0093D620
// FUNCTION: fn_12769
void UINavigationWnd::FillSearchResults() {
  this->m_searchPanel->Invalidate();
  this->m_searchPanel->Clear();
  if (g_navigationManager.StateCount() == 0) {
    return;
  }

  char text[64];
  std::memset(text, 0, sizeof(text));
  std::sprintf(text, LookupMessage(MSI_NAVIGATION_SEARCHRESULT_D), g_navigationManager.StateCount());
  this->SendMsg(nullptr, UM_ADDITEM, ID_SELECT_ITEM, reinterpret_cast<std::intptr_t>(text), 0, 0);
  this->m_searchPanel->SetLineOffset(1);

  for (int index = 0; index < g_navigationManager.StateCount(); ++index) {
    std::memset(text, 0, sizeof(text));
    NavigationTarget state = g_navigationManager.GetState(index);
    if (state.type == NAVIGATION_TARGET_NPC) {
      CNavi_Object* object = static_cast<CNavi_Object*>(state.object);
      std::sprintf(text, LookupMessage(MSI_NAVIGATION_NPC_S_S), object->GetInfo()->GetName(), object->GetName());
    } else if (state.type == NAVIGATION_TARGET_MOB) {
      CNavi_Object* object = static_cast<CNavi_Object*>(state.object);
      const int flag = object->GetFlag();
      if (flag > 0) {
        const std::string kind = MobAmountText(flag);
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_MOB_S_S_S), object->GetInfo()->GetName(), object->GetName(), kind.c_str());
      } else {
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_MOB_S_S), object->GetInfo()->GetName(), object->GetName());
      }
    } else if (state.type == NAVIGATION_TARGET_MAP) {
      std::sprintf(text, LookupMessage(MSI_NAVIGATION_MAP_S), static_cast<CNaviInfo*>(state.object)->GetName());
    } else if (state.type == NAVIGATION_TARGET_CELL) {
      CNaviInfo* info = static_cast<CNaviInfo*>(state.object);
      if (state.name.empty()) {
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_ALL_S), info->GetName(), state.cell.first, state.cell.second);
      } else {
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_ALL_SD), state.name.c_str(), info->GetName(), state.cell.first, state.cell.second);
      }
    }
    this->SendMsg(nullptr, UM_ADDITEM, ID_SELECT_ITEM, reinterpret_cast<std::intptr_t>(text), 0, 0);
  }
}

// OFFSET: 0x00917000
// FUNCTION: fn_12587
bool UINavigationWnd::ClearRouteFiles() {
  for (std::vector<std::string>::iterator it = this->m_routeFiles.begin(); it != this->m_routeFiles.end(); ++it) {
    it->clear();
  }
  this->m_routeFiles.clear();
  return true;
}

// OFFSET: 0x009142D0
// FUNCTION: fn_51290
UINavigationWnd::~UINavigationWnd() = default;

// OFFSET: 0x00916070
// FUNCTION: fn_51529
void UINavigationWnd::SetSearchLineColor(int line, std::uint32_t color) {
  this->m_routePanel->SetLineColor(line, color);
  this->m_routePanel->Invalidate();
}
