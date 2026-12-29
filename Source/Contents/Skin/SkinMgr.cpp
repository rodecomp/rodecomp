#include "Contents/Skin/SkinMgr.h"
#include "File/DirectoryRemoval.h"

#include <cstdio>
#include <io.h>
#include "Client/Application/Launcher.h"

// OFFSET: 0x0046F3F0
// FUNCTION: fn_49228
// GLOBAL: gl_24634
CSkinMgr g_skinInfo;

// OFFSET: 0x0046F4F0
// FUNCTION: fn_49066
// GLOBAL: gl_24583
std::string g_defaultSkinPrefix = "<Basic Skin>";

// OFFSET: 0x007E0BE0
// FUNCTION: fn_48894
void RemoveTempSkinDirectory() {
  char directory[2048];
  std::sprintf(directory, "%s\\_tmpskin_", g_applicationDirectory);

  if (_access(directory, 0) == 0) {
    RemoveDirectoryTree(directory);
  }
}

// OFFSET: 0x007E09D0
// FUNCTION: fn_45445
CSkinMgr::CSkinMgr() {
  this->m_name = g_defaultSkinPrefix;
}

// OFFSET: 0x007E0AD0
// FUNCTION: fn_09681
CSkinMgr::~CSkinMgr() {
  RemoveTempSkinDirectory();
}
