#include "Contents/Sound/MilesShutdown.h"

#include <cstdlib>

extern "C" void __stdcall AIL_shutdown();

namespace {
  // OFFSET: 0x00401090
  // FUNCTION: fn_45443
  void ShutdownMilesAtExit() {
    AIL_shutdown();
  }
}

// OFFSET: 0x00401080
// FUNCTION: fn_00020
int RegisterMilesShutdown() {
  std::atexit(&ShutdownMilesAtExit);
  return 0;
}
