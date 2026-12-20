#pragma once
namespace myGPack {
  struct PakEntry;
}
#include <vector>
template <>
constexpr void
std::vector<myGPack::PakEntry, std::allocator<myGPack::PakEntry>>::_Change_array(const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity);
namespace myGPack {
  struct PakEntry;
}
#include <vector>
template <>
constexpr void std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::_Umove_if_noexcept(pointer _First, pointer _Last, pointer _Dest);
namespace myGPack {
  struct PakEntry;
}
#include <xmemory>
template <>
constexpr myGPack::PakEntry* std::allocator<myGPack::PakEntry>::allocate(const size_t _Count);

#include "Archive/GPakUpdate.h"
#include "Archive/GPak.h"
#include <vector>
#include <map>

#include "Archive/PakUsedBlock.h"

#include <set>
#include "Archive/PakFile.h"
#include "Archive/PakCipher.h"
#include <algorithm>
#include <cstring>
#include <zlib.h>
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;

template <>
// OFFSET: 0x005F7150
// FUNCTION: fn_04030
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::_Reallocate_exactly(const size_type _Newcapacity) {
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
// OFFSET: 0x005F7280
// FUNCTION: fn_04031
constexpr void std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::_Reallocate_exactly(const size_type _Newcapacity) {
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

template __declspec(noinline) std::pair<std::set<PakUsedBlock>::iterator, bool> std::set<PakUsedBlock>::_Mybase::insert<false, 0>(PakUsedBlock&&);
template class std::_Func_impl_no_alloc<bool (*)(std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>), bool, std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>>;


template <>
// OFFSET: 0x005F6AC0
// FUNCTION: fn_04026
std::_Tree_val<std::_Tree_simple_types<myGPack::PakFreeBlock>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<myGPack::PakFreeBlock>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005F6EE0
// FUNCTION: fn_04028
inline std::_Tree_val<std::_Tree_simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x005F73A0
// FUNCTION: fn_04033
constexpr void std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry>>::_Tidy() noexcept {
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

template __forceinline void std::vector<unsigned char>::_Buy_raw(const std::size_t);


template <>
// OFFSET: 0x0057C380
// FUNCTION: fn_02602
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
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
template <>
// OFFSET: 0x005ED980
// FUNCTION: fn_03986
constexpr auto std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::_Emplace_reallocate<myGPack::PakEntry const &>(const pointer _Whereptr, myGPack::PakEntry const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<myGPack::PakEntry const &>(_Val));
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
// OFFSET: 0x005F7660
// FUNCTION: fn_04043
constexpr auto std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::erase(const_iterator _Where) noexcept(std::is_nothrow_move_assignable_v<value_type>) -> iterator {
  const pointer _Whereptr = _Where._Ptr;
  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;

  _Orphan_range(_Whereptr, _Mylast);
  std::_Move_unchecked(_Whereptr + 1, _Mylast, _Whereptr);
  _Alty_traits::destroy(_Getal(), std::_Unfancy(_Mylast - 1));
  --_Mylast;
  return iterator(_Whereptr, std::addressof(_My_data));
}

template <>
template <>
// OFFSET: 0x005EDF80
// FUNCTION: fn_03992
constexpr void std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::_Insert_range<myGPack::PakEntry *>(const_iterator _Where, myGPack::PakEntry * _First, myGPack::PakEntry * _Last, std::forward_iterator_tag) {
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

template <>
// OFFSET: 0x005EF4E0
// FUNCTION: fn_04005
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<myGPack::PakFreeBlock> >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<myGPack::PakFreeBlock> >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<myGPack::PakFreeBlock> >::_Min(_Ptr->_Right);
  }

  return *this;
}

template <>
// OFFSET: 0x005F67F0
// FUNCTION: fn_04024
inline auto std::_Tree_val<std::_Tree_simple_types<myGPack::PakFreeBlock> >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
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
template <>
// OFFSET: 0x005EDAF0
// FUNCTION: fn_03987
inline void std::_Tree_val<std::_Tree_simple_types<myGPack::PakFreeBlock> >::_Erase_tree<std::allocator<std::_Tree_node<myGPack::PakFreeBlock,void *> >>(std::allocator<std::_Tree_node<myGPack::PakFreeBlock,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<myGPack::PakFreeBlock,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x005EDBD0
// FUNCTION: fn_03989
inline void std::_Tree_val<std::_Tree_simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Erase_tree<std::allocator<std::_Tree_node<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *> >>(std::allocator<std::_Tree_node<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x005F76A0
// FUNCTION: fn_04044
inline void std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::push_back(value_type&& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, std::move(_Val));
}

// OFFSET: 0x005EDC50
// FUNCTION: fn_03990
template <>
template <>
inline auto std::_Tree<std::_Tset_traits<myGPack::PakFreeBlock,std::less<myGPack::PakFreeBlock>,std::allocator<myGPack::PakFreeBlock>,0> >::_Find_lower_bound<myGPack::PakFreeBlock>(const myGPack::PakFreeBlock& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tset_traits<myGPack::PakFreeBlock,std::less<myGPack::PakFreeBlock>,std::allocator<myGPack::PakFreeBlock>,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x005F6770
// FUNCTION: fn_04023
constexpr void std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::_Change_array(
  const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
  }

  _Myfirst = _Newvec;
  _Mylast = _Newvec + _Newsize;
  _Myend = _Newvec + _Newcapacity;
}

template <>
// OFFSET: 0x005F74B0
// FUNCTION: fn_04036
constexpr void std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::_Umove_if_noexcept(pointer _First, pointer _Last, pointer _Dest) {
  _Umove_if_noexcept1(_First, _Last, _Dest,
    std::bool_constant<std::disjunction_v<std::is_nothrow_move_constructible<myGPack::PakEntry>, std::negation<std::is_copy_constructible<myGPack::PakEntry>>>>{});
}

template <>
// OFFSET: 0x005F7500
// FUNCTION: fn_04038
constexpr myGPack::PakEntry* std::allocator<myGPack::PakEntry>::allocate(const size_t _Count) {
  return static_cast<myGPack::PakEntry*>(std::_Allocate<std::_New_alignof<myGPack::PakEntry>>(std::_Get_size_of_n<sizeof(myGPack::PakEntry)>(_Count)));
}

template std::_Tree<std::_Tmap_traits<int, std::pair<int, int>, std::less<int>, std::allocator<std::pair<const int, std::pair<int, int>>>, false>>::~_Tree() noexcept;
