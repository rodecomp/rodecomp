#include "Contents/SignBoard/SignBoard.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Resource/World/TerrainResource.h"
#include "Contents/World/World.h"
#include "Network/TextEncoding.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIWindowMgr.h"

#include <cstdlib>
#include <cstring>
#include <mbstring.h>
#include <new>
#include <windows.h>
#include <timeapi.h>

// GLOBAL: gl_24892
CSignBoardMgr* s_signBoardMgr = nullptr;

// OFFSET: 0x0081F800
// FUNCTION: fn_46542
CSignBoardMgr::CSignBoardMgr() : initialized(true) {}

// OFFSET: 0x0081FBD0
// FUNCTION: fn_52002
void CSignBoardMgr::ApplyDefaults(const SignBoardInfo& defaults, SignBoardInfo& info) {
  switch (info.type) {
  case SIGNBOARD_ICON:
    info.type = SIGNBOARD_ICON;
    break;
  case SIGNBOARD_TEXT:
    info.type = SIGNBOARD_TEXT;
    if (info.text == nullptr) {
      info.text = defaults.text;
    }
    if (info.color == nullptr) {
      info.color = defaults.color;
    }
    break;
  case SIGNBOARD_BITMAP:
  default:
    info.type = SIGNBOARD_BITMAP;
    break;
  }

  if (info.image == nullptr) {
    info.image = defaults.image;
  }
}

// OFFSET: 0x0081FC30
// FUNCTION: fn_10244
bool CreateSignBoardMgr() {
  if (s_signBoardMgr == nullptr) {
    s_signBoardMgr = new (std::nothrow) CSignBoardMgr();
    if (s_signBoardMgr != nullptr) {
      if (!s_signBoardMgr->initialized) {
        delete s_signBoardMgr;
        s_signBoardMgr = nullptr;
      } else {
        return true;
      }
    }
  }
  return false;
}

// OFFSET: 0x0081FCF0
// FUNCTION: fn_52004
void CSignBoardMgr::ShrinkEntries() {
  std::vector<SignBoardInfo>(this->m_entries).swap(this->m_entries);
}

// OFFSET: 0x0081FE30
// FUNCTION: fn_10245
void DestroySignBoardMgr() {
  if (s_signBoardMgr != nullptr) {
    delete s_signBoardMgr;
    s_signBoardMgr = nullptr;
  }
}

// OFFSET: 0x0081FE50
// FUNCTION: fn_10246
void __fastcall InitializeSignBoardManager(CSignBoardMgr* manager) {
  manager->LoadList();
  manager->Initialize();
}

// INLINED
static const std::string GetMapName(CGameMode* mode) {
  return std::string(mode->mapName);
}

// OFFSET: 0x0081FE60
// FUNCTION: fn_10247
void CSignBoardMgr::Initialize() {
  std::string mapName;
  if (g_modeMgr.GetGameMode() != nullptr) {
    mapName = GetMapName(g_modeMgr.GetGameMode());
  }
  mapName = mapName.substr(0, mapName.find(".rsw"));

  for (std::vector<SignBoardInfo>::iterator it = this->m_entries.begin(); it != this->m_entries.end(); ++it) {
    std::string entryMap(it->map);
    LowercaseText(entryMap);
    LowercaseText(mapName);
    if (entryMap == mapName) {
      switch (it->type) {
      case SIGNBOARD_BITMAP: {
        C3DCooRendering* object = new C3DCooRendering();
        object->type = it->type;
        object->Create();
        std::string image;
        if (_mbsstr(reinterpret_cast<const unsigned char*>(it->image), reinterpret_cast<const unsigned char*>("유저인터페이스")) == nullptr) {
          image.assign("유저인터페이스\\");
        }
        image += it->image;
        object->SetWindowImage(image);

        vector3d position = {0.0f, 0.0f, 0.0f};
        g_modeMgr.GetGameMode()->CellCenter(it->column, it->row, position.x, position.z);
        position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(position.x, position.z);
        position.y -= static_cast<float>(it->offset);
        object->placement.position = position;
        g_modeMgr.GetGameMode()->scene->objects.push_back(object);
        break;
      }
      case SIGNBOARD_ICON: {
        CIcon* icon = new CIcon();
        vector3d position = {0.0f, 0.0f, 0.0f};
        g_modeMgr.GetGameMode()->CellCenter(it->column, it->row, position.x, position.z);
        position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(position.x, position.z);
        position.y -= static_cast<float>(it->offset);
        icon->placement.position = position;
        icon->Load(std::string(it->image));
        g_modeMgr.GetGameMode()->scene->objects.push_back(icon);
        break;
      }
      case SIGNBOARD_TEXT: {
        C3DCooRendering* object = new C3DCooRendering();
        object->type = it->type;
        object->Create();
        std::string image;
        if (_mbsstr(reinterpret_cast<const unsigned char*>(it->image), reinterpret_cast<const unsigned char*>("유저인터페이스")) == nullptr) {
          image.assign("유저인터페이스\\");
        }
        image += it->image;
        object->SetWindowImage(image);
        object->SetBoard(std::string(it->text), std::string(it->color));

        vector3d position = {0.0f, 0.0f, 0.0f};
        g_modeMgr.GetGameMode()->CellCenter(it->column, it->row, position.x, position.z);
        position.y = g_modeMgr.GetGameMode()->scene->terrain->Height(position.x, position.z);
        position.y -= static_cast<float>(it->offset);
        object->placement.position = position;
        g_modeMgr.GetGameMode()->scene->objects.push_back(object);
        break;
      }
      }
    }
  }
}

// OFFSET: 0x00820BD0
// FUNCTION: fn_10248
void CSignBoardMgr::LoadList() {
  SignBoardInfo defaults;
  g_session.m_hotkeyScript->Call(
    "GetSignBoardListTable", "d>sddddsss", 1, &defaults.map, &defaults.column, &defaults.row, &defaults.offset, &defaults.type, &defaults.image,
    &defaults.text, &defaults.color
  );

  int count = 0;
  g_session.m_hotkeyScript->Call("GetTableSizeForC", "s>d", "SignBoardList", &count);
  for (int index = 2; index < count + 1; ++index) {
    SignBoardInfo info;
    g_session.m_hotkeyScript->Call(
      "GetSignBoardListTable", "d>sddddsss", index, &info.map, &info.column, &info.row, &info.offset, &info.type, &info.image, &info.text,
      &info.color
    );
    this->ApplyDefaults(defaults, info);
    info.offset -= 3;
    this->m_entries.push_back(info);
  }
}

