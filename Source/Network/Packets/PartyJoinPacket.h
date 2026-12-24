#ifndef RAGNAROK_SOURCE_NETWORK_PACKETS_PARTYJOINPACKET_H
#define RAGNAROK_SOURCE_NETWORK_PACKETS_PARTYJOINPACKET_H

#include "Network/Connection/Connection.h"
#include "UI/Window/WindowId.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/WindowManagerWindows.h"

#include <cstdint>
#include <cstring>
#include <string>

class CConnection;
class PacketLengths;
#include "UI/Window/WindowManagerWindows.h"

void __stdcall ReceivePartyJoinRequest(const void* packet);

#endif
