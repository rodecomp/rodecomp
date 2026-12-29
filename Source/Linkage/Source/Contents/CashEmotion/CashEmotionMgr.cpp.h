#pragma once

#include <string>
#include <unordered_map>

struct CashEmotionData;
struct CashEmotionKeyHash;
class CashEmotionCommand;

template <>
// OFFSET: 0x00597160
// FUNCTION: fn_02920
inline std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::string>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x005971F0
// FUNCTION: fn_02921
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::unordered_map<int, CashEmotionData, CashEmotionKeyHash>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x005973A0
// FUNCTION: fn_02924
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::string, int>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x00597430
// FUNCTION: fn_02925
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::string, CashEmotionCommand*>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x005974C0
// FUNCTION: fn_02926
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::string, std::pair<int, int>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

#include <vector>
#include "UI/Window/WindowId.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Window/UIEnums.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UISpriteButton.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Network/Connection/Connection.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Network/TextEncoding.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/CashEmotion/UICashEmotionSprBtn.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/CashEmotion/UICashEmotionPiece.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/UINormalMB.h"
#include "UI/Window/WindowBorder.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/EmotionSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "UI/Emotion/UIEmotionWnd.h"
#include "Client/Mode/CMode.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}
#include <algorithm>
#include <array>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fmt/core.h>
#include <format>
#include <functional>
#include <iterator>
#include <map>
#include <new>
#include <utility>
#include <windows.h>
#include "Contents/CashEmotion/CashEmotionActions.h"
#include "UI/CashEmotion/UICashEmotionListWnd.h"
#include "UI/CashEmotion/UICashEmotionMiniWnd.h"
#include "Contents/Actors/ActorNameCard.h"
#include "Contents/Navigation/NavigationManager.h"
using ActorNameCardTree =
  std::_Tree<std::_Tmap_traits<std::uint32_t, CActorNameCard, std::less<std::uint32_t>, std::allocator<std::pair<const std::uint32_t, CActorNameCard>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const std::uint32_t, CActorNameCard>, void*>*>
ActorNameCardTree::_Find_lower_bound<std::uint32_t>(const std::uint32_t&) const;
template 
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const std::uint32_t, CActorNameCard>>>, std::_Iterator_base0>&
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const std::uint32_t, CActorNameCard>>>, std::_Iterator_base0>::operator++() noexcept;

template <>
// OFFSET: 0x005C17E0
// FUNCTION: fn_03517
inline std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int,CActorNameCard>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int,CActorNameCard>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005C1120
// FUNCTION: fn_03512
constexpr void std::vector<char,std::allocator<char> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  if (_Newsize > max_size()) {
    _Xlength();
  }

  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }

  _Buy_raw(_Newcapacity);
}
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr>;
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr>;
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr>;
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::vector<int,std::allocator<int> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr>;
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,false> >::_Find_last<CashEmotionSpecial>(const CashEmotionSpecial& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr>;



template <>
// OFFSET: 0x0059F1B0
// FUNCTION: fn_03020
constexpr void std::vector<int,std::allocator<int> >::_Reallocate_exactly(const size_type _Newcapacity) {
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

extern template std::back_insert_iterator<std::vector<int>> std::copy(
  std::vector<int>::const_iterator, std::vector<int>::const_iterator, std::back_insert_iterator<std::vector<int>>
);
extern template std::vector<int>::vector(const std::vector<int>&);
template std::unordered_map<std::string, CashEmotionCommand*>::iterator
std::unordered_map<std::string, CashEmotionCommand*>::_Mybase::find<void>(const std::string&);
template std::size_t std::unordered_map<std::string, CashEmotionCommand*>::_Mybase::_Min_load_factor_buckets(const std::size_t) const noexcept;
template std::string fmt::format<int&>(fmt::format_string<int&>, int&);
template std::vector<CashEmotionEntry>::~vector();
template void std::vector<CashEmotionEntry>::_Tidy() noexcept;

template <>
// OFFSET: 0x007C8BD0
// FUNCTION: fn_09423
std::_Tree_val<std::_Tree_simple_types<std::pair<char const,UIWindow *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<char const,UIWindow *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x007CC660
// FUNCTION: fn_09498
std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005957F0
// FUNCTION: fn_02898
constexpr void std::fill<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,CashEmotionPack>>>>*, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,CashEmotionPack>>>>>(std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,CashEmotionPack>>>>* const _First, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,CashEmotionPack>>>>* const _Last, const std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,CashEmotionPack>>>>& _Val) {
  std::_Adl_verify_range(_First, _Last);
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  for (; _UFirst != _ULast; ++_UFirst) {
    *_UFirst = _Val;
  }
}

template <>
// OFFSET: 0x00595860
// FUNCTION: fn_02899
constexpr void std::fill<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>*, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>>(std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>* const _First, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>* const _Last, const std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>& _Val) {
  std::_Adl_verify_range(_First, _Last);
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  for (; _UFirst != _ULast; ++_UFirst) {
    *_UFirst = _Val;
  }
}

template <>
// OFFSET: 0x005958D0
// FUNCTION: fn_02900
constexpr void std::fill<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<const int,CashEmotionData>>>>>>>*, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<const int,CashEmotionData>>>>>>>>(std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<const int,CashEmotionData>>>>>>>* const _First, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<const int,CashEmotionData>>>>>>>* const _Last, const std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<const int,CashEmotionData>>>>>>>& _Val) {
  std::_Adl_verify_range(_First, _Last);
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  for (; _UFirst != _ULast; ++_UFirst) {
    *_UFirst = _Val;
  }
}

template <>
// OFFSET: 0x00595940
// FUNCTION: fn_02901
constexpr void std::fill<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::vector<int,std::allocator<int>>>>>>*, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::vector<int,std::allocator<int>>>>>>>(std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::vector<int,std::allocator<int>>>>>>* const _First, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::vector<int,std::allocator<int>>>>>>* const _Last, const std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::vector<int,std::allocator<int>>>>>>& _Val) {
  std::_Adl_verify_range(_First, _Last);
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  for (; _UFirst != _ULast; ++_UFirst) {
    *_UFirst = _Val;
  }
}

template <>
// OFFSET: 0x0059D6D0
// FUNCTION: fn_02989
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,CashEmotionPack>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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
// OFFSET: 0x0059D8B0
// FUNCTION: fn_02991
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<const int,CashEmotionData>>>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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
// OFFSET: 0x0059D9A0
// FUNCTION: fn_02992
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::vector<int,std::allocator<int>>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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
// OFFSET: 0x0059DA90
// FUNCTION: fn_02993
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,CashEmotionData>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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
// OFFSET: 0x0059DD60
// FUNCTION: fn_02996
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::pair<int,int>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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
// OFFSET: 0x0059DE50
// FUNCTION: fn_02997
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const CashEmotionSpecial,int>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

// OFFSET: 0x005970D0
// FUNCTION: fn_02919
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<int const, CashEmotionPack>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

// OFFSET: 0x00597280
// FUNCTION: fn_02922
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<int const, std::vector<int, std::allocator<int>>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

// OFFSET: 0x00597310
// FUNCTION: fn_02923
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<int const, CashEmotionData>>>>>>::~_Hash_vec();

template <>
template <>
// OFFSET: 0x005944C0
// FUNCTION: fn_02887
inline auto std::_Hash<std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int>>,std::allocator<std::pair<const int,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>,false>>::emplace<int&, const char*>(int& _Key, const char*&& _Str) -> std::pair<iterator, bool> {
  const auto& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(_Key), std::forward_as_tuple(std::move(_Str)));
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(_Newnode._Ptr->_Myval.first, _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}

template <>
template <>
// OFFSET: 0x00592910
// FUNCTION: fn_02861
constexpr auto std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > >::_Emplace_reallocate<std::pair<int,int> const &>(const pointer _Whereptr, std::pair<int,int> const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::pair<int,int> const &>(_Val0));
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

// OFFSET: 0x005932C0
// FUNCTION: fn_02878
template <>
template <>
inline void std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *>,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *>,void *> > >(std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *>,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x005933A0
// FUNCTION: fn_02880
template <>
template <>
inline void std::_List_node<std::pair<int,Timestamp>,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int,Timestamp>,void *> > >(std::allocator<std::_List_node<std::pair<int,Timestamp>,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00592FD0
// FUNCTION: fn_02872
template <>
template <>
inline void std::_List_node<std::pair<int const ,CashEmotionPack>,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int const ,CashEmotionPack>,void *> > >(std::allocator<std::_List_node<std::pair<int const ,CashEmotionPack>,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x005931D0
// FUNCTION: fn_02876
template <>
template <>
inline void std::_List_node<std::pair<int const ,CashEmotionData>,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int const ,CashEmotionData>,void *> > >(std::allocator<std::_List_node<std::pair<int const ,CashEmotionData>,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00593160
// FUNCTION: fn_02875
template <>
template <>
inline void std::_List_node<std::pair<int const ,std::vector<int,std::allocator<int> > >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int const ,std::vector<int,std::allocator<int> > >,void *> > >(std::allocator<std::_List_node<std::pair<int const ,std::vector<int,std::allocator<int> > >,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00593250
// FUNCTION: fn_02877
template <>
template <>
inline void std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *> > >(std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00593330
// FUNCTION: fn_02879
template <>
template <>
inline void std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> >,void *> > >(std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> >,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x005519B0
// FUNCTION: fn_02004
constexpr auto std::vector<int,std::allocator<int> >::_Emplace_reallocate<int const &>(const pointer _Whereptr, int const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<int const &>(_Val));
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
// OFFSET: 0x0059FB70
// FUNCTION: fn_03029
inline void std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0> >::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0>, key_type>) {
    if (bucket_count() / 8 > _Oldsize) {
      const auto _Head = _List._Mypair._Myval2._Myhead;
      _Unchecked_erase(_Head->_Next, _Head);
      return;
    }
  }

  _List.clear();
  std::fill(_Vec._Mypair._Myval2._Myfirst, _Vec._Mypair._Myval2._Mylast, _Unchecked_end());
}

template <>
// OFFSET: 0x0059FB00
// FUNCTION: fn_03028
inline void std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0>, key_type>) {
    if (bucket_count() / 8 > _Oldsize) {
      const auto _Head = _List._Mypair._Myval2._Myhead;
      _Unchecked_erase(_Head->_Next, _Head);
      return;
    }
  }

  _List.clear();
  std::fill(_Vec._Mypair._Myval2._Myfirst, _Vec._Mypair._Myval2._Mylast, _Unchecked_end());
}

template <>
// OFFSET: 0x0059FBE0
// FUNCTION: fn_03030
inline void std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::pair<int,int>,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> > >,0> >::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::pair<int,int>,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> > >,0>, key_type>) {
    if (bucket_count() / 8 > _Oldsize) {
      const auto _Head = _List._Mypair._Myval2._Myhead;
      _Unchecked_erase(_Head->_Next, _Head);
      return;
    }
  }

  _List.clear();
  std::fill(_Vec._Mypair._Myval2._Myfirst, _Vec._Mypair._Myval2._Mylast, _Unchecked_end());
}

// OFFSET: 0x005943D0
// FUNCTION: fn_02886
template <>
constexpr void std::_Sort_unchecked<int *, std::_Ref_fn<CashEmotionPackOrder>>(int * _First, int * _Last, std::_Iter_diff_t<int *> _Ideal, std::_Ref_fn<CashEmotionPackOrder> _Pred) {
  for (;;) {
    if (_Last - _First <= _ISORT_MAX) {
      _Insertion_sort_unchecked(_First, _Last, _Pred);
      return;
    }

    if (_Ideal <= 0) {
      _Make_heap_unchecked(_First, _Last, _Pred);
      _Sort_heap_unchecked(_First, _Last, _Pred);
      return;
    }

    auto _Mid = _Partition_by_median_guess_unchecked(_First, _Last, _Pred);

    _Ideal = (_Ideal >> 1) + (_Ideal >> 2);

    if (_Mid.first - _First < _Last - _Mid.second) {
      _Sort_unchecked(_First, _Mid.first, _Ideal, _Pred);
      _First = _Mid.second;
    } else {
      _Sort_unchecked(_Mid.second, _Last, _Ideal, _Pred);
      _Last = _Mid.first;
    }
  }
}

template <>
template <>
// OFFSET: 0x00592D70
// FUNCTION: fn_02868
inline auto std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::_Find_last<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x00592E00
// FUNCTION: fn_02869
inline auto std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0> >::_Find_last<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x00592E90
// FUNCTION: fn_02870
inline auto std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::pair<int,int>,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> > >,0> >::_Find_last<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::pair<int,int>,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> > >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::pair<int,int>,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> > >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::pair<int,int>,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::pair<int,int> > >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x005930C0
// FUNCTION: fn_02874
inline void std::_List_node<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > >,void *> >>(std::allocator<std::_List_node<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > >,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
// OFFSET: 0x00597550
// FUNCTION: fn_02927
inline std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<enum CashEmotionSpecial const ,int> > > > > >::~_Hash_vec() {
  this->_Tidy();
}

#include "Linkage/Source/Contents/CashEmotion/IntHashMapConstructor.h"

template <>
template <>
// OFFSET: 0x00592D00
// FUNCTION: fn_02867
inline auto std::_Hash<std::_Umap_traits<int,CashEmotionData,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionData> >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,CashEmotionData,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionData> >,0>::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0059E210
// FUNCTION: fn_03005
template <>
inline void std::_Hash<std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,0> >::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();

  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();

  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,0>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);

    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];

    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,0>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,0>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}

// OFFSET: 0x0059E380
// FUNCTION: fn_03006
template <>
inline void std::_Hash<std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();

  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();

  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);

    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];

    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}

// OFFSET: 0x0059E4F0
// FUNCTION: fn_03007
template <>
inline void std::_Hash<std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,0> >::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();

  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();

  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,0>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);

    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];

    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,0>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,0>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}

// OFFSET: 0x0059EB50
// FUNCTION: fn_03011
template <>
inline void std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0> >::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();

  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();

  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);

    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];

    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}

// OFFSET: 0x0059EF70
// FUNCTION: fn_03013
template <>
inline void std::_Hash<std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,0> >::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();

  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();

  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,0>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);

    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];

    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,0>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,0>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}

// OFFSET: 0x00594900
// FUNCTION: fn_02889
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,false> >::emplace<int &, std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > &>(int & _V0, std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > & _V1) -> std::pair<iterator, bool> {
  const auto& _Keyval = _V0;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int &>(_V0)), std::forward_as_tuple(std::forward<std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > &>(_V1)));
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,false>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}

// OFFSET: 0x00594B00
// FUNCTION: fn_02890
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::vector<int,std::allocator<int> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,false> >::emplace<int &, std::vector<int,std::allocator<int> >>(int & _V0, std::vector<int,std::allocator<int> > && _V1) -> std::pair<iterator, bool> {
  const auto& _Keyval = _V0;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(_V0), std::forward_as_tuple(_V1));
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,std::vector<int,std::allocator<int> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,false>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}

// OFFSET: 0x00594CF0
// FUNCTION: fn_02891
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,false> >::emplace<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, int &>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _V0, int & _V1) -> std::pair<iterator, bool> {
  const auto& _Keyval = _V0;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &>(_V0)), std::forward_as_tuple(std::forward<int &>(_V1)));
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,false>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}

// OFFSET: 0x00594F00
// FUNCTION: fn_02892
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,false> >::emplace<CashEmotionSpecial &, int &>(CashEmotionSpecial & _V0, int & _V1) -> std::pair<iterator, bool> {
  const auto& _Keyval = _V0;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::forward<CashEmotionSpecial &>(_V0), std::forward<int &>(_V1));
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,false>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}

template <>
template <>
// OFFSET: 0x00592B40
// FUNCTION: fn_02863
inline auto std::_Hash<std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<int,CashEmotionPack,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,CashEmotionPack> >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x00592BB0
// FUNCTION: fn_02864
inline auto std::_Hash<std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x00592C20
// FUNCTION: fn_02865
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<int,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,CashEmotionData,CashEmotionKeyHash,std::equal_to<int>,std::allocator<std::pair<int const ,CashEmotionData> > > > >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x00592C90
// FUNCTION: fn_02866
inline auto std::_Hash<std::_Umap_traits<int,std::vector<int,std::allocator<int> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,false> >::_Find_last<int>(const int& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,std::vector<int,std::allocator<int> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<int,std::vector<int,std::allocator<int> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<int,std::vector<int,std::allocator<int> >,std::_Uhash_compare<int,CashEmotionKeyHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::vector<int,std::allocator<int> > > >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x00592F20
// FUNCTION: fn_02871
inline auto std::_Hash<std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,false> >::_Find_last<CashEmotionSpecial>(const CashEmotionSpecial& _Keyval, const size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<CashEmotionSpecial,int,std::_Uhash_compare<CashEmotionSpecial,CashEmotionSpecialHash,std::equal_to<CashEmotionSpecial> >,std::allocator<std::pair<CashEmotionSpecial const ,int> >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

#include <sstream>
struct BarterChunk16;
template <>
constexpr std::vector<BarterChunk16,std::allocator<BarterChunk16> >::~vector() noexcept;

#include <list>
#include <list>
struct BarterMarketItem;
template <>
inline void std::list<BarterMarketItem>::push_back(const BarterMarketItem& _Val);

#include "Contents/Items/BarterMarketItemMgr.h"
#include "Contents/Items/ItemInfo.h"
#include "UI/Window/UIWindow.h"
#include <cstddef>
#include <list>

template <>
// OFFSET: 0x005DB050
// FUNCTION: fn_03782
constexpr void std::vector<BarterChunk16,std::allocator<BarterChunk16> >::_Tidy() noexcept {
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

// OFFSET: 0x005D6F60
// FUNCTION: fn_03717
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,int> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,int>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,int>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,int>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x005D7390
// FUNCTION: fn_03720
template <>
inline std::_Tree<std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<int const ,int> >,0> >::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x005D84F0
// FUNCTION: fn_03743
template <>
inline void std::_Tree<std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<int const ,int> >,0> >::clear() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Orphan_ptr(nullptr);
  auto _Head = _Scary->_Myhead;
  _Scary->_Erase_tree(_Getal(), _Head->_Parent);
  _Head->_Parent = _Head;
  _Head->_Left = _Head;
  _Head->_Right = _Head;
  _Scary->_Mysize = 0;
}

// OFFSET: 0x005D9630
// FUNCTION: fn_03756
template <>
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ITEM_INFO> > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ITEM_INFO> > >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ITEM_INFO> > >::_Min(_Ptr->_Right);
  }

  return *this;
}

template __declspec(noinline) std::multimap<int, ITEM_INFO>::iterator std::multimap<int, ITEM_INFO>::_Mybase::erase(std::multimap<int, ITEM_INFO>::const_iterator) noexcept;
// OFFSET: 0x005D7530
// FUNCTION: fn_47476
template std::map<int, int>::~map() noexcept;


template <>
// OFFSET: 0x005D82E0
// FUNCTION: fn_03742
inline std::_Tree_val<std::_Tree_simple_types<std::pair<int const,int>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,int>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005DAD80
// FUNCTION: fn_03779
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,ITEM_INFO>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,ITEM_INFO>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005DB260
// FUNCTION: fn_03789
constexpr BarterChunk16* std::allocator<BarterChunk16>::allocate(const std::size_t _Count) {
  return static_cast<BarterChunk16*>(std::_Allocate<std::_New_alignof<BarterChunk16>>(std::_Get_size_of_n<sizeof(BarterChunk16)>(_Count)));
}

// OFFSET: 0x005D74B0
// FUNCTION: fn_03721
template <>
inline std::list<BarterMarketItem, std::allocator<BarterMarketItem>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x005D94C0
// FUNCTION: fn_03754
template <>
constexpr std::vector<BarterMarketEntry, std::allocator<BarterMarketEntry>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x005D8570
// FUNCTION: fn_03744
inline void std::list<BarterMarketItem,std::allocator<BarterMarketItem> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}

template <>
template <>
// OFFSET: 0x005D8890
// FUNCTION: fn_03748
constexpr auto std::vector<BarterMarketEntry,std::allocator<BarterMarketEntry> >::_Emplace_reallocate<BarterMarketEntry const &>(const pointer _Whereptr, BarterMarketEntry const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<BarterMarketEntry const &>(_Val0));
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
// OFFSET: 0x005D8AE0
// FUNCTION: fn_03749
constexpr auto std::vector<BarterChunk16,std::allocator<BarterChunk16> >::_Emplace_reallocate<BarterChunk16 const &>(const pointer _Whereptr, BarterChunk16 const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<BarterChunk16 const &>(_Val0));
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

// OFFSET: 0x005D8C50
// FUNCTION: fn_03750
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ITEM_INFO> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,ITEM_INFO>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,ITEM_INFO>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,ITEM_INFO>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x005D6FD0
// FUNCTION: fn_03718
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<int const ,int> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<int const ,int> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

#include "Contents/Items/BarterMarketItemMgr.h"
#include "Contents/Items/ItemInfo.h"
#include "UI/Window/UIWindow.h"
#include <cstddef>
#include <list>

template <>
template <>
// OFFSET: 0x005D8720
// FUNCTION: fn_03747
constexpr void std::vector<BarterChunk16,std::allocator<BarterChunk16> >::_Assign_range<BarterChunk16 *>(BarterChunk16 * _First, BarterChunk16 * _Last, std::forward_iterator_tag) {
  const auto _Newsize = _Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if constexpr (std::conjunction_v<std::bool_constant<std::_Ptr_copy_cat<BarterChunk16 *, BarterChunk16*>::_Trivially_copyable>,
                    std::_Uses_default_construct<_Alty, BarterChunk16*, decltype(*_First)>,
                    std::_Uses_default_destroy<_Alty, BarterChunk16*>>) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
    }

    _Mylast = std::_Refancy<pointer>(std::_Copy_memmove(_First, _Last, std::_Unfancy(_Myfirst)));
    return;
  }
  auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Newsize > _Oldsize) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
      _Oldsize = 0;
    }

    BarterChunk16 * const _Mid = std::next(_First, static_cast<difference_type>(_Oldsize));
    std::_Copy_unchecked(_First, _Mid, _Myfirst);
    _Mylast = _Ucopy(_Mid, _Last, _Mylast);
  } else {
    const pointer _Newlast = _Myfirst + _Newsize;
    std::_Copy_unchecked(_First, _Last, _Myfirst);
    _Destroy(_Newlast, _Mylast);
    _Mylast = _Newlast;
  }
}

template <>
// OFFSET: 0x005DAAC0
// FUNCTION: fn_03778
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ITEM_INFO> > >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
    _Nodeptr _Erasednode = _Where._Ptr;
    ++_Where;

    _Nodeptr _Fixnode;
    _Nodeptr _Fixnodeparent;
    _Nodeptr _Pnode = _Erasednode;

    if (_Pnode->_Left->_Isnil) {
        _Fixnode = _Pnode->_Right;
    } else if (_Pnode->_Right->_Isnil) {
        _Fixnode = _Pnode->_Left;
    } else {
        _Pnode   = _Where._Ptr;
        _Fixnode = _Pnode->_Right;
    }

    if (_Pnode == _Erasednode) {
        _Fixnodeparent = _Erasednode->_Parent;
        if (!_Fixnode->_Isnil) {
            _Fixnode->_Parent = _Fixnodeparent;
        }

        if (_Myhead->_Parent == _Erasednode) {
            _Myhead->_Parent = _Fixnode;
        } else if (_Fixnodeparent->_Left == _Erasednode) {
            _Fixnodeparent->_Left = _Fixnode;
        } else {
            _Fixnodeparent->_Right = _Fixnode;
        }

        if (_Myhead->_Left == _Erasednode) {
            _Myhead->_Left = _Fixnode->_Isnil ? _Fixnodeparent
                                              : _Min(_Fixnode);
        }

        if (_Myhead->_Right == _Erasednode) {
            _Myhead->_Right = _Fixnode->_Isnil ? _Fixnodeparent
                                               : _Max(_Fixnode);
        }
    } else {
        _Erasednode->_Left->_Parent = _Pnode;
        _Pnode->_Left               = _Erasednode->_Left;

        if (_Pnode == _Erasednode->_Right) {
            _Fixnodeparent = _Pnode;
        } else {
            _Fixnodeparent = _Pnode->_Parent;
            if (!_Fixnode->_Isnil) {
                _Fixnode->_Parent = _Fixnodeparent;
            }

            _Fixnodeparent->_Left        = _Fixnode;
            _Pnode->_Right               = _Erasednode->_Right;
            _Erasednode->_Right->_Parent = _Pnode;
        }

        if (_Myhead->_Parent == _Erasednode) {
            _Myhead->_Parent = _Pnode;
        } else if (_Erasednode->_Parent->_Left == _Erasednode) {
            _Erasednode->_Parent->_Left = _Pnode;
        } else {
            _Erasednode->_Parent->_Right = _Pnode;
        }

        _Pnode->_Parent = _Erasednode->_Parent;
        std::swap(_Pnode->_Color, _Erasednode->_Color);
    }

    if (_Erasednode->_Color == _Black) {
        for (; _Fixnode != _Myhead->_Parent && _Fixnode->_Color == _Black; _Fixnodeparent = _Fixnode->_Parent) {
            if (_Fixnode == _Fixnodeparent->_Left) {
                _Pnode = _Fixnodeparent->_Right;
                if (_Pnode->_Color == _Red) {
                    _Pnode->_Color         = _Black;
                    _Fixnodeparent->_Color = _Red;
                    _Lrotate(_Fixnodeparent);
                    _Pnode = _Fixnodeparent->_Right;
                }

                if (_Pnode->_Isnil) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Pnode->_Left->_Color == _Black
                           && _Pnode->_Right->_Color == _Black) {
                    _Pnode->_Color = _Red;
                    _Fixnode       = _Fixnodeparent;
                } else {
                    if (_Pnode->_Right->_Color == _Black) {
                        _Pnode->_Left->_Color = _Black;
                        _Pnode->_Color        = _Red;
                        _Rrotate(_Pnode);
                        _Pnode = _Fixnodeparent->_Right;
                    }

                    _Pnode->_Color         = _Fixnodeparent->_Color;
                    _Fixnodeparent->_Color = _Black;
                    _Pnode->_Right->_Color = _Black;
                    _Lrotate(_Fixnodeparent);
                    break;
                }
            } else {
                _Pnode = _Fixnodeparent->_Left;
                if (_Pnode->_Color == _Red) {
                    _Pnode->_Color         = _Black;
                    _Fixnodeparent->_Color = _Red;
                    _Rrotate(_Fixnodeparent);
                    _Pnode = _Fixnodeparent->_Left;
                }

                if (_Pnode->_Isnil) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Pnode->_Right->_Color == _Black
                           && _Pnode->_Left->_Color == _Black) {
                    _Pnode->_Color = _Red;
                    _Fixnode       = _Fixnodeparent;
                } else {
                    if (_Pnode->_Left->_Color == _Black) {
                        _Pnode->_Right->_Color = _Black;
                        _Pnode->_Color         = _Red;
                        _Lrotate(_Pnode);
                        _Pnode = _Fixnodeparent->_Left;
                    }

                    _Pnode->_Color         = _Fixnodeparent->_Color;
                    _Fixnodeparent->_Color = _Black;
                    _Pnode->_Left->_Color  = _Black;
                    _Rrotate(_Fixnodeparent);
                    break;
                }
            }
        }

        _Fixnode->_Color = _Black;
    }

    if (0 < _Mysize) {
        --_Mysize;
    }

    return _Erasednode;
}

template <>
// OFFSET: 0x005D8670
// FUNCTION: fn_03746
inline void std::list<BarterMarketItem>::push_back(const BarterMarketItem& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x005D8600
// FUNCTION: fn_03745
inline auto std::list<BarterMarketItem,std::allocator<BarterMarketItem> >::erase(const const_iterator _Where) noexcept -> iterator {
  const auto _Result = _Where._Ptr->_Next;
  _Node::_Freenode(_Getal(), _Mypair._Myval2._Unlinknode(_Where._Ptr));
  return _Make_iter(_Result);
}

template <>
// OFFSET: 0x005D8D00
// FUNCTION: fn_03751
inline auto std::_Tree<std::_Tmap_traits<int,ITEM_INFO,std::less<int>,std::allocator<std::pair<int const ,ITEM_INFO> >,1> >::erase(const_iterator _Where) noexcept -> iterator {
  const auto _Scary = _Get_scary();
  _Unchecked_const_iterator _Successor = _Where._Unwrapped();
  ++_Successor;
  _Nodeptr _Erasednode = _Scary->_Extract(_Where._Unwrapped());
  _Scary->_Orphan_ptr(_Erasednode);
  _Node::_Freenode(_Getal(), _Erasednode);
  return iterator(_Successor._Ptr, _Scary);
}

template <>
// OFFSET: 0x005D9580
// FUNCTION: fn_03755
constexpr std::vector<BarterChunk16,std::allocator<BarterChunk16> >::~vector() noexcept {
    _Tidy();
}


#include "Linkage/Source/Contents/Effects/Core/IntHashVecGrowth.h"
template std::unordered_map<int, int>::unordered_map();
template void std::unordered_map<int, int>::_Mybase::_Forced_rehash(size_type);


#include "Linkage/Source/UI/Items/ItemInfoVectorGrowth.h"

template void std::vector<ITEM_INFO>::push_back(const ITEM_INFO&);
template std::basic_string<char>::~basic_string();
template <>
template <>
// INLINED
inline auto std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,CashEmotionCommand *,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,CashEmotionCommand *> >,0> >::_Try_emplace<const std::string&, CashEmotionCommand*&>(const std::string& _Keyval_arg, CashEmotionCommand*& _Mapval) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }
  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(_Keyval_arg), std::forward_as_tuple(_Mapval));
  if (_Check_rehash_required_1()) {
    const auto _Oldsize = _List._Mypair._Myval2._Mysize;
    const auto _Newsize = _Oldsize + 1;
    const size_type _Old_buckets = bucket_count();
    const size_type _Req_buckets = (std::max)(_Min_buckets, _Min_load_factor_buckets(_Newsize));
    size_type _Buckets;
    if (_Old_buckets >= _Req_buckets) {
      _Buckets = _Old_buckets;
    } else if (_Old_buckets < 512 && _Old_buckets * 8 >= _Req_buckets) {
      _Buckets = _Old_buckets * 8;
    } else {
      _Buckets = _Req_buckets;
    }
    _Forced_rehash(_Buckets);
    _Target = _Find_last(_Newnode._Ptr->_Myval.first, _Hashval);
  }
  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}
