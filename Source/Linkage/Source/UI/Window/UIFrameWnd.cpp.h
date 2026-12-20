#pragma once

#include <cstddef>
#include <string>
#include "Client/Mode/CMode.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/InputFocus.h"
#include "UI/Shop/UIBank_NewWnd.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Replay/UIReplayButton.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Chat/UIChatRoomWnd.h"
#include "UI/Dialogs/UICntWnd.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "UI/Login/UILoginOTPWnd.h"
#include "UI/Login/UILoginWnd.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Status/UIPetInfoWnd.h"
#include "UI/Dialogs/UINormalMB.h"
#include "UI/Monster/UIMonsterInfoWnd.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Input/InputCharset.h"
#include "Client/Input/Mouse.h"
#include "UI/Replay/UIReplayListBox.h"
#include "UI/Dialogs/UINoticeWnd.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Tables/TipOfTheDay.h"
#include "Network/TextEncoding.h"
#include "Render/Renderer.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Window/UIResizer.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Resource/MSGSTRINGID.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <intrin.h>
#include <mbstring.h>
#include <windows.h>
#include <timeapi.h>

extern template std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<std::tuple<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,unsigned int,unsigned int> const ,std::vector<std::vector<FrameTextSegment,std::allocator<FrameTextSegment > >,std::allocator<std::vector<FrameTextSegment,std::allocator<FrameTextSegment > > > > > > > > > >::~_Hash_vec();
extern template std::list<
  std::pair<
    std::tuple<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, unsigned int, unsigned int> const,
    std::vector<
      std::vector<
        FrameTextSegment,
        std::allocator<FrameTextSegment>>,
      std::allocator<std::vector<
        FrameTextSegment,
        std::allocator<FrameTextSegment>>>>>,
  std::allocator<std::pair<
    std::tuple<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, unsigned int, unsigned int> const,
    std::vector<
      std::vector<
        FrameTextSegment,
        std::allocator<FrameTextSegment>>,
      std::allocator<std::vector<
        FrameTextSegment,
        std::allocator<FrameTextSegment>>>>>>>::~list() noexcept;
extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template __declspec(noinline) std::string& std::string::erase(std::size_t, std::size_t);
template __forceinline bool std::less<std::string>::operator()(const std::string&, const std::string&) const;
template __forceinline std::strong_ordering std::operator<=>(const std::string&, const std::string&) noexcept;
template __forceinline int std::string::compare(const std::string&) const noexcept;


template <>
// OFFSET: 0x008C3CD0
// FUNCTION: fn_11832
inline void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::tuple<std::basic_string<char,std::char_traits<char>,std::allocator<char>>,unsigned int,unsigned int>,std::vector<std::vector<FrameTextSegment,std::allocator<FrameTextSegment>>,std::allocator<std::vector<FrameTextSegment,std::allocator<FrameTextSegment>>>>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

// OFFSET: 0x008A3380
// FUNCTION: fn_11651
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *> > >(std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x008C4220
// FUNCTION: fn_11858
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> > >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
    _Nodeptr _Erasednode = _Where._Ptr;
    ++_Where;

    _Nodeptr _Fixnode;
    _Nodeptr _Fixnodeparent;
    _Nodeptr _Pnode = _Erasednode;

    if (_Pnode->_Left->_Isnil) {
        _Fixnode = _Pnode->_Right;
    } else if (_Pnode->_Right->_Isnil) {
        _Fixnode = _Pnode->_Left;
    } else {
        _Pnode   = _Where._Ptr;
        _Fixnode = _Pnode->_Right;
    }

    if (_Pnode == _Erasednode) {
        _Fixnodeparent = _Erasednode->_Parent;
        if (!_Fixnode->_Isnil) {
            _Fixnode->_Parent = _Fixnodeparent;
        }

        if (_Myhead->_Parent == _Erasednode) {
            _Myhead->_Parent = _Fixnode;
        } else if (_Fixnodeparent->_Left == _Erasednode) {
            _Fixnodeparent->_Left = _Fixnode;
        } else {
            _Fixnodeparent->_Right = _Fixnode;
        }

        if (_Myhead->_Left == _Erasednode) {
            _Myhead->_Left = _Fixnode->_Isnil ? _Fixnodeparent
                                              : _Min(_Fixnode);
        }

        if (_Myhead->_Right == _Erasednode) {
            _Myhead->_Right = _Fixnode->_Isnil ? _Fixnodeparent
                                               : _Max(_Fixnode);
        }
    } else {
        _Erasednode->_Left->_Parent = _Pnode;
        _Pnode->_Left               = _Erasednode->_Left;

        if (_Pnode == _Erasednode->_Right) {
            _Fixnodeparent = _Pnode;
        } else {
            _Fixnodeparent = _Pnode->_Parent;
            if (!_Fixnode->_Isnil) {
                _Fixnode->_Parent = _Fixnodeparent;
            }

            _Fixnodeparent->_Left        = _Fixnode;
            _Pnode->_Right               = _Erasednode->_Right;
            _Erasednode->_Right->_Parent = _Pnode;
        }

        if (_Myhead->_Parent == _Erasednode) {
            _Myhead->_Parent = _Pnode;
        } else if (_Erasednode->_Parent->_Left == _Erasednode) {
            _Erasednode->_Parent->_Left = _Pnode;
        } else {
            _Erasednode->_Parent->_Right = _Pnode;
        }

        _Pnode->_Parent = _Erasednode->_Parent;
        std::swap(_Pnode->_Color, _Erasednode->_Color);
    }

    if (_Erasednode->_Color == _Black) {
        for (; _Fixnode != _Myhead->_Parent && _Fixnode->_Color == _Black; _Fixnodeparent = _Fixnode->_Parent) {
            if (_Fixnode == _Fixnodeparent->_Left) {
                _Pnode = _Fixnodeparent->_Right;
                if (_Pnode->_Color == _Red) {
                    _Pnode->_Color         = _Black;
                    _Fixnodeparent->_Color = _Red;
                    _Lrotate(_Fixnodeparent);
                    _Pnode = _Fixnodeparent->_Right;
                }

                if (_Pnode->_Isnil) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Pnode->_Left->_Color == _Black
                           && _Pnode->_Right->_Color == _Black) {
                    _Pnode->_Color = _Red;
                    _Fixnode       = _Fixnodeparent;
                } else {
                    if (_Pnode->_Right->_Color == _Black) {
                        _Pnode->_Left->_Color = _Black;
                        _Pnode->_Color        = _Red;
                        _Rrotate(_Pnode);
                        _Pnode = _Fixnodeparent->_Right;
                    }

                    _Pnode->_Color         = _Fixnodeparent->_Color;
                    _Fixnodeparent->_Color = _Black;
                    _Pnode->_Right->_Color = _Black;
                    _Lrotate(_Fixnodeparent);
                    break;
                }
            } else {
                _Pnode = _Fixnodeparent->_Left;
                if (_Pnode->_Color == _Red) {
                    _Pnode->_Color         = _Black;
                    _Fixnodeparent->_Color = _Red;
                    _Rrotate(_Fixnodeparent);
                    _Pnode = _Fixnodeparent->_Left;
                }

                if (_Pnode->_Isnil) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Pnode->_Right->_Color == _Black
                           && _Pnode->_Left->_Color == _Black) {
                    _Pnode->_Color = _Red;
                    _Fixnode       = _Fixnodeparent;
                } else {
                    if (_Pnode->_Left->_Color == _Black) {
                        _Pnode->_Right->_Color = _Black;
                        _Pnode->_Color         = _Red;
                        _Lrotate(_Pnode);
                        _Pnode = _Fixnodeparent->_Left;
                    }

                    _Pnode->_Color         = _Fixnodeparent->_Color;
                    _Fixnodeparent->_Color = _Black;
                    _Pnode->_Left->_Color  = _Black;
                    _Rrotate(_Fixnodeparent);
                    break;
                }
            }
        }

        _Fixnode->_Color = _Black;
    }

    if (0 < _Mysize) {
        --_Mysize;
    }

    return _Erasednode;
}

template <>
// OFFSET: 0x008A59E0
// FUNCTION: fn_11683
inline auto std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> > >::operator[](key_type&& _Keyval) -> mapped_type& {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

template <>
// OFFSET: 0x008A5B30
// FUNCTION: fn_11684
inline auto std::map<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

using FrameTextRow = std::vector<FrameTextSegment>;
template __forceinline void FrameTextRow::_Tidy() noexcept;
template __forceinline FrameTextRow::~vector() noexcept;
template __forceinline void std::_Destroy_range(FrameTextRow*, FrameTextRow* const, std::allocator<FrameTextRow>&) noexcept;
template __forceinline void std::vector<FrameTextRow>::_Destroy(FrameTextRow*, FrameTextRow*);
template <>
// OFFSET: 0x008C4930
// FUNCTION: fn_11886
constexpr void std::vector<std::vector<FrameTextSegment,std::allocator<FrameTextSegment > >,std::allocator<std::vector<FrameTextSegment,std::allocator<FrameTextSegment > > > >::_Tidy() noexcept {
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
template __declspec(noinline) void std::vector<FrameTextRow>::_Tidy() noexcept;

template <>
// OFFSET: 0x008C4A90
// FUNCTION: fn_11887
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,int> >,0> >::find(const key_type& _Keyval) -> iterator {
  return iterator(_Find(_Keyval), _Get_scary());
}

template <>
// OFFSET: 0x008A3350
// FUNCTION: fn_11650
inline bool std::operator==<char,std::char_traits<char>,std::allocator<char>>(const std::basic_string<char,std::char_traits<char>,std::allocator<char> >& _Left, const std::basic_string<char,std::char_traits<char>,std::allocator<char> >& _Right) noexcept {
  return _Left._Equal(_Right);
}
