#pragma once

#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Particles/CharacterParticleBundle.h"
#include "Contents/Effects/Skills/GravityControlEffect.h"
#include "Contents/Effects/Skills/SkillEffects.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Effects/Skills/AMachineEffect.h"
#include "Contents/Effects/Skills/AcidifiedThrow.h"
#include "Contents/Effects/Particles/AnimatedEmitterEffect.h"
#include "Contents/Effects/Skills/AstralStrikeEffect.h"
#include "Contents/Effects/Skills/AxeBoomerang.h"
#include "Contents/Effects/Skills/BezierArcThrowEffect.h"
#include "Contents/Effects/Skills/BindTrapEffect.h"
#include "Contents/Effects/Skills/BlastForge.h"
#include "Contents/Effects/Skills/CaneOfEvilEyeEffect.h"
#include "Contents/Effects/Skills/CartCannon.h"
#include "Contents/Effects/Core/CellRangeEffect.h"
#include "Contents/Effects/Core/ChangeSizeEffect.h"
#include "Contents/Effects/Skills/ChargingPierceEffect.h"
#include "Contents/Effects/Skills/CherryBlossomEffect.h"
#include "Contents/Effects/Skills/ClimaxEffect.h"
#include "Contents/Effects/Skills/CloudEffect.h"
#include "Contents/Effects/Skills/CloudKillEffect.h"
#include "Contents/Effects/Skills/CommonFloorEffect.h"
#include "Contents/Effects/Skills/Competentia.h"
#include "Contents/Effects/Skills/CresciveBolt.h"
#include "Contents/Effects/Particles/EZ2STREffect.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Effects/Particles/EmitterEffect.h"
#include "Contents/Effects/Skills/EnergyOrbEffect.h"
#include "Contents/Effects/Skills/EvilLandEffect.h"
#include "Contents/Effects/Skills/EvilsPawEffect.h"
#include "Contents/Effects/Skills/FriggSongEffect.h"
#include "Contents/Effects/Skills/FuumaShouakuEffect.h"
#include "Contents/Effects/Skills/HealEffect.h"
#include "Contents/Effects/Skills/JupitelThunderStormEffect.h"
#include "Contents/Effects/Skills/Level150Effect.h"
#include "Contents/Effects/Skills/Level99Effect.h"
#include "Contents/Effects/Skills/Level99Orb1Effect.h"
#include "Contents/Effects/Skills/Level99Orb2Effect.h"
#include "Contents/Effects/Skills/LightSphereEffect.h"
#include "Contents/Effects/Skills/MagicFloorEffect.h"
#include "Contents/Effects/Skills/MapChainEffect.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Effects/Skills/NyanggrassEffect.h"
#include "Contents/Effects/Skills/PowderingEffect.h"
#include "Contents/Effects/Skills/RectUpEffect.h"
#include "Contents/Effects/Skills/RotateItemEffect.h"
#include "Contents/Effects/Skills/RotateLineEffect.h"
#include "Contents/Effects/Skills/ScatterEffect.h"
#include "Contents/Effects/Skills/ShadowExceedEffect.h"
#include "Contents/Effects/Core/ShowEffect.h"
#include "Contents/Effects/Skills/SmokeEffect.h"
#include "Contents/Effects/Skills/SoulCollectEffect.h"
#include "Contents/Effects/Skills/SoulUnityEffect.h"
#include "Contents/Effects/Particles/SpriteEffect.h"
#include "Contents/Effects/Core/SquareRangeEffect.h"
#include "Contents/Effects/Skills/StarEmperorEffect.h"
#include "Contents/Effects/Skills/StormCannonEffect.h"
#include "Contents/Effects/Skills/StormKickEffect.h"
#include "Contents/Effects/Skills/SunStanceEffect.h"
#include "Contents/Effects/Skills/TalismanMarkEffect.h"
#include "Contents/Effects/Skills/TetraBallEffect.h"
#include "Contents/Effects/Skills/ThrowEffects.h"
#include "Contents/Effects/Skills/TriangleShotArrow.h"
#include "Contents/Effects/Skills/ViolentQuakeEffect.h"
#include "Contents/Effects/Skills/WindEffect.h"
#include "Contents/Effects/Core/EffectAllocator.h"

#include <list>
#include "Client/Mode/ModeMessage.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Render/Renderer.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Script/LuaScript.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <new>
#include <string>
#include <vector>

template <>
// OFFSET: 0x00B3BDA0
// FUNCTION: fn_18802
inline void std::list<CEffect *,std::allocator<CEffect *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

namespace {

  template struct CEffectAllocator<CAMachineEffect>;
  template struct CEffectAllocator<CAcidifiedThrow>;
  template struct CEffectAllocator<CAstralStrikeEffect>;
  template struct CEffectAllocator<CAxeBoomerang>;
  template struct CEffectAllocator<CBindTrapEffect>;
  template struct CEffectAllocator<CBlastForge>;
  template struct CEffectAllocator<CCaneOfEvilEyeEffect>;
  template struct CEffectAllocator<CCartCannon>;
  template struct CEffectAllocator<CCellRangeEffect>;
  template struct CEffectAllocator<CChangeSizeEffect>;
  template struct CEffectAllocator<CChargingPierceEffect>;
  template struct CEffectAllocator<CChargingPierceNewEffect>;
  template struct CEffectAllocator<CCherryBlossomEffect>;
  template struct CEffectAllocator<CClimaxEffect>;
  template struct CEffectAllocator<CCloud>;
  template struct CEffectAllocator<CCloudKillEffect>;
  template struct CEffectAllocator<CCommonFloorEffect>;
  template struct CEffectAllocator<CCompetentia>;
  template struct CEffectAllocator<CCresciveBolt>;
  template struct CEffectAllocator<CCrimsonArrowEffect>;
  template struct CEffectAllocator<CCurseOfCubeEffect>;
  template struct CEffectAllocator<CCylinderEffect>;
  template struct CEffectAllocator<CDancingKnifeEffect>;
  template struct CEffectAllocator<CEZ2STREffect>;
  template struct CEffectAllocator<CEZ2STREffectEx>;
  template struct CEffectAllocator<CEmitterEffect>;
  template struct CEffectAllocator<CEnergyOrbEffect>;
  template struct CEffectAllocator<CEternalSlashAttackEffect>;
  template struct CEffectAllocator<CEternalSlashCountEffect>;
  template struct CEffectAllocator<CEvilLandEffect>;
  template struct CEffectAllocator<CEvilsPawEffect>;
  template struct CEffectAllocator<CFallenAngelEffect>;
  template struct CEffectAllocator<CFloralFlareRoad>;
  template struct CEffectAllocator<CFootprintEffect>;
  template struct CEffectAllocator<CFootprintStrEffect>;
  template struct CEffectAllocator<CFriggSongEffect>;
  template struct CEffectAllocator<CFromTheAbyssEffect>;
  template struct CEffectAllocator<CFullScreenEffect>;
  template struct CEffectAllocator<CFuumaShouakuEffect>;
  template struct CEffectAllocator<CGaleStorm>;
  template struct CEffectAllocator<CHawkVumerangEffect>;
  template struct CEffectAllocator<CHealEffect>;
  template struct CEffectAllocator<CItemDropEffect>;
  template struct CEffectAllocator<CJupitelThunderHit>;
  template struct CEffectAllocator<CJupitelThunderStormEffect>;
  template struct CEffectAllocator<CLevel150Effect>;
  template struct CEffectAllocator<CLevel150SubEffect>;
  template struct CEffectAllocator<CLevel99Effect>;
  template struct CEffectAllocator<CLevel99Orb1Effect>;
  template struct CEffectAllocator<CLevel99Orb2Effect>;
  template struct CEffectAllocator<CLightSphereEffect>;
  template struct CEffectAllocator<CMagicFloorEffect>;
  template struct CEffectAllocator<CMapChainEffect>;
  template struct CEffectAllocator<CNewCloudKillEffect>;
  template struct CEffectAllocator<CNyanggrassEffect>;
  template struct CEffectAllocator<CPetitioEffect>;
  template struct CEffectAllocator<CPneumaticusProcellaEffect>;
  template struct CEffectAllocator<CPowderingEffect>;
  template struct CEffectAllocator<CRandomHitEffect>;
  template struct CEffectAllocator<CRandomOptEffect>;
  template struct CEffectAllocator<CRectUpEffect>;
  template struct CEffectAllocator<CRichsCoinEffect>;
  template struct CEffectAllocator<CRootTwistEffect>;
  template struct CEffectAllocator<CRotateItemEffect>;
  template struct CEffectAllocator<CRotateLineEffect>;
  template struct CEffectAllocator<CSavageImpactEffect>;
  template struct CEffectAllocator<CScatterEffect>;
  template struct CEffectAllocator<CServantWeaponEffect>;
  template struct CEffectAllocator<CServantWeaponNewEffect>;
  template struct CEffectAllocator<CSevereRainStorm>;
  template struct CEffectAllocator<CShadowExceed>;
  template struct CEffectAllocator<CShowEffect>;
  template struct CEffectAllocator<CSmokeEffect>;
  template struct CEffectAllocator<CSoulCollectEffect>;
  template struct CEffectAllocator<CSoulUnityEffect>;
  template struct CEffectAllocator<CSpriteEffect>;
  template struct CEffectAllocator<CSpriteMableEffect>;
  template struct CEffectAllocator<CSquareRangeEffect>;
  template struct CEffectAllocator<CStarEmperorEffect>;
  template struct CEffectAllocator<CStemSpearEffect>;
  template struct CEffectAllocator<CStormCannonEffect>;
  template struct CEffectAllocator<CStormKickEffect>;
  template struct CEffectAllocator<CSunStanceEffect>;
  template struct CEffectAllocator<CSvgSpiritEffect>;
  template struct CEffectAllocator<CTalismanMarkEffect>;
  template struct CEffectAllocator<CTetraBallEffect>;
  template struct CEffectAllocator<CThrowItemEffect>;
  template struct CEffectAllocator<CTriangleShotArrow>;
  template struct CEffectAllocator<CTunaPartyEffect>;
  template struct CEffectAllocator<CViolentQuakeEffect>;
  template struct CEffectAllocator<CWarningPlaneEffect>;
  template struct CEffectAllocator<CWindEffect>;
  template struct CEffectAllocator<EffectResourceSwitcher>;
  template struct CEffectAllocator<CAnimatedEmitterEffect>;
  template struct CEffectAllocator<CChopChopClawMarks>;
  template struct CEffectAllocator<CGravityControlEffect>;
  template struct CEffectAllocator<CMeteorEffect>;
  template struct CEffectAllocator<CShadowExceedNew>;
  template struct CEffectAllocator<CSprArrowEffect>;
  template struct CEffectAllocator<CThunderingOrb>;
template struct CEffectAllocator<CWindBomb>;


}

template <>
// OFFSET: 0x00B3B720
// FUNCTION: fn_18797
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,CAllocator *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,CAllocator *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

template <>
// OFFSET: 0x00B3BB40
// FUNCTION: fn_18799
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::vector<CEffect *,std::allocator<CEffect *>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::vector<CEffect *,std::allocator<CEffect *>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

template <>
template <>
// OFFSET: 0x00B18630
// FUNCTION: fn_18454
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,CAllocator *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,CAllocator *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,CAllocator *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,CAllocator *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00B1CED0
// FUNCTION: fn_18555
template <>
std::_Tree<std::_Tmap_traits<int, CAllocator *, std::less<int>, std::allocator<std::pair<int const, CAllocator *>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x00B1D980
// FUNCTION: fn_18560
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::list<CEffect *,std::allocator<CEffect *>>>>>,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::list<CEffect *,std::allocator<CEffect *>>>>>,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::list<CEffect *,std::allocator<CEffect *>>>>>::_Min(_Ptr->_Right);
  }

  return *this;
}

// OFFSET: 0x00B187F0
// FUNCTION: fn_18457
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,CAllocator *,std::less<int>,std::allocator<std::pair<int const ,CAllocator *> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,CAllocator *,std::less<int>,std::allocator<std::pair<int const ,CAllocator *> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x00B18840
// FUNCTION: fn_18458
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::list<CEffect *,std::allocator<CEffect *> >,std::less<int>,std::allocator<std::pair<int const ,std::list<CEffect *,std::allocator<CEffect *> > > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::list<CEffect *,std::allocator<CEffect *> >,std::less<int>,std::allocator<std::pair<int const ,std::list<CEffect *,std::allocator<CEffect *> > > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x00B18890
// FUNCTION: fn_18459
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<CEffect *,std::allocator<CEffect *> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<CEffect *,std::allocator<CEffect *> > > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::vector<CEffect *,std::allocator<CEffect *> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<CEffect *,std::allocator<CEffect *> > > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x00B186A0
// FUNCTION: fn_18455
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::list<CEffect *,std::allocator<CEffect *> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::list<CEffect *,std::allocator<CEffect *> > >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,std::list<CEffect *,std::allocator<CEffect *> > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::list<CEffect *,std::allocator<CEffect *> > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00B18760
// FUNCTION: fn_18456
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::vector<CEffect *,std::allocator<CEffect *> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::vector<CEffect *,std::allocator<CEffect *> > >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,std::vector<CEffect *,std::allocator<CEffect *> > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::vector<CEffect *,std::allocator<CEffect *> > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x00B18460
// FUNCTION: fn_18453
constexpr auto std::vector<CEffect *,std::allocator<CEffect *> >::_Emplace_reallocate<CEffect * const &>(const pointer _Whereptr, CEffect * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<CEffect * const &>(_Val));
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
// OFFSET: 0x00B1D870
// FUNCTION: fn_18559
inline auto std::map<int,std::list<CEffect *,std::allocator<CEffect *> >,std::less<int>,std::allocator<std::pair<int const ,std::list<CEffect *,std::allocator<CEffect *> > > > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00B3B930
// FUNCTION: fn_18798
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<const int, std::list<CEffect*>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept -> _Nodeptr {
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

template __declspec(noinline) std::_Tree_node<std::pair<const int, std::list<CEffect*>>, void*>* std::_Tree_val<std::_Tree_simple_types<std::pair<const int, std::list<CEffect*>>>>::_Insert_node(const std::_Tree_id<std::_Tree_node<std::pair<const int, std::list<CEffect*>>, void*>*>, std::_Tree_node<std::pair<const int, std::list<CEffect*>>, void*>* const) noexcept;
