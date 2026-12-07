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
