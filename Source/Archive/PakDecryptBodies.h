#ifndef RAGNAROK_SOURCE_ARCHIVE_PAKDECRYPTBODIES_H
#define RAGNAROK_SOURCE_ARCHIVE_PAKDECRYPTBODIES_H

#include "Archive/GPakEx.h"
#include "Archive/PakCrypter.h"
#include "Utility/AES.h"
#include "Utility/Hash/XxHash3.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

void XorWithKey16(std::span<const std::uint8_t, 16> key, std::span<const std::uint8_t> input, std::span<std::uint8_t> output);
namespace {

  // INLINED
  inline std::span<std::uint8_t> MutableBytes(std::span<const std::uint8_t> bytes) {
    return std::span<std::uint8_t>(const_cast<std::uint8_t*>(bytes.data()), bytes.size());
  }

}

// OFFSET: 0x006442D0
// FUNCTION: fn_04843
// OFFSET: 0x00644480
// FUNCTION: fn_04844
// OFFSET: 0x00644630
// FUNCTION: fn_04845
// OFFSET: 0x006447E0
// FUNCTION: fn_04846
// OFFSET: 0x00644990
// FUNCTION: fn_04847
template <class CIPHER, std::size_t IV_OFFSET>
void DataHashBlockTransform(
  std::span<const std::uint8_t> name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<std::uint8_t, 16> output
) {
  const std::span<const std::uint8_t> iv = parameters.subspan(
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(IV_OFFSET),
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(GPakEx::CipherSizes<CIPHER>::BLOCKSIZE)
  );
  std::array<std::uint8_t, 16> key = std::bit_cast<std::array<std::uint8_t, 16>>(XXH3_128bits(name.data(), name.size()));
  GPakEx::CipherModeFinal<CIPHER, GPakEx::ENCRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, typename CIPHER::Base>, GPakEx::CBC_Encryption> cipher;
  const std::span<const std::uint8_t, 16> input = hash;
  cipher.SetKeyWithIV(key, iv);
  cipher.Process(input, output, false);
  SecureZeroMemory(key.data(), key.size());
}

// FOLDED: fn_04843
// FOLDED: fn_04844
// FOLDED: fn_04845
template <class CIPHER, std::size_t IV_OFFSET>
void DataHashBlockTransform(
  std::string_view name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<std::uint8_t, 16> output
) {
  const std::span<const std::uint8_t> iv = parameters.subspan(
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(IV_OFFSET),
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(GPakEx::CipherSizes<CIPHER>::BLOCKSIZE)
  );
  std::array<std::uint8_t, 16> key = std::bit_cast<std::array<std::uint8_t, 16>>(XXH3_128bits(name.data(), name.size()));
  GPakEx::CipherModeFinal<CIPHER, GPakEx::ENCRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, typename CIPHER::Base>, GPakEx::CBC_Encryption> cipher;
  const std::span<const std::uint8_t, 16> input = hash;
  cipher.SetKeyWithIV(key, iv);
  cipher.Process(input, output, false);
  SecureZeroMemory(key.data(), key.size());
}

// OFFSET: 0x00644B40
// FUNCTION: fn_04848
// OFFSET: 0x00644CE0
// FUNCTION: fn_04849
// OFFSET: 0x00644E80
// FUNCTION: fn_04850
// OFFSET: 0x00645020
// FUNCTION: fn_04851
template <class CIPHER, std::size_t IV_OFFSET>
void DataHashKeyTransform(
  std::span<const std::uint8_t> name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<std::uint8_t, 16> output
) {
  const std::span<const std::uint8_t> iv = parameters.subspan(
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(IV_OFFSET),
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(GPakEx::CipherSizes<CIPHER>::BLOCKSIZE)
  );
  std::array<std::uint8_t, 16> nameHash = std::bit_cast<std::array<std::uint8_t, 16>>(XXH3_128bits(name.data(), name.size()));
  GPakEx::CipherModeFinal<CIPHER, GPakEx::ENCRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, typename CIPHER::Base>, GPakEx::CBC_Encryption> cipher;
  cipher.SetKeyWithIV(hash, iv);
  cipher.Process(nameHash, output, false);
  SecureZeroMemory(nameHash.data(), nameHash.size());
}

// FOLDED: fn_04849
// FOLDED: fn_04850
// FOLDED: fn_04851
template <class CIPHER, std::size_t IV_OFFSET>
void DataHashKeyTransform(
  std::string_view name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<std::uint8_t, 16> output
) {
  const std::span<const std::uint8_t> iv = parameters.subspan(
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(IV_OFFSET),
    GPakEx::Obfuscated<0x53F9360C, 0x3972ED7C, std::size_t>(GPakEx::CipherSizes<CIPHER>::BLOCKSIZE)
  );
  std::array<std::uint8_t, 16> nameHash = std::bit_cast<std::array<std::uint8_t, 16>>(XXH3_128bits(name.data(), name.size()));
  GPakEx::CipherModeFinal<CIPHER, GPakEx::ENCRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, typename CIPHER::Base>, GPakEx::CBC_Encryption> cipher;
  cipher.SetKeyWithIV(hash, iv);
  cipher.Process(nameHash, output, false);
  SecureZeroMemory(nameHash.data(), nameHash.size());
}

namespace {

  // INLINED
  template <class CIPHER, bool BY_NAME, std::size_t IV_OFFSET, class NAME>
  inline void DataHashTransform(
    NAME name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::array<std::uint8_t, 16>& output
  ) {
    if constexpr (BY_NAME) {
      DataHashBlockTransform<CIPHER, IV_OFFSET>(name, parameters, hash, output);
    } else {
      DataHashKeyTransform<CIPHER, IV_OFFSET>(name, parameters, hash, output);
    }
  }

}

// OFFSET: 0x0064DC60
// FUNCTION: fn_46740
// OFFSET: 0x0064E0A0
// FUNCTION: fn_46741
// OFFSET: 0x0064E4E0
// FUNCTION: fn_46742
// OFFSET: 0x0064E920
// FUNCTION: fn_46743
template <
  int AES_MODE, std::size_t KEY_OFFSET, std::size_t IV_OFFSET, class MASK_CIPHER, bool MASK_BY_NAME, std::size_t MASK_IV_OFFSET, std::size_t PLAIN_SIZE,
  std::size_t BLOCK_SIZE>
bool DecryptSubXorAesBody(
  std::string_view name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<const std::uint8_t> input,
  std::span<std::uint8_t> output
) {
  const std::span<std::uint8_t> destination = output;
  std::uint8_t* const outData = destination.data();
  const std::size_t outSize = destination.size();
  std::array<std::uint8_t, 16> mask = {};
  DataHashTransform<MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET>(name, parameters, hash, mask);
  const std::span<const std::uint8_t> key =
    parameters.subspan(GPakEx::Obfuscated<0x4CBFFD22, 0x71C77F8A, std::size_t>(KEY_OFFSET), GPakEx::Obfuscated<0x4CBFFD22, 0x71C77F8A, std::size_t>(16));
  const std::span<const std::uint8_t> iv =
    parameters.subspan(GPakEx::Obfuscated<0xEDF22406, 0x7F5C93BE, std::size_t>(IV_OFFSET), GPakEx::Obfuscated<0xEDF22406, 0x7F5C93BE, std::size_t>(16));
  AES aes;
  if (!aes.Initialize(MutableBytes(key), iv, AES_MODE)) {
    return false;
  }

  if (input.size() <= GPakEx::Obfuscated<0xA32C8BB1, 0xFD1FAF65, std::size_t>(PLAIN_SIZE)) {
    XorWithKey16(mask, input, output);
  } else if (input.size() <= GPakEx::Obfuscated<0x584C0F94, 0xFF7114A4, std::size_t>(PLAIN_SIZE + (BLOCK_SIZE / 16 + 1) * 16)) {
    const std::span<const std::uint8_t> plain = input.subspan(0, GPakEx::Obfuscated<0x9E1F4D5F, 0x59D8FCEB, std::size_t>(PLAIN_SIZE));
    const std::span<std::uint8_t> plainOutput =
      std::span<std::uint8_t>(outData, outSize).subspan(0, GPakEx::Obfuscated<0x5EC52F52, 0x3E0F577A, std::size_t>(PLAIN_SIZE));
    XorWithKey16(mask, plain, plainOutput);
    const std::span<const std::uint8_t> encrypted = input.subspan(GPakEx::Obfuscated<0xC47071A4, 0x5D4BDDF4, std::size_t>(PLAIN_SIZE));
    const std::span<std::uint8_t> tail = std::span<std::uint8_t>(outData, outSize).subspan(GPakEx::Obfuscated<0xCDE8F136, 0x8CD2C2AE, std::size_t>(PLAIN_SIZE));
    if (tail.size() != aes.Decrypt(encrypted, tail, BCRYPT_BLOCK_PADDING)) {
      return false;
    }
  } else {
    const std::span<const std::uint8_t> plain = input.subspan(0, GPakEx::Obfuscated<0xC8344285, 0x337C9449, std::size_t>(PLAIN_SIZE));
    const std::span<std::uint8_t> plainOutput =
      std::span<std::uint8_t>(outData, outSize).subspan(0, GPakEx::Obfuscated<0xA76A2507, 0x67E538B3, std::size_t>(PLAIN_SIZE));
    XorWithKey16(mask, plain, plainOutput);
    const std::span<const std::uint8_t> encrypted = input.subspan(
      GPakEx::Obfuscated<0xDF06F6A9, 0x944796BD, std::size_t>(PLAIN_SIZE), GPakEx::Obfuscated<0xDF06F6A9, 0x944796BD, std::size_t>((BLOCK_SIZE / 16 + 1) * 16)
    );
    const std::span<std::uint8_t> block = std::span<std::uint8_t>(outData, outSize).subspan(
      GPakEx::Obfuscated<0xDB023E9F, 0xC1F49F2B, std::size_t>(PLAIN_SIZE), GPakEx::Obfuscated<0xDB023E9F, 0xC1F49F2B, std::size_t>(BLOCK_SIZE)
    );
    if (block.size() != aes.Decrypt(encrypted, block, BCRYPT_BLOCK_PADDING)) {
      return false;
    }
    const std::span<const std::uint8_t> rest = input.subspan(GPakEx::Obfuscated<0xBB5E26F6, 0xEDBD736E, std::size_t>(PLAIN_SIZE + (BLOCK_SIZE / 16 + 1) * 16));
    const std::span<std::uint8_t> restOutput =
      std::span<std::uint8_t>(outData, outSize).subspan(GPakEx::Obfuscated<0x767283BC, 0x23A596EC, std::size_t>(PLAIN_SIZE + BLOCK_SIZE));
    XorWithKey16(mask, rest, restOutput);
  }
  return true;
}

// OFFSET: 0x00653160
// FUNCTION: fn_46745
// OFFSET: 0x00653590
// FUNCTION: fn_46746
// OFFSET: 0x006539D0
// FUNCTION: fn_46747
// OFFSET: 0x00653E00
// FUNCTION: fn_46748
template <
  class CIPHER, class MODE, std::size_t KEY_OFFSET, std::size_t IV_OFFSET, class MASK_CIPHER, bool MASK_BY_NAME, std::size_t MASK_IV_OFFSET,
  std::size_t PLAIN_SIZE, std::size_t BLOCK_SIZE>
bool DecryptSubXorBlockCipherBody(
  std::string_view name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<const std::uint8_t> input,
  std::span<std::uint8_t> output
) {
  std::uint8_t* const outData = output.data();
  const std::size_t outSize = output.size();
  std::array<std::uint8_t, 16> mask = {};
  DataHashTransform<MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET>(name, parameters, hash, mask);
  const std::span<const std::uint8_t> key = parameters.subspan(
    GPakEx::Obfuscated<0x96CFF05E, 0xBA514BF6, std::size_t>(KEY_OFFSET),
    GPakEx::Obfuscated<0x96CFF05E, 0xBA514BF6, std::size_t>(GPakEx::CipherSizes<CIPHER>::DEFAULT_KEYLENGTH)
  );
  const std::span<const std::uint8_t> iv = parameters.subspan(
    GPakEx::Obfuscated<0x16554CCA, 0x6F209352, std::size_t>(IV_OFFSET),
    GPakEx::Obfuscated<0x16554CCA, 0x6F209352, std::size_t>(GPakEx::CipherSizes<CIPHER>::BLOCKSIZE)
  );
  typename MODE::template Decryption<CIPHER> cipher;
  cipher.SetKeyWithIV(key, iv);
  const std::size_t encryptedSize = cipher.CiphertextLength(GPakEx::Obfuscated<0x588A4B2C, 0xC5BD051C, std::size_t>(BLOCK_SIZE), true);
  if (input.size() <= GPakEx::Obfuscated<0xF261E719, 0x44AC41ED, std::size_t>(PLAIN_SIZE)) {
    XorWithKey16(mask, input, output);
  } else if (input.size() <= GPakEx::Obfuscated<0x31E5270B, 0x85FEE287, std::size_t>(PLAIN_SIZE) + encryptedSize) {
    const std::span<const std::uint8_t> plain = input.subspan(0, GPakEx::Obfuscated<0xE9F8CC60, 0xFED137E0, std::size_t>(PLAIN_SIZE));
    const std::span<std::uint8_t> plainOutput =
      std::span<std::uint8_t>(outData, outSize).subspan(0, GPakEx::Obfuscated<0x0BEAF6FA, 0xC6B34342, std::size_t>(PLAIN_SIZE));
    XorWithKey16(mask, plain, plainOutput);
    const std::span<const std::uint8_t> encrypted = input.subspan(GPakEx::Obfuscated<0xC2A91B0E, 0x25557666, std::size_t>(PLAIN_SIZE));
    const std::span<std::uint8_t> tail =
      std::span<std::uint8_t>(outData, outSize).subspan(GPakEx::Obfuscated<0x8A3747F3, 0x3116F88F, std::size_t>(PLAIN_SIZE));
    if (tail.size() != cipher.Process(encrypted, tail, true)) {
      return false;
    }
  } else {
    const std::span<const std::uint8_t> plain = input.subspan(0, GPakEx::Obfuscated<0xCF2A3959, 0x809CB92D, std::size_t>(PLAIN_SIZE));
    const std::span<std::uint8_t> plainOutput =
      std::span<std::uint8_t>(outData, outSize).subspan(0, GPakEx::Obfuscated<0xD8D14CE1, 0xF3DC6255, std::size_t>(PLAIN_SIZE));
    XorWithKey16(mask, plain, plainOutput);
    const std::span<const std::uint8_t> encrypted = input.subspan(GPakEx::Obfuscated<0x4BDCE5E1, 0xFB8CCF55, std::size_t>(PLAIN_SIZE), encryptedSize);
    const std::span<std::uint8_t> block = std::span<std::uint8_t>(outData, outSize).subspan(
      GPakEx::Obfuscated<0x277A64D7, 0x13117AC3, std::size_t>(PLAIN_SIZE), GPakEx::Obfuscated<0x277A64D7, 0x13117AC3, std::size_t>(BLOCK_SIZE)
    );
    if (block.size() != cipher.Process(encrypted, block, true)) {
      return false;
    }
    const std::span<const std::uint8_t> rest = input.subspan(GPakEx::Obfuscated<0x1FA9A208, 0x431B89A8, std::size_t>(PLAIN_SIZE) + encryptedSize);
    const std::span<std::uint8_t> restOutput =
      std::span<std::uint8_t>(outData, outSize).subspan(GPakEx::Obfuscated<0x2C321ED5, 0x6F0B1CD9, std::size_t>(PLAIN_SIZE + BLOCK_SIZE));
    XorWithKey16(mask, rest, restOutput);
  }
  return true;
}

#endif
