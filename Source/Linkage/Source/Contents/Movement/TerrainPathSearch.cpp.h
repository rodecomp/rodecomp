#pragma once
#include <vector>

#include "Contents/Movement/TerrainPathSearch.h"
#include "Resource/World/TerrainResource.h"
#include <algorithm>
#include <cstdlib>

extern template std::_Tree_node<std::pair<int const ,PathNode *>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,PathNode *> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,PathNode *>,void *> *>,std::_Tree_node<std::pair<int const ,PathNode *>,void *> * const) noexcept;
template <>
template <>
// OFFSET: 0x00AD78B0
// FUNCTION: fn_17853
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,PathNode *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,PathNode *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x00AD7C70
// FUNCTION: fn_17859
constexpr void std::vector<PathNode,std::allocator<PathNode> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, const std::_Value_init_tag& _Val) {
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

// OFFSET: 0x00AD79A0
// FUNCTION: fn_17855
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,PathNode *,std::less<int>,std::allocator<std::pair<int const ,PathNode *> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,PathNode *,std::less<int>,std::allocator<std::pair<int const ,PathNode *> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x00AD7920
// FUNCTION: fn_17854
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,C3dAttr *> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,C3dAttr *>,void *> > >(std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,C3dAttr *>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,C3dAttr *>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x00AD76E0
// FUNCTION: fn_17852
constexpr auto std::vector<PathNode *,std::allocator<PathNode *> >::_Emplace_reallocate<PathNode * const &>(const pointer _Whereptr, PathNode * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<PathNode * const &>(_Val));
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
// OFFSET: 0x00AD9B80
// FUNCTION: fn_17890
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,PathNode *> > >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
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
