#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "Resource/ResourceMgr.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/GroupedInteger.h"
#include "Utility/Threading/CSyncObject.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <windows.h>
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
      if (resource->IsTransient() == 1) {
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
      if (resource->IsTransient() == 1) {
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
