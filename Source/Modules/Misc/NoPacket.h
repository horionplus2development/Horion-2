#pragma once

#include <Modules/Module.h>

class NoPacket : public Module {
public:
    NoPacket();

    void onSendPacket(Packet& packet, bool& cancel) override;
};
