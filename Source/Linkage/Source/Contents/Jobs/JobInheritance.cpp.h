#pragma once

#include "Utility/Cipher/EncryptedName.h"

template char* EncryptedName<14, 0xB5F3F779237315F3ULL>::Text();
template char* EncryptedName<14, 0x6BC977B3B5993503ULL>::Text();
template char* EncryptedName<14, 0x91493751EF33B5FDULL>::Text();
template char* EncryptedName<18, 0x0DF5B33D9F21EB79ULL>::Text();
template char* EncryptedName<14, 0x01E7898D9D235DDFULL>::Text();
template char* EncryptedName<14, 0x6961FF056999A303ULL>::Text();
template char* EncryptedName<14, 0x9DEFC105A1EB2F71ULL>::Text();
template char* EncryptedName<14, 0xC7FB6DF18577D34BULL>::Text();
template char* EncryptedName<14, 0xBD3F430159B551FDULL>::Text();
template char* EncryptedName<14, 0x2B477F9B5B39B301ULL>::Text();
template char* EncryptedName<10, 0x5B832361BDA77197ULL>::Text();
template char* EncryptedName<10, 0xEB3D4FAB0FC183DBULL>::Text();
template char* EncryptedName<10, 0xFFBF43D1FFD5FF49ULL>::Text();
template char* EncryptedName<18, 0xE51B29334D353B81ULL>::Text();
template char* EncryptedName<18, 0x8F3F2FA959977F9FULL>::Text();
template char* EncryptedName<18, 0x7FE563BD3FB7F925ULL>::Text();
template char* EncryptedName<18, 0x8B3FA35B5BDDDF89ULL>::Text();
template char* EncryptedName<22, 0x7DB1050779034DE7ULL>::Text();
template char* EncryptedName<22, 0x5D6B3B1DEB2397B1ULL>::Text();
template char* EncryptedName<22, 0x07112F85A39F4FABULL>::Text();
template char* EncryptedName<16, 0x45E3F103CBB5F157ULL>::Text();
template char* EncryptedName<12, 0x936F3D2FFDFD87F5ULL>::Text();
template char* EncryptedName<16, 0x2D33791F67AD47DFULL>::Text();
template char* EncryptedName<12, 0x6B3301E1A3079125ULL>::Text();
template char* EncryptedName<20, 0x2F2701A7E56D3D89ULL>::Text();
template char* EncryptedName<18, 0xC39FB559A17D3963ULL>::Text();
template char* EncryptedName<23, 0x71B7691737C5A1AFULL>::Text();
template char* EncryptedName<18, 0x899D11BB83695B0DULL>::Text();
template char* EncryptedName<23, 0x2B8725D7E95325F5ULL>::Text();
template char* EncryptedName<10, 0x7989830DE73B9DBDULL>::Text();
template char* EncryptedName<10, 0xBDADDD87C5A50B6BULL>::Text();
template char* EncryptedName<16, 0xA7471985F93F9BDFULL>::Text();
template char* EncryptedName<12, 0x5FFD7FABB5D1EF57ULL>::Text();
template char* EncryptedName<16, 0xD3E5516F89F161D1ULL>::Text();
template char* EncryptedName<12, 0xF535E561137F138DULL>::Text();
template char* EncryptedName<18, 0xABED6971354375C3ULL>::Text();
template char* EncryptedName<18, 0x01C9FBA7819FFBD7ULL>::Text();
template char* EncryptedName<10, 0xFBAD074BDB2B77A1ULL>::Text();
template char* EncryptedName<10, 0x6BA557130BDFE997ULL>::Text();
template char* EncryptedName<10, 0x050DF16FC75B25B9ULL>::Text();
template char* EncryptedName<18, 0x6D05D5271B5D65C3ULL>::Text();
template char* EncryptedName<18, 0x3D8387EF97A37DCFULL>::Text();


#include "Client/Mode/CGameMode.h"

template <>
template <>
// OFFSET: 0x00E04A90
// FUNCTION: fn_23719
constexpr auto std::vector<std::pair<int,int>,std::allocator<std::pair<int,int> > >::_Emplace_reallocate<std::pair<int,int> >(const pointer _Whereptr, std::pair<int,int>&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::pair<int,int>>(_Val0));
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
