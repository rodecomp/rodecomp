#pragma once

#include "Client/Mode/CMode.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Dialogs/UIEditctrlWnd.h"
#include "Client/Application/Launcher.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Render/Textures/SpritePixels.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Map/TownInfoMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::pair<int,int> > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> *>,std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> * const) noexcept;
template <>
template <>
// OFFSET: 0x008C5EE0
// FUNCTION: fn_11904
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,UIBitmapButton *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,UIBitmapButton *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,UIBitmapButton *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,UIBitmapButton *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x0099B380
// FUNCTION: fn_13551
inline std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,UIBitmapButton *> > > >& std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,UIBitmapButton *> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

template <>
template <>
// OFFSET: 0x0099AE80
// FUNCTION: fn_13546
constexpr void std::vector<MiniMapMark,std::allocator<MiniMapMark> >::_Resize_reallocate<MiniMapMark>(const size_type _Newsize, MiniMapMark const& _Val) {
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
// OFFSET: 0x0099AF80
// FUNCTION: fn_13547
inline auto std::map<int,UIBitmapButton *,std::less<int>,std::allocator<std::pair<int const ,UIBitmapButton *> > >::insert<std::pair<int,UIBitmapButton *>, 0>(std::pair<int,UIBitmapButton *>&& _Val) -> std::pair<iterator, bool> {
  return this->emplace(std::forward<std::pair<int,UIBitmapButton *>>(_Val));
}
