#include "Resource/ResourceMgr.h"
#include "File/File.h"

#include <cstdlib>
#include <cstring>
#include <map>
#include <string>

// OFFSET: 0x00AEFAE0
// FUNCTION: fn_18184
std::string ResourceMgr::AddResourcePrefix(const char* name, const char* prefix) const {
  if (std::strncmp(name, prefix, std::strlen(prefix)) != 0) {
    return std::string(prefix) + std::string(name);
  }

  return name;
}

// OFFSET: 0x00AEF3A0
// FUNCTION: fn_18179
std::string ResourceMgr::ResolveMapName(const char* name) const {
  std::string filename(name);
  filename += ".gat";
  const char* resolved = this->Resolve(filename.c_str());
  const char* extension = std::strstr(resolved, ".gat");
  std::string mapName(resolved, extension);
  return mapName;
}
