#pragma once

#include <string>
#include <unordered_map>
#include "Contents/Messenger/EquipmentPropertiesMgr.h"

template <>
// OFFSET: 0x0068ABD0
// FUNCTION: fn_05605
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::string, std::string>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x006A36D0
// FUNCTION: fn_06037
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::unordered_map<int, std::unordered_map<int, EquipmentEntryB, EquipmentProperties::CEquipmentValueHash>, EquipmentProperties::CEquipmentValueHash>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x006A3880
// FUNCTION: fn_06040
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::unordered_map<unsigned int, std::unordered_map<unsigned int, float>>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

#include "Network/Packets/NoticeEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentProperties.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/ClientState.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Jobs/JobId.h"
#include "Script/LuaInstance.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Buttons/UITextButton.h"
#include "Resource/World/TerrainResource.h"
#include "Contents/Actors/Pc.h"
#include "Client/Application/ErrorDialog.h"
#include "UI/CashShop/UIMileageWnd.h"
#include "Network/TextEncoding.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/World/World.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Events/SpecialPopupMgr.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Render/Text/EmbedFont.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/CryptName.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <format>
#include <list>
#include <map>
#include <new>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>
extern "C" {
#include <lualib.h>
}
#include "Contents/Effects/Core/EffectTypes.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Gauges/UIPcGage.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "Contents/Messenger/EquipmentPropertyStore.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include <fmt/format.h>
#include <fmt/xchar.h>

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
using SessionShopTree = std::_Tree<std::_Tmap_traits<
  int, SessionShop, std::less<int>, std::allocator<std::pair<const int, SessionShop>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const int, SessionShop>, void*>*>
SessionShopTree::_Find_lower_bound<int>(const int&) const;
extern template void std::list<CSkillInfo>::clear() noexcept;
using NameToIdTree = std::_Tree<std::_Tmap_traits<
  std::string, int, std::less<std::string>, std::allocator<std::pair<const std::string, int>>, false>>;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const std::string, int>, void*>*>
NameToIdTree::_Find_lower_bound<std::string>(const std::string&) const;
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) std::unordered_map<int, EquipmentValueC>::unordered_map();
template __declspec(noinline) std::unordered_map<int, int>::unordered_map();
template __declspec(noinline) std::unordered_map<unsigned int, int>::unordered_map();
template __declspec(noinline) std::unordered_map<int, int>::~unordered_map();
template __forceinline std::set<unsigned int>::_Mybase::~_Tree() noexcept;
template __forceinline std::map<int, int>::_Mybase::~_Tree() noexcept;
template __declspec(noinline) void std::_Tree_val<std::_Tree_simple_types<unsigned int>>::_Erase_head(std::allocator<std::_Tree_node<unsigned int, void*>>&) noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, int>>>::_Erase_head(std::allocator<std::_Tree_node<std::pair<const int, int>, void*>>&) noexcept;
template __forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const std::uint64_t, EquipmentPropertyDefinition*>>>::_Erase_head(std::allocator<std::_Tree_node<std::pair<const std::uint64_t, EquipmentPropertyDefinition*>, void*>>&) noexcept;
template __forceinline std::set<unsigned int>::~set() noexcept;
template __declspec(noinline) int& std::map<int, int>::operator[](const int&);
template __forceinline std::map<int, int>::~map() noexcept;
template __declspec(noinline) std::string fmt::format<const char*&, int&>(fmt::format_string<const char*&, int&>, const char*&, int&);
template __declspec(noinline) std::string fmt::format<int&, const char*&>(fmt::format_string<int&, const char*&>, int&, const char*&);
template __declspec(noinline) std::wstring fmt::format<std::wstring, std::wstring>(fmt::wformat_string<std::wstring, std::wstring>, std::wstring&&, std::wstring&&);
template __declspec(noinline) std::_Hash<std::_Umap_traits<int, int, std::_Uhash_compare<int, EquipmentProperties::CEquipmentValueHash, std::equal_to<int>>, std::allocator<std::pair<const int, int>>, false>>::~_Hash();
template __forceinline void std::_Hash<std::_Umap_traits<std::string, std::string, std::_Uhash_compare<std::string, std::hash<std::string>, std::equal_to<std::string>>, std::allocator<std::pair<const std::string, std::string>>, false>>::clear() noexcept;
template __forceinline std::_Hash_find_last_result<std::_List_node<std::pair<const int, int>, void*>*> std::_Hash<std::_Umap_traits<int, int, std::_Uhash_compare<int, EquipmentProperties::CEquipmentValueHash, std::equal_to<int>>, std::allocator<std::pair<const int, int>>, false>>::_Find_last<int>(const int&, const std::size_t) const;
template __forceinline void std::_Tree<std::_Tset_traits<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>, true>>::clear() noexcept;
template __declspec(noinline) std::string fmt::format<int, const char*&>(fmt::format_string<int, const char*&>, int&&, const char*&);
template __declspec(noinline) std::string fmt::format<int, const char*&, std::string&>(fmt::format_string<int, const char*&, std::string&>, int&&, const char*&, std::string&);
template __declspec(noinline) std::string fmt::format<const char*&, int>(fmt::format_string<const char*&, int>, const char*&, int&&);
template __declspec(noinline) std::string fmt::format<unsigned int&, int>(fmt::format_string<unsigned int&, int>, unsigned int&, int&&);
// OFFSET: 0x006962D0
// FUNCTION: fn_47477
template std::_Tree_head_scoped_ptr<std::allocator<std::_Tree_node<std::pair<const int, int>, void*>>, std::_Tree_val<std::_Tree_simple_types<std::pair<const int, int>>>>::~_Tree_head_scoped_ptr();
template __declspec(noinline) std::map<unsigned int, EquipmentProperties::CEquipmentProperties*>::_Mybase::~_Tree() noexcept;

template <>
// OFFSET: 0x0069AEE0
// FUNCTION: fn_05789
std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,EquipmentProperties::CEquipmentProperties *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,EquipmentProperties::CEquipmentProperties *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x0069B0F0
// FUNCTION: fn_05790
std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const,EquipmentProperties::CEquipmentProperties *>>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const,EquipmentProperties::CEquipmentProperties *>>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006BA6D0
// FUNCTION: fn_06250
std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006BA8E0
// FUNCTION: fn_06251
std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,EquipmentPropertyGroup>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const,EquipmentPropertyGroup>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006BAAF0
// FUNCTION: fn_06252
std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const,EquipmentPropertyDefinition *>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const,EquipmentPropertyDefinition *>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006BAD00
// FUNCTION: fn_06253
std::_Tree_val<std::_Tree_simple_types<unsigned __int64>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<unsigned __int64>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x006B7810
// FUNCTION: fn_06212
inline void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,EquipmentValueC>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006B7AE0
// FUNCTION: fn_06215
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,EquipmentPropertyDefinition *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006B7BD0
// FUNCTION: fn_06216
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const unsigned int,EquipmentProperties::CEquipmentCombiitem *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006B7CC0
// FUNCTION: fn_06217
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const unsigned int,EquipmentProperties::CEquipmentExpansion *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006B7DB0
// FUNCTION: fn_06218
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,EquipmentProperties::CEquipmentWearable *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006B8260
// FUNCTION: fn_06223
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<const int,EquipmentEntryB>>>,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<const int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<const int,EquipmentEntryB>>>>>>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006B8530
// FUNCTION: fn_06226
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<const unsigned int,float>>>,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<const unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<const unsigned int,float>>>>>>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006B8620
// FUNCTION: fn_06227
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const unsigned __int64,EquipmentPropertyDefinition *>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x006BA400
// FUNCTION: fn_06247
auto std::_Hash<std::_Umap_traits<unsigned int,unsigned int,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int>>,std::allocator<std::pair<const unsigned int,unsigned int>>,false>>::_Insert_new_node_before(const std::size_t _Hashval, const _Nodeptr _Insert_before, const _Nodeptr _Newnode) noexcept -> _Nodeptr {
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
// OFFSET: 0x006BAF70
// FUNCTION: fn_06255
inline void std::_Hash<std::_Umap_traits<int,EquipmentValueC,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int>>,std::allocator<std::pair<const int,EquipmentValueC>>,false>>::_Rehash_for_1() {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  const auto _Newsize = _Oldsize + 1;
  _Forced_rehash(_Desired_grow_bucket_count(_Newsize));
}

template <>
// OFFSET: 0x006BB000
// FUNCTION: fn_06256
inline void std::_Hash<std::_Umap_traits<unsigned int,unsigned int,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int>>,std::allocator<std::pair<const unsigned int,unsigned int>>,false>>::_Rehash_for_1() {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  const auto _Newsize = _Oldsize + 1;
  _Forced_rehash(_Desired_grow_bucket_count(_Newsize));
}

template <>
// OFFSET: 0x006BB090
// FUNCTION: fn_06257
inline void std::_Hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentCombiitem *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int>>,std::allocator<std::pair<const unsigned int,EquipmentProperties::CEquipmentCombiitem *>>,false>>::_Rehash_for_1() {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  const auto _Newsize = _Oldsize + 1;
  _Forced_rehash(_Desired_grow_bucket_count(_Newsize));
}

// OFFSET: 0x006A3490
// FUNCTION: fn_06033
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<unsigned int const, EquipmentProperties::CEquipmentInfo>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

// OFFSET: 0x006A3520
// FUNCTION: fn_06034
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<unsigned int const, std::list<unsigned int, std::allocator<unsigned int>>>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

// OFFSET: 0x006A40C0
// FUNCTION: fn_06042
template <>
inline std::_Tree<std::_Tmap_traits<unsigned int, unsigned int, std::less<unsigned int>, std::allocator<std::pair<unsigned int const, unsigned int>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x006A4210
// FUNCTION: fn_06043
template <>
std::_Tree<std::_Tset_traits<unsigned __int64, std::less<unsigned __int64>, std::allocator<unsigned __int64>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x006B7EA0
// FUNCTION: fn_06219
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const unsigned int,EquipmentProperties::CEquipmentInfo>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

template <>
// OFFSET: 0x00696A30
// FUNCTION: fn_05746
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >::_Min(_Ptr->_Right);
  }

  return *this;
}

template <>
// OFFSET: 0x00696A90
// FUNCTION: fn_05747
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > > > > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > > > > >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > > > > >::_Min(_Ptr->_Right);
  }

  return *this;
}

template <>
// OFFSET: 0x006A6430
// FUNCTION: fn_06058
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,unsigned int> > >,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,unsigned int> > >,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,unsigned int> > >::_Min(_Ptr->_Right);
  }

  return *this;
}

// OFFSET: 0x0069D6B0
// FUNCTION: fn_05935
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentPropertyGroup> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentPropertyGroup>,void *> > >(std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentPropertyGroup>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentPropertyGroup>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x0069DFF0
// FUNCTION: fn_05955
template <>
template <>
inline void std::_List_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentInfo>,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentInfo>,void *> > >(std::allocator<std::_List_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentInfo>,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x0069E1C0
// FUNCTION: fn_05958
template <>
template <>
inline void std::_List_node<std::pair<int const ,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > > >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int const ,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > > >,void *> > >(std::allocator<std::_List_node<std::pair<int const ,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > > >,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x0069DF20
// FUNCTION: fn_05954
template <>
template <>
inline auto std::_Tree<std::_Tset_traits<unsigned __int64,std::less<unsigned __int64>,std::allocator<unsigned __int64>,0> >::_Find_lower_bound<unsigned __int64>(const unsigned __int64& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tset_traits<unsigned __int64,std::less<unsigned __int64>,std::allocator<unsigned __int64>,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x0069D620
// FUNCTION: fn_05934
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> > >(std::allocator<std::_Tree_node<std::pair<unsigned int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x0069E0A0
// FUNCTION: fn_05956
template <>
template <>
inline void std::_List_node<std::pair<unsigned int const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<unsigned int const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> > >(std::allocator<std::_List_node<std::pair<unsigned int const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x0069E2E0
// FUNCTION: fn_05960
template <>
template <>
inline void std::_List_node<std::pair<int const ,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > > >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<int const ,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > > >,void *> > >(std::allocator<std::_List_node<std::pair<int const ,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > > >,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

// OFFSET: 0x0069D820
// FUNCTION: fn_05938
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,EquipmentValueC,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentValueC> >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,EquipmentValueC,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentValueC> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069D970
// FUNCTION: fn_05941
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,EquipmentPropertyDefinition *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentPropertyDefinition *> >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,EquipmentPropertyDefinition *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentPropertyDefinition *> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069D9E0
// FUNCTION: fn_05942
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentCombiitem *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentCombiitem *> >,0> >::_Find_last<unsigned int>(const unsigned int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentCombiitem *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentCombiitem *> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DA50
// FUNCTION: fn_05943
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentExpansion *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentExpansion *> >,0> >::_Find_last<unsigned int>(const unsigned int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentExpansion *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentExpansion *> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DAC0
// FUNCTION: fn_05944
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,EquipmentProperties::CEquipmentWearable *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentProperties::CEquipmentWearable *> >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,EquipmentProperties::CEquipmentWearable *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentProperties::CEquipmentWearable *> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DB30
// FUNCTION: fn_05945
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentInfo,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentInfo> >,0> >::_Find_last<unsigned int>(const unsigned int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentInfo,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentInfo> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DCF0
// FUNCTION: fn_05949
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > > > >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > > > >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DD60
// FUNCTION: fn_05950
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,EquipmentEntryB,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentEntryB> >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,EquipmentEntryB,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentEntryB> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DDD0
// FUNCTION: fn_05951
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DE40
// FUNCTION: fn_05952
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > > > >,0> >::_Find_last<int>(const int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<int,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > > > >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DEB0
// FUNCTION: fn_05953
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<unsigned __int64,EquipmentPropertyDefinition *,std::_Uhash_compare<unsigned __int64,std::hash<unsigned __int64>,std::equal_to<unsigned __int64> >,std::allocator<std::pair<unsigned __int64 const ,EquipmentPropertyDefinition *> >,0> >::_Find_last<unsigned __int64>(const unsigned __int64& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<unsigned __int64,EquipmentPropertyDefinition *,std::_Uhash_compare<unsigned __int64,std::hash<unsigned __int64>,std::equal_to<unsigned __int64> >,std::allocator<std::pair<unsigned __int64 const ,EquipmentPropertyDefinition *> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069D900
// FUNCTION: fn_05940
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<unsigned int,float,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,float> >,0> >::_Find_last<unsigned int>(const unsigned int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<unsigned int,float,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,float> >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DBA0
// FUNCTION: fn_05946
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<unsigned int,std::list<unsigned int,std::allocator<unsigned int> >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::list<unsigned int,std::allocator<unsigned int> > > >,0> >::_Find_last<unsigned int>(const unsigned int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<unsigned int,std::list<unsigned int,std::allocator<unsigned int> >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::list<unsigned int,std::allocator<unsigned int> > > >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

// OFFSET: 0x0069DC10
// FUNCTION: fn_05947
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > >,0> >::_Find_last<unsigned int>(const unsigned int& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
// OFFSET: 0x006BC5A0
// FUNCTION: fn_06270
inline void std::_Hash<std::_Umap_traits<int,EquipmentValueC,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentValueC> >,0> >::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<std::_Umap_traits<int,EquipmentValueC,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentValueC> >,0>, key_type>) {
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
// OFFSET: 0x006BC660
// FUNCTION: fn_06271
inline void std::_Hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentCombiitem *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentCombiitem *> >,0> >::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentCombiitem *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentCombiitem *> >,0>, key_type>) {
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
// OFFSET: 0x006BC720
// FUNCTION: fn_06272
inline void std::_Hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentExpansion *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentExpansion *> >,0> >::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<std::_Umap_traits<unsigned int,EquipmentProperties::CEquipmentExpansion *,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentExpansion *> >,0>, key_type>) {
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
// OFFSET: 0x006BC7E0
// FUNCTION: fn_06273
inline void std::_Hash<std::_Umap_traits<int,EquipmentProperties::CEquipmentWearable *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentProperties::CEquipmentWearable *> >,0> >::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<std::_Umap_traits<int,EquipmentProperties::CEquipmentWearable *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentProperties::CEquipmentWearable *> >,0>, key_type>) {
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
template <>
// OFFSET: 0x0069E6A0
// FUNCTION: fn_05963
inline auto std::_Hash<std::_Umap_traits<int,EquipmentPropertyDefinition *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentPropertyDefinition *> >,0> >::_Try_emplace<int const &>(int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,EquipmentPropertyDefinition *,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentPropertyDefinition *> >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

template <>
template <>
// OFFSET: 0x0069ED10
// FUNCTION: fn_05966
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > > > >,0> >::_Try_emplace<int const &>(int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > > > > >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

template <>
template <>
// OFFSET: 0x0069EF00
// FUNCTION: fn_05967
inline auto std::_Hash<std::_Umap_traits<int,EquipmentEntryB,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentEntryB> >,0> >::_Try_emplace<int const &>(int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,EquipmentEntryB,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,EquipmentEntryB> >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

template <>
template <>
// OFFSET: 0x0069F0F0
// FUNCTION: fn_05968
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > >,0> >::_Try_emplace<int const &>(int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<int,EquipmentEntryB,EquipmentProperties::CEquipmentValueHash,std::equal_to<int>,std::allocator<std::pair<int const ,EquipmentEntryB> > > > >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

template <>
template <>
// OFFSET: 0x0069F2E0
// FUNCTION: fn_05969
inline auto std::_Hash<std::_Umap_traits<int,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > > > >,0> >::_Try_emplace<int const &>(int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > >,std::_Uhash_compare<int,EquipmentProperties::CEquipmentValueHash,std::equal_to<int> >,std::allocator<std::pair<int const ,std::unordered_map<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > > > > >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

template <>
template <>
// OFFSET: 0x0069E480
// FUNCTION: fn_05962
inline auto std::_Hash<std::_Umap_traits<unsigned int,float,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,float> >,0> >::_Try_emplace<unsigned int const &>(unsigned int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<unsigned int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<unsigned int,float,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,float> >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

template <>
template <>
// OFFSET: 0x0069E8C0
// FUNCTION: fn_05964
inline auto std::_Hash<std::_Umap_traits<unsigned int,std::list<unsigned int,std::allocator<unsigned int> >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::list<unsigned int,std::allocator<unsigned int> > > >,0> >::_Try_emplace<unsigned int const &>(unsigned int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<unsigned int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<unsigned int,std::list<unsigned int,std::allocator<unsigned int> >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::list<unsigned int,std::allocator<unsigned int> > > >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

template <>
template <>
// OFFSET: 0x0069EAF0
// FUNCTION: fn_05965
inline auto std::_Hash<std::_Umap_traits<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > >,0> >::_Try_emplace<unsigned int const &>(unsigned int const & _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<unsigned int const &>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<unsigned int,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > >,std::_Uhash_compare<unsigned int,std::hash<unsigned int>,std::equal_to<unsigned int> >,std::allocator<std::pair<unsigned int const ,std::unordered_map<unsigned int,float,std::hash<unsigned int>,std::equal_to<unsigned int>,std::allocator<std::pair<unsigned int const ,float> > > > >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}
