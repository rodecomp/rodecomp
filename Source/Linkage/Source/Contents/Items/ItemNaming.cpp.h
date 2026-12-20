#pragma once
#include <map>
struct ItemCardName;

#include <cstddef>
#include <map>
#include <string>
#include <vector>
#include "Client/Replay/Replay.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include <cstdlib>
#include <cstring>
#include "Resource/MSGSTRINGID.h"

extern template void std::string::reserve(std::size_t);
extern template std::string& std::string::operator+=(const char*);
using BookItemNameTree =
  std::_Tree<std::_Tmap_traits<int, std::vector<const char*>, std::less<int>, std::allocator<std::pair<const int, std::vector<const char*>>>, false>>;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const int, std::vector<const char*>>, void*>*>
BookItemNameTree::_Find_lower_bound<int>(const int&) const;
template __declspec(noinline) void std::vector<unsigned char>::_Tidy() noexcept;
template __declspec(noinline) void std::vector<unsigned char>::_Buy_raw(const std::size_t);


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

#include "Client/Replay/Replay.h"
#include "Contents/Items/ItemId.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "UI/Text/UITextViewer.h"
#include <cstdlib>
#include <cstring>
#include <vector>
#include "Resource/MSGSTRINGID.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Client/Application/ErrorDialog.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "File/CommonObject.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Contents/Items/ItemInfoMgr.h"
template __declspec(noinline) void std::vector<const char*>::_Change_array(const char** const, const std::size_t, const std::size_t);
template __declspec(noinline) char** std::allocator<char*>::allocate(const std::size_t);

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

template __forceinline unsigned char* std::vector<unsigned char>::_Umove(unsigned char*, unsigned char*, unsigned char*);
template __declspec(noinline) void std::vector<unsigned char>::_Change_array(unsigned char* const, const std::size_t, const std::size_t);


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

template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const int, ItemCardName>, void*>*> std::_Tree<std::_Tmap_traits<int, ItemCardName, std::less<int>, std::allocator<std::pair<const int, ItemCardName>>, false>>::_Find_lower_bound<int>(const int&) const;

template __forceinline bool std::less<std::string>::operator()(const std::string&, const std::string&) const;
template __forceinline int std::string::compare(const std::string&) const noexcept;
template __forceinline std::_Tree_temp_node<std::map<std::string, int>::_Mybase::_Alnode>::_Tree_temp_node(
  std::map<std::string, int>::_Mybase::_Alnode&, std::map<std::string, int>::_Mybase::_Nodeptr, const std::piecewise_construct_t&, std::tuple<std::string&&>&&, std::tuple<>&&
);
template __forceinline std::pair<std::_Tree_node<std::pair<const std::string, int>, void*>*, bool> std::map<std::string, int>::_Try_emplace<std::string>(std::string&&);
template int& std::map<std::string, int>::operator[](std::string&&);

#include "Linkage/Source/UI/Window/StringIntMapIndex.h"
