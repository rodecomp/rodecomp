#pragma once

#include "Contents/Tables/MessageTable.h"
#include <string>
#include <unordered_map>
#include "Client/Input/InputCharset.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "File/CommonObject.h"
#include "File/File.h"
#include "Network/TextEncoding.h"
#include "Utility/Text/Base64.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Utility/Text/TextTokens.h"
#include <cstdio>
#include <cstring>
#include <intrin.h>
#include <vector>

// OFFSET: 0x00B000C0
// FUNCTION: fn_18366
template <>
template <>
inline void std::_List_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> >>(std::allocator<std::_List_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x00B00050
// FUNCTION: fn_18365
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Find_last<int>(int const& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Standard) {
        if (_Traitsobj(std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(_Where->_Myval), _Keyval)) {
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
// OFFSET: 0x0058C230
// FUNCTION: fn_02770
constexpr void std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();

  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));

    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
// OFFSET: 0x00588710
// FUNCTION: fn_02728
constexpr std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::~vector() noexcept {
  _Tidy();
}

// OFFSET: 0x00B01C40
// FUNCTION: fn_18380
template <>
inline void std::_Hash<std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Forced_rehash(size_type _Buckets) {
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

    auto& _Inserted_key = std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(*_Inserted);
    const size_type _Bucket = bucket(_Inserted_key);

    _Unchecked_iterator& _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1];
    _Unchecked_iterator& _Bucket_hi = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1];

    if (_Bucket_lo == _End) {
      _Bucket_lo = _Inserted;
      _Bucket_hi = _Inserted;
      continue;
    }

    _Unchecked_const_iterator _Insert_before = _Bucket_hi;
    if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(*_Insert_before))) {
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

      if (!_Traitsobj(_Inserted_key, std::_Umap_traits<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<int,MessageIdHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0>::_Kfn(*--_Insert_before))) {
        ++_Insert_before;
        _Mylist::_Scary_val::_Unchecked_splice(_Insert_before._Ptr, _Inserted._Ptr, _Next_inserted._Ptr);
        break;
      }
    }
  }

  _Guard._Target = nullptr;
}
