#pragma once
#include <vector>
namespace myGPack {
  struct PakEntry;
}
#include <vector>
namespace myGPack {
  struct PakEntry;
}
template <>
constexpr std::vector<myGPack::PakEntry>::~vector() noexcept;

#include <algorithm>
#include <functional>
#include <memory>
#include <random>
#include <unordered_map>

#include "Archive/GPak.h"
#include "Archive/GPakEx.h"
#include "Archive/PakCrypter.h"
#include "Archive/PakDecryptBodies.h"
#include "Utility/AES.h"
#include <set>
#include <vector>
#include "Archive/GPakUpdate.h"
#include "Archive/PakAuxiliary.h"
#include "Archive/PakCipher.h"
#include "Security/ThemidaMgr.h"
#include "Utility/Cipher/AES.h"
#include "Utility/Hash/SHA3.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Compression.h"
#include "Utility/Hash/XxHash32.h"
#include "Utility/Random/RandomBytes.h"
#include "Utility/Hash/XxHash3.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <emmintrin.h>
#include <intrin.h>
#include <span>
#include <xhash>
#include <zlib.h>
extern template std::vector<unsigned char>::vector(const std::size_t, const std::allocator<unsigned char>&);
template void std::vector<unsigned char>::_Buy_nonzero(const std::size_t);
template __declspec(noinline) void std::vector<unsigned char>::_Change_array(unsigned char* const, const std::size_t, const std::size_t);

using PakDecryptCallable = bool (*)(std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>);
using PakDecryptImpl = std::_Func_impl_no_alloc<
  PakDecryptCallable, bool, std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>,
  std::span<std::uint8_t>>;
using PakCrypterNode = std::_List_node<PakCrypterMap::value_type, void*>;
using PakCipherAliasMap = std::unordered_map<std::uint16_t, std::uint16_t>;
using PakAuxiliaryRandom = std::_Rng_from_urng<unsigned int, std::ranlux24>;
using PakRanluxBase = std::_Swc_base<unsigned int, 10, 24, std::_Swc_traits<unsigned int, 16777216, 24>>;
using PakAuxiliaryCipherGostDecryption =
  GPakEx::CipherModeFinal<GPakEx::GOST, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::DECRYPTION, GPakEx::GOST::Dec>, GPakEx::CBC_Decryption>;
using PakAuxiliaryCipherGostEncryption =
  GPakEx::CipherModeFinal<GPakEx::GOST, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::GOST::Enc>, GPakEx::CFB_Decryption>;
using PakAuxiliaryCipherThreeWay =
  GPakEx::CipherModeFinal<GPakEx::ThreeWay, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::ThreeWay::Enc>, GPakEx::CFB_Decryption>;
using PakAuxiliaryCipherIdea =
  GPakEx::CipherModeFinal<GPakEx::IDEA, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::DECRYPTION, GPakEx::IDEA::Base>, GPakEx::CBC_Decryption>;
template <class Map>
using PakTraitsOf = std::_Umap_traits<
  typename Map::key_type, typename Map::mapped_type, std::_Uhash_compare<typename Map::key_type, typename Map::hasher, typename Map::key_equal>,
  typename Map::allocator_type, false>;
template <class Map>
using PakHashOf = std::_Hash<PakTraitsOf<Map>>;

template <>
// OFFSET: 0x006468C0
// FUNCTION: fn_04883
__declspec(noinline) constexpr void std::fill<PakHashOf<PakCrypterMap>::_Unchecked_iterator*, PakHashOf<PakCrypterMap>::_Unchecked_iterator>(
  PakHashOf<PakCrypterMap>::_Unchecked_iterator* const _First, PakHashOf<PakCrypterMap>::_Unchecked_iterator* const _Last, const PakHashOf<PakCrypterMap>::_Unchecked_iterator& _Val
) {
  std::_Adl_verify_range(_First, _Last);
  if constexpr (std::_Is_vb_iterator<PakHashOf<PakCrypterMap>::_Unchecked_iterator*, true>) {
    std::_Fill_vbool(_First, _Last, _Val);
  } else {
    auto _UFirst = std::_Get_unwrapped(_First);
    const auto _ULast = std::_Get_unwrapped(_Last);
    if (!std::is_constant_evaluated()) {
      if constexpr (std::_Fill_memset_is_safe<decltype(_UFirst), PakHashOf<PakCrypterMap>::_Unchecked_iterator>) {
        std::_Fill_memset(_UFirst, _Val, static_cast<size_t>(_ULast - _UFirst));
        return;
      } else if constexpr (std::_Fill_zero_memset_is_safe<decltype(_UFirst), PakHashOf<PakCrypterMap>::_Unchecked_iterator>) {
        if (std::_Is_all_bits_zero(_Val)) {
          std::_Fill_zero_memset(_UFirst, static_cast<size_t>(_ULast - _UFirst));
          return;
        }
      }
    }

    for (; _UFirst != _ULast; ++_UFirst) {
      *_UFirst = _Val;
    }
  }
}
template <>
// OFFSET: 0x00646930
// FUNCTION: fn_04884
__declspec(noinline) constexpr void std::fill<PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator*, PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator>(
  PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator* const _First, PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator* const _Last, const PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator& _Val
) {
  std::_Adl_verify_range(_First, _Last);
  if constexpr (std::_Is_vb_iterator<PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator*, true>) {
    std::_Fill_vbool(_First, _Last, _Val);
  } else {
    auto _UFirst = std::_Get_unwrapped(_First);
    const auto _ULast = std::_Get_unwrapped(_Last);
    if (!std::is_constant_evaluated()) {
      if constexpr (std::_Fill_memset_is_safe<decltype(_UFirst), PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator>) {
        std::_Fill_memset(_UFirst, _Val, static_cast<size_t>(_ULast - _UFirst));
        return;
      } else if constexpr (std::_Fill_zero_memset_is_safe<decltype(_UFirst), PakHashOf<PakDecryptFunctionMap>::_Unchecked_iterator>) {
        if (std::_Is_all_bits_zero(_Val)) {
          std::_Fill_zero_memset(_UFirst, static_cast<size_t>(_ULast - _UFirst));
          return;
        }
      }
    }

    for (; _UFirst != _ULast; ++_UFirst) {
      *_UFirst = _Val;
    }
  }
}
template <>
// OFFSET: 0x00654D10
// FUNCTION: fn_05051
void std::_Hash_vec<PakHashOf<PakCrypterMap>::_Aliter>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  _STL_INTERNAL_CHECK(_Oldsize <= _Cells);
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
template <>
// OFFSET: 0x00654E00
// FUNCTION: fn_05052
void std::_Hash_vec<PakHashOf<PakDecryptFunctionMap>::_Aliter>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  _STL_INTERNAL_CHECK(_Oldsize <= _Cells);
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
template <>
// OFFSET: 0x00654EF0
// FUNCTION: fn_05053
bool PakHashOf<PakCrypterMap>::_Check_rehash_required_1() const noexcept {
  const size_type _Oldsize = _List._Mypair._Myval2._Mysize;
  const auto _Newsize = _Oldsize + 1;
  return max_load_factor() < static_cast<float>(_Newsize) / static_cast<float>(bucket_count());
}
template <>
// OFFSET: 0x00654F60
// FUNCTION: fn_05055
inline void PakDecryptImpl::_Delete_this(bool _Dealloc) noexcept {
  this->~_Func_impl_no_alloc();
  if (_Dealloc) {
    _Deallocate<alignof(_Func_impl_no_alloc)>(this, sizeof(_Func_impl_no_alloc));
  }
}
template <>
// OFFSET: 0x00654FB0
// FUNCTION: fn_05056
inline bool PakDecryptImpl::_Do_call(
  std::string_view&& _Name, std::span<const std::uint8_t, 60>&& _Key, std::span<const std::uint8_t, 16>&& _Iv, std::span<const std::uint8_t>&& _Src, std::span<std::uint8_t>&& _Dst
) {
  return std::_Invoker_ret<bool>::_Call(
    _Callee, std::forward<std::string_view>(_Name), std::forward<std::span<const std::uint8_t, 60>>(_Key), std::forward<std::span<const std::uint8_t, 16>>(_Iv),
    std::forward<std::span<const std::uint8_t>>(_Src), std::forward<std::span<std::uint8_t>>(_Dst)
  );
}
template <>
// OFFSET: 0x00654FF0
// FUNCTION: fn_05057
void PakHashOf<PakCrypterMap>::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();
  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();
  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = PakTraitsOf<PakCrypterMap>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);
    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];
    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, PakTraitsOf<PakCrypterMap>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, PakTraitsOf<PakCrypterMap>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}
template <>
// OFFSET: 0x00655190
// FUNCTION: fn_05058
void PakHashOf<PakDecryptFunctionMap>::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();
  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();
  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = PakTraitsOf<PakDecryptFunctionMap>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);
    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];
    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, PakTraitsOf<PakDecryptFunctionMap>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, PakTraitsOf<PakDecryptFunctionMap>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}
template <>
// OFFSET: 0x00655330
// FUNCTION: fn_05059
inline const void* PakDecryptImpl::_Get() const noexcept {
  return std::addressof(_Callee);
}
template <>
// OFFSET: 0x00655340
// FUNCTION: fn_05060
auto PakHashOf<PakCrypterMap>::_Insert_new_node_before(const std::size_t _Hashval, const _Nodeptr _Insert_before, const _Nodeptr _Newnode) noexcept -> _Nodeptr {
  const _Nodeptr _Insert_after = _Insert_before->_Prev;
  ++_List._Mypair._Myval2._Mysize;
  std::_Construct_in_place(_Newnode->_Next, _Insert_before);
  std::_Construct_in_place(_Newnode->_Prev, _Insert_after);
  _Insert_after->_Next = _Newnode;
  _Insert_before->_Prev = _Newnode;

  const auto _Head = _List._Mypair._Myval2._Myhead;
  const auto _Bucket_array = _Vec._Mypair._Myval2._Myfirst;
  const size_type _Bucket = _Hashval & _Mask;
  _Unchecked_iterator& _Bucket_lo = _Bucket_array[_Bucket << 1];
  _Unchecked_iterator& _Bucket_hi = _Bucket_array[(_Bucket << 1) + 1];
  if (_Bucket_lo._Ptr == _Head) {
    _Bucket_lo._Ptr = _Newnode;
    _Bucket_hi._Ptr = _Newnode;
  } else if (_Bucket_lo._Ptr == _Insert_before) {
    _Bucket_lo._Ptr = _Newnode;
  } else if (_Bucket_hi._Ptr == _Insert_after) {
    _Bucket_hi._Ptr = _Newnode;
  }

  return _Newnode;
}
template <>
// OFFSET: 0x006553C0
// FUNCTION: fn_05062
void PakHashOf<PakCrypterMap>::_Rehash_for_1() {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  const auto _Newsize = _Oldsize + 1;
  _Forced_rehash(_Desired_grow_bucket_count(_Newsize));
}
template <>
// OFFSET: 0x00655460
// FUNCTION: fn_05064
inline const type_info& PakDecryptImpl::_Target_type() const noexcept {
  return typeid(PakDecryptCallable);
}
template <>
// OFFSET: 0x00655470
// FUNCTION: fn_05065
auto PakHashOf<PakDecryptFunctionMap>::_Unchecked_erase(_Nodeptr _First, const _Nodeptr _Last) noexcept -> _Nodeptr {
  if (_First == _Last) {
    return _Last;
  }

  const auto _End = _List._Mypair._Myval2._Myhead;
  const auto _Bucket_bounds = _Vec._Mypair._Myval2._Myfirst;
  _Range_eraser _Eraser{_List, _First};
  {
    const auto _Predecessor = _First->_Prev;
    const size_type _Bucket = bucket(PakTraitsOf<PakDecryptFunctionMap>::_Kfn(_Eraser._Next->_Myval));
    _Nodeptr& _Bucket_lo = _Bucket_bounds[_Bucket << 1]._Ptr;
    _Nodeptr& _Bucket_hi = _Bucket_bounds[(_Bucket << 1) + 1]._Ptr;
    const bool _Update_lo = _Bucket_lo == _Eraser._Next;
    const _Nodeptr _Old_hi = _Bucket_hi;
    for (;;) {
      const bool _At_bucket_back = _Eraser._Next == _Old_hi;
      _Eraser._Bump_erased();
      if (_At_bucket_back) {
        break;
      }

      if (_Eraser._Next == _Last) {
        if (_Update_lo) {
          _Bucket_lo = _Eraser._Next;
        }

        return _Last;
      }
    }

    if (_Update_lo) {
      _Bucket_lo = _End;
      _Bucket_hi = _End;
    } else {
      _Bucket_hi = _Predecessor;
    }
  }

  while (_Eraser._Next != _Last) {
    const size_type _Bucket = bucket(PakTraitsOf<PakDecryptFunctionMap>::_Kfn(_Eraser._Next->_Myval));
    _Nodeptr& _Bucket_lo = _Bucket_bounds[_Bucket << 1]._Ptr;
    _Nodeptr& _Bucket_hi = _Bucket_bounds[(_Bucket << 1) + 1]._Ptr;
    const _Nodeptr _Old_hi = _Bucket_hi;
    for (;;) {
      const bool _At_bucket_back = _Eraser._Next == _Old_hi;
      _Eraser._Bump_erased();
      if (_At_bucket_back) {
        break;
      }

      if (_Eraser._Next == _Last) {
        _Bucket_lo = _Eraser._Next;
        return _Last;
      }
    }

    _Bucket_lo = _End;
    _Bucket_hi = _End;
  }

  return _Last;
}
template <>
// OFFSET: 0x00655690
// FUNCTION: fn_05066
constexpr PakCrypterNode* std::allocator<PakCrypterNode>::allocate(const std::size_t _Count) {
  return static_cast<PakCrypterNode*>(std::_Allocate<std::_New_alignof<PakCrypterNode>>(std::_Get_size_of_n<sizeof(PakCrypterNode)>(_Count)));
}
template <>
// OFFSET: 0x00655D70
// FUNCTION: fn_05069
template <>
auto PakHashOf<PakArchiveKeyMap>::_Find_last<std::uint16_t>(const std::uint16_t& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, PakTraitsOf<PakArchiveKeyMap>::_Kfn(_Where->_Myval))) {
      if constexpr (!PakTraitsOf<PakArchiveKeyMap>::_Standard) {
        if (_Traitsobj(PakTraitsOf<PakArchiveKeyMap>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}
// OFFSET: 0x00655F00
// FUNCTION: fn_05070
template void PakRanluxBase::_Seed<unsigned int>(unsigned int&, bool, std::true_type);
template <>
// OFFSET: 0x00656370
// FUNCTION: fn_05072
__declspec(noinline) constexpr void std::fill<PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator*, PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator>(
  PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator* const _First, PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator* const _Last, const PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator& _Val
) {
  std::_Adl_verify_range(_First, _Last);
  if constexpr (std::_Is_vb_iterator<PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator*, true>) {
    std::_Fill_vbool(_First, _Last, _Val);
  } else {
    auto _UFirst = std::_Get_unwrapped(_First);
    const auto _ULast = std::_Get_unwrapped(_Last);
    if (!std::is_constant_evaluated()) {
      if constexpr (std::_Fill_memset_is_safe<decltype(_UFirst), PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator>) {
        std::_Fill_memset(_UFirst, _Val, static_cast<size_t>(_ULast - _UFirst));
        return;
      } else if constexpr (std::_Fill_zero_memset_is_safe<decltype(_UFirst), PakHashOf<PakArchiveKeyMap>::_Unchecked_iterator>) {
        if (std::_Is_all_bits_zero(_Val)) {
          std::_Fill_zero_memset(_UFirst, static_cast<size_t>(_ULast - _UFirst));
          return;
        }
      }
    }

    for (; _UFirst != _ULast; ++_UFirst) {
      *_UFirst = _Val;
    }
  }
}
template <>
std::shared_ptr<PakAuxiliaryCipherGostDecryption> std::make_shared<PakAuxiliaryCipherGostDecryption>();
template <>
// OFFSET: 0x00656590
// FUNCTION: fn_45536
__declspec(noinline) std::shared_ptr<PakAuxiliaryCipherGostEncryption> std::make_shared<PakAuxiliaryCipherGostEncryption>() {
  const auto _Rx = new std::_Ref_count_obj2<PakAuxiliaryCipherGostEncryption>();
  std::shared_ptr<PakAuxiliaryCipherGostEncryption> _Ret;
  _Ret._Set_ptr_rep_and_enable_shared(std::addressof(_Rx->_Storage._Value), _Rx);
  return _Ret;
}
template <>
// OFFSET: 0x00656650
// FUNCTION: fn_45537
__declspec(noinline) std::shared_ptr<PakAuxiliaryCipherThreeWay> std::make_shared<PakAuxiliaryCipherThreeWay>() {
  const auto _Rx = new std::_Ref_count_obj2<PakAuxiliaryCipherThreeWay>();
  std::shared_ptr<PakAuxiliaryCipherThreeWay> _Ret;
  _Ret._Set_ptr_rep_and_enable_shared(std::addressof(_Rx->_Storage._Value), _Rx);
  return _Ret;
}
template <>
std::shared_ptr<PakAuxiliaryCipherIdea> std::make_shared<PakAuxiliaryCipherIdea>();
template <>
// OFFSET: 0x006567D0
// FUNCTION: fn_45539
std::shared_ptr<AES> std::make_shared<AES>() {
  const auto _Rx = new std::_Ref_count_obj2<AES>();
  std::shared_ptr<AES> _Ret;
  _Ret._Set_ptr_rep_and_enable_shared(std::addressof(_Rx->_Storage._Value), _Rx);
  return _Ret;
}
template <>
// OFFSET: 0x00657170
// FUNCTION: fn_05084
void std::_Hash_vec<PakHashOf<PakCipherAliasMap>::_Aliter>::_Tidy() noexcept {
  _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
  _Mypair._Get_first().deallocate(_Mypair._Myval2._Myfirst, size());
  _Mypair._Myval2._Myfirst = nullptr;
  _Mypair._Myval2._Mylast = nullptr;
  _Mypair._Myval2._Myend = nullptr;
}
template <>
// OFFSET: 0x00657200
// FUNCTION: fn_05085
void std::_Hash_vec<PakHashOf<PakArchiveKeyMap>::_Aliter>::_Tidy() noexcept {
  _Destroy_range(_Mypair._Myval2._Myfirst, _Mypair._Myval2._Mylast);
  _Mypair._Get_first().deallocate(_Mypair._Myval2._Myfirst, size());
  _Mypair._Myval2._Myfirst = nullptr;
  _Mypair._Myval2._Mylast = nullptr;
  _Mypair._Myval2._Myend = nullptr;
}
template <>
// OFFSET: 0x006572F0
// FUNCTION: fn_05087
std::_Ref_count_obj2<PakAuxiliaryCipherGostEncryption>::~_Ref_count_obj2() noexcept {
}
template <>
// OFFSET: 0x00657300
// FUNCTION: fn_05088
std::_Ref_count_obj2<PakAuxiliaryCipherThreeWay>::~_Ref_count_obj2() noexcept {
}
template <>
// OFFSET: 0x00657320
// FUNCTION: fn_05090
std::_Ref_count_obj2<AES>::~_Ref_count_obj2() noexcept {
}
template <>
// OFFSET: 0x00657A50
// FUNCTION: fn_05093
unsigned int PakAuxiliaryRandom::operator()(unsigned int _Index) {
  for (;;) {
    _Udiff _Ret = 0;
    _Udiff _Mask = 0;

    while (_Mask < _Udiff(_Index - 1)) {
      _Ret <<= _Bits - 1;
      _Ret <<= 1;
      _Ret |= _Get_bits();
      _Mask <<= _Bits - 1;
      _Mask <<= 1;
      _Mask |= _Bmask;
    }

    if (_Ret / _Index < _Mask / _Index || _Mask % _Index == _Udiff(_Index - 1)) {
      return static_cast<unsigned int>(_Ret % _Index);
    }
  }
}
template <>
// OFFSET: 0x00657BB0
// FUNCTION: fn_05094
inline unsigned int PakRanluxBase::operator()() {
  const auto _Ix = 2 * long_lag <= this->_Idx ? 0 : this->_Idx;
  if (_Ix < short_lag) {
    _Setx(_Ix, this->_Ax[_Ix + 2 * long_lag - short_lag], this->_Ax[_Ix + long_lag]);
  } else if (_Ix < long_lag) {
    _Setx(_Ix, this->_Ax[_Ix - short_lag], this->_Ax[_Ix + long_lag]);
  } else {
    _Setx(_Ix, this->_Ax[_Ix - short_lag], this->_Ax[_Ix - long_lag]);
  }

  this->_Idx = _Ix + 1;
  return this->_Ax[_Ix];
}
template <>
// OFFSET: 0x00657C30
// FUNCTION: fn_05095
inline unsigned int std::linear_congruential<unsigned int, 40014, 0, 2147483563>::operator()() noexcept {
  _Prev = std::_Next_linear_congruential_value<unsigned int, 40014, 0, 2147483563>(_Prev);
  return _Prev;
}
template <>
// OFFSET: 0x00659FC0
// FUNCTION: fn_05119
void std::_Hash_vec<PakHashOf<PakCipherAliasMap>::_Aliter>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  _STL_INTERNAL_CHECK(_Oldsize <= _Cells);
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
template <>
// OFFSET: 0x0065A110
// FUNCTION: fn_05120
inline __declspec(noinline) void std::_Hash_vec<PakHashOf<PakArchiveKeyMap>::_Aliter>::_Assign_grow(const size_type _Cells, const value_type _Val) {
  const auto _Oldsize = size();
  _STL_INTERNAL_CHECK(_Oldsize <= _Cells);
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
template <>
// OFFSET: 0x0065A210
// FUNCTION: fn_05122
void std::_Ref_count_obj2<PakAuxiliaryCipherGostEncryption>::_Delete_this() noexcept {
  delete this;
}
template <>
// OFFSET: 0x0065A220
// FUNCTION: fn_05123
void std::_Ref_count_obj2<PakAuxiliaryCipherThreeWay>::_Delete_this() noexcept {
  delete this;
}
template <>
// OFFSET: 0x0065A240
// FUNCTION: fn_05125
void std::_Ref_count_obj2<AES>::_Delete_this() noexcept {
  delete this;
}
template <>
// OFFSET: 0x0065A260
// FUNCTION: fn_05127
void std::_Ref_count_obj2<PakAuxiliaryCipherGostEncryption>::_Destroy() noexcept {
  std::_Destroy_in_place(this->_Storage._Value);
}
template <>
// OFFSET: 0x0065A270
// FUNCTION: fn_05128
void std::_Ref_count_obj2<PakAuxiliaryCipherThreeWay>::_Destroy() noexcept {
  std::_Destroy_in_place(this->_Storage._Value);
}
template <>
// OFFSET: 0x0065A290
// FUNCTION: fn_05130
void std::_Ref_count_obj2<AES>::_Destroy() noexcept {
  std::_Destroy_in_place(this->_Storage._Value);
}
template <>
// OFFSET: 0x0065A2A0
// FUNCTION: fn_05131
void PakHashOf<PakArchiveKeyMap>::_Forced_rehash(size_type _Buckets) {
  const unsigned long _Max_storage_buckets_log2 = _Floor_of_log_2(static_cast<size_t>(_Vec.max_size() >> 1));
  const auto _Max_storage_buckets = static_cast<size_type>(1) << _Max_storage_buckets_log2;
  if (_Buckets > _Max_storage_buckets) {
    _Xlength_error("invalid hash bucket count");
  }

  _Buckets = static_cast<size_type>(1) << _Ceiling_of_log_2(static_cast<size_t>(_Buckets));
  const _Unchecked_iterator _End = _Unchecked_end();
  _Vec._Assign_grow(_Buckets << 1, _End);
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;

  _Clear_guard _Guard{this};

  _Unchecked_iterator _Inserted = _Unchecked_begin();
  for (_Unchecked_iterator _Next_inserted = _Inserted; _Inserted != _End; _Inserted = _Next_inserted) {
    ++_Next_inserted;

    auto& _Inserted_key = PakTraitsOf<PakArchiveKeyMap>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);
    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];
    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, PakTraitsOf<PakArchiveKeyMap>::_Kfn(*_Insert_before))) {
      ++_Insert_before;
      if (_Insert_before != _Inserted) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
      }

      _Bucket_hi = _Inserted;
      continue;
    }

    for (;;) {
      if (_Bucket_lo == _Insert_before) {
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        _Bucket_lo = _Inserted;
        break;
      }

      if (!_Traitsobj(_Inserted_key, PakTraitsOf<PakArchiveKeyMap>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}
template <>
// OFFSET: 0x0065A440
// FUNCTION: fn_05132
unsigned int PakAuxiliaryRandom::_Get_all_bits() {
  _Udiff _Ret = 0;

  for (size_t _Num = 0; _Num < CHAR_BIT * sizeof(_Udiff); _Num += _Bits) {
    _Ret <<= _Bits - 1;
    _Ret <<= 1;
    _Ret |= _Get_bits();
  }

  return _Ret;
}
template <>
// OFFSET: 0x006556F0
// FUNCTION: fn_52933
inline void PakHashOf<PakCrypterMap>::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<PakTraitsOf<PakCrypterMap>, key_type>) {
    if (bucket_count() / 8 > _Oldsize) {
      const auto _Head = _List._Mypair._Myval2._Myhead;
      _Unchecked_erase(_Head->_Next, _Head);
      return;
    }
  }

  _List.clear();
  std::fill(_Vec._Mypair._Myval2._Myfirst, _Vec._Mypair._Myval2._Mylast, _Unchecked_end());
}
template <>
// OFFSET: 0x0065A550
// FUNCTION: fn_52932
inline void PakHashOf<PakArchiveKeyMap>::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<PakTraitsOf<PakArchiveKeyMap>, key_type>) {
    if (bucket_count() / 8 > _Oldsize) {
      const auto _Head = _List._Mypair._Myval2._Myhead;
      _Unchecked_erase(_Head->_Next, _Head);
      return;
    }
  }

  _List.clear();
  std::fill(_Vec._Mypair._Myval2._Myfirst, _Vec._Mypair._Myval2._Mylast, _Unchecked_end());
}
template <>
// OFFSET: 0x00658E90
// FUNCTION: fn_05113
inline PakKeyMaterial PakObfuscated<PakKeyMaterial>::Unmask() const {
  std::uint8_t bytes[sizeof(PakKeyMaterial)];
  for (std::size_t i = 0; i < sizeof(PakKeyMaterial); ++i) {
    const std::size_t index = i % 4;
    bytes[i] = this->m_data[i] ^ this->m_mask[index] ^ this->m_mask[index + 1];
  }

  return std::bit_cast<PakKeyMaterial>(bytes);
}

template <>
// OFFSET: 0x00AE9640
// FUNCTION: fn_18106
constexpr std::vector<myGPack::PakEntry>::~vector() noexcept {
  _Tidy();
}
template <>
// OFFSET: 0x00AECA10
// FUNCTION: fn_18138
constexpr myGPack::PakEntry* std::vector<myGPack::PakEntry>::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}
template <>
// OFFSET: 0x006451C0
// FUNCTION: fn_04852
template <>
auto PakHashOf<PakCrypterMap>::_Find_last<std::uint16_t>(const std::uint16_t& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, PakTraitsOf<PakCrypterMap>::_Kfn(_Where->_Myval))) {
      if constexpr (!PakTraitsOf<PakCrypterMap>::_Standard) {
        if (_Traitsobj(PakTraitsOf<PakCrypterMap>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}
template <>
// OFFSET: 0x00645230
// FUNCTION: fn_04853
template <>
auto PakHashOf<PakDecryptFunctionMap>::_Find_last<std::uint16_t>(const std::uint16_t& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, PakTraitsOf<PakDecryptFunctionMap>::_Kfn(_Where->_Myval))) {
      if constexpr (!PakTraitsOf<PakDecryptFunctionMap>::_Standard) {
        if (_Traitsobj(PakTraitsOf<PakDecryptFunctionMap>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}
template <>
// OFFSET: 0x006452C0
// FUNCTION: fn_04854
template <>
void PakHashOf<PakDecryptFunctionMap>::_Node::_Free_non_head<PakHashOf<PakDecryptFunctionMap>::_Alnode>(PakHashOf<PakDecryptFunctionMap>::_Alnode& _Al, PakHashOf<PakDecryptFunctionMap>::_Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}
template <>
// OFFSET: 0x0064A400
// FUNCTION: fn_04905
std::_Hash_vec<PakCrypterMap::_Mybase::_Aliter>::~_Hash_vec() {
  this->_Tidy();
}
template <>
// OFFSET: 0x0064A490
// FUNCTION: fn_04906
std::_Hash_vec<PakDecryptFunctionMap::_Mybase::_Aliter>::~_Hash_vec() {
  this->_Tidy();
}
template <>
// OFFSET: 0x0064A160
// FUNCTION: fn_52530
inline GPakEx::FixedSecureBlock<std::uint32_t, 3>::~FixedSecureBlock() {
  SecureZeroMemory(this->m_data, sizeof(this->m_data));
}
template <>
// OFFSET: 0x0064A180
// FUNCTION: fn_52518
inline GPakEx::FixedSecureBlock<std::uint32_t, 4>::~FixedSecureBlock() {
  SecureZeroMemory(this->m_data, sizeof(this->m_data));
}
template <>
// OFFSET: 0x00656FE0
// FUNCTION: fn_52541
inline GPakEx::FixedSecureBlock<std::uint32_t, 8>::~FixedSecureBlock() {
  SecureZeroMemory(this->m_data, sizeof(this->m_data));
}
template <>
// OFFSET: 0x0064A230
// FUNCTION: fn_52515
constexpr std::_Alloc_construct_ptr<PakCrypterMap::_Mybase::_Alnode>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}
template <>
// OFFSET: 0x0064A2D0
// FUNCTION: fn_52801
inline std::_Func_class<bool, std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>>::~_Func_class() noexcept {
  this->_Tidy();
}
template <>
// OFFSET: 0x0064A520
// FUNCTION: fn_04907
std::_List_node_emplace_op2<PakCrypterMap::_Mybase::_Alnode>::~_List_node_emplace_op2() {
  if (this->_Ptr != pointer{}) {
    _Alnode_traits::destroy(this->_Al, std::addressof(this->_Ptr->_Myval));
  }
}
template <>
// OFFSET: 0x006453A0
// FUNCTION: fn_04856
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_AES_A<0x201, 2, 16, 32, GPakEx::IDEA, true, 0x33, 0, 2048>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_AES_A<0x201, 2, 16, 32, GPakEx::IDEA, true, 0x33, 0, 2048>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00645510
// FUNCTION: fn_04858
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10A, GPakEx::TEA, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, true, 0x31, 1024, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10A, GPakEx::TEA, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, true, 0x31, 1024, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00645680
// FUNCTION: fn_04860
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10B, GPakEx::TEA, GPakEx::CFB_Mode, 16, 32, GPakEx::IDEA, false, 0x34, 0, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10B, GPakEx::TEA, GPakEx::CFB_Mode, 16, 32, GPakEx::IDEA, false, 0x34, 0, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x006457F0
// FUNCTION: fn_04862
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10C, GPakEx::RC6, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, false, 0x32, 1024, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10C, GPakEx::RC6, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, false, 0x32, 1024, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00645960
// FUNCTION: fn_04864
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10D, GPakEx::RC5, GPakEx::OFB_Mode, 0, 16, GPakEx::IDEA, true, 0x32, 2048, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10D, GPakEx::RC5, GPakEx::OFB_Mode, 0, 16, GPakEx::IDEA, true, 0x32, 2048, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00645AD0
// FUNCTION: fn_04866
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10E, GPakEx::XTEA, GPakEx::OFB_Mode, 44, 24, GPakEx::IDEA, true, 0x31, 1024, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10E, GPakEx::XTEA, GPakEx::OFB_Mode, 44, 24, GPakEx::IDEA, true, 0x31, 1024, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00645C40
// FUNCTION: fn_04868
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10F, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 16, GPakEx::IDEA, false, 0x30, 1024, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10F, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 16, GPakEx::IDEA, false, 0x30, 1024, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00645DB0
// FUNCTION: fn_04870
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x110, GPakEx::RC6, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, true, 0x30, 0, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x110, GPakEx::RC6, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, true, 0x30, 0, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00645F20
// FUNCTION: fn_04872
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x111, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 0, GPakEx::IDEA, false, 0x32, 0, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x111, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 0, GPakEx::IDEA, false, 0x32, 0, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00646090
// FUNCTION: fn_04874
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x112, GPakEx::RC6, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, true, 0x32, 0, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x112, GPakEx::RC6, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, true, 0x32, 0, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00646200
// FUNCTION: fn_04876
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x113, GPakEx::RC6, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, false, 0x32, 0, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x113, GPakEx::RC6, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, false, 0x32, 0, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x00646370
// FUNCTION: fn_04878
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x202, GPakEx::ThreeWay, GPakEx::CBC_Mode, 16, 44, GPakEx::IDEA, false, 0x30, 1024, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x202, GPakEx::ThreeWay, GPakEx::CBC_Mode, 16, 44, GPakEx::IDEA, false, 0x30, 1024, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}
template <>
// OFFSET: 0x006464E0
// FUNCTION: fn_04880
template <>
inline std::pair<PakCrypterMap::iterator, bool> PakCrypterMap::_Mybase::emplace<std::uint16_t&, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x203, GPakEx::ThreeWay, GPakEx::OFB_Mode, 24, 44, GPakEx::IDEA, true, 0x31, 1024, 1024>*&>(std::uint16_t& _Key, GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x203, GPakEx::ThreeWay, GPakEx::OFB_Mode, 24, 44, GPakEx::IDEA, true, 0x31, 1024, 1024>*& _Crypter) {
  const std::uint16_t& _Keyval = _Key;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), _Key, _Crypter);
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(PakTraitsOf<PakCrypterMap>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}

template int GPakEx::Crypter_SUB_XOR_AES_A<0x201, 2, 16, 32, GPakEx::IDEA, true, 0x33, 0, 2048>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10A, GPakEx::TEA, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, true, 0x31, 1024, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10B, GPakEx::TEA, GPakEx::CFB_Mode, 16, 32, GPakEx::IDEA, false, 0x34, 0, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10C, GPakEx::RC6, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, false, 0x32, 1024, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10D, GPakEx::RC5, GPakEx::OFB_Mode, 0, 16, GPakEx::IDEA, true, 0x32, 2048, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10E, GPakEx::XTEA, GPakEx::OFB_Mode, 44, 24, GPakEx::IDEA, true, 0x31, 1024, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10F, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 16, GPakEx::IDEA, false, 0x30, 1024, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x110, GPakEx::RC6, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, true, 0x30, 0, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x111, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 0, GPakEx::IDEA, false, 0x32, 0, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x112, GPakEx::RC6, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, true, 0x32, 0, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x113, GPakEx::RC6, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, false, 0x32, 0, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x202, GPakEx::ThreeWay, GPakEx::CBC_Mode, 16, 44, GPakEx::IDEA, false, 0x30, 1024, 1024>::Id() const;
template int
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x203, GPakEx::ThreeWay, GPakEx::OFB_Mode, 24, 44, GPakEx::IDEA, true, 0x31, 1024, 1024>::Id() const;

template class GPakEx::CipherModeFinal<GPakEx::RC6, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::RC6::Enc>, GPakEx::CFB_Decryption>;
template class GPakEx::CipherModeFinal<GPakEx::RC6, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::RC6::Enc>, GPakEx::OFB_Base>;
template class GPakEx::CipherModeFinal<GPakEx::TEA, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::TEA::Enc>, GPakEx::CFB_Decryption>;
template class GPakEx::CipherModeFinal<GPakEx::TEA, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::TEA::Enc>, GPakEx::OFB_Base>;
template class GPakEx::CipherModeFinal<GPakEx::ThreeWay, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::DECRYPTION, GPakEx::ThreeWay::Dec>, GPakEx::CBC_Decryption>;
template class GPakEx::CipherModeFinal<GPakEx::ThreeWay, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::ThreeWay::Enc>, GPakEx::OFB_Base>;
template class GPakEx::CipherModeFinal<GPakEx::RC5, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::RC5::Enc>, GPakEx::CFB_Decryption>;
template class GPakEx::CipherModeFinal<GPakEx::RC5, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::RC5::Enc>, GPakEx::OFB_Base>;
template class GPakEx::CipherModeFinal<GPakEx::XTEA, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::XTEA::Enc>, GPakEx::CFB_Decryption>;
template class GPakEx::CipherModeFinal<GPakEx::XTEA, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::XTEA::Enc>, GPakEx::OFB_Base>;
template class GPakEx::CipherModeFinal<GPakEx::IDEA, GPakEx::ENCRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::IDEA::Base>, GPakEx::CBC_Encryption>;
template class GPakEx::CipherModeFinal<GPakEx::GOST, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::GOST::Enc>, GPakEx::CFB_Decryption>;
template class GPakEx::CipherModeFinal<GPakEx::ThreeWay, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::ThreeWay::Enc>, GPakEx::CFB_Decryption>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x00F, 2, 16, 0, GPakEx::IDEA, true, 0x31, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x00E, 2, 44, 0, GPakEx::IDEA, false, 0x34, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x00D, 2, 16, 32, GPakEx::IDEA, false, 0x30, 2048, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x00C, 1, 44, 16, GPakEx::IDEA, false, 0x31, 2048, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x00B, 2, 44, 24, GPakEx::IDEA, true, 0x30, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x080, 2, 20, 36, GPakEx::IDEA, false, 0x32, 1024, 2048>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x201, 2, 16, 32, GPakEx::IDEA, true, 0x33, 0, 2048>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x00A, 2, 44, 28, GPakEx::IDEA, true, 0x34, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x009, 1, 16, 32, GPakEx::IDEA, false, 0x30, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x008, 1, 0, 16, GPakEx::IDEA, true, 0x32, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x007, 1, 44, 28, GPakEx::IDEA, true, 0x34, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x006, 2, 16, 32, GPakEx::IDEA, true, 0x31, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_AES_A<0x005, 1, 0, 16, GPakEx::IDEA, true, 0x30, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x082, GPakEx::ThreeWay, GPakEx::CBC_Mode, 0, 44, GPakEx::IDEA, false, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x081, GPakEx::ThreeWay, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, true, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x203, GPakEx::ThreeWay, GPakEx::OFB_Mode, 24, 44, GPakEx::IDEA, true, 0x31, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x202, GPakEx::ThreeWay, GPakEx::CBC_Mode, 16, 44, GPakEx::IDEA, false, 0x30, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x113, GPakEx::RC6, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, false, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x112, GPakEx::RC6, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, true, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x111, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 0, GPakEx::IDEA, false, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x110, GPakEx::RC6, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, true, 0x30, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10F, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 16, GPakEx::IDEA, false, 0x30, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10E, GPakEx::XTEA, GPakEx::OFB_Mode, 44, 24, GPakEx::IDEA, true, 0x31, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10D, GPakEx::RC5, GPakEx::OFB_Mode, 0, 16, GPakEx::IDEA, true, 0x32, 2048, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10C, GPakEx::RC6, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, false, 0x32, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10B, GPakEx::TEA, GPakEx::CFB_Mode, 16, 32, GPakEx::IDEA, false, 0x34, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10A, GPakEx::TEA, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, true, 0x31, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x109, GPakEx::RC5, GPakEx::OFB_Mode, 24, 44, GPakEx::IDEA, true, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x108, GPakEx::RC5, GPakEx::CFB_Mode, 44, 0, GPakEx::IDEA, false, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x107, GPakEx::RC5, GPakEx::CFB_Mode, 44, 16, GPakEx::IDEA, true, 0x30, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x106, GPakEx::TEA, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, true, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x105, GPakEx::TEA, GPakEx::OFB_Mode, 16, 32, GPakEx::IDEA, true, 0x33, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x104, GPakEx::XTEA, GPakEx::OFB_Mode, 16, 32, GPakEx::IDEA, true, 0x32, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x103, GPakEx::TEA, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, false, 0x30, 2048, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x102, GPakEx::RC5, GPakEx::CFB_Mode, 44, 28, GPakEx::IDEA, false, 0x32, 1024, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x101, GPakEx::RC5, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, false, 0x31, 0, 1024>;
template class GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x100, GPakEx::TEA, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, false, 0x31, 1024, 1024>;


template void DataHashBlockTransform<GPakEx::IDEA, 0x34>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashBlockTransform<GPakEx::IDEA, 0x33>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashBlockTransform<GPakEx::IDEA, 0x32>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashBlockTransform<GPakEx::IDEA, 0x31>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashBlockTransform<GPakEx::IDEA, 0x30>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashKeyTransform<GPakEx::IDEA, 0x34>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashKeyTransform<GPakEx::IDEA, 0x32>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashKeyTransform<GPakEx::IDEA, 0x31>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template void DataHashKeyTransform<GPakEx::IDEA, 0x30>(std::span<const std::uint8_t>, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<std::uint8_t, 16>);
template bool DecryptSubXorAesBody<1, 0, 16, GPakEx::IDEA, true, 0x30, 0, 1024>(
  std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>
);
template bool DecryptSubXorAesBody<2, 16, 32, GPakEx::IDEA, true, 0x31, 0, 1024>(
  std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>
);
template bool DecryptSubXorAesBody<1, 28, 44, GPakEx::IDEA, false, 0x34, 0, 1024>(
  std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>
);
template bool DecryptSubXorAesBody<1, 0, 16, GPakEx::IDEA, true, 0x32, 1024, 1024>(
  std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t>, std::span<std::uint8_t>
);

template <>
// OFFSET: 0x00AECD60
// FUNCTION: fn_18143
constexpr void std::vector<myGPack::PakEntry,std::allocator<myGPack::PakEntry> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

// OFFSET: 0x005EEA30
// FUNCTION: fn_03999
template <>
constexpr void std::_Sort_unchecked<myGPack::PakEntry *, myGPack::PakEntryNameLess>(myGPack::PakEntry * _First, myGPack::PakEntry * _Last, std::_Iter_diff_t<myGPack::PakEntry *> _Ideal, myGPack::PakEntryNameLess _Pred) {
  for (;;) {
    if (_Last - _First <= _ISORT_MAX) {
      _Insertion_sort_unchecked(_First, _Last, _Pred);
      return;
    }

    if (_Ideal <= 0) {
      _Make_heap_unchecked(_First, _Last, _Pred);
      _Sort_heap_unchecked(_First, _Last, _Pred);
      return;
    }

    auto _Mid = _Partition_by_median_guess_unchecked(_First, _Last, _Pred);
    _Ideal = (_Ideal >> 1) + (_Ideal >> 2);
    if (_Mid.first - _First < _Last - _Mid.second) {
      _Sort_unchecked(_First, _Mid.first, _Ideal, _Pred);
      _First = _Mid.second;
    } else {
      _Sort_unchecked(_Mid.second, _Last, _Ideal, _Pred);
      _Last = _Mid.first;
    }
  }
}

template <>
template <>
// OFFSET: 0x005455C0
// FUNCTION: fn_01831
constexpr void std::vector<unsigned int,std::allocator<unsigned int> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
// OFFSET: 0x0064AE10
// FUNCTION: fn_04910
template PakHashOf<PakCrypterMap>::_Range_eraser::~_Range_eraser() noexcept;
// OFFSET: 0x0064AE30
// FUNCTION: fn_04911
template PakHashOf<PakDecryptFunctionMap>::_Range_eraser::~_Range_eraser() noexcept;
// OFFSET: 0x00657820
// FUNCTION: fn_05092
template PakHashOf<PakArchiveKeyMap>::_Range_eraser::~_Range_eraser() noexcept;
