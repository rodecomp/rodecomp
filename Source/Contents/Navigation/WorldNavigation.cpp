#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "Contents/Movement/TerrainPathSearch.h"
#include "Contents/World/World.h"

#include <windows.h>
#include <mmsystem.h>

// OFFSET: 0x00CCFBD0
// FUNCTION: fn_51199
bool CGameMode::FindWalkPath(int startX, int startY, int fractionX, int fractionY, int destX, int destY, MovementRouteInterpolation* route) {
  if (!route) {
    return false;
  }

  return g_pathFinder.FindPath(timeGetTime(), startX, startY, fractionX, fractionY, destX, destY, 150, *route, 15);
}

// OFFSET: 0x00CCFC10
// FUNCTION: fn_21245
bool CGameMode::CanFindPath(int sx, int sy, int cellX, int cellY, int dx, int dy) {
  MovementRouteInterpolation pathInfo;
  return g_pathFinder.FindPath(timeGetTime(), sx, sy, cellX, cellY, dx, dy, 150, pathInfo, 15);
}

// OFFSET: 0x00B98780
// FUNCTION: fn_19609
void CNavigationManager::ShowRouteResult(int result, int mode) {
  std::string message;
  switch (result) {
  case NAVIGATION_RESULT_UNKNOWN:
    message = LookupMessage(MSI_NAVIGATION_RS_UNKNOWN);
    break;
  case NAVIGATION_RESULT_NOT_SAME_MAP:
    message = LookupMessage(MSI_NAVIGATION_RS_NOTSAMEMAP);
    break;
  case NAVIGATION_RESULT_FAIL_START_DATA:
    message = LookupMessage(MSI_NAVIGATION_RS_FAILSTARTDATA);
    break;
  case NAVIGATION_RESULT_FAIL_TARGET:
    message = LookupMessage(MSI_NAVIGATION_RS_FAILTARGET);
    break;
  case NAVIGATION_RESULT_FAIL_ROUTE:
    message = LookupMessage(MSI_NAVIGATION_RS_FAILROUTE);
    break;
  case NAVIGATION_RESULT_FAIL_PLAYER:
    message = LookupMessage(MSI_NAVIGATION_RS_FAILPLAYER);
    break;
  case NAVIGATION_RESULT_NO_DATA:
    message = LookupMessage(MSI_NAVIGATION_RS_NODATA);
    break;
  case NAVIGATION_RESULT_MAP_NOT_NAVIGATION:
    message = LookupMessage(MSI_NAVIGATION_RS_MAPNOTNAVIGATION);
    break;
  case NAVIGATION_RESULT_FAIL_TARGET_ROUTE:
    message = LookupMessage(MSI_NAVIGATION_RS_FAILTARGETROUTE);
    break;
  case NAVIGATION_RESULT_SUCCESS:
    message = LookupMessage(MSI_NAVIGATION_RS_SUCCESS);
    break;
  case NAVIGATION_RESULT_START:
    message = LookupMessage(MSI_NAVIGATION_RS_START);
    break;
  case NAVIGATION_RESULT_MOB_TARGET_MAP:
    message = LookupMessage(MSI_NAVIGATION_RS_MOBTARGETMAP);
    break;
  case NAVIGATION_RESULT_TARGET_MAP:
    message = LookupMessage(MSI_NAVIGATION_RS_TARGETMAP);
    break;
  case NAVIGATION_RESULT_SCROLL:
    message = LookupMessage(MSI_NAVIGATION_RS_SCROLL);
    break;
  case NAVIGATION_RESULT_ROUTE_SUCCESS:
    message = LookupMessage(MSI_NAVIGATION_RS_ROUTE_SUCCESS);
    break;
  case NAVIGATION_RESULT_MAP_TO_MAP_SUCCESS:
    message = LookupMessage(MSI_NAVIGATION_RS_MAPTMAP_SUCCESS);
    break;
  case NAVIGATION_RESULT_NPC_TO_MAP_SUCCESS:
    message = LookupMessage(MSI_NAVIGATION_RS_NPCTMAP_SUCCESS);
    break;
  case NAVIGATION_RESULT_MOB_TO_MAP_SUCCESS:
    message = LookupMessage(MSI_NAVIGATION_RS_MOBTMAP_SUCCESS);
    break;
  case NAVIGATION_RESULT_POST_MAP_SUCCESS:
    message = LookupMessage(MSI_NAVIGATION_RS_POSTMAP_SUCCESS);
    break;
  case NAVIGATION_RESULT_SAME_TARGET:
    message = LookupMessage(MSI_NAVIGATION_RS_SAMETARGET);
    break;
  case NAVIGATION_RESULT_HERE:
    message = LookupMessage(MSI_NAVIGATION_RS_HERE);
    break;
  case NAVIGATION_RESULT_UNABLE_TO_GUIDE_MAP:
    message = LookupMessage(MSI_NAVIGATION_UNABLETOGUIDEMAP);
    break;
  default:
    message = "NoMsg.";
    break;
  }

  if (mode == NAVIGATION_RESULT_DISPLAY_CHAT_AND_DIALOG || mode == NAVIGATION_RESULT_DISPLAY_CHAT) {
    char buffer[250];
    std::memset(buffer, 0, sizeof(buffer));
    std::sprintf(buffer, LookupMessage(MSI_NAVIGATION_PRINT_S), message.c_str());
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0x62B0FF, 0, 0, 0);

    if (result == NAVIGATION_RESULT_ROUTE_SUCCESS && this->selectedNode != -1 && this->nodes.size() > static_cast<unsigned>(this->selectedNode)) {
      const int type = this->nodes[this->selectedNode]->GetType();
      if (type == NAVIGATION_OBJECT_NPC_WARP || type == NAVIGATION_OBJECT_UNKNOWN_202 || type == NAVIGATION_OBJECT_UNKNOWN_203 ||
          type == NAVIGATION_OBJECT_SERVICE_WARP) {
        std::sprintf(buffer, LookupMessage(MSI_NAVIGATION_PRINT_GO_S), this->nodes[this->selectedNode]->GetName());
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0x62B0FF, 0, 0, 0);

        CNaviInfo* info = static_cast<CNavi_Link*>(this->nodes[this->selectedNode])->GetLinkedInfo();
        if (info != nullptr) {
          char text[0x104];
          std::memset(text, 0, sizeof(text));
          std::sprintf(text, " %s[ %s ] ", info->GetTitle(), info->GetName());
          std::sprintf(buffer, LookupMessage(MSI_NAVIGATION_PRINT_MAP_S), text);
        }
      } else if (type == NAVIGATION_OBJECT_AIRSHIP) {
        std::sprintf(buffer, LookupMessage(MSI_NAVIGATION_PRINT_GO_S), this->nodes[this->selectedNode]->GetName());
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0x62B0FF, 0, 0, 0);
        std::sprintf(buffer, LookupMessage(MSI_NAVIGATION_PRINT_PLANE));
      } else {
        std::sprintf(buffer, LookupMessage(MSI_NAVIGATION_PRINT_WARP));
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0x62B0FF, 0, 0, 0);
    }
  }

  if (mode == NAVIGATION_RESULT_DISPLAY_CHAT_AND_DIALOG || mode == NAVIGATION_RESULT_DISPLAY_DIALOG) {
    g_windowMgr.Confirm(message.c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    if (mode == NAVIGATION_RESULT_DISPLAY_UNKNOWN_4) {
      const int count = static_cast<int>(g_navigationManager.nodes.size());
      CNavi_Link* node = count == 0 ? nullptr : g_navigationManager.nodes[0];
      std::string text(LookupMessage(MSI_NAVIGATION_PRINT_ITEM));
      text += node->GetName();
      text += " ";
      text += node->GetLinkedName();
      g_windowMgr.Confirm(text.c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    }
  }
}

template CNavi_Link** std::allocator<CNavi_Link*>::allocate(const std::size_t);
template void std::vector<CNavi_Link*>::_Change_array(CNavi_Link** const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x00B92430
// FUNCTION: fn_19549
decltype(auto) std::vector<PathCell>::emplace_back<const PathCell&>(const PathCell& _Val) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;
  if (_Mylast != _My_data._Myend) {
    return _Emplace_back_with_unused_capacity(_Val);
  }
  return *_Emplace_reallocate(_Mylast, _Val);
}

