#pragma once

#include <vector>

struct NaviLink;

template <>
// OFFSET: 0x00B88310
// FUNCTION: fn_19367
constexpr std::vector<NaviLink>::~vector() noexcept {
  this->_Tidy();
}

#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/FormatString.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <shlwapi.h>

template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) std::vector<char>::vector(const std::size_t, const char&, const std::allocator<char>&);
template __declspec(noinline) void std::vector<PathCell>::push_back(const PathCell&);
template __declspec(noinline) void std::_Destroy_range<std::allocator<NaviRouteLine>>(NaviRouteLine*, NaviRouteLine* const, std::allocator<NaviRouteLine>&) noexcept;

// OFFSET: 0x00B881F0
// FUNCTION: fn_19365
template <>
constexpr std::vector<CNavi_Link *, std::allocator<CNavi_Link *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B88280
// FUNCTION: fn_19366
template <>
constexpr std::vector<CNaviInfo *, std::allocator<CNaviInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B883A0
// FUNCTION: fn_19368
template <>
constexpr std::vector<NavigationTarget, std::allocator<NavigationTarget>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B88450
// FUNCTION: fn_19369
template <>
constexpr std::vector<NaviDataEntry, std::allocator<NaviDataEntry>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00B92B20
// FUNCTION: fn_19555
template <>
constexpr std::vector<NaviRouteLine, std::allocator<NaviRouteLine>>::~vector() noexcept {
  this->_Tidy();
}
