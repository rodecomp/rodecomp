#include "Archive/GPakEx.h"

#include <emmintrin.h>

// OFFSET: 0x00642A70
// FUNCTION: fn_04824
GPakEx::CipherModeBase::~CipherModeBase() {
}

// OFFSET: 0x00642A60
// FUNCTION: fn_04823
GPakEx::BlockCipher::~BlockCipher() {
}

// OFFSET: 0x006434B0
// FUNCTION: fn_04838
void GPakEx::XorBuffers(std::uint8_t* output, const std::uint8_t* input, const std::uint8_t* mask, unsigned int length) {
  while (length >= 16) {
    _mm_storeu_si128(
      reinterpret_cast<__m128i*>(output),
      _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(input)), _mm_loadu_si128(reinterpret_cast<const __m128i*>(mask)))
    );
    output += 16;
    input += 16;
    mask += 16;
    length -= 16;
  }
  for (unsigned int i = 0; i < length; ++i) {
    output[i] = input[i] ^ mask[i];
  }
}

