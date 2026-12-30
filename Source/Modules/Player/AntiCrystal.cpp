#include "AntiCrystal.h"

AntiCrystal::AntiCrystal() : Module("AntiCrystal", "Tells the server you stand lower to take less crystal damage", Category::Player) {
    worksOnLatest = true;
    depth = add<SliderSetting>("Depth", 0.6f, 0.1f, 1.0f, 0.05f);
}

void AntiCrystal::onUpdate(LocalPlayer*) { setStatus(depth->valueText()); }

void AntiCrystal::onSendPacket(Packet& packet, bool&) {
    const LocalPlayer* player = Client::getLocalPlayer();
    if (!player) return;
    const float lowered = player->getPosition().y - depth->value;
    if (auto* input = packet.as<PlayerAuthInputPacket>())
        input->position().y = lowered;
    else if (auto* move = packet.as<MovePlayerPacket>())
        move->position().y = lowered;
}
