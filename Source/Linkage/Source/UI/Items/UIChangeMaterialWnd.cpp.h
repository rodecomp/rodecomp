#pragma once

#include <vector>
struct ChangeMaterialProduct;
template <>
constexpr std::vector<ChangeMaterialProduct,std::allocator<ChangeMaterialProduct> >::vector(const vector& _Right);

#include <vector>
struct ChangeMaterialEntry;
template <>
constexpr std::vector<ChangeMaterialEntry,std::allocator<ChangeMaterialEntry> >::vector(const vector& _Right);

#include "UI/Window/WindowId.h"
#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Items/UIChangeMaterialWnd.h"
#include "Client/Mode/CMode.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ChangeMaterialMgr.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Utility/Text/FormatString.h"
#include "Client/Mode/ModeMgr.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <malloc.h>
#include <string>

#include <memory>
#include <vector>
#include "Network/Packets/PacketId.h"

template <>
// OFFSET: 0x005E45B0
// FUNCTION: fn_03904
constexpr void std::vector<MaterialListEntry,std::allocator<MaterialListEntry> >::_Tidy() noexcept {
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

template <>
// OFFSET: 0x005E4830
// FUNCTION: fn_03911
constexpr __declspec(allocator) MaterialListEntry * std::allocator<MaterialListEntry>::allocate(const size_t _Count) {
  return static_cast<MaterialListEntry *>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x005DC260
// FUNCTION: fn_03806
constexpr std::vector<ChangeMaterialEntry,std::allocator<ChangeMaterialEntry> >::vector(const vector& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  auto& _My_data = _Mypair._Myval2;
  const auto& _Right_data = _Right._Mypair._Myval2;
  const pointer _Rightfirst = _Right_data._Myfirst;
  const pointer _Rightlast = _Right_data._Mylast;
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _My_data);
  if (_Rightfirst != _Rightlast) {
    _Buy_raw(static_cast<size_type>(_Rightlast - _Rightfirst));
    std::_Tidy_guard<vector> _Guard{this};
    _My_data._Mylast = _Ucopy(_Rightfirst, _Rightlast, _My_data._Myfirst);
    _Guard._Target = nullptr;
  }

  _Proxy._Release();
}
template <>
// OFFSET: 0x005DC320
// FUNCTION: fn_03807
constexpr std::vector<ChangeMaterialProduct,std::allocator<ChangeMaterialProduct> >::vector(const vector& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  auto&& _Alproxy = _GET_PROXY_ALLOCATOR(_Alty, _Getal());
  auto& _My_data = _Mypair._Myval2;
  const auto& _Right_data = _Right._Mypair._Myval2;
  const pointer _Rightfirst = _Right_data._Myfirst;
  const pointer _Rightlast = _Right_data._Mylast;
  std::_Container_proxy_ptr<_Alty> _Proxy(_Alproxy, _My_data);
  if (_Rightfirst != _Rightlast) {
    _Buy_raw(static_cast<size_type>(_Rightlast - _Rightfirst));
    std::_Tidy_guard<vector> _Guard{this};
    _My_data._Mylast = _Ucopy(_Rightfirst, _Rightlast, _My_data._Myfirst);
    _Guard._Target = nullptr;
  }

  _Proxy._Release();
}

// OFFSET: 0x005E07C0
// FUNCTION: fn_03865
template <>
constexpr std::vector<ITEM_INFO, std::allocator<ITEM_INFO>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x005DB8F0
// FUNCTION: fn_03796
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<MaterialKey const ,ChangeMaterialRecipeList> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<MaterialKey const ,ChangeMaterialRecipeList>,void *> > >(std::allocator<std::_Tree_node<std::pair<MaterialKey const ,ChangeMaterialRecipeList>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<MaterialKey const ,ChangeMaterialRecipeList>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x005DEAA0
// FUNCTION: fn_03844
constexpr auto std::vector<MaterialListEntry,std::allocator<MaterialListEntry> >::_Emplace_reallocate<MaterialListEntry const &>(const pointer _Whereptr, MaterialListEntry const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<MaterialListEntry const &>(_Val));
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
// OFFSET: 0x005DF880
// FUNCTION: fn_03853
constexpr void std::vector<ChangeMaterialEntry,std::allocator<ChangeMaterialEntry> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x005DF9C0
// FUNCTION: fn_03854
constexpr void std::vector<ChangeMaterialProduct,std::allocator<ChangeMaterialProduct> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x005DE9C0
// FUNCTION: fn_03842
constexpr void std::_Destroy_range<std::allocator<MaterialListEntry> >(std::_Alloc_ptr_t<std::allocator<MaterialListEntry> > _First, const std::_Alloc_ptr_t<std::allocator<MaterialListEntry> > _Last, std::allocator<MaterialListEntry>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<MaterialListEntry> >::destroy(_Al, std::_Unfancy(_First));
  }
}

template <>
// OFFSET: 0x005DEA30
// FUNCTION: fn_03843
constexpr void std::_Destroy_range<std::allocator<ITEM_INFO> >(std::_Alloc_ptr_t<std::allocator<ITEM_INFO> > _First, const std::_Alloc_ptr_t<std::allocator<ITEM_INFO> > _Last, std::allocator<ITEM_INFO>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<ITEM_INFO> >::destroy(_Al, std::_Unfancy(_First));
  }
}

// OFFSET: 0x005DE880
// FUNCTION: fn_03841
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<MaterialKey,ChangeMaterialRecipeList,MaterialKeyLess,std::allocator<std::pair<MaterialKey const ,ChangeMaterialRecipeList> >,0> >::_Copy_nodes<std::_Tree<std::_Tmap_traits<MaterialKey,ChangeMaterialRecipeList,MaterialKeyLess,std::allocator<std::pair<MaterialKey const ,ChangeMaterialRecipeList> >,0> >::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, std::_Tree<std::_Tmap_traits<MaterialKey,ChangeMaterialRecipeList,MaterialKeyLess,std::allocator<std::pair<MaterialKey const ,ChangeMaterialRecipeList> >,0> >::_Copy_tag _Movefl) -> _Nodeptr {
  const auto _Scary = _Get_scary();
  _Nodeptr _Newroot = _Scary->_Myhead;

  if (!_Rootnode->_Isnil) {
    std::bool_constant<std::is_same_v<key_type, value_type>> _Is_set;
    _Nodeptr _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, _Is_set);
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil) {
      _Newroot = _Pnode;
    }

    _TRY_BEGIN
    _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
    _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    _CATCH_ALL
    _Scary->_Erase_tree_and_orphan(_Getal(), _Newroot);
    _RERAISE;
    _CATCH_END
  }

  return _Newroot;
}
