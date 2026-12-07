#pragma once

#include <string>
#include <vector>

template __declspec(noinline) void std::vector<std::string>::resize(const std::vector<std::string>::size_type);
template std::string std::operator+(std::string&&, std::string&&);
