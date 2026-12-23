#ifndef RAGNAROK_SOURCE_CONTENTS_NAVIGATION_NAVIGATIONMANAGER_H
#define RAGNAROK_SOURCE_CONTENTS_NAVIGATION_NAVIGATIONMANAGER_H

#include "Contents/Movement/MovementRouteInterpolation.h"
#include "Contents/Movement/TerrainPathSearch.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

struct tagPOINT;

enum NavigationTargetType : int {
  NAVIGATION_TARGET_NONE = -1,
  NAVIGATION_TARGET_CELL = 0,
  NAVIGATION_TARGET_MAP = 1,
  NAVIGATION_TARGET_NPC = 2,
  NAVIGATION_TARGET_MOB = 3,
  NAVIGATION_TARGET_UNKNOWN_4 = 4,
  NAVIGATION_TARGET_ROUTE_NODE = 6,
};

enum NavigationSearchType : int {
  NAVIGATION_SEARCH_ALL = 0,
  NAVIGATION_SEARCH_MAP = 1,
  NAVIGATION_SEARCH_NPC = 2,
  NAVIGATION_SEARCH_MOB = 3,
  NAVIGATION_SEARCH_UNKNOWN_4 = 4,
};

enum NavigationViewMode : int {
  NAVIGATION_VIEW_INACTIVE = 0,
  NAVIGATION_VIEW_SEARCH = 1,
  NAVIGATION_VIEW_ROUTE = 2,
};

enum NavigationDisplayMode : int {
  NAVIGATION_DISPLAY_SEARCH = 0,
  NAVIGATION_DISPLAY_ROUTE = 1,
  NAVIGATION_DISPLAY_SHARE_MAP = 2,
};

enum NavigationPreviewType : int {
  NAVIGATION_PREVIEW_NONE = 0,
  NAVIGATION_PREVIEW_MAP = 1,
  NAVIGATION_PREVIEW_OBJECT = 2,
};

enum NavigationMapType : int {
  NAVIGATION_MAP_STANDARD = 5001,
  NAVIGATION_MAP_SCROLL = 5004,
  NAVIGATION_MAP_UNKNOWN_5005 = 5005,
};

enum NavigationObjectType : int {
  NAVIGATION_OBJECT_NPC_RECORD_LOWER_BOUND = 99,
  NAVIGATION_OBJECT_UNKNOWN_100 = 100,
  NAVIGATION_OBJECT_NPC = 101,
  NAVIGATION_OBJECT_UNKNOWN_104 = 104,
  NAVIGATION_OBJECT_LINK_RECORD_MIN = 199,
  NAVIGATION_OBJECT_PORTAL = 200,
  NAVIGATION_OBJECT_NPC_WARP = 201,
  NAVIGATION_OBJECT_UNKNOWN_202 = 202,
  NAVIGATION_OBJECT_UNKNOWN_203 = 203,
  NAVIGATION_OBJECT_SERVICE_WARP = 204,
  NAVIGATION_OBJECT_AIRSHIP = 205,
  NAVIGATION_OBJECT_UNKNOWN_206 = 206,
  NAVIGATION_OBJECT_MOB = 300,
  NAVIGATION_OBJECT_BOSS_MOB = 301,
  NAVIGATION_OBJECT_MOB_RECORD_MAX = 398,
  NAVIGATION_OBJECT_SCROLL = 400,
};

enum NavigationRouteSide : int {
  NAVIGATION_ROUTE_SIDE_NONE = 0,
  NAVIGATION_ROUTE_SIDE_UNKNOWN_1 = 1,
  NAVIGATION_ROUTE_SIDE_UNKNOWN_2 = 2,
};

enum NavigationResultDisplayMode : int {
  NAVIGATION_RESULT_DISPLAY_CHAT_AND_DIALOG = 0,
  NAVIGATION_RESULT_DISPLAY_CHAT = 1,
  NAVIGATION_RESULT_DISPLAY_DIALOG = 2,
  NAVIGATION_RESULT_DISPLAY_UNKNOWN_4 = 4,
};

enum NavigationRouteResult : int {
  NAVIGATION_RESULT_UNKNOWN = -100,
  NAVIGATION_RESULT_NOT_SAME_MAP = -99,
  NAVIGATION_RESULT_FAIL_START_DATA = -98,
  NAVIGATION_RESULT_FAIL_TARGET = -97,
  NAVIGATION_RESULT_FAIL_ROUTE = -96,
  NAVIGATION_RESULT_FAIL_PLAYER = -95,
  NAVIGATION_RESULT_NO_DATA = -94,
  NAVIGATION_RESULT_MAP_NOT_NAVIGATION = -93,
  NAVIGATION_RESULT_FAIL_TARGET_ROUTE = -92,
  NAVIGATION_RESULT_UNABLE_TO_GUIDE_MAP = -90,
  NAVIGATION_RESULT_SUCCESS = 0,
  NAVIGATION_RESULT_START = 1,
  NAVIGATION_RESULT_MOB_TARGET_MAP = 2,
  NAVIGATION_RESULT_TARGET_MAP = 3,
  NAVIGATION_RESULT_SCROLL = 4,
  NAVIGATION_RESULT_ROUTE_SUCCESS = 5,
  NAVIGATION_RESULT_MAP_TO_MAP_SUCCESS = 6,
  NAVIGATION_RESULT_NPC_TO_MAP_SUCCESS = 7,
  NAVIGATION_RESULT_MOB_TO_MAP_SUCCESS = 8,
  NAVIGATION_RESULT_SAME_TARGET = 9,
  NAVIGATION_RESULT_POST_MAP_SUCCESS = 10,
  NAVIGATION_RESULT_HERE = 11,
};

enum NavigationReplayTag : std::int16_t {
  NAVIGATION_REPLAY_BEGIN = 8000,
  NAVIGATION_REPLAY_END = 8001,
  NAVIGATION_REPLAY_UNKNOWN_8002 = 8002,
  NAVIGATION_REPLAY_UNKNOWN_8003 = 8003,
  NAVIGATION_REPLAY_UNKNOWN_8004 = 8004,
  NAVIGATION_REPLAY_ROUTE_SIDE = 8005,
  NAVIGATION_REPLAY_STATE_TARGET = 8006,
  NAVIGATION_REPLAY_CURRENT_TARGET = 8007,
  NAVIGATION_REPLAY_SAVED_TARGET = 8008,
  NAVIGATION_REPLAY_SAVED_CELL_X = 8009,
  NAVIGATION_REPLAY_SAVED_CELL_Y = 8010,
  NAVIGATION_REPLAY_EXPANDED_MAP = 8011,
  NAVIGATION_REPLAY_VIEW_MODE = 8012,
  NAVIGATION_REPLAY_DISPLAY_MODE = 8013,
  NAVIGATION_REPLAY_SEARCH_TYPE = 8014,
  NAVIGATION_REPLAY_SEARCH_TEXT = 8015,
  NAVIGATION_REPLAY_PREVIEW_TYPE = 8016,
  NAVIGATION_REPLAY_DRAW_ROUTE = 8017,
  NAVIGATION_REPLAY_ROUTE_RESULT = 8018,
  NAVIGATION_REPLAY_ROUTE_FLAG = 8019,
  NAVIGATION_REPLAY_SELECTED_NODE = 8020,
  NAVIGATION_REPLAY_ROUTE_ENDPOINTS = 8021,
  NAVIGATION_REPLAY_NODE = 8022,
  NAVIGATION_REPLAY_HIDE_WINDOW = 8023,
};

class UIWindowMgr;
class CActRes;
class CNaviInfo;
class CNavi_Link;
class CNavi_Object;
class CSprRes;
class CTexture;
class GroundGeometry;
class LuaScript;
struct NavigationTarget;

struct NaviCell {
  // INLINED
  NaviCell() {}
  // INLINED
  NaviCell(int x, int y) : x(x), y(y) {}

  /* 0000 */ int x;
  /* 0004 */ int y;

  int GetY() const;
};

struct NaviLink {
  // INLINED
  NaviLink& operator=(const NaviLink& other) {
    this->link = other.link;
    this->cost = other.cost;
    return *this;
  }

  /* 0000 */ CNavi_Link* link;
  /* 0004 */ int cost;
};

struct NaviDataEntry {
  NaviDataEntry();

  // INLINED
  NaviDataEntry(int previous, CNavi_Link* link, int cost) : previous(previous), link(link), cost(cost) {}

  // INLINED
  ~NaviDataEntry() {
    this->previous = -1;
    this->link = nullptr;
    this->cost = 0;
  }

  // OFFSET: 0x00B88680
  // FUNCTION: fn_52380
  NaviDataEntry& operator=(const NaviDataEntry& other) {
    this->previous = other.previous;
    this->link = other.link;
    this->cost = other.cost;
    return *this;
  }

  void Reset();
  void Init();
  int GetPrevious() const;
  int GetCost() const;

  /* 0000 */ int previous;
  /* 0004 */ CNavi_Link* link;
  /* 0008 */ int cost;
};

struct NaviRouteLine {
  // OFFSET: 0x00B92950
  // FUNCTION: fn_19552
  NaviRouteLine(int kind, std::pair<int, int> position, const char* text, int color, int shadowColor) {
    this->kind = kind;
    this->position = position;
    this->text = text;
    this->color = color;
    this->shadowColor = shadowColor;
  }

  // OFFSET: 0x00B92F10
  // FUNCTION: fn_19558
  ~NaviRouteLine() {
    this->text.clear();
  }

  /* 0000 */ int kind;
  /* 0004 */ std::pair<int, int> position;
  /* 000C */ std::string text;
  /* 0024 */ int color;
  /* 0028 */ int shadowColor;
};

struct NaviNpcLook {
  /* 0000 */ int job;
  /* 0004 */ int sex;
  /* 0008 */ int bodyPalette;
  /* 000C */ int head;
  /* 0010 */ int headPalette;
  /* 0014 */ int accessory0;
  /* 0018 */ int accessory1;
  /* 001C */ int accessory2;
  /* 0020 */ int robe;

  NaviNpcLook();
};

// VTABLE: vt_01777
class CNavi_Object {
public:
  /* 0004 */ int id;
  /* 0008 */ int type;
  /* 000C */ int index;
  /* 0010 */ std::string name;
  /* 0028 */ std::string title;
  /* 0040 */ CNaviInfo* info;
  /* 0044 */ std::pair<int, int> cell;
  /* 004C */ std::vector<NaviLink> links;
  /* 0058 */ NaviNpcLook look;

  __declspec(noinline) CNavi_Object();
  __declspec(noinline) CNavi_Object(int type, int index, const char* name, const char* title, int cellX, int cellY, CNaviInfo* info);
  virtual ~CNavi_Object();
  virtual int GetId() const;
  virtual int GetType() const;
  virtual int GetIndex() const;
  virtual int GetFlag() const;
  virtual const char* GetName() const;
  virtual const char* GetTitle() const;
  virtual std::pair<int, int> GetCell() const;
  virtual CNaviInfo* GetInfo() const;
  virtual bool SetId(int id);
  virtual void SetType(int type);
  virtual std::vector<NaviLink>::iterator LinksBegin();
  virtual std::vector<NaviLink>::iterator LinksEnd();
  virtual int LinkCount() const;
  virtual void AddLink(const NaviLink& link);
  virtual void EraseLink(std::vector<NaviLink>::iterator& it);
  virtual void ClearLinks();
  virtual CNavi_Link* FindLinkAt(std::pair<int, int> target);
  virtual CNavi_Link* FindLinkTo(int x, int y);

  CNavi_Object& operator=(const CNavi_Object& other);

  bool HasId(const unsigned int& id) const;
  bool HasId(const int& id) const;
  bool HasCell(const std::pair<int, int>& cell) const;
  bool IsSameObject(const CNavi_Object& other) const;
  bool IsNamed(const char* name) const;
  bool IsNamed2(const char* name) const;
  bool NameContains(const std::string& text) const;
  bool NameContains(const char* text) const;
  bool operator<(const CNavi_Object& other) const;
  bool IsFollowedBy(const CNavi_Object& other) const;
  bool SetCell(int x, int y);
  void SetIndex(int index);
  std::vector<NaviLink> CopyLinks() const;
};

// VTABLE: vt_01778
class CNavi_Link : private CNavi_Object {
public:
  using CNavi_Object::HasId;
  using CNavi_Object::IsNamed;
  using CNavi_Object::cell;
  using CNavi_Object::id;
  using CNavi_Object::info;

  /* 007C */ CNaviInfo* linkedInfo;
  /* 0080 */ std::pair<int, int> linkedCell;
  /* 0088 */ int depth;
  /* 008C */ std::vector<NaviLink> linkedLinks;

  CNavi_Link& operator=(const CNavi_Link& other);

  bool HasCell(const std::pair<int, int>& cell) const;
  bool IsSameLink(const CNavi_Link& other) const;
  bool NameContains(const std::string& text) const;
  bool NameContains(const char* text) const;
  bool operator<(const CNavi_Link& other) const;
  bool IsFollowedBy(const CNavi_Link& other) const;
  NaviLink GetLinkedLink(int index) const;
  CNaviInfo* GetLinkedInfo() const;
  const char* GetLinkedName() const;
  std::pair<int, int> GetLinkedCell() const;
  void SetDepth(int depth);
  int GetDepth() const;
  std::vector<NaviLink>::iterator LinkedBegin();
  std::vector<NaviLink>::iterator LinkedEnd();
  void AddLinkedLink(const NaviLink& link);
  void ClearLinkedLinks();
  int LinkedLinkCount() const;
  CNavi_Link* FindLinkedLinkTo(int x, int y);
  void EraseLinkedLink(std::vector<NaviLink>::iterator& it);
  CNavi_Link();
  CNavi_Link(int type, int index, const char* name, const char* title, tagPOINT cell, CNaviInfo* info, CNaviInfo* linkedInfo, tagPOINT linkedCell);
  CNavi_Link(int type, const CNavi_Object* object, CNaviInfo* linkedInfo, std::pair<int, int> linkedCell);

  ~CNavi_Link() override;
  int GetId() const override;
  int GetType() const override;
  int GetIndex() const override;
  const char* GetName() const override;
  const char* GetTitle() const override;
  std::pair<int, int> GetCell() const override;
  CNaviInfo* GetInfo() const override;
  bool SetId(int id) override;
  void SetType(int type) override;
  std::vector<NaviLink>::iterator LinksBegin() override;
  std::vector<NaviLink>::iterator LinksEnd() override;
  int LinkCount() const override;
  void AddLink(const NaviLink& link) override;
  void EraseLink(std::vector<NaviLink>::iterator& it) override;
  void ClearLinks() override;
  CNavi_Link* FindLinkAt(std::pair<int, int> target) override;
  CNavi_Link* FindLinkTo(int x, int y) override;
};

// OFFSET: 0x00B8CB90
// FUNCTION: fn_48383
// OFFSET: 0x00B8D8D0
// FUNCTION: fn_19436
__forceinline CNavi_Link::~CNavi_Link() {
  this->type = NAVIGATION_OBJECT_PORTAL;
  this->linkedInfo = nullptr;
  this->linkedLinks.erase(this->linkedLinks.begin(), this->linkedLinks.end());
}

#pragma pack(push, 1)
struct NaviObjectRecord {
  /* 0000 */ int type;
  /* 0004 */ int index;
  /* 0008 */ int cellX;
  /* 000C */ int cellY;
  /* 0010 */ std::int16_t nameLength;
  /* 0012 */ char name[1];
};

struct NaviStringRecord {
  /* 0000 */ std::int16_t length;
};

struct NaviLinkedMapRecord {
  /* 0000 */ int cellX;
  /* 0004 */ int cellY;
  /* 0008 */ std::int16_t nameLength;
};

struct NaviTargetRecord {
  /* 0000 */ int type;
};
#pragma pack(pop)

static_assert(sizeof(NaviObjectRecord) == 0x13);
static_assert(sizeof(NaviStringRecord) == 2);
static_assert(sizeof(NaviLinkedMapRecord) == 0xA);
static_assert(sizeof(NaviTargetRecord) == 4);

CNavi_Object* FindNaviObjectByName(const char* name, const std::vector<CNavi_Object*>& objects);

class CNaviInfo {
public:
  __declspec(noinline) CNaviInfo(int index, const char* name, const char* title, int cellX, int cellY, int type);
  ~CNaviInfo();

  void ClearObjects();

  bool HasName(const std::string& name) const;
  bool IsSameMap(const CNaviInfo& other) const;
  bool HasName(const char* name) const;
  bool NameContains(const std::string& text) const;
  bool NameContains(const char* text) const;
  bool operator<(const CNaviInfo& other) const;
  bool operator>(const CNaviInfo& other) const;
  bool AddNpc(CNavi_Object* npc);
  bool AddMob(CNavi_Object* mob);
  bool AddLink(CNavi_Link* link);
  const char* GetName() const;
  std::size_t GetNameLength() const;
  const char* GetTitle() const;
  bool IsVisited() const;
  void SetVisited(bool visited);
  std::vector<CNavi_Link*>::iterator LinksBegin();
  std::vector<CNavi_Link*>::iterator LinksEnd();
  int GetCellY() const;
  int GetIndex() const;
  int GetCellX() const;
  CNavi_Link* FindLink(unsigned int key, bool byId);
  CNavi_Link* FindLink(const CNavi_Link* link);
  CNavi_Link* FindLinkAt(int cellX, int cellY);
  CNavi_Object* FindNpc(unsigned int key, bool byId);
  CNavi_Object* FindNpc(const CNavi_Object* npc);
  CNavi_Object* FindNpcByName(const char* name);
  CNavi_Object* FindNpcAt(int cellX, int cellY);
  std::vector<CNavi_Object*>::iterator NpcsBegin();
  std::vector<CNavi_Object*>::iterator NpcsEnd();
  CNavi_Object* FindMobByName(const char* name);
  CNavi_Object* FindMobByTitle(std::string title);
  std::vector<CNavi_Object*>* Npcs();
  int LinkCount() const;
  int MobCount() const;
  int NpcCount() const;
  CNavi_Link* FindMatchingLink(CNavi_Link link);
  int GetType() const;
  std::vector<CNavi_Link*>* Links();
  CNavi_Object* FindMob(unsigned int key, bool byId);
  CNavi_Object* FindMob(const CNavi_Object* mob);
  std::vector<CNavi_Object*>::iterator MobsBegin();
  std::vector<CNavi_Object*>::iterator MobsEnd();
  std::vector<CNavi_Object*>* Mobs();
  void SortLinks();
  void SortMobs();
  void SortNpcs();
  CNavi_Object* FindMobByIndex(int index);
  bool IsSearchable(const char* name) const;
  void CollectTargets(int type, std::vector<NavigationTarget>& out);
  void CollectMobsInRange(int minimum, int maximum, std::vector<NavigationTarget>& out);
  void CollectMobsByTitle(std::string title, std::vector<NavigationTarget>& out);
  void Search(int type, const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out);
  void SearchMap(const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out);
  void SearchMobs(const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out);
  void SearchNpcs(const std::vector<std::string>& keywords, std::vector<NavigationTarget>& out);

  /* 0000 */ int index;
  /* 0004 */ int type;
  /* 0008 */ std::string name;
  /* 0020 */ std::string title;
  /* 0038 */ int cellX;
  /* 003C */ int cellY;
  /* 0040 */ bool visited;
  /* 0044 */ std::vector<CNavi_Object*> npcs;
  /* 0050 */ std::vector<CNavi_Object*> mobs;
  /* 005C */ std::vector<CNavi_Link*> links;
};

struct NavigationTargetLook {
  /* 0000 */ int job;
  /* 0004 */ int sex;
  /* 0008 */ int bodyPalette;
  /* 000C */ int head;
  /* 0010 */ int headPalette;
  /* 0014 */ int accessory0;
  /* 0018 */ int accessory1;
  /* 001C */ int accessory2;
  /* 0020 */ int robe;

  ~NavigationTargetLook();
};

struct NavigationTarget {
  NavigationTarget() {
    this->type = NAVIGATION_TARGET_NONE;
    this->object = nullptr;
    this->cell.first = -1;
    this->cell.second = -1;
  }
  NavigationTarget(int type, void* object);

  // INLINED
  NavigationTarget(int type, void* object, int x, int y, std::string name) {
    this->type = type;
    this->object = object;
    this->cell.first = x;
    this->cell.second = y;
    this->name = name;
  }

  // OFFSET: 0x00B92A00
  // FUNCTION: fn_19553
  NavigationTarget(const NavigationTarget& other) = default;
  // OFFSET: 0x00B93050
  // FUNCTION: fn_19560
  NavigationTarget& operator=(const NavigationTarget& other) = default;

  ~NavigationTarget();

  bool operator>(const NavigationTarget& other) const;
  bool operator<(const NavigationTarget& other) const;

  /* 0000 */ int type;
  /* 0004 */ void* object;
  /* 0008 */ std::pair<int, int> cell;
  /* 0010 */ std::string name;
};

// OFFSET: 0x005C2C10
// FUNCTION: fn_03544
inline NavigationTarget::~NavigationTarget() {
  this->type = NAVIGATION_TARGET_NONE;
  this->object = nullptr;
  this->cell.first = -1;
  this->cell.second = -1;
  this->name.clear();
}

class CNaviData {
public:
  __declspec(noinline) CNaviData();
  ~CNaviData();

  bool SetDestination(CNaviInfo* info, int cellX, int cellY);
  CNaviInfo* GetInfo();
  std::pair<int, int> GetCell();
  void Clear();
  void ClearAll();
  void ClearVisited();
  CNaviInfo* GetDestination(unsigned int index) const;
  __declspec(noinline) bool AddDestination(CNaviInfo* info);
  __declspec(noinline) bool AddObject(CNavi_Link* link);
  CNavi_Link* FindLinkByName(const char* name);
  CNavi_Link* FindLink(unsigned int key, bool byId);
  CNavi_Object* FindObject(int id, unsigned short kinds);
  int FindMapRoute(std::vector<CNavi_Link*>* route, bool direct, bool allowGates, bool includeObjects, bool allowWarps, int side);
  bool IsLinkBlocked(CNavi_Link* link, bool allowGates, bool allowWarps, int side);
  bool SelectFinalEntry(int index, int* best, bool direct);
  int FindRoute(std::vector<CNavi_Link*>* route, bool direct, bool allowGates, bool includeObjects, bool allowWarps, int side);
  __declspec(noinline) void ResetLinkDepths();
  int AddObjectEntries();
  __declspec(noinline) bool CollectLinksTo(CNaviInfo* target, std::vector<CNavi_Link*>* out);
  bool Search(std::string query, int type, std::vector<NavigationTarget>& out);
  int ParseSearchKind(std::vector<std::string>& tokens);
  CNavi_Object* FindMobByTitle(std::string title);
  int DestinationCount() const;
  int ObjectCount() const;

  /* 0000 */ std::vector<CNaviInfo*> destinations;
  /* 000C */ std::vector<CNavi_Link*> objects;
  /* 0018 */ CNaviInfo* info;
  /* 001C */ int cellX = 0;
  /* 0020 */ int cellY = 0;
  /* 0024 */ int range;
  /* 0028 */ std::vector<NaviDataEntry> entries;
  /* 0034 */ std::vector<NaviLink> startLinks;
  /* 0040 */ std::vector<NaviLink> endLinks;
};

class CNavigationManager {
public:
  CNavigationManager();
  ~CNavigationManager();

  NavigationTarget GetCurrentTarget() const;
  std::string GetCurrentTargetName() const;
  NavigationTarget GetSavedTarget() const;
  CNaviInfo* GetDestinationInfo();
  std::pair<int, int> GetDestinationCell();
  void ClearData();
  bool IsCurrentTarget(const char* name) const;
  int GetCurrentTargetType() const;
  bool IsRouteView() const;
  bool IsMapPreview() const;
  bool IsObjectPreview() const;
  bool IsInsideArea(int left, int bottom, int right, int top, int x, int y) const;
  void MeasureLinks(int x, int y, const std::vector<CNavi_Link*>& links, std::vector<NaviLink>& out) const;
  CNaviInfo* GetTargetMap(const NavigationTarget& target) const;
  int GetTargetFlag(const NavigationTarget& target) const;
  std::string TrimNameSuffix(std::string name) const;
  int SaveCurrentTarget();
  CNaviInfo* FindObject(const char* name) const;
  std::pair<int, int> GetMapCell(const char* name) const;
  bool SetSavedDestination(std::pair<int, int> cell);
  std::string SelectedNodeText();
  std::string SubDestinationText();
  std::string DestinationText();
  std::string DestinationTitle();
  float FitToSquare(int* offsetX, int* offsetY, int width, int height, float size) const;
  void LoadSettings();
  void SaveSettings();
  int StateCount() const;
  int NodeCount() const;
  void SetViewIcon(int icon);
  bool SetViewMode(int mode);
  bool SearchNavigation(std::string name, int type, bool flag);
  bool StartNavigation(std::string name, int type, unsigned char mode, bool flag, int x, int y, int id);
  void BuildGridLabels();
  bool LoadScript(LuaScript* script);
  bool BuildRoute(int startX, int startY, int destX, int destY, bool collectCells);
  void RequestPrivateAirship(std::string mapName, int itemId);
  bool SavedTargetText(char* out, int size);
  int RequestRoute(std::pair<int, int> cell);
  std::pair<int, int> MapCellToView(CNaviInfo* info, int cellX, int cellY, float size) const;
  NaviCell* MapCellToView(NaviCell* out, const char* mapName, int cellX, int cellY, float size);
  std::string RouteText();
  __declspec(noinline) void ShowRouteResult(int result, int mode);
  void ShowSearchNotice();
  __declspec(noinline) void Reset(bool clearAll);
  __declspec(noinline) void ClearRouteNodes();
  void ClearNodePaths();
  void BuildNodePaths();
  void BuildSingleNodePaths();
  CNaviInfo* GetLinkedPlayerInfo();
  bool CollectStartLinks();
  __declspec(noinline) bool UpdateGround();
  bool PlayerCell(int* column, int* row);
  bool LoadStates(std::vector<char> packet);
  bool AddState(const std::vector<std::string>& tokens);
  bool ParseFlags(const char* text, bool* first, bool* second, bool* third);
  NaviCell ParseCell(const char* text);
  std::vector<char> WriteLink(CNavi_Link* link);
  std::vector<char> WriteTarget(NavigationTarget target);
  std::vector<char> WriteObject(CNavi_Object* object);
  std::vector<unsigned char> WriteReplayState();
  std::vector<char> WriteStates();
  CNavi_Link* ReadObject(const char* record);
  NavigationTarget ReadTarget(const char* data, int size);
  __declspec(noinline) CNavi_Object* ReadTargetObject(const char* record);
  bool GetMobInfo(
    std::string title, std::string* name, std::string* sprite, int* cellX, int* cellYByte1, int* element, int* elementLevel, int* cellYByte0, int* type
  );
  void ClearSavedTarget();
  void ClearCurrentObject();
  void ClearStates();
  void ClearNodes();
  void RefreshSearch();
  bool UpdateSearchResults();
  int FindNodePath(unsigned int index);
  void SelectNodePath(std::string name);
  int GetSelectedPathState(int index) const;
  int GetRouteResult() const;
  NavigationTarget GetState(int index) const;
  std::string StateMapName(int index, int* distance);
  bool GetRouteFlag() const;
  int GetSelectedNode() const;
  CNavi_Link* GetNode(int index) const;
  CNavi_Link* GetSelectedLink() const;
  void ResetCurrentTarget();
  int AddWrappedRouteLines(int kind, std::pair<int, int> position, const char* text);
  bool SelectState(int index);
  bool SelectNodeState();
  bool SetDestinationMap(std::string mapName, int x, int y);
  int RecordRoute(std::string name, int type, unsigned char mode, bool flag, int x, int y, int id);
  int RecordDestination(std::string name, int x, int y);
  bool LoadTargetPreview();
  bool BuildRouteLinesFor(NavigationTarget target, int x, int y, int size);
  bool CollectReachableLinks(std::string mapName, int x, int y, std::vector<NaviLink>& links);
  bool BuildTargetRouteLines();
  bool RouteToSavedTarget(std::pair<int, int> cell);
  void SetRouteOptions(unsigned char mode);
  NavigationTarget ChooseTarget(int nodeIndex);
  bool SelectTarget(int nodeIndex);
  void CancelRoute();
  void DrawRoute(const float* matrix);
  void DrawLocationMarker(const float* matrix, int x, int y, std::uint32_t color);
  void CheckArrival(int cellX, int cellY);
  bool SelectRouteFrom(CNaviInfo* info, std::pair<int, int> cell);
  int RouteFromPlayer();
  bool IsPlayerAtTarget(std::pair<int, int> cell);
  int Navigate(std::pair<int, int> cell);
  int LoadReplayState(const std::vector<unsigned char>& data);
  void ResumeRoute();

  /* 0000 */ CNaviData data;
  /* 004C */ CPathFinder pathFinder;
  /* 10F0 */ std::vector<NavigationTarget> states;
  /* 10FC */ NavigationTarget currentTarget;
  /* 1124 */ NavigationTarget savedTarget;
  /* 114C */ int routeResult;
  /* 1150 */ std::vector<CNavi_Link*> nodes;
  /* 115C */ bool routeFlag;
  /* 1160 */ int selectedNode;
  /* 1164 */ MovementRouteInterpolation movementRoute;
  /* 117C */ bool drawRoute;
  /* 1180 */ std::string labels[8];
  /* 1240 */ GroundGeometry* ground;
  /* 1244 */ CNaviInfo* playerMapInfo;
  /* 1248 */ bool hideWindow;
  /* 124C */ int savedCellX;
  /* 1250 */ int savedCellY;
  /* 1254 */ bool expandedMap;
  /* 1258 */ int viewMode;
  /* 125C */ int displayMode;
  /* 1260 */ int searchType;
  /* 1264 */ std::string searchText;
  /* 127C */ bool allowGates;
  /* 127D */ bool includeObjects;
  /* 127E */ bool allowWarps;
  /* 1280 */ int routeSide;
  /* 1284 */ int previewType;
  /* 1288 */ CTexture* previewTexture;
  /* 128C */ std::pair<int, int> previewCell;
  /* 1294 */ std::vector<NaviCell> cells;
  /* 12A0 */ CActRes* previewAction;
  /* 12A4 */ CSprRes* previewSprite;
  /* 12A8 */ std::vector<NaviRouteLine> routeLines;
  /* 12B4 */ bool drawDestination;
  /* 12B8 */ std::vector<std::vector<int>> nodePaths;
  /* 12C4 */ int selectedPath;
  /* 12C8 */ int selectedPathNode;
  /* 12CC */ std::string destinationTitle;
  /* 12E4 */ std::string destinationText;
  /* 12FC */ std::string routeText;
  /* 1314 */ std::string selectedNodeText;
  /* 132C */ std::string subDestinationText;
  /* 1344 */ int viewIcon;
};

extern CNavigationManager g_navigationManager;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CNavi_Link) == 0x98);
static_assert(offsetof(CNavi_Link, linkedInfo) == 0x7C);
static_assert(offsetof(CNavi_Link, depth) == 0x88);
static_assert(offsetof(CNaviInfo, visited) == 0x40);
static_assert(offsetof(NaviDataEntry, cost) == 0x08);
static_assert(offsetof(CNavi_Link, linkedLinks) == 0x8C);
static_assert(sizeof(NaviCell) == 0x08);
static_assert(offsetof(NaviObjectRecord, name) == 0x12);
static_assert(sizeof(NaviDataEntry) == 0x0C);
static_assert(sizeof(NaviRouteLine) == 0x2C);
static_assert(offsetof(NaviRouteLine, text) == 0x0C);
static_assert(sizeof(NavigationTarget) == 0x28);
static_assert(offsetof(NavigationTarget, object) == 0x04);
static_assert(offsetof(NavigationTarget, name) == 0x10);
static_assert(sizeof(CNavi_Object) == 0x7C);
static_assert(offsetof(CNavi_Object, id) == 0x04);
static_assert(offsetof(CNavi_Object, name) == 0x10);
static_assert(offsetof(CNavi_Object, title) == 0x28);
static_assert(offsetof(CNavi_Object, info) == 0x40);
static_assert(offsetof(CNavi_Object, cell) == 0x44);
static_assert(offsetof(CNavi_Object, links) == 0x4C);
static_assert(sizeof(CNaviInfo) == 0x68);
static_assert(offsetof(CNaviInfo, name) == 0x08);
static_assert(offsetof(CNaviInfo, title) == 0x20);
static_assert(offsetof(CNaviInfo, cellX) == 0x38);
static_assert(offsetof(CNaviInfo, npcs) == 0x44);
static_assert(offsetof(CNaviInfo, links) == 0x5C);
static_assert(sizeof(CNaviData) == 0x4C);
static_assert(offsetof(CNaviData, info) == 0x18);
static_assert(offsetof(CNaviData, cellX) == 0x1C);
static_assert(offsetof(CNaviData, range) == 0x24);
static_assert(offsetof(CNaviData, entries) == 0x28);
static_assert(offsetof(CNaviData, startLinks) == 0x34);
static_assert(offsetof(CNaviData, endLinks) == 0x40);
static_assert(offsetof(CNavigationManager, pathFinder) == 0x004C);
static_assert(offsetof(CNavigationManager, states) == 0x10F0);
static_assert(offsetof(CNavigationManager, currentTarget) == 0x10FC);
static_assert(offsetof(CNavigationManager, savedTarget) == 0x1124);
static_assert(offsetof(CNavigationManager, routeResult) == 0x114C);
static_assert(offsetof(CNavigationManager, nodes) == 0x1150);
static_assert(offsetof(CNavigationManager, routeFlag) == 0x115C);
static_assert(offsetof(CNavigationManager, selectedNode) == 0x1160);
static_assert(offsetof(CNavigationManager, movementRoute) == 0x1164);
static_assert(offsetof(CNavigationManager, drawRoute) == 0x117C);
static_assert(offsetof(CNavigationManager, labels) == 0x1180);
static_assert(offsetof(CNavigationManager, ground) == 0x1240);
static_assert(offsetof(CNavigationManager, playerMapInfo) == 0x1244);
static_assert(offsetof(CNavigationManager, hideWindow) == 0x1248);
static_assert(offsetof(CNavigationManager, viewMode) == 0x1258);
static_assert(offsetof(CNavigationManager, searchType) == 0x1260);
static_assert(offsetof(CNavigationManager, searchText) == 0x1264);
static_assert(offsetof(CNavigationManager, allowGates) == 0x127C);
static_assert(offsetof(CNavigationManager, routeSide) == 0x1280);
static_assert(offsetof(CNavigationManager, previewTexture) == 0x1288);
static_assert(offsetof(CNavigationManager, cells) == 0x1294);
static_assert(offsetof(CNavigationManager, previewAction) == 0x12A0);
static_assert(offsetof(CNavigationManager, routeLines) == 0x12A8);
static_assert(offsetof(CNavigationManager, drawDestination) == 0x12B4);
static_assert(offsetof(CNavigationManager, nodePaths) == 0x12B8);
static_assert(offsetof(CNavigationManager, selectedPath) == 0x12C4);
static_assert(offsetof(CNavigationManager, destinationTitle) == 0x12CC);
static_assert(offsetof(CNavigationManager, destinationText) == 0x12E4);
static_assert(offsetof(CNavigationManager, routeText) == 0x12FC);
static_assert(offsetof(CNavigationManager, selectedNodeText) == 0x1314);
static_assert(offsetof(CNavigationManager, subDestinationText) == 0x132C);
static_assert(offsetof(CNavigationManager, viewIcon) == 0x1344);
static_assert(sizeof(CNavigationManager) == 0x1348);
#endif

#endif
