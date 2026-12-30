#include "AutoXp.h"

AutoXp::AutoXp() : Module("AutoXP", "Throws experience bottles at your feet to repair your Mending armor", Category::Player) {
    worksOnLatest = true;
    startBelow = add<SliderSetting>("Start Below", 60.0f, 1.0f, 100.0f, 1.0f);
    repairTo = add<SliderSetting>("Repair To", 95.0f, 1.0f, 100.0f, 1.0f);
    bottlesPerTick = add<SliderSetting>("Bottles Per Tick", 1.0f, 1.0f, 5.0f, 1.0f);
    delay = add<SliderSetting>("Delay", 0.0f, 0.0f, 20.0f, 1.0f);
    stopOnEat = add<ToggleSetting>("Stop On Eat", true);
    stopOnPlace = add<ToggleSetting>("Stop On Place", true);
}

void AutoXp::onEnable() {
    looksDown = false;
    sentDown = false;
    placePause = 0;
}

void AutoXp::onTick(LocalPlayer* player) {
    const bool waits = mustWait(player);
    const float durability = lowestDurability(player);
    isRepairing = durability < (isRepairing ? std::max(startBelow->value.load(), repairTo->value.load()) : startBelow->value.load());
    setStatus(std::format("{:.0f}%", durability));
    const PlayerInventory* inventory = player->getInventory();
    const int slot = inventory ? inventory->chooseHotbarSlot(BottleName, PlayerInventory::NoSlot, true) : PlayerInventory::NoSlot;
    looksDown = isRepairing && slot != PlayerInventory::NoSlot && player->getGameMode() && !waits;
    if (!looksDown) sentDown = false;
    if (!sentDown || !isDue(ticksUntilThrow)) return;
    throwBottles(player, slot);
    ticksUntilThrow = static_cast<int>(delay->value);
}

bool AutoXp::mustWait(LocalPlayer* player) {
    const bool placedRecently = placePause > 0;
    if (placedRecently) --placePause;
    return !player->isAlive() || (stopOnEat->value && player->isUsingItem()) || (stopOnPlace->value && placedRecently);
}

void AutoXp::throwBottles(LocalPlayer* player, int slot) const {
    HeldSlot held(player);
    held.use(slot, false);
    for (int count = 0; count < static_cast<int>(bottlesPerTick->value); ++count) {
        const ItemStack* stack = player->getInventory()->getItem(slot);
        if (!stack || stack->getName() != BottleName) break;
        player->getGameMode()->useItem(stack);
    }
}

void AutoXp::onSendPacket(Packet& packet, bool&) {
    auto* transaction = packet.as<InventoryTransactionPacket>();
    if (transaction && transaction->isPlacing()) placePause = PlacePauseTicks;
    auto* input = looksDown ? packet.as<PlayerAuthInputPacket>() : nullptr;
    if (!input) return;
    input->rotation().pitch = StraightDown;
    sentDown = true;
}

float AutoXp::lowestDurability(const LocalPlayer* player) {
    float lowest = FullDurability;
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) {
        const ItemStack* armor = player->getArmor(slot);
        if (!ItemEnchants::hasMending(armor)) continue;
        const int full = armor->getItem()->getMaxDamage();
        if (full > 0) lowest = std::min(lowest, static_cast<float>(full - armor->getDamage()) / static_cast<float>(full) * FullDurability);
    }
    return lowest;
}
