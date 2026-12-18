#pragma once

#include <vector>
template __declspec(noinline) void std::vector<char>::_Change_array(char* const, const std::size_t, const std::size_t);
template __declspec(noinline) int* std::allocator<int>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<int>::_Change_array(int* const, const std::size_t, const std::size_t);

extern template std::vector<int>::vector(const std::vector<int>&);
extern template std::vector<const char*>::vector(const std::vector<const char*>&);
