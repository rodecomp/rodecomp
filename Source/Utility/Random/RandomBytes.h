#ifndef RAGNAROK_SOURCE_UTILITY_RANDOM_RANDOMBYTES_H
#define RAGNAROK_SOURCE_UTILITY_RANDOM_RANDOMBYTES_H

#include <cstdint>
#include <span>
#include <vector>

namespace utility {

  void FillRandomBytes(std::span<std::uint8_t> bytes, unsigned int seed);
  void ShuffleValues(std::vector<std::uint8_t>::iterator first, std::vector<std::uint8_t>::iterator last, unsigned int seed);
  void ShuffleValues(std::vector<unsigned int>::iterator first, std::vector<unsigned int>::iterator last, unsigned int seed);

}

void DeriveAuxiliaryKey(std::span<const std::uint8_t, 16> digest, std::uint8_t* key);
void GenerateLoginDigest(std::span<std::uint8_t, 16> digest, std::span<const std::uint8_t> data);
void ComputeLoginDigest(std::span<std::uint8_t, 16> digest, std::span<const char> data);

#endif
