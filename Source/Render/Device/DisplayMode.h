#ifndef RAGNAROK_SOURCE_RENDER_DEVICE_DISPLAYMODE_H
#define RAGNAROK_SOURCE_RENDER_DEVICE_DISPLAYMODE_H

#include <cstddef>
#include <string>
#include <vector>
#include <windows.h>

struct RenderResolutionInfo {
  /* 0000 */ unsigned width = 0;
  /* 0004 */ unsigned height = 0;
  /* 0008 */ unsigned bitsPerPixel = 0;
  /* 000C */ std::string description;

  bool Matches(const RenderResolutionInfo& other) const;
};

std::vector<RenderResolutionInfo> EnumerateDisplayModes(int backend, unsigned deviceIndex);

std::vector<RenderResolutionInfo> EnumerateDisplayModesDX7(unsigned deviceIndex);

std::vector<RenderResolutionInfo> EnumerateDisplayModesDX9(UINT adapter);

LSTATUS SaveDisplayDeviceSettings();

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RenderResolutionInfo) == 36);
static_assert(offsetof(RenderResolutionInfo, height) == 0x0004);
static_assert(offsetof(RenderResolutionInfo, bitsPerPixel) == 0x0008);
static_assert(offsetof(RenderResolutionInfo, description) == 0x000C);
#endif

#endif
