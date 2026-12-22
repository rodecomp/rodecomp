#pragma once
#include "Archive/GPak.h"

#include <random>

template std::mt19937::mersenne_twister_engine(std::mt19937::result_type);
extern template void std::generate<std::_Array_iterator<unsigned char, 5>, std::reference_wrapper<PakUniformRandom>>(
    std::_Array_iterator<unsigned char, 5>, std::_Array_iterator<unsigned char, 5>, std::reference_wrapper<PakUniformRandom>);
