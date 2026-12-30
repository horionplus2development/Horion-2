#include "ClickTp.h"

ClickTp::ClickTp() : Module("ClickTP", "Sneak and right click a block to teleport there", Category::Player) {
    worksOnLatest = true;
    range = add<SliderSetting>("Range", 50.0f, 5.0f, 200.0f, 5.0f);
}

void ClickTp::onEnable() {
    sneaking = false;
    requested = false;
}

void ClickTp::onMousePress(MouseButton button, bool& cancel) {
    if (button != MouseButton::Right || !sneaking) return;
    requested = true;
    cancel = true;
}

void ClickTp::onTick(LocalPlayer* player) {
    sneaking = player->isSneaking();
    if (!requested.exchange(false)) return;
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    const std::optional<BoundingBox> box = player->getBoundingBox();
    const std::optional<BlockHit> hit = BlockRay::cast(region, player->getPosition(), player->getLookDirection(), range->value);
    if (!hit || !box) return;
    const bool isCeiling = hit->block.y > hit->before.y;
    const float feet = static_cast<float>(hit->before.y - (isCeiling ? 1 : 0));
    const Vec3 target{ hit->before.x + 0.5f, feet, hit->before.z + 0.5f };
    const Vec3 center = box->center();
    player->setVelocity({});
    player->moveBy(target - Vec3{ center.x, box->lower.y, center.z });
}
