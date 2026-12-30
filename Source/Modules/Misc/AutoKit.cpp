#include "AutoKit.h"

AutoKit::AutoKit() : Module("AutoKit", "Sends /kit with your kit name when you are missing something from it", Category::Misc) {
    worksOnLatest = true;
    kitName = add<TextSetting>("Kit", "");
    delay = add<SliderSetting>("Delay", 20.0f, 1.0f, 1200.0f, 1.0f);
}

void AutoKit::onEnable() {
    lastName = kitName->get();
    ticksUntilKit = 0;
    forgetKit();
}

void AutoKit::onDisable() { setStatus({}); }

void AutoKit::forgetKit() {
    beforeKit.clear();
    fullKit.clear();
    watchTicks = 0;
    hasSent = false;
    isArriving = false;
}

AutoKit::ItemCounts AutoKit::countItems(const LocalPlayer* player) {
    ItemCounts counts;
    const auto count = [&counts](const ItemStack* stack) {
        if (stack && !stack->isEmpty()) counts[{ std::string(stack->getName()), stack->getVariant() }] += stack->getCount();
    };
    for (int slot = 0; slot < PlayerInventory::Size; ++slot) count(player->getInventory()->getItem(slot));
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) count(player->getArmor(slot));
    count(player->getOffhandItem());
    return counts;
}

bool AutoKit::hasMore(const ItemCounts& counts, const ItemCounts& others) {
    return std::any_of(counts.begin(), counts.end(), [&others](const auto& entry) {
        const auto other = others.find(entry.first);
        return other == others.end() || entry.second > other->second;
    });
}

bool AutoKit::isFull(const LocalPlayer* player) {
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) {
        const ItemStack* armor = player->getArmor(slot);
        if (!armor || armor->isEmpty()) return false;
    }
    return player->getInventory()->findEmptySlot() < 0;
}

void AutoKit::watchArrival(const ItemCounts& carried) {
    if (watchTicks <= 0) return;
    --watchTicks;
    if (!isArriving && hasMore(carried, beforeKit)) {
        isArriving = true;
        watchTicks = SettleTicks;
    }
    if (watchTicks > 0) return;
    if (std::exchange(isArriving, false)) fullKit = carried;
}

bool AutoKit::isKitted(const LocalPlayer* player, const ItemCounts& carried) const {
    if (!fullKit.empty()) return !hasMore(fullKit, carried);
    return hasSent && watchTicks <= 0 && isFull(player);
}

void AutoKit::onTick(LocalPlayer* player) {
    if (!player->getInventory()) return;
    const std::string name = kitName->get();
    if (name != std::exchange(lastName, name)) {
        forgetKit();
        ticksUntilKit = std::max(ticksUntilKit, TypingTicks);
    }
    ticksUntilKit = std::min(ticksUntilKit, std::max(TypingTicks, static_cast<int>(delay->value)));
    const ItemCounts carried = countItems(player);
    watchArrival(carried);
    const bool isDone = isKitted(player, carried);
    setStatus(name.empty() ? "No kit" : isDone ? "Kitted" : std::to_string(ticksUntilKit));
    if (!isDue(ticksUntilKit) || isDone || isArriving || name.empty() || !player->isAlive()) return;
    if (!PlayerPackets::sendCommand(player, "/kit " + name)) return;
    ticksUntilKit = static_cast<int>(delay->value);
    beforeKit = carried;
    watchTicks = ArrivalTicks;
    hasSent = true;
}
