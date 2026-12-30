#include "EntityFly.h"

EntityFly::EntityFly() : Module("EntityFly", "Flies the boat you are riding", Category::Movement) {
    worksOnLatest = true;
    instance = this;
    horizontalSpeed = add<SliderSetting>("Horizontal Speed", 1.0f, 0.1f, 5.0f, 0.1f);
    verticalSpeed = add<SliderSetting>("Vertical Speed", 0.5f, 0.1f, 3.0f, 0.1f);
    catchUpSteps = add<SliderSetting>("Catch Up", 4.0f, 0.0f, 10.0f, 1.0f);
}

void EntityFly::onEnable() {
    flying = false;
    BoatSteps::restart();
}

void EntityFly::onDisable() {
    if (!flying.exchange(false)) return;
    PlayerTick::post([](LocalPlayer* player) {
        if (Actor* boat = BoatSteps::getBoat(player)) boat->setVelocity({});
    });
}

void EntityFly::onTick(LocalPlayer* player) {
    Actor* boat = BoatSteps::getBoat(player);
    const bool wasFlying = flying.exchange(boat != nullptr);
    setStatus(boat ? horizontalSpeed->valueText() : "No boat");
    if (!boat) return;
    if (MoveInput* input = MoveInput::of(player)) input->hold(MoveKey::Sneak, false);
    MovementKeys keys = MovementKeys::read();
    keys.left = 0.0f;
    const float currentHeight = boat->getPosition().y;
    if (!wasFlying || std::abs(height - currentHeight) > LargestDrift) height = currentHeight;
    Vec3 velocity = keys.direction(player->getYaw()) * horizontalSpeed->value;
    if (keys.up != 0.0f) {
        velocity.y = keys.up * verticalSpeed->value;
        height = currentHeight + velocity.y;
    } else {
        velocity.y = std::clamp(height - currentHeight, -FastestCorrection, FastestCorrection);
    }
    boat->setVelocity(velocity);
}

void EntityFly::onSendPacket(Packet& packet, bool& cancel) {
    if (!flying) return;
    if (auto* interact = packet.as<InteractPacket>()) {
        if (interact->action() == InteractPacket::LeaveVehicle) cancel = true;
        return;
    }
    if (auto* input = packet.as<PlayerAuthInputPacket>()) BoatSteps::send(*input, static_cast<int>(catchUpSteps->value));
}
