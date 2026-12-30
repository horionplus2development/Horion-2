#include "MidClick.h"

MidClick::MidClick() : Module("MidClick", "Middle click a player to add or remove them as a friend", Category::Player) { worksOnLatest = true; }

std::optional<std::string> MidClick::findAimedPlayer(const LocalPlayer* player) {
    const Vec3 eyes = player->getRenderPosition();
    const Vec3 direction = player->getLookDirection();
    std::optional<std::string> name;
    float nearest = Range;
    for (const EntityView& entity : EntityView::collect(player, false)) {
        const BoundingBox box{ entity.center - entity.size * 0.5f, entity.center + entity.size * 0.5f };
        const std::optional<float> distance = box.expanded(HitboxMargin).rayDistance(eyes, direction);
        if (!distance || *distance >= nearest || entity.name.empty()) continue;
        nearest = *distance;
        name = entity.name;
    }
    return name;
}

void MidClick::onEnable() { requested = false; }

void MidClick::onMousePress(MouseButton button, bool&) {
    if (button == MouseButton::Middle) requested = true;
}

void MidClick::onTick(LocalPlayer* player) {
    if (!requested.exchange(false)) return;
    const std::optional<std::string> name = findAimedPlayer(player);
    if (!name) return;
    const bool added = Friends::toggle(*name);
    CommandManager::print(added ? "Added " + *name + " as a friend" : "Removed " + *name + " from your friends");
}
