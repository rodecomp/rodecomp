#pragma once
#include <map>
struct ExtendedListLine;
template <>
// OFFSET: 0x0086F690
// FUNCTION: fn_49419
inline std::map<int, ExtendedListLine>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
struct IdListLine;
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,IdListLine,std::less<int>,std::allocator<std::pair<int const ,IdListLine> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr>;

#include "Client/Input/InputCharset.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Render/Renderer.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Replay/Replay.h"
#include "UI/Window/WindowPolicy.h"
#include "Render/Text/FontCache.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "Render/Text/TextContext.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Items/UIItemMoveInfo.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Lists/UIImgMenu.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Lists/UITreeView.h"
#include "UI/Buttons/UIStaticItem.h"
#include "Client/Session/Session.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Window/UIBasicCtrl.h"
#include "Utility/Text/FormatString.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Buttons/UIBitmapButton2.h"
#include "UI/Buttons/UISlotBmpButton.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Buttons/UITVBitmapButton.h"
#include "UI/Buttons/UITVTextButton.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxV2Wnd.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/SelectPackageItemBox/UIPackageBoxNameList.h"
#include "UI/Lists/UIListBoxEx.h"
#include "UI/Lists/UIListBoxID.h"
#include "UI/Lists/UIScrollBarVariants.h"
#include "UI/Lists/TableBox.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Text/UIString.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "Client/Input/Language.h"
#include "Utility/Text/GroupedInteger.h"
#include "Client/Input/Mouse.h"
#include "Contents/Items/ItemDescription.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Navigation/UIListBoxNavi.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/WindowBorder.h"
#include "Resource/Bitmap/SkinPalette.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "Resource/MSGSTRINGID.h"
#include <format>
#include "Contents/Skin/SkinMgr.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Login/UIDescriptRace.h"
#include "UI/Window/InputFocus.h"
#include "UI/Buttons/UINaviLinkButton.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Text/UIStaticText.h"
#include "Client/Mode/CLoginMode.h"
#include <fmt/core.h>
#include "Network/TextEncoding.h"
#include "UI/Gauges/UIPcGage.h"
#include "Contents/Items/ItemInfo.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Dialogs/UIRPImageWnd.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/TipOfTheDay.h"
#include "UI/Text/TextWrapping.h"
#include "Utility/Timestamp.h"
#include <vector>

extern template std::_Tree_node<std::pair<int const ,IdListLine>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,IdListLine> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,IdListLine>,void *> *>,std::_Tree_node<std::pair<int const ,IdListLine>,void *> * const) noexcept;
extern template std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ExtendedListLine> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> *>,std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> * const) noexcept;
extern template std::_List_node<UIWindow*, void*>* std::list<UIWindow*>::_Emplace<UIWindow* const&>(std::_List_node<UIWindow*, void*>* const, UIWindow* const&);
using IntIntTree = std::_Tree<std::_Tmap_traits<int, int, std::less<int>, std::allocator<std::pair<const int, int>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const int, int>, void*>*> IntIntTree::_Find_lower_bound<int>(const int&) const;
using IdListLineTree = std::_Tree<std::_Tmap_traits<int, IdListLine, std::less<int>, std::allocator<std::pair<const int, IdListLine>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const int, IdListLine>, void*>*> IdListLineTree::_Find_lower_bound<int>(const int&) const;
using ExtendedListLineTree =
  std::_Tree<std::_Tmap_traits<int, ExtendedListLine, std::less<int>, std::allocator<std::pair<const int, ExtendedListLine>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const int, ExtendedListLine>, void*>*>
ExtendedListLineTree::_Find_lower_bound<int>(const int&) const;
extern template UITextButton** std::allocator<UITextButton*>::allocate(const std::size_t);
extern template UIString** std::allocator<UIString*>::allocate(const std::size_t);
extern template std::string std::format<const std::string&>(const std::_Fmt_string<const std::string&>, const std::string&);
template __declspec(noinline) std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const int, int>, void*>*>
IntIntTree::_Find_lower_bound<int>(const int&) const;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const int, ExtendedListLine>, void*>*>
ExtendedListLineTree::_Find_lower_bound<int>(const int&) const;
template <>
template <>
// OFFSET: 0x0086B2B0
// FUNCTION: fn_11004
constexpr auto std::vector<UIBmpRadioBtnText,std::allocator<UIBmpRadioBtnText> >::_Emplace_reallocate<UIBmpRadioBtnText const &>(const pointer _Whereptr, UIBmpRadioBtnText const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIBmpRadioBtnText const &>(_Val));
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

#include "UI/Buttons/ButtonState.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Render/Renderer.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Replay/Replay.h"
#include "UI/Window/WindowPolicy.h"
#include "Render/Text/FontCache.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "Render/Text/TextContext.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Items/UIItemMoveInfo.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Lists/UIImgMenu.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Lists/UITreeView.h"
#include "UI/Buttons/UIStaticItem.h"
#include "Client/Session/Session.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Window/UIBasicCtrl.h"
#include "Utility/Text/FormatString.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Buttons/UIBitmapButton2.h"
#include "UI/Buttons/UISlotBmpButton.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Buttons/UITVBitmapButton.h"
#include "UI/Buttons/UITVTextButton.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxV2Wnd.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/SelectPackageItemBox/UIPackageBoxNameList.h"
#include "UI/Lists/UIListBoxEx.h"
#include "UI/Lists/UIListBoxID.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Lists/UIScrollBarVariants.h"
#include "UI/Lists/TableBox.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Text/UIString.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "Client/Input/Language.h"
#include "Utility/Text/GroupedInteger.h"
#include "Client/Input/Mouse.h"
#include "Contents/Items/ItemDescription.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Navigation/UIListBoxNavi.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/WindowBorder.h"
#include "Resource/Bitmap/SkinPalette.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "Resource/MSGSTRINGID.h"
#include "UI/Login/UIDescriptRace.h"
#include "UI/Window/InputFocus.h"
#include "UI/Buttons/UINaviLinkButton.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CLoginMode.h"
#include <fmt/core.h>
#include <format>
#include "Network/TextEncoding.h"
#include "UI/Gauges/UIPcGage.h"
#include "Contents/Items/ItemInfo.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Dialogs/UIRPImageWnd.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/TipOfTheDay.h"
#include "UI/Text/TextWrapping.h"
#include "Utility/Timestamp.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CLoginMode.h"

template <>
// OFFSET: 0x009B52A0
// FUNCTION: fn_13841
constexpr auto std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::at(const size_type _Pos) const -> const_reference {
  auto& _My_data = _Mypair._Myval2;
  if (static_cast<size_type>(_My_data._Mylast - _My_data._Myfirst) <= _Pos) {
    _Xrange();
  }

  return _My_data._Myfirst[_Pos];
}

template <>
template <>
// OFFSET: 0x0086BBB0
// FUNCTION: fn_11010
inline auto std::_Tree<std::_Tmap_traits<int,IdListLine,std::less<int>,std::allocator<std::pair<int const ,IdListLine> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,IdListLine,std::less<int>,std::allocator<std::pair<int const ,IdListLine> >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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

// OFFSET: 0x006720C0
// FUNCTION: fn_05359
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,IdListLine> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<int const ,IdListLine>,void *> >>(std::allocator<std::_Tree_node<std::pair<int const ,IdListLine>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<int const ,IdListLine>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x0089F240
// FUNCTION: fn_11611
constexpr void std::vector<UIString*>::_Tidy() noexcept {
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
#include "UI/Lists/UIListBox.h"
#include <algorithm>
#include "UI/Items/UISwapEquipmentWnd.h"
#include "Script/LuaScript.h"

#include "Network/Packets/NoticeEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Messenger/ClientMessenger.h"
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
#include "Client/Mode/ModeDragState.h"
#include "Contents/Messenger/EquipmentProperties.h"
extern template std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > > > >::~_Hash_vec();
extern template std::_Tree_node<
  std::pair<
    unsigned int const, std::map<
                          unsigned int, EquipmentProperties::CEquipmentProperties*, std::less<unsigned int>,
                          std::allocator<std::pair<unsigned int const, EquipmentProperties::CEquipmentProperties*>>>>,
  void*>*
std::_Tree_val<std::_Tree_simple_types<std::pair<
  unsigned int const, std::map<
                        unsigned int, EquipmentProperties::CEquipmentProperties*, std::less<unsigned int>,
                        std::allocator<std::pair<unsigned int const, EquipmentProperties::CEquipmentProperties*>>>>>>::
  _Insert_node(
    std::_Tree_id<std::_Tree_node<
      std::pair<
        unsigned int const, std::map<
                              unsigned int, EquipmentProperties::CEquipmentProperties*, std::less<unsigned int>,
                              std::allocator<std::pair<unsigned int const, EquipmentProperties::CEquipmentProperties*>>>>,
      void*>*>,
    std::_Tree_node<
      std::pair<
        unsigned int const, std::map<
                              unsigned int, EquipmentProperties::CEquipmentProperties*, std::less<unsigned int>,
                              std::allocator<std::pair<unsigned int const, EquipmentProperties::CEquipmentProperties*>>>>,
      void*>* const
  ) noexcept;
extern template std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> *>,std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> * const) noexcept;

extern template int std::_Traits_compare<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
using SessionShopTree = std::_Tree<std::_Tmap_traits<int, SessionShop, std::less<int>, std::allocator<std::pair<const int, SessionShop>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const int, SessionShop>, void*>*> SessionShopTree::_Find_lower_bound<int>(const int&) const;
extern template void std::list<CSkillInfo>::clear() noexcept;
using NameToIdTree = std::_Tree<std::_Tmap_traits<std::string, int, std::less<std::string>, std::allocator<std::pair<const std::string, int>>, false>>;
template std::_Tree_find_result<std::_Tree_node<std::pair<const std::string, int>, void*>*>
NameToIdTree::_Find_lower_bound<std::string>(const std::string&) const;
template int std::_Traits_compare<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template std::unordered_map<int, EquipmentValueC>::unordered_map();
template std::unordered_map<int, int>::unordered_map();
template std::unordered_map<unsigned int, int>::unordered_map();
template std::unordered_map<int, int>::~unordered_map();
template std::set<unsigned int>::_Mybase::~_Tree() noexcept;
template std::map<int, int>::_Mybase::~_Tree() noexcept;
template void std::_Tree_val<std::_Tree_simple_types<unsigned int>>::_Erase_head(std::allocator<std::_Tree_node<unsigned int, void*>>&) noexcept;
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, int>>>::_Erase_head<std::allocator<std::_Tree_node<std::pair<const int, int>, void*>>>(std::allocator<std::_Tree_node<std::pair<const int, int>, void*>>& _Al) noexcept {
  this->_Orphan_all();
  _Erase_tree(_Al, _Myhead->_Parent);
  std::allocator<std::_Tree_node<std::pair<const int, int>, void*>>::value_type::_Freenode0(_Al, _Myhead);
}
extern template void std::_Tree_val<std::_Tree_simple_types<std::pair<const std::uint64_t, EquipmentPropertyDefinition*>>>::_Erase_head(std::allocator<std::_Tree_node<std::pair<const std::uint64_t, EquipmentPropertyDefinition*>, void*>>&) noexcept;
template std::set<unsigned int>::~set() noexcept;
template std::map<int, int>::~map() noexcept;
template std::string fmt::format<const char*&, int&>(fmt::format_string<const char*&, int&>, const char*&, int&);
template std::string fmt::format<int&, const char*&>(fmt::format_string<int&, const char*&>, int&, const char*&);
template std::wstring fmt::vformat<wchar_t>(fmt::basic_string_view<wchar_t>, fmt::basic_format_args<fmt::buffer_context<wchar_t>>);
template std::wstring fmt::format<std::wstring, std::wstring>(fmt::wformat_string<std::wstring, std::wstring>, std::wstring&&, std::wstring&&);
template std::_Hash<std::_Umap_traits<int, int, std::_Uhash_compare<int, EquipmentProperties::CEquipmentValueHash, std::equal_to<int>>, std::allocator<std::pair<const int, int>>, false>>::~_Hash();
template void std::_Hash<std::_Umap_traits<std::string, std::string, std::_Uhash_compare<std::string, std::hash<std::string>, std::equal_to<std::string>>, std::allocator<std::pair<const std::string, std::string>>, false>>::clear() noexcept;
template std::_Hash_find_last_result<std::_List_node<std::pair<const int, int>, void*>*> std::_Hash<std::_Umap_traits<int, int, std::_Uhash_compare<int, EquipmentProperties::CEquipmentValueHash, std::equal_to<int>>, std::allocator<std::pair<const int, int>>, false>>::_Find_last<int>(const int&, const std::size_t) const;
template void std::_Tree<std::_Tset_traits<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>, true>>::clear() noexcept;
template std::string fmt::format<int, const char*&>(fmt::format_string<int, const char*&>, int&&, const char*&);
template std::string fmt::format<int, const char*&, std::string&>(fmt::format_string<int, const char*&, std::string&>, int&&, const char*&, std::string&);
template std::string fmt::format<const char*&, int>(fmt::format_string<const char*&, int>, const char*&, int&&);
template std::string fmt::format<unsigned int&, int>(fmt::format_string<unsigned int&, int>, unsigned int&, int&&);
// OFFSET: 0x006962D0
// FUNCTION: fn_47477
template <>
inline std::_Tree_head_scoped_ptr<std::allocator<std::_Tree_node<std::pair<const int, int>, void*>>, std::_Tree_val<std::_Tree_simple_types<std::pair<const int, int>>>>::~_Tree_head_scoped_ptr() {
  if (this->_Mycont) {
    this->_Mycont->_Erase_head(this->_Al);
  }
}

using EquipmentDefinitionPair = std::pair<const std::uint64_t, EquipmentPropertyDefinition*>;
using EquipmentDefinitionGuard = std::_Tree_head_scoped_ptr<std::allocator<std::_Tree_node<EquipmentDefinitionPair, void*>>,
    std::_Tree_val<std::_Tree_simple_types<EquipmentDefinitionPair>>>;

template <>
// OFFSET: 0x006A4290
// FUNCTION: fn_49223
inline EquipmentDefinitionGuard::~_Tree_head_scoped_ptr() {
  if (this->_Mycont) {
    this->_Mycont->_Erase_head(this->_Al);
  }
}

template EquipmentDefinitionGuard::~_Tree_head_scoped_ptr();
template std::map<unsigned int, EquipmentProperties::CEquipmentProperties*>::_Mybase::~_Tree() noexcept;

// OFFSET: 0x0068AFA0
// FUNCTION: fn_49224
template std::map<unsigned int, EquipmentProperties::CEquipmentProperties*>::~map() noexcept;

template <>
// OFFSET: 0x00689A90
// FUNCTION: fn_05595
constexpr void std::fill<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>*, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>>(std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>* const _First, std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>* const _Last, const std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>& _Val) {
  std::_Adl_verify_range(_First, _Last);
  auto _UFirst = std::_Get_unwrapped(_First);
  const auto _ULast = std::_Get_unwrapped(_Last);
  for (; _UFirst != _ULast; ++_UFirst) {
    *_UFirst = _Val;
  }
}

template <>
// OFFSET: 0x0068D280
// FUNCTION: fn_05644
inline void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const std::basic_string<char,std::char_traits<char>,std::allocator<char>>,std::basic_string<char,std::char_traits<char>,std::allocator<char>>>>>>>>::_Assign_grow(const size_type _Cells, const value_type _Val) {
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

// OFFSET: 0x0069BAB0
// FUNCTION: fn_05806
template <>
inline std::_Tree<std::_Tmap_traits<std::uint64_t, EquipmentPropertyDefinition *, std::less<std::uint64_t>, std::allocator<std::pair<std::uint64_t const, EquipmentPropertyDefinition *>>, 0>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x006897F0
// FUNCTION: fn_05590
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, std::map<unsigned int, EquipmentProperties::CEquipmentProperties*>>>>::_Erase_tree(std::allocator<std::_Tree_node<std::pair<const unsigned int, std::map<unsigned int, EquipmentProperties::CEquipmentProperties*>>, void*>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::remove_reference_t<decltype(_Al)>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00689980
// FUNCTION: fn_05593
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Find_last<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >(const std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, std::_Umap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::_Uhash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::hash<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::equal_to<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> ::_Kfn(_Where->_Myval))) {
      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template <>
template <>
// OFFSET: 0x00689480
// FUNCTION: fn_05586
constexpr auto std::vector<EquipmentProperties::CEquipmentAttachable,std::allocator<EquipmentProperties::CEquipmentAttachable> >::_Emplace_reallocate<EquipmentProperties::CEquipmentAttachable const &>(const pointer _Whereptr, EquipmentProperties::CEquipmentAttachable const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<EquipmentProperties::CEquipmentAttachable const &>(_Val));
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

template <>
// OFFSET: 0x0069B480
// FUNCTION: fn_05795
constexpr __declspec(allocator) std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *>* std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0069B4E0
// FUNCTION: fn_05796
constexpr __declspec(allocator) std::_Tree_node<std::pair<unsigned int const ,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > > >,void *>* std::allocator<std::_Tree_node<std::pair<unsigned int const ,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > > >,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<unsigned int const ,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > > >,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
template <>
// OFFSET: 0x00689780
// FUNCTION: fn_05589
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> >>(std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
template <>
// OFFSET: 0x00689A10
// FUNCTION: fn_05594
inline void std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *>::_Free_non_head<std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> >>(std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> >& _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
// OFFSET: 0x0069A9F0
// FUNCTION: fn_05785
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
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
// OFFSET: 0x006967A0
// FUNCTION: fn_05743
inline auto std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00696880
// FUNCTION: fn_05744
inline auto std::map<unsigned int,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,std::map<unsigned int,EquipmentProperties::CEquipmentProperties *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > > > > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x0069A730
// FUNCTION: fn_05784
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,int> > >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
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
template <>
// OFFSET: 0x00764130
// FUNCTION: fn_08087
inline auto std::_Tree<std::_Tmap_traits<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > >,0> >::_Find_lower_bound<int>(int const& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::pair<int,int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<int,int> > >,0>::_Kfn(_Trynode->_Myval), _Keyval)) {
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
template <>
// OFFSET: 0x00689690
// FUNCTION: fn_05587
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *> > >::_Erase_head<std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> >>(std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> >& _Al) noexcept {
  this->_Orphan_all();
  _Erase_tree(_Al, _Myhead->_Parent);
  std::allocator<std::_Tree_node<std::pair<unsigned int const ,EquipmentProperties::CEquipmentProperties *>,void *> >::value_type::_Freenode0(_Al, _Myhead);
}

template <>
template <>
// OFFSET: 0x0068DB00
// FUNCTION: fn_05657
inline auto std::_Tree<std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<int const ,int> >,0> >::_Copy_nodes<std::_Tree<std::_Tmap_traits<int,int,std::less<int>,std::allocator<std::pair<int const ,int> >,0> >::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, _Copy_tag _Movefl) -> _Nodeptr {
  const auto _Scary = _Get_scary();
  _Nodeptr _Newroot = _Scary->_Myhead;

  if (!_Rootnode->_Isnil) {
    std::bool_constant<std::is_same_v<key_type, value_type>> _Is_set;
    _Nodeptr _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, _Is_set);
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil) {
      _Newroot = _Pnode;
    }

    try {
      _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
      _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    } catch (...) {
      _Scary->_Erase_tree_and_orphan(_Getal(), _Newroot);
      throw;
    }
  }

  return _Newroot;
}

template <>
template <>
// OFFSET: 0x0069B980
// FUNCTION: fn_05804
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,EquipmentPropertyDefinition *> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,EquipmentPropertyDefinition *>,void *> >>(std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,EquipmentPropertyDefinition *>,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,EquipmentPropertyDefinition *>,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x0068DC10
// FUNCTION: fn_05658
template <>
template <>
inline auto std::_Tree<std::_Tset_traits<unsigned int,std::less<unsigned int>,std::allocator<unsigned int>,0> >::_Copy_nodes<std::_Tree<std::_Tset_traits<unsigned int,std::less<unsigned int>,std::allocator<unsigned int>,0> >::_Copy_tag>(_Nodeptr _Rootnode, _Nodeptr _Wherenode, std::_Tree<std::_Tset_traits<unsigned int,std::less<unsigned int>,std::allocator<unsigned int>,0> >::_Copy_tag _Movefl) -> _Nodeptr {
  const auto _Scary = _Get_scary();
  _Nodeptr _Newroot = _Scary->_Myhead;

  if (!_Rootnode->_Isnil) {
    std::bool_constant<std::is_same_v<key_type, value_type>> _Is_set;
    _Nodeptr _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, _Is_set);
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil) {
      _Newroot = _Pnode;
    }

    _TRY_BEGIN
    _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
    _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    _CATCH_ALL
    _Scary->_Erase_tree_and_orphan(_Getal(), _Newroot);
    _RERAISE;
    _CATCH_END
  }

  return _Newroot;
}

// OFFSET: 0x0068DA70
// FUNCTION: fn_05655
template <>
template <>
constexpr std::pair<
  unsigned int const, std::map<
                        unsigned int, EquipmentProperties::CEquipmentProperties*, std::less<unsigned int>,
                        std::allocator<std::pair<unsigned int const, EquipmentProperties::CEquipmentProperties*>>>>::
  pair(std::piecewise_construct_t, std::tuple<unsigned int const&> _Val1, std::tuple<> _Val2)
    : pair(_Val1, _Val2, std::index_sequence_for<unsigned int const &>{}, std::index_sequence_for<>{}) {}

#include <map>

struct ExtendedListLine;


#include <cstddef>
#include <string>
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindow.h"
#include <cstdio>


class UIString;
struct ExtendedListLine;
template <>
template <>
constexpr auto std::vector<UIString *,std::allocator<UIString *> >::_Emplace_reallocate<UIString * const &>(const pointer _Whereptr, UIString * const & _Val) -> pointer;
template <>
constexpr __declspec(allocator) UIString ** std::allocator<UIString *>::allocate(const size_t _Count);
template <>
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> >::allocate(const size_t _Count);

#include "UI/Lists/UIComboBoxWnd.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include <timeapi.h>


#include "Contents/Sprites/SpriteLayerOrder.h"


template <>
// OFFSET: 0x00872230
// FUNCTION: fn_11115
inline ExtendedListLine & std::map<int,ExtendedListLine,std::less<int>,std::allocator<std::pair<int const ,ExtendedListLine> > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

extern template std::size_t std::_Traits_find<std::char_traits<char>>(const char* const, const std::size_t, const std::size_t, const char* const, const std::size_t) noexcept;

#include "Contents/Sprites/SpriteLayerOrder.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include <timeapi.h>

template <>
template <>
// OFFSET: 0x0086B8F0
// FUNCTION: fn_11008
constexpr auto std::vector<std::vector<UIString *,std::allocator<UIString *> >,std::allocator<std::vector<UIString *,std::allocator<UIString *> > > >::_Emplace_reallocate<std::vector<UIString *,std::allocator<UIString *> > >(const pointer _Whereptr, std::vector<UIString *,std::allocator<UIString *> >&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<std::vector<UIString *,std::allocator<UIString *> >>(_Val0));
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

template <>
template <>
// OFFSET: 0x0086B640
// FUNCTION: fn_11006
constexpr auto std::vector<UIString *,std::allocator<UIString *> >::_Emplace_reallocate<UIString * const &>(const pointer _Whereptr, UIString * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIString * const &>(_Val));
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

template <>
// OFFSET: 0x0089F3E0
// FUNCTION: fn_11618
constexpr __declspec(allocator) UIString ** std::allocator<UIString *>::allocate(const size_t _Count) {
  return static_cast<UIString **>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

template <>
// OFFSET: 0x0089F560
// FUNCTION: fn_11622
constexpr __declspec(allocator) std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *>* std::allocator<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}
