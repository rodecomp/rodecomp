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


// OFFSET: 0x00642C80
// FUNCTION: fn_04828
unsigned int GPakEx::CipherModeBase::CiphertextLength(unsigned int length, bool pad) const {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  if (length == 0) {
    return pad ? blockSize : 0;
  }
  if (pad) {
    const unsigned int& padding = blockSize - length % blockSize;
    __assume(padding != 0);
    return length + padding;
  }
  const unsigned int rounded = length + blockSize - 1;
  return rounded - rounded % blockSize;
}

// OFFSET: 0x006432A0
// FUNCTION: fn_51649
void GPakEx::CipherModeBase::ResetIV(std::span<const std::uint8_t> iv) {
  memcpy(this->m_register.data(), iv.data(), this->m_register.size());
}

// OFFSET: 0x006432C0
// FUNCTION: fn_04834
void GPakEx::CBC_Decryption::ResizeBuffers() {
  CipherModeBase::ResizeBuffers();
  this->m_temp.resize(this->m_cipher->BlockSize());
}

// OFFSET: 0x00643480
// FUNCTION: fn_04837
void GPakEx::CipherModeBase::SetKeyWithIV(std::span<const std::uint8_t> key, std::span<const std::uint8_t> iv) {
  this->m_cipher->SetKey(key);
  this->ResetIV(iv);
}
