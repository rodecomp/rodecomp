#include "Utility/Random/SequenceRandomGenerator.h"
#include "Utility/Cipher/CipherPrimitives.h"

// GLOBAL: gl_30467
static bool s_seedKeyReady;

// OFFSET: 0x00C7F370
// FUNCTION: fn_52248
void EncryptSeed(std::uint32_t seed, std::uint32_t* output) {
  const std::uint32_t key[8] = {0x50B6F79, 0x202C179, 0xE20120, 0x4FA43E3, 0x179B6C8, 0x5973DF2, 0x7D8D6B, 0x8CB9ED9};
  if (!s_seedKeyReady) {
    CryptonSetKey(key, 32);
    s_seedKeyReady = true;
  }

  std::uint32_t block[4] = {};
  block[0] = seed;
  CryptonEncryptBlock(block, output);
}

// OFFSET: 0x00C7F410
// FUNCTION: fn_20428
CSequenceRandomGenerator::CSequenceRandomGenerator() {
  this->Reset();
  this->unknown_0010 = false;
}

// OFFSET: 0x00C7F440
// FUNCTION: fn_20429
CSequenceRandomGenerator::~CSequenceRandomGenerator() {
}

// OFFSET: 0x00C7F480
// FUNCTION: fn_52249
void CSequenceRandomGenerator::SetSeed(std::uint32_t id, std::uint32_t key) {
  this->seed = (((id >> 24 & 0xF) * 16 + (id >> 20 & 0xF)) * 16 + (id >> 12 & 0xF)) * 16 + (id & 0xF);
  this->multiplier = 0x343FD;

  const std::uint32_t high = ((id & 0xF00) << 4) + (id >> 8 & 0xF00) + (id & 0xF0) + (id >> 28);
  this->increment = (((this->seed ^ 0xFFFFF3AC) + high) << 16 | ((this->seed ^ 0x49DF) + high)) ^ key;
}

// OFFSET: 0x00C7F510
// FUNCTION: fn_52250
void CSequenceRandomGenerator::Reset() {
  this->seed = 0;
  this->multiplier = 1;
  this->increment = 0;
}
