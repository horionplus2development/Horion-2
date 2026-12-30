#include "PlayerPackets.h"
#include "OwnedPacket.h"
#include <Game/Level.h>
#include <Item/CopiedItemStack.h>
#include <Item/EmptyItemStack.h>

void PlayerPackets::destroy(void* object) { Memory::callVirtual<void*>(object, VtableIndices::Destructor, 0); }

bool PlayerPackets::canMoveItems() {
    const bool canSend = GameVersion::isLatest() ? GameFunctions::createPacket != nullptr : GameFunctions::constructTransactionPacket != nullptr;
    return GameFunctions::constructItemStack && canSend && GameFunctions::constructTransactionData && GameFunctions::constructInventoryAction &&
        GameFunctions::destroyInventoryAction && GameFunctions::addInventoryAction && GameFunctions::transactionVtable;
}

bool PlayerPackets::canUseItems() {
    const bool canSend = GameVersion::isLatest() ? canMoveItems() && GameFunctions::createTransaction : GameFunctions::constructTransactionPacket != nullptr;
    return GameFunctions::constructItemStack && canSend && GameFunctions::constructItemDescriptor;
}

void PlayerPackets::setItem(void* transactionItem, LocalPlayer* player, int slot) {
    const EmptyItemStack empty;
    const ItemStack* stack = player->getInventory()->getItem(slot);
    destroy(transactionItem);
    GameFunctions::constructItemDescriptor(transactionItem, stack ? stack : empty.get());
}

bool PlayerPackets::sendTransaction(LocalPlayer* player, void* transaction) {
    if (GameVersion::isLatest()) {
        OwnedPacket<InventoryTransactionPacket> packet;
        if (!packet || !transaction) return false;
        void*& held = Memory::field<void*>(packet.get(), Offsets::InventoryTransactionPacket::Transaction);
        held = transaction;
        const bool sent = PlayerPackets::send(player, packet.get());
        held = nullptr;
        return sent;
    }
    Storage<Offsets::InventoryTransactionPacket::Size> storage;
    void* packet = GameFunctions::constructTransactionPacket(storage.bytes, &transaction, false);
    const bool sent = PlayerPackets::send(player, static_cast<Packet*>(packet));
    Memory::field<void*>(packet, Offsets::InventoryTransactionPacket::Transaction) = nullptr;
    destroy(packet);
    return sent;
}

bool PlayerPackets::send(LocalPlayer* player, Packet* packet) {
    PacketSender* sender = player ? player->getPacketSender() : nullptr;
    if (!sender || !packet) return false;
    sender->send(packet);
    return true;
}

bool PlayerPackets::sendSelectedSlot(LocalPlayer* player, int slot) {
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    const ItemStack* stack = inventory ? inventory->getItem(slot) : nullptr;
    if (stack && GameVersion::isLatest()) return sendLatestSelectedSlot(player, slot, stack);
    if (!stack || !GameFunctions::constructMobEquipmentPacket) return false;
    Storage<Offsets::MobEquipmentPacket::Size> storage;
    void* packet = GameFunctions::constructMobEquipmentPacket(storage.bytes, player->getRuntimeId(), stack, slot, slot, InventoryContainer);
    sendingSlot = true;
    const bool sent = send(player, static_cast<Packet*>(packet));
    sendingSlot = false;
    destroy(packet);
    return sent;
}

bool PlayerPackets::sendLatestSelectedSlot(LocalPlayer* player, int slot, const ItemStack* stack) {
    OwnedPacket<MobEquipmentPacket> packet;
    if (!packet || !GameFunctions::constructItemDescriptor) return false;
    void* item = &Memory::field<uint8_t>(packet.get(), Offsets::MobEquipmentPacket::LatestItem);
    destroy(item);
    GameFunctions::constructItemDescriptor(item, stack);
    Memory::field<uint64_t>(packet.get(), Offsets::MobEquipmentPacket::LatestRuntimeId) = player->getRuntimeId();
    Memory::field<int32_t>(packet.get(), Offsets::MobEquipmentPacket::LatestSlot) = slot;
    Memory::field<int32_t>(packet.get(), Offsets::MobEquipmentPacket::SelectedSlot) = slot;
    Memory::field<int8_t>(packet.get(), Offsets::MobEquipmentPacket::LatestContainer) = InventoryContainer;
    sendingSlot = true;
    const bool sent = send(player, packet.get());
    sendingSlot = false;
    return sent;
}

bool PlayerPackets::sendCommand(LocalPlayer* player, const std::string& command) {
    OwnedPacket<CommandRequestPacket> packet;
    if (!player || !packet || !GameFunctions::constructString) return false;
    GameFunctions::constructString(&packet->command(), command.data(), command.size());
    return send(player, packet.get());
}

bool PlayerPackets::sendOpenInventory(LocalPlayer* player) {
    OwnedPacket<InteractPacket> packet;
    if (!player || !packet) return false;
    packet->action() = InteractPacket::OpenInventory;
    packet->runtimeId() = player->getRuntimeId();
    return send(player, packet.get());
}

bool PlayerPackets::sendCloseContainer(LocalPlayer* player, int8_t containerId) {
    OwnedPacket<ContainerClosePacket> packet;
    if (!packet) return false;
    packet->containerId() = containerId;
    return send(player, packet.get());
}

bool PlayerPackets::sendAttack(LocalPlayer* player, uint64_t targetRuntimeId, int slot) {
    if (!player || !player->getInventory() || !targetRuntimeId || !canUseItems()) return false;
    ItemTransaction attack(UseOnActorTransaction, GameFunctions::constructAttackTransaction);
    if (!attack) return false;
    attack.field<uint64_t>(Offsets::ItemUseOnActorTransaction::RuntimeId) = targetRuntimeId;
    attack.field<int32_t>(Offsets::ItemUseOnActorTransaction::Action) = AttackAction;
    attack.field<int32_t>(Offsets::ItemUseOnActorTransaction::Slot) = slot;
    attack.field<Vec3>(Offsets::ItemUseOnActorTransaction::PlayerPosition) = player->getPosition();
    attack.field<Vec3>(Offsets::ItemUseOnActorTransaction::ClickPosition) = AttackClickPosition;
    attack.setItem(Offsets::ItemUseOnActorTransaction::Item, player, slot);
    return attack.send(player);
}

bool PlayerPackets::sendPlace(LocalPlayer* player, const BlockPos& base, const Block* block, uint8_t face, int slot) {
    if (!player || !player->getInventory() || !block || face >= std::size(FaceCenters) || !canUseItems()) return false;
    ItemTransaction place(UseItemTransaction, GameFunctions::constructUseTransaction);
    if (!place) return false;
    place.field<int32_t>(Offsets::ItemUseTransaction::Action) = PlaceAction;
    place.field<BlockPos>(Offsets::ItemUseTransaction::BlockPosition) = base;
    place.field<uint32_t>(Offsets::ItemUseTransaction::BlockRuntimeId) = block->getRuntimeId();
    place.field<uint8_t>(Offsets::ItemUseTransaction::Face) = face;
    place.field<int32_t>(Offsets::ItemUseTransaction::Slot) = slot;
    place.field<Vec3>(Offsets::ItemUseTransaction::PlayerPosition) = player->getPosition();
    place.field<Vec3>(Offsets::ItemUseTransaction::ClickPosition) = FaceCenters[face];
    if (GameVersion::isLatest()) {
        place.field<uint8_t>(Offsets::ItemUseTransaction::LatestTrigger) = TriggeredByPlayer;
        place.field<uint8_t>(Offsets::ItemUseTransaction::LatestPrediction) = PredictsSuccess;
    }
    place.setItem(Offsets::ItemUseTransaction::Item, player, slot);
    return place.send(player);
}

bool PlayerPackets::swapSlots(LocalPlayer* player, int firstSlot, int secondSlot) {
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    const ItemStack* firstStack = inventory ? inventory->getItem(firstSlot) : nullptr;
    const ItemStack* secondStack = inventory ? inventory->getItem(secondSlot) : nullptr;
    if (!firstStack || !secondStack || firstSlot == secondSlot || !canMoveItems() || !GameFunctions::copyItemStack) return false;
    const CopiedItemStack first(firstStack);
    const CopiedItemStack second(secondStack);
    InventoryTransaction transaction;
    transaction.add(InventoryContainer, static_cast<uint32_t>(firstSlot), first.get(), second.get());
    transaction.add(InventoryContainer, static_cast<uint32_t>(secondSlot), second.get(), first.get());
    if (!transaction.send(player)) return false;
    inventory->setItem(firstSlot, second.get());
    inventory->setItem(secondSlot, first.get());
    return true;
}

bool PlayerPackets::takeFromContainer(LocalPlayer* player, OpenContainer* container, int containerSlot, int inventorySlot) {
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    const ItemStack* wantedStack = container ? container->getItem(containerSlot) : nullptr;
    const ItemStack* replacedStack = inventory ? inventory->getItem(inventorySlot) : nullptr;
    if (!wantedStack || !replacedStack || wantedStack->isEmpty() || !canMoveItems() || !GameFunctions::copyItemStack) return false;
    const CopiedItemStack wanted(wantedStack);
    const CopiedItemStack replaced(replacedStack);
    InventoryTransaction transaction;
    transaction.add(container->getId(), static_cast<uint32_t>(containerSlot), wanted.get(), replaced.get());
    transaction.add(InventoryContainer, static_cast<uint32_t>(inventorySlot), replaced.get(), wanted.get());
    if (!transaction.send(player)) return false;
    container->setItem(containerSlot, replaced.get());
    inventory->setItem(inventorySlot, wanted.get());
    return true;
}

bool PlayerPackets::sendMoveToOffhand(LocalPlayer* player, int inventorySlot, const ItemStack* replaced) {
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    const ItemStack* moved = inventory ? inventory->getItem(inventorySlot) : nullptr;
    if (!moved || moved->isEmpty() || !canMoveItems()) return false;
    const EmptyItemStack empty;
    InventoryTransaction transaction;
    const ItemStack* previous = replaced ? replaced : empty.get();
    transaction.add(InventoryContainer, static_cast<uint32_t>(inventorySlot), moved, previous);
    transaction.add(OffhandContainer, OffhandSlot, previous, moved);
    return transaction.send(player);
}

bool PlayerPackets::sendBeaconItem(LocalPlayer* player, int emptySlot, const ItemStack* stack) {
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    if (!inventory || emptySlot < 0 || !stack || stack->isEmpty() || !canMoveItems()) return false;
    const EmptyItemStack empty;
    InventoryTransaction transaction;
    transaction.addScreenStep(InventoryAction::AnvilInput, 0, stack, empty.get());
    transaction.add(InventoryContainer, static_cast<uint32_t>(emptySlot), empty.get(), stack);
    if (!transaction.send(player)) return false;
    inventory->setItem(emptySlot, stack);
    return true;
}

bool PlayerPackets::sendSplitToOffhand(LocalPlayer* player, const ItemStack* stack, int count, int fromSlot, int toSlot) {
    if (!player || !stack || count < 1 || fromSlot < 0 || toSlot < 0 || !canMoveItems() || !GameFunctions::copyItemStack) return false;
    const EmptyItemStack empty;
    CopiedItemStack single(stack);
    single.edit()->setCount(1);
    InventoryTransaction transaction;
    for (int piece = 0; piece < count; ++piece) transaction.add(InventoryContainer, static_cast<uint32_t>(fromSlot), single.get(), empty.get());
    for (int piece = 1; piece < count; ++piece) transaction.add(InventoryContainer, static_cast<uint32_t>(toSlot), empty.get(), single.get());
    transaction.add(OffhandContainer, OffhandSlot, empty.get(), single.get());
    return transaction.send(player);
}

bool PlayerPackets::sendMapUpgrade(LocalPlayer* player, int mapSlot, int materialSlot, int materialCount, const ItemStack* upgraded) {
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    const ItemStack* mapStack = inventory ? inventory->getItem(mapSlot) : nullptr;
    const ItemStack* materialStack = inventory ? inventory->getItem(materialSlot) : nullptr;
    if (!mapStack || !materialStack || !upgraded || materialStack->getCount() < materialCount || !canMoveItems() || !GameFunctions::copyItemStack) return false;
    const EmptyItemStack empty;
    const CopiedItemStack map(mapStack);
    const CopiedItemStack material(materialStack);
    CopiedItemStack used(materialStack);
    CopiedItemStack rest(materialStack);
    used.edit()->setCount(materialCount);
    rest.edit()->setCount(material.get()->getCount() - materialCount);
    const ItemStack* left = rest.get()->getCount() > 0 ? rest.get() : empty.get();
    InventoryTransaction placeMap;
    placeMap.add(InventoryContainer, static_cast<uint32_t>(mapSlot), map.get(), empty.get());
    placeMap.add(ScreenContainer, AnvilInputSlot, empty.get(), map.get());
    InventoryTransaction placeMaterial;
    placeMaterial.add(InventoryContainer, static_cast<uint32_t>(materialSlot), material.get(), left);
    placeMaterial.add(ScreenContainer, AnvilMaterialSlot, empty.get(), used.get());
    InventoryTransaction upgrade;
    upgrade.addScreenStep(InventoryAction::AnvilMaterial, 0, empty.get(), used.get());
    upgrade.add(ScreenContainer, AnvilMaterialSlot, used.get(), empty.get());
    upgrade.addScreenStep(InventoryAction::AnvilResult, 2, upgraded, empty.get());
    upgrade.add(ScreenContainer, AnvilInputSlot, map.get(), empty.get());
    upgrade.addScreenStep(InventoryAction::AnvilInput, 0, empty.get(), map.get());
    upgrade.add(InventoryContainer, static_cast<uint32_t>(mapSlot), empty.get(), upgraded);
    if (!placeMap.send(player) || !placeMaterial.send(player) || !upgrade.send(player)) return false;
    inventory->setItem(mapSlot, upgraded);
    inventory->setItem(materialSlot, left);
    return true;
}

bool PlayerPackets::sendOneToScreen(LocalPlayer* player, int inventorySlot, uint32_t screenSlot) {
    PlayerInventory* inventory = player->getInventory();
    const EmptyItemStack empty;
    const CopiedItemStack all(inventory->getItem(inventorySlot));
    CopiedItemStack single(all.get());
    CopiedItemStack rest(all.get());
    single.edit()->setCount(1);
    rest.edit()->setCount(all.get()->getCount() - 1);
    const ItemStack* left = rest.get()->getCount() > 0 ? rest.get() : empty.get();
    InventoryTransaction transaction;
    transaction.add(InventoryContainer, static_cast<uint32_t>(inventorySlot), all.get(), left);
    transaction.add(ScreenContainer, screenSlot, empty.get(), single.get());
    if (!transaction.send(player)) return false;
    inventory->setItem(inventorySlot, left);
    return true;
}

bool PlayerPackets::sendSmithing(LocalPlayer* player, int equipmentSlot, int ingotSlot, const ItemStack* stacked) {
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    if (!inventory || !stacked || !canMoveItems() || !GameFunctions::copyItemStack) return false;
    if (!sendOneToScreen(player, equipmentSlot, SmithingEquipmentSlot) || !sendOneToScreen(player, ingotSlot, SmithingIngotSlot)) return false;
    const int lastEmptySlot = inventory->findLastEmptySlot();
    if (lastEmptySlot < 0) return false;
    const EmptyItemStack empty;
    InventoryTransaction unfinished;
    unfinished.addScreenStep(InventoryAction::AnvilMaterial, UncheckedStep, stacked, empty.get());
    unfinished.addScreenStep(InventoryAction::OpenScreen, SlotBeforeSmithing, empty.get(), stacked);
    InventoryTransaction mismatch(MismatchTransaction);
    InventoryTransaction take;
    take.addScreenStep(InventoryAction::OpenScreen, SlotBeforeSmithing, stacked, empty.get());
    take.add(InventoryContainer, static_cast<uint32_t>(lastEmptySlot), empty.get(), stacked);
    if (!unfinished.send(player) || !mismatch.send(player) || !take.send(player)) return false;
    inventory->setItem(lastEmptySlot, stacked);
    return true;
}
