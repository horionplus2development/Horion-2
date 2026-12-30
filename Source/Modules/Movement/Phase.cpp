#include "Phase.h"

Phase::Phase() : Module("Phase", "Lets you walk through walls", Category::Movement) { worksOnLatest = true; }

void Phase::onTick(LocalPlayer* player) {
    std::optional<BoundingBox> box = player->getBoundingBox();
    if (!box) return;
    box->upper.y = box->lower.y;
    player->setBoundingBox(*box);
}

void Phase::onDisable() {
    PlayerTick::post([this](LocalPlayer* player) {
        std::optional<BoundingBox> box = player->getBoundingBox();
        if (isEnabled() || !box || box->upper.y != box->lower.y) return;
        box->upper.y += StandingHeight;
        player->setBoundingBox(*box);
    });
}
