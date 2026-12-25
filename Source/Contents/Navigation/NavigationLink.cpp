#include "Contents/Navigation/NavigationManager.h"

#include "Contents/Tables/MessageTable.h"
#include "Resource/MSGSTRINGID.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>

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

// OFFSET: 0x00B8C520
// FUNCTION: fn_19423
CNavi_Link::CNavi_Link() : linkedCell(0, 0) {
  this->type = NAVIGATION_OBJECT_PORTAL;
  this->linkedInfo = nullptr;
  this->linkedCell.first = 0;
  this->linkedCell.second = 0;
  this->depth = -1;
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

// OFFSET: 0x00B8CF70
// FUNCTION: fn_19432
bool CNavi_Object::HasId(const unsigned int& id) const {
  return static_cast<unsigned int>(this->id) == id;
}

// OFFSET: 0x00B8CE40
// FUNCTION: fn_51708
CNavi_Link& CNavi_Link::operator=(const CNavi_Link& other) {
  this->type = other.type;
  this->index = other.index;
  this->name = other.name;
  this->title = other.title;
  this->cell = other.cell;
  this->linkedInfo = other.linkedInfo;
  this->linkedCell = other.linkedCell;
  this->links = other.links;
  this->linkedLinks = other.linkedLinks;
  return *this;
}

// OFFSET: 0x00B8CF00
// FUNCTION: fn_51709
CNavi_Object& CNavi_Object::operator=(const CNavi_Object& other) {
  this->type = other.type;
  this->index = other.index;
  this->name = other.name;
  this->cell = other.cell;
  this->info = other.info;
  this->links = other.links;
  return *this;
}

// OFFSET: 0x00B8CF90
// FUNCTION: fn_51710
bool CNavi_Link::HasCell(const std::pair<int, int>& cell) const {
  return this->cell == cell;
}

// OFFSET: 0x00B8CFC0
// FUNCTION: fn_51712
bool CNavi_Link::IsSameLink(const CNavi_Link& other) const {
  if (this->cell != other.cell || this->linkedCell != other.linkedCell) {
    return false;
  }
  if (this->info == nullptr || std::strcmp(this->info->name.c_str(), other.info->name.c_str()) != 0) {
    return false;
  }
  if (this->linkedInfo == nullptr) {
    return false;
  }

  return std::strcmp(this->linkedInfo->name.c_str(), other.linkedInfo->name.c_str()) == 0;
}

// OFFSET: 0x00B8D270
// FUNCTION: fn_19434
bool CNaviInfo::HasName(const char* name) const {
  return std::strcmp(this->name.c_str(), name) == 0;
}

// OFFSET: 0x00B8D2C0
// FUNCTION: fn_52379
bool CNavi_Object::HasId(const int& id) const {
  return this->id == id;
}

// OFFSET: 0x00B8D2E0
// FUNCTION: fn_51713
bool CNavi_Object::HasCell(const std::pair<int, int>& cell) const {
  return this->cell == cell;
}

// OFFSET: 0x00B8D310
// FUNCTION: fn_51715
bool CNavi_Object::IsSameObject(const CNavi_Object& other) const {
  if (this->cell != other.cell || this->info == nullptr) {
    return false;
  }

  return std::strcmp(this->info->name.c_str(), other.info->name.c_str()) == 0;
}

// OFFSET: 0x00B8D4B0
// FUNCTION: fn_51716
bool CNavi_Link::NameContains(const std::string& text) const {
  return std::strstr(this->name.c_str(), text.c_str()) != nullptr;
}

// OFFSET: 0x00B8D4E0
// FUNCTION: fn_51718
bool CNavi_Link::NameContains(const char* text) const {
  return std::strstr(this->name.c_str(), text) != nullptr;
}

// OFFSET: 0x00B8D510
// FUNCTION: fn_51719
bool CNaviInfo::NameContains(const std::string& text) const {
  return std::strstr(this->name.c_str(), text.c_str()) != nullptr;
}

// OFFSET: 0x00B8D540
// FUNCTION: fn_51720
bool CNaviInfo::NameContains(const char* text) const {
  return std::strstr(this->name.c_str(), text) != nullptr;
}

// OFFSET: 0x00B8D570
// FUNCTION: fn_51722
bool CNavi_Object::NameContains(const std::string& text) const {
  return std::strstr(this->name.c_str(), text.c_str()) != nullptr;
}

// OFFSET: 0x00B8D5A0
// FUNCTION: fn_51723
bool CNavi_Object::NameContains(const char* text) const {
  return std::strstr(this->name.c_str(), text) != nullptr;
}

// OFFSET: 0x00B8D5D0
// FUNCTION: fn_51725
bool CNavi_Link::operator<(const CNavi_Link& other) const {
  return std::strcmp(this->name.c_str(), other.name.c_str()) < 0;
}

// OFFSET: 0x00B8D630
// FUNCTION: fn_51726
bool CNaviInfo::operator<(const CNaviInfo& other) const {
  return std::strcmp(this->name.c_str(), other.name.c_str()) < 0;
}

// OFFSET: 0x00B8D690
// FUNCTION: fn_51727
bool CNavi_Object::operator<(const CNavi_Object& other) const {
  return std::strcmp(this->name.c_str(), other.name.c_str()) < 0;
}

// OFFSET: 0x00B8D750
// FUNCTION: fn_51728
bool CNavi_Link::IsFollowedBy(const CNavi_Link& other) const {
  return std::strcmp(other.name.c_str(), this->name.c_str()) > 0;
}

// OFFSET: 0x00B8D7B0
// FUNCTION: fn_51729
bool CNaviInfo::operator>(const CNaviInfo& other) const {
  return std::strcmp(other.name.c_str(), this->name.c_str()) < 0;
}

// OFFSET: 0x00B8D810
// FUNCTION: fn_51730
bool CNavi_Object::IsFollowedBy(const CNavi_Object& other) const {
  return std::strcmp(other.name.c_str(), this->name.c_str()) > 0;
}

// OFFSET: 0x00B8E5F0
// FUNCTION: fn_19473
const char* CNavi_Link::GetTitle() const {
  return this->title.c_str();
}

// OFFSET: 0x00B8E610
// FUNCTION: fn_19475
const char* CNavi_Link::GetName() const {
  return this->name.c_str();
}

// OFFSET: 0x00B8E7D0
// FUNCTION: fn_19483
std::pair<int, int> CNavi_Link::GetCell() const {
  return this->cell;
}

// OFFSET: 0x00B8E830
// FUNCTION: fn_19487
int CNavi_Link::GetIndex() const {
  return this->index;
}

// OFFSET: 0x00B8E8A0
// FUNCTION: fn_19492
int CNavi_Link::GetType() const {
  return this->type;
}

// OFFSET: 0x00B8E8C0
// FUNCTION: fn_19494
int CNavi_Link::GetId() const {
  return this->id;
}

// OFFSET: 0x00B8DEB0
// FUNCTION: fn_19460
int CNavi_Link::GetDepth() const {
  return this->depth;
}

// OFFSET: 0x00B8DEC0
// FUNCTION: fn_51731
NaviLink CNavi_Link::GetLinkedLink(int index) const {
  if (index < 0 || this->linkedLinks.size() <= static_cast<unsigned int>(index)) {
    return NaviLink{nullptr, 0};
  }

  return this->linkedLinks[index];
}

// OFFSET: 0x00B8E8F0
// FUNCTION: fn_19497
CNaviInfo* CNavi_Link::GetInfo() const {
  if (this->type == NAVIGATION_OBJECT_SCROLL) {
    return g_navigationManager.GetLinkedPlayerInfo();
  }
  return this->info;
}

// OFFSET: 0x00B8DB20
// FUNCTION: fn_19444
std::vector<NaviLink>::iterator CNavi_Link::LinkedBegin() {
  return this->linkedLinks.begin();
}

// OFFSET: 0x00B8DE60
// FUNCTION: fn_19456
std::vector<NaviLink>::iterator CNavi_Link::LinkedEnd() {
  return this->linkedLinks.end();
}

// OFFSET: 0x00B8E860
// FUNCTION: fn_19489
CNaviInfo* CNavi_Link::GetLinkedInfo() const {
  return this->linkedInfo;
}

// OFFSET: 0x00B90400
// FUNCTION: fn_19508
void CNavi_Link::SetDepth(int depth) {
  this->depth = depth;
}

// OFFSET: 0x00B8D9A0
// FUNCTION: fn_19438
bool CNaviInfo::AddNpc(CNavi_Object* npc) {
  std::vector<CNavi_Object*>& npcs = this->npcs;

  CNavi_Object* object = npc;
  if (object == nullptr) {
    return false;
  }

  npcs.push_back(object);
  return true;
}

// OFFSET: 0x00B8D9E0
// FUNCTION: fn_19439
bool CNaviInfo::AddLink(CNavi_Link* link) {
  std::vector<CNavi_Link*>& links = this->links;

  CNavi_Link* object = link;
  if (object == nullptr) {
    return false;
  }

  links.push_back(object);
  return true;
}

// OFFSET: 0x00B8DA20
// FUNCTION: fn_19440
bool CNaviInfo::AddMob(CNavi_Object* mob) {
  std::vector<CNavi_Object*>& mobs = this->mobs;

  CNavi_Object* object = mob;
  if (object == nullptr) {
    return false;
  }

  mobs.push_back(object);
  return true;
}

// OFFSET: 0x00B8DA60
// FUNCTION: fn_19441
void CNavi_Link::AddLinkedLink(const NaviLink& link) {
  this->linkedLinks.push_back(link);
}

// OFFSET: 0x00B8DAA0
// FUNCTION: fn_19442
void CNavi_Link::AddLink(const NaviLink& link) {
  this->links.push_back(link);
}

// OFFSET: 0x00B8DAE0
// FUNCTION: fn_19443
void CNavi_Object::AddLink(const NaviLink& link) {
  this->links.push_back(link);
}

// OFFSET: 0x00B8DB40
// FUNCTION: fn_19445
std::vector<NaviLink>::iterator CNavi_Link::LinksBegin() {
  return this->links.begin();
}

// OFFSET: 0x00B8DB50
// FUNCTION: fn_19446
std::vector<NaviLink>::iterator CNavi_Object::LinksBegin() {
  return this->links.begin();
}

// OFFSET: 0x00B8DB60
// FUNCTION: fn_51519
CNavi_Link* CNavi_Link::FindLinkedLinkTo(int x, int y) {
  for (std::vector<NaviLink>::iterator it = this->linkedLinks.begin(); it != this->linkedLinks.end(); ++it) {
    CNavi_Link* link = it->link;
    if (link->linkedCell.first == x && link->linkedCell.second == y) {
      return link;
    }
  }

  return nullptr;
}

// OFFSET: 0x00B8DBB0
// FUNCTION: fn_19447
CNavi_Link* CNavi_Link::FindLinkAt(std::pair<int, int> target) {
  for (std::vector<NaviLink>::iterator it = this->links.begin(); it != this->links.end(); ++it) {
    if (it->link->GetCell() == target) {
      return it->link;
    }
  }

  return nullptr;
}

// OFFSET: 0x00B8DC00
// FUNCTION: fn_19448
CNavi_Link* CNavi_Object::FindLinkAt(std::pair<int, int> target) {
  for (std::vector<NaviLink>::iterator it = this->links.begin(); it != this->links.end(); ++it) {
    if (it->link->GetCell() == target) {
      return it->link;
    }
  }

  return nullptr;
}

// OFFSET: 0x00B8DC50
// FUNCTION: fn_19449
CNavi_Link* CNavi_Link::FindLinkTo(int x, int y) {
  for (std::vector<NaviLink>::iterator it = this->links.begin(); it != this->links.end(); ++it) {
    CNavi_Link* link = it->link;
    if (link->linkedCell.first == x && link->linkedCell.second == y) {
      return link;
    }
  }

  return nullptr;
}

// OFFSET: 0x00B8DC90
// FUNCTION: fn_19450
CNavi_Link* CNavi_Object::FindLinkTo(int x, int y) {
  for (std::vector<NaviLink>::iterator it = this->links.begin(); it != this->links.end(); ++it) {
    CNavi_Link* link = it->link;
    if (link->linkedCell.first == x && link->linkedCell.second == y) {
      return link;
    }
  }

  return nullptr;
}

// OFFSET: 0x00B8DCD0
// FUNCTION: fn_19451
void CNavi_Link::ClearLinkedLinks() {
  this->linkedLinks.clear();
}

// OFFSET: 0x00B8DCE0
// FUNCTION: fn_19452
void CNavi_Link::ClearLinks() {
  this->links.clear();
}

// OFFSET: 0x00B8DCF0
// FUNCTION: fn_19453
void CNavi_Object::ClearLinks() {
  this->links.clear();
}

// OFFSET: 0x00B8DD90
// FUNCTION: fn_51520
void CNavi_Link::EraseLinkedLink(std::vector<NaviLink>::iterator& it) {
  it = this->linkedLinks.erase(it);
}

// OFFSET: 0x00B8DDE0
// FUNCTION: fn_19454
void CNavi_Link::EraseLink(std::vector<NaviLink>::iterator& it) {
  it = this->links.erase(it);
}

// OFFSET: 0x00B8DE20
// FUNCTION: fn_19455
void CNavi_Object::EraseLink(std::vector<NaviLink>::iterator& it) {
  it = this->links.erase(it);
}

// OFFSET: 0x00B8DE80
// FUNCTION: fn_19457
std::vector<NaviLink>::iterator CNavi_Link::LinksEnd() {
  return this->links.end();
}

// OFFSET: 0x00B8DE90
// FUNCTION: fn_19458
std::vector<NaviLink>::iterator CNavi_Object::LinksEnd() {
  return this->links.end();
}

// OFFSET: 0x00B8E870
// FUNCTION: fn_19490
const char* CNavi_Link::GetLinkedName() const {
  return this->linkedInfo->name.c_str();
}

// OFFSET: 0x00B8E880
// FUNCTION: fn_19491
std::pair<int, int> CNavi_Link::GetLinkedCell() const {
  return this->linkedCell;
}

// OFFSET: 0x00B90430
// FUNCTION: fn_51732
bool CNavi_Object::SetCell(int x, int y) {
  if (x < 0 || y < 0) {
    return false;
  }

  this->cell.first = x;
  this->cell.second = y;
  return true;
}

// OFFSET: 0x00B90460
// FUNCTION: fn_52378
void CNavi_Object::SetIndex(int index) {
  this->index = index;
}

// OFFSET: 0x00B90470
// FUNCTION: fn_19510
void CNavi_Link::SetType(int type) {
  if (type >= NAVIGATION_OBJECT_PORTAL && type <= NAVIGATION_OBJECT_UNKNOWN_206) {
    this->type = type;
  } else {
    this->type = NAVIGATION_OBJECT_PORTAL;
  }
}

// OFFSET: 0x00B90490
// FUNCTION: fn_19511
void CNavi_Object::SetType(int type) {
  this->type = NAVIGATION_OBJECT_NPC;
}

// OFFSET: 0x00B904A0
// FUNCTION: fn_19512
bool CNavi_Link::SetId(int id) {
  if (this->id != -1) {
    return false;
  }

  this->id = id;
  return true;
}

// OFFSET: 0x00B904C0
// FUNCTION: fn_19513
bool CNavi_Object::SetId(int id) {
  if (this->id != -1) {
    return false;
  }

  this->id = id;
  return true;
}

// OFFSET: 0x00B904E0
// FUNCTION: fn_19514
int CNaviInfo::LinkCount() const {
  return static_cast<int>(this->links.size());
}

// OFFSET: 0x00B904F0
// FUNCTION: fn_19515
int CNaviInfo::MobCount() const {
  return static_cast<int>(this->mobs.size());
}

// OFFSET: 0x00B90500
// FUNCTION: fn_19516
int CNaviInfo::NpcCount() const {
  return static_cast<int>(this->npcs.size());
}

// OFFSET: 0x00B90510
// FUNCTION: fn_19517
int CNavi_Link::LinkedLinkCount() const {
  return static_cast<int>(this->linkedLinks.size());
}

// OFFSET: 0x00B90520
// FUNCTION: fn_19518
int CNavi_Link::LinkCount() const {
  return static_cast<int>(this->links.size());
}

// OFFSET: 0x00B90530
// FUNCTION: fn_19519
int CNavi_Object::LinkCount() const {
  return static_cast<int>(this->links.size());
}

// OFFSET: 0x00B90540
// FUNCTION: fn_51733
void CNaviInfo::SortLinks() {
  std::sort(this->links.begin(), this->links.end());
}

// OFFSET: 0x00B90570
// FUNCTION: fn_51734
void CNaviInfo::SortMobs() {
  std::sort(this->mobs.begin(), this->mobs.end());
}

// OFFSET: 0x00B905A0
// FUNCTION: fn_51735
void CNaviInfo::SortNpcs() {
  std::sort(this->npcs.begin(), this->npcs.end());
}

// OFFSET: 0x00B8C0B0
// FUNCTION: fn_19420
CNavi_Object* FindNaviObjectByName(const char* name, const std::vector<CNavi_Object*>& objects) {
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

// OFFSET: 0x00B8D0D0
// FUNCTION: fn_19433
bool CNavi_Object::IsNamed(const char* name) const {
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
int CNaviInfo::GetCellX() const {
  return this->cellX;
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
