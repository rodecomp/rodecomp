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
#include <list>
#include <optional>
#include <utility>
#include <string>
#include <vector>
#include <windows.h>
#include <timeapi.h>
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"

template <>
// OFFSET: 0x006C2F90
// FUNCTION: fn_06331
constexpr auto std::vector<GameSettingsOption,std::allocator<GameSettingsOption> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template CGameSettingsMgr* Singleton<CGameSettingsMgr>::GetInstance();
template __forceinline void std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>::_Free_non_head<std::allocator<std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>>>(std::allocator<std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>>&, std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>*) noexcept;
template __forceinline void std::_List_node<std::pair<const int, std::function<void()>>, void*>::_Free_non_head<std::allocator<std::_List_node<std::pair<const int, std::function<void()>>, void*>>>(std::allocator<std::_List_node<std::pair<const int, std::function<void()>>, void*>>&, std::_List_node<std::pair<const int, std::function<void()>>, void*>*) noexcept;
template __forceinline std::_Hash_find_last_result<std::_List_node<std::pair<const int, std::function<void(int, bool, bool, int, int)>>, void*>*> std::_Hash<std::_Umap_traits<int, std::function<void(int, bool, bool, int, int)>, std::_Uhash_compare<int, std::hash<int>, std::equal_to<int>>, std::allocator<std::pair<const int, std::function<void(int, bool, bool, int, int)>>>, false>>::_Find_last<int>(const int&, const std::size_t) const;
template __forceinline std::_Hash_find_last_result<std::_List_node<std::pair<const int, std::function<void()>>, void*>*> std::_Hash<std::_Umap_traits<int, std::function<void()>, std::_Uhash_compare<int, std::hash<int>, std::equal_to<int>>, std::allocator<std::pair<const int, std::function<void()>>>, false>>::_Find_last<int>(const int&, const std::size_t) const;
template __forceinline bool std::operator==(const std::string&, const char* const);
template __declspec(noinline) std::list<std::pair<const int, std::function<void()>>>::~list() noexcept;
using GameSettingsActionIterator = std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::function<void(int, bool, bool, int, int)>>>>>;
using GameSettingsFunctionIterator = std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::function<void()>>>>>;
template __forceinline void std::fill(GameSettingsActionIterator* const, GameSettingsActionIterator* const, const GameSettingsActionIterator&);
template __forceinline void std::fill(GameSettingsFunctionIterator* const, GameSettingsFunctionIterator* const, const GameSettingsFunctionIterator&);
template __declspec(noinline) std::list<std::pair<const int, std::function<void(int, bool, bool, int, int)>>>::~list() noexcept;

template <>
// OFFSET: 0x006C2B10
// FUNCTION: fn_06326
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::function<void __cdecl(int,bool,bool,int,int)>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  auto& _Alvec = _Mypair._Get_first();
  if (_Oldsize < _Cells) {
    const auto _Newvec = _Alvec.allocate(_Cells);
    if (_Oldsize != 0) {
      _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
      _Alvec.deallocate(_Mypair._Myval2._Myfirst, _Oldsize);
    }

    _Mypair._Myval2._Myfirst = _Newvec;
    const auto _Newend = _Newvec + _Cells;
    _Mypair._Myval2._Mylast = _Newend;
    _Mypair._Myval2._Myend = _Newend;
    std::uninitialized_fill(_Newvec, _Newend, _Val);
  } else {
    std::fill(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast, _Val);
  }
}

template <>
// OFFSET: 0x006C2C60
// FUNCTION: fn_06327
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::function<void __cdecl(void)>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  auto& _Alvec = _Mypair._Get_first();
  if (_Oldsize < _Cells) {
    const auto _Newvec = _Alvec.allocate(_Cells);
    if (_Oldsize != 0) {
      _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
      _Alvec.deallocate(_Mypair._Myval2._Myfirst, _Oldsize);
    }

    _Mypair._Myval2._Myfirst = _Newvec;
    const auto _Newend = _Newvec + _Cells;
    _Mypair._Myval2._Mylast = _Newend;
    _Mypair._Myval2._Myend = _Newend;
    std::uninitialized_fill(_Newvec, _Newend, _Val);
  } else {
    std::fill(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast, _Val);
  }
}

// OFFSET: 0x006C0370
// FUNCTION: fn_06303
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<int const, std::function<void __cdecl(int, bool, bool, int, int)>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

// OFFSET: 0x006C0400
// FUNCTION: fn_06304
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<int const, std::function<void __cdecl(void)>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

// OFFSET: 0x006C08A0
// FUNCTION: fn_06308
template <>
constexpr std::vector<GameSettingsOption, std::allocator<GameSettingsOption>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x006BF820
// FUNCTION: fn_06295
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,bool,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,bool> >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,bool,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,bool> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x006C0610
// FUNCTION: fn_06306
template <>
std::list<std::pair<const int, std::function<void(int, bool, bool, int, int)>>>::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x006C06C0
// FUNCTION: fn_06307
template <>
std::list<std::pair<const int, std::function<void()>>>::~list() noexcept {
  _Tidy();
}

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
// OFFSET: 0x006BF910
// FUNCTION: fn_06296
constexpr void std::vector<GameSettingsOption,std::allocator<GameSettingsOption> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

template <>
template <>
// OFFSET: 0x006BFB10
// FUNCTION: fn_06297
inline auto std::_Hash<std::_Umap_traits<int,bool,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,bool> >,0> >::_Try_emplace<int const &>(int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,bool,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,bool> >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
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
// OFFSET: 0x006BF7A0
// FUNCTION: fn_06294
constexpr void std::_Destroy_range<std::allocator<GameSettingsOption> >(std::_Alloc_ptr_t<std::allocator<GameSettingsOption> > _First, const std::_Alloc_ptr_t<std::allocator<GameSettingsOption> > _Last, std::allocator<GameSettingsOption>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<GameSettingsOption> >::destroy(_Al, std::_Unfancy(_First));
  }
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
