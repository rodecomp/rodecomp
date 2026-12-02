#include "Client/Mode/ModeMessage.h"
#include "Contents/World/WorldViewData.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Script/LuaScript.h"
#include "UI/Navigation/UIRoMapWnd.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdio>
#include <cstring>

// INLINED
static bool AreaContains(int left, int top, int right, int bottom, int x, int y) {
  return left < x && right > x && top < y && bottom > y;
}

// INLINED
static CWorldViewMap* MapAt(const CWorldViewWorld* world, unsigned int mapIndex) {
  return world->maps[mapIndex];
}

// OFFSET: 0x00612DF0
// FUNCTION: fn_46304
__forceinline CWorldViewMap::CWorldViewMap(int mapId, WorldViewArea bounds, const char* mapName, const char* mapDisplayName) {
  if (mapName) {
    this->name = mapName;
  }
  if (mapDisplayName) {
    this->displayName = mapDisplayName;
  }
  this->id = mapId;
  this->area = bounds;
}

// OFFSET: 0x00612F10
// FUNCTION: fn_46305
CWorldViewMap::CWorldViewMap() {
  this->id = 0;
}

// OFFSET: 0x00613490
// FUNCTION: fn_46306
CWorldViewMap::~CWorldViewMap() {
  for (std::vector<CWorldViewField*>::iterator it = this->fields.begin(); it != this->fields.end(); ++it) {
    delete *it;
  }
  this->fields.clear();
}

// OFFSET: 0x00613A00
// FUNCTION: fn_46307
void CWorldViewMap::ClearFields() {
  for (auto it = this->fields.begin(); it != this->fields.end(); ++it) {
    delete *it;
  }
  this->fields.clear();
}

// OFFSET: 0x00613C60
// FUNCTION: fn_46308
CWorldViewField* CWorldViewMap::FieldAt(int x, int y) {
  for (auto it = this->fields.begin(); it != this->fields.end(); ++it) {
    CWorldViewField* field = *it;
    if (AreaContains(field->left, field->top, field->right, field->bottom, x, y)) {
      return field;
    }
  }
  return nullptr;
}

// OFFSET: 0x00613EB0
// FUNCTION: fn_46309
__forceinline bool CWorldViewMap::Contains(int x, int y) const {
  return AreaContains(this->left, this->top, this->right, this->bottom, x, y);
}

// OFFSET: 0x00612D50
// FUNCTION: fn_46316
CWorldViewWorld::CWorldViewWorld() = default;

// OFFSET: 0x00612C70
// FUNCTION: fn_04345
__declspec(noinline) CWorldViewWorld::CWorldViewWorld(const char* name, const char* imageName) {
  this->name = name;
  this->imageName = imageName;
}

// OFFSET: 0x00612FD0
// FUNCTION: fn_46314
CWorldViewField::CWorldViewField(WorldViewArea bounds, const std::string& mapName, const std::string& field, const std::string& text)
    : area(bounds), name(mapName), fieldName(field), description(text) {
}

// OFFSET: 0x00613180
// FUNCTION: fn_46315
CWorldViewField::CWorldViewField() = default;

// OFFSET: 0x00613050
// FUNCTION: fn_04346
__declspec(noinline) CWorldViewField::CWorldViewField(WorldViewArea area, const char* name, const char* fieldName, const char* description) {
  this->area = area;
  if (name) {
    this->name = name;
  }
  if (fieldName) {
    this->fieldName = fieldName;
  }
  if (description) {
    this->description = description;
  }
}

// OFFSET: 0x006138F0
// FUNCTION: fn_46317
__forceinline void CWorldViewWorld::ClearMaps() {
  for (std::vector<CWorldViewMap*>::iterator it = this->maps.begin(); it != this->maps.end(); ++it) {
    delete *it;
  }
  this->maps.clear();
}

// OFFSET: 0x00613360
// FUNCTION: fn_04349
__declspec(noinline) CWorldViewWorld::~CWorldViewWorld() {
  this->ClearMaps();
}

// OFFSET: 0x006135C0
// FUNCTION: fn_04350
void CWorldViewWorld::AddField(int mapId, const char* name, CWorldViewField* field) {
  CWorldViewMap* map = nullptr;
  for (std::vector<CWorldViewMap*>::iterator it = this->maps.begin(); it != this->maps.end(); ++it) {
    if (mapId == (*it)->id) {
      map = *it;
      break;
    }
  }

  if (!map) {
    map = new CWorldViewMap(mapId, field->area, name, name);
    this->maps.push_back(map);
  }

  if (map->left > field->left) {
    map->left = field->left;
  }
  if (map->top > field->top) {
    map->top = field->top;
  }
  if (map->right < field->right) {
    map->right = field->right;
  }
  if (map->bottom < field->bottom) {
    map->bottom = field->bottom;
  }
  map->fields.push_back(field);
}

// OFFSET: 0x006137B0
// FUNCTION: fn_04351
__declspec(noinline) bool CWorldViewWorld::LoadTexture() {
  std::string path = "유저인터페이스\\";
  path += this->imageName;
  this->texture = g_texMgr.Load(path.c_str(), 0, true, true, false);
  return this->texture != nullptr;
}

// OFFSET: 0x00613D20
// FUNCTION: fn_46318
CWorldViewMap* CWorldViewWorld::FindMapAt(unsigned int& mapIndex, int x, int y) const {
  const unsigned int count = this->maps.size();
  CWorldViewMap* const* maps = this->maps.data();
  for (unsigned int index = 0; index < count; ++index) {
    const CWorldViewMap* map = maps[index];
    if (map->id < 100 && !map->fields.empty()) {
      const CWorldViewField* first = map->fields.front();
      if (AreaContains(first->left, first->top, first->right, first->bottom, x, y)) {
        mapIndex = index;
        return this->maps[index];
      }
    } else if (map->Contains(x, y)) {
      mapIndex = index;
      return this->maps[index];
    }
  }
  return nullptr;
}

// OFFSET: 0x00613AB0
// FUNCTION: fn_04352
CWorldViewField* CWorldViewWorld::FieldAt(unsigned int& mapIndex, int x, int y) {
  const unsigned int count = this->maps.size();
  for (unsigned int index = 0; index < count; ++index) {
    bool hit;
    if (this->maps[index]->id < 100 && !this->maps[index]->fields.empty()) {
      const CWorldViewField* first = this->maps[index]->fields.front();
      hit = AreaContains(first->left, first->top, first->right, first->bottom, x, y);
    } else {
      hit = AreaContains(this->maps[index]->left, this->maps[index]->top, this->maps[index]->right, this->maps[index]->bottom, x, y);
    }

    if (hit) {
      mapIndex = index;
      CWorldViewMap* found = this->maps[index];
      if (!found) {
        return nullptr;
      }
      for (std::vector<CWorldViewField*>::iterator it = found->fields.begin(); it != found->fields.end(); ++it) {
        CWorldViewField* field = *it;
        if (AreaContains(field->left, field->top, field->right, field->bottom, x, y)) {
          return field;
        }
      }
      return nullptr;
    }
  }

  return nullptr;
}

// OFFSET: 0x00613B80
// FUNCTION: fn_04353
__declspec(noinline) CWorldViewField* CWorldViewWorld::FindField(unsigned int& mapIndex, const char* name) {
  for (unsigned int index = 0; index < this->maps.size(); ++index) {
    CWorldViewMap* map = this->maps[index];
    for (std::vector<CWorldViewField*>::iterator it = map->fields.begin(); it != map->fields.end(); ++it) {
      CWorldViewField* field = *it;
      if (std::strcmp(field->name.c_str(), name) == 0) {
        if (field) {
          mapIndex = index;
          return field;
        }
        break;
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00613C30
// FUNCTION: fn_04354
__declspec(noinline) CWorldViewField* CWorldViewWorld::FindField(const char* name) {
  for (std::vector<CWorldViewMap*>::iterator it = this->maps.begin(); it != this->maps.end(); ++it) {
    if (CWorldViewField* field = (*it)->FindField(name)) {
      return field;
    }
  }

  return nullptr;
}

// OFFSET: 0x00613CB0
// FUNCTION: fn_04355
__declspec(noinline) CWorldViewField* CWorldViewMap::FindField(const char* name) {
  for (std::vector<CWorldViewField*>::iterator it = this->fields.begin(); it != this->fields.end(); ++it) {
    CWorldViewField* field = *it;
    if (std::strcmp(field->name.c_str(), name) == 0) {
      return field;
    }
  }

  return nullptr;
}

// OFFSET: 0x00613DD0
// FUNCTION: fn_04356
__declspec(noinline) CWorldViewMap* CWorldViewWorld::FindMap(int id) {
  for (std::vector<CWorldViewMap*>::iterator it = this->maps.begin(); it != this->maps.end(); ++it) {
    if (id == (*it)->id) {
      return *it;
    }
  }

  return nullptr;
}

// OFFSET: 0x00613E00
// FUNCTION: fn_04357
CWorldViewMap* CWorldViewWorld::MapAt(unsigned int& mapIndex, int x, int y) {
  for (unsigned int index = 0; index < this->maps.size(); ++index) {
    if (this->maps[index]->id < 100) {
      if (this->maps[index]->fields.empty()) {
        if (this->maps[index]->Contains(x, y)) {
          mapIndex = index;
          return this->maps[index];
        }
      } else {
        const CWorldViewField* first = this->maps[index]->fields.front();
        if (AreaContains(first->left, first->top, first->right, first->bottom, x, y)) {
          mapIndex = index;
          return this->maps[index];
        }
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00613F10
// FUNCTION: fn_04358
__declspec(noinline) void CWorldViewWorld::Draw(int, int x, int y, int width, int height) {
  {
    std::string path = "유저인터페이스\\";
    path += this->imageName;
    this->texture = g_texMgr.Load(path.c_str(), 0, true, true, false);
  }
  this->texture->Stretch(x, y, width, height);
}

// OFFSET: 0x006145E0
// FUNCTION: fn_04367
CWorldViewMgr::CWorldViewMgr() {
  this->screenScale = 0;
  this->dungeonColor = 0;
  this->dungeonOverlayColor = 0;
  this->dungeonFontColor = 0xFFFFFFFF;
  this->dungeonFontOutline = 0xFF000000;
  this->dungeonSelectColor = 0xFFFFFFFF;
  this->dungeonSelectTextColor = 0xFFFFFFFF;
  this->mobLevelColor = 0xFFFFFFFF;
  this->mobLevelOutline = 0xFF000000;
  this->mobColor = 0xFFFFFFFF;
  this->mobOutline = 0xFF000000;
  this->boxLineColor = 0x282828;

  const std::string base = "유저인터페이스\\worldview_interface\\wv_Sreach";
  for (int index = 0; index < 16; ++index) {
    this->searchColors[index] = 0xEEFFFFFF;
    this->searchImages[index] = base + "NoImage.bmp";
  }

  this->searchImages[0] = base + "Map.bmp";
  this->searchImages[1] = base + "Mob1.bmp";
  this->searchImages[2] = base + "Mob2.bmp";
  this->searchImages[3] = base + "Mob3.bmp";
  this->searchImages[4] = base + "Mob4.bmp";
  this->searchImages[5] = base + "Mob5.bmp";
  this->searchImages[10] = base + "Npc.bmp";
  this->searchImages[11] = base + "Npc_Mob1.bmp";
  this->searchImages[12] = base + "Npc_Mob2.bmp";
  this->searchImages[13] = base + "Npc_Mob3.bmp";
  this->searchImages[14] = base + "Npc_Mob4.bmp";
  this->searchImages[15] = base + "Npc_Mob5.bmp";

  this->runColor = 0;
  this->runFontColor = 0xFF000000;
  for (int index = 0; index < 4; ++index) {
    this->dungeonFontSize[index] = 10;
    this->mobLevelFont[index] = 10;
    this->mobFont[index] = 10;
    this->runFont[index] = 10;
  }
}

// OFFSET: 0x006152E0
// FUNCTION: fn_46320
CWorldViewMgr::~CWorldViewMgr() {
  this->ClearMarks();
  this->ClearLevels();
  this->ResetSelection();
  for (auto it = this->worlds.begin(); it != this->worlds.end(); ++it) {
    delete *it;
  }
  this->worlds.clear();
}

// OFFSET: 0x00617880
// FUNCTION: fn_46323
__forceinline void CWorldViewMgr::ScaleArea(int* area, int topOffset, int textureWidth, int textureHeight) {
  if (!area) {
    return;
  }

  const float scaleX = static_cast<float>(g_renderer->viewport.width) / static_cast<float>(textureWidth);
  const float scaleY = static_cast<float>(g_renderer->viewport.height - topOffset) / static_cast<float>(textureHeight);
  area[0] = static_cast<int>(static_cast<float>(area[0]) * scaleX + 0.5);
  area[1] = static_cast<int>(static_cast<float>(area[1]) * scaleY + 0.5) + topOffset;
  area[2] = static_cast<int>(static_cast<float>(area[2]) * scaleX + 0.5);
  area[3] = static_cast<int>(static_cast<float>(area[3]) * scaleY + 0.5) + topOffset;
}

// OFFSET: 0x006166E0
// FUNCTION: fn_04374
bool CWorldViewMgr::ScaleToScreen() {
  for (std::vector<CWorldViewWorld*>::iterator it = this->worlds.begin(); it != this->worlds.end(); ++it) {
    if (!(*it)->texture) {
      continue;
    }

    const int textureWidth = (*it)->texture->Width();
    const int textureHeight = (*it)->texture->Height();
    const auto mapEnd = (*it)->maps.end();
    for (auto mapIt = (*it)->maps.begin(); mapIt != mapEnd; ++mapIt) {
      this->ScaleArea(&(*mapIt)->left, 17, textureWidth, textureHeight);
      const auto fieldEnd = (*mapIt)->fields.end();
      for (auto fieldIt = (*mapIt)->fields.begin(); fieldIt != fieldEnd; ++fieldIt) {
        this->ScaleArea(&(*fieldIt)->left, 17, textureWidth, textureHeight);
      }
    }
  }

  return true;
}

// OFFSET: 0x006172A0
// FUNCTION: fn_46725
void CWorldViewMgr::UpdateScreenScale() {
  const int width = g_renderer->viewport.width;
  if (width > 640) {
    if (width <= 800) {
      this->screenScale = 1;
    } else {
      this->screenScale = (width > 1024) + 2;
    }
  }
}

// OFFSET: 0x006168F0
// FUNCTION: fn_04375
void CWorldViewMgr::LoadTextures() {
  this->UpdateScreenScale();

  for (std::vector<CWorldViewWorld*>::iterator it = this->worlds.begin(); it != this->worlds.end(); ++it) {
    (*it)->LoadTexture();
  }

  if (g_session.mapPositionsScaled == 0) {
    g_session.mapPositionsScaled = this->ScaleToScreen();
    g_session.ScaleMapPositions();
  }
}

// OFFSET: 0x00616970
// FUNCTION: fn_04376
unsigned int CWorldViewMgr::FindWorld(int mapId) {
  std::string name;
  std::string* volatile namePtr = &name;
  if (mapId == -1) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (!mode) {
      return 0;
    }
    const std::string modeName(reinterpret_cast<const char*>(mode->SendMsg(MM_QUERYRSWNAME, 0, 0, 0, 0)));
    name = modeName;
  }

  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    if (this->worlds[index]->FindField(namePtr->c_str())) {
      return index;
    }
  }

  return 0;
}

// OFFSET: 0x00616C20
// FUNCTION: fn_04377
__declspec(noinline) void CWorldViewMgr::ResetSelection() {
  this->selection.worldIndex = 0;
  this->selection.mapIndex = 0;
  this->selection.name.clear();
  this->selection.left = 0;
  this->selection.top = 0;
  this->selection.right = 0;
  this->selection.bottom = 0;
  this->selection.relatedNames.clear();
}

// OFFSET: 0x00616CC0
// FUNCTION: fn_04378
bool CWorldViewMgr::SelectField(const char* name) {
  this->ResetSelection();
  if (!name) {
    return false;
  }

  unsigned int mapIndex = static_cast<unsigned int>(-1);
  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    CWorldViewField* field = this->worlds[index]->FindField(mapIndex, name);
    if (field && MapAt(this->worlds[index], mapIndex)->id >= 100) {
      this->selection.mapIndex = mapIndex;
      this->selection.worldIndex = index;
      this->selection.name = field->name;
      this->selection.area = field->area;
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00616D80
// FUNCTION: fn_04379
void CWorldViewMgr::Draw(int unused, int x, int y, int width, int height) {
  if (this->currentWorld < 0) {
    this->currentWorld = 0;
  }

  const unsigned int count = this->worlds.size();
  if (count <= static_cast<unsigned int>(this->currentWorld)) {
    this->currentWorld = count - 1;
  }

  this->worlds[this->currentWorld]->Draw(unused, x, y, width, height);
}

// OFFSET: 0x00617090
// FUNCTION: fn_46321
WorldViewRecord* CWorldViewMgr::FindMark(const char* name) {
  const std::string key(name);
  for (std::vector<WorldViewRecord>::iterator it = this->marks.begin(); it != this->marks.end(); ++it) {
    if (it->name == key) {
      return &*it;
    }
  }

  return nullptr;
}

// OFFSET: 0x00616DD0
// FUNCTION: fn_04380
bool CWorldViewMgr::AddMark(const char* name) {
  if (!name) {
    return false;
  }

  if (this->FindMark(name)) {
    return true;
  }

  unsigned int mapIndex = static_cast<unsigned int>(-1);
  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    CWorldViewField* field = this->worlds[index]->FindField(mapIndex, name);
    if (field && MapAt(this->worlds[index], mapIndex)->id >= 100) {
      WorldViewRecord mark;
      mark.worldIndex = index;
      mark.mapIndex = mapIndex;
      mark.level = 0;
      mark.name = field->name;
      mark.area = field->area;
      this->marks.push_back(mark);
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00617070
// FUNCTION: fn_04381
void CWorldViewMgr::ClearMarks() {
  this->marks.clear();
}

// OFFSET: 0x006171D0
// FUNCTION: fn_04382
WorldViewRecord* CWorldViewMgr::MarkAt(unsigned int index, bool currentWorldOnly) {
  if (static_cast<int>(index) < 0 || this->marks.size() <= index) {
    return nullptr;
  }

  if (currentWorldOnly && this->marks[index].worldIndex != this->currentWorld) {
    return nullptr;
  }

  return &this->marks[index];
}

// OFFSET: 0x00617220
// FUNCTION: fn_04383
int* CWorldViewMgr::MarkAreaAt(unsigned int index, bool currentWorldOnly) {
  if (static_cast<int>(index) < 0 || this->marks.size() <= index) {
    return nullptr;
  }

  if (currentWorldOnly && this->marks[index].worldIndex != this->currentWorld) {
    return nullptr;
  }

  return &this->marks[index].left;
}

// OFFSET: 0x00617270
// FUNCTION: fn_04384
int CWorldViewMgr::MarkCount() {
  return static_cast<int>(this->marks.size());
}

// OFFSET: 0x00617290
// FUNCTION: fn_04385
int CWorldViewMgr::SelectCurrentWorld() {
  return this->currentWorld = this->FindWorld(-1);
}

// OFFSET: 0x006175F0
// FUNCTION: fn_46322
WorldViewRecord* CWorldViewMgr::FindLevel(const char* name) {
  const std::string key(name);
  for (std::vector<WorldViewRecord>::iterator it = this->levels.begin(); it != this->levels.end(); ++it) {
    if (it->name == key) {
      return &*it;
    }
  }

  return nullptr;
}

// OFFSET: 0x006172E0
// FUNCTION: fn_04386
bool CWorldViewMgr::AddLevel(const char* name, int level) {
  if (!name) {
    return false;
  }

  if (WorldViewRecord* found = this->FindLevel(name)) {
    if (level != 0) {
      const int current = found->level;
      if (level == 10000) {
        if (current < 10000) {
          found->level = current + 10000;
        }
      } else if (current >= 10000) {
        if (level > current - 10000) {
          found->level = level + 10000;
        }
      } else if (level > current) {
        found->level = level;
      }
    }
    return true;
  }

  unsigned int mapIndex = static_cast<unsigned int>(-1);
  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    CWorldViewField* field = this->worlds[index]->FindField(mapIndex, name);
    if (field && MapAt(this->worlds[index], mapIndex)->id >= 100) {
      WorldViewRecord record;
      record.worldIndex = index;
      record.mapIndex = mapIndex;
      record.name = field->name;
      record.area = field->area;
      record.level = level;
      this->levels.push_back(record);
      return true;
    }
  }

  return false;
}

// OFFSET: 0x006175D0
// FUNCTION: fn_04387
void CWorldViewMgr::ClearLevels() {
  this->levels.clear();
}

// OFFSET: 0x00617730
// FUNCTION: fn_04388
int* CWorldViewMgr::LevelAreaAt(int& kind, unsigned int index, bool currentWorldOnly) {
  if (static_cast<int>(index) >= 0 && this->levels.size() > index && (!currentWorldOnly || this->levels[index].worldIndex == this->currentWorld)) {
    int base = 10;
    int value = this->levels[index].level;
    if (value < 10000) {
      base = kind;
    }
    value %= 10000;

    if (value > 99) {
      kind = base + 5;
      return &this->levels[index].left;
    }
    if (value >= 50) {
      kind = base + 4;
      return &this->levels[index].left;
    }
    if (value >= 20 && value < 50) {
      kind = base + 3;
      return &this->levels[index].left;
    }
    if (value >= 5 && value < 20) {
      kind = base + 2;
      return &this->levels[index].left;
    }
    kind = base + (value >= 1 && value < 5 ? 1 : 0);
    return &this->levels[index].left;
  }

  return nullptr;
}

// OFFSET: 0x00617860
// FUNCTION: fn_04389
int CWorldViewMgr::LevelCount() {
  return static_cast<int>(this->levels.size());
}

// OFFSET: 0x00617940
// FUNCTION: fn_04390
CWorldViewWorld* CWorldViewMgr::CurrentWorld() {
  return this->worlds[this->currentWorld];
}

// OFFSET: 0x00617950
// FUNCTION: fn_04391
bool CWorldViewMgr::IsMapDisplayNameTranslated(const char* mapName) {
  const std::string placeholder = LookupMessage(MSI_NOWHERE);
  const std::string displayName = g_session.GetMapDisplayName(mapName);
  const char* translated = displayName.c_str();
  const char* untranslated = placeholder.c_str();
  return placeholder.size() != displayName.size() || std::memcmp(untranslated, translated, placeholder.size()) != 0;
}

// OFFSET: 0x00615450
// FUNCTION: fn_04373
void CWorldViewMgr::Load(LuaScript& script) {
  if (!script.Load("Lua Files\\worldviewdata\\worldviewdata_Language", true, false) ||
      !script.Load("Lua Files\\worldviewdata\\worldviewdata_list", true, false) ||
      !script.Load("Lua Files\\worldviewdata\\worldviewdata_table", true, false) ||
      !script.Load("Lua Files\\worldviewdata\\worldviewdata_f", true, false) ||
      !script.Load("Lua Files\\worldviewdata\\worldviewdata_Info", true, false)) {
    return;
  }

  // STRING: st_01115
  static constexpr char mapQuery[] = "querymaptable_load";
  // STRING: st_01117
  static constexpr char fieldQuery[] = "queryfieldtable_load";
  int mapId = -1;
  WorldViewArea area = {};
  const char* mapName;
  const char* fieldName;
  const char* description;
  for (int worldIndex = 1; worldIndex < 400; ++worldIndex) {
    const char* imageName = nullptr;
    const char* fieldTable = nullptr;
    const char* mapTable = nullptr;
    const char* worldName = nullptr;
    if (!script.Call("queryWorld_List", "d>ssss", worldIndex, &worldName, &mapTable, &fieldTable, &imageName)) {
      char error[260] = {};
      std::sprintf(error, "queryWorld_List // Line %d 읽기 실패", worldIndex);
      MessageBoxA(hWnd, error, "Error", 0);
      break;
    }
    if (!worldName) {
      break;
    }

    CWorldViewWorld* world = new CWorldViewWorld(worldName, imageName);
    this->worlds.push_back(world);
    if (mapTable) {
      const std::string tableName(mapTable);
      if (!tableName.empty()) {
        for (int index = 1; index < 400; ++index) {
          description = nullptr;
          fieldName = nullptr;
          mapName = nullptr;
          mapId = -1;
          area.bottom = -1;
          area.right = -1;
          area.top = -1;
          area.left = -1;
          if (!script.Call(std::string(mapQuery, sizeof(mapQuery) - 1), "sd>dsddddss", mapTable, index, &mapId, &mapName,
                           &area.left, &area.top, &area.right, &area.bottom, &fieldName, &description)) {
            char error[260] = {};
            std::sprintf(error, "querymaptable_load // %s Line %d 읽기 실패", mapTable, worldIndex);
            MessageBoxA(hWnd, error, "Error", 0);
            break;
          }
          if (!mapName) {
            break;
          }
          if (this->IsMapDisplayNameTranslated(mapName)) {
            CWorldViewField* field = new CWorldViewField(area, mapName, fieldName, description);
            world->AddField(mapId, mapName, field);
          }
        }
      }
    }

    if (fieldTable) {
      const std::string tableName(fieldTable);
      if (!tableName.empty()) {
        for (int index = 1; index < 400; ++index) {
          description = nullptr;
          mapName = nullptr;
          mapId = -1;
          area.bottom = -1;
          area.right = -1;
          area.top = -1;
          area.left = -1;
          if (!script.Call(std::string(fieldQuery, sizeof(fieldQuery) - 1), "sd>dddddss", fieldTable, index, &mapId,
                           &area.left, &area.top, &area.right, &area.bottom, &mapName, &description)) {
            char error[260] = {};
            std::sprintf(error, "queryfieldtable_load // %s Line %d 읽기 실패", fieldTable, worldIndex);
            MessageBoxA(hWnd, error, "Error", 0);
            break;
          }
          if (!mapName) {
            break;
          }
          if (CWorldViewMap* map = world->FindMap(mapId)) {
            map->displayName = description;
            map->name = mapName;
            map->area = area;
          }
        }
      }
    }
  }

  int red = 0;
  int green = 0;
  int blue = 0;
  int fourth = 0;
  int fifth = 0;
  int sixth = 0;
  int alpha = 0;
  if (script.Call(std::string("Get_Worldview_info_Dungeon",
                              "Get_Worldview_info_Dungeon" + sizeof("Get_Worldview_info_Dungeon") - 1),
                  ">dddd", &red, &green, &blue, &this->dungeonOverlayColor)) {
    const std::uint32_t opacity = g_worldViewMgr.dungeonOverlayColor << 24;
    this->dungeonColor = opacity + RGB(blue, green, red);
    this->dungeonOverlayColor = opacity + 0xFFFFFF;
  }
  if (script.Call(std::string("Get_Worldview_info_Dungeon_FontColor",
                              "Get_Worldview_info_Dungeon_FontColor" + sizeof("Get_Worldview_info_Dungeon_FontColor") - 1),
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->dungeonFontColor = RGB(red, green, blue);
    this->dungeonFontOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call(std::string("Get_Worldview_info_Dungeon_FontSize",
                              "Get_Worldview_info_Dungeon_FontSize" + sizeof("Get_Worldview_info_Dungeon_FontSize") - 1),
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->dungeonFontSize[0] = red;
    this->dungeonFontSize[1] = green;
    this->dungeonFontSize[2] = blue;
    this->dungeonFontSize[3] = fourth;
  }
  if (script.Call(std::string("Get_Worldview_info_Dungeon_SelectColor",
                              "Get_Worldview_info_Dungeon_SelectColor" + sizeof("Get_Worldview_info_Dungeon_SelectColor") - 1),
                  ">ddd", &red, &green, &blue)) {
    this->dungeonSelectTextColor = RGB(red, green, blue);
    this->dungeonSelectColor = RGB(blue, green, red);
  }
  if (script.Call(std::string("Get_Worldview_info_Mob_Color",
                              "Get_Worldview_info_Mob_Color" + sizeof("Get_Worldview_info_Mob_Color") - 1),
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->mobColor = RGB(red, green, blue);
    this->mobOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call(std::string("Get_Worldview_info_Mob_font",
                              "Get_Worldview_info_Mob_font" + sizeof("Get_Worldview_info_Mob_font") - 1),
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->mobFont[0] = red;
    this->mobFont[1] = green;
    this->mobFont[2] = blue;
    this->mobFont[3] = fourth;
  }
  if (script.Call(std::string("Get_Worldview_info_MobLv_Color",
                              "Get_Worldview_info_MobLv_Color" + sizeof("Get_Worldview_info_MobLv_Color") - 1),
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->mobLevelColor = RGB(red, green, blue);
    this->mobLevelOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call(std::string("Get_Worldview_info_MobLv_font",
                              "Get_Worldview_info_MobLv_font" + sizeof("Get_Worldview_info_MobLv_font") - 1),
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->mobLevelFont[0] = red;
    this->mobLevelFont[1] = green;
    this->mobLevelFont[2] = blue;
    this->mobLevelFont[3] = fourth;
  }
  if (script.Call(std::string("Get_Worldview_info_BoxLine_Color",
                              "Get_Worldview_info_BoxLine_Color" + sizeof("Get_Worldview_info_BoxLine_Color") - 1),
                  ">ddd", &red, &green, &blue)) {
    this->boxLineColor = RGB(blue, green, red);
  }
  if (script.Call(std::string("Get_Worldview_info_Sreach_Alpha",
                              "Get_Worldview_info_Sreach_Alpha" + sizeof("Get_Worldview_info_Sreach_Alpha") - 1),
                  ">ddddddd", &red, &green, &blue, &fourth, &fifth, &sixth, &alpha)) {
    this->searchColors[0] = static_cast<std::uint32_t>(red) << 24;
    this->searchColors[1] = static_cast<std::uint32_t>(green) << 24;
    this->searchColors[2] = static_cast<std::uint32_t>(blue) << 24;
    this->searchColors[3] = static_cast<std::uint32_t>(fourth) << 24;
    this->searchColors[4] = static_cast<std::uint32_t>(fifth) << 24;
    this->searchColors[5] = static_cast<std::uint32_t>(sixth) << 24;
    this->searchColors[10] = static_cast<std::uint32_t>(alpha) << 24;
    std::uint32_t* searchColor = this->searchColors;
    for (int index = 0; index < 16; ++index, ++searchColor) {
      if (script.Call(std::string("Get_Worldview_info_Sreach_Color",
                                  "Get_Worldview_info_Sreach_Color" + sizeof("Get_Worldview_info_Sreach_Color") - 1),
                      "d>ddd", index, &red, &green, &blue)) {
        *searchColor += RGB(blue, green, red);
      }
    }
    this->searchColors[11] = this->searchColors[1];
    this->searchColors[12] = this->searchColors[2];
    this->searchColors[13] = this->searchColors[3];
    this->searchColors[14] = this->searchColors[4];
    this->searchColors[15] = this->searchColors[5];
  }
  if (script.Call(std::string("Get_Worldview_info_Run",
                              "Get_Worldview_info_Run" + sizeof("Get_Worldview_info_Run") - 1),
                  ">dddd", &red, &green, &blue, &alpha)) {
    this->runColor = (static_cast<std::uint32_t>(alpha) << 24) + RGB(blue, green, red);
  }
  if (script.Call(std::string("Get_Worldview_info_Run_fontColor",
                              "Get_Worldview_info_Run_fontColor" + sizeof("Get_Worldview_info_Run_fontColor") - 1),
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->runFontColor = RGB(red, green, blue);
    this->runFontOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call(std::string("Get_Worldview_info_Run_font",
                              "Get_Worldview_info_Run_font" + sizeof("Get_Worldview_info_Run_font") - 1),
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->runFont[0] = red;
    this->runFont[1] = green;
    this->runFont[2] = blue;
    this->runFont[3] = fourth;
  }
  if (script.Call(std::string("Get_Worldview_info_SelectBox_Color",
                              "Get_Worldview_info_SelectBox_Color" + sizeof("Get_Worldview_info_SelectBox_Color") - 1),
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->selectBoxColor = (static_cast<std::uint32_t>(fourth) << 24) + RGB(blue, green, red);
  }
}
