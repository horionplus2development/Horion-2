#include "Clip.h"

Clip::Clip() : Module("Clip", "Makes your hitbox thinner so you can squeeze into walls", Category::Player) {
    worksOnLatest = true;
    amount = add<SliderSetting>("Amount", 0.3f, 0.05f, 0.95f, 0.05f);
}

void Clip::onDisable() {
    PlayerTick::post([this](LocalPlayer* player) {
        if (!isEnabled()) setWidth(player, FullWidth);
    });
}

void Clip::onTick(LocalPlayer* player) {
    setWidth(player, FullWidth * (1.0f - amount->value));
    setStatus(amount->valueText());
}

void Clip::setWidth(LocalPlayer* player, float width) {
    std::optional<BoundingBox> box = player->getBoundingBox();
    if (!box) return;
    const Vec3 center = box->center();
    const float half = width * 0.5f;
    box->lower = { center.x - half, box->lower.y, center.z - half };
    box->upper = { center.x + half, box->upper.y, center.z + half };
    player->setBoundingBox(*box);
}
