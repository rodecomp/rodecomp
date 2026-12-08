#pragma once

#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Quest/UIRenewQuestUI.h"
#include "UI/Window/UIEnums.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Client/Replay/Replay.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/TextEncoding.h"
#include "Render/Renderer.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIRadioButton.h"
#include "UI/Edit/UIEditBoxEx.h"
#include "UI/Quest/UIOngoingQuestInfo.h"
#include "UI/Quest/UIRecommendedQuestInfo.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Utility/Cipher/CryptName.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include "Utility/Cipher/Obfuscate.h"

#include <functional>

template <>
// OFFSET: 0x00A59F30
// FUNCTION: fn_16370
inline std::function<void __cdecl(RenewQuestUI::CUIQuestItem *,unsigned long const &)> & std::function<void __cdecl(RenewQuestUI::CUIQuestItem *,unsigned long const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

using RenewQuestOngoingTree = std::_Tree<std::_Tmap_traits<
  unsigned int, RenewQuestOngoingInfo, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, RenewQuestOngoingInfo>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const unsigned int, RenewQuestOngoingInfo>, void*>*>
RenewQuestOngoingTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
using RenewQuestRecommendedTree = std::_Tree<std::_Tmap_traits<
  unsigned int, RenewQuestRecommendedInfo, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, RenewQuestRecommendedInfo>>, false>>;
extern template std::_Tree_find_result<std::_Tree_node<std::pair<const unsigned int, RenewQuestRecommendedInfo>, void*>*>
RenewQuestRecommendedTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
extern template std::function<void()>& std::function<void()>::operator=(const std::function<void()>&);
template void CUIListBoxEx<RenewQuestUI::CUIQuestItem, unsigned long>::ClearData();

template const char* EncryptedName<6, 0xE33F2FF779878559ULL>::Text();
template const char* EncryptedName<6, 0xB7AFBD2FD9FD7501ULL>::Text();
template __declspec(noinline) const char* EncryptedName<6, 0x114901C7E37F6D49ULL>::Text();
template const char* EncryptedName<6, 0x1767DDE18D779D8BULL>::Text();
template const char* EncryptedName<44, 0xB3E307A5F753D5E3ULL>::Text();
template const char* EncryptedName<44, 0xA597A7E7492B39D5ULL>::Text();
template const char* EncryptedName<45, 0xD5A78DB38D8DAFABULL>::Text();
template const char* EncryptedName<45, 0xFFABE3D5D1BBEF73ULL>::Text();
template __declspec(noinline) const char* EncryptedName<45, 0xF15F8785CDE369BFULL>::Text();
template const char* EncryptedName<45, 0x192D654D29337BE5ULL>::Text();
template const char* EncryptedName<45, 0x0399459DAF454F0FULL>::Text();
template const char* EncryptedName<45, 0x79E915E9AF6F55DDULL>::Text();
template const char* EncryptedName<46, 0x271B45771F83DD9FULL>::Text();
template const char* EncryptedName<46, 0x792FFD1325418FB5ULL>::Text();
template const char* EncryptedName<47, 0xC5B1BBCD9BC9C997ULL>::Text();
template const char* EncryptedName<47, 0xC1BB8111EDD183E1ULL>::Text();
template const char* EncryptedName<47, 0x8783C33941E15117ULL>::Text();
template const char* EncryptedName<47, 0x01CB4F1DF9D3F931ULL>::Text();
template const char* EncryptedName<47, 0x49D33529F1556333ULL>::Text();
template __declspec(noinline) const char* EncryptedName<47, 0x0B23D10F2F49D72BULL>::Text();
template const char* EncryptedName<47, 0x0B8745519B1F95D7ULL>::Text();
template __declspec(noinline) const char* EncryptedName<48, 0x136F2F9915D1DBCFULL>::Text();
template __declspec(noinline) const char* EncryptedName<48, 0x674D9F3975573D41ULL>::Text();
template __declspec(noinline) const char* EncryptedName<48, 0x6BDF334F2BFDAD51ULL>::Text();
template const char* EncryptedName<49, 0x659975C121557D3DULL>::Text();
template const char* EncryptedName<50, 0x85E1F5A7A5755B7FULL>::Text();
template const char* EncryptedName<51, 0xAD6153019F93A527ULL>::Text();
template const char* EncryptedName<52, 0xBFF5C517A1A77F59ULL>::Text();

// OFFSET: 0x00A59EA0
// FUNCTION: fn_16369
template <>
constexpr std::vector<RenewQuestUI::CUIQuestItem *, std::allocator<RenewQuestUI::CUIQuestItem *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A65C70
// FUNCTION: fn_16600
template <>
constexpr std::vector<RenewQuestUI::CUIQuestList *, std::allocator<RenewQuestUI::CUIQuestList *>>::~vector() noexcept {
  this->_Tidy();
}
