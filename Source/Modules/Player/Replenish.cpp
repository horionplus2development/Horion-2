#include "Replenish.h"

Replenish::Replenish() : Module("Replenish", "Refills your hotbar from your inventory", Category::Player) {
    worksOnLatest = true;
    threshold = add<SliderSetting>("Threshold", 8.0f, 0.0f, 63.0f, 1.0f);
    delay = add<SliderSetting>("Delay", 2.0f, 0.0f, 20.0f, 1.0f);
}

void Replenish::onEnable() { restarted = true; }

void Replenish::onDisable() {
    restarted = true;
    PlayerInventory::pauseSlot(PlayerInventory::NoSlot);
}

void Replenish::onTick(LocalPlayer* player) {
    const bool canRefill = isDue(ticksUntilRefill);
    const PlayerInventory* inventory = player->getInventory();
    ClientInstance* clientInstance = Client::getClientInstance();
    if (!inventory || !clientInstance) return;
    const bool isPlaying = clientInstance->isPlaying();
    if (restarted.exchange(false)) {
        wantedItems = {};
        stopRefill();
    }
    for (int slot = 0; slot < PlayerInventory::HotbarSize; ++slot) learn(*inventory, slot, isPlaying);
    if (!isPlaying || !player->isAlive()) {
        stopRefill();
        return;
    }
    if (refillSlot == PlayerInventory::NoSlot && canRefill) startRefill(*inventory, player->isUsingItem());
    if (refillSlot != PlayerInventory::NoSlot) continueRefill(player);
}

void Replenish::learn(const PlayerInventory& inventory, int slot, bool isPlaying) {
    const ItemStack* stack = inventory.getItem(slot);
    WantedItem& wanted = wantedItems[slot];
    if (matches(stack, wanted)) {
        wanted.ranOut = false;
        return;
    }
    if (isUsedUp(stack, wanted)) {
        if (isPlaying) wanted.ranOut = true;
        if (wanted.ranOut) return;
    }
    const bool wasPickedUp = isPlaying && wanted.ranOut && findRefill(inventory, wanted, 0) >= 0;
    if (!wasPickedUp) wanted = describe(stack);
}

Replenish::WantedItem Replenish::describe(const ItemStack* stack) {
    if (!stack || stack->isEmpty()) return {};
    return { std::string(stack->getName()), stack->getVariant() };
}

bool Replenish::matches(const ItemStack* stack, const WantedItem& wanted) {
    return stack && !stack->isEmpty() && stack->getName() == wanted.name && stack->getVariant() == wanted.variant;
}

bool Replenish::isUsedUp(const ItemStack* stack, const WantedItem& wanted) {
    if (!stack || stack->isEmpty()) return true;
    return stack->getName() == BottleName && wanted.name.ends_with(PotionSuffix);
}

int Replenish::findRefill(const PlayerInventory& inventory, const WantedItem& wanted, int countToBeat) {
    int fullest = -1;
    for (int slot = PlayerInventory::HotbarSize; slot < PlayerInventory::Size; ++slot) {
        const ItemStack* stack = inventory.getItem(slot);
        if (!matches(stack, wanted) || stack->getCount() <= countToBeat) continue;
        fullest = slot;
        countToBeat = stack->getCount();
    }
    return fullest;
}

int Replenish::findSource(const PlayerInventory& inventory, int slot) const {
    const WantedItem& wanted = wantedItems[slot];
    if (wanted.name.empty()) return PlayerInventory::NoSlot;
    const ItemStack* stack = inventory.getItem(slot);
    const int count = matches(stack, wanted) ? stack->getCount() : 0;
    return count <= static_cast<int>(threshold->value) ? findRefill(inventory, wanted, count) : PlayerInventory::NoSlot;
}

void Replenish::startRefill(const PlayerInventory& inventory, bool isUsingItem) {
    for (int step = 1; step <= PlayerInventory::HotbarSize; ++step) {
        const int slot = (lastSlot + step) % PlayerInventory::HotbarSize;
        const bool isBusy = isUsingItem && slot == inventory.getSelectedSlot();
        if (isBusy || findSource(inventory, slot) < 0) continue;
        const ItemStack* stack = inventory.getItem(slot);
        refillSlot = slot;
        lastSlot = slot;
        lastCount = stack->getCount();
        pausedTicks = -1;
        steadyTicks = stack->isEmpty() ? PauseTicks : -1;
        PlayerInventory::pauseSlot(slot);
        return;
    }
}

void Replenish::continueRefill(LocalPlayer* player) {
    const PlayerInventory* inventory = player->getInventory();
    const int source = findSource(*inventory, refillSlot);
    if (source < 0 || (player->isUsingItem() && refillSlot == inventory->getSelectedSlot())) {
        stopRefill();
        return;
    }
    const int count = inventory->getItem(refillSlot)->getCount();
    steadyTicks = count == lastCount ? steadyTicks + 1 : 0;
    lastCount = count;
    ++pausedTicks;
    if (steadyTicks < PauseTicks && pausedTicks < LongestPause) return;
    PlayerPackets::swapSlots(player, source, refillSlot);
    ticksUntilRefill = static_cast<int>(delay->value);
    stopRefill();
}

void Replenish::stopRefill() {
    if (refillSlot != PlayerInventory::NoSlot) PlayerInventory::pauseSlot(PlayerInventory::NoSlot);
    refillSlot = PlayerInventory::NoSlot;
}
