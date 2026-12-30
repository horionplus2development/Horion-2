#include "AutoTotem.h"

AutoTotem::AutoTotem() : Module("AutoTotem", "Keeps a totem in your offhand", Category::Player) {
    worksOnLatest = true;
    mode = add<ModeSetting>("Mode", std::vector<std::string>{ "Normal", "2b2e" });
    delay = add<SliderSetting>("Delay", 0.0f, 0.0f, 20.0f, 1.0f);
}

void AutoTotem::onEnable() {
    waitedTicks = 0;
    retryTicks = 0;
    busyTicks = 0;
    dangerTicks = 0;
    forgetSpoofedInventories();
}

void AutoTotem::onPriorityTick(LocalPlayer* player) {
    if (replyTicks > 0 && --replyTicks == 0) forgetSpoofedInventories();
    const PlayerInventory* inventory = player->getInventory();
    if (!inventory || !player->isAlive()) return;
    setStatus(std::to_string(inventory->countItem(TotemName)));
    const bool holdsTotem = isTotem(player->getOffhandItem());
    if (holdsTotem) waitedTicks = 0;
    if (!holdsTotem) busyTicks = std::max(busyTicks, SettleTicks);
    const bool isBusy = busyTicks > 0;
    if (isBusy) --busyTicks;
    if (dangerTicks > 0) --dangerTicks;
    const bool preparesNextPop = dangerTicks % 2 == 1 && mode->selected == Normal && canPrepare();
    if (!isBusy && !preparesNextPop) return;
    if (retryTicks > 0) {
        --retryTicks;
        return;
    }
    const int wantedDelay = static_cast<int>(delay->value);
    if (holdsTotem && wantedDelay > 0) return;
    if (waitedTicks < wantedDelay) {
        ++waitedTicks;
        return;
    }
    moveTotems(player, isBusy ? PopMoves : 1);
}

bool AutoTotem::isTotem(const ItemStack* stack) { return stack && stack->getName() == TotemName; }

std::vector<int> AutoTotem::findTotems(const PlayerInventory& inventory) {
    std::vector<int> slots;
    for (int slot = 0; slot < PlayerInventory::Size; ++slot) {
        if (isTotem(inventory.getItem(slot))) slots.push_back(slot);
    }
    return slots;
}

std::vector<int> AutoTotem::findEmptySlots(const PlayerInventory& inventory) {
    std::vector<int> slots;
    for (int slot = 0; slot < PlayerInventory::Size; ++slot) {
        const ItemStack* stack = inventory.getItem(slot);
        if (stack && stack->isEmpty()) slots.push_back(slot);
    }
    return slots;
}

bool AutoTotem::canPrepare() {
    ClientInstance* clientInstance = Client::getClientInstance();
    return clientInstance && clientInstance->isPlaying();
}

void AutoTotem::onPop(LocalPlayer* player) {
    busyTicks = PopTicks;
    dangerTicks = DangerTicks;
    retryTicks = 0;
    if (delay->value == 0.0f && player->getInventory()) moveTotems(player, PopMoves);
}

void AutoTotem::moveTotems(LocalPlayer* player, int moves) {
    const std::vector<int> slots = findTotems(*player->getInventory());
    if (slots.empty()) return;
    if (mode->selected != SpoofedInventory) {
        sendTotems(player, slots, moves);
        return;
    }
    retryTicks = RetryTicks;
    const bool spoofed = !player->hasContainerOpen() && PlayerPackets::sendOpenInventory(player);
    sendTotems(player, slots, moves);
    if (!spoofed) return;
    PlayerPackets::sendCloseContainer(player, ContainerClosePacket::NoContainer);
    ++unansweredOpens;
    replyTicks = ReplyTicks;
}

void AutoTotem::sendTotems(LocalPlayer* player, const std::vector<int>& slots, int moves) {
    const std::vector<int> emptySlots = findEmptySlots(*player->getInventory());
    const size_t first = sentTotems;
    for (int move = 0; move < moves; ++move) {
        const size_t index = (first + move) % slots.size();
        const int spareSlot = emptySlots.empty() ? PlayerInventory::NoSlot : emptySlots[index % emptySlots.size()];
        sendTotem(player, slots[index], spareSlot, move / static_cast<int>(slots.size()));
    }
    sentTotems += moves;
}

void AutoTotem::sendTotem(LocalPlayer* player, int slot, int spareSlot, int alreadyUsed) {
    const ItemStack* stack = player->getInventory()->getItem(slot);
    const int count = stack->getCount() - alreadyUsed;
    if (count <= 0) return;
    const ItemStack* offhand = player->getOffhandItem();
    const ItemStack* replaced = offhand && !offhand->isEmpty() && !isTotem(offhand) ? offhand : nullptr;
    if (!replaced && spareSlot >= 0 && stack->getCount() > 1) {
        const bool isMoved = alreadyUsed % 2 == 1;
        PlayerPackets::sendSplitToOffhand(player, stack, count, isMoved ? spareSlot : slot, isMoved ? slot : spareSlot);
    } else if (alreadyUsed == 0) {
        PlayerPackets::sendMoveToOffhand(player, slot, replaced);
    }
}

void AutoTotem::onReceivePacket(Packet& packet, bool& cancel) {
    LocalPlayer* player = Client::getLocalPlayer();
    if (auto* actorEvent = packet.as<ActorEventPacket>()) {
        if (!player || actorEvent->runtimeId() != player->getRuntimeId()) return;
        if (actorEvent->event() == ActorEvent::Hurt) dangerTicks = DangerTicks;
        if (actorEvent->event() == ActorEvent::TotemUsed) onPop(player);
        return;
    }
    if (replyTicks <= 0) return;
    if (auto* closed = packet.as<ContainerClosePacket>()) {
        cancel |= closed->containerId() == ContainerClosePacket::NoContainer || spoofedContainers.contains(closed->containerId());
        return;
    }
    auto* opened = packet.as<ContainerOpenPacket>();
    if (!opened || !player || unansweredOpens <= 0 || opened->type() != ContainerOpenPacket::Inventory) return;
    --unansweredOpens;
    spoofedContainers.insert(opened->containerId());
    PlayerPackets::sendCloseContainer(player, opened->containerId());
    cancel = true;
}

void AutoTotem::forgetSpoofedInventories() {
    replyTicks = 0;
    unansweredOpens = 0;
    spoofedContainers.clear();
}
