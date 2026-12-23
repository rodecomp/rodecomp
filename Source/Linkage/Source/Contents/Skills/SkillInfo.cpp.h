#pragma once

#include <functional>
#include <map>

class CSkillAction;
class CEfstAction;
class CSkillObjectAction;

template <>
std::map<int, std::function<CEfstAction*()>>::_Mybase::~_Tree() noexcept;

template <>
std::map<int, std::function<CSkillObjectAction*()>>::_Mybase::~_Tree() noexcept;

template <>
std::map<int, std::function<CSkillAction*()>>::_Mybase::~_Tree() noexcept;

#include "UI/Shortcuts/UIShortCutWnd.h"
#include "Client/Mode/ModeMgr.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Skills/ChargingPierceEffect.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Core/ShowEffect.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Contents/World/World.h"
#include "Resource/World/TerrainResource.h"
#include "Script/LuaScript.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <bit>
#include <cstdlib>
#include <format>
#include <memory>
#include <random>
#include <vector>

template <>
// OFFSET: 0x005AFD60
// FUNCTION: fn_49467
inline std::map<int, std::function<CEfstAction*()>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x005AFDC0
// FUNCTION: fn_49468
inline std::map<int, std::function<CSkillObjectAction*()>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x005AFE20
// FUNCTION: fn_49469
inline std::map<int, std::function<CSkillAction*()>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
template <>
// OFFSET: 0x0077C680
// FUNCTION: fn_08433
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::function<CEfstAction * __cdecl(void)>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::function<CEfstAction * __cdecl(void)>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0077C890
// FUNCTION: fn_08434
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::function<CSkillObjectAction * __cdecl(void)>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::function<CSkillObjectAction * __cdecl(void)>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0077CAA0
// FUNCTION: fn_08435
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::function<CSkillAction * __cdecl(void)>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::function<CSkillAction * __cdecl(void)>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x0077A660
// FUNCTION: fn_08401
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::function<CEfstAction * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CEfstAction * __cdecl(void)> > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::function<CEfstAction * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CEfstAction * __cdecl(void)> > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x0077A6B0
// FUNCTION: fn_08402
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::function<CSkillObjectAction * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CSkillObjectAction * __cdecl(void)> > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::function<CSkillObjectAction * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CSkillObjectAction * __cdecl(void)> > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x0077A700
// FUNCTION: fn_08403
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::function<CSkillAction * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CSkillAction * __cdecl(void)> > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::function<CSkillAction * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CSkillAction * __cdecl(void)> > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x0077A450
// FUNCTION: fn_08395
template <>
template <>
constexpr std::pair<int const, std::function<CEfstAction* __cdecl(void)>>::pair(std::pair<int, std::function<CEfstAction* __cdecl(void)>>&& _Right) noexcept(
  std::is_nothrow_constructible_v<int const, int> &&
  std::is_nothrow_constructible_v<std::function<CEfstAction* __cdecl(void)>, std::function<CEfstAction* __cdecl(void)>>
)
    : first(std::forward<int>(_Right.first)), second(std::forward<std::function<CEfstAction * __cdecl(void)>>(_Right.second)) {}

// OFFSET: 0x0077A4F0
// FUNCTION: fn_08396
template <>
template <>
constexpr std::pair<int const, std::function<CSkillObjectAction* __cdecl(void)>>::
  pair(std::pair<int, std::function<CSkillObjectAction* __cdecl(void)>>&& _Right) noexcept(
    std::is_nothrow_constructible_v<int const, int> &&
    std::is_nothrow_constructible_v<std::function<CSkillObjectAction* __cdecl(void)>, std::function<CSkillObjectAction* __cdecl(void)>>
  )
    : first(std::forward<int>(_Right.first)), second(std::forward<std::function<CSkillObjectAction * __cdecl(void)>>(_Right.second)) {}

// OFFSET: 0x0077A590
// FUNCTION: fn_08397
template <>
template <>
constexpr std::pair<int const, std::function<CSkillAction* __cdecl(void)>>::pair(std::pair<int, std::function<CSkillAction* __cdecl(void)>>&& _Right) noexcept(
  std::is_nothrow_constructible_v<int const, int> &&
  std::is_nothrow_constructible_v<std::function<CSkillAction* __cdecl(void)>, std::function<CSkillAction* __cdecl(void)>>
)
    : first(std::forward<int>(_Right.first)), second(std::forward<std::function<CSkillAction * __cdecl(void)>>(_Right.second)) {}

template <>
// OFFSET: 0x0057D450
// FUNCTION: fn_02613
constexpr void std::vector<SkillInfoEntry>::_Tidy() noexcept {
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
