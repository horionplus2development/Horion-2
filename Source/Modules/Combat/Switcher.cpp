#include "Switcher.h"

Switcher::Switcher() : Module("Switcher", "Silently swaps between the first items in your hotbar", Category::Combat) {
    worksOnLatest = true;
    items = add<SliderSetting>("Items", 3.0f, 2.0f, 3.0f, 1.0f);
    delay = add<SliderSetting>("Delay", 4.0f, 0.0f, 40.0f, 1.0f);
}

void Switcher::onEnable() { slot = PlayerInventory::NoSlot; }

void Switcher::onDisable() {
    slot = PlayerInventory::NoSlot;
    setStatus({});
    PlayerTick::post([this](LocalPlayer*) {
        if (!isEnabled()) ServerHand::release();
    });
}

void Switcher::onPriorityTick(LocalPlayer* player) {
    const bool canSwap = isDue(ticksUntilSwap);
    const PlayerInventory* inventory = player->getInventory();
    if (!inventory || !player->isAlive() || player->isUsingItem()) return;
    if (canSwap || !hasItem(*inventory, slot)) {
        slot = findNext(*inventory);
        ticksUntilSwap = static_cast<int>(delay->value);
        setStatus(slot >= 0 ? std::to_string(slot + 1) : std::string());
    }
    ServerHand::hold(slot);
    ServerHand::rest(player);
}

int Switcher::getSlot(LocalPlayer* player) const {
    const PlayerInventory* inventory = isEnabled() && player && !player->isUsingItem() ? player->getInventory() : nullptr;
    return inventory && hasItem(*inventory, slot) ? slot.load() : PlayerInventory::NoSlot;
}

bool Switcher::hasItem(const PlayerInventory& inventory, int slot) {
    const ItemStack* stack = inventory.getItem(slot);
    return stack && !stack->isEmpty();
}

int Switcher::findNext(const PlayerInventory& inventory) const {
    const int count = static_cast<int>(items->value);
    for (int step = 1; step <= count; ++step) {
        const int next = (slot + step) % count;
        if (hasItem(inventory, next)) return next;
    }
    return PlayerInventory::NoSlot;
}
