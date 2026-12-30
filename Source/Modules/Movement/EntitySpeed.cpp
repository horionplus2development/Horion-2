#include "EntitySpeed.h"

EntitySpeed::EntitySpeed() : Module("EntitySpeed", "Makes the boat you are riding faster", Category::Movement) {
    worksOnLatest = true;
    speed = add<SliderSetting>("Speed", 1.5f, 0.1f, 5.0f, 0.1f);
}
void EntitySpeed::onEnable() { BoatSteps::restart(); }

void EntitySpeed::onTick(LocalPlayer* player) {
    Actor* boat = BoatSteps::getBoat(player);
    setStatus(boat ? speed->valueText() : "No boat");
    MovementKeys keys = MovementKeys::read();
    keys.left = 0.0f;
    if (!boat || !keys.isMoving()) return;
    Vec3 velocity = keys.direction(player->getYaw()) * speed->value;
    velocity.y = boat->getVelocity().y;
    boat->setVelocity(velocity);
}

void EntitySpeed::onSendPacket(Packet& packet, bool&) {
    if (EntityFly::isFlying()) return;
    if (auto* input = packet.as<PlayerAuthInputPacket>()) BoatSteps::send(*input, 0);
}
