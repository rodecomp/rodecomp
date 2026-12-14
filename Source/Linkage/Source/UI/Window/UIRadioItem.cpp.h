#pragma once
#include "UI/Buttons/UIRadioButton.h"

#include <functional>

template <>
// OFFSET: 0x009E9290
// FUNCTION: fn_14501
inline void std::_Func_class<void,CUIRadioButton *>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}
