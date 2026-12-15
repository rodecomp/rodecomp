#pragma once
#include <map>
namespace AdventureGuide {
class CUIPage;
}
namespace std {
template <>
class map<int, AdventureGuide::CUIPage*, less<int>, allocator<pair<int const, AdventureGuide::CUIPage*>>>
    : public _Tree<_Tmap_traits<int, AdventureGuide::CUIPage*, less<int>, allocator<pair<int const, AdventureGuide::CUIPage*>>, false>> {
  using _Mybase = _Tree<_Tmap_traits<int, AdventureGuide::CUIPage*, less<int>, allocator<pair<int const, AdventureGuide::CUIPage*>>, false>>;
public:
  // INLINED
  map(initializer_list<value_type> values) : _Mybase(key_compare()) {
    insert(values);
  }
  ~map() noexcept;
};
}
#include <regex>
template <>
inline std::string::const_iterator std::_Matcher<std::string::const_iterator,char,std::regex_traits<char>,std::string::const_iterator>::_Skip(std::string::const_iterator _First_arg, std::string::const_iterator _Last, std::_Node_base* _Node_arg);

#include <regex>
template <>
inline std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_Begin_capture_group(unsigned int _Idx);
#include <regex>
template <>
inline void std::_Builder<const char *,char,std::regex_traits<char> >::_End_group(std::_Node_base* _Back);
#include <regex>
template <>
inline std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_New_node(std::_Node_type _Kind);
#include <regex>
template <>
inline void std::_Parser<const char *,char,std::regex_traits<char> >::_Error(std::regex_constants::error_type _Code);
#include <regex>
template <>
inline void std::_Parser<const char *,char,std::regex_traits<char> >::_Disjunction();
#include <regex>
template <>
inline void std::regex::_Tidy() noexcept;

#include <string>
template <>
constexpr size_t std::_Traits_find_first_not_of<std::char_traits<char>>(
  const char* const _Haystack, const size_t _Hay_size, const size_t _Start_at, const char* const _Needle, const size_t _Needle_size, std::true_type
) noexcept;

#include "Client/Session/Session.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/AdventureGuide/AdventureGuideMgr.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"
#include "UI/Lists/UIListBoxTemplate.h"
#include "Render/Renderer.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Items/ItemDescription.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include <cstring>
#include <format>
#include <list>
#include <regex>
#include <utility>
#include "Utility/Cipher/Obfuscate.h"

#include <functional>
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemType.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
extern template std::_Tree_node<std::pair<int const ,AdventureGuide::CUIPage *>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,AdventureGuide::CUIPage *> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,AdventureGuide::CUIPage *>,void *> *>,std::_Tree_node<std::pair<int const ,AdventureGuide::CUIPage *>,void *> * const) noexcept;
extern template std::_Tree<std::_Tmap_traits<int,AdventureGuide::CUIPage *,std::less<int>,std::allocator<std::pair<int const ,AdventureGuide::CUIPage *> >,0> >::~_Tree() noexcept;
// OFFSET: 0x009D9FA0
// FUNCTION: fn_48633
inline std::map<int, AdventureGuide::CUIPage*>::~map() noexcept {}
template <>
// OFFSET: 0x009C02D0
// FUNCTION: fn_13966
inline std::function<void __cdecl(AdventureGuide::CUIItemInfo *,AdventureGuide::CItemData const &)> & std::function<void __cdecl(AdventureGuide::CUIItemInfo *,AdventureGuide::CItemData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009C0430
// FUNCTION: fn_13968
inline std::function<void __cdecl(AdventureGuide::CUIMonsterInfo *,AdventureGuide::CMonsterData const &)> & std::function<void __cdecl(AdventureGuide::CUIMonsterInfo *,AdventureGuide::CMonsterData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009C04E0
// FUNCTION: fn_13969
inline std::function<void __cdecl(AdventureGuide::CUIQuestInfo *,AdventureGuide::CQuestInfo const &)> & std::function<void __cdecl(AdventureGuide::CUIQuestInfo *,AdventureGuide::CQuestInfo const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009C0590
// FUNCTION: fn_13970
inline std::function<void __cdecl(AdventureGuide::CUITabInfo *,Guide_Intro::Contents const &)> & std::function<void __cdecl(AdventureGuide::CUITabInfo *,Guide_Intro::Contents const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x009D7CB0
// FUNCTION: fn_14215
inline void std::_Func_class<void,AdventureGuide::CUISubTab *>::_Swap(_Func_class& _Right) noexcept {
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

template <>
// OFFSET: 0x009D7E10
// FUNCTION: fn_14216
inline void std::_Func_class<void,AdventureGuide::CUITab *>::_Swap(_Func_class& _Right) noexcept {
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

using StatusRequestTree = std::_Tree<std::_Tset_traits<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<unsigned int, void*>*> StatusRequestTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
extern template AdventureGuide::CUIQuestInfo** std::allocator<AdventureGuide::CUIQuestInfo*>::allocate(std::size_t);
extern template void std::_List_node<AdventureGuide::CItemData, void*>::_Free_non_head(
  std::allocator<std::_List_node<AdventureGuide::CItemData, void*>>&, std::_List_node<AdventureGuide::CItemData, void*>*
) noexcept;
extern template void std::_List_node<AdventureGuide::CQuestInfo, void*>::_Free_non_head(
  std::allocator<std::_List_node<AdventureGuide::CQuestInfo, void*>>&, std::_List_node<AdventureGuide::CQuestInfo, void*>*
) noexcept;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<unsigned int, void*>*>
StatusRequestTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
template __declspec(noinline) void CUIListBox<AdventureGuide::CUISubTab>::UpdateScrollBar();
template __declspec(noinline) void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::UpdateScrollBar();
template std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const std::function<void(CUIListItem*)>&);
template void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::UpdateScrollBar();
template void CUIListBox<AdventureGuide::CUITab>::UpdateScrollBar();
template void CUIListBox<AdventureGuide::CUISubTab>::UpdateScrollBar();
template void CUIListBox<AdventureGuide::CUISubTab>::OnCreate(int, int);
template void CUIListBox<AdventureGuide::CUITab>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::OnCreate(int, int);
template void CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::OnCreate(int, int);
template void std::vector<std::string>::_Buy_nonzero(const std::size_t);
template __forceinline void std::vector<std::string>::_Buy_raw(const std::size_t);
template __forceinline std::_List_node<AdventureGuide::CUITab*, void*>* std::allocator<std::_List_node<AdventureGuide::CUITab*, void*>>::allocate(const std::size_t);

template bool CUIListBox<AdventureGuide::CUISubTab>::SelectFirstItem();
template bool CUIListBox<AdventureGuide::CUITab>::SelectFirstItem();


// OFFSET: 0x009D88B0
// FUNCTION: fn_14261
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,AdventureGuide::CUIPage *,std::less<int>,std::allocator<std::pair<int const ,AdventureGuide::CUIPage *> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,AdventureGuide::CUIPage *,std::less<int>,std::allocator<std::pair<int const ,AdventureGuide::CUIPage *> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

template <>
// OFFSET: 0x004F0F90
// FUNCTION: fn_00380
constexpr std::vector<std::_Loop_vals_t,std::allocator<std::_Loop_vals_t> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x004F96B0
// FUNCTION: fn_00583
constexpr void std::vector<std::_Tgt_state_t<std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > >::_Grp_t,std::allocator<std::_Tgt_state_t<std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > >::_Grp_t> >::_Tidy() noexcept {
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
// OFFSET: 0x009C0640
// FUNCTION: fn_13971
inline auto std::map<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<int>,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator[](key_type&& _Keyval) -> mapped_type& {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

template <>
template <>
// OFFSET: 0x004E5120
// FUNCTION: fn_00245
constexpr void std::vector<unsigned int,std::allocator<unsigned int> >::_Resize_reallocate<unsigned int>(const size_type _Newsize, unsigned int const& _Val) {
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
// OFFSET: 0x009DA700
// FUNCTION: fn_14286
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,AdventureGuideDetail> > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,AdventureGuideDetail> > >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,AdventureGuideDetail> > >::_Min(_Ptr->_Right);
  }

  return *this;
}

template <>
// OFFSET: 0x009D8A70
// FUNCTION: fn_14268
constexpr size_t std::_Traits_find_first_not_of<std::char_traits<char> >(const char* const _Haystack,
  const size_t _Hay_size, const size_t _Start_at, const char* const _Needle,
  const size_t _Needle_size, std::true_type) noexcept {
  if (_Start_at < _Hay_size) {
    std::_String_bitmap<char> _Matches;
    if (!_Matches._Mark(_Needle, _Needle + _Needle_size)) {
      return std::_Traits_find_first_not_of<std::char_traits<char>>(
        _Haystack, _Hay_size, _Start_at, _Needle, _Needle_size, std::false_type{});
    }

    const auto _End = _Haystack + _Hay_size;
    for (auto _Match_try = _Haystack + _Start_at; _Match_try < _End; ++_Match_try) {
      if (!_Matches._Match(*_Match_try)) {
        return static_cast<size_t>(_Match_try - _Haystack);
      }
    }
  }

  return static_cast<size_t>(-1);
}

template <>
// OFFSET: 0x004F57A0
// FUNCTION: fn_00502
inline std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_Begin_capture_group(unsigned int _Idx) {
    return _Link_node(new _Node_capture(_Idx));
}

template __declspec(noinline) std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_Begin_capture_group(unsigned int);


template <>
// OFFSET: 0x004F7C00
// FUNCTION: fn_00539
inline void std::_Builder<const char *,char,std::regex_traits<char> >::_End_group(std::_Node_base* _Back) {
    std::_Node_type _Elt;
    if (_Back->_Kind == std::_N_group) {
        _Elt = std::_N_end_group;
    } else if (_Back->_Kind == std::_N_assert || _Back->_Kind == std::_N_neg_assert) {
        _Elt = std::_N_end_assert;
    } else {
        _Elt = std::_N_end_capture;
    }

    _Link_node(new std::_Node_end_group(_Elt, std::_Fl_none, _Back));
}

template __declspec(noinline) void std::_Builder<const char *,char,std::regex_traits<char> >::_End_group(std::_Node_base*);


template <>
// OFFSET: 0x004F89F0
// FUNCTION: fn_00564
inline std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_New_node(std::_Node_type _Kind) {
    return _Link_node(new std::_Node_base(_Kind));
}

template __declspec(noinline) std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_New_node(std::_Node_type);


template <>
// OFFSET: 0x004F7DC0
// FUNCTION: fn_00541
inline void std::_Parser<const char *,char,std::regex_traits<char> >::_Error(std::regex_constants::error_type _Code) {
    std::_Xregex_error(_Code);
}

template __declspec(noinline) void std::_Parser<const char *,char,std::regex_traits<char> >::_Error(std::regex_constants::error_type);


template <>
// OFFSET: 0x004F6A80
// FUNCTION: fn_00527
inline void std::_Parser<const char *,char,std::regex_traits<char> >::_Disjunction() {
    std::_Node_base* _Pos1 = _Nfa._Getmark();
    if (!_Alternative()) {
        if (_Mchar != std::_Meta_bar) {
            return;
        }

        std::_Node_base* _Pos3 = _Nfa._Begin_group();
        _Nfa._End_group(_Pos3);
    }

    std::_Node_base* _Pos2 = _Nfa._Begin_if(_Pos1);
    while (_Mchar == std::_Meta_bar) {
        _Next();
        if (!_Alternative()) {
            std::_Node_base* _Pos3 = _Nfa._Begin_group();
            _Nfa._End_group(_Pos3);
        }

        _Nfa._Else_if(_Pos1, _Pos2);
    }
}

template __declspec(noinline) void std::_Parser<const char *,char,std::regex_traits<char> >::_Disjunction();


template <>
// OFFSET: 0x004F94B0
// FUNCTION: fn_00579
inline void std::regex::_Tidy() noexcept {
  if (_Rep && _MT_DECR(reinterpret_cast<_Atomic_counter_t&>(_Rep->_Refs)) == 0) {
    std::_Destroy_node(_Rep);
  }

  _Rep = nullptr;
}

template <>
// OFFSET: 0x004F9170
// FUNCTION: fn_00575
inline std::string::const_iterator std::_Matcher<std::string::const_iterator,char,std::regex_traits<char>,std::string::const_iterator>::_Skip(std::string::const_iterator _First_arg, std::string::const_iterator _Last, std::_Node_base* _Node_arg) {

    _Node_base* _Nx = _Node_arg ? _Node_arg : _Rep;

    while (_First_arg != _Last && _Nx) {
        switch (_Nx->_Kind) {
        case _N_nop:
            break;

        case _N_bol:
            {

                if (*_Prev_iter(_First_arg) != _Meta_nl) {
                    _First_arg = _STD find(_First_arg, _Last, _Meta_nl);
                    if (_First_arg != _Last) {
                        ++_First_arg;
                    }
                }

                return _First_arg;
            }

        case _N_eol:
            return _STD find(_First_arg, _Last, _Meta_nl);
        case _N_str:
            {
                _Node_str<char>* _Node = static_cast<_Node_str<char>*>(_Nx);
                for (; _First_arg != _Last; ++_First_arg) {
                    std::string::const_iterator _Next = _First_arg;
                    if (_Compare(_First_arg, ++_Next, _Node->_Data._Str(), _Node->_Data._Str() + 1, _Traits, _Sflags)
                        != _First_arg) {
                        break;
                    }
                }
                return _First_arg;
            }

        case _N_class:
            {
                for (; _First_arg != _Last; ++_First_arg) {
                    using _Uelem = typename std::regex_traits<char>::_Uelem;
                    bool _Found;
                    auto _Ch                             = static_cast<_Uelem>(*_First_arg);
                    _Node_class<char, std::regex_traits<char>>* _Node = static_cast<_Node_class<char, std::regex_traits<char>>*>(_Nx);
                    std::string::const_iterator _Next                            = _First_arg;
                    ++_Next;

                    if (_Sflags & regex_constants::icase) {
                        _Ch = static_cast<_Uelem>(_Traits.translate_nocase(static_cast<char>(_Ch)));
                    }

                    if (_Node->_Coll && _Lookup_coll(_First_arg, _Next, _Node->_Coll) != _First_arg) {
                        _Found = true;
                    } else if (_Node->_Ranges
                               && (_Lookup_range(static_cast<_Uelem>(_Sflags & regex_constants::collate
                                                                         ? _Traits.translate(static_cast<char>(_Ch))
                                                                         : static_cast<char>(_Ch)),
                                   _Node->_Ranges))) {
                        _Found = true;
                    } else if (_Ch < _Bmp_max) {
                        _Found = _Node->_Small && _Node->_Small->_Find(_Ch);
                    } else if (_Node->_Large
                               && _STD find(_Node->_Large->_Str(), _Node->_Large->_Str() + _Node->_Large->_Size(), _Ch)
                                      != _Node->_Large->_Str() + _Node->_Large->_Size()) {
                        _Found = true;
                    } else if (_Node->_Classes && _Traits.isctype(static_cast<char>(_Ch), _Node->_Classes)) {
                        _Found = true;
                    } else if (_Node->_Equiv && _Lookup_equiv(_Ch, _Node->_Equiv, _Traits)) {
                        _Found = true;
                    } else {
                        _Found = false;
                    }

                    const bool _Negated = (_Node->_Flags & _Fl_negate) != 0;
                    if (_Found != _Negated) {
                        return _First_arg;
                    }
                }
            }
            return _First_arg;

        case _N_group:
            break;

        case _N_end_group:
            break;

        case _N_end_assert:
            _Nx = nullptr;
            break;

        case _N_capture:
            break;

        case _N_end_capture:
            break;

        case _N_if:
            {
                _Node_if* _Node = static_cast<_Node_if*>(_Nx);
                for (; _First_arg != _Last && _Node; _Node = _Node->_Child) {
                    _Last = _Skip(_First_arg, _Last, _Node->_Next);
                }

                return _Last;
            }

        case _N_begin:
            break;

        case _N_end:
            _Nx = nullptr;
            break;

        case _N_none:
        case _N_wbound:
        case _N_dot:
        case _N_assert:
        case _N_neg_assert:
        case _N_back:
        case _N_endif:
        case _N_rep:
        case _N_end_rep:
        default:
            return _First_arg;
        }
        if (_Nx) {
            _Nx = _Nx->_Next;
        }
    }
    return _First_arg;
}
