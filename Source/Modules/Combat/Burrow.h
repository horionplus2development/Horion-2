#pragma once

#include <Modules/Module.h>

class Burrow : public Module {
public:
    Burrow();

    void onSendPacket(Packet& packet, bool& cancel) override;

private:
    static constexpr InputFlag ActionFlags[] = { InputFlag::ItemInteraction, InputFlag::BlockActions, InputFlag::ItemStackRequest };

    static void placeAtFeet(LocalPlayer* player, BlockSource* region, const BlockPos& feet, int slot);

    void sendUp(LocalPlayer* player, PlayerAuthInputPacket& input) const;

    SliderSetting* height;
};
