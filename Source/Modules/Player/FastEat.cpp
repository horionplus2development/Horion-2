#include "FastEat.h"

FastEat::FastEat() : Module("FastEat", "Eats food faster", Category::Player) {
    worksOnLatest = true;
    speed = add<SliderSetting>("Speed", 2.0f, 2.0f, 16.0f, 1.0f);
}

void FastEat::onTick(LocalPlayer* player) {
    setStatus(speed->valueText());
    int* ticksLeft = player->itemUseTicks();
    if (!ticksLeft || *ticksLeft <= 1) return;
    const ItemStack* held = player->getCarriedItem();
    if (held && !held->isEmpty() && held->getItem()->isFood()) *ticksLeft = std::max(1, *ticksLeft - (static_cast<int>(speed->value) - 1));
}
