#include "BoatSteps.h"
#include "Client.h"
#include <Actor/LocalPlayer.h>
#include <Network/PacketSender.h>
#include <cmath>
#include <utility>

Actor* BoatSteps::getBoat(const LocalPlayer* player) {
    Actor* vehicle = player ? player->getVehicle() : nullptr;
    return vehicle && vehicle->isBoat() ? vehicle : nullptr;
}

void BoatSteps::sendAt(PacketSender* sender, PlayerAuthInputPacket& input, const Vec3& position) {
    input.position() = position;
    sender->sendDirectly(&input);
}

void BoatSteps::send(PlayerAuthInputPacket& input, int catchUpSteps) {
    if (!input.hasFlag(InputFlag::InVehicle)) {
        starting = true;
        return;
    }
    const Vec3 target = input.position();
    const Vec3 start = std::exchange(lastPosition, target);
    const Vec3 offset = target - start;
    if (starting.exchange(false) || offset.length() > LongestMove) return;
    LocalPlayer* player = Client::getLocalPlayer();
    PacketSender* sender = player ? player->getPacketSender() : nullptr;
    if (!sender) return;
    const uint64_t flags = input.flags();
    for (const InputFlag flag : { InputFlag::ItemInteraction, InputFlag::BlockActions, InputFlag::ItemStackRequest }) input.setFlag(flag, false);
    for (int step = catchUpSteps; step > 0; --step) sendAt(sender, input, start - Vec3{ 0.0f, LongestStep * static_cast<float>(step), 0.0f });
    if (catchUpSteps > 0) sendAt(sender, input, start);
    const int moves = static_cast<int>(std::ceil(offset.length() / LongestStep));
    for (int move = 1; move < moves; ++move) sendAt(sender, input, start + offset * (static_cast<float>(move) / static_cast<float>(moves)));
    input.flags() = flags;
    input.position() = target;
}
