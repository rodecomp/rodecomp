#pragma once

#include "UI/Chat/UINewChatWnd.h"

template std::string::basic_string(const std::string&);
template std::string& std::string::operator=(const std::string&);
template std::string& std::string::operator=(std::string&&) noexcept;
template std::string::size_type std::string::find(const std::string&, std::string::size_type) const noexcept;
