#include "HighJump.h"

HighJump::HighJump() : Module("HighJump", "Makes your jumps reach higher", Category::Movement) {
    worksOnLatest = true;
    height = add<SliderSetting>("Height", 3.0f, 1.5f, 20.0f, 0.5f);
}

float HighJump::heightReachedWith(float motion) {
    float reached = 0.0f;
    while (motion > 0.0f) {
        reached += motion;
        motion = (motion - Gravity) * Drag;
    }
    return reached;
}

float HighJump::motionFor(float height) {
    float slowest = 0.0f;
    float fastest = FastestMotion;
    for (int step = 0; step < SearchSteps; ++step) {
        const float middle = (slowest + fastest) * 0.5f;
        (heightReachedWith(middle) < height ? slowest : fastest) = middle;
    }
    return fastest;
}

void HighJump::onTick(LocalPlayer* player) {
    setStatus(height->valueText());
    const bool onGround = player->isOnGround();
    Vec3 velocity = player->getVelocity();
    if (wasOnGround && !onGround && velocity.y > SmallestJump && MovementKeys::read().up > 0.0f) {
        velocity.y = motionFor(height->value - JumpMotion);
        player->setVelocity(velocity);
    }
    wasOnGround = onGround;
}
