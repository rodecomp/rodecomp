#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "Resource/ResourceMgr.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/GroupedInteger.h"
#include "Utility/Threading/CSyncObject.h"

#include <timeapi.h>

namespace {

// VTABLE: vt_01619
class myResouceGetErrorMessageOutput {
public:
  /* 0004 */ CRITICAL_SECTION m_lock;
  /* 001C */ std::set<std::string> m_reported;

  // INLINED
  myResouceGetErrorMessageOutput() {
    InitializeCriticalSection(&this->m_lock);
  }
  // OFFSET: 0x00AEE240
  // FUNCTION: fn_52946
  virtual ~myResouceGetErrorMessageOutput() {
  }

  myResouceGetErrorMessageOutput(const myResouceGetErrorMessageOutput&) = delete;
  myResouceGetErrorMessageOutput& operator=(const myResouceGetErrorMessageOutput&) = delete;

  // OFFSET: 0x00AEE310
  // FUNCTION: fn_18171
  void operator()(std::string requested, std::string resolved) {
    const char* extension = ReverseFindChar(resolved.c_str(), '.');
    if (extension && _stricmp(".ebm", extension) == 0) {
      return;
    }

    {
      CSyncObject lock(&this->m_lock);
      const auto entry = this->m_reported.find(resolved);
      if (entry != this->m_reported.end()) {
        return;
      }
      this->m_reported.insert(resolved);
    }

    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("Resource File Loading fail"), 255, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(requested.c_str()), 255, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(resolved.c_str()), 255, 0, 0, 0);
  }
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(myResouceGetErrorMessageOutput) == 0x24);
#endif

}

template <>
// OFFSET: 0x00518FF0
// FUNCTION: fn_49451
inline std::map<std::string, std::string>::_Mybase::~_Tree() noexcept {
  this->_Get_scary()->_Erase_head(this->_Getal());
}

// GLOBAL: gl_24581
unsigned g_resourceReuseDelay = 15000;

// GLOBAL: gl_24582
myResouceGetErrorMessageOutput g_resourceFailures;

// GLOBAL: gl_24718
unsigned char g_lowercaseTable[256] = {
  0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,
  0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33,
  0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D,
  0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67,
  0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81,
  0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B,
  0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5,
  0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
  0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9,
  0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF,
};

// OFFSET: 0x00AF0750
// FUNCTION: fn_52013
char* ResourceMgr::ToLower(char* text) const {
  unsigned char* cursor = reinterpret_cast<unsigned char*>(text);
  while (*cursor) {
    *cursor = g_lowercaseTable[*cursor];
    ++cursor;
  }
  return text;
}

// OFFSET: 0x00AEDA40
// FUNCTION: fn_46491
ResourceMgr::ResourceMgr() {
  this->unknown_004C = 0;
  this->unknown_0050 = 0;
  this->unknown_0054 = 0;
  this->unknown_0058 = 0;
  this->unknown_005C = 0;
  this->unknown_0060 = 0;
  this->unknown_0064 = 0;
  this->unknown_0068 = 0;
  this->unknown_006C = 0;
  this->unknown_0070 = 0;
  this->unknown_0074 = 0;
  this->unknown_0078 = 0;
  this->unknown_007C = 0;
  this->unknown_0080 = 0;
  this->unknown_0084 = 0;
  this->unknown_0088 = 0;
  this->unknown_008C = 0;
  InitializeCriticalSection(&this->m_lock);
}

// OFFSET: 0x00AF1620
// FUNCTION: fn_18209
ResourceMgr& ResourceMgr::Instance() {
  // GLOBAL: gl_24488
  static ResourceMgr g_resourceMgr;
  return g_resourceMgr;
}

// INLINED
void ResourceMgr::ReleaseResources() {
  this->m_transient.clear();
  for (std::size_t type = 0; type < this->m_resources.size(); ++type) {
    auto& resources = this->m_resources[type];
    for (auto entry = resources.begin(); entry != resources.end(); ++entry) {
      entry->second->Unload();
      delete entry->second;
    }

    resources.clear();
  }
}

// OFFSET: 0x00AEE070
// FUNCTION: fn_18169
ResourceMgr::~ResourceMgr() {
  auto releaseResources = [this]() {
    this->m_transient.clear();
    for (std::size_t type = 0; type < this->m_resources.size(); ++type) {
      auto& resources = this->m_resources[type];
      for (auto entry = resources.begin(); entry != resources.end(); ++entry) {
        entry->second->Unload();
        delete entry->second;
      }
      resources.clear();
    }
  };
  releaseResources();
  DeleteCriticalSection(&this->m_lock);
}

// OFFSET: 0x00AF04B0
// FUNCTION: fn_18188
void ResourceMgr::Register(const char* extension, const char* prefix, CRes* prototype) {
  const int type = static_cast<int>(this->m_extensions.size());
  this->m_extensions.insert({extension, type});
  this->m_prototypes.push_back(prototype);
  this->m_prefixes.push_back(prefix);
  this->m_resources.resize(static_cast<std::size_t>(type) + 1);
}

// OFFSET: 0x00AEE5C0
// FUNCTION: fn_51864
const char* ResourceMgr::GetExtension(const char* name) const {
  const char* dot = ReverseFindChar(name, '.');
  return dot ? dot + 1 : nullptr;
}

// OFFSET: 0x00AEE5E0
// FUNCTION: fn_18173
int ResourceMgr::FindType(const char* extension) const {
  if (!extension) {
    return -1;
  }

  const auto entry = this->m_extensions.find(extension);
  if (entry == this->m_extensions.end()) {
    char text[256];
    std::sprintf(text, "ResourceError : %s is Undefined Ext \n", extension);
    return -1;
  }

  return entry->second;
}

// OFFSET: 0x00AEE6B0
// FUNCTION: fn_18174
CRes* ResourceMgr::Find(int type, const char* name) const {
  myGPack::PakName key(name);
  const auto entry = this->m_resources[type].find(&key);
  if (entry != this->m_resources[type].end()) {
    return entry->second;
  }
  return nullptr;
}

// OFFSET: 0x00AEF7D0
// FUNCTION: fn_18181
bool ResourceMgr::Exists(const char* name) {
  if (!name) {
    return false;
  }

  char normalized[260] = "";
  strncpy_s(normalized, sizeof(normalized), name, _TRUNCATE);
  this->ToLower(normalized);
  const char* dot = ReverseFindChar(normalized, '.');
  const int type = this->FindType(dot ? dot + 1 : nullptr);
  if (type < 0) {
    return false;
  }

  const std::string resolved = this->AddResourcePrefix(normalized, this->m_prefixes[type]);
  if (CRes* existing = this->Find(type, resolved.c_str())) {
    existing->lastUse = timeGetTime();
    return true;
  }

  return ResourceExists(resolved.c_str(), 0);
}

// INLINED
__forceinline CRes* ResourceMgr::LoadNamed(const char* name) {
  if (!name) {
    return nullptr;
  }

  std::string resolved;
  {
    CSyncObject lock(&this->m_lock);
    char normalized[260] = "";
    StringFormat(normalized, sizeof(normalized), _TRUNCATE, "%s", name);
    this->ToLower(normalized);
    const char* dot = ReverseFindChar(normalized, '.');
    const int type = this->FindType(dot ? dot + 1 : nullptr);
    if (type < 0) {
      return nullptr;
    }

    resolved = this->AddResourcePrefix(this->Resolve(normalized), this->m_prefixes[type]);
    if (CRes* existing = this->Find(type, resolved.c_str())) {
      existing->lastUse = timeGetTime();
      return existing;
    }

    CRes* resource = this->m_prototypes[type]->Create();
    if (!resource) {
      return nullptr;
    }

    if (resource->Load(resolved.c_str()) == 1) {
      resource->name.Assign(resolved.c_str());
      resource->type = type;
      resource->lastUse = timeGetTime();
      this->m_resources[type].insert({&resource->name, resource});
      if (resource->IsAnimated() == 1) {
        this->m_transient.push_back(resource);
      }

      return resource;
    }

    delete resource;
  }

  if (resolved.find("\\map\\") != std::string::npos) {
    return nullptr;
  }

  g_resourceFailures(name, resolved);
  return nullptr;
}

// OFFSET: 0x00AEE770
// FUNCTION: fn_18175
CRes* ResourceMgr::Load(const char* name) {
  if (!name) {
    return nullptr;
  }

  std::string resolved;
  {
    CSyncObject lock(&this->m_lock);
    char normalized[260] = "";
    StringFormat(normalized, sizeof(normalized), _TRUNCATE, "%s", name);
    this->ToLower(normalized);
    const char* dot = ReverseFindChar(normalized, '.');
    const int type = this->FindType(dot ? dot + 1 : nullptr);
    if (type < 0) {
      return nullptr;
    }

    resolved = this->AddResourcePrefix(this->Resolve(normalized), this->m_prefixes[type]);
    if (CRes* existing = this->Find(type, resolved.c_str())) {
      existing->lastUse = timeGetTime();
      return existing;
    }

    CRes* resource = this->m_prototypes[type]->Create();
    if (!resource) {
      return nullptr;
    }

    if (resource->Load(resolved.c_str()) == 1) {
      resource->name.Assign(resolved.c_str());
      resource->type = type;
      resource->lastUse = timeGetTime();
      this->m_resources[type].insert({&resource->name, resource});
      if (resource->IsAnimated() == 1) {
        this->m_transient.push_back(resource);
      }

      return resource;
    }

    delete resource;
  }

  if (resolved.find("\\map\\", 0, sizeof("\\map\\") - 1) == std::string::npos) {
    g_resourceFailures(name, resolved);
  }

  return nullptr;
}

// OFFSET: 0x00AEECC0
// FUNCTION: fn_18176
CRes* ResourceMgr::Load(std::string name) {
  if (name.empty()) {
    return nullptr;
  }

  return this->LoadNamed(name.c_str());
}

// OFFSET: 0x00AF0780
// FUNCTION: fn_18190
void ResourceMgr::Remove(CRes* resource) {
  auto eraseTransient = [this](CRes* resource) {
    auto entry = std::find(this->m_transient.begin(), this->m_transient.end(), resource);
    if (entry != this->m_transient.end()) {
      this->m_transient.erase(entry);
    }
  };
  eraseTransient(resource);
  const int type = resource->type;
  const auto entry = this->m_resources[type].find(&resource->name);
  entry->second->Unload();
  delete entry->second;
  this->m_resources[type].erase(entry);
}

// INLINED
void ResourceMgr::EraseTransient(CRes* resource) {
  auto entry = std::find(this->m_transient.begin(), this->m_transient.end(), resource);
  if (entry != this->m_transient.end()) {
    this->m_transient.erase(entry);
  }
}

// OFFSET: 0x00AF0680
// FUNCTION: fn_18189
void ResourceMgr::UnloadAll() {
  auto releaseResources = [this]() {
    this->m_transient.clear();
    for (std::size_t type = 0; type < this->m_resources.size(); ++type) {
      auto& resources = this->m_resources[type];
      for (auto entry = resources.begin(); entry != resources.end(); ++entry) {
        entry->second->Unload();
        delete entry->second;
      }
      resources.clear();
    }
  };
  releaseResources();
}

// OFFSET: 0x00AF0840
// FUNCTION: fn_52064
void ResourceMgr::Clear() {
  auto releaseResources = [this]() {
    this->m_transient.clear();
    for (std::size_t type = 0; type < this->m_resources.size(); ++type) {
      auto& resources = this->m_resources[type];
      for (auto entry = resources.begin(); entry != resources.end(); ++entry) {
        entry->second->Unload();
        delete entry->second;
      }
      resources.clear();
    }
  };
  releaseResources();
}

// OFFSET: 0x00AF0A10
// FUNCTION: fn_18192
void ResourceMgr::ClearUnused(const char* extension) {
  auto eraseTransient = [this](CRes* resource) {
    auto entry = std::find(this->m_transient.begin(), this->m_transient.end(), resource);
    if (entry != this->m_transient.end()) {
      this->m_transient.erase(entry);
    }
  };
  const int type = this->FindType(extension);
  if (type < 0) {
    return;
  }

  auto& resources = this->m_resources[type];

  for (auto entry = resources.begin(); entry != resources.end();) {
    CRes* resource = entry->second;
    if (resource->references == 0) {
      auto eraseTransient = [this](CRes* resource) {
    auto entry = std::find(this->m_transient.begin(), this->m_transient.end(), resource);
    if (entry != this->m_transient.end()) {
      this->m_transient.erase(entry);
    }
  };
  eraseTransient(resource);
      entry->second->Unload();
      delete entry->second;
      entry = resources.erase(entry);
    } else {
      ++entry;
    }
  }
}

// OFFSET: 0x00AF0AE0
// FUNCTION: fn_18193
void ResourceMgr::ClearUnused() {
  timeGetTime();
  for (std::size_t type = 0; type < this->m_resources.size(); ++type) {
    auto& resources = this->m_resources[type];
    for (auto entry = resources.begin(); entry != resources.end();) {
      CRes* resource = entry->second;
      if (resource->references == 0) {
        auto eraseTransient = [this](CRes* resource) {
    auto entry = std::find(this->m_transient.begin(), this->m_transient.end(), resource);
    if (entry != this->m_transient.end()) {
      this->m_transient.erase(entry);
    }
  };
  eraseTransient(resource);
        entry->second->Unload();
        delete entry->second;
        entry = resources.erase(entry);
      } else {
        ++entry;
      }
    }
  }
}

// OFFSET: 0x00AEFD40
// FUNCTION: fn_51866
void ResourceMgr::MissingFile(const char* name) {
  char text[260] = {};
  sprintf_s(text, sizeof(text), "ResourceError : Can't find file %s\n", name);
  ShowErrorDialog(text, 0);
}

// OFFSET: 0x00AEFDE0
// FUNCTION: fn_51867
void ResourceMgr::WriteNames(const char* path) const {
  std::FILE* file = std::fopen(path, "wt");
  if (!file) {
    return;
  }

  for (auto resources = this->m_resources.begin(); resources != this->m_resources.end(); ++resources) {
    for (auto entry = resources->begin(); entry != resources->end(); ++entry) {
      std::fprintf(file, "%s\n", entry->second->name.m_name);
    }
  }

  std::fclose(file);
}

// OFFSET: 0x00AF0910
// FUNCTION: fn_18191
void ResourceMgr::ClearExpired() {
  const unsigned threshold = timeGetTime() - g_resourceReuseDelay;
  for (std::size_t type = 0; type < this->m_resources.size(); ++type) {
    auto& resources = this->m_resources[type];
    for (auto entry = resources.begin(); entry != resources.end();) {
      CRes* resource = entry->second;

      if (resource->references != 0 || resource->lastUse >= threshold) {
        ++entry;
        continue;
      }

      auto eraseTransient = [this](CRes* resource) {
    auto entry = std::find(this->m_transient.begin(), this->m_transient.end(), resource);
    if (entry != this->m_transient.end()) {
      this->m_transient.erase(entry);
    }
  };
  eraseTransient(resource);
      entry->second->Unload();
      delete entry->second;
      entry = resources.erase(entry);
    }
  }
}

// OFFSET: 0x00AEF500
// FUNCTION: fn_18180
const char* ResourceMgr::Resolve(const char* name) const {
  auto entry = this->m_aliases.find(name);
  if (entry == this->m_aliases.end()) {
    std::string key(name);
    const std::size_t marker = key.rfind("@");
    if (marker != std::string::npos && marker >= 4) {
      key.erase(marker - 4, 3);
      entry = this->m_aliases.find(key);
      if (entry != this->m_aliases.end()) {
        name = entry->second.c_str();
      }
    }

    return name;
  }

  return entry->second.c_str();
}

// OFFSET: 0x00AEFE50
// FUNCTION: fn_18187
void ResourceMgr::LoadAliases(int) {
  this->m_aliases.clear();
  CFile file;
  if (!file.Open("ResNameTable.txt", 0, true, false)) {
    return;
  }

  const std::uint32_t bytes = file.GetSize();
  auto* contents = new char[bytes + 1];
  file.Read(contents, bytes);
  contents[bytes] = '\0';
  file.Close();

  const char* token = contents;
  std::string name;
  std::string replacement;
  name.clear();
  replacement.clear();
  for (int index = 0; index < static_cast<int>(bytes); ++index) {
    if (contents[index] == '\n' || contents[index] == '\r') {
      contents[index] = '\0';
      token = contents + index + 1;
    } else if (contents[index] == '#') {
      contents[index] = '\0';
      if (name.empty()) {
        name = token;
      } else {
        replacement = token;
        this->m_aliases.insert({name, replacement});
        name.clear();
        replacement.clear();
      }
      token = contents + index + 1;
    }
  }

  if (contents) {
    delete[] contents;
  }
}

// OFFSET: 0x005C27E0
// FUNCTION: fn_03535
UIListBox_NaviSearch::UIListBox_NaviSearch() : UIListBox() {
}

// OFFSET: 0x005C2860
// FUNCTION: fn_03536
UINavigationRuideWnd::UINavigationRuideWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x005C28C0
// FUNCTION: fn_03537
UINavigationV4Wnd::UINavigationV4Wnd() : UIFrameWnd(0) {
  this->noticeUntil = 0;
  this->moveButton = nullptr;
  this->animationDuration = 2000;
}

// OFFSET: 0x005C2960
// FUNCTION: fn_03538
UINavigationroadiconWnd::UINavigationroadiconWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x005C2C90
// FUNCTION: fn_49379
// OFFSET: 0x005C2F40
// FUNCTION: fn_03547
UIListBox_NaviSearch::~UIListBox_NaviSearch() {
}

// OFFSET: 0x005C2CF0
// FUNCTION: fn_49380
// OFFSET: 0x005C2FC0
// FUNCTION: fn_03548
UINavigationRuideWnd::~UINavigationRuideWnd() {
  this->routeList->Clear();
}

// OFFSET: 0x005C2D60
// FUNCTION: fn_49381
// OFFSET: 0x005C3040
// FUNCTION: fn_03549
UINavigationV4Wnd::~UINavigationV4Wnd() {
}

// OFFSET: 0x005C2DC0
// FUNCTION: fn_49382
// OFFSET: 0x005C30C0
// FUNCTION: fn_03550
UINavigationroadiconWnd::~UINavigationroadiconWnd() {
}

// OFFSET: 0x005C31C0
// FUNCTION: fn_51880
void UIListBox_NaviSearch::AddIconLine(int icon, const char* text) {
  this->icons.push_back(icon);
  this->AddLine(text);
  this->Invalidate();
}

// OFFSET: 0x005C3230
// FUNCTION: fn_51955
bool UINavigationV4Wnd::IsMouseOver() {
  const int x = g_mouse.x;
  const int y = g_mouse.y;
  if (x >= this->geometry.x && x < this->geometry.x + this->geometry.width && y >= this->geometry.y && y < this->geometry.y + this->geometry.height) {
    return true;
  }
  return false;
}

// OFFSET: 0x005C3340
// FUNCTION: fn_03554
void UIListBox_NaviSearch::Clear() {
  UIListBox::Clear();
  this->icons.clear();
}

// OFFSET: 0x005C6F20
// FUNCTION: fn_03593
void UIListBox_NaviSearch::OnLBtnDblClk(int, int) {
}

// OFFSET: 0x005C6F40
// FUNCTION: fn_03595
void UIListBox_NaviSearch::OnLBtnDown(int x, int y) {
  this->selected = this->LineAt(x, y);
  if (this->selected != -1) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->selected, 0, 0);
  }

  this->Invalidate();
}

// OFFSET: 0x005C7360
// FUNCTION: fn_03614
void UIListBox_NaviSearch::OnWheel(int value) {
  if (this->verticalOverflow != 0) {
    if (value < 0) {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, 6, 0, 0, 0);
    } else {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, -6, 0, 0, 0);
    }
  }
}

// OFFSET: 0x005C3360
// FUNCTION: fn_03555
bool UINavigationV4Wnd::ClearRouteFiles() {
  for (auto it = this->routeFiles.begin(); it != this->routeFiles.end(); ++it) {
    it->clear();
  }

  this->routeFiles.clear();
  return true;
}

// OFFSET: 0x005C33E0
// FUNCTION: fn_03557
void UINavigationV4Wnd::DrawMapTexture(int x, int y, int size) {
  if (g_navigationManager.previewTexture) {
    this->FillRegion(x, y, size, size, 0);
    const float scale = static_cast<float>(size) / static_cast<float>(g_navigationManager.previewTexture->Width());
    this->geometry.surface->DrawScaledSurface(
      x, y, size, size, g_navigationManager.previewTexture, g_navigationManager.previewTexture->Width(), g_navigationManager.previewTexture->Height(), scale,
      scale, 0xFFFFFFFFu, false, 0, 0, 0, 0
    );
  }
}

// OFFSET: 0x005C4370
// FUNCTION: fn_48903
bool UINavigationV4Wnd::DrawPlayerMarker(int x, int y, float size) {
  int column = 0;
  int row = 0;
  if (g_navigationManager.PlayerCell(&column, &row)) {
    NaviCell view;
    g_navigationManager.MapCellToView(&view, g_session.m_navigationPlayerMap, column, row, size);
    this->DrawBitmap(
      view.x + x - 9, view.y + y - 17,
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\ico_location.bmp"))), true
    );
    return true;
  }
  return false;
}

// OFFSET: 0x005C45D0
// FUNCTION: fn_03568
bool UINavigationV4Wnd::IsMinimizeChecked() const {
  return this->minimizeCheck->geometry.state != CHECKBOX_UNCHECKED;
}

// OFFSET: 0x005C45E0
// FUNCTION: fn_51882
int UINavigationroadiconWnd::SlotX(int slot) {
  if (slot >= 1 && slot <= 8) {
    const int column = slot > 4 ? slot - 4 : slot;
    return column * 36 - 26;
  }
  return 0;
}

// OFFSET: 0x005C4610
// FUNCTION: fn_51883
int UINavigationroadiconWnd::SlotY(int slot) {
  return slot < 5 ? 24 : 60;
}

// OFFSET: 0x005C4690
// FUNCTION: fn_03575
void UINavigationV4Wnd::LayoutMapPage() {
  this->minimizedCloseButton->Move(-1000, -1000);
  this->maximizeButton->Move(-1000, -1000);
  this->helpButton->Move((this->geometry.width - 42), 3);
  this->closeButton->Move((this->geometry.width - 14), 3);
  this->minimizeButton->Move((this->geometry.width - 28), 3);
  this->searchType->Move(29, 21);
  this->searchEdit->Move(94, 21);
  this->searchButton->Move(207, 21);
  this->dataButton->Move(236, 21);
  this->backButton->Move(4, 21);
  this->roadIconButton->Move(237, 317);
  this->minimizeCheck->Move(9, 321);
  this->roadListButton->Move(203, 317);
  this->summaryLabel->Move(-1000, -1000);
  this->roadList->Move(-1000, -1000);
  this->searchList->Move(-1000, -1000);
  this->filterCheck->Move(-1000, -1000);
  this->shareButton->Move(-1000, -1000);
  this->findButton->Move(-1000, -1000);
  this->moveButton->Move(-1000, -1000);
  this->Invalidate();
}

// OFFSET: 0x005C4AE0
// FUNCTION: fn_03577
void UINavigationV4Wnd::LayoutSearchPage() {
  this->minimizedCloseButton->Move(-1000, -1000);
  this->maximizeButton->Move(-1000, -1000);
  this->helpButton->Move((this->geometry.width - 42), 3);
  this->closeButton->Move((this->geometry.width - 14), 3);
  this->minimizeButton->Move((this->geometry.width - 28), 3);
  this->searchType->Move(29, 21);
  this->searchEdit->Move(94, 21);
  this->searchButton->Move(207, 21);
  this->dataButton->Move(236, 21);
  this->backButton->Move(4, 21);
  this->roadIconButton->Move(237, 317);
  this->minimizeCheck->Move(9, 321);
  this->roadListButton->Move(203, 317);
  this->summaryLabel->Move(20, 48);
  this->roadList->Move(1, 70);
  this->searchList->Move(139, 166);
  this->filterCheck->Move(146, 247);
  this->shareButton->Move(145, 263);
  this->findButton->Move(207, 263);
  this->moveButton->Move(145, 288);
  this->Invalidate();
}

// OFFSET: 0x005CA060
// FUNCTION: fn_03639
void UINavigationV4Wnd::StoreInfo() {
  NavigationWindowInfo* info = this->info;
  if (!info) {
    return;
  }

  info->width = this->geometry.width;
  this->info->height = this->geometry.height;
  const int margin = !this->info->expanded ? 228 : 272;
  const int maximumX = g_renderer->viewport.width - margin;
  if (maximumX < this->geometry.x) {
    this->geometry.x = maximumX;
  }

  if (this->geometry.x < 0) {
    this->geometry.x = 0;
  }

  this->info->x = this->geometry.x;
  const int maximumY = g_renderer->viewport.height - 338;
  if (maximumY < this->geometry.y) {
    this->geometry.y = maximumY;
  }

  if (this->geometry.y < 0) {
    this->geometry.y = 0;
  }

  this->info->y = this->geometry.y;
}

// OFFSET: 0x005C7140
// FUNCTION: fn_03597
void UINavigationroadiconWnd::OnLBtnUp(int x, int y) {
  const int slot = this->SlotAt(x, y);
  if (slot >= 1 && slot <= 8) {
    if (g_windowMgr.navigationWnd) {
      g_windowMgr.navigationWnd->SendMsg(nullptr, UM_SETCURITEM, slot, 0, 0, 0);
    }

    const int column = slot > 4 ? slot - 4 : slot;
    this->icon->Move(slot >= 1 && slot <= 8 ? column * 36 - 26 : 0, slot < 5 ? 24 : 60);
  }

  this->Invalidate();
  UIFrameWnd::OnLBtnUp(x, y);
}

// OFFSET: 0x005C3270
// FUNCTION: fn_49012
int UINavigationroadiconWnd::SlotAt(int x, int y) {
  if (y >= 25 && y <= 55) {
    if (x >= 11 && x <= 41) {
      return 1;
    }
    if (x >= 47 && x <= 77) {
      return 2;
    }
    if (x >= 83 && x <= 113) {
      return 3;
    }
    if (x >= 119 && x <= 149) {
      return 4;
    }
  }

  if (y >= 63 && y <= 91) {
    if (x >= 11 && x <= 41) {
      return 5;
    }
    if (x >= 47 && x <= 77) {
      return 6;
    }
    if (x >= 83 && x <= 113) {
      return 7;
    }
    if (x >= 119 && x <= 149) {
      return 8;
    }
  }

  return -1;
}

// OFFSET: 0x005C6CC0
// FUNCTION: fn_03590
void UIPrivateAirplaneWnd::Paint() {
  this->DrawBitmap(
    0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\private_airplane\\bg_pay.bmp"))), false
  );
  this->DrawTextAt(19, 4, LookupMessage(MSI_PRIVATE_AIRPLANE_PAYMENT), 0, 0, 12, 0xffffff, 0, 0);
  this->DrawTextAt(18, 3, LookupMessage(MSI_PRIVATE_AIRPLANE_PAYMENT), 0, 0, 12, 0, 0, 0);

  if (this->m_text.size() == 0) {
    return;
  }

  this->DrawBitmap(
    7, 86, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\private_airplane\\ico_notic.bmp"))), true
  );

  std::list<std::string> lines;
  this->WrapText(this->m_text, &lines, 164, 0, 12, 0);

  std::list<std::string>::iterator it = lines.begin();
  if (it == lines.end()) {
    return;
  }
  int offset = 0;
  for (; it != lines.end(); ++it, offset += 12) {
    this->DrawTextAt(
      26, static_cast<int>((32 - lines.size() * 12) * 0.5 + 78.0 + offset), it->c_str(), 0, 0, 12, 0x3512b5, 0, 0
    );
  }
}

// OFFSET: 0x005C72A0
// FUNCTION: fn_03604
void UINavigationV4Wnd::OnProcess() {
  if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_SHARE_MAP) {
    this->Invalidate();
  }
}

// OFFSET: 0x005C72C0
// FUNCTION: fn_03605
void UIPrivateAirplaneWnd::OnProcess() {
}

// OFFSET: 0x005C4C80
// FUNCTION: fn_03579
void UIListBox_NaviSearch::OnCreate(int width, int height) {
  this->verticalBar = new UIScrollBar_Navi();
  this->verticalBar->Configure(width - 7, 0, SCROLLBAR_VERTICAL, height);
  this->AddChild(this->verticalBar);

  this->horizontalBar = new UIScrollBar();
  this->horizontalBar->Configure(0, height - 13, SCROLLBAR_HORIZONTAL, width - 13);
  this->AddChild(this->horizontalBar);
}

// OFFSET: 0x005C7AD0
// FUNCTION: fn_03622
void UIListBox_NaviSearch::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->verticalBar->Resize(12, height);
  this->verticalBar->Move((width - 13), 0);
  this->horizontalBar->Resize((width - 13), 12);
  this->horizontalBar->Move(0, (height - 13));
  this->UpdateScrollBar();
}

// OFFSET: 0x005C6090
// FUNCTION: fn_03586
void UIListBox_NaviSearch::Paint() {
  if (this->transparent != 0) {
    this->ClearSurface(0xFFFF00FFu);
    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface((this->backgroundRed & 255) | ((this->backgroundGreen & 255) << 8) | ((this->backgroundBlue & 255) << 16));
  }

  this->FillRegion(this->geometry.width - 1, 0, 1, this->geometry.height, 0xEBDEDE);

  const int first = this->topLine;
  const int limit = this->geometry.height / this->lineHeight - this->bottomMargin + first;
  const int end = static_cast<int>(std::min(static_cast<unsigned>(limit), this->lines.size()));
  std::uint32_t color = 0;

  for (int index = first; index < end; ++index) {
    const int row = index - first;
    if (index == this->selected) {
      this->FillRegion(0, row * this->lineHeight, this->geometry.width, this->lineHeight - 1, this->selectionColor);
    }

    int x = 3 - this->horizontalOffset;
    const int y = this->lineHeight * row;
    const int icon = this->icons[index];
    if (icon > 0) {
      if (icon == 1) {
        this->DrawBitmap(x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\icon_list_map.bmp"))), false);
      } else if (icon == 2) {
        this->DrawBitmap(x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\icon_list_npc.bmp"))), false);
      } else if (icon == 3) {
        this->DrawBitmap(x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\icon_list_mob.bmp"))), false);
      } else if (icon == 100) {
        this->DrawBitmap(x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\icon_list_Start.bmp"))), false);
      } else if (icon == 200) {
        this->DrawBitmap(x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\icon_list_Riute.bmp"))), false);
      } else if (icon == 300) {
        this->DrawBitmap(x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\icon_list_Target.bmp"))), false);
      }

      x += 11;
    }

    const std::string& line = this->lines[index];
    this->DrawColoredText(x, y, line.c_str(), line.size(), color, 0, 12, false);
  }
}

// OFFSET: 0x005C4EA0
// FUNCTION: fn_03581
void UINavigationV4Wnd::OnCreate(int, int) {
  this->minimizedCloseButton = new UIBitmapButton();
  this->minimizedCloseButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_close_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->minimizedCloseButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_close_over.bmp", BUTTON_STATE_HOVER, 0);
  this->minimizedCloseButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_close_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->minimizedCloseButton->CreateWithSize(this->minimizedCloseButton->BitmapWidth(), this->minimizedCloseButton->BitmapHeight());
  this->minimizedCloseButton->SetId(ID_CLOSE);
  this->minimizedCloseButton->SetTooltip(LookupMessage(MSI_CLOSE));
  this->AddChild(this->minimizedCloseButton);

  this->maximizeButton = new UIBitmapButton();
  this->maximizeButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_maximize_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->maximizeButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_maximize_over.bmp", BUTTON_STATE_HOVER, 0);
  this->maximizeButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_maximize_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->maximizeButton->CreateWithSize(this->maximizeButton->BitmapWidth(), this->maximizeButton->BitmapHeight());
  this->maximizeButton->SetId(ID_BASE);
  this->maximizeButton->SetTooltip(LookupMessage(MSI_NAVIGATION_BASE));
  this->AddChild(this->maximizeButton);

  this->minimizeCheck = new UICheckBox();
  this->minimizeCheck->CreateWithSize(110, 12);
  this->minimizeCheck->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", "Minimize");
  this->minimizeCheck->SetChecked(CHECKBOX_UNCHECKED);
  this->minimizeCheck->SetTooltip(LookupMessage(MSI_NAVIGATION_MINI));
  this->AddChild(this->minimizeCheck);

  this->roadIconButton = new UIBitmapButton();
  this->SetRoadIcon(g_navigationManager.viewIcon);
  this->roadIconButton->CreateWithSize(this->roadIconButton->BitmapWidth(), this->roadIconButton->BitmapHeight());
  this->roadIconButton->SetId(ID_BUTTON1);
  this->roadIconButton->SetTooltip(LookupMessage(MSI_NAVIGATION_ICONTIP));
  this->AddChild(this->roadIconButton);

  this->roadListButton = new UIBitmapButton();
  this->roadListButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_roadlistwnd_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->roadListButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_roadlistwnd_over.bmp", BUTTON_STATE_HOVER, 0);
  this->roadListButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_roadlistwnd_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->roadListButton->CreateWithSize(this->roadListButton->BitmapWidth(), this->roadListButton->BitmapHeight());
  this->roadListButton->SetId(NAVI_BUTTON_ROAD_LIST);
  this->roadListButton->SetTooltip(LookupMessage(MSI_NAVIGATION_ROADLISTVIEW));
  this->AddChild(this->roadListButton);

  this->roadList = new UIListBox_NaviSearch();
  this->roadList->CreateWithSize(138, 244);
  this->roadList->backgroundRed = 255;
  this->roadList->backgroundGreen = 255;
  this->roadList->backgroundBlue = 255;
  this->roadList->SetId(ID_SELECT_ITEM);
  this->AddChild(this->roadList);

  this->searchList = new UIListBox_NaviSearch();
  this->searchList->CreateWithSize(132, 80);
  this->searchList->backgroundRed = 240;
  this->searchList->backgroundGreen = 244;
  this->searchList->backgroundBlue = 253;
  this->searchList->SetId(NAVI_SEARCH_LIST);
  this->AddChild(this->searchList);

  this->filterCheck = new UICheckBox();
  this->filterCheck->CreateWithSize(110, 12);
  this->filterCheck->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", "service");
  this->filterCheck->SetId(ID_CHECK);
  this->filterCheck->SetChecked(g_navigationManager.allowServices);
  this->filterCheck->SetTooltip(LookupMessage(MSI_NAVIGATION_SERVICETIP));
  this->AddChild(this->filterCheck);

  this->shareButton = new UIBitmapButton();
  this->shareButton->SetBitmap("유저인터페이스\\private_airplane\\btn_share_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->shareButton->SetBitmap("유저인터페이스\\private_airplane\\btn_share_over.bmp", BUTTON_STATE_HOVER, 0);
  this->shareButton->SetBitmap("유저인터페이스\\private_airplane\\btn_share_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->shareButton->CreateWithSize(this->shareButton->BitmapWidth(), this->shareButton->BitmapHeight());
  this->shareButton->SetId(ID_PREVIEW);
  this->shareButton->SetTooltip(LookupMessage(MSI_NAVIGATION_SHARETIP));
  this->AddChild(this->shareButton);

  this->findButton = new UIBitmapButton();
  this->findButton->SetBitmap("유저인터페이스\\private_airplane\\btn_find_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->findButton->SetBitmap("유저인터페이스\\private_airplane\\btn_find_over.bmp", BUTTON_STATE_HOVER, 0);
  this->findButton->SetBitmap("유저인터페이스\\private_airplane\\btn_find_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->findButton->CreateWithSize(this->findButton->BitmapWidth(), this->findButton->BitmapHeight());
  this->findButton->SetId(NAVI_BUTTON_FIND);
  this->findButton->SetTooltip(LookupMessage(MSI_NAVIGATION_TARGETGO));
  this->AddChild(this->findButton);

  this->moveButton = new UIBitmapButton();
  this->moveButton->SetBitmap("유저인터페이스\\private_airplane\\btn_move_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->moveButton->SetBitmap("유저인터페이스\\private_airplane\\btn_move_over.bmp", BUTTON_STATE_HOVER, 0);
  this->moveButton->SetBitmap("유저인터페이스\\private_airplane\\btn_move_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->moveButton->CreateWithSize(this->moveButton->BitmapWidth(), this->moveButton->BitmapHeight());
  this->moveButton->SetId(NAVI_BUTTON_PRIVATE_AIRPLANE);
  this->AddChild(this->moveButton);

  this->summaryLabel = new UIStaticText();
  this->summaryLabel->CreateWithSize(100, 20);
  this->AddChild(this->summaryLabel);
  this->summaryLabel->SetText(LookupMessage(MSI_NAVIGATION_SEARCH_01), 0);
  this->summaryLabel->SetColor(0, 0, 0);

  this->closeButton = this->AddCloseButton(LookupMessage(MSI_CLOSE), 0);
  this->minimizeButton = this->AddMinimizeButton(LookupMessage(MSI_NAVIGATION_MINI), 0);

  this->helpButton = new UIBitmapButton();
  this->helpButton->SetBitmap("유저인터페이스\\navigation_interface\\NaviHelp_off.bmp", BUTTON_STATE_NORMAL, 0);
  this->helpButton->SetBitmap("유저인터페이스\\navigation_interface\\NaviHelp_on.bmp", BUTTON_STATE_HOVER, 0);
  this->helpButton->SetBitmap("유저인터페이스\\navigation_interface\\NaviHelp_on.bmp", BUTTON_STATE_PRESSED, 0);
  this->helpButton->CreateWithSize(this->helpButton->BitmapWidth(), this->helpButton->BitmapHeight());
  this->helpButton->SetId(ID_HELP);
  this->helpButton->SetTooltip(LookupMessage(MSI_NAVIGATION_HELP));
  this->AddChild(this->helpButton);

  this->dataButton = new UIBitmapButton();
  this->dataButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_Navidata_Open_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->dataButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_Navidata_Open_over.bmp", BUTTON_STATE_HOVER, 0);
  this->dataButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_Navidata_Open_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->dataButton->CreateWithSize(this->dataButton->BitmapWidth(), this->dataButton->BitmapHeight());
  this->dataButton->SetId(NAVI_BUTTON_DATA);
  this->dataButton->SetTooltip(LookupMessage(MSI_NAVIGATION_LIGHTCHANGE));
  this->AddChild(this->dataButton);

  this->searchEdit = new UIBitmapEditCtrl;
  this->searchEdit->CreateWithSize(113, 18);
  this->searchEdit->maximum = 30;
  this->searchEdit->SetBitmapName("유저인터페이스\\navigation_interface3\\bg_search.bmp");
  this->searchEdit->SetId(NAVI_SEARCH_EDIT);
  this->AddChild(this->searchEdit);

  this->searchButton = new UIBitmapButton();
  this->searchButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_searchbar_normal.bmp", BUTTON_STATE_DISABLED, 0);
  this->searchButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_searchbar_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->searchButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_searchbar_over.bmp", BUTTON_STATE_HOVER, 0);
  this->searchButton->SetBitmap("유저인터페이스\\navigation_interface3\\btn_searchbar_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->searchButton->CreateWithSize(this->searchButton->BitmapWidth(), this->searchButton->BitmapHeight());
  this->searchButton->SetId(ID_SEARCH);
  this->searchButton->SetTooltip(LookupMessage(MSI_NAVIGATION_SEARCH));
  this->AddChild(this->searchButton);

  this->backButton = new UIBitmapButton();
  this->backButton->SetBitmap("유저인터페이스\\navigation_interface3\\bt_back.bmp", BUTTON_STATE_DISABLED, 0);
  this->backButton->SetBitmap("유저인터페이스\\navigation_interface3\\bt_back.bmp", BUTTON_STATE_NORMAL, 0);
  this->backButton->SetBitmap("유저인터페이스\\navigation_interface3\\bt_back_on.bmp", BUTTON_STATE_HOVER, 0);
  this->backButton->SetBitmap("유저인터페이스\\navigation_interface3\\bt_back_on.bmp", BUTTON_STATE_PRESSED, 0);
  this->backButton->CreateWithSize(this->backButton->BitmapWidth(), this->backButton->BitmapHeight());
  this->backButton->SetId(ID_CHARGE);
  this->backButton->SetTooltip(LookupMessage(MSI_NAVIGATION_SEARCHTORUITE));
  this->AddChild(this->backButton);

  this->searchType = new UIComboBox_BmpWnd();
  this->searchType->dropdownHeight = 67;
  this->searchType->Create(61, 18, "유저인터페이스\\navigation_interface3\\dropdown_on", "유저인터페이스\\navigation_interface3\\bg_combo.bmp");
  this->searchType->SetBorderColor(100, 100, 100);
  this->searchType->SetColor(232, 232, 232);
  this->AddChild(this->searchType);
  this->searchType->AddOption(LookupMessage(MSI_NAVIGATION_ALL), 0);
  this->searchType->AddOption(LookupMessage(MSI_NAVIGATION_MAP), 0);
  this->searchType->AddOption(LookupMessage(MSI_NAVIGATION_NPC), 0);
  this->searchType->AddOption(LookupMessage(MSI_NAVIGATION_MOB), 0);
  this->searchType->Select(g_navigationManager.searchType);

  this->RefreshLayout();
}
// OFFSET: 0x005C5D40
// FUNCTION: fn_03582
void UINavigationroadiconWnd::OnCreate(int, int) {
  this->AddCloseButton(LookupMessage(MSI_CLOSE), 0);

  this->icon = new UIStaticBitmap();
  this->icon->SetBitmap("유저인터페이스\\navigation_interface3\\img_roadIocn_bg_select.bmp");
  this->icon->CreateWithSize(this->icon->geometry.width, this->icon->geometry.height);

  const int slot = g_navigationManager.viewIcon;
  const int column = slot > 4 ? slot - 4 : slot;
  this->icon->Move(slot >= 1 && slot <= 8 ? column * 36 - 26 : 0, slot < 5 ? 24 : 60);
  this->icon->Show(WINDOW_VISIBLE);
  this->AddChild(this->icon);
}

// OFFSET: 0x005C34B0
// FUNCTION: fn_03558
inline void UINavigationV4Wnd::DrawTargetSprite(int x, int y, int width, int height, const CBitmapRes* background) {
  if (!g_navigationManager.GetCurrentTarget().object) {
    return;
  }

  CNavi_Object* target = static_cast<CNavi_Object*>(g_navigationManager.GetCurrentTarget().object);
  NaviNpcLook look = target->look;
  if (!look.job) {
    this->DrawActionSprite(g_navigationManager.previewSprite, g_navigationManager.previewAction, x, y, width, height, 1500, true, background);
    return;
  }

  std::vector<CActRes*> actions(9, nullptr);
  std::vector<CSprRes*> sprites(9, nullptr);
  int offsetX = 0;
  int offsetY = 0;
  float scale = 1.0f;
  actions[0] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetBodyActionResourceName(look.job, look.sex, look.job, 0)));
  sprites[0] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetBodySprName(look.job, look.sex, look.job, 0)));
  if (!sprites[0] || !actions[0]) {
    return;
  }

  const std::vector<ActionFrame>* fitFrames = &actions[0]->Animation(0).frames;
  if (!fitFrames || fitFrames->empty()) {
    return;
  }

  if (!this->FitSprite(&(*fitFrames)[0], sprites[0], width, height, &offsetX, &offsetY, &scale)) {
    return;
  }

  scale = 1.0f;
  offsetY += 10;
  if (background) {
    const BitmapImage& image = background->image;
    CDC* surface = this->geometry.surface;
    surface->Copy(offsetX - image.width / 2 + x, offsetY - image.height / 2 + y, image.width, image.height, image.pixels, true);
  }

  const std::vector<ActionFrame>* bodyFrames = &actions[0]->Animation(0).frames;
  if (!bodyFrames) {
    return;
  }

  const DWORD now = timeGetTime();
  // GLOBAL: gl_25176
  static DWORD bodyTime = now;
  // GLOBAL: gl_25177
  static DWORD accessoryTime0 = now;
  // GLOBAL: gl_25178
  static DWORD accessoryTime1 = now;
  // GLOBAL: gl_25179
  static DWORD accessoryTime2 = now;

  s_navigationBodyFrame = 0;
  const int bodyCount = static_cast<int>(bodyFrames->size());
  const int bodyElapsed = static_cast<int>(now - bodyTime);
  if (bodyElapsed / (this->animationDuration / bodyCount) >= bodyCount) {
    bodyTime = now;
  }

  if (target->look.robe) {
    actions[8] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetRobeActName(look.job, look.job, look.sex, look.robe, 0, look.job)));
    sprites[8] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetRobeSprName(look.job, look.job, look.sex, look.robe, 0, look.job)));
    if (sprites[8] && actions[8]) {
      const std::vector<ActionFrame>* robeFrames = &actions[8]->Animation(0).frames;
      if (robeFrames && !robeFrames->empty()) {
        const ActionFrame* robeFrame = &(*robeFrames)[s_navigationBodyFrame];
        if (robeFrame) {
          this->geometry.surface->DrawScaledSprite(x, y, width, height, sprites[8], robeFrame, offsetX, offsetY, scale, nullptr);
        }
      }
    }
  }

  if (bodyFrames->empty()) {
    return;
  }

  const std::uint32_t* bodyPalette = nullptr;
  if (look.bodyPalette > 0) {
    std::string paletteName = g_session.GetBodyPalName(look.job, look.sex, look.bodyPalette, look.job, 0, 0);
    CPaletteRes* palette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(paletteName.c_str()));
    bodyPalette = palette->palette;
  }

  const ActionFrame* body = &(*bodyFrames)[s_navigationBodyFrame];
  this->geometry.surface->DrawScaledSprite(x, y, width, height, sprites[0], body, offsetX, offsetY, 1.0f, bodyPalette);

  actions[1] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetHeadActName(look.job, look.sex, &look.head)));
  sprites[1] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetHeadSprName(look.job, look.sex, &look.head)));
  if (sprites[1] && actions[1]) {
    const std::vector<ActionFrame>* headFrames = &actions[1]->Animation(0).frames;
    if (headFrames) {
      const std::uint32_t* headPalette = nullptr;
      const ActionFrame* headFrame = &(*headFrames)[s_navigationBodyFrame];
      const int headX = body->anchors[0].x - headFrame->anchors[0].x;
      const int headY = body->anchors[0].y - headFrame->anchors[0].y;
      if (look.headPalette > 0) {
        std::string paletteName = g_session.GetHeadPalName(look.head, look.job, look.sex, look.headPalette);
        CPaletteRes* palette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(paletteName.c_str()));
        headPalette = palette->palette;
      }

      const int& drawX = x + headX;
      this->geometry.surface->DrawScaledSprite(drawX, y + headY, width, height, sprites[1], headFrame, offsetX, offsetY, scale, headPalette);
    }
  }

  if (target->look.accessory0) {
    actions[2] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetAccessoryActName(look.job, look.sex, look.head, look.accessory0)));
    sprites[2] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetAccessorySprName(look.job, look.sex, look.head, look.accessory0)));
    if (sprites[2] && actions[2]) {
      const std::vector<ActionFrame>* accessoryFrames = &actions[2]->Animation(0).frames;
      if (accessoryFrames) {
        const ActionFrame* frame = &(*accessoryFrames)[0];
        const int count = static_cast<int>(accessoryFrames->size());
        const int elapsed = static_cast<int>(now - accessoryTime0);
        if (elapsed / (this->animationDuration / count) >= count) {
          accessoryTime0 = now;
          frame = &(*accessoryFrames)[0];
        }

        const ActionAnchor* anchor = &frame->anchors[0];
        s_navigationAccessoryFrame0 = 0;
        const int accessoryX = body->anchors[0].x - anchor->x;
        const int accessoryY = body->anchors[0].y - anchor->y;
        this->geometry.surface->DrawScaledSprite(x + accessoryX, y + accessoryY, width, height, sprites[2], frame, offsetX, offsetY, scale, nullptr);
      }
    }
  }

  if (target->look.accessory1) {
    actions[3] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetAccessoryActName(look.job, look.sex, look.head, look.accessory1)));
    sprites[3] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetAccessorySprName(look.job, look.sex, look.head, look.accessory1)));
    if (sprites[3] && actions[3]) {
      const std::vector<ActionFrame>* accessoryFrames = &actions[3]->Animation(0).frames;
      if (accessoryFrames) {
        const ActionFrame* frame = &(*accessoryFrames)[0];
        const int count = static_cast<int>(accessoryFrames->size());
        const int elapsed = static_cast<int>(now - accessoryTime1);
        if (elapsed / (this->animationDuration / count) >= count) {
          accessoryTime1 = now;
          frame = &(*accessoryFrames)[0];
        }

        const ActionAnchor* anchor = &frame->anchors[0];
        s_navigationAccessoryFrame1 = 0;
        const int accessoryX = body->anchors[0].x - anchor->x;
        const int accessoryY = body->anchors[0].y - anchor->y;
        this->geometry.surface->DrawScaledSprite(x + accessoryX, y + accessoryY, width, height, sprites[3], frame, offsetX, offsetY, scale, nullptr);
      }
    }
  }

  if (target->look.accessory2) {
    actions[4] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetAccessoryActName(look.job, look.sex, look.head, look.accessory2)));
    sprites[4] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetAccessorySprName(look.job, look.sex, look.head, look.accessory2)));
    if (sprites[4] && actions[4]) {
      const std::vector<ActionFrame>* accessoryFrames = &actions[4]->Animation(0).frames;
      if (accessoryFrames) {
        const ActionFrame* frame = &(*accessoryFrames)[0];
        const int count = static_cast<int>(accessoryFrames->size());
        const int elapsed = static_cast<int>(now - accessoryTime2);
        if (elapsed / (this->animationDuration / count) >= count) {
          accessoryTime2 = now;
          frame = &(*accessoryFrames)[0];
        }

        const ActionAnchor* anchor = &frame->anchors[0];
        s_navigationAccessoryFrame2 = 0;
        const int accessoryX = body->anchors[0].x - anchor->x;
        const int accessoryY = body->anchors[0].y - anchor->y;
        this->geometry.surface->DrawScaledSprite(x + accessoryX, y + accessoryY, width, height, sprites[4], frame, offsetX, offsetY, scale, nullptr);
      }
    }
  }
}

// OFFSET: 0x005C62F0
// FUNCTION: fn_03588
void UINavigationV4Wnd::Paint() {
  if (g_navigationManager.minimized == true) {
    this->DrawFilledRoundedOutline(0, 0, 134, 61, 0xffffff);
    this->DrawFilledRoundedOutline(1, 17, 132, 43, 0);
    this->DrawTextAt(3, 3, LookupMessage(MSI_NAVIGATION_NAVI), 0, 0, 12, 0, 0, 0);
    if (g_navigationManager.destinationText.size() != 0) {
      this->DrawBitmap(
        2, 18, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\ico_destination.bmp"))), true
      );
      this->DrawTextAt(5, 21, g_navigationManager.selectedNodeText.c_str(), 0, 0, 12, 0xffffff, 1, 0);
      this->DrawTextAt(5, 40, g_navigationManager.subDestinationText.c_str(), 0, 0, 12, 0xffffff, 1, 0);
    }
    return;
  }

  this->DrawPanelBackground(this->DrawTitleBar(true, LookupMessage(MSI_NAVIGATION_NAVI), 0), 0, "");
  this->DrawButtonBar(0, 0, 1);
  this->FillRegion(0, 43, 272, 1, 0xcccccc);
  this->DrawBitmap(
    0, this->geometry.height - 24,
    static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\bg_down.bmp"))), false
  );

  if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE && g_navigationManager.displayMode == NAVIGATION_DISPLAY_ROUTE) {
    this->FillRegion(1, 44, 270, 270, 0xcccccc);
    this->DrawMapTexture(3, 46, 266);
    this->DrawTextAt(10, 48, g_navigationManager.destinationTitle.c_str(), 0, 0, 12, 0xffffff, 1, 0);
    this->DrawTextAt(10, 68, g_navigationManager.destinationText.c_str(), 0, 0, 12, 0xffffff, 1, 0);
    this->DrawTextAt(10, this->geometry.height - 42, g_navigationManager.routeText.c_str(), 0, 0, 12, 0xffffff, 1, 0
    );

    if (g_navigationManager.cells.begin() != g_navigationManager.cells.end()) {
      const NaviCell& last = g_navigationManager.cells.back();
      for (const NaviCell& point : g_navigationManager.cells) {
        this->FillRegion(
          static_cast<int>(point.x * 2.078125f + 3.0f), static_cast<int>(point.y * 2.078125f + 46.0f), 2, 2, 0xf0f00a
        );
      }

      this->DrawBitmap(
        static_cast<int>(last.x * 2.078125f + 3.0f - 8.0f), static_cast<int>(last.y * 2.078125f + 46.0f - 21.0f),
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\ico_destination.bmp"))), true
      );
    }

    this->DrawPlayerMarker(3, 46, 266.0f);
    return;
  }

  if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_SHARE_MAP) {
    this->FillRegion(1, 44, 270, 270, 0xcccccc);
    int mapX = 3;
    int mapY = 46;
    int mapSize = 266;
    this->DrawMapTexture(mapX, mapY, mapSize);
    CNaviInfo* info = static_cast<CNaviInfo*>(g_navigationManager.GetCurrentTarget().object);
    if (info) {
      this->DrawOutlinedText(9, 50, info->GetTitle(), 0, 0xffffff, 0, 0, 11, 1, 0);
      this->DrawOutlinedText(9, 65, info->GetName(), 0, 0xffffff, 0, 0, 11, 1, 0);
    }

    if (static_cast<DWORD>(this->noticeUntil) > timeGetTime()) {
      CTexture* background = g_texMgr.Load("유저인터페이스\\navigation_interface3\\back.bmp", 0, false, true, false);
      if (background) {
        this->geometry.surface->DrawScaledSurface(
          12, 272, this->geometry.width - 24, 30, background, background->Width(), background->Height(), 1.0f, 1.0f, 0x66ffffff, false, 0, 0,
          0, 0
        );
      }

      CTexture* mouse = g_texMgr.Load("유저인터페이스\\navigation_interface3\\icon_mouse.bmp", 0, false, true, false);
      if (mouse) {
        this->geometry.surface->DrawScaledSurface(
          18, 277, mouse->Width(), mouse->Height(), mouse, mouse->Width(), mouse->Height(), 1.0f, 1.0f, 0xffffffff, false, 0, 0, 0, 0
        );
      }

      std::string message = LookupMessage(MSI_NAVIGATION_V4_HELP);
      std::vector<std::string> lines;
      WrapPlainText(message.c_str(), lines, 38);
      int y = (41 - static_cast<int>(lines.size())) * 7;
      for (unsigned int index = 0; index < lines.size(); ++index) {
        this->DrawOutlinedText(42, y, lines[index].c_str(), 0, 0xffffff, 0, 0, 11, 1, 0);
        y += 14;
      }
    }

    const int x = g_mouse.x - this->geometry.x;
    if (x > mapX && x < mapX + mapSize) {
      this->FillRegion(x, mapY, 2, mapSize, 0xffaa2200);
    }

    const int y = g_mouse.y - this->geometry.y;
    if (y > mapY && y < mapY + mapSize) {
      this->FillRegion(mapX, y, mapSize, 2, 0xffaa2200);
    }
  } else {
    this->FillRegion(138, 44, 1, 270, 0xcccccc);
    this->FillRegion(139, 242, 132, 1, 0xcccccc);
    this->DrawBitmap(
      5, 46, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\bg_dot.bmp"))), false
    );

    int mapX = 155;
    int mapY = 60;
    int mapSize = 100;
    const NavigationTarget target = g_navigationManager.GetCurrentTarget();
    if (target.type == NAVIGATION_TARGET_NPC) {
      mapX = 227;
      mapSize = 40;
      this->DrawTargetSprite(
        147, 45, 116, 116, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\Anibackground.bmp")))
      );
      mapY = 120;
    } else if (target.type == NAVIGATION_TARGET_MOB) {
      mapX = 227;
      mapSize = 40;
      this->DrawActionSprite(
        g_navigationManager.previewSprite, g_navigationManager.previewAction, 0x93, 0x2d, 0x74, 0x74, 0x5dc, true,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\Anibackground.bmp")))
      );
      mapY = 120;
    }
    this->DrawMapTexture(mapX, mapY, mapSize);

    this->DrawPreviewTexts(g_navigationManager.previewType);
  }
}

// OFFSET: 0x005CA100
// FUNCTION: fn_49002
void UINavigationV4Wnd::DrawPreviewTexts(int kind) {
  const int count = static_cast<int>(g_navigationManager.previewLines.size());
  int index = 0;
  while (index < count) {
    if (kind == g_navigationManager.previewLines[index].kind) {
      const int labelX = g_navigationManager.previewLines[index].position.first;
      const int labelY = g_navigationManager.previewLines[index].position.second;
      this->DrawTextAt(labelX + 1, labelY + 1, g_navigationManager.previewLines[index].text.c_str(), 0, 0, 12,
        g_navigationManager.previewLines[index].shadowColor, 0, 0
      );
      this->DrawTextAt(labelX, labelY, g_navigationManager.previewLines[index].text.c_str(), 0, 0, 12,
        g_navigationManager.previewLines[index].color, 0, 0
      );
    }
    ++index;
  }
}

// OFFSET: 0x005CA1C0
// FUNCTION: fn_51956
int UINavigationV4Wnd::LoopAnimation(unsigned long& startTime, unsigned long now, int frameCount, int argument4) {
  if (static_cast<int>(now - startTime) / (this->animationDuration / frameCount) >= frameCount) {
    startTime = now;
  }
  return 0;
}

// OFFSET: 0x005C6C70
// FUNCTION: fn_03589
void UINavigationroadiconWnd::Paint() {
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\navigation_interface3\\bg_roadIocn_select.bmp")));
  this->DrawBitmap(0, this->DrawTitleBar(true, LookupMessage(MSI_NAVIGATION_ICONTITEL), 0), bitmap, false);
}

// OFFSET: 0x005C7CC0
// FUNCTION: fn_03626
int UINavigationV4Wnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SETINFO:
    this->info = reinterpret_cast<NavigationWindowInfo*>(argument1);
    this->info->Clamp();
    this->Move(this->info->x, this->info->y);
    this->Invalidate();
    break;

  case UM_COMMAND:
    if (argument1 != ID_SELECT_ITEM && argument1 != NAVI_SEARCH_LIST) {
      this->RecordResponse(argument1, argument2, argument3, argument4);
    }

    switch (argument1) {
    case NAVI_BUTTON_FIND: {
      this->Invalidate();
      int result = g_navigationManager.SaveCurrentTarget();
      if (result == 0) {
        result = g_navigationManager.Navigate(g_navigationManager.GetSavedTarget().cell);
        if (result >= 0) {
          g_navigationManager.displayMode = NAVIGATION_DISPLAY_ROUTE;
          g_navigationManager.SelectTarget(g_navigationManager.GetSelectedNode());
          if (g_windowMgr.roMapWnd) {
            g_windowMgr.roMapWnd->RefreshWorldMapMarks();
          }
        }
      }
      g_navigationManager.ShowRouteResult(result, NAVIGATION_RESULT_DISPLAY_CHAT);
      this->RefreshLayout();
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_NAVIGATIONRUIDEWND)) {
        window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
      }
      break;
    }
    case ID_SEARCH:
      if (this->searchEdit->Length() != 0 && !g_navigationManager.minimized) {
        g_navigationManager.searchText = this->searchEdit->Text();
        g_navigationManager.UpdateSearchResults();
        this->searchList->Clear();
        this->searchList->Invalidate();
        g_navigationManager.ResetCurrentTarget();
        g_navigationManager.LoadTargetPreview();
        this->FillResultGroups();
        g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
        if (g_windowMgr.roMapWnd) {
          g_windowMgr.roMapWnd->RefreshWorldMapSearchResults();
        }
        this->LayoutSearchPage();
        g_serverLanguage->ResetInput();
      }
      break;
    case ID_CHECK:
      g_navigationManager.includeScrolls = false;
      g_navigationManager.allowAirships = argument2 != 0;
      g_navigationManager.allowServices = g_navigationManager.allowAirships;
      break;
    case ID_MINI:
      g_navigationManager.minimized = true;
      this->geometry.targetAlpha = 0xAA;
      this->geometry.alphaStart = timeGetTime();
      if (g_windowMgr.roMapWnd) {
        g_windowMgr.roMapWnd->UpdateNavigationButtons();
      }
      this->RefreshLayout();
      break;
    case ID_BASE:
      g_navigationManager.minimized = false;
      this->geometry.targetAlpha = 0xFF;
      this->geometry.alphaStart = timeGetTime();
      g_navigationManager.hideWindow = false;
      this->RefreshLayout();
      break;
    case ID_BUTTON1:
      if (!g_windowMgr.CloseWindow(WID_NAVIGATIONROADICONWND)) {
        g_windowMgr.EnsureWindow(WID_NAVIGATIONROADICONWND);
      }
      break;
    case NAVI_BUTTON_DATA: {
      if (g_windowMgr.comboBoxWnd != 0) {
        g_windowMgr.CloseWindow(WID_COMBOBOXWND);
      }
      this->ClearRouteFiles();

      const std::string directory = FormatOwnedString("%s\\Navigationdata\\", g_applicationDirectory);
      EnumerateFileNames(this->routeFiles, directory.c_str(), "*.txt");
      const int count = static_cast<int>(this->routeFiles.size());
      if (count != 0) {
        UIWindow* history = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
        for (std::vector<std::string>::iterator name = this->routeFiles.begin(); name != this->routeFiles.end(); ++name) {
          history->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(name->c_str()), 0, 0, 0);
        }
        const int height = (std::min)(160, count * 16);
        history->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
        history->Resize(160, height);
        history->SendMsg(nullptr, UM_SET_CALLER_WID, WID_NAVIGATIONV4WND, 0, 0, 0);
        int x = this->geometry.width - 165;
        int y = 36;
        this->ToScreen(x, y);
        history->Move(x, y);
      }
      break;
    }
    case ID_HELP:
      if (!g_windowMgr.CloseWindow(WID_NAVIGATIONHELPWND)) {
        g_windowMgr.EnsureWindow(WID_NAVIGATIONHELPWND);
      }
      break;
    case NAVI_BUTTON_ROAD_LIST:
      if (!g_windowMgr.CloseWindow(WID_NAVIGATIONRUIDEWND) && g_navigationManager.NodeCount() != 0) {
        g_windowMgr.EnsureWindow(WID_NAVIGATIONRUIDEWND);
      }
      break;
    case ID_SELECT_ITEM: {
      if (g_replayAnimationScaling == 0) {
        argument2 = this->roadList->selected;
      }
      this->SelectResultGroup(argument2);
      if (argument2 == -1) {
        this->Invalidate();
        break;
      }
      g_navigationManager.selectedGroupEntry = 0;
      if (!g_navigationManager.SelectGroupResult()) {
        g_navigationManager.selectedGroupEntry = 0;
        g_navigationManager.SelectGroupResult();
      }
      UIListBox_NaviSearch* list = this->searchList;
      list->selected = g_navigationManager.selectedGroupEntry;
      list->Invalidate();
      if (g_windowMgr.roMapWnd) {
        g_windowMgr.roMapWnd->RefreshWorldMapSelection();
      }
      this->Invalidate();
      this->RecordResponse(argument1, argument2, argument3, argument4);
      this->Invalidate();
      break;
    }
    case NAVI_SEARCH_LIST:
      if (g_replayAnimationScaling == 0) {
        argument2 = this->searchList->selected;
      }
      if (argument2 != -1) {
        this->SelectGroupEntry(argument2);
        this->RecordResponse(argument1, argument2, argument3, argument4);
      }
      this->Invalidate();
      break;
    case ID_CHARGE:
      if (!g_navigationManager.GetSavedTarget().object) {
        if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_SHARE_MAP) {
          if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE) {
            this->LayoutMapPage();
            g_navigationManager.displayMode = NAVIGATION_DISPLAY_ROUTE;
            g_navigationManager.SelectTarget(g_navigationManager.GetSelectedNode());
          } else {
            this->LayoutSearchPage();
            g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
            g_navigationManager.SelectGroupResult();
          }
        }
      } else {
        if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_ROUTE) {
          g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
          g_navigationManager.SelectGroupResult();
        } else if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_SHARE_MAP) {
          if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE) {
            g_navigationManager.displayMode = NAVIGATION_DISPLAY_ROUTE;
            g_navigationManager.SelectTarget(g_navigationManager.GetSelectedNode());
          } else {
            g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
            g_navigationManager.SelectGroupResult();
          }
        } else {
          g_navigationManager.displayMode = NAVIGATION_DISPLAY_ROUTE;
          g_navigationManager.SelectTarget(g_navigationManager.GetSelectedNode());
        }
        this->RefreshLayout();
        break;
      }
      break;
    case ID_PREVIEW:
      if (g_navigationManager.GetCurrentTargetMapName().size() != 0) {
        const int type = g_navigationManager.GetCurrentTarget().type;
        if (type <= NAVIGATION_TARGET_MAP) {
          this->LayoutMapPage();
          g_navigationManager.displayMode = NAVIGATION_DISPLAY_SHARE_MAP;
          this->noticeUntil = timeGetTime() + 5000;
        } else {
          const NavigationTarget target = g_navigationManager.GetCurrentTarget();
          CNavi_Object* object = static_cast<CNavi_Object*>(target.object);
          int x = 1000;
          int y = 1000;
          if (type == NAVIGATION_TARGET_NPC) {
            x = object->GetCell().first;
            y = object->GetCell().second;
          }
          this->InsertNavigationLink(object->GetInfo()->GetName(), x, y);
        }
      }
      break;
    case ID_CLOSE:
      if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE) {
        if (g_windowMgr.Confirm(LookupMessage(MSI_NAVIGATION_GOEXIT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
          g_navigationManager.SetViewMode(NAVIGATION_VIEW_SEARCH);
          g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
          g_navigationManager.ClearSavedTarget();
          g_windowMgr.CloseWindow(WID_NAVIGATIONRUIDEWND);
          this->RefreshLayout();
          g_worldViewMgr.ClearMarks();
        }
      } else {
        if (g_windowMgr.roMapWnd) {
          this->SendMsg(nullptr, UM_COMMAND, ID_MINI, 0, 0, 0);
        }
        g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
        g_navigationManager.minimized = false;
        g_navigationManager.Reset(true);
        g_worldViewMgr.ClearMarks();
        g_worldViewMgr.ClearSearchResults();
        g_worldViewMgr.ResetSelection();
        g_windowMgr.CloseWindow(WID_NAVIGATIONRUIDEWND);
        g_windowMgr.CloseWindow(WID_NAVIGATIONV4WND);
      }
      break;
    case NAVI_BUTTON_PRIVATE_AIRPLANE:
      if (!g_windowMgr.LookupWindow(WID_WAITWND)) {
        UIPrivateAirplaneWnd* window = new UIPrivateAirplaneWnd();
        window->CreateWithSize(208, 110);
        window->Move(static_cast<int>((g_renderer->viewport.width - 208) * 0.5), static_cast<int>((g_renderer->viewport.height - 110) * 0.5));
        g_windowMgr.AddRendered(window);
        if (g_navigationManager.GetCurrentTargetType() == NAVIGATION_TARGET_NPC) {
          window->SendMsg(nullptr, UM_RESOLVE_PLAYER_TAGS, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_WARNNING_SELECT_NPC)), 0, 0, 0);
        }

        std::string mapName = g_modeMgr.GetGameMode()->MapName();
        mapName = mapName.substr(0, mapName.find(".rsw")) + ".gat";
        CPrivateAirplaneMgr* airplaneItems = g_privateAirplaneItems;
        if (!airplaneItems->IsStartableMap(mapName)) {
          window->SendMsg(
            nullptr, UM_RESOLVE_PLAYER_TAGS, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_ISNOT_STARTABLE_MAP)), 0, 0, 0
          );
          window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
        }

        std::string targetName = g_navigationManager.GetCurrentTargetMapName() + ".gat";
        airplaneItems = g_privateAirplaneItems;
        if (!airplaneItems->IsEndableMap(targetName)) {
          window->SendMsg(
            nullptr, UM_RESOLVE_PLAYER_TAGS, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_ISNOT_ENDABLE_MAP)), 0, 0, 0
          );
          window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
        }

        if (mapName.compare(targetName) == 0) {
          window->SendMsg(nullptr, UM_RESOLVE_PLAYER_TAGS, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_SAME_MAP)), 0, 0, 0);
          window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
        }

        CGameMode* mode = g_modeMgr.GetGameMode();
        if (mode->scene && g_modeMgr.GetGameMode()->scene->player &&
            g_modeMgr.GetGameMode()->scene->player->render.state == ST_DEAD) {
          window->SendMsg(nullptr, UM_RESOLVE_PLAYER_TAGS, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PRIVATE_AIRPLANE_FAILED_DEAD_STATE)), 0, 0, 0);
          window->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
        }

        g_windowMgr.privateAirplaneWnd = window;
        if (g_windowMgr.RunModal(window) == ID_NO) {
          g_windowMgr.privateAirplaneWnd = nullptr;
        }
      }
      break;
    }
    break;

  case UM_COMBOBOX_SELECTED:
    if (this->searchType == sender) {
      g_navigationManager.searchType = argument1;
      g_navigationManager.BuildResultGroups();
      this->FillResultGroups();
      this->Invalidate();
      if (g_replayAnimationScaling != 0) {
        this->searchType->SendMsg(nullptr, UM_CHANGEMSG, argument1, 0, 0, 0);
      }
    } else if (g_replayAnimationScaling == 0) {
      this->LoadRoute(argument1);
    }
    break;

  case UM_SETCURITEM:
    this->SetRoadIcon(argument1);
    break;

  case UM_DEFPUSH:
    if (this->searchEdit == sender && this->searchEdit->Length() > 0) {
      this->SendMsg(this->searchEdit, UM_COMMAND, ID_SEARCH, 0, 0, 0);
    }
    break;
  default:
    return 0;
  }
  return 0;
}

// OFFSET: 0x005C8D70
// FUNCTION: fn_03627
int UINavigationroadiconWnd::SendMsg(UIWindow*, int message, std::intptr_t a, std::intptr_t, std::intptr_t, std::intptr_t) {
  if (message == UM_COMMAND && a == ID_CLOSE) {
    g_windowMgr.CloseWindow(WID_NAVIGATIONROADICONWND);
  }

  return 0;
}

// OFFSET: 0x005C4D70
// FUNCTION: fn_03580
void UINavigationRuideWnd::OnCreate(int width, int) {
  this->AddCloseButton(LookupMessage(MSI_CLOSE), 0);
  this->routeList = new UIListBox_NaviSearch();
  this->routeList->CreateWithSize(width - 4, 293);
  this->routeList->backgroundRed = 255;
  this->routeList->backgroundGreen = 255;
  this->routeList->backgroundBlue = 255;
  this->routeList->SetId(ID_SELECT_ITEM);
  this->routeList->Move(2, 20);
  this->AddChild(this->routeList);
  this->RefreshRoute();
}

// OFFSET: 0x005C6290
// FUNCTION: fn_03587
void UINavigationRuideWnd::Paint() {
  this->FillRegion(0, 0, 272, 338, 0xCCCCCC);
  this->DrawPanelBackground(this->DrawTitleBar(true, LookupMessage(MSI_NAVIGATION_RUITELISTTITEL), 0), 0, "");
  this->DrawButtonBar(0, 0, 1);
}

// OFFSET: 0x005C7A00
// FUNCTION: fn_03619
void UIListBox_NaviSearch::UpdateScrollBar() {
  const int visible = this->geometry.height / this->lineHeight;
  const int count = static_cast<int>(this->lines.size());
  const int excess = count - visible;
  const int overflow = excess >= 0 ? excess : 0;
  if (overflow != 0) {
    this->verticalOverflow = 1;
    this->verticalBar->SetRange(this->bottomMargin + overflow, visible, static_cast<int>(this->lines.size()));
  } else {
    this->verticalOverflow = 0;
    this->verticalBar->SetRange(0, visible, static_cast<int>(this->lines.size()));
  }

  this->verticalBar->Invalidate();
}

// OFFSET: 0x005C7B50
// FUNCTION: fn_03624
int UIListBox_NaviSearch::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN:
    break;
  default:
    return this->UIListBox::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  const int previous = this->topLine;
  if (message == UM_SCROLLVERTPAGEUP) {
    this->topLine = previous - this->geometry.height / this->lineHeight + 1;
  } else if (message == UM_SCROLLVERTPAGEDOWN) {
    this->topLine = previous - 1 + this->geometry.height / this->lineHeight;
  } else {
    this->topLine = previous + argument1;
  }

  if (this->topLine < 0) {
    this->topLine = 0;
  }

  if (this->topLine > this->lines.size() - this->geometry.height / this->lineHeight + this->bottomMargin) {
    this->topLine = this->lines.size() - this->geometry.height / this->lineHeight + this->bottomMargin;
  }

  this->verticalBar->SetPosition(this->topLine);
  this->verticalBar->Invalidate();
  this->Invalidate();
  if (this->transparent != 0 && this->parent) {
    this->parent->Invalidate();
  }

  return this->topLine - previous;
}

// OFFSET: 0x005C7C70
// FUNCTION: fn_03625
int UINavigationRuideWnd::SendMsg(UIWindow*, int message, std::intptr_t a, std::intptr_t, std::intptr_t, std::intptr_t) {
  switch (message) {
  case UM_COMMAND:
    if (a == 201) {
      g_windowMgr.CloseWindow(WID_NAVIGATIONRUIDEWND);
    }
    [[fallthrough]];
  case UM_REFRESH:
    this->RefreshRoute();
    this->Invalidate();
    break;
  }

  return 0;
}

// OFFSET: 0x005C8F70
// FUNCTION: fn_03630
void UINavigationRuideWnd::RefreshRoute() {
  char text[50];
  std::memset(text, 0, sizeof(text));
  this->routeList->Clear();

  for (int index = 0; index < g_navigationManager.NodeCount(); ++index) {
    CNavi_Link* node = g_navigationManager.GetNode(index);
    std::sprintf(text, "%s (%d %d)", node->GetInfo()->GetName(), node->GetCell().first, node->GetCell().second);

    UIListBox_NaviSearch* list = this->routeList;
    int icon;
    if (index == 0) {
      icon = 100;
      list->icons.push_back(icon);
    } else {
      icon = 200;
      list->icons.push_back(icon);
    }
    list->AddLine(text);
    list->Invalidate();
  }

  if (g_navigationManager.GetDestinationCell().first > 0) {
    std::sprintf(
      text, "%s (%d %d)", g_navigationManager.GetDestinationInfo()->GetName(), g_navigationManager.GetDestinationCell().first,
      g_navigationManager.GetDestinationCell().second
    );
  } else {
    std::sprintf(text, "%s", g_navigationManager.GetDestinationInfo()->GetName());
  }

  UIListBox_NaviSearch* list = this->routeList;
  int icon = 300;
  list->icons.push_back(icon);
  list->AddLine(text);
  list->Invalidate();
}

// OFFSET: 0x005C73B0
// FUNCTION: fn_03616
std::string UINavigationV4Wnd::ObjectName(int type, void* object) {
  std::string name;
  if (type == NAVIGATION_TARGET_NPC) {
    name.assign(static_cast<CNavi_Object*>(object)->GetName());
  } else if (type == NAVIGATION_TARGET_MOB) {
    name.assign(static_cast<CNavi_Object*>(object)->GetName());
  } else if (type == NAVIGATION_TARGET_MAP) {
    name.assign(static_cast<CNaviInfo*>(object)->GetName());
  } else if (type == NAVIGATION_TARGET_CELL) {
    name.assign(static_cast<CNaviInfo*>(object)->GetName());
  }

  return name;
}

// OFFSET: 0x005C77B0
// FUNCTION: fn_03618
std::string UINavigationV4Wnd::MobLabel(CNavi_Object* mob) {
  char grade[50];
  std::memset(grade, 0, sizeof(grade));
  std::string name;
  name.assign(mob->GetName());

  const int level = mob->GetMobAmount();
  if (level > 0) {
    std::string text(LookupMessage(MSI_NAVIGATION_NUM5));
    if (level > 99) {
      text.assign(LookupMessage(MSI_NAVIGATION_NUM1));
    } else if (level > 49 && level <= 99) {
      text.assign(LookupMessage(MSI_NAVIGATION_NUM2));
    } else if (level >= 20 && level <= 49) {
      text.assign(LookupMessage(MSI_NAVIGATION_NUM3));
    } else if (level >= 5 && level <= 19) {
      text = LookupMessage(MSI_NAVIGATION_NUM4);
    }

    std::sprintf(grade, " (%s)", text.c_str());
  }

  name.append(grade);
  return name;
}

// OFFSET: 0x005C74B0
// FUNCTION: fn_03617
std::string UINavigationV4Wnd::ObjectLabel(int type, void* object) {
  char suffix[50];
  std::memset(suffix, 0, sizeof(suffix));
  std::string label;

  if (type == NAVIGATION_TARGET_NPC) {
    CNavi_Object* target = static_cast<CNavi_Object*>(object);
    label.assign(target->GetInfo()->GetName());
    std::sprintf(suffix, " [%d,%d]", target->GetCell().first, target->GetCell().second);
    label.append(suffix);
  } else if (type == NAVIGATION_TARGET_MOB) {
    CNavi_Object* target = static_cast<CNavi_Object*>(object);
    label.assign(target->GetInfo()->GetName());
    const int level = target->GetMobAmount();
    if (level > 0) {
      std::string text(LookupMessage(MSI_NAVIGATION_NUM5));
      if (level > 99) {
        text.assign(LookupMessage(MSI_NAVIGATION_NUM1));
      } else if (level > 49 && level <= 99) {
        text = LookupMessage(MSI_NAVIGATION_NUM2);
      } else if (level >= 20 && level <= 49) {
        text = LookupMessage(MSI_NAVIGATION_NUM3);
      } else if (level >= 5 && level <= 19) {
        text = LookupMessage(MSI_NAVIGATION_NUM4);
      }

      std::sprintf(suffix, " (%s)", text.c_str());
    }

    label.append(suffix);
  } else if (type == NAVIGATION_TARGET_MAP) {
    label.assign(static_cast<CNaviInfo*>(object)->GetTitle());
  } else if (type == NAVIGATION_TARGET_CELL) {
    label.assign(static_cast<CNaviInfo*>(object)->GetTitle());
  }

  return label;
}

// OFFSET: 0x005C9640
// FUNCTION: fn_03633
void UINavigationV4Wnd::SelectResultGroup(int group) {
  this->searchList->Invalidate();
  this->searchList->Clear();
  if (g_navigationManager.resultGroups.empty()) {
    return;
  }

  g_navigationManager.selectedResultGroup = group;
  if (group == -1) {
    return;
  }

  const int count = static_cast<int>(g_navigationManager.resultGroups[group].size());
  std::string text;
  for (int index = 0; index < count; ++index) {
    const int resultIndex = g_navigationManager.resultGroups[group][index];
    NavigationTarget target = g_navigationManager.GetSearchResult(resultIndex);
    const bool cellUnset = target.cell.first == -1000 && target.cell.second == -1000;
    if (cellUnset) {
      text = this->MobLabel(static_cast<CNavi_Object*>(target.object));
    } else {
      text = this->ObjectLabel(target.type, target.object);
      if (target.type == NAVIGATION_TARGET_CELL) {
        char coords[30] = {};
        std::sprintf(coords, " [%d,%d]", target.cell.first, target.cell.second);
        text += coords;
      }
    }

    const int icon = target.type;
    UIListBox_NaviSearch* list = this->searchList;
    const char* line = text.c_str();
    list->icons.push_back(icon);
    list->AddLine(line);
    list->Invalidate();
  }

  this->Invalidate();
}

// OFFSET: 0x005C9180
// FUNCTION: fn_03631
bool UINavigationV4Wnd::LoadRoute(int index) {
  if (this->routeFiles.empty() || static_cast<unsigned int>(index) > this->routeFiles.size() || index < 0) {
    return false;
  }

  std::string name = this->routeFiles[index].c_str();
  if (name.size() == 0) {
    return false;
  }

  std::string path = FormatOwnedString("%s\\Navigationdata\\%s", g_applicationDirectory, name.c_str());
  FILE* file = fopen(path.c_str(), "rb");
  if (!file) {
    return false;
  }

  g_navigationManager.ClearSearchResults();
  char delimiters[] = "\t ,\t\n";
  char line[1024];
  std::memset(line, 0, sizeof(line));
  std::vector<std::string> tokens;
  while (!feof(file)) {
    fgets(line, 1024, file);
    for (char* token = strtok(line, delimiters); token; token = strtok(nullptr, delimiters)) {
      tokens.push_back(std::string(token));
    }
    g_navigationManager.AddSearchResult(tokens);
    tokens.erase(tokens.begin(), tokens.end());
  }
  fclose(file);
  g_navigationManager.BuildSingleResultGroups();

  if (g_navigationManager.SearchResultCount() > 0) {
    this->RecordData(0x38F, g_navigationManager.WriteSearchResults());
  }

  this->FillResultGroups();
  this->SendMsg(this, UM_COMMAND, ID_BUTTON2, 0, 0, 0);
  return true;
}

// OFFSET: 0x005C9A20
// FUNCTION: fn_03634
void UINavigationV4Wnd::FillResultGroups() {
  this->roadList->Clear();
  this->roadList->Invalidate();
  for (unsigned int index = 0; index < g_navigationManager.resultGroups.size(); ++index) {
    NavigationTarget target = g_navigationManager.GetSearchResult(g_navigationManager.resultGroups[index][0]);
    const int count = static_cast<int>(g_navigationManager.resultGroups[index].size());
    std::string name = this->ObjectName(target.type, target.object);
    if (target.type == NAVIGATION_TARGET_CELL && !target.name.empty()) {
      name = target.name;
    }

    char text[50];
    std::memset(text, 0, sizeof(text));
    std::sprintf(text, "[%d]%s", count, name.c_str());
    const int icon = target.type;
    UIListBox_NaviSearch* list = this->roadList;
    list->icons.push_back(icon);
    list->AddLine(text);
    list->Invalidate();
  }

  char summary[50];
  std::memset(summary, 0, sizeof(summary));
  std::sprintf(summary, LookupMessage(MSI_NAVIGATION_SEARCH_02), static_cast<int>(g_navigationManager.resultGroups.size()));
  this->summaryLabel->SetText(summary, 0);
  this->Invalidate();
}

// OFFSET: 0x005C6F90
// FUNCTION: fn_03596
void UINavigationV4Wnd::OnLBtnUp(int x, int y) {
  UIFrameWnd::OnLBtnUp(x, y);

  if (!g_navigationManager.minimized) {
    const int mapY = y - 46;
    if (mapY >= 0 && mapY <= 266) {
      const int mapX = x - 3;
      if (mapX >= 0 && mapX <= 266 && g_navigationManager.displayMode == NAVIGATION_DISPLAY_SHARE_MAP) {
        NavigationTarget target = g_navigationManager.GetCurrentTarget();
        CNaviInfo* info = static_cast<CNaviInfo*>(target.object);
        const int width = info->GetWidth();
        const int height = info->GetHeight();
        const int size = width > height ? width : height;
        const float scale = static_cast<float>(size) / 265.0f;
        float positionX = static_cast<float>(mapX) * scale;
        float positionY = static_cast<float>(size) - static_cast<float>(mapY) * scale;
        const int difference = width - height;

        const int offsetX = static_cast<int>(std::fabs(difference > 0 ? 0.0 : difference * 0.5));
        const int offsetY = static_cast<int>(std::fabs(difference > 0 ? difference * 0.5 : 0.0));
        const int cellX = static_cast<int>(positionX - static_cast<float>(offsetX));
        const int cellY = static_cast<int>(positionY - static_cast<float>(offsetY));

        if (cellX >= 0 && cellY >= 0 && width >= cellX && height >= cellY) {
          this->InsertNavigationLink(info->GetName(), cellX, cellY);
        }
      }
    }
  } else {
    this->geometry.targetAlpha = 170;
    this->geometry.alphaStart = timeGetTime();
  }
}

// OFFSET: 0x00411660
// FUNCTION: fn_48960
// GLOBAL: gl_25052
static const std::string g_windowNaviLinkTag = "<NAVIL>";
// OFFSET: 0x00411600
// FUNCTION: fn_48961
// GLOBAL: gl_25053
static const std::string g_windowNaviLinkCloseTag = "</NAVIL>";

// OFFSET: 0x005C9E00
// FUNCTION: fn_03636
void UINavigationV4Wnd::InsertNavigationLink(std::string name, int x, int y) {
  if (x < 0) {
    x = 1000;
  }
  if (y < 0) {
    y = 1000;
  }
  const std::string xText = g_navigationLinkParser->EncodeNavigationNumber(x);
  const std::string yText = g_navigationLinkParser->EncodeNavigationNumber(y);
  std::string link = g_windowNaviLinkTag;
  link += name;
  link += xText;
  link += yText;
  link += g_windowNaviLinkCloseTag;

  if (g_windowMgr.GetFocusWindow() && g_windowMgr.GetFocusWindow()->geometry.id != NAVI_SEARCH_EDIT) {
    UIWindow* const hover = g_windowMgr.GetFocusWindow();
    UINewChatWnd* const chat = ChatWindow();
    if (chat->m_chatEdit == hover && !g_windowMgr.chatInputOpen) {
      chat->ToggleInput();
    }
  } else if (!g_windowMgr.chatInputOpen) {
    ChatWindow()->ToggleInput();
  } else {
    g_windowMgr.SetFocus(ChatWindow()->m_chatEdit);
  }

  g_windowMgr.GetFocusWindow()->SendMsg(nullptr, UM_INSERT_ITEM_LINK, reinterpret_cast<std::intptr_t>(link.c_str()), 0, 0, 0);
}

// OFFSET: 0x005C4830
// FUNCTION: fn_03576
void UINavigationV4Wnd::RefreshLayout() {
  if (g_navigationManager.minimized == true) {
    this->Resize(134, 61);
    this->minimizedCloseButton->Move((this->geometry.width - 15), 2);
    this->maximizeButton->Move((this->geometry.width - 32), 2);
    this->helpButton->Move(-1000, -1000);
    this->closeButton->Move(-1000, -1000);
    this->minimizeButton->Move(-1000, -1000);
    this->searchType->Move(-1000, -1000);
    this->searchEdit->Move(-1000, -1000);
    this->searchButton->Move(-1000, -1000);
    this->dataButton->Move(-1000, -1000);
    this->backButton->Move(-1000, -1000);
    this->roadIconButton->Move(-1000, -1000);
    this->minimizeCheck->Move(-1000, -1000);
    this->summaryLabel->Move(-1000, -1000);
    this->roadList->Move(-1000, -1000);
    this->searchList->Move(-1000, -1000);
    this->filterCheck->Move(-1000, -1000);
    this->shareButton->Move(-1000, -1000);
    this->findButton->Move(-1000, -1000);
    this->roadListButton->Move(-1000, -1000);
    this->moveButton->Move(-1000, -1000);
  } else {
    this->Resize(272, 338);
    if (g_navigationManager.displayMode == NAVIGATION_DISPLAY_SEARCH) {
      this->LayoutSearchPage();
    } else {
      this->LayoutMapPage();
    }
  }

  this->Show(!g_navigationManager.hideWindow);
  this->FillResultGroups();
  this->SelectResultGroup(g_navigationManager.selectedResultGroup);
  g_navigationManager.LoadTargetPreview();
  g_navigationManager.NextStopMapTitle();
  g_navigationManager.NextStopText();
  g_navigationManager.FinalDestinationText();
  g_navigationManager.CompactNextStopText();
  g_navigationManager.CompactDestinationText();
  this->Invalidate();
}

// OFFSET: 0x005C9D00
// FUNCTION: fn_03635
void UINavigationV4Wnd::SetRoadIcon(int slot) {
  if (slot < 1 || slot > 8) {
    return;
  }

  g_navigationManager.SetViewIcon(slot);

  char normal[100];
  char over[100];
  char press[100];
  std::memset(normal, 0, sizeof(normal));
  std::memset(over, 0, sizeof(over));
  std::memset(press, 0, sizeof(press));
  std::sprintf(normal, "유저인터페이스\\navigation_interface3\\btn_roadIocn_select%d_normal.bmp", slot);
  std::sprintf(over, "유저인터페이스\\navigation_interface3\\btn_roadIocn_select%d_over.bmp", slot);
  std::sprintf(press, "유저인터페이스\\navigation_interface3\\btn_roadIocn_select%d_press.bmp", slot);

  this->roadIconButton->SetBitmap(normal, BUTTON_STATE_NORMAL, 0);
  this->roadIconButton->SetBitmap(over, BUTTON_STATE_HOVER, 0);
  this->roadIconButton->SetBitmap(press, BUTTON_STATE_PRESSED, 0);
  this->roadIconButton->Invalidate();
  g_navigationManager.BuildGridTexturePaths();
}

// OFFSET: 0x005C2E10
// FUNCTION: fn_49389
// OFFSET: 0x005C3130
// FUNCTION: fn_03551
UIPrivateAirplaneWnd::~UIPrivateAirplaneWnd() {
  this->m_buttons.clear();
}

// OFFSET: 0x005C5E50
// FUNCTION: fn_03583
void UIPrivateAirplaneWnd::OnCreate(int, int) {
  this->AddBaseButton();
  this->AddCloseButton("", 0);

  for (int index = 0; index < static_cast<int>(g_privateAirplaneItems->m_needItems.size()); ++index) {
    const int y = 26 * (index + 1);
    const int itemId = g_privateAirplaneItems->GetNeedItem(index);
    ITEM_INFO item;
    item.SetItemId(itemId);

    char name[260];
    std::memset(name, 0, sizeof(name));
    int capacity = 260;
    item.GetIdDisplayName(name, capacity, 0);
    if (std::strlen(name) == 0) {
      continue;
    }

    UIBasicButton* button = new UIBasicButton();
    button->Configure(0xc0, FormatOwnedString(LookupMessage(MSI_PAY_BY_ITEM), name).c_str());
    button->Move(8, y);
    button->SetId(AIRPLANE_BUTTON_DESTINATION);
    button->m_argument = itemId;
    this->AddChild(button);
    this->m_buttons.push_back(button);
  }
}

// OFFSET: 0x005C8DA0
// FUNCTION: fn_03628
int UIPrivateAirplaneWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_PUSH_TEXT:
    this->m_text = reinterpret_cast<const char*>(argument1);
    this->Invalidate();
    break;
  case UM_REFRESHBUTTON:
    for (auto it = this->m_buttons.begin(); it != this->m_buttons.end(); ++it) {
      UIBasicButton* const button = *it;
      button->SetDisabled(1);
      button->Invalidate();
    }

    this->Invalidate();
    break;
  case UM_COMMAND:
    switch (argument1) {
    case ID_CLOSE:
      if (g_windowMgr.HasModalWindow()) {
        g_windowMgr.modalResponse = ID_NO;
      }
      break;
    case AIRPLANE_BUTTON_DESTINATION: {
      const std::string mapName = g_navigationManager.GetCurrentTargetMapName() + ".gat";
      g_navigationManager.RequestPrivateAirship(mapName, argument2);
      break;
    }
    }
    break;
  }

  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}
