#pragma once
#include <map>
namespace AdventureGuide {
class CUIPage;
}
namespace std {
template <>
class map<int, AdventureGuide::CUIPage*, less<int>, allocator<pair<int const, AdventureGuide::CUIPage*>>>
    : public _Tree<_Tmap_traits<int, AdventureGuide::CUIPage*, less<int>, allocator<pair<int const, AdventureGuide::CUIPage*>>, false>> {
public:
  ~map() noexcept;
};
}
#include <string>
template <>
inline std::map<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<int>,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::map();
#include <functional>
class CUIListItem;
template <>
inline std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const function& _Right);

#include "Client/Mode/CMode.h"
#include "Client/Session/Session.h"
#include "UI/Window/UIControl.h"
#include "UI/Buttons/UIRadioButton.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Lists/UIListBoxTemplate.h"
#include "UI/Lists/UIThumb.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Client/Mode/ModeMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Contents/Skin/SkinMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIPadding.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Lists/UIVScrollBar.h"
#include "Render/Text/FontCache.h"
#include "Script/LuaScript.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Client/Input/InputCharset.h"
#include "Render/Text/TextContext.h"
#include "File/File.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Utility/Text/Base64.h"
#include "Utility/Threading/NSyncObject.h"
#include "Render/Renderer.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"
#include "UI/Window/FrameSkin.h"
#include "UI/Text/CreateLineInfo.h"
#include <algorithm>
#include <cmath>
#include <new>
#include <format>
#include <windows.h>

#include <functional>
#include <map>
#include <memory>
#include "Contents/Items/ItemType.h"
#include "UI/Window/UIEnums.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Layout/SnapMgr.h"
#include <vector>

extern template std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<UIWindow * const,tagPOINT> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> *>,std::_Tree_node<std::pair<UIWindow * const,tagPOINT>,void *> * const) noexcept;
extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
// OFFSET: 0x009D7470
// FUNCTION: fn_14209
inline void std::_Func_class<CUIFrameWnd *>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x009D75D0
// FUNCTION: fn_14210
inline void std::_Func_class<void,int>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x009E0F00
// FUNCTION: fn_14388
constexpr __declspec(allocator) AdventureGuide::CUIQuestInfo * * std::allocator<AdventureGuide::CUIQuestInfo *>::allocate(const size_t _Count) {
  return static_cast<AdventureGuide::CUIQuestInfo * *>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x009E1990
// FUNCTION: fn_14398
inline unsigned int& std::map<int, unsigned int, std::less<int>, std::allocator<std::pair<int const, unsigned int>>>::operator[](int&& _Keyval) {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

template <>
// OFFSET: 0x009E1AA0
// FUNCTION: fn_14399
inline CResPtr<CBitmapRes> & std::map<int,CResPtr<CBitmapRes>,std::less<int>,std::allocator<std::pair<int const ,CResPtr<CBitmapRes> > > >::operator[](int && _Keyval) {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

template <>
// OFFSET: 0x009E1B90
// FUNCTION: fn_14400
inline CResPtr<CBitmapRes> & std::map<int,CResPtr<CBitmapRes>,std::less<int>,std::allocator<std::pair<int const ,CResPtr<CBitmapRes> > > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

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

template <>
// OFFSET: 0x009EC850
// FUNCTION: fn_14560
inline unsigned int& std::map<int, unsigned int, std::less<int>, std::allocator<std::pair<int const, unsigned int>>>::operator[](int const& _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x009F0000
// FUNCTION: fn_14654
inline CBitmapRes*& std::map<int, CBitmapRes*, std::less<int>, std::allocator<std::pair<int const, CBitmapRes*>>>::operator[](int const& _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
template <>
// OFFSET: 0x009D8400
// FUNCTION: fn_14257
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,CBitmapRes *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,CBitmapRes *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,CBitmapRes *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,CBitmapRes *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x009E1190
// FUNCTION: fn_14392
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,unsigned int>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,unsigned int>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,unsigned int>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,unsigned int>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template __declspec(noinline) char* std::allocator<char>::allocate(const std::size_t);
template <>
// OFFSET: 0x009C0380
// FUNCTION: fn_13967
inline __declspec(noinline) std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, std::size_t, const char* const, std::size_t) noexcept;
template __declspec(noinline) std::map<int, CResPtr<CBitmapRes>>::const_iterator std::map<int, CResPtr<CBitmapRes>>::_Mybase::find(const int&) const;
template void CUIListBox<AdventureGuide::CUITab>::Resize(int, int);
template void CUIListBox<AdventureGuide::CUISubTab>::Resize(int, int);
template void CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::OnScroll(int);
template void CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::OnScroll(int);
template void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::OnScroll(int);
template void CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::OnScroll(int);
template void CUIListBox<AdventureGuide::CUISubTab>::Paint();
template void CUIListBox<AdventureGuide::CUITab>::Paint();
template void CUIListBox<AdventureGuide::CUISubTab>::OnWheel(int);
template void CUIListBox<AdventureGuide::CUITab>::OnWheel(int);
template CUIRegisterMgr* Singleton<CUIRegisterMgr>::GetInstance();
template __forceinline std::map<int, unsigned int>::_Mybase::~_Tree() noexcept;
template __forceinline std::map<int, CBitmapRes*>::_Mybase::~_Tree() noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, unsigned int>>>::_Erase_head(std::allocator<std::_Tree_node<std::pair<const int, unsigned int>, void*>>&) noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, CBitmapRes*>>>::_Erase_head(std::allocator<std::_Tree_node<std::pair<const int, CBitmapRes*>, void*>>&) noexcept;
template __forceinline std::map<int, unsigned int>::~map() noexcept;
template __forceinline std::map<int, CBitmapRes*>::~map() noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, unsigned int>>>::_Erase_tree(std::allocator<std::_Tree_node<std::pair<const int, unsigned int>, void*>>&, std::_Tree_node<std::pair<const int, unsigned int>, void*>*) noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, CBitmapRes*>>>::_Erase_tree(std::allocator<std::_Tree_node<std::pair<const int, CBitmapRes*>, void*>>&, std::_Tree_node<std::pair<const int, CBitmapRes*>, void*>*) noexcept;
template __forceinline bool std::_Func_class<bool, CUITabButton*, CUITabButton*>::operator()(CUITabButton*, CUITabButton*) const;


template <>
// OFFSET: 0x009D6E80
// FUNCTION: fn_14177
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::function<CUIFrameWnd * __cdecl(void)>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,std::function<CUIFrameWnd * __cdecl(void)>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

template <>
// OFFSET: 0x009E0BA0
// FUNCTION: fn_14379
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,AdventureGuide::CUIPage *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,AdventureGuide::CUIPage *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

template <>
// OFFSET: 0x009E2D90
// FUNCTION: fn_14409
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,unsigned int>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,unsigned int>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

template <>
// OFFSET: 0x009F0570
// FUNCTION: fn_14664
std::_Tree_val<std::_Tree_simple_types<std::pair<int const,CBitmapRes *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<int const,CBitmapRes *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

// OFFSET: 0x009BF740
// FUNCTION: fn_13955
template <>
std::list<Guide_Intro::Contents, std::allocator<Guide_Intro::Contents>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009BF7E0
// FUNCTION: fn_13956
template <>
std::list<AdventureGuide::CItemData, std::allocator<AdventureGuide::CItemData>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009BF890
// FUNCTION: fn_13957
template <>
std::list<AdventureGuide::CMonsterData, std::allocator<AdventureGuide::CMonsterData>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009BF930
// FUNCTION: fn_13958
template <>
std::list<AdventureGuide::CQuestInfo, std::allocator<AdventureGuide::CQuestInfo>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009BFB70
// FUNCTION: fn_13959
template <>
constexpr std::vector<AdventureGuide::CUIItemInfo *, std::allocator<AdventureGuide::CUIItemInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009BFC00
// FUNCTION: fn_13960
template <>
constexpr std::vector<AdventureGuide::CUIMonsterInfo *, std::allocator<AdventureGuide::CUIMonsterInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009BFC90
// FUNCTION: fn_13961
template <>
constexpr std::vector<AdventureGuide::CUIQuestInfo *, std::allocator<AdventureGuide::CUIQuestInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009BFD20
// FUNCTION: fn_13962
template <>
constexpr std::vector<AdventureGuide::CUITabInfo *, std::allocator<AdventureGuide::CUITabInfo *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009D9C90
// FUNCTION: fn_14284
template <>
std::_Tree<std::_Tmap_traits<int, AdventureGuide::CUIPage *, std::less<int>, std::allocator<std::pair<int const, AdventureGuide::CUIPage *>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template __declspec(noinline) std::_Tree<std::_Tmap_traits<int, AdventureGuide::CUIPage*, std::less<int>, std::allocator<std::pair<int const, AdventureGuide::CUIPage*>>, 0>>::~_Tree() noexcept;
// OFFSET: 0x009D9FA0
// FUNCTION: fn_48633
inline __declspec(noinline) std::map<int, AdventureGuide::CUIPage*>::~map() noexcept {}

// OFFSET: 0x009E1200
// FUNCTION: fn_14393
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,CResPtr<CBitmapRes>,std::less<int>,std::allocator<std::pair<int const ,CResPtr<CBitmapRes> > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,CResPtr<CBitmapRes>,std::less<int>,std::allocator<std::pair<int const ,CResPtr<CBitmapRes> > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x009EB0A0
// FUNCTION: fn_14548
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,tagSIZE,std::less<int>,std::allocator<std::pair<int const ,tagSIZE> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,tagSIZE,std::less<int>,std::allocator<std::pair<int const ,tagSIZE> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x009EFBE0
// FUNCTION: fn_14652
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,CBitmapRes *,std::less<int>,std::allocator<std::pair<int const ,CBitmapRes *> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,CBitmapRes *,std::less<int>,std::allocator<std::pair<int const ,CBitmapRes *> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x009D8900
// FUNCTION: fn_14262
template <>
template <>
inline void std::_List_node<AdventureGuide::CItemData,void *>::_Free_non_head<std::allocator<std::_List_node<AdventureGuide::CItemData,void *> > >(std::allocator<std::_List_node<AdventureGuide::CItemData,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x009D8990
// FUNCTION: fn_14263
template <>
template <>
inline void std::_List_node<AdventureGuide::CQuestInfo,void *>::_Free_non_head<std::allocator<std::_List_node<AdventureGuide::CQuestInfo,void *> > >(std::allocator<std::_List_node<AdventureGuide::CQuestInfo,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x009BCDD0
// FUNCTION: fn_13915
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::function<CUIFrameWnd * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CUIFrameWnd * __cdecl(void)> > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::function<CUIFrameWnd * __cdecl(void)>,std::less<int>,std::allocator<std::pair<int const ,std::function<CUIFrameWnd * __cdecl(void)> > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x009BCCB0
// FUNCTION: fn_13913
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,CResPtr<CBitmapRes> > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,CResPtr<CBitmapRes> >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,CResPtr<CBitmapRes> >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,CResPtr<CBitmapRes> >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x009EB050
// FUNCTION: fn_14547
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,tagPOINT,std::less<int>,std::allocator<std::pair<int const ,tagPOINT> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,tagPOINT,std::less<int>,std::allocator<std::pair<int const ,tagPOINT> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x009EC3E0
// FUNCTION: fn_14558
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,unsigned int,std::less<int>,std::allocator<std::pair<int const ,unsigned int> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,unsigned int,std::less<int>,std::allocator<std::pair<int const ,unsigned int> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x009BCD40
// FUNCTION: fn_13914
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> > >(std::allocator<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x009BCE20
// FUNCTION: fn_13916
constexpr void std::vector<AdventureGuide::CUIItemInfo *,std::allocator<AdventureGuide::CUIItemInfo *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
template <>
// OFFSET: 0x009BCFD0
// FUNCTION: fn_13917
constexpr void std::vector<AdventureGuide::CUIMonsterInfo *,std::allocator<AdventureGuide::CUIMonsterInfo *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
template <>
// OFFSET: 0x009BD180
// FUNCTION: fn_13918
constexpr void std::vector<AdventureGuide::CUIQuestInfo *,std::allocator<AdventureGuide::CUIQuestInfo *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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
template <>
// OFFSET: 0x009BD330
// FUNCTION: fn_13919
constexpr void std::vector<AdventureGuide::CUITabInfo *,std::allocator<AdventureGuide::CUITabInfo *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

// OFFSET: 0x009BD650
// FUNCTION: fn_13935
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIItemInfo *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIItemInfo *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIItemInfo *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIItemInfo *>>> _Last) {
  _Adl_verify_range(_First, _Mid);
  _Adl_verify_range(_Mid, _Last);
  auto _UFirst = _Get_unwrapped(_First);
  auto _UMid = _Get_unwrapped(_Mid);
  const auto _ULast = _Get_unwrapped(_Last);
  if (_UFirst == _UMid) {
    return _Last;
  }

  if (_UMid == _ULast) {
    return _First;
  }

  std::reverse(_UFirst, _UMid);
  std::reverse(_UMid, _ULast);
  std::reverse(_UFirst, _ULast);
  _Seek_wrapped(_First, _UFirst + (_ULast - _UMid));
  return _First;
}

// OFFSET: 0x009BD6B0
// FUNCTION: fn_13936
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIMonsterInfo *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIMonsterInfo *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIMonsterInfo *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIMonsterInfo *>>> _Last) {
  _Adl_verify_range(_First, _Mid);
  _Adl_verify_range(_Mid, _Last);
  auto _UFirst = _Get_unwrapped(_First);
  auto _UMid = _Get_unwrapped(_Mid);
  const auto _ULast = _Get_unwrapped(_Last);
  if (_UFirst == _UMid) {
    return _Last;
  }

  if (_UMid == _ULast) {
    return _First;
  }

  std::reverse(_UFirst, _UMid);
  std::reverse(_UMid, _ULast);
  std::reverse(_UFirst, _ULast);
  _Seek_wrapped(_First, _UFirst + (_ULast - _UMid));
  return _First;
}

// OFFSET: 0x009BD710
// FUNCTION: fn_13937
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIQuestInfo *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIQuestInfo *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIQuestInfo *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUIQuestInfo *>>> _Last) {
  _Adl_verify_range(_First, _Mid);
  _Adl_verify_range(_Mid, _Last);
  auto _UFirst = _Get_unwrapped(_First);
  auto _UMid = _Get_unwrapped(_Mid);
  const auto _ULast = _Get_unwrapped(_Last);
  if (_UFirst == _UMid) {
    return _Last;
  }

  if (_UMid == _ULast) {
    return _First;
  }

  std::reverse(_UFirst, _UMid);
  std::reverse(_UMid, _ULast);
  std::reverse(_UFirst, _ULast);
  _Seek_wrapped(_First, _UFirst + (_ULast - _UMid));
  return _First;
}

// OFFSET: 0x009BD770
// FUNCTION: fn_13938
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUITabInfo *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUITabInfo *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUITabInfo *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<AdventureGuide::CUITabInfo *>>> _Last) {
  _Adl_verify_range(_First, _Mid);
  _Adl_verify_range(_Mid, _Last);
  auto _UFirst = _Get_unwrapped(_First);
  auto _UMid = _Get_unwrapped(_Mid);
  const auto _ULast = _Get_unwrapped(_Last);
  if (_UFirst == _UMid) {
    return _Last;
  }

  if (_UMid == _ULast) {
    return _First;
  }

  std::reverse(_UFirst, _UMid);
  std::reverse(_UMid, _ULast);
  std::reverse(_UFirst, _ULast);
  _Seek_wrapped(_First, _UFirst + (_ULast - _UMid));
  return _First;
}

template <>
// OFFSET: 0x009D7890
// FUNCTION: fn_14212
inline void std::_Func_class<void,CUIListItem *>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x009BDED0
// FUNCTION: fn_13943
inline std::map<int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<int>,std::allocator<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::map() : _Mybase(key_compare()) {}

template <>
// OFFSET: 0x009E2FA0
// FUNCTION: fn_14410
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,CResPtr<CBitmapRes> > > >::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept -> _Nodeptr {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}
