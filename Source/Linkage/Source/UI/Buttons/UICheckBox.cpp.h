#pragma once

#include <string>

template __declspec(noinline) std::basic_string<char>& std::basic_string<char>::operator=(std::basic_string<char>&&) noexcept;
