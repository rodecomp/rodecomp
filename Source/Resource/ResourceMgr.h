#ifndef RAGNAROK_SOURCE_RESOURCE_RESOURCEMGR_H
#define RAGNAROK_SOURCE_RESOURCE_RESOURCEMGR_H

#include "Resource/Resource.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include <windows.h>

struct ResourceExtensionLess {
  bool operator()(const char* left, const char* right) const {
    while (*left == *right && *left != '\0') {
      ++left;
      ++right;
    }

    return static_cast<unsigned char>(*left) < static_cast<unsigned char>(*right);
  }
};

struct ResourceNameLess {
  // INLINED
  bool operator()(const myGPack::PakName* left, const myGPack::PakName* right) const {
    return *left < *right;
  }
};

class ResourceMgr {
public:
  ResourceMgr();
  ~ResourceMgr();
  static ResourceMgr& Instance();
  void Register(const char* extension, const char* prefix, CRes* prototype);
  const char* GetExtension(const char* name) const;
  int FindType(const char* extension) const;
  CRes* Find(int type, const char* name) const;
  CRes* Load(const char* name);
  CRes* Load(std::string name);
  void Remove(CRes* resource);
  bool Exists(const char* name);
  bool Exists(std::string name);
  void UnloadAll();
  void Clear();
  void ClearUnused(const char* extension);
  void ClearUnused();
  void ClearExpired();
  void UpdateTransient();
  void MissingFile(const char* name);
  void WriteNames(const char* path) const;
  const char* Resolve(const char* name) const;
  std::string ResolveMapName(const char* name) const;
  std::string AddResourcePrefix(const char* name, const char* prefix) const;
  void LoadAliases(int option);
  char* ToLower(char* text) const;

private:
  /* 0000 */ std::map<const char*, int, ResourceExtensionLess> m_extensions;
  /* 0008 */ std::vector<const char*> m_prefixes;
  /* 0014 */ std::vector<CRes*> m_prototypes;
  /* 0020 */ std::vector<std::map<const myGPack::PakName*, CRes*, ResourceNameLess>> m_resources;
  /* 002C */ CRITICAL_SECTION m_lock;
  /* 0044 */ std::map<std::string, std::string> m_aliases;
  /* 004C */ std::uint32_t unknown_004C;
  /* 0050 */ std::uint32_t unknown_0050;
  /* 0054 */ std::uint32_t unknown_0054;
  /* 0058 */ std::uint32_t unknown_0058;
  /* 005C */ std::uint32_t unknown_005C;
  /* 0060 */ std::uint32_t unknown_0060;
  /* 0064 */ std::uint32_t unknown_0064;
  /* 0068 */ std::uint32_t unknown_0068;
  /* 006C */ std::uint32_t unknown_006C;
  /* 0070 */ std::uint32_t unknown_0070;
  /* 0074 */ std::uint32_t unknown_0074;
  /* 0078 */ std::uint32_t unknown_0078;
  /* 007C */ std::uint32_t unknown_007C;
  /* 0080 */ std::uint32_t unknown_0080;
  /* 0084 */ std::uint32_t unknown_0084;
  /* 0088 */ std::uint32_t unknown_0088;
  /* 008C */ std::uint32_t unknown_008C;
  /* 0090 */ std::vector<CRes*> m_transient;
  void ReleaseResources();
  void EraseTransient(CRes* resource);
  CRes* LoadNamed(const char* name);
  ResourceMgr(const ResourceMgr&) = delete;
  ResourceMgr& operator=(const ResourceMgr&) = delete;
};

extern unsigned g_resourceReuseDelay;
extern unsigned char g_lowercaseTable[256];

#endif
