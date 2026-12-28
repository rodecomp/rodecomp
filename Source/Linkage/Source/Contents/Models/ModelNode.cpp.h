#pragma once
#include <map>
struct ModelTextureTransform;
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,ModelTextureTransform,std::less<int>,std::allocator<std::pair<int const ,ModelTextureTransform> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr>;

#include <map>
#include "Contents/Models/ModelNode.h"
#include <cstring>
#include <memory>
#include <vector>
#include "Contents/Models/ModelActor.h"
#include "Contents/Models/ModelRendering.h"
#include "Render/Primitives/RenderCommandPool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Primitives/RenderVertexPool.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Resource/World/WorldResource.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Client/Mode/ModeMgr.h"
#include <algorithm>
#include <bit>

// OFFSET: 0x00AB60B0
// FUNCTION: fn_17467
template <>
std::_Tree<std::_Tmap_traits<int, ModelTextureTransform, std::less<int>, std::allocator<std::pair<int const, ModelTextureTransform>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x00AB62A0
// FUNCTION: fn_48622
template std::map<int, ModelTextureTransform>::~map() noexcept;

// OFFSET: 0x00AB62F0
// FUNCTION: fn_17468
template <>
constexpr std::vector<ModelFaceState, std::allocator<ModelFaceState>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00AB6390
// FUNCTION: fn_17469
template <>
constexpr std::vector<ModelScaleKey, std::allocator<ModelScaleKey>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00ABC620
// FUNCTION: fn_17530
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ModelTextureTransform>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,ModelTextureTransform>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x00AB5420
// FUNCTION: fn_17455
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ModelTextureTransform> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,ModelTextureTransform>,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,ModelTextureTransform>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,ModelTextureTransform>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x00AB5590
// FUNCTION: fn_17458
constexpr void std::vector<CTexture *,std::allocator<CTexture *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x00ABC2B0
// FUNCTION: fn_17522
constexpr void std::vector<ModelPositionKey,std::allocator<ModelPositionKey> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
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
// OFFSET: 0x00ABC3C0
// FUNCTION: fn_17523
constexpr void std::vector<ModelRotationKey,std::allocator<ModelRotationKey> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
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
// OFFSET: 0x00ABCC20
// FUNCTION: fn_17540
constexpr void std::vector<ModelFaceState,std::allocator<ModelFaceState> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

template <>
template <>
// OFFSET: 0x00AB5540
// FUNCTION: fn_17457
inline auto std::_Tree<std::_Tmap_traits<int,ModelTextureTransform,std::less<int>,std::allocator<std::pair<int const ,ModelTextureTransform> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,ModelTextureTransform,std::less<int>,std::allocator<std::pair<int const ,ModelTextureTransform> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x00AB5310
// FUNCTION: fn_17454
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,ModelTextureChannels,std::less<int>,std::allocator<std::pair<int const ,ModelTextureChannels> >,0> >::_Copy_nodes<std::_Tree<std::_Tmap_traits<int,ModelTextureChannels,std::less<int>,std::allocator<std::pair<int const ,ModelTextureChannels> >,0> >::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, std::_Tree<std::_Tmap_traits<int,ModelTextureChannels,std::less<int>,std::allocator<std::pair<int const ,ModelTextureChannels> >,0> >::_Copy_tag _Movefl) -> _Nodeptr {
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
