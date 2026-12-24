#include "Contents/Navigation/NavigationManager.h"
#include "Client/Application/ApplicationWindow.h"
#include "Script/LuaScript.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/FormatString.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Application/Registry.h"
#include "Client/Replay/Replay.h"
#include "Resource/World/TerrainResource.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/CashShop/UIPayConfirmWnd.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "Client/Application/RegistryKey.h"
#include "Client/Replay/ReplayEvent.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>
#include <algorithm>
#include <timeapi.h>

namespace {
  // GLOBAL: gl_25136
  int g_locationFrame = 1;
  // GLOBAL: gl_25137
  DWORD g_locationTick;
}

#pragma pack(push, 1)
struct PrivateAirshipRequestPacket {
  /* 0000 */ short id;
  /* 0002 */ char mapName[16];
  /* 0012 */ int itemId;
};
#pragma pack(pop)

static_assert(sizeof(PrivateAirshipRequestPacket) == 0x16);

// INLINED
static std::pair<int, int> DestinationCell(CNaviData& data) {
  const std::pair<int, int> cell = data.GetCell();
  return cell;
}

#pragma pack(push, 1)
struct NavigationRouteRecord {
  /* 0000 */ std::uint32_t header;
  /* 0004 */ std::int16_t length;
  /* 0006 */ char mapName[30];
  /* 0024 */ int type;
  /* 0028 */ unsigned char mode;
  /* 0029 */ bool flag;
  /* 002A */ int x;
  /* 002E */ int y;
  /* 0032 */ int id;
};
#pragma pack(pop)

static_assert(sizeof(NavigationRouteRecord) == 0x36);

// INLINED
static bool IsSameInstanceMap(std::string player, std::string target) {
  std::size_t position = player.rfind("@");
  if (position != std::string::npos && position >= 4) {
    player.erase(position - 4, 3);
  }
  position = target.rfind("@");
  if (position != std::string::npos && position >= 4) {
    target.erase(position - 4, 3);
  }
  return player == target;
}

// INLINED
static std::vector<unsigned char> MakeNavigationReplayRecord(std::uint16_t id, const void* data, std::uint32_t bytes) {
  std::vector<unsigned char> record(bytes + sizeof(ReplayTaggedRecordHeader), 0);
  ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(record.data());
  header->id = id;
  header->bytes = bytes;
  if (0 < bytes) {
    std::memcpy(record.data() + sizeof(ReplayTaggedRecordHeader), data, bytes);
  }
  return record;
}

namespace {
#pragma pack(push, 1)
struct NaviStateListRecord {
  /* 0000 */ int count;
};

struct NaviStateDataRecord {
  /* 0000 */ char mapName[20];
  /* 0014 */ int x;
  /* 0018 */ int y;
  /* 001C */ int nameLength;
};
#pragma pack(pop)

static_assert(sizeof(NaviStateListRecord) == 4);
static_assert(sizeof(NaviStateDataRecord) == 0x20);
}

#pragma pack(push, 1)
struct NavigationDestinationRecord {
  /* 0000 */ std::uint32_t header;
  /* 0004 */ std::int16_t length;
  /* 0006 */ char mapName[30];
  /* 0024 */ int x;
  /* 0028 */ int y;
};
#pragma pack(pop)

static_assert(sizeof(NavigationDestinationRecord) == 0x2C);

// OFFSET: 0x004C20A0
// FUNCTION: fn_49100
// GLOBAL: gl_24627
CNavigationManager g_navigationManager;

// OFFSET: 0x00B96980
// FUNCTION: fn_19588
NavigationTarget CNavigationManager::GetCurrentTarget() const {
  return this->currentTarget;
}

// OFFSET: 0x00B96A10
// FUNCTION: fn_19589
std::string CNavigationManager::GetCurrentTargetName() const {
  std::string name;
  void* object = this->currentTarget.object;
  if (object != nullptr) {
    const int type = this->currentTarget.type;
    if (type == NAVIGATION_TARGET_CELL || type == NAVIGATION_TARGET_MAP ||
        ((type == NAVIGATION_TARGET_NPC || type == NAVIGATION_TARGET_MOB || type == NAVIGATION_TARGET_ROUTE_NODE) &&
         (object = static_cast<CNavi_Object*>(object)->GetInfo()) != nullptr)) {
      name.assign(static_cast<CNaviInfo*>(object)->GetName());
    }
  }

  return name;
}

// OFFSET: 0x00B96AE0
// FUNCTION: fn_19590
NavigationTarget CNavigationManager::GetSavedTarget() const {
  return this->savedTarget;
}

// OFFSET: 0x00B96B70
// FUNCTION: fn_19591
CNaviInfo* CNavigationManager::GetDestinationInfo() {
  return this->data.GetInfo();
}

// OFFSET: 0x00B96B80
// FUNCTION: fn_19592
std::pair<int, int> CNavigationManager::GetDestinationCell() {
  return this->data.GetCell();
}

// OFFSET: 0x00B96F10
// FUNCTION: fn_19594
void CNavigationManager::ClearData() {
  this->drawDestination = false;
  this->data.Clear();
}

// OFFSET: 0x00B97080
// FUNCTION: fn_51748
bool CNavigationManager::IsRouteView() const {
  return this->viewMode == NAVIGATION_VIEW_ROUTE;
}

// OFFSET: 0x00B971E0
// FUNCTION: fn_51749
bool CNavigationManager::IsMapPreview() const {
  return this->previewType == NAVIGATION_PREVIEW_MAP;
}

// OFFSET: 0x00B971F0
// FUNCTION: fn_51750
bool CNavigationManager::IsObjectPreview() const {
  return this->previewType == NAVIGATION_PREVIEW_OBJECT;
}

// OFFSET: 0x00B97200
// FUNCTION: fn_19598
int CNavigationManager::RequestRoute(std::pair<int, int> cell) {
  const int cellX = cell.first;
  const int cellY = cell.second;
  this->selectedNode = -1;
  CNaviInfo* info = this->FindObject(g_session.m_navigationPlayerMap);
  if (info == nullptr) {
    const std::string resolved = ResourceMgr::Instance().ResolveMapName(g_session.m_navigationPlayerMap);
    info = this->FindObject(resolved.c_str());
    if (info == nullptr) {
      return NAVIGATION_RESULT_MAP_NOT_NAVIGATION;
    }
  }

  CNaviInfo* target = nullptr;
  const int type = this->savedTarget.type;
  std::pair<int, int> destination = cell;
  if (type == NAVIGATION_TARGET_MOB) {
    if (info == static_cast<CNavi_Object*>(this->savedTarget.object)->GetInfo()) {
      return NAVIGATION_RESULT_MOB_TARGET_MAP;
    }
    return NAVIGATION_RESULT_NOT_SAME_MAP;
  }
  if (type == NAVIGATION_TARGET_MAP) {
    if (info == this->savedTarget.object) {
      return NAVIGATION_RESULT_TARGET_MAP;
    }
    return NAVIGATION_RESULT_NOT_SAME_MAP;
  }
  if (type == NAVIGATION_TARGET_CELL) {
    if (cellX < 0 || cellY < 0) {
      return NAVIGATION_RESULT_FAIL_TARGET;
    }
    target = static_cast<CNaviInfo*>(this->savedTarget.object);
  } else if (type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* object = static_cast<CNavi_Object*>(this->savedTarget.object);
    target = object->GetInfo();
    destination = object->GetCell();
  }
  if (info != target) {
    return NAVIGATION_RESULT_NOT_SAME_MAP;
  }

  int startX = 0;
  int startY = 0;
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode != nullptr) {
    mode->PlayerCell(&startX, &startY);
    this->UpdateGround();
    if (!this->BuildRoute(startX, startY, destination.first, destination.second, false)) {
      return NAVIGATION_RESULT_NOT_SAME_MAP;
    }
    this->data.SetDestination(target, destination.first, destination.second);
    this->drawRoute = true;
    this->routeFlag = true;
    this->drawDestination = true;
    this->viewMode = NAVIGATION_VIEW_ROUTE;
    return NAVIGATION_RESULT_SAME_TARGET;
  }
  return NAVIGATION_RESULT_FAIL_PLAYER;
}

// OFFSET: 0x00B97400
// FUNCTION: fn_51751
bool CNavigationManager::IsInsideArea(int left, int bottom, int right, int top, int x, int y) const {
  return left < x && right > x && top < y && bottom > y;
}

// OFFSET: 0x00B97430
// FUNCTION: fn_51752
void CNavigationManager::MeasureLinks(int x, int y, const std::vector<CNavi_Link*>& links, std::vector<NaviLink>& out) const {
  out.clear();
  for (std::vector<CNavi_Link*>::const_iterator it = links.begin(), end = links.end(); it != end; ++it) {
    const int cost = std::abs((*it)->GetCell().first - x) + std::abs((*it)->GetCell().second - y);
    out.push_back(NaviLink{*it, cost});
  }
}

// OFFSET: 0x00B974D0
// FUNCTION: fn_19599
bool CNavigationManager::LoadStates(std::vector<char> packet) {
  if (packet.begin() == packet.end()) {
    return false;
  }

  const int count = *reinterpret_cast<const int*>(packet.data());
  std::size_t offset = sizeof(int);
  char map[0x14] = {};
  this->states.clear();

  for (int i = 0; i < count; ++i) {
    NavigationTarget target;
    std::memcpy(&target.type, packet.data() + offset, sizeof(target.type));
    offset += sizeof(target.type);
    std::memset(map, 0, sizeof(map));
    std::memcpy(map, packet.data() + offset, sizeof(map));
    offset += sizeof(map);
    std::memcpy(&target.cell.first, packet.data() + offset, sizeof(target.cell.first));
    offset += sizeof(target.cell.first);
    std::memcpy(&target.cell.second, packet.data() + offset, sizeof(target.cell.second));
    offset += sizeof(target.cell.second);
    int nameLength;
    std::memcpy(&nameLength, packet.data() + offset, sizeof(nameLength));
    offset += sizeof(nameLength);

    if (nameLength > 0) {
      target.name.append(nameLength, '\0');
      std::memcpy(&target.name[0], packet.data() + offset, nameLength);
      offset += nameLength;
    }

    CNaviInfo* info = this->FindObject(map);
    if (info == nullptr) {
      continue;
    }

    target.object = info;
    this->states.push_back(target);
  }

  return true;
}

// OFFSET: 0x00B97750
// FUNCTION: fn_19600
bool CNavigationManager::BuildRoute(int startX, int startY, int destX, int destY, bool collectCells) {
  this->movementRoute.points.erase(this->movementRoute.points.begin(), this->movementRoute.points.end());
  const bool found = this->pathFinder.FindPath(0, startX, startY, 8, 8, destX, destY, 1, this->movementRoute, 15);
  this->pathFinder.Reset();
  if (!collectCells) {
    return found;
  }

  this->cells.clear();
  if (found) {
    CNaviInfo* info = this->FindObject(g_session.m_navigationPlayerMap);
    if (info == nullptr) {
      std::string resolved = ResourceMgr::Instance().ResolveMapName(g_session.m_navigationPlayerMap);
      info = this->FindObject(resolved.c_str());
    }
    if (info != nullptr) {
      const int height = info->GetCellY();
      const int width = info->GetCellX();
      int offsetX;
      int offsetY;
      const float scale = this->FitToSquare(&offsetX, &offsetY, width, height, 126.0f);
      const auto end = this->movementRoute.points.end();
      for (auto point = this->movementRoute.points.begin(); point != end; ++point) {
        NaviCell cell;
        cell.x = static_cast<int>(point->x * scale + offsetX);
        cell.y = static_cast<int>(126.0f - (point->y * scale + offsetY));

        bool exists = false;
        for (auto other = this->cells.begin(), last = this->cells.end(); other != last; ++other) {
          if (other->x == cell.x && other->y == cell.y) {
            exists = true;
            break;
          }
        }
        if (!exists) {
          this->cells.push_back(cell);
        }
      }

      if (g_windowMgr.navigationWnd != nullptr) {
        g_windowMgr.navigationWnd->Invalidate();
      }
    }
  }
  return found;
}

// OFFSET: 0x00B97980
// FUNCTION: fn_19601
void CNavigationManager::RequestPrivateAirship(std::string mapName, int itemId) {
  if (mapName.size() == 0) {
    return;
  }

  if (itemId == ITEMID_NYANGVINE_FRUIT) {
    UIPayConfirmWnd* window = new UIPayConfirmWnd();
    window->Configure(LookupMessage(MSI_PAY_CONFIRM_BY_NYANGVINE_FRUIT), ITEMID_NYANGVINE_FRUIT);
    window->SendMsg(nullptr, UM_SET_MODAL, 1, 0, 0, 0);
    window->SetId(ID_PAY_CONFIRM_WND);
    g_windowMgr.AddRendered(window);
    if (g_windowMgr.RunModal(window) != ID_YES) {
      return;
    }
  }

  PrivateAirshipRequestPacket packet;
  packet.id = ID_CZ_REQ_PRIVATE_AIRPLANE_CALL;
  strcpy_s(packet.mapName, sizeof(packet.mapName), mapName.c_str());
  packet.itemId = itemId;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x00B97B90
// FUNCTION: fn_19602
int CNavigationManager::Navigate(std::pair<int, int> targetCell) {
  if (this->IsPlayerAtTarget(targetCell)) {
    return NAVIGATION_RESULT_HERE;
  }

  if (this->RequestRoute(targetCell) != NAVIGATION_RESULT_NOT_SAME_MAP) {
    return this->RouteFromPlayer();
  }
  if (!this->RouteToSavedTarget(targetCell)) {
    return NAVIGATION_RESULT_FAIL_TARGET;
  }
  if (!this->CollectStartLinks()) {
    return NAVIGATION_RESULT_FAIL_START_DATA;
  }
  const int type = this->savedTarget.type;
  this->routeResult =
    this->data.FindRoute(
      &this->nodes, type != NAVIGATION_TARGET_NPC && type != NAVIGATION_TARGET_CELL, this->allowGates, this->includeObjects, this->allowWarps, this->routeSide
    );
  if (this->routeResult == 0) {
    return NAVIGATION_RESULT_FAIL_ROUTE;
  }
  return this->RouteFromPlayer();
}

// OFFSET: 0x00B97DD0
// FUNCTION: fn_51527
__forceinline std::pair<int, int> CNavigationManager::MapCellToView(CNaviInfo* info, int cellX, int cellY, float size) const {
  std::pair<int, int> view(-1, -1);
  if (info == nullptr) {
    return view;
  }

  int offsetX;
  int offsetY;
  const float scale = this->FitToSquare(&offsetX, &offsetY, info->GetCellX(), info->GetCellY(), size);
  view.first = static_cast<int>(cellX * scale + offsetX);
  view.second = static_cast<int>(static_cast<int>(size) - (cellY * scale + offsetY));
  return view;
}

// OFFSET: 0x00B97E90
// FUNCTION: fn_19603
NaviCell* CNavigationManager::MapCellToView(NaviCell* out, const char* mapName, int cellX, int cellY, float size) {
  CNaviInfo* info = this->FindObject(mapName);
  if (info == nullptr) {
    const std::string resolved = ResourceMgr::Instance().ResolveMapName(mapName);
    info = this->FindObject(resolved.c_str());
  }

  out->x = -1;
  out->y = -1;
  if (info != nullptr) {
    const int height = info->GetCellY();
    const int width = info->GetCellX();
    int offsetX;
    int offsetY;
    const float scale = this->FitToSquare(&offsetX, &offsetY, width, height, size);
    out->x = static_cast<int>(cellX * scale + offsetX);
    out->y = static_cast<int>(static_cast<int>(size) - (cellY * scale + offsetY));
  }
  return out;
}

// OFFSET: 0x00B97FC0
// FUNCTION: fn_19604
std::string CNavigationManager::SelectedNodeText() {
  char buffer[0x32];
  std::memset(buffer, 0, sizeof(buffer));

  if (!this->nodes.empty() && this->selectedNode >= 0) {
    if (this->nodes.size() <= static_cast<unsigned>(this->selectedNode)) {
      this->selectedNodeText.assign(buffer, std::strlen(buffer));
      return this->selectedNodeText;
    }

    CNavi_Link* node = this->nodes[this->selectedNode];
    std::sprintf(buffer, "%s %d %d...", node->GetInfo()->GetName(), node->GetCell().first, node->GetCell().second);
    this->selectedNodeText.assign(buffer, std::strlen(buffer));
    return this->selectedNodeText;
  }

  if (this->viewMode == NAVIGATION_VIEW_ROUTE) {
    CNaviInfo* info = this->data.GetInfo();
    if (info != nullptr) {
      std::sprintf(buffer, "%s %d %d...", info->GetName(), DestinationCell(this->data).first, DestinationCell(this->data).second);
    }
  }

  this->selectedNodeText = buffer;
  return this->selectedNodeText;
}

// OFFSET: 0x00B981A0
// FUNCTION: fn_19605
std::string CNavigationManager::SubDestinationText() {
  char buffer[0x32];
  std::memset(buffer, 0, sizeof(buffer));

  CNaviInfo* info = this->data.GetInfo();
  if (info != nullptr) {
    if (DestinationCell(this->data).first > 0) {
      std::sprintf(buffer, ">.%s %d %d", info->GetName(), DestinationCell(this->data).first, DestinationCell(this->data).second);
    } else {
      std::sprintf(buffer, ">.%s", info->GetName());
    }
  }

  this->subDestinationText = buffer;
  return this->subDestinationText;
}

// OFFSET: 0x00B982D0
// FUNCTION: fn_19606
std::string CNavigationManager::DestinationText() {
  char buffer[0x32];
  std::memset(buffer, 0, sizeof(buffer));

  if (!this->nodes.empty() && this->selectedNode >= 0) {
    if (this->nodes.size() <= static_cast<unsigned>(this->selectedNode)) {
      return std::string(buffer);
    }

    CNavi_Link* node = this->nodes[this->selectedNode];
    std::sprintf(buffer, "%s %d %d", node->GetInfo()->GetName(), node->GetCell().first, node->GetCell().second);
    this->destinationText = buffer;
    return this->destinationText;
  }

  if (this->viewMode == NAVIGATION_VIEW_ROUTE) {
    CNaviInfo* info = this->data.GetInfo();
    if (info != nullptr) {
      std::sprintf(buffer, "%s %d %d", info->GetName(), DestinationCell(this->data).first, DestinationCell(this->data).second);
    }
  }

  this->destinationText = buffer;
  return this->destinationText;
}

// OFFSET: 0x00B984C0
// FUNCTION: fn_19607
std::string CNavigationManager::DestinationTitle() {
  char buffer[0x32];
  std::memset(buffer, 0, sizeof(buffer));

  if (this->nodes.empty() || this->selectedNode < 0) {
    if (this->viewMode == NAVIGATION_VIEW_ROUTE) {
      const std::pair<int, int> cell = this->data.GetCell();
      CNaviInfo* info = this->data.GetInfo();
      if (info != nullptr) {
        this->destinationTitle.assign(info->GetTitle());
      }
      return this->destinationTitle;
    }

    this->destinationTitle.assign(buffer, std::strlen(buffer));
    return this->destinationTitle;
  }

  if (this->nodes.size() <= static_cast<unsigned>(this->selectedNode)) {
    this->destinationTitle.assign(buffer, std::strlen(buffer));
    return this->destinationTitle;
  }

  this->destinationTitle.assign(this->nodes[this->selectedNode]->GetInfo()->GetTitle());
  return this->destinationTitle;
}

// OFFSET: 0x00B98630
// FUNCTION: fn_19608
std::string CNavigationManager::RouteText() {
  char buffer[0x32];
  std::memset(buffer, 0, sizeof(buffer));

  CNaviInfo* info = this->data.GetInfo();
  if (info != nullptr) {
    if (DestinationCell(this->data).first > 0) {
      StringFormat(buffer, sizeof(buffer), static_cast<std::size_t>(-1), "[%s] -> %s %d %d", LookupMessage(MSI_NAVIGATION_DESTINATION), info->GetName(), DestinationCell(this->data).first, DestinationCell(this->data).second);
    } else {
      StringFormat(buffer, sizeof(buffer), static_cast<std::size_t>(-1), "[%s] %s", LookupMessage(MSI_NAVIGATION_DESTINATION), info->GetName());
    }
  }

  this->routeText = buffer;
  return this->routeText;
}

// OFFSET: 0x00B98780
// FUNCTION: fn_19609
__declspec(noinline) void CNavigationManager::ShowRouteResult(int result, int mode) {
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

// OFFSET: 0x00B98E40
// FUNCTION: fn_19610
bool CNavigationManager::SavedTargetText(char* out, int size) {
  if (out == nullptr || this->savedTarget.object == nullptr) {
    return false;
  }

  std::memset(out, 0, size);
  char text[0x104];
  std::memset(text, 0, sizeof(text));

  if (this->savedTarget.type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* object = static_cast<CNavi_Object*>(this->savedTarget.object);
    CNaviInfo* info = object->GetInfo();
    std::sprintf(text, "%s %d %d", info->GetName(), object->GetCell().first, object->GetCell().second);
  } else if (this->savedTarget.type == NAVIGATION_TARGET_MOB) {
    std::sprintf(text, "%s", static_cast<CNavi_Object*>(this->savedTarget.object)->GetInfo()->GetName());
  } else if (this->savedTarget.type == NAVIGATION_TARGET_MAP) {
    std::sprintf(text, "%s", static_cast<CNaviInfo*>(this->savedTarget.object)->GetName());
  } else if (this->savedTarget.type == NAVIGATION_TARGET_CELL) {
    CNaviInfo* info = static_cast<CNaviInfo*>(this->savedTarget.object);
    std::sprintf(text, "%s %d %d", info->GetName(), this->data.GetCell().first, this->data.GetCell().second);
  } else {
    return false;
  }

  if (size <= static_cast<int>(std::strlen(text))) {
    char truncated[0x104];
    std::memset(truncated, 0, sizeof(truncated));
    std::memcpy(truncated, text, size - 4);
    std::sprintf(out, "%s...", truncated);
    return true;
  }

  std::memcpy(out, text, std::strlen(text));
  return true;
}

// OFFSET: 0x00B99030
// FUNCTION: fn_19611
bool CNavigationManager::StartNavigation(std::string name, int type, unsigned char mode, bool flag, int x, int y, int id) {
  if (type < NAVIGATION_TARGET_CELL || type > NAVIGATION_TARGET_UNKNOWN_4 || name.size() == 0) {
    return false;
  }

  const NaviCell cell{x, y};
  const char* playerMap = g_session.m_navigationPlayerMap;
  if (std::strchr(playerMap, '@')) {
    if (!IsSameInstanceMap(playerMap, name)) {
      this->ShowRouteResult(NAVIGATION_RESULT_UNABLE_TO_GUIDE_MAP, NAVIGATION_RESULT_DISPLAY_CHAT);
      return false;
    }
  }

  CNaviInfo* info = this->FindObject(name.c_str());
  if (!info) {
    const std::string resolved = ResourceMgr::Instance().ResolveMapName(name.c_str());
    info = this->FindObject(resolved.c_str());
    if (!info) {
      return false;
    }
  }

  NavigationTarget target(type, nullptr);
  std::string text = info->GetName();
  if (type == NAVIGATION_TARGET_MAP) {
    target.object = info;
  } else if (type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* npc = info->FindNpcAt(cell.x, cell.y);
    if (!npc) {
      this->ShowRouteResult(NAVIGATION_RESULT_NO_DATA, NAVIGATION_RESULT_DISPLAY_CHAT);
      return false;
    }
    text.push_back(' ');
    text += npc->GetName();
    target.object = npc;
  } else if (type == NAVIGATION_TARGET_MOB) {
    CNavi_Object* mob = info->FindMobByIndex(id);
    if (!mob) {
      this->ShowRouteResult(NAVIGATION_RESULT_NO_DATA, NAVIGATION_RESULT_DISPLAY_CHAT);
      return false;
    }
    text.push_back(' ');
    text += mob->GetName();
    target.object = mob;
  } else if (type == NAVIGATION_TARGET_CELL) {
    target.object = info;
  } else {
    return false;
  }

  this->currentTarget = this->savedTarget = target;
  this->searchText = text;
  this->hideWindow = flag;
  this->SetRouteOptions(mode);
  if (this->UpdateSearchResults()) {
    this->selectedPath = 0;
    this->selectedPathNode = 0;
  }

  {
    const int result = this->Navigate(std::make_pair(cell.x, cell.y));
    this->ShowRouteResult(result, NAVIGATION_RESULT_DISPLAY_CHAT);
    if (result < NAVIGATION_RESULT_SUCCESS) {
      return false;
    }
  }

  if (g_windowMgr.roMapWnd) {
    g_windowMgr.roMapWnd->RefreshWorldMapSelection();
    g_windowMgr.roMapWnd->RefreshWorldMapLevels();
    g_windowMgr.roMapWnd->RefreshWorldMapMarks();
  }

  this->displayMode = NAVIGATION_DISPLAY_ROUTE;
  if (g_windowMgr.navigationWnd) {
    this->hideWindow = false;
  }
  if (!this->hideWindow) {
    if (g_windowMgr.navigationWnd) {
      g_windowMgr.navigationWnd->RefreshLayout();
    } else {
      g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
    }
  }

  {
    std::string recordName = name;
    if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
      char packet[400] = {};
      NavigationRouteRecord record = {};
      record.header = ReplayUiRecordHeader(REPLAY_UI_START_NAVIGATION);
      record.length = sizeof(record);
      std::memcpy(record.mapName, recordName.c_str(), recordName.size());
      record.type = type;
      record.mode = mode;
      record.flag = flag;
      record.x = cell.x;
      record.y = cell.y;
      record.id = id;
      std::memcpy(packet, &record, sizeof(record));

      Replay::Instance().Record(static_cast<std::uint16_t>(record.length), packet, REPLAY_PACKET_TIME_ZERO, 0);
    }
  }
  return true;
}

// OFFSET: 0x00B995D0
// FUNCTION: fn_19612
bool CNavigationManager::SearchNavigation(std::string name, int type, bool flag) {
  if (type >= NAVIGATION_SEARCH_ALL && type <= NAVIGATION_SEARCH_UNKNOWN_4) {
    this->searchText = name;
    this->hideWindow = flag;
    this->searchType = type;
    g_navigationManager.UpdateSearchResults();

    if (!this->hideWindow) {
      if (g_windowMgr.navigationWnd == nullptr) {
        g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
      } else {
        g_windowMgr.navigationWnd->SendMsg(nullptr, UM_COMMAND, ID_BASE, 0, 0, 0);
        if (g_windowMgr.roMapWnd != nullptr) {
          g_windowMgr.roMapWnd->RefreshWorldMapLevels();
        }
      }

      g_windowMgr.Promote(g_windowMgr.navigationWnd);
    }

    return true;
  }

  return false;
}

// OFFSET: 0x00B996D0
// FUNCTION: fn_19613
void CNavigationManager::LoadSettings() {
  RegistryKey key;
  std::string subKey(g_subKey);
  subKey += "\\Navigation";
  if (key.Open(HKEY_LOCAL_MACHINE, subKey.c_str())) {
    DWORD viewIcon = 0;
    if (key.Query("ViewIcon", REG_DWORD, reinterpret_cast<BYTE*>(&viewIcon), sizeof(viewIcon))) {
      this->viewIcon = viewIcon;
    }
  }
}

// OFFSET: 0x00B99830
// FUNCTION: fn_51517
int CNavigationManager::GetSelectedPathState(int index) const {
  const int path = this->selectedPath;
  if (path >= 0 && static_cast<unsigned int>(path) < this->nodePaths.size() && index >= 0 &&
      static_cast<unsigned int>(index) < this->nodePaths[path].size()) {
    return this->nodePaths[path][index];
  }
  return -1;
}

// OFFSET: 0x00B99890
// FUNCTION: fn_19614
void CNavigationManager::DrawRoute(const float* matrix) {
  if (!this->drawRoute || this->movementRoute.points.empty() || this->ground == nullptr) {
    return;
  }

  int playerX = 0;
  int playerY = 0;
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->PlayerCell(&playerX, &playerY);
  }

  int visible = 0;
  const int maxY = playerY + 10;
  const int minY = playerY - 10;
  const int minX = playerX - 10;
  const int maxX = playerX + 10;
  const PathCell& last = this->movementRoute.points.back();
  const int lastX = last.x;
  const int lastY = last.y;

  if (minX < lastX && maxX > lastX && minY < lastY && maxY > lastY) {
    visible = 1;
    std::uint32_t color;
    if (this->drawDestination && std::strcmp(g_session.m_navigationPlayerMap, this->data.GetInfo()->GetName()) == 0) {
      color = 0xEEFFFFFF;
    } else {
      color = 0xEE64AAFF;
    }

    this->DrawLocationMarker(matrix, lastX, lastY, color);
  }

  const int blink = static_cast<int>(timeGetTime() % 1000 / 100);

  for (unsigned index = 0; index < this->movementRoute.points.size() - 1; index += 2) {
    const int x = this->movementRoute.points[index].x;
    const int y = this->movementRoute.points[index].y;
    if (minX < x && maxX > x && minY < y && maxY > y) {
      ++visible;
      CTexture* texture = g_texMgr.Load(this->labels[this->movementRoute.points[index + 1].metadata].c_str(), 0, false, true, false);
      const std::uint32_t color = blink == static_cast<int>(index) % 10 ? 0xEEFFFFFF : 0x99FFFFFF;
      this->ground->DrawCellDecal(matrix, x, y, color, *texture, g_groundGridUV);
    }
  }

  if (visible == 0 && this->movementRoute.points.size() != 0) {
    this->BuildRoute(playerX, playerY, this->movementRoute.points[this->movementRoute.points.size() - 1].x, this->movementRoute.points[this->movementRoute.points.size() - 1].y, true);
  }
}

// OFFSET: 0x00B99BE0
// FUNCTION: fn_48731
void CNavigationManager::DrawLocationMarker(const float* matrix, int x, int y, std::uint32_t color) {
  const DWORD now = timeGetTime();
  if (static_cast<int>(now - g_locationTick) >= 0x96) {
    g_locationTick = now;
    if (++g_locationFrame > 4) {
      g_locationFrame = 1;
    }
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode && mode->scene && mode->scene->ground) {
    GroundGeometry* ground = mode->scene->ground;
    ground->DrawTerrainOverlay(
      matrix, x, y, color,
      g_texMgr.Load(FormatOwnedString("유저인터페이스\\navigation_interface3\\location%d.tga", g_locationFrame).c_str(), 0, false, true, false)
    );
  }
}

// OFFSET: 0x00B99CE0
// FUNCTION: fn_19615
std::vector<unsigned char> CNavigationManager::WriteReplayState() {
  std::vector<unsigned char> output;
  const auto append = [&output](const std::vector<unsigned char>& record) { output.insert(output.end(), record.begin(), record.end()); };

  append(MakeNavigationReplayRecord(NAVIGATION_REPLAY_BEGIN, nullptr, 0));
  append(MakeNavigationReplayRecord(NAVIGATION_REPLAY_UNKNOWN_8002, &this->allowGates, 1));
  append(MakeNavigationReplayRecord(NAVIGATION_REPLAY_UNKNOWN_8003, &this->includeObjects, 1));
  append(MakeNavigationReplayRecord(NAVIGATION_REPLAY_UNKNOWN_8004, &this->allowWarps, 1));
  append(MakeNavigationReplayRecord(NAVIGATION_REPLAY_ROUTE_SIDE, &this->routeSide, 4));

  for (std::size_t i = 0; i < this->nodes.size(); ++i) {
    const std::vector<char> buffer = this->WriteLink(this->nodes[i]);
    append(MakeNavigationReplayRecord(NAVIGATION_REPLAY_NODE, buffer.data(), buffer.size()));
  }

  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SAVED_CELL_X, &this->savedCellX, 4));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SAVED_CELL_Y, &this->savedCellY, 4));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_EXPANDED_MAP, &this->expandedMap, 1));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_DISPLAY_MODE, &this->displayMode, 4));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SEARCH_TYPE, &this->searchType, 4));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_PREVIEW_TYPE, &this->previewType, 4));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_DRAW_ROUTE, &this->drawRoute, 1));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_ROUTE_RESULT, &this->routeResult, 4));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_ROUTE_FLAG, &this->routeFlag, 1));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SELECTED_NODE, &this->selectedNode, 4));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_HIDE_WINDOW, &this->hideWindow, 1));
  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_VIEW_MODE, &this->viewMode, 4));
  if (!this->searchText.empty()) {
    append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SEARCH_TEXT, this->searchText.c_str(), this->searchText.size()));
  }

  std::vector<char> target;
  for (std::size_t i = 0; i < this->states.size(); ++i) {
    target = this->WriteTarget(this->states[i]);
    const auto length = target.size();
    if (target.size() != 0) {
      append(MakeNavigationReplayRecord(NAVIGATION_REPLAY_STATE_TARGET, target.data(), length));
    }
  }

  target = this->WriteTarget(this->currentTarget);
  if (target.size() != 0) {
    append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_CURRENT_TARGET, target.data(), target.size()));
  }

  target = this->WriteTarget(this->savedTarget);
  if (target.size() != 0) {
    append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SAVED_TARGET, target.data(), target.size()));
  }

  const int count = static_cast<int>(this->movementRoute.points.size());
  if (count > 1) {
    NaviCell route[2];
    route[0].x = this->movementRoute.points[0].x;
    route[0].y = this->movementRoute.points[0].y;
    route[1].x = this->movementRoute.points[count - 1].x;
    route[1].y = this->movementRoute.points[count - 1].y;
    append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_ROUTE_ENDPOINTS, route, sizeof(route)));
  }

  append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_END, nullptr, 0));
  return output;
}

// OFFSET: 0x00B9B080
// FUNCTION: fn_19616
int CNavigationManager::LoadReplayState(const std::vector<unsigned char>& data) {
  g_windowMgr.CloseWindow(WID_NAVIGATIONV4WND);
  this->Reset(true);
  if (data.empty()) {
    return -1;
  }

  std::vector<char> buffer;
  ReplayTaggedRecordHeader header;
  unsigned offset = 0;

  header.Clear();
  header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data() + offset);
  offset += 6;
  if (NAVIGATION_REPLAY_BEGIN != header.id) {
    offset = static_cast<unsigned>(-1);
    return static_cast<int>(offset);
  }
  while (data.size() > offset) {
      header.Clear();
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(data.data() + offset);
      offset += 6;

      switch (header.id) {
      case NAVIGATION_REPLAY_STATE_TARGET: {
        const auto length = header.bytes + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        NavigationTarget target = this->ReadTarget(buffer.data(), header.bytes);
        if (target.object != nullptr) {
          this->states.push_back(target);
        }
        break;
      }
      case NAVIGATION_REPLAY_CURRENT_TARGET: {
        const auto length = header.bytes + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->currentTarget = this->ReadTarget(buffer.data(), header.bytes);
        break;
      }
      case NAVIGATION_REPLAY_SAVED_TARGET: {
        const auto length = header.bytes + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->savedTarget = this->ReadTarget(buffer.data(), header.bytes);
        break;
      }
      case NAVIGATION_REPLAY_SAVED_CELL_X:
        std::memcpy(&this->savedCellX, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_SAVED_CELL_Y:
        std::memcpy(&this->savedCellY, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_EXPANDED_MAP:
        std::memcpy(&this->expandedMap, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_VIEW_MODE:
        std::memcpy(&this->viewMode, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_DISPLAY_MODE:
        std::memcpy(&this->displayMode, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_SEARCH_TYPE:
        std::memcpy(&this->searchType, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_SEARCH_TEXT: {
        const auto length = header.bytes + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        this->searchText = buffer.data();
        break;
      }
      case NAVIGATION_REPLAY_PREVIEW_TYPE:
        std::memcpy(&this->previewType, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_DRAW_ROUTE:
        std::memcpy(&this->drawRoute, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_ROUTE_RESULT:
        std::memcpy(&this->routeResult, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_ROUTE_FLAG:
        std::memcpy(&this->routeFlag, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_ROUTE_ENDPOINTS: {
        const auto length = header.bytes + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        const NaviCell* route = reinterpret_cast<const NaviCell*>(buffer.data());
        const int routeX = route[1].x;
        const int routeY = route[1].y;
        this->SetSavedDestination(std::pair<int, int>(routeX, routeY));

        CGameMode* mode = g_modeMgr.GetGameMode();
        if (mode) {
          CWorld* scene = mode->scene;
          if (scene) {
            C3dAttr* terrain = scene->terrain;
            if (terrain) {
              this->ground = scene->ground;
              this->pathFinder.SetAttr(terrain);
            }
          }
        }
        break;
      }
      case NAVIGATION_REPLAY_NODE: {
        const auto length = header.bytes + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.bytes);
        offset += header.bytes;
        CNavi_Link* node = this->ReadObject(buffer.data());
        if (node != nullptr) {
          this->nodes.push_back(node);
        }
        break;
      }
      case NAVIGATION_REPLAY_SELECTED_NODE:
        std::memcpy(&this->selectedNode, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_UNKNOWN_8002:
        std::memcpy(&this->includeObjects, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_UNKNOWN_8003:
        std::memcpy(&this->allowWarps, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_UNKNOWN_8004:
        std::memcpy(&this->allowGates, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_ROUTE_SIDE:
        std::memcpy(&this->routeSide, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_HIDE_WINDOW:
        std::memcpy(&this->hideWindow, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      case NAVIGATION_REPLAY_END:
        this->ResumeRoute();
        return static_cast<int>(offset);
      default:
        offset += header.bytes;
        break;
      }
  }
  return static_cast<int>(offset);
}

// OFFSET: 0x00B97090
// FUNCTION: fn_19596
bool CNavigationManager::IsCurrentTarget(const char* name) const {
  if (name == nullptr) {
    return false;
  }

  void* object = this->currentTarget.object;
  if (object == nullptr) {
    return false;
  }

  const int type = this->currentTarget.type;
  if (type != NAVIGATION_TARGET_CELL && type != NAVIGATION_TARGET_MAP) {
    if (type != NAVIGATION_TARGET_NPC && type != NAVIGATION_TARGET_MOB && type != NAVIGATION_TARGET_ROUTE_NODE) {
      return false;
    }

    object = static_cast<CNavi_Object*>(object)->GetInfo();
    if (object == nullptr) {
      return false;
    }
  }

  const CNaviInfo* info = static_cast<CNaviInfo*>(object);
  if (std::strcmp(info->GetName(), name) == 0) {
    return true;
  }

  const std::string resolved = ResourceMgr::Instance().ResolveMapName(name);
  if (std::strcmp(info->GetName(), resolved.c_str()) == 0) {
    return true;
  }

  return false;
}

// OFFSET: 0x00B971D0
// FUNCTION: fn_19597
int CNavigationManager::GetCurrentTargetType() const {
  return this->currentTarget.type;
}

// OFFSET: 0x00BA0AE0
// FUNCTION: fn_19635
int CNavigationManager::SaveCurrentTarget() {
  const int type = this->currentTarget.type;
  if (type == NAVIGATION_TARGET_ROUTE_NODE) {
    return NAVIGATION_RESULT_FAIL_TARGET_ROUTE;
  }
  if ((type != NAVIGATION_TARGET_MAP && type != NAVIGATION_TARGET_NPC && type != NAVIGATION_TARGET_MOB && type != NAVIGATION_TARGET_CELL) ||
      !this->currentTarget.object) {
    return NAVIGATION_RESULT_FAIL_TARGET;
  }
  this->savedTarget = this->currentTarget;
  return NAVIGATION_RESULT_SUCCESS;
}

// OFFSET: 0x00BA0B60
// FUNCTION: fn_50888
bool CNavigationManager::SetSavedDestination(std::pair<int, int> cell) {
  if (this->savedTarget.object == nullptr) {
    return false;
  }

  CNaviInfo* info;
  std::pair<int, int> destination(-1, -1);
  if (this->savedTarget.type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* object = static_cast<CNavi_Object*>(this->savedTarget.object);
    info = object->GetInfo();
    destination = object->GetCell();
  } else if (this->savedTarget.type == NAVIGATION_TARGET_MOB) {
    info = static_cast<CNavi_Object*>(this->savedTarget.object)->GetInfo();
  } else if (this->savedTarget.type == NAVIGATION_TARGET_MAP) {
    info = static_cast<CNaviInfo*>(this->savedTarget.object);
  } else if (this->savedTarget.type == NAVIGATION_TARGET_CELL) {
    info = static_cast<CNaviInfo*>(this->savedTarget.object);
    destination = cell;
  } else {
    return false;
  }

  this->data.SetDestination(info, destination.first, destination.second);
  return true;
}

// OFFSET: 0x00BA0C30
// FUNCTION: fn_50886
void CNavigationManager::ShowSearchNotice() {
  if (this->data.GetInfo() && !this->data.GetInfo()->IsSearchable(this->data.GetInfo()->GetName())) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NAVIGATION_NOT_SEARCH_INMAP_MSG)), 0x0A0AFF, 0, 0, 0);
  }
}

// OFFSET: 0x00BA0C90
// FUNCTION: fn_19636
bool CNavigationManager::RouteToSavedTarget(std::pair<int, int> cell) {
  if (this->savedTarget.object == nullptr) {
    return false;
  }

  std::pair<int, int> target(-1, -1);
  this->data.endLinks.clear();
  const int type = this->savedTarget.type;
  CNaviInfo* info;
  if (type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* object = static_cast<CNavi_Object*>(this->savedTarget.object);
    if (object->LinkCount() == 0) {
      return false;
    }
    info = object->GetInfo();
    target = object->GetCell();
    this->data.endLinks = object->CopyLinks();
  } else {
    if (type == NAVIGATION_TARGET_MOB) {
      info = static_cast<CNavi_Object*>(this->savedTarget.object)->GetInfo();
    } else if (type == NAVIGATION_TARGET_MAP) {
      info = static_cast<CNaviInfo*>(this->savedTarget.object);
    } else if (type == NAVIGATION_TARGET_CELL) {
      target.first = cell.first;
      info = static_cast<CNaviInfo*>(this->savedTarget.object);
      target.second = cell.second;
      std::string name(info->GetName());
      name = ResourceMgr::Instance().ResolveMapName(name.c_str());
      if (!this->pathFinder.LoadAttr(name) || !this->pathFinder.Walkable(cell.first, cell.second)) {
        return false;
      }
    } else {
      return false;
    }

    std::vector<CNavi_Link*> links;
    bool (CNaviData::*collect)(CNaviInfo*, std::vector<CNavi_Link*>*) = &CNaviData::CollectLinksTo;
    if (!(this->data.*collect)(info, &links)) {
      return false;
    }

    int cost = 0;
    MovementRouteInterpolation route;
    std::vector<CNavi_Link*>::iterator it = links.begin();
    std::vector<CNavi_Link*>::iterator end = links.end();
    for (; it != end; ++it) {
      if (this->savedTarget.type == NAVIGATION_TARGET_CELL) {
        this->pathFinder.Reset();
        cost = 0;
        if ((*it)->GetLinkedCell().first == target.first && (*it)->GetLinkedCell().second == target.second) {
          cost = 1;
        } else if (this->pathFinder.FindPath(1, (*it)->GetLinkedCell().first, (*it)->GetLinkedCell().second, 8, 8, target.first, target.second, 10, route, 15)) {
          cost = static_cast<int>(route.points.size());
        } else {
          continue;
        }
      }
      this->data.endLinks.push_back(NaviLink{*it, cost});
    }
  }

  if (this->data.endLinks.empty()) {
    return false;
  }
  return this->data.SetDestination(info, target.first, target.second);
}

// OFFSET: 0x00BA10C0
// FUNCTION: fn_19637
bool CNavigationManager::SelectTarget(int nodeIndex) {
  this->currentTarget = this->ChooseTarget(nodeIndex);
  return this->LoadTargetPreview();
}

// OFFSET: 0x00BA1260
// FUNCTION: fn_19638
bool CNavigationManager::UpdateGround() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode == nullptr) {
    return false;
  }
  auto* scene = mode->scene;
  if (scene == nullptr) {
    return false;
  }
  auto* terrain = scene->terrain;
  if (terrain == nullptr) {
    return false;
  }
  this->ground = scene->ground;
  this->pathFinder.SetAttr(terrain);
  return true;
}

// OFFSET: 0x00BA12A0
// FUNCTION: fn_19639
int CNavigationManager::StateCount() const {
  return static_cast<int>(this->states.size());
}

// OFFSET: 0x00BA12C0
// FUNCTION: fn_19640
int CNavigationManager::NodeCount() const {
  return static_cast<int>(this->nodes.size());
}

// OFFSET: 0x00BA12D0
// FUNCTION: fn_19641
void CNavigationManager::CancelRoute() {
  this->Reset(false);
  this->displayMode = NAVIGATION_DISPLAY_SEARCH;
  if (!this->hideWindow) {
    this->viewMode = NAVIGATION_VIEW_SEARCH;
    if (g_windowMgr.navigationWnd != nullptr) {
      g_windowMgr.navigationWnd->RefreshLayout();
    }
  }
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NAVIGATION_RS_MAPTMAP_SUCCESS)), 0x62B0FF, 0, 0, 0);
}

// OFFSET: 0x00BA1330
// FUNCTION: fn_19642
void CNavigationManager::SaveSettings() {
  RegistryKey key;
  std::string subKey(g_subKey);
  subKey += "\\Navigation";
  if (key.Create(HKEY_LOCAL_MACHINE, subKey.c_str())) {
    DWORD viewIcon = this->viewIcon;
    key.Set("ViewIcon", REG_DWORD, reinterpret_cast<const BYTE*>(&viewIcon), sizeof(viewIcon));
  }
}

// OFFSET: 0x00B8CC10
// FUNCTION: fn_19429
CNaviInfo::~CNaviInfo() {
  this->index = 0;
  this->type = NAVIGATION_MAP_STANDARD;
  this->name.clear();
  this->title.clear();
  this->cellX = 0;
  this->cellY = 0;

  this->ClearObjects();
}

// OFFSET: 0x00B8DD00
// FUNCTION: fn_51514
void CNaviInfo::ClearObjects() {
  for (std::vector<CNavi_Object*>::iterator it = this->npcs.begin(); it != this->npcs.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->npcs.clear();

  for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != this->mobs.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->mobs.clear();

  for (std::vector<CNavi_Link*>::iterator it = this->links.begin(); it != this->links.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->links.clear();
}

// OFFSET: 0x00B92580
// FUNCTION: fn_19551
CNavigationManager::CNavigationManager() {
  this->viewIcon = 1;
  this->allowGates = false;
  this->includeObjects = false;
  this->allowWarps = false;
  this->savedCellY = -1;
  this->savedCellX = -1;
  this->hideWindow = false;
  this->expandedMap = false;
  this->Reset(true);
  this->pathFinder.useNodePool = true;
  this->playerMapInfo = nullptr;

  char buffer[0x104];
  for (int i = 0; i < 8; ++i) {
    std::memset(buffer, 0, sizeof(buffer));
    std::sprintf(buffer, "유저인터페이스\\navigation_interface3\\navi_grid%d_%d.tga", this->viewIcon, i);
    this->labels[i] = buffer;
  }

  this->drawDestination = false;
}

// OFFSET: 0x00B92A70
// FUNCTION: fn_19554
NavigationTarget::NavigationTarget(int type, void* object) {
  this->type = type;
  this->object = object;
  this->cell.first = -1;
  this->cell.second = -1;
}

// OFFSET: 0x00B92CA0
// FUNCTION: fn_45448
CNavigationManager::~CNavigationManager() {
  this->Reset(true);
  this->playerMapInfo = nullptr;
}

// OFFSET: 0x00B92FC0
// FUNCTION: fn_51238
UIPayConfirmWnd::~UIPayConfirmWnd() = default;

// OFFSET: 0x00B959D0
// FUNCTION: fn_19574
void CNavigationManager::ClearRouteNodes() {
  for (std::vector<NaviRouteLine>::iterator it = this->routeLines.begin(); it != this->routeLines.end(); ++it) {
    it->text.clear();
  }
  this->routeLines.clear();
}

// OFFSET: 0x00B95A20
// FUNCTION: fn_19575
void CNavigationManager::ClearNodePaths() {
  for (std::size_t i = 0; i < this->nodePaths.size(); ++i) {
    this->nodePaths[i].clear();
  }
  this->nodePaths.clear();
}

// OFFSET: 0x00B961A0
// FUNCTION: fn_45452
CNaviInfo* CNavigationManager::GetLinkedPlayerInfo() {
  if (!this->playerMapInfo->HasName(g_session.m_navigationPlayerMap)) {
    this->playerMapInfo = this->FindObject(g_session.m_navigationPlayerMap);
  }
  return this->playerMapInfo;
}

// OFFSET: 0x00B961E0
// FUNCTION: fn_19581
bool CNavigationManager::PlayerCell(int* column, int* row) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode == nullptr) {
    return false;
  }
  mode->PlayerCell(column, row);
  return true;
}

// OFFSET: 0x00B96BA0
// FUNCTION: fn_19593
void CNavigationManager::Reset(bool clearAll) {
  if (clearAll) {
    this->ClearNodePaths();
    this->selectedPath = -1;
    this->selectedPathNode = -1;
    this->states.clear();
  }

  this->savedTarget = NavigationTarget();
  this->currentTarget = NavigationTarget();
  this->routeResult = 0;
  this->nodes.clear();
  this->routeFlag = false;
  this->selectedNode = -1;
  this->movementRoute.ResetSegment();
  this->drawRoute = false;
  this->ground = nullptr;
  this->viewMode = NAVIGATION_VIEW_INACTIVE;
  this->searchType = NAVIGATION_SEARCH_ALL;
  this->searchText.clear();
  this->routeSide = NAVIGATION_ROUTE_SIDE_NONE;
  this->previewType = NAVIGATION_PREVIEW_NONE;
  this->previewTexture = nullptr;
  this->previewCell = std::pair<int, int>(-1, -1);
  this->cells.clear();
  this->previewAction = nullptr;
  this->previewSprite = nullptr;
  this->ClearRouteNodes();
}

// OFFSET: 0x00B93110
// FUNCTION: fn_19562
bool CNavigationManager::AddState(const std::vector<std::string>& tokens) {
  if (tokens.size() < 2) {
    return false;
  }

  CNaviInfo* info = this->FindObject(tokens[0].c_str());
  if (info == nullptr) {
    return false;
  }

  const NaviCell cell = this->ParseCell(tokens[1].c_str());
  if (cell.x == -1 || cell.y == -1) {
    return false;
  }

  std::string name;
  for (std::size_t i = 2; i < tokens.size(); ++i) {
    name.append(" ", 1);
    name.append(tokens[i]);
  }

  NavigationTarget target(NAVIGATION_TARGET_CELL, info, cell.x, cell.y, name);
  this->states.push_back(target);
  return true;
}

// OFFSET: 0x00B93670
// FUNCTION: fn_19563
bool CNavigationManager::ParseFlags(const char* text, bool* first, bool* second, bool* third) {
  const char* firstSlash = std::strstr(text, "/");
  if (firstSlash == nullptr) {
    return false;
  }

  const char* rest = firstSlash + 1;
  const char* secondSlash = std::strstr(rest, "/");
  if (secondSlash == nullptr) {
    return false;
  }

  std::string firstText(text, firstSlash);
  if (firstText.empty()) {
    return false;
  }

  std::string secondText(rest, secondSlash);
  if (secondText.empty()) {
    return false;
  }

  std::string thirdText(secondSlash + 1, text + std::strlen(text));
  if (thirdText.empty()) {
    return false;
  }

  const int firstValue = std::atoi(firstText.c_str());
  const int secondValue = std::atoi(secondText.c_str());
  const int thirdValue = std::atoi(thirdText.c_str());
  if ((firstValue == 0 || firstValue == 1) && (secondValue == 0 || secondValue == 1) && (thirdValue == 0 || thirdValue == 1)) {
    *first = firstValue == 1;
    *second = secondValue == 1;
    *third = thirdValue == 1;
    return true;
  }
  return false;
}

// OFFSET: 0x00B938F0
// FUNCTION: fn_19564
__forceinline NaviCell CNavigationManager::ParseCell(const char* text) {
  NaviCell cell;
  const char* slash;
  if (text == nullptr || (slash = std::strstr(text, "/")) == nullptr) {
    cell.x = -1;
    cell.y = -1;
    return cell;
  }

  std::string xText(text, slash);
  if (xText.empty()) {
    cell.x = -1;
    cell.y = -1;
    return cell;
  }

  std::string yText(slash + 1, text + std::strlen(text));
  if (yText.empty()) {
    cell.x = -1;
    cell.y = -1;
    return cell;
  }

  const int x = std::atoi(xText.c_str());
  const int y = std::atoi(yText.c_str());
  if (x >= 0 && x <= 500 && y >= 0 && y <= 500) {
    cell.x = x;
    cell.y = y;
    return cell;
  } else {
    cell.x = -1;
    cell.y = -1;
    return cell;
  }
}

// OFFSET: 0x00B93BA0
// FUNCTION: fn_19565
NavigationTarget CNavigationManager::ReadTarget(const char* data, int size) {
  NavigationTarget target;
  std::memcpy(&target.type, data, sizeof(target.type));
  std::vector<char> buffer(size - 3, '\0');
  if (target.type == NAVIGATION_TARGET_MAP || target.type == NAVIGATION_TARGET_CELL) {
    std::memcpy(buffer.data(), data + sizeof(NaviTargetRecord), size - sizeof(NaviTargetRecord));
    void* object = this->FindObject(buffer.data());
    if (object == nullptr) {
      return NavigationTarget(NAVIGATION_TARGET_CELL, nullptr);
    }
    target.object = object;
  } else {
    target.object = this->ReadTargetObject(data + sizeof(NaviTargetRecord));
  }

  return target;
}

// OFFSET: 0x00B94170
// FUNCTION: fn_19567
CNavi_Object* CNavigationManager::ReadTargetObject(const char* record) {
  const NaviObjectRecord* header = reinterpret_cast<const NaviObjectRecord*>(record);
  const int type = header->type;
  if (!(type > NAVIGATION_OBJECT_NPC_RECORD_LOWER_BOUND && type < NAVIGATION_OBJECT_LINK_RECORD_MIN) &&
      !(type >= NAVIGATION_OBJECT_MOB && type <= NAVIGATION_OBJECT_MOB_RECORD_MAX)) {
    return nullptr;
  }

  const int cellX = header->cellX;
  const int cellY = header->cellY;

  std::size_t offset = 18;
  std::int16_t length = header->nameLength;
  std::string name(record + offset, record + offset + length);
  offset += length;

  length = reinterpret_cast<const NaviStringRecord*>(record + offset)->length;
  offset += 2;
  std::string title(record + offset, record + offset + length);
  offset += length;

  length = reinterpret_cast<const NaviStringRecord*>(record + offset)->length;
  offset += 2;
  std::string map(record + offset, record + offset + length);

  CNaviInfo* info = this->FindObject(map.c_str());
  if (info == nullptr) {
    return nullptr;
  }

  if (type >= NAVIGATION_OBJECT_UNKNOWN_100 && type <= NAVIGATION_OBJECT_UNKNOWN_104) {
    CNavi_Object* npc = info->FindNpcAt(cellX, cellY);
    if (npc != nullptr && std::strcmp(npc->GetName(), name.c_str()) == 0) {
      return npc;
    }
  } else {
    CNavi_Object* mob = info->FindMobByName(name.c_str());
    if (mob != nullptr) {
      return mob;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B94440
// FUNCTION: fn_51525
__forceinline std::vector<char> CNavigationManager::WriteLink(CNavi_Link* link) {
  std::vector<char> buffer;
  if (link != nullptr) {
    const int type = link->GetType();
    const int index = link->GetIndex();
    const std::pair<int, int> cell = link->GetCell();
    std::string name = link->GetName();
    std::string title = link->GetTitle();
    std::string map = link->GetInfo()->GetName();
    std::string linkedMap = link->GetLinkedName();
    const std::pair<int, int> linkedCell = link->GetLinkedCell();

    buffer.resize(linkedMap.size() + 0x20 + title.size() + name.size() + map.size(), '\0');

    reinterpret_cast<NaviObjectRecord*>(buffer.data())->type = type;
    reinterpret_cast<NaviObjectRecord*>(buffer.data())->index = index;
    std::memcpy(&reinterpret_cast<NaviObjectRecord*>(buffer.data())->cellX, &cell, sizeof(cell));

    std::int16_t length = static_cast<std::int16_t>(name.size());
    reinterpret_cast<NaviObjectRecord*>(buffer.data())->nameLength = length;
    std::memcpy(reinterpret_cast<NaviObjectRecord*>(buffer.data())->name, name.c_str(), length);
    int offset = length + offsetof(NaviObjectRecord, name);
    length = static_cast<std::int16_t>(title.size());
    reinterpret_cast<NaviStringRecord*>(buffer.data() + offset)->length = length;
    offset += 2;
    std::memcpy(buffer.data() + offset, title.c_str(), length);
    offset += length;
    length = static_cast<std::int16_t>(map.size());
    reinterpret_cast<NaviStringRecord*>(buffer.data() + offset)->length = length;
    offset += 2;
    std::memcpy(buffer.data() + offset, map.c_str(), length);
    offset += length;
    std::memcpy(&reinterpret_cast<NaviLinkedMapRecord*>(buffer.data() + offset)->cellX, &linkedCell, sizeof(linkedCell));
    length = static_cast<std::int16_t>(linkedMap.size());
    offset += 8;
    reinterpret_cast<NaviStringRecord*>(buffer.data() + offset)->length = length;
    offset += 2;
    std::memcpy(buffer.data() + offset, linkedMap.c_str(), length);
  }
  return buffer;
}

// OFFSET: 0x00B94890
// FUNCTION: fn_19568
std::vector<char> CNavigationManager::WriteTarget(NavigationTarget target) {
  std::vector<char> buffer;
  if (target.object == nullptr) {
    return buffer;
  }

  buffer.resize(sizeof(int), '\0');
  reinterpret_cast<NaviTargetRecord*>(buffer.data())->type = target.type;

  if (target.type == NAVIGATION_TARGET_MAP || target.type == NAVIGATION_TARGET_CELL) {
    std::string name = static_cast<CNaviInfo*>(target.object)->GetName();
    buffer.insert(buffer.end(), name.begin(), name.end());
  } else if (target.type == NAVIGATION_TARGET_MOB) {
    std::vector<char> object = this->WriteObject(static_cast<CNavi_Object*>(target.object));
    buffer.insert(buffer.end(), object.begin(), object.end());
  } else if (target.type == NAVIGATION_TARGET_NPC) {
    std::vector<char> object = this->WriteObject(static_cast<CNavi_Object*>(target.object));
    buffer.insert(buffer.end(), object.begin(), object.end());
  }

  return buffer;
}

// OFFSET: 0x00B94B50
// FUNCTION: fn_19569
__declspec(noinline) std::vector<char> CNavigationManager::WriteObject(CNavi_Object* object) {
  std::vector<char> buffer;
  if (object != nullptr) {
    const int type = object->GetType();
    const int index = object->GetIndex();
    const std::pair<int, int> cell = object->GetCell();
    std::string name = object->GetName();
    std::string title = object->GetTitle();
    std::string map = object->GetInfo()->GetName();

    buffer.resize(map.size() + 22 + title.size() + name.size(), '\0');

    reinterpret_cast<NaviObjectRecord*>(buffer.data())->type = type;
    reinterpret_cast<NaviObjectRecord*>(buffer.data())->index = index;
    std::memcpy(&reinterpret_cast<NaviObjectRecord*>(buffer.data())->cellX, &cell, sizeof(cell));

    std::int16_t length = static_cast<std::int16_t>(name.size());
    reinterpret_cast<NaviObjectRecord*>(buffer.data())->nameLength = length;
    std::memcpy(reinterpret_cast<NaviObjectRecord*>(buffer.data())->name, name.c_str(), length);
    std::size_t offset = length + offsetof(NaviObjectRecord, name);
    length = static_cast<std::int16_t>(title.size());
    reinterpret_cast<NaviStringRecord*>(buffer.data() + offset)->length = length;
    offset += 2;
    std::memcpy(buffer.data() + offset, title.c_str(), length);
    offset += length;
    length = static_cast<std::int16_t>(map.size());
    reinterpret_cast<NaviStringRecord*>(buffer.data() + offset)->length = length;
    std::memcpy(buffer.data() + offset + 2, map.c_str(), length);
  }

  return buffer;
}

// OFFSET: 0x00B8EC70
// FUNCTION: fn_19501
void CNaviInfo::CollectMobsInRange(int minimum, int maximum, std::vector<NavigationTarget>& out) {
  NavigationTarget target(NAVIGATION_TARGET_MOB, nullptr);
  const std::vector<CNavi_Object*>::iterator end = this->mobs.end();
  for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != end; ++it) {
    if (minimum <= (*it)->GetCell().first && maximum >= (*it)->GetCell().first) {
      target.cell = (*it)->GetCell();
      target.name = (*it)->GetName();
      target.object = *it;
      out.push_back(target);
    }
  }
}

// OFFSET: 0x00B8F560
// FUNCTION: fn_19504
void CNaviInfo::SearchMobs(const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out) {
  NavigationTarget target(NAVIGATION_TARGET_MOB, nullptr);
  wchar_t buffer[100];
  std::memset(buffer, 0, sizeof(buffer));

  std::vector<std::wstring> wideKeywords;
  for (auto keywordIt = keywords.begin(); keywordIt != keywords.end(); ++keywordIt) {
    const std::string& keyword = *keywordIt;
    MultiByteToWideChar(CP_ACP, 0, keyword.c_str(), -1, buffer, 100);
    wideKeywords.push_back(std::wstring(buffer));
  }

  std::wstring entryText;
  std::string text = this->name;
  text.push_back(' ');
  text += this->title;
  text.push_back(' ');
  MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, buffer, 100);
  const std::wstring wideText(buffer);

  for (auto mobIt = this->mobs.begin(); mobIt != this->mobs.end(); ++mobIt) {
    MultiByteToWideChar(CP_ACP, 0, (*mobIt)->GetName(), -1, buffer, 100);
    entryText = buffer;

    bool matched = true;
    for (auto keywordIt = wideKeywords.begin(); keywordIt != wideKeywords.end(); ++keywordIt) {
      matched &= StrStrIW(entryText.c_str(), keywordIt->c_str()) != nullptr;
    }
    if (!matched) {
      continue;
    }

    target.cell = (*mobIt)->GetCell();
    target.name = (*mobIt)->GetName();
    target.object = *mobIt;
    out.push_back(target);
  }
}

// OFFSET: 0x00B8FC40
// FUNCTION: fn_19505
void CNaviInfo::CollectMobsByTitle(std::string title, std::vector<NavigationTarget>& out) {
  NavigationTarget target(NAVIGATION_TARGET_MOB, nullptr);
  for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != this->mobs.end(); ++it) {
    if (std::strcmp((*it)->GetTitle(), title.c_str()) == 0) {
      target.cell = (*it)->GetCell();
      target.name = (*it)->GetName();
      target.object = *it;
      out.push_back(target);
    }
  }
}

// OFFSET: 0x00B8FE40
// FUNCTION: fn_19506
void CNaviInfo::SearchNpcs(const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out) {
  NavigationTarget target(NAVIGATION_TARGET_NPC, nullptr);
  wchar_t buffer[100];
  std::memset(buffer, 0, sizeof(buffer));

  std::vector<std::wstring> wideKeywords;
  for (auto keywordIt = keywords.begin(); keywordIt != keywords.end(); ++keywordIt) {
    const std::string& keyword = *keywordIt;
    MultiByteToWideChar(CP_ACP, 0, keyword.c_str(), -1, buffer, 100);
    wideKeywords.push_back(std::wstring(buffer));
  }

  std::wstring entryText;
  for (auto npcIt = this->npcs.begin(); npcIt != this->npcs.end(); ++npcIt) {
    MultiByteToWideChar(CP_ACP, 0, (*npcIt)->GetName(), -1, buffer, 100);
    entryText = buffer;

    bool matched = true;
    for (auto keywordIt = wideKeywords.begin(); keywordIt != wideKeywords.end(); ++keywordIt) {
      matched &= StrStrIW(entryText.c_str(), keywordIt->c_str()) != nullptr;
    }
    if (!matched) {
      continue;
    }

    target.cell = (*npcIt)->GetCell();
    target.name = (*npcIt)->GetName();
    target.object = *npcIt;
    out.push_back(target);
  }
}

// OFFSET: 0x00B8E970
// FUNCTION: fn_19500
void CNaviInfo::CollectTargets(int type, std::vector<NavigationTarget>& out) {
  NavigationTarget target(type, nullptr);

  if (std::strstr(this->name.c_str(), "_in") == nullptr && (type == NAVIGATION_SEARCH_MAP || type == NAVIGATION_SEARCH_ALL)) {
    target.name = this->name.c_str();
    target.object = this;
    target.type = NAVIGATION_TARGET_MAP;
    out.push_back(target);
  }

  if (type == NAVIGATION_SEARCH_NPC || type == NAVIGATION_SEARCH_ALL) {
    target.type = NAVIGATION_TARGET_NPC;
    const std::vector<CNavi_Object*>::iterator end = this->npcs.end();
    for (std::vector<CNavi_Object*>::iterator it = this->npcs.begin(); it != end; ++it) {
      target.cell = (*it)->GetCell();
      target.name = (*it)->GetName();
      target.object = *it;
      out.push_back(target);
    }
  }

  if (type == NAVIGATION_SEARCH_MOB || type == NAVIGATION_SEARCH_ALL) {
    target.type = NAVIGATION_TARGET_MOB;
    const std::vector<CNavi_Object*>::iterator end = this->mobs.end();
    for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != end; ++it) {
      target.cell = (*it)->GetCell();
      target.name = (*it)->GetName();
      target.object = *it;
      out.push_back(target);
    }
  }
}

// OFFSET: 0x00B8EE50
// FUNCTION: fn_19502
void CNaviInfo::SearchMap(const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out) {
  NavigationTarget target(NAVIGATION_TARGET_MAP, nullptr);
  wchar_t buffer[100];
  std::memset(buffer, 0, sizeof(buffer));

  std::vector<std::wstring> wideKeywords;
  for (auto it = keywords.begin(); it != keywords.end(); ++it) {
    MultiByteToWideChar(CP_ACP, 0, it->c_str(), -1, buffer, 100);
    wideKeywords.push_back(std::wstring(buffer));
  }

  std::string text = this->name;
  text.push_back(' ');
  text += this->title;
  text.push_back(' ');
  MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, buffer, 100);
  const std::wstring wideText(buffer);

  const char* mapName = this->name.c_str();
  if (std::strcmp(mapName, "gl_in01") == 0 || std::strstr(mapName, "_in") == nullptr) {
    bool matched = true;
    for (std::vector<std::wstring>::iterator it = wideKeywords.begin(); it != wideKeywords.end(); ++it) {
      matched &= StrStrIW(wideText.c_str(), it->c_str()) != nullptr;
    }
    if (matched) {
      target.name = this->name;
      target.object = this;
      out.push_back(target);

      target.type = NAVIGATION_TARGET_MOB;
      for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != this->mobs.end(); ++it) {
        CNavi_Object* mob = *it;
        target.cell.first = -1000;
        target.cell.second = -1000;
        target.name = mob->GetName();
        target.object = *it;
        out.push_back(target);
      }
    }
  }
}

// OFFSET: 0x00B93DE0
// FUNCTION: fn_19566
CNavi_Link* CNavigationManager::ReadObject(const char* record) {
  const NaviObjectRecord* header = reinterpret_cast<const NaviObjectRecord*>(record);

  struct Head {
    int type;
    int index;
    int cellX;
    int cellY;
  };
  Head head;
  head.type = header->type;
  if (head.type < NAVIGATION_OBJECT_LINK_RECORD_MIN || head.type > NAVIGATION_OBJECT_LINK_RECORD_MIN + 100) {
    return nullptr;
  }
  head.index = header->index;
  head.cellX = header->cellX;
  head.cellY = header->cellY;

  std::size_t offset = 18;
  std::int16_t length = header->nameLength;
  std::string name(record + offset, record + offset + length);
  offset += length;

  length = reinterpret_cast<const NaviStringRecord*>(record + offset)->length;
  offset += 2;
  std::string title(record + offset, record + offset + length);
  offset += length;

  length = reinterpret_cast<const NaviStringRecord*>(record + offset)->length;
  offset += 2;
  std::string map(record + offset, record + offset + length);
  offset += length;

  const int linkedCellX = reinterpret_cast<const NaviLinkedMapRecord*>(record + offset)->cellX;
  const int linkedCellY = reinterpret_cast<const NaviLinkedMapRecord*>(record + offset)->cellY;
  length = reinterpret_cast<const NaviLinkedMapRecord*>(record + offset)->nameLength;
  offset += 10;
  std::string linkedMap(record + offset, record + offset + length);

  CNaviInfo* info = this->FindObject(map.c_str());
  if (info != nullptr) {
    CNaviInfo* linkedInfo = this->FindObject(linkedMap.c_str());
    if (linkedInfo != nullptr) {
      CNavi_Link* link = info->FindMatchingLink(
        CNavi_Link(head.type, head.index, name.c_str(), title.c_str(), POINT{head.cellX, head.cellY}, info, linkedInfo, POINT{linkedCellX, linkedCellY})
      );
      if (link != nullptr) {
        return link;
      }
    }
  }
  return nullptr;
}

// OFFSET: 0x00B950B0
// FUNCTION: fn_19571
void CNavigationManager::ClearSavedTarget() {
  this->savedTarget = NavigationTarget();
  this->routeFlag = false;
  this->routeResult = 0;
  this->nodes.clear();
  this->selectedNode = -1;
  this->movementRoute.ResetSegment();
  this->drawRoute = false;
  this->ground = nullptr;
  this->cells.clear();
  this->viewMode = NAVIGATION_VIEW_SEARCH;
}

// OFFSET: 0x00B95260
// FUNCTION: fn_19572
void CNavigationManager::ClearCurrentObject() {
  this->currentTarget.type = NAVIGATION_TARGET_CELL;
  this->currentTarget.object = nullptr;
}

// OFFSET: 0x00B9BBE0
// FUNCTION: fn_48763
__forceinline bool CNavigationManager::SelectRouteFrom(CNaviInfo* info, std::pair<int, int> cell) {
  if (this->nodes.empty() || info == nullptr) {
    return false;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode && mode->scene) {
    C3dAttr* terrain = mode->scene->terrain;
    if (terrain) {
      this->ground = mode->scene->ground;
      this->pathFinder.SetAttr(terrain);
    }
  }

  std::vector<int> candidates;
  for (int index = static_cast<int>(this->nodes.size()) - 1; index > 0; --index) {
    const int nodeIndex = index;
    if (this->nodes[index]->GetInfo() == info) {
      if (this->nodes[index - 1]->GetLinkedCell() == cell) {
        if (this->BuildRoute(cell.first, cell.second, this->nodes[index]->GetCell().first, this->nodes[index]->GetCell().second, true)) {
          this->selectedNode = nodeIndex;
          this->SelectTarget(nodeIndex);
          this->drawRoute = true;
          return true;
        }
      } else {
        candidates.push_back(index);
      }
    }
  }

  if (this->nodes[0]->GetInfo() == info) {
    this->movementRoute.points.clear();
    bool found = true;
    if (cell.first == this->nodes[0]->GetCell().first && cell.second == this->nodes[0]->GetCell().second) {
      PathCell point{};
      point.x = cell.first;
      point.y = cell.second;
      this->movementRoute.points.emplace_back(point);
    } else {
      found = this->BuildRoute(cell.first, cell.second, this->nodes[0]->GetCell().first, this->nodes[0]->GetCell().second, true);
    }
    if (found) {
      this->selectedNode = 0;
      this->SelectTarget(0);
      this->drawRoute = true;
      return true;
    }
  }

  const int count = static_cast<int>(candidates.size());
  if (count > 0) {
    for (int index = 0; index < count; ++index) {
      if (this->BuildRoute(cell.first, cell.second, this->nodes[candidates[index]]->GetCell().first, this->nodes[candidates[index]]->GetCell().second, true)) {
        this->selectedNode = candidates[index];
        this->SelectTarget(this->selectedNode);
        this->drawRoute = true;
        return true;
      }
    }
  }

  this->drawRoute = false;
  if (this->nodes[0]->GetType() == NAVIGATION_OBJECT_SCROLL) {
    this->selectedNode = 0;
    this->SelectTarget(0);
    return true;
  }
  return false;
}

// OFFSET: 0x00B9BFC0
// FUNCTION: fn_19617
void CNavigationManager::ResumeRoute() {
  if (this->viewMode == NAVIGATION_VIEW_SEARCH) {
    this->LoadTargetPreview();
    g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
  } else if (this->viewMode == NAVIGATION_VIEW_ROUTE) {
    this->ShowRouteResult(this->RouteFromPlayer(), NAVIGATION_RESULT_DISPLAY_CHAT);
    if (!this->hideWindow) {
      g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
    }
  }
}

// OFFSET: 0x00B9C020
// FUNCTION: fn_19618
float CNavigationManager::FitToSquare(int* offsetX, int* offsetY, int width, int height, float size) const {
  float scale;
  if (width > height) {
    scale = size / width;
    *offsetY = static_cast<int>((width - height) * 0.5f * scale);
    *offsetX = 0;
  } else if (width < height) {
    scale = size / height;
    *offsetX = static_cast<int>((height - width) * 0.5f * scale);
    *offsetY = 0;
  } else {
    scale = size / width;
    *offsetY = 0;
    *offsetX = 0;
  }
  return scale;
}

// OFFSET: 0x00B9C0D0
// FUNCTION: fn_19619
std::vector<char> CNavigationManager::WriteStates() {
  std::vector<char> buffer;
  if (this->states.empty()) {
    return buffer;
  }

  buffer.resize(4, 0);
  std::size_t offset = 4;
  reinterpret_cast<NaviStateListRecord*>(buffer.data())->count = static_cast<int>(this->states.size());
  for (auto it = this->states.begin(); it != this->states.end(); ++it) {
    CNaviInfo* info = static_cast<CNaviInfo*>(it->object);
    if (info == nullptr) {
      continue;
    }
    const int size = it->name.size() + 36 + offset;
    buffer.resize(size, 0);
    reinterpret_cast<NaviTargetRecord*>(buffer.data() + offset)->type = it->type;
    offset += 4;
    char* mapName = reinterpret_cast<NaviStateDataRecord*>(buffer.data() + offset)->mapName;
    std::memcpy(mapName, info->GetName(), info->GetNameLength());
    reinterpret_cast<NaviStateDataRecord*>(buffer.data() + offset)->x = it->cell.first;
    reinterpret_cast<NaviStateDataRecord*>(buffer.data() + offset)->y = it->cell.second;
    const int length = static_cast<int>(it->name.size());
    reinterpret_cast<NaviStateDataRecord*>(buffer.data() + offset)->nameLength = length;
    offset += 0x20;
    if (length > 0) {
      std::memcpy(buffer.data() + offset, it->name.c_str(), length);
      offset += length;
    }
  }
  return buffer;
}

// OFFSET: 0x00B9C2F0
// FUNCTION: fn_51518
int CNavigationManager::RecordRoute(std::string name, int type, unsigned char mode, bool flag, int x, int y, int id) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return 0;
  }

  {
    char packet[400] = {};
    NavigationRouteRecord record = {};
    record.header = ReplayUiRecordHeader(REPLAY_UI_START_NAVIGATION);
    record.length = sizeof(record);
    std::memcpy(record.mapName, name.c_str(), name.size());
    record.type = type;
    record.mode = mode;
    record.flag = flag;
    record.x = x;
    record.y = y;
    record.id = id;
    std::memcpy(packet, &record, sizeof(record));

    Replay::Instance().Record(static_cast<std::uint16_t>(record.length), packet, REPLAY_PACKET_TIME_ZERO, 0);
    return sizeof(record);
  }
}

// OFFSET: 0x00B9C480
// FUNCTION: fn_49509
int CNavigationManager::RecordDestination(std::string name, int x, int y) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return 0;
  }

  {
    char packet[100] = {};
    NavigationDestinationRecord record = {};
    record.header = ReplayUiRecordHeader(REPLAY_UI_NAVIGATION_DESTINATION);
    record.length = sizeof(record);
    std::memcpy(record.mapName, name.c_str(), name.size());
    record.x = x;
    record.y = y;
    std::memcpy(packet, &record, sizeof(record));

    Replay::Instance().Record(static_cast<std::uint16_t>(record.length), packet, REPLAY_PACKET_TIME_ZERO, 0);
    return sizeof(record);
  }
}

// OFFSET: 0x00B9C5C0
// FUNCTION: fn_19620
bool CNavigationManager::UpdateSearchResults() {
  this->displayMode = NAVIGATION_DISPLAY_SEARCH;
  if (!this->data.Search(this->searchText, NAVIGATION_SEARCH_ALL, this->states)) {
    return false;
  }

  std::sort(this->states.begin(), this->states.end(), std::greater<>{});
  this->BuildNodePaths();
  this->SelectNodePath(this->searchText);
  return true;
}

// OFFSET: 0x00B9C6B0
// FUNCTION: fn_19621
void CNavigationManager::RefreshSearch() {
  if (this->data.Search(this->searchText, this->searchType, this->states) && g_windowMgr.navigationWnd) {
    g_windowMgr.navigationWnd->FillRouteGroups();
  }
}

// OFFSET: 0x00B9C730
// FUNCTION: fn_19622
void CNavigationManager::SetViewIcon(int icon) {
  this->viewIcon = icon;
}

// OFFSET: 0x00B9C740
// FUNCTION: fn_19623
int CNavigationManager::AddWrappedRouteLines(int kind, std::pair<int, int> position, const char* text) {
  std::string bracketed = "[";
  bracketed += text;

  wchar_t wide[100];
  std::memset(wide, 0, sizeof(wide));
  MultiByteToWideChar(CP_ACP, 0, bracketed.c_str(), -1, wide, static_cast<int>(bracketed.size()));
  const int length = static_cast<int>(wcsnlen(wide, 100));
  char line[40] = {};
  std::pair<int, int> linePosition = position;
  const int count = length / 12;

  for (int index = 0; index <= count; ++index) {
    const int limit = 11 * (index + 1);
    const int end = length <= limit ? length : limit;
    std::wstring part(wide + 11 * index, wide + end);
    WideCharToMultiByte(CP_ACP, 0, part.c_str(), -1, line, 40, nullptr, nullptr);
    linePosition.second = position.second + 14 * index;
    NaviRouteLine routeLine(kind, linePosition, line, 0xDCDCDC, 0xCB6B54);
    this->routeLines.push_back(routeLine);
  }

  this->routeLines[this->routeLines.size() - 1].text += "]";
  return count + 1;
}

// OFFSET: 0x00B9CC50
// FUNCTION: fn_50041
bool CNavigationManager::BuildRouteLinesFor(NavigationTarget target, int x, int y, int size) {
  this->ClearRouteNodes();
  if (!target.object) {
    return false;
  }

  std::string label;
  char text[50];
  std::memset(text, 0, sizeof(text));
  if (target.type == NAVIGATION_TARGET_MAP) {
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + 3), static_cast<CNaviInfo*>(target.object)->GetTitle());
  } else if (target.type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* npc = static_cast<CNavi_Object*>(target.object);
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + 1, y + 3), npc->GetName());
    std::sprintf(text, "( %d %d )", npc->GetCell().first, npc->GetCell().second);
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + size - 58, y + size - 73), text, 0xDCDCDC, 0xCB6B54));
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + 3), npc->GetInfo()->GetTitle());
  } else if (target.type == NAVIGATION_TARGET_MOB) {
    CNavi_Object* mob = static_cast<CNavi_Object*>(target.object);
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + 1, y + 3), mob->GetName());
    if (mob->GetType() == NAVIGATION_OBJECT_BOSS_MOB) {
      std::sprintf(text, LookupMessage(MSI_NAVIGATION_LEVEL_D_BOSS), mob->GetCell().first);
    } else {
      std::sprintf(text, LookupMessage(MSI_NAVIGATION_LEVEL_D_NORMAL), mob->GetCell().first);
    }
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + 1, y + size - 15), text, 0xDCDCDC, 0xCB6B54));
    const int attributes = mob->GetCell().second;
    const unsigned int property = static_cast<unsigned char>(attributes >> 16);
    const unsigned int propertyLevel = property / 20;
    const unsigned int element = property % 10;
    const int race = attributes & 0xFF;

    int message;
    if (element == ELE_WATER) {
      message = MSI_NAVIGATION_PROPERTY1;
    } else if (element == ELE_EARTH) {
      message = MSI_NAVIGATION_PROPERTY2;
    } else if (element == ELE_FIRE) {
      message = MSI_NAVIGATION_PROPERTY3;
    } else if (element == ELE_WIND) {
      message = MSI_NAVIGATION_PROPERTY4;
    } else if (element == ELE_POISON) {
      message = MSI_NAVIGATION_PROPERTY5;
    } else if (element == ELE_HOLY) {
      message = MSI_NAVIGATION_PROPERTY6;
    } else if (element == ELE_DARK) {
      message = MSI_NAVIGATION_PROPERTY7;
    } else if (element == ELE_GHOST) {
      message = MSI_NAVIGATION_PROPERTY8;
    } else {
      message = element == ELE_UNDEAD ? MSI_NAVIGATION_PROPERTY9 : MSI_NAVIGATION_PROPERTY0;
    }
    const char* propertyText = LookupMessage(message);
    std::sprintf(text, propertyText, propertyLevel);
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + size - 44, y + 18), text, 0xDCDCDC, 0xCB6B54));

    if (race == RC_UNDEAD) {
      message = MSI_NAVIGATION_RACE1;
    } else if (race == RC_BRUTE) {
      message = MSI_NAVIGATION_RACE2;
    } else if (race == RC_PLANT) {
      message = MSI_NAVIGATION_RACE3;
    } else if (race == RC_INSECT) {
      message = MSI_NAVIGATION_RACE4;
    } else if (race == RC_FISH) {
      message = MSI_NAVIGATION_RACE5;
    } else if (race == RC_DEMON) {
      message = MSI_NAVIGATION_RACE6;
    } else if (race == RC_DEMIHUMAN) {
      message = MSI_NAVIGATION_RACE7;
    } else if (race == RC_ANGEL) {
      message = MSI_NAVIGATION_RACE8;
    } else {
      message = race == RC_DRAGON ? MSI_NAVIGATION_RACE9 : MSI_NAVIGATION_RACE0;
    }
    std::sprintf(text, LookupMessage(message));
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + size - 37, y + 34), text, 0xDCDCDC, 0xCB6B54));

    const int scale = (attributes >> 8) & 0xFF;
    if (scale == 1) {
      message = MSI_NAVIGATION_SCALE1;
    } else {
      message = scale == 2 ? MSI_NAVIGATION_SCALE2 : MSI_NAVIGATION_SCALE0;
    }
    std::sprintf(text, LookupMessage(message));
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + size - 25, y + 50), text, 0xDCDCDC, 0xCB6B54));

    const int count = mob->GetFlag();
    if (count > 0) {
      std::string quantity(LookupMessage(MSI_NAVIGATION_NUM5));
      if (count > 99) {
        quantity = LookupMessage(MSI_NAVIGATION_NUM1);
      } else if (count > 49 && count < 100) {
        quantity = LookupMessage(MSI_NAVIGATION_NUM2);
      } else if (count > 19 && count < 50) {
        quantity = LookupMessage(MSI_NAVIGATION_NUM3);
      } else if (count > 4 && count < 20) {
        quantity = LookupMessage(MSI_NAVIGATION_NUM4);
      }
      std::sprintf(text, LookupMessage(MSI_NAVIGATION_NUM), quantity.c_str());
      this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(x + 1, y + size - 30), text, 0xDCDCDC, 0xCB6B54));
    }
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + 3), mob->GetInfo()->GetTitle());
  } else if (target.type == NAVIGATION_TARGET_ROUTE_NODE) {
    CNavi_Link* link = static_cast<CNavi_Link*>(target.object);
    if (link->GetType() == NAVIGATION_OBJECT_SCROLL) {
      std::sprintf(text, LookupMessage(MSI_NAVIGATION_MOVECLICK), link->GetLinkedInfo()->GetTitle());
      this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + 3), text, 0xDCDCDC, 0xCB6B54));
      this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 15), link->GetLinkedInfo()->GetTitle(), 0xDCDCDC, 0xCB6B54));
      this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 45), LookupMessage(MSI_NAVIGATION_NPCMOVE), 0xDCDCDC, 0xCB6B54));
      this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 30), LookupMessage(MSI_NAVIGATION_NPCCLICK), 0xDCDCDC, 0xCB6B54));
    } else {
      this->AddWrappedRouteLines(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + 3), link->GetInfo()->GetTitle());
      std::sprintf(text, "%s (%d %d)", link->GetInfo()->GetName(), link->GetCell().first, link->GetCell().second);
      this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 15), text, 0xDCDCDC, 0xCB6B54));
      const int type = link->GetType();
      if (type == NAVIGATION_OBJECT_NPC_WARP) {
        this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 45), LookupMessage(MSI_NAVIGATION_NPCMOVE), 0xDCDCDC, 0xCB6B54));
        this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 30), LookupMessage(MSI_NAVIGATION_NPCCLICK), 0xDCDCDC, 0xCB6B54));
      } else if (type == NAVIGATION_OBJECT_UNKNOWN_202 || type == NAVIGATION_OBJECT_UNKNOWN_203 || type == NAVIGATION_OBJECT_SERVICE_WARP) {
        this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 45), LookupMessage(MSI_NAVIGATION_NPCMOVE), 0xDCDCDC, 0xCB6B54));
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_S_MOVE), link->GetLinkedInfo()->GetName());
        this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 30), text, 0xDCDCDC, 0xCB6B54));
      } else if (type == NAVIGATION_OBJECT_AIRSHIP) {
        this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 45), LookupMessage(MSI_NAVIGATION_PLANEMOVE), 0xDCDCDC, 0xCB6B54));
        std::sprintf(text, LookupMessage(MSI_NAVIGATION_S_MOVE), link->GetLinkedInfo()->GetTitle());
        this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 30), text, 0xDCDCDC, 0xCB6B54));
      } else {
        this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 45), LookupMessage(MSI_NAVIGATION_WARPUSE), 0xDCDCDC, 0xCB6B54));
      }
    }
  } else if (target.type == NAVIGATION_TARGET_CELL) {
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + 3), static_cast<CNaviInfo*>(target.object)->GetTitle());
    std::pair<int, int> cell = target.cell;
    if (cell.first < 0) {
      cell = this->data.GetCell();
    }
    std::sprintf(text, LookupMessage(MSI_NAVIGATION_TARGETPOINT_D_D), cell.first, cell.second);
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(x + 1, y + size - 15), text, 0xDCDCDC, 0xCB6B54));
  }
  return true;
}

// OFFSET: 0x00B9D860
// FUNCTION: fn_50043
bool CNavigationManager::CollectReachableLinks(std::string mapName, int x, int y, std::vector<NaviLink>& links) {
  bool found = false;
  if (!this->data.DestinationCount() || mapName.empty()) {
    return false;
  }
  CNaviInfo* info = this->FindObject(mapName.c_str());
  if (!info) {
    return false;
  }
  C3dAttr terrain;
  MovementRouteInterpolation route;
  std::string filename(mapName);
  filename += ".gat";
  if (!terrain.Load(filename.c_str()) || !terrain.Walkable(x, y)) {
    return false;
  }
  this->pathFinder.SetAttr(&terrain);
  links.clear();
  for (auto it = info->LinksBegin(); it != info->LinksEnd(); ++it) {
    if (this->pathFinder.FindPath(1, x, y, 8, 8, (*it)->GetCell().first, (*it)->GetCell().second, 10, route, 15)) {
      NaviLink entry{*it, static_cast<int>(route.points.size())};
      links.push_back(entry);
      for (auto next = (*it)->LinksBegin(); next != (*it)->LinksEnd(); ++next) {
        entry.link = next->link;
        entry.cost = static_cast<int>(route.points.size());
        links.push_back(entry);
      }
      found = true;
      break;
    }
    this->pathFinder.Reset();
  }
  this->pathFinder.Reset();
  return found;
}

// OFFSET: 0x00B9DB50
// FUNCTION: fn_19624
bool CNavigationManager::SelectState(int index) {
  if (this->states.empty() || this->states[index].object == nullptr) {
    return false;
  }

  this->currentTarget = this->states[index];
  return this->LoadTargetPreview();
}

// OFFSET: 0x00B9DBD0
// FUNCTION: fn_19625
bool CNavigationManager::SelectNodeState() {
  const int state = this->GetSelectedPathState(this->selectedPathNode);
  if (state != -1) {
    return this->SelectState(state);
  }

  this->currentTarget = NavigationTarget();
  this->LoadTargetPreview();
  this->ClearRouteNodes();
  this->ShowSearchNotice();
  return false;
}

// OFFSET: 0x00B95280
// FUNCTION: fn_19573
int CNavigationManager::RouteFromPlayer() {
  CNaviInfo* info = this->FindObject(g_session.m_navigationPlayerMap);
  if (info == nullptr) {
    const std::string resolved = ResourceMgr::Instance().ResolveMapName(g_session.m_navigationPlayerMap);
    info = this->FindObject(resolved.c_str());
    if (info == nullptr) {
      this->drawRoute = false;
      this->routeFlag = false;
      this->drawDestination = false;
      return NAVIGATION_RESULT_MAP_NOT_NAVIGATION;
    }
  }

  int result = NAVIGATION_RESULT_FAIL_ROUTE;
  this->drawRoute = false;
  this->routeFlag = false;
  this->drawDestination = false;
  std::pair<int, int> player;
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->PlayerCell(&player.first, &player.second);
  }

  bool routed = false;
  if (this->data.GetInfo() == info) {
    if (this->savedTarget.type != NAVIGATION_TARGET_NPC && this->savedTarget.type != NAVIGATION_TARGET_CELL) {
      if (this->savedTarget.type == NAVIGATION_TARGET_MAP) {
        result = NAVIGATION_RESULT_MAP_TO_MAP_SUCCESS;
      }
      if (this->savedTarget.type == NAVIGATION_TARGET_MOB) {
        result = NAVIGATION_RESULT_MOB_TO_MAP_SUCCESS;
      }
      this->CancelRoute();
      return result;
    }

    if (player.first == this->data.GetCell().first && player.second == this->data.GetCell().second) {
      this->movementRoute.points.clear();
      PathCell point{};
      point.x = player.first;
      point.y = player.second;
      this->movementRoute.points.emplace_back(std::as_const(point));
      this->CancelRoute();
      return NAVIGATION_RESULT_HERE;
    }

    if (this->BuildRoute(player.first, player.second, this->data.GetCell().first, this->data.GetCell().second, true)) {
      this->nodes.clear();
      this->routeResult = std::abs(player.first - this->data.GetCell().first) + std::abs(player.second - this->data.GetCell().second);
      this->selectedNode = -1;
      this->currentTarget = this->savedTarget;
      this->LoadTargetPreview();
      if (this->savedTarget.type == NAVIGATION_TARGET_NPC) {
        result = NAVIGATION_RESULT_NPC_TO_MAP_SUCCESS;
      }
      this->drawRoute = true;
      this->routeFlag = true;
      this->drawDestination = true;
      if (this->savedTarget.type == NAVIGATION_TARGET_NPC) {
        routed = true;
      }
      if (this->savedTarget.type == NAVIGATION_TARGET_CELL) {
        result = NAVIGATION_RESULT_SAME_TARGET;
        routed = true;
      }
    }
  }

  if (routed) {
    this->viewMode = NAVIGATION_VIEW_ROUTE;
  } else if (this->SelectRouteFrom(info, player)) {
    if (this->selectedNode == 0 && this->nodes[0]->GetType() == NAVIGATION_OBJECT_SCROLL) {
      result = NAVIGATION_RESULT_SCROLL;
    } else {
      result = NAVIGATION_RESULT_ROUTE_SUCCESS;
    }
    this->viewMode = NAVIGATION_VIEW_ROUTE;
  }
  return result;
}

// OFFSET: 0x00B95AD0
// FUNCTION: fn_19576
void CNavigationManager::ClearStates() {
  this->states.clear();
}

// OFFSET: 0x00B95AF0
// FUNCTION: fn_19577
void CNavigationManager::ClearNodes() {
  this->nodes.clear();
}

// OFFSET: 0x00B95B00
// FUNCTION: fn_19578
bool CNavigationManager::GetMobInfo(
  std::string title, std::string* name, std::string* sprite, int* cellX, int* cellYByte1, int* element, int* elementLevel, int* cellYByte0, int* type
) {
  if (title.empty()) {
    return false;
  }

  CNavi_Object* mob = this->data.FindMobByTitle(title);
  if (mob == nullptr) {
    return false;
  }

  name->assign(mob->GetName());

  std::string path = FormatOwnedString("몬스터\\%s", g_session.GetJobName(mob->GetIndex(), -1));
  const bool exists = ResourceMgr::Instance().Exists((path + ".spr").c_str()) && ResourceMgr::Instance().Exists((path + ".act").c_str());
  if (exists) {
    *sprite = path;
  } else {
    *sprite = static_cast<const std::string&>(FormatOwnedString("npc\\%s", g_session.GetJobName(mob->GetIndex(), -1)));
  }

  *cellX = mob->GetCell().first;
  const int packed = mob->GetCell().second;
  const unsigned int elementValue = static_cast<unsigned char>(packed >> 16);
  *elementLevel = elementValue / 20;
  *element = elementValue % 10;
  *cellYByte1 = static_cast<unsigned char>(packed >> 8);
  *cellYByte0 = static_cast<unsigned char>(packed);
  *type = mob->GetType();
  return true;
}

// OFFSET: 0x00B95DC0
// FUNCTION: fn_19579
int CNavigationManager::FindNodePath(unsigned int index) {
  if (this->states[index].type == NAVIGATION_TARGET_MAP || this->states[index].type == NAVIGATION_TARGET_CELL) {
    return -1;
  }

  for (unsigned int i = 0; i < this->nodePaths.size(); ++i) {
    if (this->nodePaths[i].size() == 0) {
      return -1;
    }

    const unsigned int first = this->nodePaths[i][0];
    if (first >= this->states.size()) {
      return -1;
    }

    NavigationTarget& target = this->states[index];
    if (target.type == NAVIGATION_TARGET_MOB && target.cell.first == -1000 && target.cell.second == -1000) {
      if (this->states[first].type != NAVIGATION_TARGET_MAP) {
        continue;
      }

      CNaviInfo* info = static_cast<CNaviInfo*>(this->states[first].object);
      if (info == nullptr) {
        return -1;
      }

      CNavi_Object* object = static_cast<CNavi_Object*>(target.object);
      if (object == nullptr || object->GetInfo() == nullptr) {
        return -1;
      }

      if (std::strcmp(info->GetName(), object->GetInfo()->GetName()) == 0) {
        return i;
      }
    }

    NavigationTarget& other = this->states[first];
    if (other.type == this->states[index].type) {
      CNavi_Object* otherObject = static_cast<CNavi_Object*>(other.object);
      if (otherObject == nullptr) {
        return -1;
      }

      CNavi_Object* object = static_cast<CNavi_Object*>(this->states[index].object);
      if (object == nullptr) {
        return -1;
      }

      if (std::strcmp(otherObject->GetName(), object->GetName()) == 0) {
        return i;
      }
    }
  }

  return -1;
}

// OFFSET: 0x00B95FB0
// FUNCTION: fn_19580
void CNavigationManager::SelectNodePath(std::string name) {
  if (name.empty() || this->nodePaths.size() < 2) {
    return;
  }

  std::vector<int> first = this->nodePaths[0];
  for (unsigned int i = 0; i < this->nodePaths.size(); ++i) {
    if (this->states[this->nodePaths[i][0]].name == name) {
      this->nodePaths[0] = this->nodePaths[i];
      this->nodePaths[i] = first;
      break;
    }
  }
}

// OFFSET: 0x00B96210
// FUNCTION: fn_19582
int CNavigationManager::GetRouteResult() const {
  return this->routeResult;
}

// OFFSET: 0x00B96220
// FUNCTION: fn_19583
NavigationTarget CNavigationManager::GetState(int index) const {
  if (index < 0 || this->states.size() <= static_cast<unsigned int>(index)) {
    return NavigationTarget();
  }
  return this->states[index];
}

// OFFSET: 0x00B96340
// FUNCTION: fn_19584
std::string CNavigationManager::StateMapName(int index, int* distance) {
  std::string name;
  if (index < 0 || this->states.size() <= static_cast<unsigned int>(index)) {
    return name;
  }
  const NavigationTarget& state = this->states[index];
  if (state.object != nullptr) {
    CNaviInfo* info = nullptr;
    int type = state.type;
    if (type == NAVIGATION_TARGET_CELL || type == NAVIGATION_TARGET_MAP) {
      info = static_cast<CNaviInfo*>(state.object);
    } else if (type == NAVIGATION_TARGET_NPC || type == NAVIGATION_TARGET_MOB || type == NAVIGATION_TARGET_ROUTE_NODE) {
      info = static_cast<CNavi_Object*>(state.object)->GetInfo();
    }
    if (info != nullptr) {
      name.assign(info->GetName());
    }
  }
  const NavigationTarget& current = this->states[index];
  int stateType = current.type;
  *distance = stateType == NAVIGATION_TARGET_MOB ? static_cast<CNavi_Object*>(current.object)->GetFlag() : (stateType == NAVIGATION_TARGET_NPC ? 10000 : 0);
  return name;
}

// OFFSET: 0x00B96580
// FUNCTION: fn_51753
CNaviInfo* CNavigationManager::GetTargetMap(const NavigationTarget& target) const {
  if (target.object == nullptr) {
    return nullptr;
  }

  if (target.type == NAVIGATION_TARGET_CELL || target.type == NAVIGATION_TARGET_MAP) {
    return static_cast<CNaviInfo*>(target.object);
  }
  if (target.type == NAVIGATION_TARGET_NPC || target.type == NAVIGATION_TARGET_MOB || target.type == NAVIGATION_TARGET_ROUTE_NODE) {
    return static_cast<CNavi_Object*>(target.object)->GetInfo();
  }

  return nullptr;
}

// OFFSET: 0x00B965C0
// FUNCTION: fn_51754
int CNavigationManager::GetTargetFlag(const NavigationTarget& target) const {
  if (target.type == NAVIGATION_TARGET_MOB) {
    return static_cast<CNavi_Object*>(target.object)->GetFlag();
  }

  return target.type == NAVIGATION_TARGET_NPC ? 10000 : 0;
}

// OFFSET: 0x00B96520
// FUNCTION: fn_19585
bool CNavigationManager::GetRouteFlag() const {
  return this->routeFlag;
}

// OFFSET: 0x00B96530
// FUNCTION: fn_50887
std::pair<int, int> CNavigationManager::GetMapCell(const char* name) const {
  if (!name) {
    return std::pair<int, int>(-1, -1);
  }

  CNaviInfo* info = this->FindObject(name);
  return std::pair<int, int>(info->GetCellX(), info->GetCellY());
}

// OFFSET: 0x00B96910
// FUNCTION: fn_19586
int CNavigationManager::GetSelectedNode() const {
  return this->selectedNode;
}

// OFFSET: 0x00B96920
// FUNCTION: fn_19587
CNavi_Link* CNavigationManager::GetNode(int index) const {
  if (index >= 0 && this->nodes.size() > static_cast<unsigned int>(index)) {
    return this->nodes[index];
  }
  return nullptr;
}

// OFFSET: 0x00B96950
// FUNCTION: fn_51501
CNavi_Link* CNavigationManager::GetSelectedLink() const {
  return this->GetNode(this->selectedNode);
}

// OFFSET: 0x00B96F20
// FUNCTION: fn_19595
void CNavigationManager::ResetCurrentTarget() {
  this->currentTarget = NavigationTarget();
  this->LoadTargetPreview();
  this->ClearRouteNodes();
}

// OFFSET: 0x00B94E90
// FUNCTION: fn_19570
void CNavigationManager::CheckArrival(int cellX, int cellY) {
  if (this->viewMode == NAVIGATION_VIEW_ROUTE) {
    if (g_windowMgr.navigationWnd != nullptr) {
      g_windowMgr.navigationWnd->Invalidate();
    }
    if (this->routeFlag) {
      const std::pair<int, int> cell = this->data.GetCell();
      if (std::abs(cell.first - cellX) <= 5 && std::abs(cell.second - cellY) <= 5) {
        this->CancelRoute();
      }
    }
  }
}

// OFFSET: 0x00B94F00
// FUNCTION: fn_48764
bool CNavigationManager::IsPlayerAtTarget(std::pair<int, int> cell) {
  if (this->savedTarget.object == nullptr) {
    return false;
  }

  std::pair<int, int> target;
  CNaviInfo* info;
  const int type = this->savedTarget.type;
  if (type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* object = static_cast<CNavi_Object*>(this->savedTarget.object);
    info = object->GetInfo();
    target = object->GetCell();
  } else if (type == NAVIGATION_TARGET_MOB) {
    return false;
  } else if (type == NAVIGATION_TARGET_MAP) {
    return false;
  } else if (type == NAVIGATION_TARGET_CELL) {
    info = static_cast<CNaviInfo*>(this->savedTarget.object);
    target = cell;
  } else {
    return false;
  }

  bool sameMap = std::strcmp(info->GetName(), g_session.m_navigationPlayerMap) == 0;
  if (!sameMap) {
    const std::string resolved = ResourceMgr::Instance().ResolveMapName(g_session.m_navigationPlayerMap);
    sameMap = std::strcmp(info->GetName(), resolved.c_str()) == 0;
  }
  if (sameMap) {
    if (CGameMode* mode = g_modeMgr.GetGameMode()) {
      int playerX;
      int playerY;
      mode->PlayerCell(&playerX, &playerY);
      return target.first + 1 >= playerX && target.first - 1 <= playerX && target.second + 1 >= playerY && target.second - 1 <= playerY;
    }
  }
  return false;
}

// OFFSET: 0x00B9DE60
// FUNCTION: fn_19626
void CNavigationManager::BuildNodePaths() {
  this->ClearNodePaths();

  if (this->searchType == NAVIGATION_SEARCH_ALL || this->searchType == NAVIGATION_SEARCH_MAP) {
    for (int index = 0; index < this->states.size(); ++index) {
      if (this->states[index].type == NAVIGATION_TARGET_MAP) {
        std::vector<int> path;
        path.push_back(index);
        this->nodePaths.push_back(path);
      }
    }
  }

  for (int index = 0; index < this->states.size(); ++index) {
    if (this->searchType != NAVIGATION_SEARCH_ALL && this->states[index].type != this->searchType) {
      continue;
    }
    if (this->states[index].type == NAVIGATION_TARGET_MAP) {
      continue;
    }

    const int path = this->FindNodePath(index);
    if (path == -1) {
      std::vector<int> single;
      single.push_back(index);
      this->nodePaths.push_back(single);
    } else {
      this->nodePaths[path].push_back(index);
    }
  }
}

// OFFSET: 0x00B9E140
// FUNCTION: fn_19627
void CNavigationManager::BuildSingleNodePaths() {
  this->ClearNodePaths();

  for (int index = 0; index < this->states.size(); ++index) {
    std::vector<int> path;
    path.push_back(index);
    this->nodePaths.push_back(path);
  }
}

// OFFSET: 0x00B9E290
// FUNCTION: fn_19628
bool CNavigationManager::SetDestinationMap(std::string mapName, int x, int y) {
  CNaviInfo* info = this->FindObject(mapName.c_str());
  if (!info) {
    return false;
  }

  this->RecordDestination(mapName, x, y);

  char text[50];
  std::memset(text, 0, sizeof(text));
  this->currentTarget.object = info;
  if (x == 1000) {
    this->currentTarget.type = NAVIGATION_TARGET_MAP;
    this->currentTarget.cell.first = -1;
    this->currentTarget.cell.second = -1;
    std::sprintf(text, "%s", info->GetName());
  } else {
    this->currentTarget.cell.first = x;
    this->currentTarget.type = NAVIGATION_TARGET_CELL;
    this->currentTarget.cell.second = y;
    const char* name = info->GetName();
    std::sprintf(text, "%s %d,%d", name, x, y);
  }
  this->currentTarget.name = text;

  this->displayMode = NAVIGATION_DISPLAY_SEARCH;
  this->expandedMap = false;
  this->hideWindow = false;
  if (this->viewMode != NAVIGATION_VIEW_ROUTE) {
    this->viewMode = NAVIGATION_VIEW_SEARCH;
  }

  this->LoadTargetPreview();
  g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
  if (g_windowMgr.navigationWnd) {
    UIWindow* window = g_windowMgr.navigationWnd;
    window->geometry.targetAlpha = 255;
    window->geometry.alphaStart = timeGetTime();
    g_windowMgr.navigationWnd->RefreshLayout();
    g_windowMgr.navigationWnd->LayoutWithDetails();
    g_windowMgr.navigationWnd->Invalidate();
  }

  if (g_windowMgr.roMapWnd) {
    g_windowMgr.roMapWnd->RefreshWorldMapSelection();
    g_windowMgr.roMapWnd->RefreshWorldMapLevels();
  }
  return true;
}

// OFFSET: 0x00B9E580
// FUNCTION: fn_19629
bool CNavigationManager::LoadScript(LuaScript* script) {
  char message[260];
  std::memset(message, 0, sizeof(message));
  this->data.ClearAll();

  const char* mapName;
  const char* name;
  const char* title;
  const char* linkedMap;
  int id;
  int objectType;
  int objectIndex;
  POINT cell = {0, 0};
  POINT linkedCell = {0, 0};
  int targetId = -1;
  int cost = 0;
  int index = 1;
  for (; index < 9999; ++index) {
    name = nullptr;
    mapName = nullptr;
    if (!script->Call("queryNavi_MapInfo", "d>ssddd", index, &mapName, &name, &id, &cell.x, &cell.y)) {
      std::sprintf(message, "Map 루아 읽기 실패 %d", index);
      MessageBoxA(hWnd, message, "Error", 0);
      break;
    }
    if (!mapName) {
      break;
    }
    CNaviInfo* info = new CNaviInfo(this->data.DestinationCount(), mapName, name, cell.x, cell.y, id);
    if (info) {
      this->data.AddDestination(info);
    }
  }

  for (index = 1; index < 99999; ++index) {
    objectType = NAVIGATION_OBJECT_UNKNOWN_100;
    title = nullptr;
    name = nullptr;
    mapName = nullptr;
    cell.y = 0;
    cell.x = 0;
    objectIndex = 0;
    if (!script->Call("queryNavi_NpcInfo", "d>sdddssdd", index, &mapName, &id, &objectType, &objectIndex, &name, &title, &cell.x, &cell.y)) {
      std::sprintf(message, "Npc 루아 읽기 실패 %d", index);
      MessageBoxA(hWnd, message, "Error", 0);
      break;
    }
    if (!mapName) {
      break;
    }
    CNaviInfo* info = this->FindObject(mapName);
    if (info) {
      CNavi_Object* npc = new CNavi_Object(objectType, objectIndex, name, title, cell.x, cell.y, info);
      npc->SetId(id);
      info->AddNpc(npc);
    }
  }

  for (index = 1; index < 99999; ++index) {
    objectType = NAVIGATION_OBJECT_UNKNOWN_100;
    title = nullptr;
    name = nullptr;
    mapName = nullptr;
    cell.y = 0;
    cell.x = 0;
    objectIndex = 0;
    if (!script->Call("queryNavi_MobInfo", "d>sdddssdd", index, &mapName, &id, &objectType, &objectIndex, &name, &title, &cell.x, &cell.y)) {
      std::sprintf(message, "몬스터 루아 읽기 실패 %d", index);
      MessageBoxA(hWnd, message, "Error", 0);
      break;
    }
    if (!mapName) {
      break;
    }
    CNaviInfo* info = this->FindObject(mapName);
    if (info) {
      CNavi_Object* mob = new CNavi_Object(objectType, objectIndex, name, title, cell.x, cell.y, info);
      mob->SetId(id);
      info->AddMob(mob);
    }
  }

  for (index = 1; index < 99999; ++index) {
    objectType = NAVIGATION_OBJECT_UNKNOWN_100;
    linkedMap = nullptr;
    title = nullptr;
    name = nullptr;
    mapName = nullptr;
    linkedCell.y = 0;
    linkedCell.x = 0;
    cell.y = 0;
    cell.x = 0;
    objectIndex = 0;
    if (!script->Call(
          "queryNavi_LinkInfo", "d>sdddssddsdd", index, &mapName, &id, &objectType, &objectIndex, &name, &title, &cell.x, &cell.y, &linkedMap, &linkedCell.x,
          &linkedCell.y
        )) {
      std::sprintf(message, "Link 루아 읽기 실패 %d", index);
      MessageBoxA(hWnd, message, "Error", 0);
      break;
    }
    if (!mapName) {
      break;
    }
    CNaviInfo* info = this->FindObject(mapName);
    CNaviInfo* linked = this->FindObject(linkedMap);
    if (info && linked) {
      CNavi_Link* link = new CNavi_Link(objectType, objectIndex, name, title, cell, info, linked, linkedCell);
      link->SetId(id);
      info->AddLink(link);
    }
  }

  int job = 0;
  int sex = 0;
  int bodyPalette = 0;
  int head = 0;
  int headPalette = 0;
  int accessory0 = 0;
  int accessory1 = 0;
  int accessory2 = 0;
  int robe = 0;
  for (index = 1; index < 9999; ++index) {
    mapName = nullptr;
    cell.y = 0;
    cell.x = 0;
    objectIndex = 0;
    if (!script->Call(
          "queryNavi_PickNpc", "d>sddddddddddd", index, &mapName, &cell.x, &cell.y, &job, &sex, &bodyPalette, &head, &headPalette, &accessory0, &accessory1,
          &accessory2, &robe
        )) {
      StringFormat(message, sizeof(message), static_cast<std::size_t>(-1), "Failed to read Link lua %d", index);
      MessageBoxA(hWnd, message, "Error queryNavi_PickNpc ", 0);
      break;
    }
    if (!mapName) {
      break;
    }
    CNaviInfo* info = this->FindObject(mapName);
    if (info) {
      CNavi_Object* npc = info->FindNpcAt(cell.x, cell.y);
      if (npc) {
        npc->look.job = job;
        npc->look.sex = sex;
        npc->look.bodyPalette = bodyPalette;
        npc->look.head = head;
        npc->look.headPalette = headPalette;
        npc->look.accessory0 = accessory0;
        npc->look.accessory1 = accessory1;
        npc->look.accessory2 = accessory2;
        npc->look.robe = robe;
      }
    }
  }

  for (int map = 1; map < 999999; map += 3) {
    mapName = nullptr;
    int count = 0;
    if (!script->Call("queryNavi_Distance_Map", "d>sd", map, &mapName, &count)) {
      std::sprintf(message, "워프 길 정보 읽기 실패 %d", map);
      MessageBoxA(hWnd, message, "Error", 0);
      break;
    }
    if (!mapName) {
      break;
    }
    CNaviInfo* info = this->FindObject(mapName);
    if (!info) {
      continue;
    }
    for (int entry = 1; entry < count + 1; ++entry) {
      id = -1;
      if (!script->Call("queryNavi_Distance_Link", "dd>d", map, entry, &id)) {
        continue;
      }
      CNavi_Link* link = info->FindLink(id, true);
      if (!link) {
        continue;
      }
      for (int pass = 1;; ++pass) {
        name = nullptr;
        targetId = -1;
        cost = 0;
        if (!script->Call("queryNavi_Distance_Pass", "ddd>sdd", map, entry, pass, &name, &targetId, &cost)) {
          continue;
        }
        if (std::strcmp("NULL", name) == 0) {
          break;
        }
        if (std::strcmp(name, "P") == 0) {
          CNavi_Link* target = info->FindLink(targetId, true);
          if (target) {
            link->AddLink(NaviLink{target, cost});
          }
        } else if (std::strcmp(name, "E") == 0) {
          CNavi_Link* target = link->GetLinkedInfo()->FindLink(targetId, true);
          if (target) {
            link->AddLinkedLink(NaviLink{target, cost});
          }
        }
      }
    }
  }

  for (int map = 1; map < 999999; map += 3) {
    mapName = nullptr;
    int count = 0;
    if (!script->Call("queryNavi_NpcDistance_Map", "d>sd", map, &mapName, &count)) {
      std::sprintf(message, "Npc 워프 길 정보 읽기 실패 %d", map);
      MessageBoxA(hWnd, message, "Error", 0);
      break;
    }
    if (!mapName) {
      break;
    }
    CNaviInfo* info = this->FindObject(mapName);
    if (!info) {
      continue;
    }
    for (int entry = 1; entry < count + 1; ++entry) {
      id = -1;
      if (!script->Call("queryNavi_NpcDistance_Link", "dd>d", map, entry, &id)) {
        continue;
      }
      CNavi_Object* npc = info->FindNpc(id, true);
      if (!npc) {
        continue;
      }
      for (int pass = 1;; ++pass) {
        name = nullptr;
        targetId = -1;
        cost = 0;
        if (!script->Call("queryNavi_NpcDistance_Pass", "ddd>sdd", map, entry, pass, &name, &targetId, &cost)) {
          continue;
        }
        if (targetId == 0 && cost == 0) {
          break;
        }
        CNaviInfo* targetInfo = this->FindObject(name);
        CNavi_Link* target = targetInfo == nullptr ? this->data.FindLink(targetId, true) : targetInfo->FindLink(targetId, true);
        if (target) {
          npc->AddLink(NaviLink{target, cost});
        }
      }
    }
  }

  for (index = 1; index < 200; ++index) {
    linkedMap = nullptr;
    name = nullptr;
    linkedCell.y = 0;
    linkedCell.x = 0;
    objectIndex = 0;
    id = 0;
    if (!script->Call("queryNavi_Scroll", "d>sddsdd", index, &name, &id, &objectIndex, &linkedMap, &linkedCell.x, &linkedCell.y)) {
      char text[260];
      std::memset(text, 0, sizeof(text));
      std::sprintf(text, "Scroll 정보 읽기 실패 %d", index);
      MessageBoxA(hWnd, text, "Error", 0);
      break;
    }
    if (std::strcmp("NULL", name) == 0 && std::strcmp("NULL", linkedMap) == 0) {
      break;
    }
    CNaviInfo* info = this->FindObject(linkedMap);
    if (!info) {
      continue;
    }
    CNavi_Link* link = new CNavi_Link(400, objectIndex, name, nullptr, POINT{0, 0}, nullptr, info, linkedCell);
    if (link) {
      link->SetId(id);
      this->data.AddObject(link);
      link->ClearLinkedLinks();
      int pass = 1;
      while (true) {
        targetId = -1;
        cost = 0;
        if (script->Call("queryNavi_Scroll_Pass", "dd>dd", index, pass, &targetId, &cost)) {
          if (targetId == 0 && cost == 0) {
            break;
          }
          CNavi_Link* target = info->FindLink(targetId, true);
          if (!target) {
            ++pass;
            continue;
          }
          link->AddLinkedLink(NaviLink{target, cost});
        }
        ++pass;
      }
    }
  }

  this->playerMapInfo = this->FindObject("prontera");
  this->data.ResetLinkDepths();
  return true;
}

// OFFSET: 0x00B9F9B0
// FUNCTION: fn_19630
bool CNavigationManager::SetViewMode(int mode) {
  if (mode != NAVIGATION_VIEW_SEARCH && mode != NAVIGATION_VIEW_ROUTE && mode != NAVIGATION_VIEW_INACTIVE) {
    return false;
  }

  this->viewMode = mode;
  return true;
}

// OFFSET: 0x00B9F9E0
// FUNCTION: fn_19631
void CNavigationManager::BuildGridLabels() {
  char path[260];
  for (int index = 0; index < 8; ++index) {
    std::memset(path, 0, sizeof(path));
    std::sprintf(path, "유저인터페이스\\navigation_interface3\\navi_grid%d_%d.tga", this->viewIcon, index);
    this->labels[index] = path;
  }
}

// OFFSET: 0x00B9FA70
// FUNCTION: fn_48732
void CNavigationManager::SetRouteOptions(unsigned char mode) {
  this->allowWarps = (mode >> 2) & 1;
  this->includeObjects = (mode >> 1) & 1;
  this->allowGates = mode & 1;
}

// OFFSET: 0x00B9FAA0
// FUNCTION: fn_48733
NavigationTarget CNavigationManager::ChooseTarget(int nodeIndex) {
  this->currentTarget = this->savedTarget;
  if (nodeIndex >= 0 && this->nodes.size() > static_cast<unsigned int>(nodeIndex)) {
    this->currentTarget.type = NAVIGATION_TARGET_ROUTE_NODE;
    this->currentTarget.object = this->nodes[nodeIndex];
  }
  return this->currentTarget;
}

// OFFSET: 0x00B9FBB0
// FUNCTION: fn_19632
bool CNavigationManager::LoadTargetPreview() {
  this->previewCell = std::pair<int, int>(-1, -1);
  this->previewSprite = nullptr;
  this->previewAction = nullptr;
  this->previewTexture = nullptr;
  if (!this->currentTarget.object || !this->BuildTargetRouteLines()) {
    return false;
  }

  const int type = this->currentTarget.type;
  void* object = this->currentTarget.object;
  this->previewType = NAVIGATION_PREVIEW_MAP;

  int mapType;
  const char* mapName;
  if (type == NAVIGATION_TARGET_CELL) {
    if (!object) {
      return false;
    }
    CNaviInfo* info = static_cast<CNaviInfo*>(object);
    mapType = info->GetType();
    mapName = info->GetName();
  } else if (type == NAVIGATION_TARGET_MAP) {
    if (!object) {
      return false;
    }
    CNaviInfo* info = static_cast<CNaviInfo*>(object);
    mapType = info->GetType();
    mapName = info->GetName();
  } else if (type == NAVIGATION_TARGET_ROUTE_NODE) {
    if (!object) {
      return false;
    }
    CNavi_Object* target = static_cast<CNavi_Object*>(object);
    if (target->GetType() == NAVIGATION_OBJECT_SCROLL) {
      mapName = target->GetName();
      mapType = NAVIGATION_MAP_SCROLL;
    } else {
      mapType = target->GetInfo()->GetType();
      mapName = target->GetInfo()->GetName();
    }
  } else {
    this->previewSprite = nullptr;
    this->previewAction = nullptr;
    if (!object) {
      return false;
    }
    CNavi_Object* target = static_cast<CNavi_Object*>(object);
    mapType = target->GetInfo()->GetType();
    mapName = target->GetInfo()->GetName();
    if (target->GetIndex() >= 0) {
      char spriteName[128];
      char actionName[128];
      std::memset(spriteName, 0, sizeof(spriteName));
      std::memset(actionName, 0, sizeof(actionName));
      if (this->currentTarget.type == NAVIGATION_TARGET_NPC) {
        std::sprintf(spriteName, "npc\\%s.spr", g_session.GetJobName(target->GetIndex(), -1));
        std::sprintf(actionName, "npc\\%s.act", g_session.GetJobName(target->GetIndex(), -1));
        if (ResourceMgr::Instance().Exists(spriteName) && ResourceMgr::Instance().Exists(actionName)) {
          this->previewSprite = dynamic_cast<CSprRes*>(ResourceMgr::Instance().Load(spriteName));
          this->previewAction = dynamic_cast<CActRes*>(ResourceMgr::Instance().Load(actionName));
        } else {
          std::sprintf(spriteName, "몬스터\\%s.spr", g_session.GetJobName(target->GetIndex(), -1));
          std::sprintf(actionName, "몬스터\\%s.act", g_session.GetJobName(target->GetIndex(), -1));
          if (ResourceMgr::Instance().Exists(spriteName) && ResourceMgr::Instance().Exists(actionName)) {
            this->previewSprite = dynamic_cast<CSprRes*>(ResourceMgr::Instance().Load(spriteName));
            this->previewAction = dynamic_cast<CActRes*>(ResourceMgr::Instance().Load(actionName));
          }
        }
      } else if (this->currentTarget.type == NAVIGATION_TARGET_MOB) {
        std::sprintf(spriteName, "몬스터\\%s.spr", g_session.GetJobName(target->GetIndex(), -1));
        std::sprintf(actionName, "몬스터\\%s.act", g_session.GetJobName(target->GetIndex(), -1));
        if (ResourceMgr::Instance().Exists(spriteName) && ResourceMgr::Instance().Exists(actionName)) {
          this->previewSprite = dynamic_cast<CSprRes*>(ResourceMgr::Instance().Load(spriteName));
          this->previewAction = dynamic_cast<CActRes*>(ResourceMgr::Instance().Load(actionName));
        } else {
          std::sprintf(spriteName, "npc\\%s.spr", g_session.GetJobName(target->GetIndex(), -1));
          std::sprintf(actionName, "npc\\%s.act", g_session.GetJobName(target->GetIndex(), -1));
          if (ResourceMgr::Instance().Exists(spriteName) && ResourceMgr::Instance().Exists(actionName)) {
            this->previewSprite = dynamic_cast<CSprRes*>(ResourceMgr::Instance().Load(spriteName));
            this->previewAction = dynamic_cast<CActRes*>(ResourceMgr::Instance().Load(actionName));
          }
        }
      }
    }
    this->previewType = NAVIGATION_PREVIEW_OBJECT;
  }

  this->previewTexture = nullptr;
  if (mapType == NAVIGATION_MAP_SCROLL) {
    this->previewTexture = g_texMgr.Load("유저인터페이스\\collection\\불의주문서.bmp", 0, false, true, false);
  } else if (mapType != NAVIGATION_MAP_STANDARD && mapType != NAVIGATION_MAP_UNKNOWN_5005) {
    this->previewTexture = g_texMgr.Load("유저인터페이스\\navigation_interface\\Interior.bmp", 0, false, true, false);
  } else {
    char path[60];
    std::memset(path, 0, sizeof(path));
    std::sprintf(path, "유저인터페이스\\map\\%s.bmp", mapName);
    this->previewTexture = g_texMgr.Load(path, 0, false, true, false);
    if (this->previewTexture) {
      const int targetType = this->currentTarget.type;
      if (targetType == NAVIGATION_TARGET_NPC || targetType == NAVIGATION_TARGET_ROUTE_NODE || targetType == NAVIGATION_TARGET_CELL) {
        if (targetType == NAVIGATION_TARGET_NPC || targetType == NAVIGATION_TARGET_ROUTE_NODE) {
          CNavi_Object* target = static_cast<CNavi_Object*>(this->currentTarget.object);
          this->previewCell = this->MapCellToView(target->GetInfo(), target->GetCell().first, target->GetCell().second, 126.0f);
        } else if (this->currentTarget.cell.first < 0) {
          this->previewCell = this->MapCellToView(this->data.GetInfo(), this->data.GetCell().first, this->data.GetCell().second, 126.0f);
        } else {
          this->previewCell = this->MapCellToView(static_cast<CNaviInfo*>(this->currentTarget.object), this->currentTarget.cell.first, this->currentTarget.cell.second, 126.0f);
        }
      }
    }
  }

  if (!this->previewTexture || this->previewTexture->Width() == 1) {
    this->previewTexture = g_texMgr.Load("유저인터페이스\\navigation_interface\\NoImage.bmp", 0, false, true, false);
  }
  return true;
}

// OFFSET: 0x00BA02F0
// FUNCTION: fn_19633
bool CNavigationManager::BuildTargetRouteLines() {
  this->ClearRouteNodes();
  void* object = this->currentTarget.object;
  if (!object) {
    return false;
  }

  char text[50];
  std::memset(text, 0, sizeof(text));
  const int type = this->currentTarget.type;
  if (type == NAVIGATION_TARGET_MAP) {
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(141, 46), static_cast<CNaviInfo*>(object)->GetTitle());
  } else if (type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* npc = static_cast<CNavi_Object*>(object);
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(141, 46), npc->GetName());
    std::sprintf(text, "( %d %d )", npc->GetCell().first, npc->GetCell().second);
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(142, 149), text, 0xDCDCDC, 0xCB6B54));
  } else if (type == NAVIGATION_TARGET_MOB) {
    CNavi_Object* mob = static_cast<CNavi_Object*>(object);
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(141, 46), mob->GetName());
    std::sprintf(text, "Lv. %d", mob->GetCell().first);
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(142, 77), text, 0xDCDCDC, 0xCB6B54));

    const int attributes = mob->GetCell().second;
    const unsigned int property = static_cast<unsigned char>(attributes >> 16);
    const unsigned int propertyLevel = property / 20;
    const unsigned int element = property % 10;
    const int race = attributes & 0xFF;

    int message;
    if (element == ELE_WATER) {
      message = MSI_NAVIGATION_PROPERTY1;
    } else if (element == ELE_EARTH) {
      message = MSI_NAVIGATION_PROPERTY2;
    } else if (element == ELE_FIRE) {
      message = MSI_NAVIGATION_PROPERTY3;
    } else if (element == ELE_WIND) {
      message = MSI_NAVIGATION_PROPERTY4;
    } else if (element == ELE_POISON) {
      message = MSI_NAVIGATION_PROPERTY5;
    } else if (element == ELE_HOLY) {
      message = MSI_NAVIGATION_PROPERTY6;
    } else if (element == ELE_DARK) {
      message = MSI_NAVIGATION_PROPERTY7;
    } else if (element == ELE_GHOST) {
      message = MSI_NAVIGATION_PROPERTY8;
    } else {
      message = element == ELE_UNDEAD ? MSI_NAVIGATION_PROPERTY9 : MSI_NAVIGATION_PROPERTY0;
    }
    const char* propertyText = LookupMessage(message);
    std::sprintf(text, propertyText, propertyLevel);
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(142, 93), text, 0xDCDCDC, 0xCB6B54));

    if (race == RC_UNDEAD) {
      message = MSI_NAVIGATION_RACE1;
    } else if (race == RC_BRUTE) {
      message = MSI_NAVIGATION_RACE2;
    } else if (race == RC_PLANT) {
      message = MSI_NAVIGATION_RACE3;
    } else if (race == RC_INSECT) {
      message = MSI_NAVIGATION_RACE4;
    } else if (race == RC_FISH) {
      message = MSI_NAVIGATION_RACE5;
    } else if (race == RC_DEMON) {
      message = MSI_NAVIGATION_RACE6;
    } else if (race == RC_DEMIHUMAN) {
      message = MSI_NAVIGATION_RACE7;
    } else if (race == RC_ANGEL) {
      message = MSI_NAVIGATION_RACE8;
    } else {
      message = race == RC_DRAGON ? MSI_NAVIGATION_RACE9 : MSI_NAVIGATION_RACE0;
    }
    std::sprintf(text, LookupMessage(message));
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(142, 109), text, 0xDCDCDC, 0xCB6B54));

    const int scale = (attributes >> 8) & 0xFF;
    if (scale == 1) {
      message = MSI_NAVIGATION_SCALE1;
    } else {
      message = scale == 2 ? 2274 : 2275;
    }
    std::sprintf(text, LookupMessage(message));
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(142, 125), text, 0xDCDCDC, 0xCB6B54));

    if (mob->GetType() == NAVIGATION_OBJECT_BOSS_MOB) {
      const char* boss = LookupMessage(MSI_NAVIGATION_BOSS);
      this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_OBJECT, std::pair<int, int>(142, 149), boss, 0xC8C8C8, 0xFF));
    }
  } else if (type == NAVIGATION_TARGET_CELL) {
    this->AddWrappedRouteLines(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(141, 46), static_cast<CNaviInfo*>(object)->GetName());
    std::sprintf(text, "( %d %d )", this->currentTarget.cell.first, this->currentTarget.cell.second);
    this->routeLines.push_back(NaviRouteLine(NAVIGATION_PREVIEW_MAP, std::pair<int, int>(142, 149), text, 0xDCDCDC, 0xCB6B54));
  }
  return true;
}

// OFFSET: 0x00BA0870
// FUNCTION: fn_19634
bool CNavigationManager::CollectStartLinks() {
  CNaviInfo* info = this->FindObject(g_session.m_navigationPlayerMap);
  if (info == nullptr) {
    const std::string resolved = ResourceMgr::Instance().ResolveMapName(g_session.m_navigationPlayerMap);
    info = this->FindObject(resolved.c_str());
    if (info == nullptr) {
      g_windowMgr.Confirm(LookupMessage(MSI_NAVIGATION_UNKNOWNMAP), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      return false;
    }
  }

  if (info->LinkCount() == 0) {
    return false;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode == nullptr) {
    return false;
  }

  int column;
  int row;
  mode->PlayerCell(&column, &row);
  this->UpdateGround();

  MovementRouteInterpolation route;
  this->data.startLinks.clear();
  for (std::vector<CNavi_Link*>::iterator it = info->LinksBegin(); it != info->LinksEnd(); ++it) {
    if ((*it)->GetCell().first == column && (*it)->GetCell().second == row) {
      this->data.startLinks.push_back(NaviLink{*it, 1});
    } else {
      if (this->pathFinder.FindPath(1, column, row, 8, 8, (*it)->GetCell().first, (*it)->GetCell().second, 10, route, 15)) {
        const int cost = static_cast<int>(route.points.size());
        this->data.startLinks.push_back(NaviLink{*it, cost});
      }
      this->pathFinder.Reset();
    }
  }

  if (this->data.startLinks.empty()) {
    return false;
  }
  return true;
}
