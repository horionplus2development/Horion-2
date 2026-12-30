#include "FastStop.h"

FastStop::FastStop() : Module("FastStop", "Stops you right away when you let go of the movement keys", Category::Movement) { worksOnLatest = true; }

void FastStop::onTick(LocalPlayer* player) {
    if (!MovementKeys::read().isMoving()) player->setVelocity({ 0.0f, player->getVelocity().y, 0.0f });
}
