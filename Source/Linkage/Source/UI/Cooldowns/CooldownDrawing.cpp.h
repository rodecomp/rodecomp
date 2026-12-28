#pragma once

#include "Render/Primitives/RenderCommandPool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include <vector>



template <>
template <>
// OFFSET: 0x00CA5A40
// FUNCTION: fn_20952
constexpr auto std::vector<RenderCommand *,std::allocator<RenderCommand *> >::_Emplace_reallocate<RenderCommand * &>(const pointer _Whereptr, RenderCommand * & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<RenderCommand * &>(_Val));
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

  {
    auto& _Data = _Mypair._Myval2;
    pointer& _First = _Data._Myfirst;
    pointer& _Last = _Data._Mylast;
    pointer& _End = _Data._Myend;

    _Data._Orphan_all();
    if (_First) {
      _Destroy(_First, _Last);
      _Getal().deallocate(_First, static_cast<size_type>(_End - _First));
    }

    _First = _Newvec;
    _Last = _Newvec + _Newsize;
    _End = _Newvec + _Newcapacity;
  }
  return _Newvec + _Whereoff;
}
