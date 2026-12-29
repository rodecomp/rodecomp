#include "Utility/AES.h"

#include <cstring>
#include <VersionHelpers.h>

// OFFSET: 0x0061AD80
// FUNCTION: fn_51957
RC4::~RC4() {
  if (m_key != nullptr) {
    BCryptDestroyKey(m_key);
    m_key = nullptr;
  }
  if (m_algorithm != nullptr) {
    BCryptCloseAlgorithmProvider(m_algorithm, 0);
    m_algorithm = nullptr;
  }
}

// OFFSET: 0x0061AE00
// FUNCTION: fn_04417
AES::~AES() {
  if (m_key != nullptr) {
    BCryptDestroyKey(m_key);
    m_key = nullptr;
  }
  if (m_algorithm != nullptr) {
    BCryptCloseAlgorithmProvider(m_algorithm, 0);
    m_algorithm = nullptr;
  }
}

// OFFSET: 0x0061AE90
// FUNCTION: fn_51615
void AES::Cleanup() {
  if (m_key != nullptr) {
    BCryptDestroyKey(m_key);
    m_key = nullptr;
  }
  if (m_algorithm != nullptr) {
    BCryptCloseAlgorithmProvider(m_algorithm, 0);
    m_algorithm = nullptr;
  }
}

// OFFSET: 0x0061AEC0
// FUNCTION: fn_51616
void AES::Close() {
  this->Cleanup();
}

// OFFSET: 0x0061AEF0
// FUNCTION: fn_51618
ULONG AES::Decrypt(std::span<const UCHAR> input, std::span<UCHAR> output) {
  ULONG result = 0;
  const NTSTATUS status =
    BCryptDecrypt(m_key, const_cast<PUCHAR>(input.data()), input.size(), nullptr, nullptr, 0, output.data(), output.size(), &result, 0);
  return status < 0 ? static_cast<ULONG>(-1) : result;
}

// OFFSET: 0x0061AF30
// FUNCTION: fn_04418
ULONG AES::Decrypt(std::span<const UCHAR> input, std::span<UCHAR> output, UCHAR flags) {
  const ULONG decryptFlags = flags;
  PUCHAR iv;
  ULONG ivSize;
  if (m_mode == ECB) {
    iv = nullptr;
    ivSize = 0;
  } else {
    iv = m_iv.data();
    ivSize = m_iv.size();
  }

  ULONG result = 0;
  UCHAR scratch[16]{};
  const NTSTATUS status = BCryptDecrypt(
    m_key, const_cast<PUCHAR>(input.data()), input.size(), nullptr, iv, ivSize, output.empty() ? scratch : output.data(), output.size(), &result, decryptFlags
  );
  return status < 0 ? static_cast<ULONG>(-1) : result;
}

// OFFSET: 0x0061AFB0
// FUNCTION: fn_51958
bool AES::DeriveKey(std::span<const UCHAR> password, std::span<const UCHAR> salt, std::span<UCHAR> derivedKey, ULONG iterations) {
  BCRYPT_ALG_HANDLE algorithm = nullptr;
  if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG) < 0) {
    return false;
  }
  if (
    BCryptDeriveKeyPBKDF2(
      algorithm, const_cast<PUCHAR>(password.data()), password.size(), const_cast<PUCHAR>(salt.data()), salt.size(), iterations, derivedKey.data(),
      derivedKey.size(), 0
    ) < 0
  ) {
    BCryptCloseAlgorithmProvider(algorithm, 0);
    return false;
  }
  BCryptCloseAlgorithmProvider(algorithm, 0);
  return true;
}

// OFFSET: 0x0061B020
// FUNCTION: fn_51619
ULONG AES::Encrypt(std::span<const UCHAR> input, std::span<UCHAR> output) {
  ULONG result = 0;
  const NTSTATUS status =
    BCryptEncrypt(m_key, const_cast<PUCHAR>(input.data()), input.size(), nullptr, nullptr, 0, output.data(), output.size(), &result, 0);
  return status < 0 ? static_cast<ULONG>(-1) : result;
}

// OFFSET: 0x0061B060
// FUNCTION: fn_51621
ULONG AES::Encrypt(std::span<const UCHAR> input, std::span<UCHAR> output, UCHAR flags) {
  const ULONG encryptFlags = flags;
  PUCHAR iv;
  ULONG ivSize;
  if (m_mode == ECB) {
    iv = nullptr;
    ivSize = 0;
  } else {
    iv = m_iv.data();
    ivSize = m_iv.size();
  }

  ULONG result = 0;
  UCHAR scratch[16]{};
  const NTSTATUS status = BCryptEncrypt(
    m_key, input.empty() ? scratch : const_cast<PUCHAR>(input.data()), input.size(), nullptr, iv, ivSize, output.data(), output.size(), &result, encryptFlags
  );
  return status < 0 ? static_cast<ULONG>(-1) : result;
}

// OFFSET: 0x0061B0E0
// FUNCTION: fn_51959
bool RC4::Initialize(std::span<UCHAR> secret) {
  if (m_key != nullptr) {
    BCryptDestroyKey(m_key);
    m_key = nullptr;
  }
  if (m_algorithm != nullptr) {
    BCryptCloseAlgorithmProvider(m_algorithm, 0);
    m_algorithm = nullptr;
  }
  if (secret.size() < 5 || secret.size() > 256) {
    return false;
  }
  if (BCryptOpenAlgorithmProvider(&m_algorithm, BCRYPT_RC4_ALGORITHM, nullptr, 0) < 0) {
    return false;
  }
  ULONG objectLength = 0;
  ULONG result = 0;
  if (BCryptGetProperty(m_algorithm, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&objectLength), sizeof(objectLength), &result, 0) < 0) {
    return false;
  }
  m_keyObject.resize(objectLength);
  if (BCryptGenerateSymmetricKey(m_algorithm, &m_key, m_keyObject.data(), m_keyObject.size(), secret.data(), secret.size(), 0) < 0) {
    return false;
  }
  return true;
}

// OFFSET: 0x0061B1A0
// FUNCTION: fn_04419
bool AES::Initialize(std::span<UCHAR> secret, std::span<const UCHAR> iv, int mode) {
  if (m_key != nullptr) {
    BCryptDestroyKey(m_key);
    m_key = nullptr;
  }
  if (m_algorithm != nullptr) {
    BCryptCloseAlgorithmProvider(m_algorithm, 0);
    m_algorithm = nullptr;
  }

  if (!SetIV(iv)) {
    return false;
  }
  if (BCryptOpenAlgorithmProvider(&m_algorithm, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) {
    return false;
  }

  ULONG objectLength = 0;
  ULONG result = 0;
  if (BCryptGetProperty(m_algorithm, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&objectLength), sizeof(objectLength), &result, 0) < 0) {
    return false;
  }
  m_keyObject.resize(objectLength);
  if (BCryptGenerateSymmetricKey(m_algorithm, &m_key, m_keyObject.data(), m_keyObject.size(), secret.data(), secret.size(), 0) < 0) {
    return false;
  }
  if (!SetMode(mode)) {
    return false;
  }
  return true;
}

// OFFSET: 0x0061B3C0
// FUNCTION: fn_04420
bool AES::Initialize(std::span<UCHAR> secret, int mode) {
  UCHAR iv[16]{};
  return Initialize(secret, iv, mode);
}

// OFFSET: 0x0061B410
// FUNCTION: fn_04421
bool AES::SetIV(std::span<const UCHAR> iv) {
  if (iv.size() != 16) {
    return false;
  }
  m_iv.resize(16);
  std::memcpy(m_iv.data(), iv.data(), 16);
  return true;
}

// OFFSET: 0x0061B440
// FUNCTION: fn_04422
bool AES::SetMode(int mode) {
  if (!IsWindows8OrGreater()) {
    if (mode == CBC) {
      m_mode = CBC;
      return true;
    }
    return false;
  }

  NTSTATUS status;
  switch (mode) {
  case ECB:
    status =
      BCryptSetProperty(m_key, BCRYPT_CHAINING_MODE, reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_ECB)), sizeof(BCRYPT_CHAIN_MODE_ECB), 0);
    break;
  case CBC:
    status =
      BCryptSetProperty(m_key, BCRYPT_CHAINING_MODE, reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_CBC)), sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    break;
  case CFB:
    status =
      BCryptSetProperty(m_key, BCRYPT_CHAINING_MODE, reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_CFB)), sizeof(BCRYPT_CHAIN_MODE_CFB), 0);
    break;
  default:
    return false;
  }
  if (status < 0) {
    return false;
  }
  m_mode = mode;
  return true;
}
