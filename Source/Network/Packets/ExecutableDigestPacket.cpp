#include "Network/Packets/ExecutableDigestPacket.h"
#include "Client/Mode/CLoginMode.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Utility/Hash/Md5State.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Client/Application/Launcher.h"

#include <cstdio>
#include <cstdint>
#include <cstring>

namespace {
#pragma pack(push, 1)
  struct ExecutableDigestPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ unsigned char digest[16];
  };
#pragma pack(pop)
  static_assert(sizeof(ExecutableDigestPacket) == 18);
}

// OFFSET: 0x00D8E0F0
// FUNCTION: fn_49004
int CLoginMode::ComputeExecutableDigest(unsigned char* digest) {
  MD5State md5;
  md5.Init();
  char filename[MAX_PATH];
  GetModuleFileNameA(g_instance, filename, MAX_PATH);
  FILE* file = std::fopen(filename, "rb");
  if (file) {
    unsigned char buffer[1024];
    while (!std::feof(file)) {
      const int bytes = std::fread(buffer, 1, sizeof(buffer), file);
      md5.Append(buffer, bytes);
    }
    md5.Finish(digest);
    return TRUE;
  }

  return FALSE;
}

// OFFSET: 0x00D8D790
// FUNCTION: fn_22267
void CLoginMode::SendExecutableDigest() {
  if (g_serviceType != ServiceIndonesia && (g_serviceType != ServiceKorea || g_serviceMode != ServerSakray)) {
    return;
  }

  ExecutableDigestPacket packet;
  packet.id = ID_CA_EXE_HASHCHECK;
  if (!this->ComputeExecutableDigest(packet.digest)) {
    return;
  }

  if (g_serviceType == ServiceKorea) {
    if (g_serviceMode == ServerSakray) {
      const std::uint32_t digest[4] = {0x912CD182, 0x8FD45A4F, 0x7ECF6FD9, 0x2D49CCF4};
      std::memcpy(packet.digest, digest, sizeof(digest));
    } else if (g_serviceMode == ServerPrimary) {
      const std::uint32_t digest[4] = {0x3164E365, 0x11031C03, 0x136D501E, 0x7A2D6939};
      std::memcpy(packet.digest, digest, sizeof(digest));
    } else {
      std::memset(packet.digest, 0, sizeof(packet.digest));
    }
  } else if (g_serviceType == ServiceIndonesia && g_serviceMode == ServerSakray) {
    const std::uint32_t digest[4] = {0xC2940AC7, 0x9A38CC7A, 0x3954F547, 0x39D0A47C};
    std::memcpy(packet.digest, digest, sizeof(digest));
  }

  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}
