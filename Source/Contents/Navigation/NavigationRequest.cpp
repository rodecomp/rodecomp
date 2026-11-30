#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/World/World.h"
#include "Client/Session/Session.h"
#include "Resource/ResourceMgr.h"

#include <cstdio>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>

// OFFSET: 0x00B8C0B0
// FUNCTION: fn_19420
__declspec(noinline) CNavi_Object* FindNaviObjectByName(const char* name, const std::vector<CNavi_Object*>& objects) {
  for (std::vector<CNavi_Object*>::const_iterator it = objects.begin(); it != objects.end(); ++it) {
    const CNavi_Object* object = *it;
    if (name) {
      if (object->name == std::string(name)) {
        return *it;
      }
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8DF10
// FUNCTION: fn_19461
int CNavi_Object::GetFlag() const {
  return static_cast<std::uint16_t>(this->index >> 16);
}

// OFFSET: 0x00B8E600
// FUNCTION: fn_19474
const char* CNavi_Object::GetTitle() const {
  return this->title.c_str();
}

// OFFSET: 0x00B8E620
// FUNCTION: fn_19476
const char* CNaviInfo::GetTitle() const {
  return this->title.c_str();
}

// OFFSET: 0x00B8E630
// FUNCTION: fn_19477
const char* CNavi_Object::GetName() const {
  return this->name.c_str();
}

// OFFSET: 0x00B8E7F0
// FUNCTION: fn_19484
NaviCell* CNavi_Object::GetCell(NaviCell* out) const {
  const NaviCell cell = {this->cellX, this->cellY};
  *out = cell;
  return out;
}

// OFFSET: 0x00B8E810
// FUNCTION: fn_19485
const char* CNaviInfo::GetName() const {
  return this->name.c_str();
}

// OFFSET: 0x00B8E820
// FUNCTION: fn_19486
std::size_t CNaviInfo::GetNameLength() const {
  return this->name.size();
}

// OFFSET: 0x00B8E840
// FUNCTION: fn_19488
int CNavi_Object::GetIndex() const {
  if (this->type == NAVIGATION_OBJECT_MOB || this->type == NAVIGATION_OBJECT_BOSS_MOB) {
    return static_cast<std::uint16_t>(this->index);
  }
  return this->index;
}

// OFFSET: 0x00B8E8B0
// FUNCTION: fn_19493
int CNavi_Object::GetType() const {
  return this->type;
}

// OFFSET: 0x00B8E8D0
// FUNCTION: fn_19495
int CNavi_Object::GetId() const {
  return this->id;
}

// OFFSET: 0x00B8E910
// FUNCTION: fn_19498
CNaviInfo* CNavi_Object::GetInfo() const {
  return this->info;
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

// OFFSET: 0x00B9C730
// FUNCTION: fn_19622
void CNavigationManager::SetViewIcon(int icon) {
  this->viewIcon = icon;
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

// OFFSET: 0x00B97200
// FUNCTION: fn_19598
int CNavigationManager::RequestRoute(int cellX, int cellY) {
  volatile int requestedX = cellX;
  volatile int requestedY = cellY;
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
  volatile int destX = cellX;
  volatile int destY = cellY;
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
    if (requestedX < 0 || requestedY < 0) {
      return NAVIGATION_RESULT_FAIL_TARGET;
    }
    target = static_cast<CNaviInfo*>(this->savedTarget.object);
  } else if (type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* object = static_cast<CNavi_Object*>(this->savedTarget.object);
    target = object->GetInfo();
    NaviCell cell;
    const NaviCell* result = object->GetCell(&cell);
    destX = result->x;
    destY = result->y;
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
    const int destinationX = destX;
    if (!this->BuildRoute(startX, startY, destinationX, destY, false)) {
      return NAVIGATION_RESULT_NOT_SAME_MAP;
    }
    this->data.SetDestination(target, destinationX, destY);
    this->drawRoute = true;
    this->routeFlag = true;
    this->drawDestination = true;
    this->viewMode = NAVIGATION_VIEW_ROUTE;
    return NAVIGATION_RESULT_SAME_TARGET;
  }
  return NAVIGATION_RESULT_FAIL_PLAYER;
}

// OFFSET: 0x00B8E350
// FUNCTION: fn_19466
std::vector<CNavi_Link*>::iterator CNaviInfo::LinksBegin() {
  return this->links.begin();
}

// OFFSET: 0x00B8E360
// FUNCTION: fn_19467
std::vector<CNavi_Link*>::iterator CNaviInfo::LinksEnd() {
  return this->links.end();
}

// OFFSET: 0x00B8E760
// FUNCTION: fn_19481
bool CNaviInfo::IsVisited() const {
  return this->visited;
}

// OFFSET: 0x00B90410
// FUNCTION: fn_19509
void CNaviInfo::SetVisited(bool visited) {
  if (this->type == NAVIGATION_MAP_STANDARD) {
    this->visited = visited;
  }
}

// OFFSET: 0x00B8DF20
// FUNCTION: fn_19462
int CNaviInfo::GetCellY() const {
  return this->cellY;
}

// OFFSET: 0x00B8DF30
// FUNCTION: fn_19463
int CNaviInfo::GetIndex() const {
  return this->index;
}

// INLINED
template <typename T>
static T* FindNaviObjectById(const std::vector<T*>& objects, unsigned int id) {
  for (T* object : objects) {
    if (static_cast<unsigned int>(object->id) == id) {
      return object;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8DF40
// FUNCTION: fn_19464
CNavi_Link* CNaviInfo::FindLink(unsigned int key, bool byId) {
  if (byId) {
    return FindNaviObjectById(this->links, key);
  }
  if (this->links.empty()) {
    return nullptr;
  }
  return key >= this->links.size() ? nullptr : this->links[key];
}

// OFFSET: 0x00B8E640
// FUNCTION: fn_19478
CNavi_Object* CNaviInfo::FindNpc(unsigned int key, bool byId) {
  if (byId) {
    return FindNaviObjectById(this->npcs, key);
  }
  if (this->npcs.empty()) {
    return nullptr;
  }
  return key >= this->npcs.size() ? nullptr : this->npcs[key];
}

// OFFSET: 0x00B8E6F0
// FUNCTION: fn_19479
CNavi_Object* CNaviInfo::FindNpcAt(int cellX, int cellY) {
  for (CNavi_Object* npc : this->npcs) {
    if (npc->cellX == cellX && npc->cellY == cellY) {
      return npc;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8E750
// FUNCTION: fn_19480
std::vector<CNavi_Object*>* CNaviInfo::Npcs() {
  return &this->npcs;
}

// INLINED
static CNavi_Link* FindSameLink(const std::vector<CNavi_Link*>& links, CNavi_Link target) {
  const auto end = links.end();
  for (auto it = links.begin(); it != end; ++it) {
    CNavi_Link* candidate = *it;
    if (candidate->cellX == target.cellX && candidate->cellY == target.cellY && candidate->linkedCellX == target.linkedCellX &&
        candidate->linkedCellY == target.linkedCellY && candidate->info != nullptr &&
        std::strcmp(candidate->info->name.c_str(), target.info->name.c_str()) == 0 && candidate->linkedInfo != nullptr &&
        std::strcmp(candidate->linkedInfo->name.c_str(), target.linkedInfo->name.c_str()) == 0) {
      return candidate;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8E010
// FUNCTION: fn_19465
CNavi_Link* CNaviInfo::FindMatchingLink(CNavi_Link link) {
  return FindSameLink(this->links, link);
}

// OFFSET: 0x00B8D6F0
// FUNCTION: fn_19435
bool NavigationTarget::operator>(const NavigationTarget& other) const {
  return std::strcmp(this->name.c_str(), other.name.c_str()) > 0;
}

// OFFSET: 0x00B8DEA0
// FUNCTION: fn_19459
int CNaviInfo::GetType() const {
  return this->type;
}

// OFFSET: 0x00B8E370
// FUNCTION: fn_19468
std::vector<CNavi_Link*>* CNaviInfo::Links() {
  return &this->links;
}

// OFFSET: 0x00B8E380
// FUNCTION: fn_19469
CNavi_Object* CNaviInfo::FindMob(unsigned int key, bool byId) {
  if (byId) {
    return FindNaviObjectById(this->mobs, key);
  }
  if (this->mobs.empty()) {
    return nullptr;
  }
  return key >= this->mobs.size() ? nullptr : this->mobs[key];
}

// OFFSET: 0x00B8E450
// FUNCTION: fn_19471
std::vector<CNavi_Object*>* CNaviInfo::Mobs() {
  return &this->mobs;
}

// OFFSET: 0x00B8E460
// FUNCTION: fn_19472
CNavi_Object* CNaviInfo::FindMobByIndex(int index) {
  for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != this->mobs.end(); ++it) {
    if (index == (*it)->GetIndex()) {
      return *it;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8E770
// FUNCTION: fn_19482
std::vector<NaviLink> CNavi_Object::CopyLinks() const {
  return this->links;
}

// OFFSET: 0x00B8F500
// FUNCTION: fn_19503
bool CNaviInfo::IsSearchable(const char* name) const {
  if (std::strcmp(name, "gl_in01") != 0 && std::strstr(name, "_in") != nullptr) {
    return false;
  }
  return true;
}

// OFFSET: 0x00B8E920
// FUNCTION: fn_19499
void CNaviInfo::Search(int type, const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out) {
  this->SearchMap(keywords, out);
  if (type == NAVIGATION_SEARCH_NPC || type == NAVIGATION_SEARCH_ALL) {
    this->SearchMobs(keywords, out);
  }
  if (type == NAVIGATION_SEARCH_MOB || type == NAVIGATION_SEARCH_ALL) {
    this->SearchNpcs(keywords, out);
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

    NaviCell cell;
    const NaviCell* position = (*mobIt)->GetCell(&cell);
    target.cell.first = position->x;
    target.cell.second = position->y;
    target.name = (*mobIt)->GetName();
    target.object = *mobIt;
    out.push_back(target);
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

    NaviCell cell;
    const NaviCell* position = (*npcIt)->GetCell(&cell);
    target.cell.first = position->x;
    target.cell.second = position->y;
    target.name = (*npcIt)->GetName();
    target.object = *npcIt;
    out.push_back(target);
  }
}

// OFFSET: 0x00B8E410
// FUNCTION: fn_19470
CNavi_Object* CNaviInfo::FindMobByName(const char* name) {
  return FindNaviObjectByName(name, this->mobs);
}
