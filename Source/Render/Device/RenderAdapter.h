#ifndef RAGNAROK_SOURCE_RENDER_DEVICE_RENDERADAPTER_H
#define RAGNAROK_SOURCE_RENDER_DEVICE_RENDERADAPTER_H

#include "Render/Device/RenderBackends.h"

#include <cstddef>
#include <string>
#include <vector>
#include <windows.h>

class DeviceOwnerDX9;

struct RenderAdapterInfo {
  /* 0000 */ int backend = RENDER_BACKEND_DEFAULT;
  /* 0004 */ UINT ordinal = 0;
  /* 0008 */ std::string description;
  /* 0020 */ GUID drawGuid{};
  /* 0030 */ GUID renderGuid{};
  /* 0040 */ GUID deviceGuid{};
  /* 0050 */ std::string deviceName;

  __declspec(noinline) bool Matches(const RenderAdapterInfo& selected) const;
};

RenderAdapterInfo SelectedRenderAdapter();
std::vector<RenderAdapterInfo> EnumerateRenderAdapters(int backend);
std::vector<RenderAdapterInfo> EnumerateAdaptersDX7();
std::vector<RenderAdapterInfo> EnumerateAdaptersDX9();
#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RenderAdapterInfo) == 104);
static_assert(offsetof(RenderAdapterInfo, ordinal) == 0x0004);
static_assert(offsetof(RenderAdapterInfo, description) == 0x0008);
static_assert(offsetof(RenderAdapterInfo, drawGuid) == 0x0020);
static_assert(offsetof(RenderAdapterInfo, renderGuid) == 0x0030);
static_assert(offsetof(RenderAdapterInfo, deviceGuid) == 0x0040);
static_assert(offsetof(RenderAdapterInfo, deviceName) == 0x0050);
#endif

#endif
