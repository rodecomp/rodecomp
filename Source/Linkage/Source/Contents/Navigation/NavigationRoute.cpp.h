#pragma once
struct NaviRouteLine;
#include <xmemory>
template <>
constexpr void std::_Destroy_range<std::allocator<NaviRouteLine> >(NaviRouteLine* _First, NaviRouteLine* const _Last, std::allocator<NaviRouteLine>& _Al) noexcept;

#include <cstddef>
#include <string>
#include "Contents/Navigation/NavigationManager.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Tables/MessageTable.h"
#include "Utility/Text/FormatString.h"
#include "Client/Application/Registry.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Resource/ResourceMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Window/UIWindow.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/CashShop/UIPayConfirmWnd.h"
#include "Client/Application/RegistryKey.h"
#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include <vector>

template <>
// OFFSET: 0x00B8ACC0
// FUNCTION: fn_19404
constexpr void std::_Destroy_range<std::allocator<NavigationTarget> >(NavigationTarget* _First, NavigationTarget* const _Last, std::allocator<NavigationTarget>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<NavigationTarget>>::destroy(_Al, std::_Unfancy(_First));
  }
}

extern template bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
extern template std::string& std::string::operator=(std::string&&) noexcept;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template __declspec(noinline) void std::vector<NavigationTarget>::push_back(const NavigationTarget&);
template __forceinline void std::_Destroy_range(NavigationTarget*, NavigationTarget* const, std::allocator<NavigationTarget>&) noexcept;


template <>
template <>
// OFFSET: 0x005BEE70
// FUNCTION: fn_03490
constexpr void std::vector<char,std::allocator<char> >::_Resize_reallocate<char>(const size_type _Newsize, char const& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}

template __declspec(noinline) CNavi_Link** std::allocator<CNavi_Link*>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<CNavi_Link*>::_Change_array(CNavi_Link** const, const std::size_t, const std::size_t);


template <>
template <>
// OFFSET: 0x00B87830
// FUNCTION: fn_19356
constexpr auto std::vector<CNavi_Link *,std::allocator<CNavi_Link *> >::_Emplace_reallocate<CNavi_Link * const &>(const pointer _Whereptr, CNavi_Link * const & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<CNavi_Link * const &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
// OFFSET: 0x00B8AAB0
// FUNCTION: fn_19402
constexpr void std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::push_back(const value_type& _Val) {
  emplace_back(_Val);
}

template <>
// OFFSET: 0x00B90600
// FUNCTION: fn_19521
constexpr void std::vector<NaviLink,std::allocator<NaviLink> >::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
template <>
// OFFSET: 0x00B90B70
// FUNCTION: fn_19538
constexpr auto std::vector<NaviRouteLine,std::allocator<NaviRouteLine> >::_Emplace_reallocate<NaviRouteLine const &>(const pointer _Whereptr, NaviRouteLine const & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<NaviRouteLine const &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
// OFFSET: 0x00BA1820
// FUNCTION: fn_19653
constexpr void std::vector<NaviRouteLine,std::allocator<NaviRouteLine> >::push_back(value_type&& _Val) {
  emplace_back(std::move(_Val));
}

#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Tables/MessageTable.h"
#include "Utility/Text/FormatString.h"
#include "Client/Application/Registry.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Resource/ResourceMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Window/UIWindow.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/CashShop/UIPayConfirmWnd.h"
#include "Client/Application/RegistryKey.h"
#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"

template __declspec(noinline) NaviLink* std::allocator<NaviLink>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<NaviLink>::_Change_array(NaviLink* const, const std::size_t, const std::size_t);


template <>
template <>
// OFFSET: 0x00B90CF0
// FUNCTION: fn_19539
constexpr auto std::vector<NaviLink,std::allocator<NaviLink> >::_Emplace_reallocate<NaviLink>(const pointer _Whereptr, NaviLink&& _Val0) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<NaviLink>(_Val0));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
// OFFSET: 0x00B93010
// FUNCTION: fn_19559
constexpr auto std::vector<char,std::allocator<char> >::operator=(vector&& _Right) noexcept -> vector& {
  if (this != std::addressof(_Right)) {
    _Move_assign(_Right, std::_Choose_pocma<_Alty>{});
  }

  return *this;
}

#include "Contents/Navigation/NavigationManager.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Tables/MessageTable.h"
#include "Utility/Text/FormatString.h"
#include "Client/Application/Registry.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Resource/ResourceMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Window/UIWindow.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/CashShop/UIPayConfirmWnd.h"
#include "Client/Application/RegistryKey.h"
#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"

template <>
// OFFSET: 0x00B8A640
// FUNCTION: fn_19392
constexpr void std::vector<NavigationTarget,std::allocator<NavigationTarget> >::_Destroy(pointer _First, pointer _Last) {
  std::_Destroy_range(_First, _Last, _Getal());
}

template <>
template <>
// OFFSET: 0x00B87B40
// FUNCTION: fn_19358
constexpr auto std::vector<char,std::allocator<char> >::_Emplace_reallocate<char>(const pointer _Whereptr, char&& _Val0) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<char>(_Val0));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template <>
// OFFSET: 0x005BDA40
// FUNCTION: fn_03477
constexpr __declspec(allocator) std::string* std::allocator<std::string>::allocate(const std::size_t _Count) {
  return static_cast<std::string*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template __declspec(noinline) std::string* std::allocator<std::string>::allocate(const std::size_t);


template <>
template <>
// OFFSET: 0x0099AD50
// FUNCTION: fn_13545
constexpr auto std::vector<NaviCell>::_Emplace_reallocate<const NaviCell&>(const pointer _Whereptr, const NaviCell& _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<NaviCell const&>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

template __declspec(noinline) NaviCell* std::allocator<NaviCell>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<NaviCell>::_Change_array(NaviCell* const, const std::size_t, const std::size_t);
template __declspec(noinline) void std::vector<NaviCell>::_Umove_if_noexcept(NaviCell*, NaviCell*, NaviCell*);
template __declspec(noinline) NaviCell* std::vector<NaviCell>::_Umove(NaviCell*, NaviCell*, NaviCell*);
template __declspec(noinline) NaviCell* std::vector<NaviCell>::_Emplace_reallocate<const NaviCell&>(NaviCell* const, const NaviCell&);


template <>
// OFFSET: 0x00B90AF0
// FUNCTION: fn_19537
constexpr void std::_Destroy_range<std::allocator<NaviRouteLine> >(NaviRouteLine* _First, NaviRouteLine* const _Last, std::allocator<NaviRouteLine>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<NaviRouteLine>>::destroy(_Al, std::_Unfancy(_First));
  }
}
