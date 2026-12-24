#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/FormatString.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>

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

// OFFSET: 0x00B880B0
// FUNCTION: fn_19363
NaviDataEntry::NaviDataEntry() : previous(-1), link(nullptr), cost(0) {
}

// OFFSET: 0x00B880D0
// FUNCTION: fn_19364
CNaviData::CNaviData() {
  this->info = nullptr;
  this->cellX = 0;
  this->cellY = 0;
  this->range = 50000;
}

// OFFSET: 0x00B88510
// FUNCTION: fn_19370
void NaviDataEntry::Reset() {
  this->previous = -1;
  this->link = nullptr;
  this->cost = 0;
}

// OFFSET: 0x00B88530
// FUNCTION: fn_19371
CNaviData::~CNaviData() {
  this->info = nullptr;
  this->cellX = 0;
  this->cellY = 0;
  this->range = 50000;
  this->startLinks.clear();
  this->endLinks.clear();
  this->entries.clear();

  for (std::vector<CNavi_Link*>::iterator it = this->objects.begin(); it != this->objects.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  this->objects.clear();
  auto& destinations = this->destinations;

  for (std::vector<CNaviInfo*>::iterator it = destinations.begin(); it != destinations.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
    *it = nullptr;
  }
  destinations.clear();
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
