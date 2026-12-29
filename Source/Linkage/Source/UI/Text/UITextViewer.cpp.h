#pragma once

#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Text/UITextViewer.h"

extern template void std::vector<UIString*>::_Tidy() noexcept;
extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template std::string::basic_string(const std::string&);
extern template void std::list<ItemTagRecord>::push_back(const ItemTagRecord&);

