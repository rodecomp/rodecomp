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
