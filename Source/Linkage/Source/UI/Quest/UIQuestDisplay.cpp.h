#pragma once

#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "Contents/Quest/RenewQuestMgr.h"

template
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned long, RenewQuestOngoingInfo>>>, std::_Iterator_base0>&
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned long, RenewQuestOngoingInfo>>>, std::_Iterator_base0>::operator++() noexcept;
#include "UI/Quest/UIRenewQuestUI.h"
#include "UI/Buttons/UIRadioButton.h"
template <> bool CUIListBoxEx<RenewQuestUI::CUIQuestItem, unsigned long>::SelectIndex(int);
