#pragma once

#include <list>

template <>
// OFFSET: 0x006573A0
// FUNCTION: fn_49397
inline std::list<unsigned long>::~list() noexcept {
  this->_Tidy();
}

#include <vector>
extern template std::vector<unsigned int>::vector(const std::vector<unsigned int>&);
extern template void std::vector<unsigned int>::_Change_array(unsigned int* const, const std::size_t, const std::size_t);

#include "Contents/Items/EnchantMgr.h"
#include "Contents/Items/NeoPackageItemMgr.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Contents/Skills/ClientSkills.h"
#include <regex>

using ThreadIdIterator = std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<DWORD>>, std::_Iterator_base0>;
template <>
bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;

template NEO_PACKAGEITEM::CNeoPackageItemMgr* Singleton<NEO_PACKAGEITEM::CNeoPackageItemMgr>::GetInstance();
template NEO_PACKAGEITEM::CPaidPackageItemMgr* Singleton<NEO_PACKAGEITEM::CPaidPackageItemMgr>::GetInstance();
extern template CSelectPackageItemMgr* Singleton<CSelectPackageItemMgr>::GetInstance();
extern template CEnchantMgr* Singleton<CEnchantMgr>::GetInstance();

// OFFSET: 0x004F83E0
// FUNCTION: fn_52558
template bool std::_Matcher<std::string::const_iterator, char, std::regex_traits<char>, std::string::const_iterator>::_Match_pat(std::_Node_base*);

// OFFSET: 0x005AFE80
// FUNCTION: fn_52509
template std::function<CEfstAction*()>::~function() noexcept;

// OFFSET: 0x005AFEE0
// FUNCTION: fn_52504
template std::function<CSkillAction*()>::~function() noexcept;

// OFFSET: 0x005AFF40
// FUNCTION: fn_52516
template std::function<CSkillObjectAction*()>::~function() noexcept;
