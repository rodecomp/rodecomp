#pragma once
#include <random>
template <>
inline std::mt19937::mersenne_twister_engine(result_type _Xx0);
template <>
inline unsigned int std::mersenne_twister<unsigned int,32,624,397,31,0x9908b0df,11,7,0x9d2c5680,15,0xefc60000,18>::operator()();

#include "Utility/Random/RandomBytes.h"
#include <random>

template __declspec(noinline) std::mt19937::mersenne_twister_engine(std::mt19937::result_type);

template <>
// OFFSET: 0x0061D210
// FUNCTION: fn_04428
inline std::mt19937::mersenne_twister_engine(result_type _Xx0) : _Mybase(_Xx0, 0xffffffff, 1812433253) {}

template <>
// OFFSET: 0x0061D2C0
// FUNCTION: fn_04429
inline unsigned int std::mersenne_twister<unsigned int,32,624,397,31,0x9908b0df,11,7,0x9d2c5680,15,0xefc60000,18>::operator()() {
    if (this->_Idx == 624) {
        _Refill_upper();
    } else if (2 * 624 <= this->_Idx) {
        _Refill_lower();
    }

    unsigned int _Res = this->_Ax[this->_Idx++] & _WMSK;
    _Res ^= (_Res >> 11) & _Dxval;
    _Res ^= (_Res << 7) & 0x9d2c5680;
    _Res ^= (_Res << 15) & 0xefc60000;
    _Res ^= (_Res & _WMSK) >> 18;
    return _Res;
}

template <>
// OFFSET: 0x0061DC60
// FUNCTION: fn_04432
inline unsigned int std::_Rng_from_urng<unsigned int,std::mt19937>::_Get_bits() {
  for (;;) {
    unsigned int _Val = _Ref() - (std::mt19937::min)();

    if (_Val <= _Bmask) {
      return _Val;
    }
  }
}
