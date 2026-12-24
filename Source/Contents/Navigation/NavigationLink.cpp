#include "Contents/Navigation/NavigationManager.h"

#include <algorithm>
#include <cstring>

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

// OFFSET: 0x00B8D390
// FUNCTION: fn_48943
bool CNavi_Object::IsNamed2(const char* name) const {
  if (name == nullptr) {
    return false;
  }
  return this->name == std::string(name);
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
