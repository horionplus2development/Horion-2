#include "Fly.h"

Fly::Fly() : Module("Fly", "Lets you fly", Category::Movement) {
    worksOnLatest = true;
    instance = this;
    mode = add<ModeSetting>("Mode", std::vector<std::string>{ "Creative", "Motion" }, Motion);
    horizontalSpeed = add<SliderSetting>("Horizontal Speed", 1.0f, 0.1f, 5.0f, 0.1f);
    verticalSpeed = add<SliderSetting>("Vertical Speed", 0.5f, 0.1f, 3.0f, 0.1f);
    glide = add<SliderSetting>("Glide", 0.0f, 0.0f, 0.2f, 0.01f);
    dynamic = add<ToggleSetting>("Dynamic", false);
    for (Setting* setting : std::initializer_list<Setting*>{ horizontalSpeed, verticalSpeed, glide, dynamic })
        setting->showWhen([this] { return mode->selected == Motion; });
}

void Fly::releaseSneak(LocalPlayer* player) {
    if (MoveInput* input = MoveInput::of(player)) input->hold(MoveKey::Sneak, false);
}

bool Fly::cancelsSneak() { return instance && instance->isEnabled() && instance->mode->selected == Motion; }

void Fly::onEnable() {
    wantsToFly = true;
    stopsSneaking = true;
}

void Fly::onDisable() {
    PlayerTick::post([this](LocalPlayer* player) {
        if (isEnabled()) return;
        stopCreative(player);
        releaseSneak(player);
        if (mode->selected == Motion) player->setVelocity({});
    });
}

void Fly::onTick(LocalPlayer* player) {
    setStatus(mode->current());
    if (mode->selected == Creative) {
        flyLikeCreative(player);
        return;
    }
    stopCreative(player);
    releaseSneak(player);
    flyWithMotion(player);
}

void Fly::onSendPacket(Packet& packet, bool&) {
    auto* input = packet.as<PlayerAuthInputPacket>();
    if (!input) return;
    for (const InputFlag flag : SneakFlags) input->setFlag(flag, false);
    if (stopsSneaking.exchange(false)) input->setFlag(InputFlag::StopSneaking, true);
}

void Fly::flyLikeCreative(LocalPlayer* player) {
    Abilities* abilities = Abilities::of(player);
    if (!abilities) return;
    if (abilities->grant(Ability::MayFly)) {
        allowedFlying = true;
        abilities->set(Ability::Flying, wantsToFly);
    }
    wantsToFly = abilities->has(Ability::Flying);
}

void Fly::stopCreative(LocalPlayer* player) {
    if (!allowedFlying) return;
    allowedFlying = false;
    wantsToFly = true;
    if (Abilities* abilities = Abilities::of(player)) {
        abilities->set(Ability::Flying, false);
        abilities->set(Ability::MayFly, false);
    }
}

void Fly::flyWithMotion(LocalPlayer* player) const {
    const MovementKeys keys = MovementKeys::read();
    float horizontal = horizontalSpeed->value;
    float vertical = verticalSpeed->value;
    if (dynamic->value && keys.up > 0.0f && keys.isMoving()) {
        horizontal = std::min(horizontal, DynamicSpeed);
        vertical = std::min(vertical, DynamicSpeed);
    }
    Vec3 velocity = keys.direction(player->getYaw()) * horizontal;
    velocity.y = keys.up != 0.0f ? keys.up * vertical : -glide->value;
    player->setVelocity(velocity);
}
