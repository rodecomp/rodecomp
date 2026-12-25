#ifndef RAGNAROK_SOURCE_UTILITY_CIPHER_XORBYTES_H
#define RAGNAROK_SOURCE_UTILITY_CIPHER_XORBYTES_H

#include <cstdint>

namespace utility {

  void XorBytes(char* bytes, std::uint64_t length, std::uint64_t key);

}

#endif
