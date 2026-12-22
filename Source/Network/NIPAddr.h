#ifndef RAGNAROK_SOURCE_NETWORK_NIPADDR_H
#define RAGNAROK_SOURCE_NETWORK_NIPADDR_H

#include <cstdint>
#include <string>

class NIPAddr {
public:
  NIPAddr();
  explicit NIPAddr(std::string text);
  virtual ~NIPAddr();
  static std::uint32_t GetHostAddress(unsigned char scope);
  static bool IsPrivateAddress(std::uint32_t address);
  void SetAddress(std::string text);

  /* 0004 */ std::uint32_t address;
};

const char* AddressText(NIPAddr address);
const char* FormatAddress(const NIPAddr& address);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(NIPAddr) == 8);
#endif

#endif
