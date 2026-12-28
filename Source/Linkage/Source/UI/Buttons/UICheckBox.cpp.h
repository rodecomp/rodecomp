#pragma once

#include <string>

extern template std::basic_string<char>& std::basic_string<char>::operator=(std::basic_string<char>&&) noexcept;
