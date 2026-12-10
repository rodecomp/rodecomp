#pragma once

#include "Client/Mode/CGameMode.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/EffectActors.h"
#include "Resource/ResourceMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Actors/Item.h"
#include "Contents/Actors/GameActor.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/World/World.h"
#include "Contents/Effects/Skills/ArrowEffect.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Effects/Skills/MandraAttackEffect.h"
#include "Contents/Effects/Core/MsgEffect.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "UI/Guild/UIEmblemWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/HexString.h"
#include "Contents/World/WorldModelLoading.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Models/ModelActor.h"
#include "Render/Textures/TextureCache.h"
#include "Contents/Movies/BinkMovies.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/ActorPickNode.h"
#include "Client/Input/Mouse.h"
#include "Client/Replay/Replay.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "File/ShortcutFilename.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Text/UINameBalloonText.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <vector>
#include "Contents/Guild/GuildInfo.h"
#include "Resource/MSGSTRINGID.h"

template void std::list<std::uint32_t>::push_back(const std::uint32_t&);

template __declspec(noinline) std::string std::operator+(std::string&&, std::string&&);

template <>
// OFFSET: 0x00CEF3E0
// FUNCTION: fn_21394
constexpr auto std::vector<int,std::allocator<int> >::erase(const_iterator _First, const_iterator _Last) noexcept -> iterator {
  const pointer _Firstptr = _First._Ptr;
  const pointer _Lastptr = _Last._Ptr;
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;

  if (_Firstptr != _Lastptr) {
    _Orphan_range(_Firstptr, _Mylast);

    const pointer _Newlast = std::_Move_unchecked(_Lastptr, _Mylast, _Firstptr);
    _Destroy(_Newlast, _Mylast);
    _Mylast = _Newlast;
  }

  return iterator(_Firstptr, std::addressof(_My_data));
}

#include <vector>
template __declspec(noinline) C3dActor** std::allocator<C3dActor*>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<C3dActor*>::_Change_array(C3dActor** const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x00AC5240
// FUNCTION: fn_17636
constexpr auto std::vector<C3dActor *,std::allocator<C3dActor *> >::_Emplace_reallocate<C3dActor * const &>(const pointer _Whereptr, C3dActor * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<C3dActor * const &>(_Val));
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

