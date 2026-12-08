#pragma once

#include "Render/Primitives/RenderVertexPool.h"
#include "Render/Textures/SpriteAtlas.h"
#include <list>
#include <unordered_map>
#include <vector>

template <>
// OFFSET: 0x00561C60
// FUNCTION: fn_47691
std::list<std::pair<const SpriteAtlas::Key, SpriteAtlasRecord*>>::~list() noexcept {
  this->_Tidy();
}
// OFFSET: 0x00561CD0
// FUNCTION: fn_47690
template std::unordered_map<SpriteAtlas::Key, SpriteAtlasRecord*, SpriteAtlas::Hash>::~unordered_map();
template __declspec(noinline) std::vector<RenderVertexPool::Vertex>::~vector();

template <>
// OFFSET: 0x00562370
// FUNCTION: fn_02178
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const SpriteAtlas::Key,SpriteAtlasRecord *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  auto& _Alvec = _Mypair._Get_first();
  if (_Oldsize < _Cells) {
    const auto _Newvec = _Alvec.allocate(_Cells);
    if (_Oldsize != 0) {
      _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
      _Alvec.deallocate(_Mypair._Myval2._Myfirst, _Oldsize);
    }

    _Mypair._Myval2._Myfirst = _Newvec;
    const auto _Newend = _Newvec + _Cells;
    _Mypair._Myval2._Mylast = _Newend;
    _Mypair._Myval2._Myend = _Newend;
    std::uninitialized_fill(_Newvec, _Newend, _Val);
  } else {
    std::fill(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast, _Val);
  }
}
