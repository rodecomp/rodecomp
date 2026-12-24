#pragma once

#include "Render/Primitives/RenderPrimitivePool.h"
#include <new>
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Jobs/JobId.h"
#include "Render/Primitives/RenderQueues.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Resource/Resource.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Renderer.h"
#include "Contents/Actors/GroundScope.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Render/Projection/RenderProjection.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Resource/Effects/EZeffectResource.h"
#include "Resource/World/TerrainResource.h"
#include "Render/Textures/Texture.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Actors/Npc.h"
#include "Render/Primitives/TextureQuad.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Client/Application/ErrorDialog.h"
#include "Render/DeviceContext/DCSurface.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>

template <>
template <>
// OFFSET: 0x00BF8270
// FUNCTION: fn_20004
constexpr auto std::vector<float,std::allocator<float> >::_Emplace_reallocate<float>(const pointer _Whereptr, float&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<float>(_Val0));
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
// OFFSET: 0x00C40DF0
// FUNCTION: fn_20131
inline auto std::list<CEffectPrim *,std::allocator<CEffectPrim *> >::erase(const const_iterator _First, const const_iterator _Last) noexcept -> iterator {
  std::_Adl_verify_range(_First, _Last);
  return _Make_iter(_Unchecked_erase(_First._Ptr, _Last._Ptr));
}
#include <string>
template __forceinline std::basic_string<char>::~basic_string();
