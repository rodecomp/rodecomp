#pragma once

#include <string>

extern template std::string::basic_string(const std::string&);

template __forceinline void std::basic_string<char>::_Tidy_deallocate() noexcept;
