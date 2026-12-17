#pragma once

#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/Lists/UIChatHisBox.h"

template __declspec(noinline) void std::vector<UIItemTagButton*>::_Tidy() noexcept;
template __declspec(noinline) void std::vector<UINaviLinkButton*>::_Tidy() noexcept;
template __declspec(noinline) std::list<std::vector<UIItemTagButton*>>::~list() noexcept;
template __declspec(noinline) std::list<std::vector<UINaviLinkButton*>>::~list() noexcept;


template <>
// OFFSET: 0x0086FA10
// FUNCTION: fn_11090
inline std::list<std::vector<UINaviLinkButton *,std::allocator<UINaviLinkButton *> >,std::allocator<std::vector<UINaviLinkButton *,std::allocator<UINaviLinkButton *> > > >::~list() noexcept {
  this->_Tidy();
}
