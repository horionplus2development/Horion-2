#include "LongJump.h"

LongJump::LongJump() : Module("LongJump", "Jumps far once, then turns itself off when you land", Category::Movement) {
    worksOnLatest = true;
    speed = add<SliderSetting>("Speed", 1.5f, 0.5f, 2.4f, 0.1f);
    height = add<SliderSetting>("Height", 0.42f, 0.2f, 1.0f, 0.02f);
}

void LongJump::onEnable() { ticksInAir = 0; }

void LongJump::onTick(LocalPlayer* player) {
    const bool onGround = player->isOnGround();
    if (ticksInAir > 0) {
        if (++ticksInAir > TakeoffTicks && onGround) setEnabled(false);
        return;
    }
    if (!onGround) return;
    MovementKeys keys = MovementKeys::read();
    if (!keys.isMoving()) keys.forward = 1.0f;
    Vec3 velocity = keys.direction(player->getYaw()) * speed->value;
    velocity.y = height->value;
    player->setVelocity(velocity);
    ticksInAir = 1;
}
