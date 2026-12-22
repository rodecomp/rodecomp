#include "Utility/Compression.h"
#include "Utility/Lz4.h"

#include <zlib.h>

namespace utility {

  // OFFSET: 0x0057C700
  // FUNCTION: fn_52094
  int CompressLz4(std::span<const std::uint8_t> input, std::vector<std::uint8_t>& output) {
    const int bound = LZ4_compressBound(static_cast<int>(input.size()));
    if (bound == 0) {
      return -1;
    }

    output.resize(bound);
    const int length = LZ4_compress_default(
      reinterpret_cast<const char*>(input.data()),
      reinterpret_cast<char*>(output.data()),
      static_cast<int>(input.size()),
      static_cast<int>(output.size())
    );
    if (length == 0) {
      return -1;
    }

    output.resize(length);
    return length;
  }

  // OFFSET: 0x0057C760
  // FUNCTION: fn_52300
  int CompressLz4(std::span<const std::uint8_t> input, void* output, std::uint32_t outputSize) {
    const std::uint32_t bound = LZ4_compressBound(static_cast<int>(input.size()));
    if (bound == 0 || outputSize < bound) {
      return -1;
    }

    const int result = LZ4_compress_default(
      reinterpret_cast<const char*>(input.data()), static_cast<char*>(output), static_cast<int>(input.size()), static_cast<int>(outputSize)
    );
    if (result == 0) {
      return -1;
    }

    return result;
  }

  // OFFSET: 0x0057C7A0
  // FUNCTION: fn_52085
  int CompressZlib(std::span<const std::uint8_t> input, std::vector<std::uint8_t>& output) {
    uLongf length = compressBound(input.size());
    output.resize(length);
    if (compress(output.data(), &length, input.data(), input.size()) != Z_OK) {
      return -1;
    }

    output.resize(length);
    return static_cast<int>(length);
  }

  // OFFSET: 0x0057C830
  // FUNCTION: fn_52089
  int CompressZlib(std::span<const std::uint8_t> input, std::span<std::uint8_t> output) {
    uLongf length = compressBound(input.size());
    if (output.size() < length || compress(output.data(), &length, input.data(), input.size()) != Z_OK) {
      return -1;
    }

    return static_cast<int>(length);
  }

  // OFFSET: 0x0057C870
  // FUNCTION: fn_02605
  int DecompressLz4(std::span<const std::uint8_t> input, void* output, std::uint32_t outputSize) {
    const int result = LZ4_decompress_safe(
      reinterpret_cast<const char*>(input.data()), static_cast<char*>(output), static_cast<int>(input.size()), static_cast<int>(outputSize)
    );
    return result < 0 ? -1 : result;
  }

  // OFFSET: 0x0057C8A0
  // FUNCTION: fn_46730
  int DecompressZlib(std::span<const std::uint8_t> input, std::span<std::uint8_t> output) {
    uLongf length = output.size();
    const int result = uncompress(output.data(), &length, input.data(), input.size());
    return result != Z_OK ? -1 : static_cast<int>(length);
  }

}
