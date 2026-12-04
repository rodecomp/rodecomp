#pragma once

#include <string>
#include <utility>
#include <vector>

extern template void std::vector<std::pair<unsigned int, unsigned int>>::_Tidy() noexcept;
extern template void std::vector<std::string>::_Tidy() noexcept;
