#pragma once

#include <vector>

class UICashEmotionPiece;
template <>
template <>
constexpr auto std::vector<UICashEmotionPiece *,std::allocator<UICashEmotionPiece *> >::_Emplace_reallocate<UICashEmotionPiece * const &>(const pointer _Whereptr, UICashEmotionPiece * const & _Val) -> pointer;
template <>
constexpr void std::vector<UICashEmotionPiece *,std::allocator<UICashEmotionPiece *> >::_Reallocate_exactly(const size_type _Newcapacity);
template <>
constexpr __declspec(allocator) UICashEmotionPiece ** std::allocator<UICashEmotionPiece *>::allocate(const size_t _Count);

#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/CashEmotion/UICashEmotionPiece.h"

#include <fmt/core.h>
#include <string>
#include <vector>
#include "Contents/Skin/SkinMgr.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Window/UIEnums.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Skills/SkillId.h"
#include "Network/Connection/Connection.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/CashEmotion/UICashEmotionSprBtn.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Dialogs/UINormalMB.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Schedule/EmotionSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "Contents/CashEmotion/CashEmotionActions.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/SkillInfo.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Emotion/UIEmotionWnd.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <format>
#include <list>
#include <map>
#include <new>
#include <utility>
extern template std::_Tree_node<std::pair<char const ,UIWindow *>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<char const ,UIWindow *> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<char const ,UIWindow *>,void *> *>,std::_Tree_node<std::pair<char const ,UIWindow *>,void *> * const) noexcept;
extern template std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> *>,std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> * const) noexcept;

template std::string fmt::format<int&, int&, int&, int&, int&>(
  fmt::format_string<int&, int&, int&, int&, int&>, int&, int&, int&, int&, int&
);
template std::string fmt::format<int&>(fmt::format_string<int&>, int&);
template std::vector<CashEmotionEntry>::~vector();
template void std::vector<CashEmotionEntry>::_Tidy() noexcept;


template <>
// OFFSET: 0x007C44D0
// FUNCTION: fn_09357
constexpr void std::vector<UICashEmotionPiece*>::_Tidy() noexcept {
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

// OFFSET: 0x007C3E80
// FUNCTION: fn_09348
template <>
constexpr std::vector<UICashEmotionPiece *, std::allocator<UICashEmotionPiece *>>::~vector() noexcept {
  this->_Tidy();
}



template <>
template <>
// OFFSET: 0x007C3BF0
// FUNCTION: fn_09346
constexpr auto std::vector<UICashEmotionPiece *,std::allocator<UICashEmotionPiece *> >::_Emplace_reallocate<UICashEmotionPiece * const &>(const pointer _Whereptr, UICashEmotionPiece * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UICashEmotionPiece * const &>(_Val));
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

  {
    auto& _Data = _Mypair._Myval2;
    pointer& _First = _Data._Myfirst;
    pointer& _Last = _Data._Mylast;
    pointer& _End = _Data._Myend;

    _Data._Orphan_all();
    if (_First) {
      _Destroy(_First, _Last);
      _Getal().deallocate(_First, static_cast<size_type>(_End - _First));
    }

    _First = _Newvec;
    _Last = _Newvec + _Newsize;
    _End = _Newvec + _Newcapacity;
  }
  return _Newvec + _Whereoff;
}

template <>
// OFFSET: 0x007CA9D0
// FUNCTION: fn_09456
constexpr void std::vector<UICashEmotionPiece *,std::allocator<UICashEmotionPiece *> >::_Reallocate_exactly(const size_type _Newcapacity) {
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

  {
    auto& _Data = _Mypair._Myval2;
    pointer& _First = _Data._Myfirst;
    pointer& _Last = _Data._Mylast;
    pointer& _End = _Data._Myend;

    _Data._Orphan_all();
    if (_First) {
      _Destroy(_First, _Last);
      _Getal().deallocate(_First, static_cast<size_type>(_End - _First));
    }

    _First = _Newvec;
    _Last = _Newvec + _Size;
    _End = _Newvec + _Newcapacity;
  }
}

template <>
// OFFSET: 0x007C4570
// FUNCTION: fn_09359
constexpr __declspec(allocator) UICashEmotionPiece ** std::allocator<UICashEmotionPiece *>::allocate(const size_t _Count) {
  return static_cast<UICashEmotionPiece **>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
template <>
// OFFSET: 0x007C4640
// FUNCTION: fn_09361
constexpr auto std::vector<UICashEmotionPack *,std::allocator<UICashEmotionPack *> >::_Emplace_reallocate<UICashEmotionPack * const &>(const pointer _Whereptr, UICashEmotionPack * const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UICashEmotionPack * const &>(_Val0));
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
// OFFSET: 0x007C4A40
// FUNCTION: fn_09363
constexpr std::vector<UICashEmotionPack *,std::allocator<UICashEmotionPack *> >::~vector() noexcept {
  _Tidy();
}

// OFFSET: 0x007C6C60
// FUNCTION: fn_09400
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<char,UIWindow *,std::less<char>,std::allocator<std::pair<char const ,UIWindow *> >,0> >::_Find_lower_bound<char>(const char& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<char,UIWindow *,std::less<char>,std::allocator<std::pair<char const ,UIWindow *> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x007CC3F0
// FUNCTION: fn_52560
template std::_Tree_temp_node_alloc<std::allocator<std::_Tree_node<std::pair<UIWindow* const, tagPOINT>, void*>>>::~_Tree_temp_node_alloc() noexcept;
