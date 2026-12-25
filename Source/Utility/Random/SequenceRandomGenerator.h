#ifndef RAGNAROK_SOURCE_UTILITY_RANDOM_SEQUENCERANDOMGENERATOR_H
#define RAGNAROK_SOURCE_UTILITY_RANDOM_SEQUENCERANDOMGENERATOR_H

#include <cstddef>
#include <cstdint>

class CSequenceRandomGenerator {
public:
  CSequenceRandomGenerator();
  virtual ~CSequenceRandomGenerator();

  void SetSeed(std::uint32_t id, std::uint32_t key);
  void Reset();

  /* 0004 */ std::uint32_t seed;
  /* 0008 */ std::uint32_t multiplier;
  /* 000C */ std::uint32_t increment;
  /* 0010 */ bool unknown_0010;
  /* 0011 */ std::uint8_t unknown_0011[27];
};

void EncryptSeed(std::uint32_t seed, std::uint32_t* output);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CSequenceRandomGenerator) == 0x2C);
static_assert(offsetof(CSequenceRandomGenerator, increment) == 0xC);
#endif

#endif
