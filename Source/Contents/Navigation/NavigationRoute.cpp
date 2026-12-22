#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"

#include "Contents/Tables/MessageTable.h"
#include "Utility/Text/FormatString.h"
#include "Client/Application/Registry.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Resource/ResourceMgr.h"
#include "Resource/World/TerrainResource.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Window/UIWindow.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/CashShop/UIPayConfirmWnd.h"
#include "Client/Application/RegistryKey.h"

#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"

namespace {
  enum NavigationQueryKind : int {
    NAVIGATION_QUERY_INVALID = 0,
    NAVIGATION_QUERY_KEYWORDS = 1,
    NAVIGATION_QUERY_ALL = 2,
    NAVIGATION_QUERY_MOB_LEVEL = 3,
    NAVIGATION_QUERY_MOB_TITLE = 4,
  };

  // GLOBAL: gl_25136
  int g_locationFrame = 1;
  // GLOBAL: gl_25137
  DWORD g_locationTick;
}

// OFFSET: 0x00B89940
// FUNCTION: fn_19387
__declspec(noinline) bool CNaviData::SetDestination(CNaviInfo* info, int cellX, int cellY) {
  if (info == nullptr) {
    return false;
  }
  this->info = info;
  this->cellX = cellX;
  this->cellY = cellY;
  return true;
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

// OFFSET: 0x00B887D0
// FUNCTION: fn_51515
CNaviInfo* CNaviData::GetDestination(unsigned int index) const {
  if (this->destinations.empty()) {
    return nullptr;
  }
  return index >= this->destinations.size() ? nullptr : this->destinations[index];
}

// OFFSET: 0x00B88800
// FUNCTION: fn_19376
__declspec(noinline) CNaviInfo* CNavigationManager::FindObject(const char* name) const {
  for (auto it = this->data.destinations.begin(); it != this->data.destinations.end(); ++it) {
    if ((*it)->HasName(name)) {
      return *it;
    }
  }
  return nullptr;
}

// INLINED
template <typename T>
static T* FindNaviObjectWithId(std::vector<T*>& objects, unsigned int id) {
  for (auto it = objects.begin(); it != objects.end(); ++it) {
    if ((*it)->HasId(id)) {
      return *it;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B888B0
// FUNCTION: fn_51433
CNavi_Link* CNaviData::FindLinkByName(const char* name) {
  for (std::vector<CNavi_Link*>::iterator it = this->objects.begin(); it != this->objects.end(); ++it) {
    if ((*it)->IsNamed(name)) {
      return *it;
    }
  }

  return nullptr;
}

// OFFSET: 0x00B88720
// FUNCTION: fn_51745
CNavi_Object* CNaviData::FindObject(int id, unsigned short kinds) {
  if (id < 10000) {
    return nullptr;
  }

  const std::vector<CNaviInfo*>::iterator end = this->destinations.end();
  for (std::vector<CNaviInfo*>::iterator it = this->destinations.begin(); it != end; ++it) {
    if (0 < (kinds & 0x1)) {
      CNavi_Object* npc = (*it)->FindNpc(id, true);
      if (npc != nullptr) {
        return npc;
      }
    }
    if (0 < (kinds & 0x10)) {
      CNavi_Object* mob = (*it)->FindMob(id, true);
      if (mob != nullptr) {
        return mob;
      }
    }
    if (0 < (kinds & 0x100)) {
      CNavi_Link* link = (*it)->FindLink(id, true);
      if (link != nullptr) {
        return reinterpret_cast<CNavi_Object*>(link);
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00B88840
// FUNCTION: fn_19377
CNavi_Link* CNaviData::FindLink(unsigned int key, bool byId) {
  if (byId) {
    return FindNaviObjectWithId(this->objects, key);
  }
  if (this->objects.empty()) {
    return nullptr;
  }
  return key >= this->objects.size() ? nullptr : this->objects[key];
}

// OFFSET: 0x00B88910
// FUNCTION: fn_19379
int NaviCell::GetY() const {
  return this->y;
}

// OFFSET: 0x00B88930
// FUNCTION: fn_19381
void CNaviData::ClearAll() {
  this->Clear();

  for (auto it = this->objects.begin(); it != this->objects.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->objects.clear();

  for (auto it = this->destinations.begin(); it != this->destinations.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->destinations.clear();
}

// OFFSET: 0x00B8D0D0
// FUNCTION: fn_19433
__declspec(noinline) bool CNavi_Object::IsNamed(const char* name) const {
  if (name == nullptr) {
    return false;
  }
  return this->name == std::string(name);
}

// OFFSET: 0x00B8D1F0
// FUNCTION: fn_51746
bool CNaviInfo::HasName(const std::string& name) const {
  return this->name == name;
}

// OFFSET: 0x00B8D230
// FUNCTION: fn_51747
bool CNaviInfo::IsSameMap(const CNaviInfo& other) const {
  return this->name == other.name;
}

// OFFSET: 0x00B8D390
// FUNCTION: fn_48943
bool CNavi_Object::IsNamed2(const char* name) const {
  if (name == nullptr) {
    return false;
  }
  return this->name == std::string(name);
}

// OFFSET: 0x00B8E8E0
// FUNCTION: fn_19496
__declspec(noinline) int CNaviInfo::GetCellX() const {
  return this->cellX;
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

#pragma pack(push, 1)
struct PrivateAirshipRequestPacket {
  /* 0000 */ short id;
  /* 0002 */ char mapName[16];
  /* 0012 */ int itemId;
};
#pragma pack(pop)

static_assert(sizeof(PrivateAirshipRequestPacket) == 0x16);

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

// INLINED
static std::pair<int, int> DestinationCell(CNaviData& data) {
  const std::pair<int, int> cell = data.GetCell();
  return cell;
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
    g_windowMgr.Confirm(message.c_str(), 0, true, false, 0, "메시지", 280, 120, 0);
    if (mode == NAVIGATION_RESULT_DISPLAY_UNKNOWN_4) {
      const int count = static_cast<int>(g_navigationManager.nodes.size());
      CNavi_Link* node = count == 0 ? nullptr : g_navigationManager.nodes[0];
      std::string text(LookupMessage(MSI_NAVIGATION_PRINT_ITEM));
      text += node->GetName();
      text += " ";
      text += node->GetLinkedName();
      g_windowMgr.Confirm(text.c_str(), 0, true, false, 0, "메시지", 280, 120, 0);
    }
  }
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

    Replay::Instance().Record(static_cast<std::uint16_t>(record.length), packet, 0x29, 0);
    return sizeof(record);
  }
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

  if (g_windowMgr.modal) {
    g_windowMgr.modal->RefreshWorldMapSelection();
    g_windowMgr.modal->RefreshWorldMapLevels();
    g_windowMgr.modal->RefreshWorldMapMarks();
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

      Replay::Instance().Record(static_cast<std::uint16_t>(record.length), packet, 0x29, 0);
    }
  }
  return true;
}

// OFFSET: 0x00B995D0
// FUNCTION: fn_19612
bool CNavigationManager::SearchNavigation(std::string name, int type, bool flag) {
  if (static_cast<unsigned int>(type) <= NAVIGATION_SEARCH_UNKNOWN_4) {
    this->searchText = name;
    this->hideWindow = flag;
    this->searchType = type;
    g_navigationManager.UpdateSearchResults();

    if (!this->hideWindow) {
      if (g_windowMgr.navigationWnd == nullptr) {
        g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
      } else {
        g_windowMgr.navigationWnd->SendMsg(nullptr, UM_COMMAND, ID_BASE, 0, 0, 0);
        if (g_windowMgr.modal != nullptr) {
          g_windowMgr.modal->RefreshWorldMapLevels();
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

__forceinline std::vector<unsigned char> MakeReplayTaggedRecord(std::uint16_t id, const void* data, std::uint32_t bytes);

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
    std::memcpy(buffer.data() + 0x12, name.c_str(), length);
    int offset = length + 0x12;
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

// OFFSET: 0x00B99CE0
// FUNCTION: fn_19615
std::vector<unsigned char> CNavigationManager::WriteReplayState() {
  std::vector<unsigned char> output;
  const auto append = [&output](const std::vector<unsigned char>& record) { output.insert(output.end(), record.begin(), record.end()); };

  append(MakeReplayTaggedRecord(NAVIGATION_REPLAY_BEGIN, nullptr, 0));
  append(MakeReplayTaggedRecord(NAVIGATION_REPLAY_UNKNOWN_8002, &this->allowGates, 1));
  append(MakeReplayTaggedRecord(NAVIGATION_REPLAY_UNKNOWN_8003, &this->includeObjects, 1));
  append(MakeReplayTaggedRecord(NAVIGATION_REPLAY_UNKNOWN_8004, &this->allowWarps, 1));
  append(MakeReplayTaggedRecord(NAVIGATION_REPLAY_ROUTE_SIDE, &this->routeSide, 4));

  for (std::size_t i = 0; i < this->nodes.size(); ++i) {
    const std::vector<char> buffer = this->WriteLink(this->nodes[i]);
    append(MakeReplayTaggedRecord(NAVIGATION_REPLAY_NODE, buffer.data(), static_cast<std::uint32_t>(buffer.size())));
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
    append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SEARCH_TEXT, this->searchText.c_str(), static_cast<std::uint32_t>(this->searchText.size())));
  }

  std::vector<char> target;
  for (std::size_t i = 0; i < this->states.size(); ++i) {
    target = this->WriteTarget(this->states[i]);
    const auto length = target.size();
    if (!target.empty()) {
      append(MakeReplayTaggedRecord(NAVIGATION_REPLAY_STATE_TARGET, target.data(), length));
    }
  }

  target = this->WriteTarget(this->currentTarget);
  if (target.size() != 0) {
    append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_CURRENT_TARGET, target.data(), static_cast<std::uint32_t>(target.size())));
  }

  target = this->WriteTarget(this->savedTarget);
  if (target.size() != 0) {
    append(BuildReplayTaggedRecord(NAVIGATION_REPLAY_SAVED_TARGET, target.data(), static_cast<std::uint32_t>(target.size())));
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

// OFFSET: 0x00B88A00
// FUNCTION: fn_45449
void CNaviData::Clear() {
  this->startLinks.clear();
  this->info = nullptr;
  this->cellX = 0;
  this->cellY = 0;
  this->range = 50000;
  this->endLinks.clear();

  this->entries.clear();
}

// OFFSET: 0x00B8CD60
// FUNCTION: fn_19430
CNavi_Object::~CNavi_Object() {
  this->id = -1;
  this->type = NAVIGATION_OBJECT_NPC;
  this->index = -1;
  this->name.clear();
  this->title.clear();
  this->cell.first = 0;
  this->cell.second = 0;
  this->info = nullptr;
  this->links.erase(this->links.begin(), this->links.end());
}

// OFFSET: 0x00B8CE30
// FUNCTION: fn_19431
NavigationTargetLook::~NavigationTargetLook() {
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

// OFFSET: 0x00B887B0
// FUNCTION: fn_19374
int NaviDataEntry::GetPrevious() const {
  return this->previous;
}

// OFFSET: 0x00B887C0
// FUNCTION: fn_19375
int NaviDataEntry::GetCost() const {
  return this->cost;
}

// OFFSET: 0x00B890E0
// FUNCTION: fn_19384
__declspec(noinline) bool CNaviData::CollectLinksTo(CNaviInfo* target, std::vector<CNavi_Link*>* out) {
  out->clear();
  for (auto info = this->destinations.begin(); info != this->destinations.end(); ++info) {
    std::vector<CNavi_Link*>::iterator link;
    for (link = (*info)->LinksBegin(); link != (*info)->LinksEnd(); ++link) {
      if (target == (*link)->GetLinkedInfo()) {
        out->push_back(*link);
      }
    }
  }
  for (auto& link : this->objects) {
    if (target == link->GetLinkedInfo()) {
      out->push_back(link);
    }
  }
  return out->size() != 0;
}

// OFFSET: 0x00B89970
// FUNCTION: fn_19388
__declspec(noinline) int CNaviData::DestinationCount() const {
  return static_cast<int>(this->destinations.size());
}

// OFFSET: 0x00B89980
// FUNCTION: fn_19389
int CNaviData::ObjectCount() const {
  return static_cast<int>(this->objects.size());
}

// OFFSET: 0x00B88A60
// FUNCTION: fn_19382
void NaviDataEntry::Init() {
  this->previous = -1;
  this->link = nullptr;
  this->cost = 0;
}

// OFFSET: 0x00B88A80
// FUNCTION: fn_51516
void CNaviData::ClearVisited() {
  for (CNaviInfo* destination : this->destinations) {
    destination->SetVisited(false);
  }
}

// OFFSET: 0x00B88AB0
// FUNCTION: fn_19383
__declspec(noinline) bool CNaviData::Search(std::string query, int type, std::vector<NavigationTarget>& out) {
  if (query.empty()) {
    return false;
  }
  std::vector<std::string> tokens;
  std::vector<char> text(query.begin(), query.end());
  bool result = false;
  text.push_back(0);
  std::vector<int> spaces;
  spaces.push_back(-1);
  for (int i = 0; i < text.size(); ++i) {
    if (text[i] == ' ') {
      spaces.push_back(i);
    }
  }
  spaces.push_back(static_cast<int>(text.size()) - 1);
  for (auto it = spaces.begin(); it != spaces.end() - 1;) {
    int start = *it + 1;
    ++it;
    if (start < *it) {
      std::string token(&text[0] + start, &text[0] + *it);
      tokens.push_back(token);
    }
  }
  if (tokens.empty()) {
    result = false;
  } else {
    int kind = this->ParseSearchKind(tokens);
    out.clear();
    const auto end = this->destinations.end();
    for (auto infoIt = this->destinations.begin(); infoIt != end; ++infoIt) {
      auto& info = *infoIt;
      if (kind == NAVIGATION_QUERY_ALL) {
        info->CollectTargets(type, out);
      } else if (kind == NAVIGATION_QUERY_MOB_LEVEL) {
        info->CollectMobsInRange(std::atoi(tokens[0].c_str()), std::atoi(tokens[1].c_str()), out);
      } else if (kind == NAVIGATION_QUERY_MOB_TITLE) {
        if (tokens.size() == 2) {
          info->CollectMobsByTitle(tokens[1].c_str(), out);
        }
      } else {
        info->Search(type, tokens, out);
      }
    }
    result = true;
  }
  return result;
}

// OFFSET: 0x00B891C0
// FUNCTION: fn_19385
int CNaviData::ParseSearchKind(std::vector<std::string>& tokens) {
  if (std::strncmp(tokens[0].c_str(), LookupMessage(MSI_NAVIGATION_ZZ), std::strlen(LookupMessage(MSI_NAVIGATION_ZZ))) == 0) {
    std::size_t prefixLength = std::strlen(LookupMessage(MSI_NAVIGATION_ZZLV));
    if (prefixLength < tokens[0].size() && std::strncmp(tokens[0].c_str(), LookupMessage(MSI_NAVIGATION_ZZLV), prefixLength) == 0) {
      std::string token(tokens[0]);
      const char* separator = std::strstr(token.c_str(), LookupMessage(MSI_NAVIGATION_ZZLIMIT));
      std::string minimum;
      std::string maximum;
      if (separator == nullptr) {
        minimum.assign(token.c_str() + prefixLength, token.c_str() + token.size());
        maximum = minimum;
      } else {
        minimum.assign(token.c_str() + prefixLength, separator);
        maximum.assign(separator + std::strlen(LookupMessage(MSI_NAVIGATION_ZZLIMIT)), token.c_str() + token.size());
        if (maximum.size() == 0) {
          const char* defaultMaximum = "500";
          maximum.assign(defaultMaximum, 3);
        }
      }
      int low = std::atoi(minimum.c_str());
      int high = std::atoi(maximum.c_str());
      int kind;
      if (low < 1 || high < 1 || low > high) {
        kind = NAVIGATION_QUERY_INVALID;
      } else {
        tokens.clear();
        tokens.push_back(minimum);
        tokens.push_back(maximum);
        kind = NAVIGATION_QUERY_MOB_LEVEL;
      }
      return kind;
    }
    if (std::strncmp(tokens[0].c_str(), LookupMessage(MSI_NAVIGATION_ZZALL), std::strlen(LookupMessage(MSI_NAVIGATION_ZZALL))) == 0) {
      return NAVIGATION_QUERY_ALL;
    }
    return std::strncmp(tokens[0].c_str(), "$$DB", 4) == 0 ? NAVIGATION_QUERY_MOB_TITLE : NAVIGATION_QUERY_INVALID;
  }
  return NAVIGATION_QUERY_KEYWORDS;
}

// OFFSET: 0x00B896E0
// FUNCTION: fn_19386
CNavi_Object* CNaviData::FindMobByTitle(std::string title) {
  std::vector<NavigationTarget> targets;
  const auto end = this->destinations.end();
  for (auto it = this->destinations.begin(); it != end; ++it) {
    (*it)->CollectMobsByTitle(title, targets);
    if (targets.begin() != targets.end()) {
      return static_cast<CNavi_Object*>(targets.front().object);
    }
  }
  return nullptr;
}

// OFFSET: 0x00B9C6B0
// FUNCTION: fn_19621
void CNavigationManager::RefreshSearch() {
  if (this->data.Search(this->searchText, this->searchType, this->states) && g_windowMgr.navigationWnd) {
    g_windowMgr.navigationWnd->FillRouteGroups();
  }
}

// OFFSET: 0x00B9C5C0
// FUNCTION: fn_19620
__declspec(noinline) bool CNavigationManager::UpdateSearchResults() {
  this->displayMode = NAVIGATION_DISPLAY_SEARCH;
  if (!this->data.Search(this->searchText, NAVIGATION_SEARCH_ALL, this->states)) {
    return false;
  }

  std::sort(this->states.begin(), this->states.end(), std::greater<>{});
  this->BuildNodePaths();
  this->SelectNodePath(this->searchText);
  return true;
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

// OFFSET: 0x00B9DB50
// FUNCTION: fn_19624
bool CNavigationManager::SelectState(int index) {
  if (this->states.empty() || this->states[index].object == nullptr) {
    return false;
  }

  this->currentTarget = this->states[index];
  return this->LoadTargetPreview();
}

// OFFSET: 0x00BA0C30
// FUNCTION: fn_50886
void CNavigationManager::ShowSearchNotice() {
  if (this->data.GetInfo() && !this->data.GetInfo()->IsSearchable(this->data.GetInfo()->GetName())) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NAVIGATION_NOT_SEARCH_INMAP_MSG)), 0x0A0AFF, 0, 0, 0);
  }
}

// OFFSET: 0x00B965F0
// FUNCTION: fn_52254
std::string CNavigationManager::TrimNameSuffix(std::string name) const {
  const std::string mark(name.end() - 2, name.end() - 1);
  const std::string separator("_");
  if (mark == separator) {
    std::string trimmed(name.begin(), name.end() - 2);
    return trimmed;
  }

  return name;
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

    Replay::Instance().Record(static_cast<std::uint16_t>(record.length), packet, 0x29, 0);
    return sizeof(record);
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

  if (g_windowMgr.modal) {
    g_windowMgr.modal->RefreshWorldMapSelection();
    g_windowMgr.modal->RefreshWorldMapLevels();
  }
  return true;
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
      g_windowMgr.Confirm(LookupMessage(MSI_NAVIGATION_UNKNOWNMAP), 0, true, false, 0, "메시지", 280, 120, 0);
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

// OFFSET: 0x00B97B90
// FUNCTION: fn_19602
__declspec(noinline) int CNavigationManager::Navigate(std::pair<int, int> targetCell) {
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

#pragma pack(push, 1)
struct NavigationReplayHeader {
  /* 0000 */ std::int16_t tag;
  /* 0002 */ int size;

  // INLINED
  NavigationReplayHeader() {
    this->Clear();
  }

  // INLINED
  ~NavigationReplayHeader() {
    this->Clear();
  }

  // INLINED
  void Clear() {
    this->tag = 0;
    this->size = 0;
  }
};
#pragma pack(pop)

static_assert(sizeof(NavigationReplayHeader) == 6);

// OFFSET: 0x00B9B080
// FUNCTION: fn_19616
int CNavigationManager::LoadReplayState(const std::vector<unsigned char>& data) {
  g_windowMgr.CloseWindow(WID_NAVIGATIONV4WND);
  this->Reset(true);
  if (data.empty()) {
    return -1;
  }

  std::vector<char> buffer;
  NavigationReplayHeader header;
  unsigned offset = 0;

  header.Clear();
  header = *reinterpret_cast<const NavigationReplayHeader*>(data.data() + offset);
  offset += 6;
  if (NAVIGATION_REPLAY_BEGIN != header.tag) {
    offset = static_cast<unsigned>(-1);
    return static_cast<int>(offset);
  }
  while (data.size() > offset) {
      header.Clear();
      header = *reinterpret_cast<const NavigationReplayHeader*>(data.data() + offset);
      offset += 6;

      switch (header.tag) {
      case NAVIGATION_REPLAY_STATE_TARGET: {
        const auto length = header.size + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.size);
        offset += header.size;
        NavigationTarget target = this->ReadTarget(buffer.data(), header.size);
        if (target.object != nullptr) {
          this->states.push_back(target);
        }
        break;
      }
      case NAVIGATION_REPLAY_CURRENT_TARGET: {
        const auto length = header.size + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.size);
        offset += header.size;
        this->currentTarget = this->ReadTarget(buffer.data(), header.size);
        break;
      }
      case NAVIGATION_REPLAY_SAVED_TARGET: {
        const auto length = header.size + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.size);
        offset += header.size;
        this->savedTarget = this->ReadTarget(buffer.data(), header.size);
        break;
      }
      case NAVIGATION_REPLAY_SAVED_CELL_X:
        std::memcpy(&this->savedCellX, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_SAVED_CELL_Y:
        std::memcpy(&this->savedCellY, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_EXPANDED_MAP:
        std::memcpy(&this->expandedMap, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_VIEW_MODE:
        std::memcpy(&this->viewMode, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_DISPLAY_MODE:
        std::memcpy(&this->displayMode, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_SEARCH_TYPE:
        std::memcpy(&this->searchType, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_SEARCH_TEXT: {
        const auto length = header.size + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.size);
        offset += header.size;
        this->searchText = buffer.data();
        break;
      }
      case NAVIGATION_REPLAY_PREVIEW_TYPE:
        std::memcpy(&this->previewType, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_DRAW_ROUTE:
        std::memcpy(&this->drawRoute, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_ROUTE_RESULT:
        std::memcpy(&this->routeResult, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_ROUTE_FLAG:
        std::memcpy(&this->routeFlag, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_ROUTE_ENDPOINTS: {
        const auto length = header.size + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.size);
        offset += header.size;
        const int* route = reinterpret_cast<const int*>(buffer.data());
        const int routeX = route[2];
        const int routeY = route[3];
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
        const auto length = header.size + 1;
        buffer.resize(length, 0);
        std::memcpy(buffer.data(), data.data() + offset, header.size);
        offset += header.size;
        CNavi_Link* node = this->ReadObject(buffer.data());
        if (node != nullptr) {
          this->nodes.push_back(node);
        }
        break;
      }
      case NAVIGATION_REPLAY_SELECTED_NODE:
        std::memcpy(&this->selectedNode, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_UNKNOWN_8002:
        std::memcpy(&this->includeObjects, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_UNKNOWN_8003:
        std::memcpy(&this->allowWarps, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_UNKNOWN_8004:
        std::memcpy(&this->allowGates, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_ROUTE_SIDE:
        std::memcpy(&this->routeSide, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_HIDE_WINDOW:
        std::memcpy(&this->hideWindow, data.data() + offset, header.size);
        offset += header.size;
        break;
      case NAVIGATION_REPLAY_END:
        this->ResumeRoute();
        return static_cast<int>(offset);
      default:
        offset += header.size;
        break;
      }
  }
  return static_cast<int>(offset);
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

// OFFSET: 0x00B92FC0
// FUNCTION: fn_51238
UIPayConfirmWnd::~UIPayConfirmWnd() = default;
