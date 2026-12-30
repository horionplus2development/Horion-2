#include "Strafe.h"

Strafe::Strafe() : Module("Strafe", "Moves you at a set speed in the direction of your keys, even in the air", Category::Movement) {
    worksOnLatest = true;
    speed = add<SliderSetting>("Speed", 0.4f, 0.1f, 3.0f, 0.05f);
    autoJump = add<ToggleSetting>("Auto Jump", true);
}

void Strafe::onTick(LocalPlayer* player) {
    setStatus(speed->valueText());
    const MovementKeys keys = MovementKeys::read();
    if (!keys.isMoving() || !canStrafe(player)) return;
    Vec3 velocity = keys.direction(player->getYaw()) * speed->value;
    const bool shouldJump = autoJump->value && keys.up == 0.0f && player->isOnGround();
    velocity.y = shouldJump ? JumpVelocity : player->getVelocity().y;
    player->setVelocity(velocity);
}

bool Strafe::canStrafe(LocalPlayer* player) {
    const bool isFlying = ModuleManager::get<Fly>()->isEnabled() || ModuleManager::get<Jetpack>()->isEnabled() || ModuleManager::get<NoClip>()->isEnabled();
    return !isFlying && !ModuleManager::get<LongJump>()->isEnabled() && !player->isGliding() && !player->isInLiquid() && !player->getVehicle();
}
