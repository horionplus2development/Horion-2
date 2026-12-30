#include "AirJump.h"

AirJump::AirJump() : Module("AirJump", "Lets you jump again while you are in the air", Category::Movement) { worksOnLatest = true; }

void AirJump::onTick(LocalPlayer* player) {
    const bool jumping = MovementKeys::read().up > 0.0f;
    if (jumping && !wasJumping && !player->isOnGround()) {
        Vec3 velocity = player->getVelocity();
        velocity.y = JumpMotion;
        player->setVelocity(velocity);
    }
    wasJumping = jumping;
}
