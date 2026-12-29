#pragma once

#include <string>
#include "UI/Buttons/UITextButton.h"
#include "Resource/Json/JsonCppLoader.h"

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
template std::string::size_type
std::string::find(const std::string&, std::string::size_type) const noexcept;
