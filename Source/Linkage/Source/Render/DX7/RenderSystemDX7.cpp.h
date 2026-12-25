#pragma once
class CSurface;
#include <memory>
template <>
inline std::shared_ptr<CSurface>& std::shared_ptr<CSurface>::operator=(shared_ptr&& _Right) noexcept;

#include "Render/Device/RenderAdapter.h"

#include <vector>
#include "Render/DX7/RenderSystemDX7.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Render/DX7/DeviceOwnerDX7.h"
#include "Render/DX7/DirectDrawEnumeration.h"
#include "Render/DX7/SurfaceDX7.h"
#include "Render/DX7/TextureAllocationDX7.h"
#include "Render/DX7/TextureDX7.h"
#include "Render/Device/DeviceSelection.h"
#include <new>

extern template std::vector<RenderAdapterInfo>::~vector();
template __declspec(noinline) std::shared_ptr<CSurface>& std::shared_ptr<CSurface>::operator=(std::shared_ptr<CSurface>&&) noexcept;
template __declspec(noinline) std::shared_ptr<CSurface>& std::shared_ptr<CSurface>::operator=<CSurfaceDX7>(std::shared_ptr<CSurfaceDX7>&&) noexcept;


template <>
// OFFSET: 0x0056B3F0
// FUNCTION: fn_02312
inline std::shared_ptr<CSurface>& std::shared_ptr<CSurface>::operator=(shared_ptr&& _Right) noexcept {
  shared_ptr(std::move(_Right)).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x0056B2C0
// FUNCTION: fn_49437
inline std::unique_ptr<CTextureDX7>::~unique_ptr() noexcept {
  if (get()) {
    get_deleter()(get());
  }
}

// OFFSET: 0x0056B290
// FUNCTION: fn_52643
template std::shared_ptr<CSurface>::~shared_ptr() noexcept;
