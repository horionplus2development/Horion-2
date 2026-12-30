#pragma once

#include "Packet.h"

class PacketSender {
public:
    using SendPacket = void (*)(PacketSender* sender, Packet* packet);

    static inline SendPacket originalSend = nullptr;

    void send(Packet* packet) { Memory::callVirtual<void>(this, VtableIndices::PacketSender::Send, packet); }

    void sendDirectly(Packet* packet) {
        if (originalSend)
            originalSend(this, packet);
        else
            send(packet);
    }
};
