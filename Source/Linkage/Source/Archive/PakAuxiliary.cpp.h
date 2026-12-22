#pragma once

#include "Archive/GPak.h"

extern template void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<unsigned short const ,PakObfuscated<PakArchiveKeyRecord> > > > > > >::_Tidy() noexcept;

#include <memory>

#include "Archive/GPakEx.h"

using PakAuxiliaryCipherGostDecryption =
  GPakEx::CipherModeFinal<GPakEx::GOST, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::DECRYPTION, GPakEx::GOST::Dec>, GPakEx::CBC_Decryption>;
using PakAuxiliaryCipherIdea =
  GPakEx::CipherModeFinal<GPakEx::IDEA, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::DECRYPTION, GPakEx::IDEA::Base>, GPakEx::CBC_Decryption>;

// OFFSET: 0x006563E0
// FUNCTION: fn_05073
template void std::generate<std::_Array_iterator<std::uint8_t, 5>, std::reference_wrapper<PakUniformRandom>>(
    std::_Array_iterator<std::uint8_t, 5>, std::_Array_iterator<std::uint8_t, 5>, std::reference_wrapper<PakUniformRandom>);

template <>
// OFFSET: 0x006564D0
// FUNCTION: fn_45535
__declspec(noinline) std::shared_ptr<PakAuxiliaryCipherGostDecryption> std::make_shared<PakAuxiliaryCipherGostDecryption>() {
  const auto _Rx = new std::_Ref_count_obj2<PakAuxiliaryCipherGostDecryption>();
  std::shared_ptr<PakAuxiliaryCipherGostDecryption> _Ret;
  _Ret._Set_ptr_rep_and_enable_shared(std::addressof(_Rx->_Storage._Value), _Rx);
  return _Ret;
}
template <>
// OFFSET: 0x00656710
// FUNCTION: fn_45538
__declspec(noinline) std::shared_ptr<PakAuxiliaryCipherIdea> std::make_shared<PakAuxiliaryCipherIdea>() {
  const auto _Rx = new std::_Ref_count_obj2<PakAuxiliaryCipherIdea>();
  std::shared_ptr<PakAuxiliaryCipherIdea> _Ret;
  _Ret._Set_ptr_rep_and_enable_shared(std::addressof(_Rx->_Storage._Value), _Rx);
  return _Ret;
}
template <>
// OFFSET: 0x006572E0
// FUNCTION: fn_05086
std::_Ref_count_obj2<PakAuxiliaryCipherGostDecryption>::~_Ref_count_obj2() noexcept {
}
template <>
// OFFSET: 0x00657310
// FUNCTION: fn_05089
std::_Ref_count_obj2<PakAuxiliaryCipherIdea>::~_Ref_count_obj2() noexcept {
}
template <>
// OFFSET: 0x0065A200
// FUNCTION: fn_05121
void std::_Ref_count_obj2<PakAuxiliaryCipherGostDecryption>::_Delete_this() noexcept {
  delete this;
}
template <>
// OFFSET: 0x0065A230
// FUNCTION: fn_05124
void std::_Ref_count_obj2<PakAuxiliaryCipherIdea>::_Delete_this() noexcept {
  delete this;
}
template <>
// OFFSET: 0x0065A250
// FUNCTION: fn_05126
void std::_Ref_count_obj2<PakAuxiliaryCipherGostDecryption>::_Destroy() noexcept {
  std::_Destroy_in_place(this->_Storage._Value);
}
template <>
// OFFSET: 0x0065A280
// FUNCTION: fn_05129
void std::_Ref_count_obj2<PakAuxiliaryCipherIdea>::_Destroy() noexcept {
  std::_Destroy_in_place(this->_Storage._Value);
}
