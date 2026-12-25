#pragma once

#include <cstddef>
#include <string>
#include "Contents/Configuration/ServiceOptions.h"
#include "Render/DX9/DeviceOwnerDX9.h"
#include "Render/DX9/RenderSystemDX9.h"
#include "Render/Device/RenderAdapter.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Device/DeviceSelection.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include <atlbase.h>
#include <cstring>
#include <vector>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

template <>
// OFFSET: 0x00569A10
// FUNCTION: fn_02269
constexpr std::vector<RenderAdapterInfo,std::allocator<RenderAdapterInfo> >::~vector() noexcept {
  _Tidy();
}
template __forceinline std::basic_string<char>::~basic_string();
