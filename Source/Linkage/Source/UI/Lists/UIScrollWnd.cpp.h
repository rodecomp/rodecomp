#pragma once

#include <new>
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Window/UIEnums.h"
#include "UI/Lists/UIScrollWnd.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "UI/Lists/UIScrollBar.h"
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <list>
#include <utility>
#include <map>

extern template std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> *>,std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> * const) noexcept;
template <>
// OFFSET: 0x009AC490
// FUNCTION: fn_13774
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >::_Min(_Ptr->_Right);
  }

  return *this;
}

// OFFSET: 0x009AC1E0
// FUNCTION: fn_13771
template <>
inline std::_Tree<std::_Tmap_traits<UIWindow *, POINT, std::less<UIWindow *>, std::allocator<std::pair<UIWindow * const, POINT>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x009ABFD0
// FUNCTION: fn_13769
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> > >(std::allocator<std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x009ADB10
// FUNCTION: fn_13790
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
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
// OFFSET: 0x009AC380
// FUNCTION: fn_13773
inline auto std::map<UIWindow *,tagPOINT,std::less<UIWindow *>,std::allocator<std::pair<UIWindow * const,tagPOINT> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x009ADE90
// FUNCTION: fn_13793
inline void std::_Tree<std::_Tmap_traits<UIWindow *,tagPOINT,std::less<UIWindow *>,std::allocator<std::pair<UIWindow * const,tagPOINT> >,0> >::clear() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Orphan_ptr(nullptr);
  auto _Head = _Scary->_Myhead;
  _Scary->_Erase_tree(_Getal(), _Head->_Parent);
  _Head->_Parent = _Head;
  _Head->_Left = _Head;
  _Head->_Right = _Head;
  _Scary->_Mysize = 0;
}
