#ifndef RAGNAROK_SOURCE_UTILITY_COMPRESSION_H
#define RAGNAROK_SOURCE_UTILITY_COMPRESSION_H

#include <cstdint>
#include <span>
#include <vector>

namespace utility {

  int CompressLz4(std::span<const std::uint8_t> input, std::vector<std::uint8_t>& output);
  int CompressLz4(std::span<const std::uint8_t> input, void* output, std::uint32_t outputSize);
  int CompressZlib(std::span<const std::uint8_t> input, std::vector<std::uint8_t>& output);
  int CompressZlib(std::span<const std::uint8_t> input, std::span<std::uint8_t> output);
  int DecompressLz4(std::span<const std::uint8_t> input, void* output, std::uint32_t outputSize);
  int DecompressZlib(std::span<const std::uint8_t> input, std::span<std::uint8_t> output);

}

#endif
