#pragma once

#include <list>

struct AnimatedModelNode;

template <>
// OFFSET: 0x00755EE0
// FUNCTION: fn_49427
inline std::list<AnimatedModelNode*>::~list() noexcept {
  this->_Tidy();
}

#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Models/AnimatedModelResource.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceByteReader.h"
#include "Resource/ResourceMgr.h"
#include <cstdlib>
#include <cstring>
#include <string>

extern template void std::list<std::string>::push_back(std::string&&);
template __declspec(noinline) std::string std::operator+(std::string&&, std::string&&);


template <>
// OFFSET: 0x0075D510
// FUNCTION: fn_08034
constexpr __declspec(allocator) std::_List_node<AnimatedModelNode *,void *>* std::allocator<std::_List_node<AnimatedModelNode *,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<AnimatedModelNode *,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

#include "Client/Replay/Replay.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Items/ItemId.h"
#include "Client/Input/InputCharset.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "UI/Text/UITextViewer.h"
#include "File/CommonObject.h"
#include "File/ResourcePath.h"
#include "Contents/Items/ItemInfoMgr.h"
#include <cstddef>
#include <vector>
#include "Client/Mode/ModeMessage.h"
#include "Contents/World/WorldViewData.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Renderer.h"
#include "Script/LuaScript.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "Resource/MSGSTRINGID.h"
#include <cstdio>

#include <cstddef>
#include <map>
#include <vector>
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"

template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template void std::vector<unsigned char>::_Buy_raw(const std::size_t);
template void std::vector<unsigned char>::_Change_array(unsigned char* const, const std::size_t, const std::size_t);
extern template void std::string::reserve(std::size_t);
extern template void std::vector<const char*>::_Change_array(const char** const, const std::size_t, const std::size_t);
extern template char** std::allocator<char*>::allocate(const std::size_t);
template __declspec(noinline) void std::list<int>::push_back(const int&);

// OFFSET: 0x006D3FB0
// FUNCTION: fn_06549
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ItemCardName> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,ItemCardName>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,ItemCardName>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,ItemCardName>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x006D4090
// FUNCTION: fn_06551
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::vector<char const *,std::allocator<char const *> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::vector<char const *,std::allocator<char const *> > >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,std::vector<char const *,std::allocator<char const *> > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::vector<char const *,std::allocator<char const *> > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x006D4120
// FUNCTION: fn_06552
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ITEM_DESC> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,ITEM_DESC>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,ITEM_DESC>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,ITEM_DESC>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x006D41E0
// FUNCTION: fn_06553
inline auto std::_Tree<std::_Tmap_traits<int, ItemCardName, std::less<int>, std::allocator<std::pair<const int, ItemCardName>>, false>>::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int, ItemCardName, std::less<int>, std::allocator<std::pair<const int, ItemCardName>>, false>::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x006D4230
// FUNCTION: fn_06554
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,ItemMoveInfo,std::less<int>,std::allocator<std::pair<int const ,ItemMoveInfo> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,ItemMoveInfo,std::less<int>,std::allocator<std::pair<int const ,ItemMoveInfo> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x006D4280
// FUNCTION: fn_06555
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::vector<char const *,std::allocator<char const *> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<char const *,std::allocator<char const *> > > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::vector<char const *,std::allocator<char const *> >,std::less<int>,std::allocator<std::pair<int const ,std::vector<char const *,std::allocator<char const *> > > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x006D42D0
// FUNCTION: fn_06556
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,ITEM_DESC,std::less<int>,std::allocator<std::pair<int const ,ITEM_DESC> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,ITEM_DESC,std::less<int>,std::allocator<std::pair<int const ,ITEM_DESC> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

template <>
template <>
// OFFSET: 0x006D4320
// FUNCTION: fn_06557
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::_Insert_range<unsigned char const *>(const_iterator _Where, unsigned char const * _First, unsigned char const * _Last, std::forward_iterator_tag) {
  const pointer _Whereptr = _Where._Ptr;
  const auto _Count = std::_Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;

  const pointer _Oldfirst = _My_data._Myfirst;
  const pointer _Oldlast = _Mylast;
  const auto _Unused_capacity = static_cast<size_type>(_My_data._Myend - _Oldlast);
  if (_Count == 0) {
  } else if (_Count > _Unused_capacity) {
    const auto _Oldsize = static_cast<size_type>(_Oldlast - _Oldfirst);
    if (_Count > max_size() - _Oldsize) {
      _Xlength();
    }

    const size_type _Newsize = _Oldsize + _Count;
    const size_type _Newcapacity = _Calculate_growth(_Newsize);
    const pointer _Newvec = _Getal().allocate(_Newcapacity);
    const auto _Whereoff = static_cast<size_type>(_Whereptr - _Oldfirst);
    const pointer _Constructed_last = _Newvec + _Whereoff + _Count;
    pointer _Constructed_first = _Constructed_last;

    _TRY_BEGIN
    _Ucopy(_First, _Last, _Newvec + _Whereoff);
    _Constructed_first = _Newvec + _Whereoff;

    if (_Count == 1 && _Whereptr == _Oldlast) {
      _Umove_if_noexcept(_Oldfirst, _Oldlast, _Newvec);
    } else {
      _Umove(_Oldfirst, _Whereptr, _Newvec);
      _Constructed_first = _Newvec;
      _Umove(_Whereptr, _Oldlast, _Newvec + _Whereoff + _Count);
    }
    _CATCH_ALL
    _Destroy(_Constructed_first, _Constructed_last);
    _Getal().deallocate(_Newvec, _Newcapacity);
    _RERAISE;
    _CATCH_END

    _Change_array(_Newvec, _Newsize, _Newcapacity);
  } else {
    const auto _Affected_elements = static_cast<size_type>(_Oldlast - _Whereptr);
    if (_Count < _Affected_elements) {
      _Mylast = _Umove(_Oldlast - _Count, _Oldlast, _Oldlast);
      std::_Move_backward_unchecked(_Whereptr, _Oldlast - _Count, _Oldlast);
      _Destroy(_Whereptr, _Whereptr + _Count);
      _TRY_BEGIN
      _Ucopy(_First, _Last, _Whereptr);
      _CATCH_ALL

      _TRY_BEGIN
      _Umove(_Whereptr + _Count, _Whereptr + 2 * _Count, _Whereptr);
      _CATCH_ALL
      _Orphan_range(_Whereptr, _Oldlast);
      _Destroy(_Whereptr + _Count, _Mylast);
      _Mylast = _Whereptr;
      _RERAISE;
      _CATCH_END

      std::_Move_unchecked(_Whereptr + 2 * _Count, _Mylast, _Whereptr + _Count);
      _Destroy(_Oldlast, _Mylast);
      _Mylast = _Oldlast;
      _RERAISE;
      _CATCH_END
    } else {
      const pointer _Relocated = _Whereptr + _Count;
      _Mylast = _Umove(_Whereptr, _Oldlast, _Relocated);
      _Destroy(_Whereptr, _Oldlast);
      _TRY_BEGIN
      _Ucopy(_First, _Last, _Whereptr);
      _CATCH_ALL

      _TRY_BEGIN
      _Umove(_Relocated, _Mylast, _Whereptr);
      _CATCH_ALL
      _Orphan_range(_Whereptr, _Oldlast);
      _Destroy(_Relocated, _Mylast);
      _Mylast = _Whereptr;
      _RERAISE;
      _CATCH_END

      _Destroy(_Relocated, _Mylast);
      _Mylast = _Oldlast;
      _RERAISE;
      _CATCH_END
    }

    _Orphan_range(_Whereptr, _Oldlast);
  }
}

// OFFSET: 0x006D45E0
// FUNCTION: fn_06559
template <>
constexpr std::vector<const char*>::vector(const vector& _Right)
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
// OFFSET: 0x006D4870
// FUNCTION: fn_52514
constexpr std::_Alloc_construct_ptr<std::allocator<std::_List_node<int, void*>>>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}

template <>
// OFFSET: 0x006D4F20
// FUNCTION: fn_06565
inline std::list<int,std::allocator<int> >::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x006D4FE0
// FUNCTION: fn_49222
template std::pair<const int, ITEM_DESC>::~pair() noexcept;

template <>
// OFFSET: 0x006D98E0
// FUNCTION: fn_06615
constexpr void std::vector<char const *,std::allocator<char const *> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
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

template <>
// OFFSET: 0x006D9990
// FUNCTION: fn_06616
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ItemCardName>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ItemCardName>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006D9BA0
// FUNCTION: fn_06617
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ItemMoveInfo>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ItemMoveInfo>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006D9DB0
// FUNCTION: fn_06618
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::vector<char const *,std::allocator<char const *>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::vector<char const *,std::allocator<char const *>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006D9FC0
// FUNCTION: fn_06619
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ITEM_DESC>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ITEM_DESC>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006DA290
// FUNCTION: fn_06622
inline void std::list<int,std::allocator<int> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x005B8B60
// FUNCTION: fn_03425
constexpr void std::vector<char *,std::allocator<char *> >::_Reallocate_exactly(const size_type _Newcapacity) {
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
