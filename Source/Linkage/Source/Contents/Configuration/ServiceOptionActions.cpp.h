#pragma once

#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skin/SkinMgr.h"
#include "File/File.h"
#include "Contents/Sound/SoundMgr.h"
#include "File/ResourcePath.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourcePreload.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Items/UIItemWnd.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Contents/World/World.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Session/Session.h"
#include "Network/Packets/ClientOptionPacket.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Text/UITransBalloonText.h"
#include "Script/LuaInstance.h"
#include "Script/LuaScript.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Singleton.h"
#include "Utility/Text/StringUtil.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "UI/Navigation/UIMinimapZoomWnd.h"
extern "C" {
#include <lua.h>
}
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <functional>
#include <unordered_map>

template <>
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::function<void __cdecl(int,bool,bool,int,int)>>>>>>>::_Assign_grow(const size_type, const value_type);
template <>
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::function<void __cdecl(void)>>>>>>>::_Assign_grow(const size_type, const value_type);
#include <list>
#include <optional>
#include <utility>
#include <string>
#include <vector>
#include <windows.h>
#include <timeapi.h>
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"

template __forceinline void std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>::_Free_non_head<std::allocator<std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>>>(std::allocator<std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>>&, std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>*) noexcept;
template __forceinline void std::_List_node<std::pair<const int, std::function<void()>>, void*>::_Free_non_head<std::allocator<std::_List_node<std::pair<const int, std::function<void()>>, void*>>>(std::allocator<std::_List_node<std::pair<const int, std::function<void()>>, void*>>&, std::_List_node<std::pair<const int, std::function<void()>>, void*>*) noexcept;
template __forceinline std::_Hash_find_last_result<std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>*> std::_Hash<std::_Umap_traits<int, std::function<void(int, bool, bool, int, int)>, std::_Uhash_compare<int, std::hash<int>, std::equal_to<int>>, std::allocator<std::pair<const int, std::function<void(int, bool, bool, int, int)>>>, false>>::_Find_last<int>(const int&, const std::size_t) const;
template __forceinline std::_Hash_find_last_result<std::_List_node<std::pair<const int, std::function<void()>>, void*>*> std::_Hash<std::_Umap_traits<int, std::function<void()>, std::_Uhash_compare<int, std::hash<int>, std::equal_to<int>>, std::allocator<std::pair<const int, std::function<void()>>>, false>>::_Find_last<int>(const int&, const std::size_t) const;
template __forceinline bool std::operator==(const std::string&, const char* const);
using GameSettingsActionIterator = std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::function<void(int, bool, bool, int, int)>>>>>;
using GameSettingsFunctionIterator = std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::function<void()>>>>>;
template __forceinline void std::fill(GameSettingsActionIterator* const, GameSettingsActionIterator* const, const GameSettingsActionIterator&);
template __forceinline void std::fill(GameSettingsFunctionIterator* const, GameSettingsFunctionIterator* const, const GameSettingsFunctionIterator&);

// OFFSET: 0x006C32F0
// FUNCTION: fn_06336
template <>
template <>
std::function<void()>& std::function<void()>::operator=<void (&)(), 0>(void (&_Func)()) {
  function(std::forward<void (&)()>(_Func)).swap(*this);
  return *this;
}

template <>
template <>
// OFFSET: 0x006C3800
// FUNCTION: fn_06344
inline auto std::_Hash<std::_Umap_traits<int,std::function<void __cdecl(void)>,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,std::function<void __cdecl(void)> > >,0> >::_Try_emplace<int>(int&& _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,std::function<void __cdecl(void)>,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,std::function<void __cdecl(void)> > >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

// OFFSET: 0x006C3B00
// FUNCTION: fn_06347
template <>
std::string std::format<const char*, const char*, int&, int&>(const std::_Fmt_string<const char*, const char*, int&, int&> _Fmt, const char*&& _Arg0, const char*&& _Arg1, int& _Arg2, int& _Arg3) {
  return std::vformat(_Fmt._Str, std::make_format_args(_Arg0, _Arg1, _Arg2, _Arg3));
}

template <>
// OFFSET: 0x006C6C40
// FUNCTION: fn_06407
inline void std::_Func_class<void>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}

template <>
// OFFSET: 0x006C6DA0
// FUNCTION: fn_06408
inline void std::_Func_class<void,int,bool,bool,int,int>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}
