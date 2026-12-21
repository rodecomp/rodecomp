#pragma once

#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include <map>

#include <cstddef>
#include <string>

#include <list>
#include <vector>
#include "Contents/Jobs/JobId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Skills/SkillId.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Skills/GravityControlEffect.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Skills/SkillEffects.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Render/Renderer.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ActionResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Models/ModelAnimation.h"
#include "Utility/Math/ClientAngles.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Resource/World/TerrainResource.h"
#include "Script/LuaScript.h"
#include "Utility/Text/StringUtil.h"
#include <windows.h>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <timeapi.h>
#include <format>
#include <string_view>
#include <utility>

template <>
// OFFSET: 0x00714000
// FUNCTION: fn_07254
inline void std::list<CEZ2STRParticle *,std::allocator<CEZ2STRParticle *> >::push_back(value_type&& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, std::move(_Val));
}

template <>
// OFFSET: 0x00714CC0
// FUNCTION: fn_07262
inline CFromTheAbyssEffect::AbyssWave & std::map<__int64,CFromTheAbyssEffect::AbyssWave,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssWave> > >::operator[](__int64 const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00714DD0
// FUNCTION: fn_07263
inline CFromTheAbyssEffect::AbyssParticle & std::map<__int64,CFromTheAbyssEffect::AbyssParticle,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> > >::operator[](__int64 const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x0071B6A0
// FUNCTION: fn_07314
constexpr void std::vector<CEZ2STRParticle *,std::allocator<CEZ2STRParticle *> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}

template <>
// OFFSET: 0x0071F540
// FUNCTION: fn_07343
inline void std::list<CParticle *,std::allocator<CParticle *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template <>
// OFFSET: 0x007163E0
// FUNCTION: fn_07272
std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const,CFromTheAbyssEffect::AbyssWave>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const,CFromTheAbyssEffect::AbyssWave>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

// OFFSET: 0x00714120
// FUNCTION: fn_07256
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle>,void *> > >(std::allocator<std::_Tree_node<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00714190
// FUNCTION: fn_07257
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssWave,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssWave> >,0> >::_Find_lower_bound<__int64>(const __int64& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssWave,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssWave> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
      _Result._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Result._Location._Child = std::_Tree_child::_Left;
      _Result._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }

  return _Result;
}

// OFFSET: 0x007141F0
// FUNCTION: fn_07258
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssParticle,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> >,0> >::_Find_lower_bound<__int64>(const __int64& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<__int64,CFromTheAbyssEffect::AbyssParticle,std::less<__int64>,std::allocator<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
      _Result._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Result._Location._Child = std::_Tree_child::_Left;
      _Result._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }

  return _Result;
}

template __forceinline void std::vector<CEZ2STRParticle*>::_Change_array(CEZ2STRParticle** const, const std::size_t, const std::size_t);


template <>
template <>
// OFFSET: 0x005A2710
// FUNCTION: fn_03116
constexpr auto std::vector<CEZ2STRParticle *,std::allocator<CEZ2STRParticle *> >::_Emplace_reallocate<CEZ2STRParticle * const &>(const pointer _Whereptr, CEZ2STRParticle * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<CEZ2STRParticle * const &>(_Val));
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
template <>
// OFFSET: 0x006FB120
// FUNCTION: fn_06902
constexpr auto std::vector<CParticle *,std::allocator<CParticle *> >::_Emplace_reallocate<CParticle * const &>(const pointer _Whereptr, CParticle * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<CParticle * const &>(_Val));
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

// OFFSET: 0x0070C470
// FUNCTION: fn_07134
template <>
inline std::string std::format<const char*>(const std::_Fmt_string<const char*> _Fmt, const char*&& _Arg0) {
  return std::vformat(_Fmt._Str, std::make_format_args(_Arg0));
}

template <>
template <>
// OFFSET: 0x00718420
// FUNCTION: fn_07293
inline auto std::list<CEZ2STRParticle *,std::allocator<CEZ2STRParticle *> >::_Emplace<CEZ2STRParticle * const &>(const _Nodeptr _Where, CEZ2STRParticle * const & _Val) -> _Nodeptr {
  size_type& _Mysize = _Mypair._Myval2._Mysize;
  if (_Mysize == max_size()) {
    std::_Xlength_error("list too long");
  }

  std::_List_node_emplace_op2<_Alnode> _Op{_Getal(), std::forward<CEZ2STRParticle * const &>(_Val)};
  ++_Mysize;
  return _Op._Transfer_before(_Where);
}

// OFFSET: 0x007165F0
// FUNCTION: fn_07273
template <>
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const ,CFromTheAbyssEffect::AbyssParticle> > >::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept -> _Nodeptr {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == std::_Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

template <>
// OFFSET: 0x007120B0
// FUNCTION: fn_49400
constexpr std::_Alloc_construct_ptr<std::allocator<std::_List_node<CParticle*, void*>>>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}

template <>
// OFFSET: 0x00712100
// FUNCTION: fn_49401
inline std::_List_node_emplace_op2<std::allocator<std::_List_node<CParticle*, void*>>>::~_List_node_emplace_op2() {
  if (this->_Ptr != pointer{}) {
    _Alnode_traits::destroy(this->_Al, std::addressof(this->_Ptr->_Myval));
  }
}
