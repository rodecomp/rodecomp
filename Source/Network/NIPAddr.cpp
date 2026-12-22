#include <winsock2.h>

#include "Network/NIPAddr.h"
#include "Utility/Text/FormatString.h"

#include <array>
#include <map>
#include <windows.h>

// OFFSET: 0x007352B0
// FUNCTION: fn_47505
inline void NIPAddr::SetAddress(std::string text) {
  this->address = inet_addr(text.c_str());
}

// OFFSET: 0x007349C0
// FUNCTION: fn_07599
NIPAddr::NIPAddr(std::string text) {
  this->SetAddress(text);
}

// OFFSET: 0x00734A50
// FUNCTION: fn_52155
NIPAddr::NIPAddr() {
  this->address = 0;
}

// OFFSET: 0x00734BD0
// FUNCTION: fn_07601
NIPAddr::~NIPAddr() {
}

// OFFSET: 0x00734C10
// FUNCTION: fn_51703
std::uint32_t NIPAddr::GetHostAddress(unsigned char scope) {
  char name[255]{};
  if (gethostname(name, sizeof(name)) == SOCKET_ERROR) {
    return 0;
  }

  const hostent* host = gethostbyname(name);
  if (!host) {
    return 0;
  }

  for (int i = 0; host->h_addr_list[i]; ++i) {
    const std::uint32_t address = *reinterpret_cast<const std::uint32_t*>(host->h_addr_list[i]);
    if (scope == 0) {
      if (IsPrivateAddress(address)) {
        return address;
      }
    } else if (scope == 1) {
      if (!IsPrivateAddress(address)) {
        return address;
      }
    }
  }

  return 0;
}

// OFFSET: 0x00734CE0
// FUNCTION: fn_07603
bool NIPAddr::IsPrivateAddress(std::uint32_t address) {
  const WORD low = LOWORD(address);
  const WORD high = HIWORD(address);
  const std::uint32_t swapped = MAKELONG(MAKEWORD(HIBYTE(high), LOBYTE(high)), MAKEWORD(HIBYTE(low), LOBYTE(low)));

  std::uint32_t lower = NIPAddr(std::string("10.0.0.0")).address;
  std::uint32_t upper = NIPAddr(std::string("10.255.255.255")).address;
  if (swapped >= lower && swapped <= upper) {
    return true;
  }

  lower = NIPAddr(std::string("172.16.0.0")).address;
  upper = NIPAddr(std::string("172.31.255.255")).address;
  if (swapped >= lower && swapped <= upper) {
    return true;
  }

  lower = NIPAddr(std::string("192.168.0.0")).address;
  upper = NIPAddr(std::string("192.168.255.255")).address;
  if (swapped >= lower && swapped <= upper) {
    return true;
  }
  return false;
}

// OFFSET: 0x007350E0
// FUNCTION: fn_51705
const char* AddressText(NIPAddr address) {
  // GLOBAL: gl_30411
  static std::map<int, std::array<char, 16>> s_buffers;
  char* text = s_buffers[reinterpret_cast<int>(GetCurrentThread())].data();
  in_addr value;
  value.s_addr = address.address;
  StringFormat(text, 16, static_cast<std::size_t>(-1), "%s", inet_ntoa(value));
  return text;
}
