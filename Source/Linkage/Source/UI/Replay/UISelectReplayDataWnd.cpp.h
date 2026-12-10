#pragma once

#include <string>

template __declspec(noinline) char* std::allocator<char>::allocate(const std::size_t);
