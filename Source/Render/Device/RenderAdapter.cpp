#include "Contents/Configuration/ServiceOptions.h"
#include "Render/DX9/DeviceOwnerDX9.h"
#include "Render/DX9/RenderSystemDX9.h"
#include "Render/Device/RenderAdapter.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Device/DeviceSelection.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "UI/GameSettings/GameSettingsUI.h"

#include <cstring>

// OFFSET: 0x005699A0
// FUNCTION: fn_02268
RenderSystemHolder::RenderSystemHolder() : system(nullptr) {
}

// OFFSET: 0x00569F20
// FUNCTION: fn_02275
CSurface* RenderSystemHolder::CreateSurface(std::uint32_t width, std::uint32_t height) {
  return this->system ? this->system->CreateSurface(width, height) : nullptr;
}

// OFFSET: 0x00569FF0
// FUNCTION: fn_02283
std::vector<RenderAdapterInfo> EnumerateRenderAdapters(int backend) {
  switch (backend) {
  case RENDER_BACKEND_DX7:
    return EnumerateAdaptersDX7();
  case RENDER_BACKEND_DX9:
    return EnumerateAdaptersDX9();
  default:
    return {};
  }
}

// OFFSET: 0x00569DA0
// FUNCTION: fn_02271
bool RenderAdapterInfo::Matches(const RenderAdapterInfo& selected) const {
  if (this->backend != selected.backend) {
    return false;
  }

  switch (this->backend) {
  case RENDER_BACKEND_DX7:
    return std::memcmp(&this->drawGuid, &selected.drawGuid, sizeof(GUID)) == 0 && std::memcmp(&this->renderGuid, &selected.renderGuid, sizeof(GUID)) == 0;
  case RENDER_BACKEND_DX9:
    return std::memcmp(&this->deviceGuid, &selected.deviceGuid, sizeof(GUID)) == 0 && this->deviceName == selected.deviceName;
  default:
    return false;
  }
}

// OFFSET: 0x0056A0F0
// FUNCTION: fn_02284
RenderAdapterInfo SelectedRenderAdapter() {
  RenderAdapterInfo selected;
  selected.backend = g_configuredRenderBackend;

  if (selected.backend == RENDER_BACKEND_DEFAULT) {
    selected.backend = RenderSystemHolder::PreferredBackend();
  }

  switch (selected.backend) {
  case RENDER_BACKEND_DX7:
    selected.drawGuid = g_guidDriver;
    selected.renderGuid = g_guidDevice;
    break;
  case RENDER_BACKEND_DX9:
    selected.deviceGuid = g_configuredDeviceGuid;
    selected.deviceName = g_configuredDeviceName;
    break;
  }

  return selected;
}
