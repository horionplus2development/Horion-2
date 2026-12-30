#include "AutoSprint.h"

AutoSprint::AutoSprint() : Module("AutoSprint", "Sprints for you while you walk forward, and stops while you use an item", Category::Movement) { worksOnLatest = true; }

void AutoSprint::holdSprint(LocalPlayer* player, bool held) {
    if (MoveInput* input = MoveInput::of(player)) input->hold(MoveKey::Sprint, held);
}

void AutoSprint::onDisable() {
    if (!holding.exchange(false)) return;
    PlayerTick::post([](LocalPlayer* player) { holdSprint(player, false); });
}

void AutoSprint::sprintWithKey(LocalPlayer* player, bool wanted) {
    const bool wasHolding = holding.exchange(wanted);
    if (wanted || wasHolding || player->isUsingItem()) holdSprint(player, wanted);
}

void AutoSprint::onTick(LocalPlayer* player) {
    const bool walksForward = MovementKeys::read().forward > 0.0f && !player->isSneaking();
    if (GameVersion::isLatest()) {
        sprintWithKey(player, walksForward && !player->isUsingItem());
        return;
    }
    const bool isSprinting = player->isSprinting();
    if (player->isUsingItem()) {
        if (isSprinting) player->setSprinting(false);
        return;
    }
    if (!isSprinting && walksForward) player->setSprinting(true);
}
