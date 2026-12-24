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

// OFFSET: 0x00B8C2B0
// FUNCTION: fn_19422
CNavi_Link::CNavi_Link(
  int type, int index, const char* name, const char* title, tagPOINT cell, CNaviInfo* info, CNaviInfo* linkedInfo, tagPOINT linkedCell
)
    : linkedCell(0, 0) {
  this->type = type;
  this->index = index;
  if (name) {
    this->name = name;
  }
  if (title) {
    this->title = title;
  }
  this->cell.first = cell.x;
  this->cell.second = cell.y;
  this->info = info;
  this->linkedInfo = linkedInfo;
  this->linkedCell.first = linkedCell.x;
  this->linkedCell.second = linkedCell.y;
  this->depth = 0;
}

// OFFSET: 0x00B8C3D0
// FUNCTION: fn_51821
CNavi_Link::CNavi_Link(int type, const CNavi_Object* object, CNaviInfo* linkedInfo, std::pair<int, int> linkedCell) : linkedCell(0, 0) {
  this->type = type;
  this->index = object->GetIndex();
  if (object->GetName()) {
    this->name = object->GetName();
  }
  if (object->GetTitle()) {
    this->title = object->GetTitle();
  }
  this->cell = object->GetCell();
  this->info = object->GetInfo();
  this->linkedInfo = linkedInfo;
  this->linkedCell = linkedCell;
  this->depth = 0;
}

// OFFSET: 0x00B8C520
// FUNCTION: fn_19423
CNavi_Link::CNavi_Link() : linkedCell(0, 0) {
  this->type = NAVIGATION_OBJECT_PORTAL;
  this->linkedInfo = nullptr;
  this->linkedCell.first = 0;
  this->linkedCell.second = 0;
  this->depth = -1;
}

// OFFSET: 0x00B8C5E0
// FUNCTION: fn_19424
CNaviInfo::CNaviInfo(int index, const char* name, const char* title, int cellX, int cellY, int type) {
  this->index = index;
  this->type = type;
  this->name = name;
  this->title = title;
  this->cellX = cellX;
  this->cellY = cellY;
  this->visited = false;
}

// OFFSET: 0x00B8C710
// FUNCTION: fn_19425
CNavi_Object::CNavi_Object(int type, int index, const char* name, const char* title, int cellX, int cellY, CNaviInfo* info)
    : cell(0, 0) {
  this->type = type;
  this->id = -1;
  this->index = index;
  if (name) {
    this->name = name;
  }
  if (title) {
    this->title = title;
  }
  this->cell.first = cellX;
  this->cell.second = cellY;
  this->info = info;
}

// OFFSET: 0x00B8C870
// FUNCTION: fn_19426
CNavi_Object::CNavi_Object()
    : cell(0, 0) {
  this->id = -1;
  this->type = NAVIGATION_OBJECT_NPC;
  this->index = 0;
  this->cell.first = 0;
  this->cell.second = 0;
  this->info = nullptr;
}

// OFFSET: 0x00B8C990
// FUNCTION: fn_19427
NaviNpcLook::NaviNpcLook()
    : job(0), sex(0), bodyPalette(0), head(0), headPalette(0), accessory0(0), accessory1(0), accessory2(0), robe(0) {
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
NaviNpcLook::~NaviNpcLook() {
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
std::pair<int, int> CNavi_Object::GetCell() const {
  return this->cell;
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

// OFFSET: 0x00B8DFA0
// FUNCTION: fn_51736
CNavi_Link* CNaviInfo::FindLink(const CNavi_Link* link) {
  for (CNavi_Link* candidate : this->links) {
    if (candidate == link) {
      return candidate;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8DFD0
// FUNCTION: fn_51737
CNavi_Link* CNaviInfo::FindLinkAt(int cellX, int cellY) {
  for (CNavi_Link* link : this->links) {
    if (link->cell.first == cellX && link->cell.second == cellY) {
      return link;
    }
  }
  return nullptr;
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

// OFFSET: 0x00B8E6A0
// FUNCTION: fn_51738
CNavi_Object* CNaviInfo::FindNpc(const CNavi_Object* npc) {
  for (CNavi_Object* candidate : this->npcs) {
    if (candidate == npc) {
      return candidate;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8E6D0
// FUNCTION: fn_51739
CNavi_Object* CNaviInfo::FindNpcByName(const char* name) {
  return FindNaviObjectByName(name, this->npcs);
}

// OFFSET: 0x00B8E6F0
// FUNCTION: fn_19479
CNavi_Object* CNaviInfo::FindNpcAt(int cellX, int cellY) {
  for (CNavi_Object* npc : this->npcs) {
    if (npc->cell.first == cellX && npc->cell.second == cellY) {
      return npc;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8E730
// FUNCTION: fn_51740
std::vector<CNavi_Object*>::iterator CNaviInfo::NpcsBegin() {
  return this->npcs.begin();
}

// OFFSET: 0x00B8E740
// FUNCTION: fn_51741
std::vector<CNavi_Object*>::iterator CNaviInfo::NpcsEnd() {
  return this->npcs.end();
}

// OFFSET: 0x00B8E750
// FUNCTION: fn_19480
std::vector<CNavi_Object*>* CNaviInfo::Npcs() {
  return &this->npcs;
}

// INLINED
static CNavi_Link* FindSameLink(CNavi_Link target, const std::vector<CNavi_Link*>& links) {
  const auto end = links.end();
  for (auto it = links.begin(); it != end; ++it) {
    CNavi_Link* candidate = *it;
    if (candidate->cell.first == target.cell.first && candidate->cell.second == target.cell.second && candidate->linkedCell.first == target.linkedCell.first &&
        candidate->linkedCell.second == target.linkedCell.second && candidate->info != nullptr &&
        std::strcmp(candidate->info->name.c_str(), target.info->name.c_str()) == 0 && candidate->linkedInfo != nullptr &&
        std::strcmp(candidate->linkedInfo->name.c_str(), target.linkedInfo->name.c_str()) == 0) {
      return *it;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8E010
// FUNCTION: fn_19465
CNavi_Link* CNaviInfo::FindMatchingLink(CNavi_Link link) {
  return FindSameLink(link, this->links);
}

// OFFSET: 0x00B8D6F0
// FUNCTION: fn_19435
bool NavigationTarget::operator>(const NavigationTarget& other) const {
  return std::strcmp(this->name.c_str(), other.name.c_str()) > 0;
}

// OFFSET: 0x00B8D870
// FUNCTION: fn_51742
bool NavigationTarget::operator<(const NavigationTarget& other) const {
  return std::strcmp(this->name.c_str(), other.name.c_str()) < 0;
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

// OFFSET: 0x00B8E3E0
// FUNCTION: fn_51743
CNavi_Object* CNaviInfo::FindMob(const CNavi_Object* mob) {
  for (CNavi_Object* candidate : this->mobs) {
    if (candidate == mob) {
      return candidate;
    }
  }
  return nullptr;
}

// OFFSET: 0x00B8E430
// FUNCTION: fn_52407
std::vector<CNavi_Object*>::iterator CNaviInfo::MobsBegin() {
  return this->mobs.begin();
}

// OFFSET: 0x00B8E440
// FUNCTION: fn_51744
std::vector<CNavi_Object*>::iterator CNaviInfo::MobsEnd() {
  return this->mobs.end();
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

// OFFSET: 0x00B8E4A0
// FUNCTION: fn_48962
CNavi_Object* CNaviInfo::FindMobByTitle(std::string title) {
  for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != this->mobs.end(); ++it) {
    if (title == std::string((*it)->GetTitle())) {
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

// OFFSET: 0x00B8E410
// FUNCTION: fn_19470
CNavi_Object* CNaviInfo::FindMobByName(const char* name) {
  return FindNaviObjectByName(name, this->mobs);
}
