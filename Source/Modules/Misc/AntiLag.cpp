#include "AntiLag.h"

AntiLag::AntiLag() : Module("AntiLag", "Deletes the furthest dropped items when there are too many on the ground", Category::Misc) {
    worksOnLatest = true;
    mostItems = add<SliderSetting>("Max Items", 100.0f, 0.0f, 1000.0f, 5.0f);
}

void AntiLag::onEnable() { ticksUntilCheck = 0; }
void AntiLag::onDisable() { setStatus({}); }

void AntiLag::onTick(LocalPlayer* player) {
    if (!isDue(ticksUntilCheck)) return;
    ticksUntilCheck = TicksPerCheck;
    std::vector<GroundItem> items;
    for (const Actor* actor : ActorList::collect(player)) {
        if (actor->isDroppedItem() && actor->isResting()) items.push_back({ actor->getRuntimeId(), actor->getPosition().distanceTo(player->getPosition()) });
    }
    const size_t kept = std::min(items.size(), static_cast<size_t>(mostItems->value));
    setStatus(std::to_string(kept));
    std::sort(items.begin(), items.end(), [](const GroundItem& first, const GroundItem& second) { return first.distance < second.distance; });
    for (size_t index = kept; index < items.size(); ++index) ActorRemover::remove(items[index].id);
}
