#pragma once

#include <string>

extern template std::string::basic_string(const std::string&);
template __declspec(noinline) std::string& std::string::assign(const std::string&);
