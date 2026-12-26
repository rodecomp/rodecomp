#include "Utility/Random/RandomBytes.h"
#include "Security/ThemidaMgr.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Utility/Hash/SHA3.h"

#include <cstring>
#include <algorithm>
#include <random>

namespace {
  struct RandomByteSource {
    /* 0000 */ std::mt19937 m_engine;
    /* 1388 */ std::uniform_int_distribution<int> m_distribution;

    // INLINED
    explicit RandomByteSource(unsigned int seed) : m_engine(seed), m_distribution(0, 255) {
    }

    // INLINED
    std::uint8_t Next() {
      return static_cast<std::uint8_t>(this->m_distribution(this->m_engine));
    }
  };
}

template <std::size_t N> class SecureBytes {
public:
  /* 0000 */ std::uint8_t m_data[N];

  // INLINED
  ~SecureBytes() {
    SecureZeroMemory(this->m_data, sizeof(this->m_data));
  }
};

namespace utility {
  // OFFSET: 0x0061CBE0
  // FUNCTION: fn_04427
  void FillRandomBytes(std::span<std::uint8_t> bytes, unsigned int seed) {
    RandomByteSource source(seed);
    for (std::uint8_t& byte : bytes) {
      byte = source.Next();
    }
  }
}

// OFFSET: 0x0061CD20
// FUNCTION: fn_51961
void ShuffleValues(std::vector<std::uint8_t>::iterator first, std::vector<std::uint8_t>::iterator last, unsigned int seed) {
  std::mt19937 engine(seed);
  std::shuffle(first, last, engine);
}

// OFFSET: 0x0061CE20
// FUNCTION: fn_51962
void ShuffleValues(std::vector<unsigned int>::iterator first, std::vector<unsigned int>::iterator last, unsigned int seed) {
  std::mt19937 engine(seed);
  std::shuffle(first, last, engine);
}

// OFFSET: 0x0061D450
// FUNCTION: fn_46731
// VIRTUALIZED: emulated 0x027AABCA
void DeriveAuxiliaryKey(std::span<const std::uint8_t, 16> digest, std::uint8_t* key) {
  constexpr std::uint32_t seed[2] = {0x7E644C48, 0x3869416E};
  std::memcpy(key, seed, sizeof(seed));

  EncryptedName<17, 0x73D1674B61DF7B0BULL>& salt = OBFUSCATE_STRING("%S4%X=HN`7]_bIvm", 0x73D1674B61DF7B0BULL);
  const std::uint8_t* text = reinterpret_cast<const std::uint8_t*>(salt.Text());

  constexpr std::uint8_t mask[8] = {0x1B, 0x51, 0x5E, 0x4F, 0x19, 0x42, 0x7E, 0x1B};
  for (std::size_t i = 0; i < 8; ++i) {
    key[i] = mask[i] ^ text[i] ^ text[i + 8] ^ digest[i] ^ digest[i + 8];
  }
}

// OFFSET: 0x0061D5B0
// FUNCTION: fn_04430
void ComputeLoginDigest(std::span<std::uint8_t, 16> digest, std::span<const char> data) {
  GenerateLoginDigest(digest, std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t*>(data.data()), data.size()));
}

// OFFSET: 0x0061D5D0
// FUNCTION: fn_04431
// VIRTUALIZED: emulated 0x02786CA5
__declspec(noinline) void GenerateLoginDigest(std::span<std::uint8_t, 16> digest, std::span<const std::uint8_t> data) {
  std::memcpy(digest.data(), "8{JBz#EcNb*<c2h{", digest.size());

  if (!CThemidaMgr::IsProtected()) {
    return;
  }

  constexpr std::uint8_t seed[8] = {0x31, 0x5C, 0x78, 0x46, 0x5D, 0x1C, 0x7C, 0x09};
  std::memcpy(digest.data(), seed, sizeof(seed));

  EncryptedName<17, 0x73D1674B61DF7B0BULL>& salt = OBFUSCATE_STRING("%S4%X=HN`7]_bIvm", 0x73D1674B61DF7B0BULL);
  const std::uint8_t* text = reinterpret_cast<const std::uint8_t*>(salt.Text());

  constexpr std::uint8_t mask[8] = {0x1B, 0x51, 0x5E, 0x4F, 0x19, 0x42, 0x7E, 0x1B};
  SecureBytes<8> prefix;
  for (std::size_t i = 0; i < 8; ++i) {
    prefix.m_data[i] = mask[i] ^ text[i] ^ text[i + 8];
  }

  SHA3 sha(256);
  sha.Add(prefix.m_data, sizeof(prefix));
  sha.Add(data.data(), static_cast<unsigned int>(data.size()));

  SecureBytes<32> hash;
  sha.GetHash(hash.m_data, sizeof(hash));

  SecureBytes<8> folded;
  for (std::size_t i = 0; i < 8; ++i) {
    folded.m_data[i] = hash.m_data[i] ^ hash.m_data[i + 8] ^ hash.m_data[i + 16] ^ hash.m_data[i + 24];
  }

  for (std::size_t i = 0; i < 8; ++i) {
    digest[i] ^= folded.m_data[i];
    digest[i + 8] = folded.m_data[i];
  }

  sha.Reset();
}
