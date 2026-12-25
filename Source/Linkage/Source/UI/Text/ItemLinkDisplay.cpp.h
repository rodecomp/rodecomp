#pragma once

#include <cstddef>
#include <string>

template __forceinline std::string& std::string::operator=(std::string&&) noexcept;
