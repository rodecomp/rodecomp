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

// OFFSET: 0x007C3E80
// FUNCTION: fn_09348
template <>
constexpr std::vector<UICashEmotionPiece *, std::allocator<UICashEmotionPiece *>>::~vector() noexcept {
  this->_Tidy();
}

template __forceinline void std::vector<UICashEmotionPiece*>::_Change_array(UICashEmotionPiece** const, const std::size_t, const std::size_t);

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

  _Change_array(_Newvec, _Newsize, _Newcapacity);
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

  _Change_array(_Newvec, _Size, _Newcapacity);
}

template <>
// OFFSET: 0x007C4570
// FUNCTION: fn_09359
constexpr __declspec(allocator) UICashEmotionPiece ** std::allocator<UICashEmotionPiece *>::allocate(const size_t _Count) {
  return static_cast<UICashEmotionPiece **>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

