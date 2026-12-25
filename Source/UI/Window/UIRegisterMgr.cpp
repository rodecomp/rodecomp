#include "File/File.h"
#include "Render/Renderer.h"
#include "Script/LuaScript.h"
#include "UI/Window/FrameSkin.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Utility/Text/Base64.h"
#include "Utility/Threading/NSyncObject.h"

#include <cstdio>
#include <format>
#include <functional>
#include <map>
#include <string>
#include <windows.h>

// GLOBAL: gl_25174
const char* g_uiInfoTempPath = "savedata\\UIInfo.temp";

// GLOBAL: gl_25442
const char* g_uiInfoPath = "savedata\\UIInfo.lua";

// GLOBAL: gl_25443
const char* g_uiInfoScriptPath = "Lua Files\\OptionInfo\\UIInfo_F";

template <>
// OFFSET: 0x009EB400
// FUNCTION: fn_49417
inline std::map<int, std::function<CUIFrameWnd*()>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x009EB200
// FUNCTION: fn_14549
CUIRegisterMgr::CUIRegisterMgr() {
  InitializeCriticalSection(&this->lock);
}

// OFFSET: 0x009EB560
// FUNCTION: fn_49323
// OFFSET: 0x009EB670
// FUNCTION: fn_14554
CUIRegisterMgr::~CUIRegisterMgr() {
  this->Save();
  DeleteCriticalSection(&this->lock);
}

// OFFSET: 0x009D31F0
// FUNCTION: fn_14029
void CUIRegisterMgr::Register(int key, std::function<CUIFrameWnd*()> factory) {
  this->entries[key] = factory;
}

// OFFSET: 0x009EB770
// FUNCTION: fn_14555
CUIFrameWnd* CUIRegisterMgr::Create(int key) {
  auto entry = this->entries.find(key);
  if (this->entries.end() == entry) {
    return nullptr;
  }

  CUIFrameWnd* window = entry->second();
  window->SetId(key);
  window->Initialize();

  if (window->m_ownsBackgroundColor) {
    auto position = this->windowPositions.find(key);
    if (this->windowPositions.end() != position) {
      const BOOL onScreen = [&] {
        RECT bounds{0, 0, g_renderer->viewport.width - window->geometry.width, g_renderer->viewport.height - window->geometry.height};
        return PtInRect(&bounds, position->second);
      }();
      if (onScreen) {
        window->Move(position->second.x, position->second.y);
      }
    }
  }

  if (window->m_ownsBorderColor) {
    auto size = this->windowSizes.find(key);
    if (this->windowSizes.end() != size) {
      window->Grow(size->second.cx - window->geometry.width, size->second.cy - window->geometry.height);
    }
  }

  if (window->m_resolveSkin) {
    window->RefreshSkinColors();
  }
  return window;
}

// OFFSET: 0x009EB8E0
// FUNCTION: fn_50869
void CUIRegisterMgr::Save() {
  if (this->SaveTemporary()) {
    std::remove(g_uiInfoPath);
    if (std::rename(g_uiInfoTempPath, g_uiInfoPath) != 0) {
      std::remove(g_uiInfoTempPath);
    }
  }
}

// OFFSET: 0x009EB920
// FUNCTION: fn_14556
void CUIRegisterMgr::Load() {
  CFile file;
  if (!file.Open(g_uiInfoPath, 0, false, true)) return;
  std::string data;
  data.resize(file.GetSize(), '\0');
  file.Read(data.data(), file.GetSize());
  file.Close();
  data = Base64Decode(data, false);

  LuaScript script;
  script.Open();
  if (script.Execute(data.c_str(), data.size()) && script.Load(g_uiInfoScriptPath, true, false)) {
    for (const auto& entry : this->entries) {
      bool available = false;
      POINT position;
      position.x = 0;
      position.y = 0;
      script.Call("GetWindowPos", "d>bdd", entry.first, &available, &position.x, &position.y);
      if (available) {
        this->windowPositions[entry.first] = position;
      }

      SIZE size;
      size.cx = 0;
      size.cy = 0;
      script.Call("GetWindowSize", "d>bdd", entry.first, &available, &size.cx, &size.cy);
      if (available) {
        this->windowSizes[entry.first] = size;
      }
    }
  }
  script.Close();
}

// OFFSET: 0x009EBF40
// FUNCTION: fn_14557
bool CUIRegisterMgr::SaveTemporary() {
  std::string data;

  if (this->windowPositions.size() != 0) {
    data += "TblPos = \r\n";
    data += "{\r\n";
    for (const auto& position : this->windowPositions) {
      const int key = position.first;
      data += std::format("\t[ {} ] = {{ x = {}, y = {} }},\r\n", key, position.second.x, position.second.y);
    }
    data += "}\r\n";
  }

  if (this->windowSizes.size() != 0) {
    data += "TblSize = \r\n";
    data += "{\r\n";
    for (const auto& size : this->windowSizes) {
      const int key = size.first;
      data += std::format("\t[ {} ] = {{ w = {}, h = {} }},\r\n", key, size.second.cx, size.second.cy);
    }
    data += "}\r\n";
  }

  bool saved;
  if (data.size() != 0) {
    {
      NSyncObject sync(&this->lock);
      CFile file;
      if (file.Open(g_uiInfoTempPath, 0x1001, false, true)) {
        data = EncodeBase64(data, false);
        file.Write(data.c_str(), data.size());
        file.Close();
      }
    }
    saved = true;
  } else {
    saved = false;
  }
  return saved;
}

// OFFSET: 0x00A970A0
// FUNCTION: fn_17199
bool CUIRegisterMgr::IsRegistered(int key) {
  return this->entries.end() != this->entries.find(key);
}
